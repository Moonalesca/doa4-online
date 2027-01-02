#include "doa4_jukebox_player.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

#ifdef DOA4_JUKEBOX_HOST_TEST
#define REXLOG_WARN(...) ((void)0)
#else
#include <rex/logging/log_category.h>
#endif

#include "doa4_utf8.h"

namespace doa4::jukebox {

namespace fs = std::filesystem;

namespace {

constexpr size_t kMp3ChunkBytes = 16u * 1024u;
constexpr size_t kDecodeBatchFrames = 1024u;
constexpr size_t kPrefillTargetFrames = 4096u;
constexpr size_t kRefillHighWaterFrames = 6144u;
constexpr auto kFadeOutTimeout = std::chrono::milliseconds(50);

bool GameMatches(Game target, Game filter) noexcept {
  return filter == Game::kCount || target == filter;
}

float SanitizeSample(float s) noexcept {
  return std::isfinite(s) ? s : 0.0f;
}

uint64_t ScaleFramesTo48k(uint64_t frames, uint32_t sample_rate) noexcept {
  if (frames == 0u || sample_rate == 0u) return 0u;
  if (sample_rate == kPlayerSampleRate) return frames;
  return static_cast<uint64_t>(std::llround(
      static_cast<double>(frames) * static_cast<double>(kPlayerSampleRate) /
      static_cast<double>(sample_rate)));
}

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(a[i])) !=
        std::tolower(static_cast<unsigned char>(b[i]))) {
      return false;
    }
  }
  return true;
}

fs::path FindChildCaseInsensitive(const fs::path& dir, std::string_view name) {
  const fs::path exact = dir / doa4::PathFromUtf8(name);
  std::error_code ec;
  if (fs::exists(exact, ec) && !ec) return exact;
  ec.clear();
  if (!fs::is_directory(dir, ec) || ec) return {};
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    if (EqualsIgnoreCaseAscii(doa4::Utf8(entry.path().filename()), name)) {
      return entry.path();
    }
  }
  return {};
}

fs::path ResolveDoa4BgmXwb(const fs::path& game_root) {
  if (game_root.empty()) return {};
  const fs::path sound_dir = FindChildCaseInsensitive(game_root, "SOUND");
  if (sound_dir.empty()) return {};
  return FindChildCaseInsensitive(sound_dir, "bgm_stream.xwb");
}

uint32_t LoadLe32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) |
         (uint32_t(p[3]) << 24);
}

// Converts interleaved PCM of `channels` channels to stereo [L, R] floats in-place or appended.
void AppendAsStereo(const float* src, size_t frames, uint32_t channels, std::vector<float>& dst) {
  if (!src || frames == 0u || channels == 0u) return;
  const size_t base = dst.size();
  dst.resize(base + frames * 2u);
  if (channels == 1u) {
    for (size_t i = 0; i < frames; ++i) {
      const float s = SanitizeSample(src[i]);
      dst[base + i * 2u + 0u] = s;
      dst[base + i * 2u + 1u] = s;
    }
  } else {
    for (size_t i = 0; i < frames; ++i) {
      dst[base + i * 2u + 0u] = SanitizeSample(src[i * channels + 0u]);
      dst[base + i * 2u + 1u] = SanitizeSample(src[i * channels + 1u]);
    }
  }
}

bool FindMp3AudioRange(std::ifstream& ifs, uint64_t file_size, uint64_t& audio_start,
                       uint64_t& audio_end) {
  if (file_size == 0u) return false;
  size_t skip_front = 0u;
  std::array<uint8_t, 10> hdr{};
  ifs.clear();
  ifs.seekg(0, std::ios::beg);
  ifs.read(reinterpret_cast<char*>(hdr.data()), static_cast<std::streamsize>(hdr.size()));
  const auto hdr_read = static_cast<size_t>(ifs.gcount());
  if (hdr_read == hdr.size()) {
    const auto tags = containers::ParseId3Tags(std::span<const uint8_t>(hdr.data(), hdr_read), {});
    skip_front = tags.id3v2_size;
  }
  if (skip_front >= file_size) return false;

  uint64_t end = file_size;
  // Strip trailing ID3v1 ("TAG", 128 bytes) and APEv1/v2 ("APETAGEX") tags in either order.
  for (int pass = 0; pass < 2; ++pass) {
    bool trimmed = false;
    if (end - skip_front >= 128u) {
      std::array<uint8_t, 3> tag_sig{};
      ifs.clear();
      ifs.seekg(static_cast<std::streamoff>(end - 128u), std::ios::beg);
      ifs.read(reinterpret_cast<char*>(tag_sig.data()), 3);
      if (ifs.gcount() == 3 && tag_sig[0] == 'T' && tag_sig[1] == 'A' && tag_sig[2] == 'G') {
        end -= 128u;
        trimmed = true;
      }
    }
    if (!trimmed && end - skip_front >= 32u) {
      std::array<uint8_t, 32> ape_ftr{};
      ifs.clear();
      ifs.seekg(static_cast<std::streamoff>(end - 32u), std::ios::beg);
      ifs.read(reinterpret_cast<char*>(ape_ftr.data()), static_cast<std::streamsize>(ape_ftr.size()));
      if (ifs.gcount() == static_cast<std::streamsize>(ape_ftr.size()) &&
          std::memcmp(ape_ftr.data(), "APETAGEX", 8) == 0) {
        const uint32_t version = LoadLe32(ape_ftr.data() + 8);
        const uint32_t tag_size = LoadLe32(ape_ftr.data() + 12);
        const uint32_t flags = LoadLe32(ape_ftr.data() + 20);
        const bool is_footer = (flags & 0x20000000u) == 0u;
        const bool has_header = (flags & 0x80000000u) != 0u;
        if ((version == 1000u || version == 2000u) && is_footer && tag_size >= 32u) {
          const uint64_t total_ape = uint64_t(tag_size) + (has_header ? 32u : 0u);
          if (total_ape <= end - skip_front) {
            end -= total_ape;
            trimmed = true;
          }
        }
      }
    }
    if (!trimmed) break;
  }

  if (end <= skip_front) return false;
  audio_start = skip_front;
  audio_end = end;
  return true;
}

}  // namespace

float Doa4XsbVolumeToLinear(uint8_t xsb_vol) noexcept {
  // Verified against live dead_or_alive_4.exe XACT dumps and planar FL/FR output on bgm_eat
  // (svol=165, vol=1.0, bgmVolume=80 -> 0.138713 measured vs 0.138716 predicted, -0.0002 dB).
  constexpr float kBankRec0BgmVol = 0.21f;
  constexpr float kXactCurveScale = 1.99526231f;  // 10^(6.0 / 20.0)
  constexpr float kXgsDefault180 = kXactCurveScale * (180.0f / 255.0f) * (180.0f / 255.0f);
  constexpr float kCategoryScale = kXgsDefault180 * kXgsDefault180;
  const float u = static_cast<float>(xsb_vol) / 255.0f;
  return kBankRec0BgmVol * kCategoryScale * (kXactCurveScale * u * u);
}

bool IsEmptyTrailingXma1Packet(std::span<const uint8_t> pkt) noexcept {
  if (pkt.size() != kXmaPacketSize) return false;
  const uint32_t hdr = (uint32_t(pkt[0]) << 24) | (uint32_t(pkt[1]) << 16) |
                       (uint32_t(pkt[2]) << 8) | uint32_t(pkt[3]);
  const uint32_t skip_bits = (hdr >> 11) & 0x7FFFu;
  return skip_bits > (kXmaPacketSize * 8u - 32u);
}

uint32_t PendingTrailingXma1Bits(std::span<const uint8_t> prev_pkt,
                                 std::span<const uint8_t> trailer_pkt) noexcept {
  if (prev_pkt.size() != kXmaPacketSize || trailer_pkt.size() != kXmaPacketSize) return 0u;
  const uint32_t prev_hdr = (uint32_t(prev_pkt[0]) << 24) | (uint32_t(prev_pkt[1]) << 16) |
                            (uint32_t(prev_pkt[2]) << 8) | uint32_t(prev_pkt[3]);
  const uint32_t prev_skip_bits = (prev_hdr >> 11) & 0x7FFFu;
  const uint32_t prev_skip_pkts = prev_hdr & 0xFFu;
  constexpr uint32_t kTotalBits = static_cast<uint32_t>(kXmaPacketSize * 8u);
  constexpr uint32_t kMaxBodyBits = kTotalBits - 32u;  // 16352
  if (prev_skip_pkts != 0u || prev_skip_bits >= kMaxBodyBits) return 0u;

  auto read_bit = [](std::span<const uint8_t> p, uint32_t bp) -> uint32_t {
    return (p[bp >> 3] >> (7u - (bp & 7u))) & 1u;
  };
  auto read_bits = [&](std::span<const uint8_t> p, uint32_t bp, uint32_t n) -> uint32_t {
    uint32_t v = 0u;
    for (uint32_t i = 0; i < n; ++i) {
      v = (v << 1) | read_bit(p, bp + i);
    }
    return v;
  };

  uint32_t bp = 32u + prev_skip_bits;
  while (bp + 15u <= kTotalBits) {
    const uint32_t fsz = read_bits(prev_pkt, bp, 15u);
    if (fsz < 16u || fsz == 0x7FFFu) return 0u;
    if (bp + fsz > kTotalBits) {
      const uint32_t overrun = (bp + fsz) - kTotalBits;
      return overrun <= kMaxBodyBits ? overrun : 0u;
    }
    if (read_bit(prev_pkt, bp + fsz - 1u) == 0u) return 0u;
    bp += fsz;
  }
  if (bp < kTotalBits) {
    const uint32_t rem = kTotalBits - bp;  // 1..14 header bits in prev_pkt
    const uint32_t hi = read_bits(prev_pkt, bp, rem);
    const uint32_t lo = read_bits(trailer_pkt, 32u, 15u - rem);
    const uint32_t fsz = (hi << (15u - rem)) | lo;
    if (fsz < 16u || fsz == 0x7FFFu || fsz <= rem) return 0u;
    const uint32_t overrun = fsz - rem;
    return overrun <= kMaxBodyBits ? overrun : 0u;
  }
  return 0u;
}

bool RewriteTrailingXma1ContinuationPacket(std::span<const uint8_t> prev_pkt,
                                           std::span<const uint8_t> trailer_pkt,
                                           std::vector<uint8_t>& out_pkt) {
  out_pkt.clear();
  if (!IsEmptyTrailingXma1Packet(trailer_pkt)) return false;
  const uint32_t overrun = PendingTrailingXma1Bits(prev_pkt, trailer_pkt);
  if (overrun == 0u) return false;

  const uint32_t orig_hdr = (uint32_t(trailer_pkt[0]) << 24) | (uint32_t(trailer_pkt[1]) << 16) |
                            (uint32_t(trailer_pkt[2]) << 8) | uint32_t(trailer_pkt[3]);
  // Keep 4-bit sequence + 2-bit metadata, replace skip_bits with exact `overrun`, and clear skip_pkts.
  const uint32_t new_hdr = (orig_hdr & 0xFC000700u) | ((overrun & 0x7FFFu) << 11);
  // Copy exact continuation bits followed by >= 16 one-bits (0x7FFF end-of-packet sentinel) so FFmpeg finishes
  // the final cross-packet frame without tripping MAX_FRAMESIZE or decoding uninitialized trailing bytes.
  const size_t total_bytes =
      std::min<size_t>(kXmaPacketSize, 4u + static_cast<size_t>((overrun + 7u) / 8u) + 2u);
  out_pkt.assign(total_bytes, 0xFFu);
  out_pkt[0] = static_cast<uint8_t>((new_hdr >> 24) & 0xFFu);
  out_pkt[1] = static_cast<uint8_t>((new_hdr >> 16) & 0xFFu);
  out_pkt[2] = static_cast<uint8_t>((new_hdr >> 8) & 0xFFu);
  out_pkt[3] = static_cast<uint8_t>(new_hdr & 0xFFu);
  const size_t full_bytes = static_cast<size_t>(overrun >> 3);
  if (full_bytes > 0u) {
    std::memcpy(out_pkt.data() + 4u, trailer_pkt.data() + 4u, full_bytes);
  }
  const uint32_t rem_bits = overrun & 7u;
  if (rem_bits != 0u) {
    const uint8_t keep_mask = static_cast<uint8_t>(0xFFu << (8u - rem_bits));
    const uint8_t pad_ones = static_cast<uint8_t>(~keep_mask);
    out_pkt[4u + full_bytes] =
        static_cast<uint8_t>((trailer_pkt[4u + full_bytes] & keep_mask) | pad_ones);
  }
  return true;
}

void EmitTrimmedXwbFrames(const float* src, size_t frames, uint32_t channels, uint32_t duration_samples,
                          uint32_t& skip_remaining, uint64_t& emitted_frames,
                          std::vector<float>& raw_stereo, size_t& out_frames) {
  if (!src || frames == 0u || channels == 0u) return;
  const size_t skip = std::min<size_t>(frames, skip_remaining);
  skip_remaining -= static_cast<uint32_t>(skip);
  size_t avail = frames - skip;
  if (duration_samples > 0u) {
    if (emitted_frames >= duration_samples) {
      avail = 0u;
    } else {
      avail = std::min<size_t>(avail, static_cast<size_t>(duration_samples - emitted_frames));
    }
  }
  if (avail > 0u) {
    AppendAsStereo(src + skip * channels, avail, channels, raw_stereo);
    emitted_frames += avail;
    out_frames += avail;
  }
}

bool SplitOversizedXma1Packet(std::span<const uint8_t> pkt,
                              std::vector<std::vector<uint8_t>>& out_subpackets) {
  out_subpackets.clear();
  if (pkt.size() != kXmaPacketSize) return false;

  const uint32_t hdr = (uint32_t(pkt[0]) << 24) | (uint32_t(pkt[1]) << 16) |
                       (uint32_t(pkt[2]) << 8) | uint32_t(pkt[3]);
  const uint32_t skip_bits = (hdr >> 11) & 0x7FFFu;
  const uint32_t skip_pkts = hdr & 0xFFu;
  constexpr uint32_t kTotalBits = static_cast<uint32_t>(kXmaPacketSize * 8u);
  if (skip_pkts != 0u || 32u + skip_bits >= kTotalBits) return false;

  auto read_be_bits15 = [&](uint32_t bp) -> uint32_t {
    const uint32_t byte_pos = bp >> 3;
    const uint32_t shift = bp & 7u;
    const uint32_t b0 = pkt[byte_pos];
    const uint32_t b1 = (byte_pos + 1u < pkt.size()) ? pkt[byte_pos + 1u] : 0u;
    const uint32_t b2 = (byte_pos + 2u < pkt.size()) ? pkt[byte_pos + 2u] : 0u;
    const uint32_t raw24 = (b0 << 16) | (b1 << 8) | b2;
    return (raw24 >> (9u - shift)) & 0x7FFFu;
  };

  std::vector<uint32_t> frame_starts;
  frame_starts.reserve(80u);
  uint32_t bp = 32u + skip_bits;
  while (bp + 15u <= kTotalBits) {
    const uint32_t fsz = read_be_bits15(bp);
    if (fsz == 0u || fsz == 0x7FFFu || bp + fsz > kTotalBits) break;
    frame_starts.push_back(bp);
    bp += fsz;
  }

  const size_t n = frame_starts.size();
  const size_t total_frames = n + (skip_bits > 0u ? 1u : 0u);
  constexpr size_t kMaxSubFrames = 60u;
  if (total_frames <= kMaxSubFrames || n < 2u) return false;

  auto write_be32 = [](uint8_t* dst, uint32_t v) {
    dst[0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
    dst[1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
    dst[2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
    dst[3] = static_cast<uint8_t>(v & 0xFFu);
  };

  auto emit_bit_slice = [&](uint32_t sub_hdr, uint32_t src_start, uint32_t src_end) {
    const uint32_t bit_count = src_end - src_start;
    // Append 2 bytes of 0xFF (0x7FFF end-of-packet sentinel) so FFmpeg sees packet_done = 1
    // and flushes all decoded subframes before advancing to the next sub-packet.
    const size_t total_bytes =
        std::min<size_t>(kXmaPacketSize, 4u + static_cast<size_t>((bit_count + 7u) / 8u) + 2u);
    std::vector<uint8_t> sub(total_bytes, 0xFFu);
    write_be32(sub.data(), sub_hdr);
    for (uint32_t k = 0; k < bit_count; ++k) {
      const uint32_t sb = src_start + k;
      const uint8_t bit = static_cast<uint8_t>((pkt[sb >> 3] >> (7u - (sb & 7u))) & 1u);
      const size_t db = 32u + k;
      if (bit != 0u) {
        sub[db >> 3] |= static_cast<uint8_t>(1u << (7u - (db & 7u)));
      } else {
        sub[db >> 3] &= static_cast<uint8_t>(~(1u << (7u - (db & 7u))));
      }
    }
    out_subpackets.push_back(std::move(sub));
  };

  // Pick a byte-aligned boundary for the final sub-packet so any trailing partial frame at the end
  // of the 2048-byte packet stays bit-exact (zero extra padding bits) for the following packet.
  const size_t min_last = (n > kMaxSubFrames) ? (n - kMaxSubFrames) : 1u;
  size_t last_idx = n;
  for (size_t i = min_last; i < n; ++i) {
    if ((frame_starts[i] & 7u) == 0u) {
      last_idx = i;
      break;
    }
  }
  const bool exact_tail = (last_idx < n);
  if (!exact_tail) {
    last_idx = min_last;
  }

  constexpr size_t kChunkFrames = 56u;
  for (size_t idx = 0u; idx < last_idx;) {
    const size_t next_idx = std::min(last_idx, idx + kChunkFrames);
    const uint32_t sub_hdr = (idx == 0u) ? (hdr & ~0xFFu) : 0x08000000u;
    const uint32_t src_start = (idx == 0u) ? 32u : frame_starts[idx];
    const uint32_t src_end = frame_starts[next_idx];
    emit_bit_slice(sub_hdr, src_start, src_end);
    idx = next_idx;
  }

  if (exact_tail) {
    const size_t byte_start = static_cast<size_t>(frame_starts[last_idx] >> 3);
    const size_t payload_bytes = pkt.size() - byte_start;
    std::vector<uint8_t> tail(4u + payload_bytes);
    write_be32(tail.data(), 0x08000000u);
    std::memcpy(tail.data() + 4u, pkt.data() + byte_start, payload_bytes);
    out_subpackets.push_back(std::move(tail));
  } else {
    emit_bit_slice(0x08000000u, frame_starts[last_idx], bp);
  }
  return !out_subpackets.empty();
}

JukeboxPlayer::~JukeboxPlayer() {
  Shutdown();
}

void JukeboxPlayer::SetHostActiveLocked(bool active) noexcept {
  const bool prev = host_active_.exchange(active, std::memory_order_release);
  if (prev != active && active_changed_cb_) {
    active_changed_cb_(active);
  }
}

void JukeboxPlayer::SetDecoderTrackOpen(bool open, Game game) noexcept {
  std::lock_guard<std::mutex> lk(cmd_mu_);
  decoder_track_open_ = open;
  decoder_open_game_ = game;
}

bool JukeboxPlayer::HasPendingReleaseLocked(Game game) const noexcept {
  const size_t idx = static_cast<size_t>(game);
  return idx < kNumGames && release_req_seq_[idx] > release_ack_seq_[idx];
}

bool JukeboxPlayer::AnyPendingReleaseLocked() const noexcept {
  for (size_t i = 0; i < kNumGames; ++i) {
    if (release_req_seq_[i] > release_ack_seq_[i]) return true;
  }
  return false;
}

bool JukeboxPlayer::IsGameSwappingLocked(Game game) const noexcept {
  const size_t idx = static_cast<size_t>(game);
  return idx < kNumGames && swapping_count_[idx] > 0u;
}

void JukeboxPlayer::Start() {
  std::lock_guard<std::mutex> lk(cmd_mu_);
  if (running_) return;
  stop_thread_ = false;
  running_ = true;
  decoder_thread_ = std::thread([this] { DecoderMain(); });
}

void JukeboxPlayer::Shutdown() {
  std::thread to_join;
  {
    std::lock_guard<std::mutex> lk(cmd_mu_);
    if (!running_) return;
    stop_thread_ = true;
    pending_play_.reset();
    pending_stop_.reset();
    ++cmd_gen_;
    cv_.notify_all();
    done_cv_.notify_all();
    to_join = std::move(decoder_thread_);
    running_ = false;
  }
  if (to_join.joinable()) {
    to_join.join();
  }
  active_ring_.store(kNoRing, std::memory_order_seq_cst);
  {
    std::lock_guard<std::mutex> lk(cmd_mu_);
    decoder_track_open_ = false;
    SetHostActiveLocked(false);
  }
  applied_vol_ = 0.0f;
}

bool JukeboxPlayer::Play(const TrackInfo& track, const fs::path& game_root,
                         OpenFailedFn on_open_failed) {
  if (!track.available) {
    Stop(false);
    return false;
  }
  std::lock_guard<std::mutex> lk(cmd_mu_);
  if (!running_ || static_cast<size_t>(track.game) >= kNumGames ||
      IsGameSwappingLocked(track.game)) {
    return false;
  }
  pending_stop_.reset();
  pending_play_ = PlayCmd{track, game_root, std::move(on_open_failed), ++cmd_gen_};
  const uint32_t cur = active_ring_.load(std::memory_order_acquire);
  if (cur < kRingSlots) {
    rings_[cur].fade_out_req.store(true, std::memory_order_release);
  }
  SetHostActiveLocked(true);
  cv_.notify_all();
  return true;
}

void JukeboxPlayer::Stop(bool fade_out) {
  std::lock_guard<std::mutex> lk(cmd_mu_);
  if (!running_) {
    SetHostActiveLocked(false);
    return;
  }
  pending_play_.reset();
  const uint32_t cur = active_ring_.load(std::memory_order_acquire);
  if (!fade_out || cur >= kRingSlots) {
    SetHostActiveLocked(false);
  } else {
    rings_[cur].fade_out_req.store(true, std::memory_order_release);
  }
  pending_stop_ = StopCmd{fade_out, ++cmd_gen_};
  cv_.notify_all();
}

void JukeboxPlayer::ReleaseFilesLocked(std::unique_lock<std::mutex>& lk, Game game) {
  if (!running_) return;
  std::array<uint64_t, kNumGames> want{};
  if (game == Game::kCount) {
    for (size_t i = 0; i < kNumGames; ++i) {
      want[i] = ++release_req_seq_[i];
    }
  } else {
    const size_t idx = static_cast<size_t>(game);
    if (idx >= kNumGames) return;
    want[idx] = ++release_req_seq_[idx];
  }
  if (pending_play_ && GameMatches(pending_play_->track.game, game)) {
    pending_play_.reset();
    // If another game's track is still open and had fade_out_req set by the dropped Play,
    // finish fading it out cleanly rather than leaving it silent with host_active_ stuck true.
    if (decoder_track_open_ && !GameMatches(decoder_open_game_, game)) {
      const uint32_t cur = active_ring_.load(std::memory_order_acquire);
      if (cur < kRingSlots && rings_[cur].fade_out_req.load(std::memory_order_acquire) &&
          !pending_stop_.has_value()) {
        pending_stop_ = StopCmd{true, ++cmd_gen_};
      }
    }
  }
  cv_.notify_all();
  done_cv_.wait(lk, [&] {
    if (!running_) return true;
    for (size_t i = 0; i < kNumGames; ++i) {
      if (want[i] > 0u && release_ack_seq_[i] < want[i]) return false;
    }
    return true;
  });
}

void JukeboxPlayer::ReleaseFilesForGame(Game game) {
  std::unique_lock<std::mutex> lk(cmd_mu_);
  ReleaseFilesLocked(lk, game);
}

void JukeboxPlayer::BeginGameSwap(Game game) {
  std::unique_lock<std::mutex> lk(cmd_mu_);
  if (game == Game::kCount) {
    for (size_t i = 0; i < kNumGames; ++i) {
      ++swapping_count_[i];
    }
  } else {
    const size_t idx = static_cast<size_t>(game);
    if (idx >= kNumGames) return;
    ++swapping_count_[idx];
  }
  ReleaseFilesLocked(lk, game);
}

void JukeboxPlayer::EndGameSwap(Game game) {
  std::lock_guard<std::mutex> lk(cmd_mu_);
  if (game == Game::kCount) {
    for (size_t i = 0; i < kNumGames; ++i) {
      if (swapping_count_[i] > 0u) --swapping_count_[i];
    }
  } else {
    const size_t idx = static_cast<size_t>(game);
    if (idx < kNumGames && swapping_count_[idx] > 0u) {
      --swapping_count_[idx];
    }
  }
}

PlaybackTiming JukeboxPlayer::GetTiming() const noexcept {
  for (int attempt = 0; attempt < 2; ++attempt) {
    const uint32_t idx = active_ring_.load(std::memory_order_acquire);
    if (idx >= kRingSlots) return {};
    const RingSlot& slot = rings_[idx];
    if (slot.fade_out_req.load(std::memory_order_acquire)) return {};
    const uint64_t mixed = slot.frames_mixed.load(std::memory_order_relaxed);
    const uint64_t total = slot.total_frames_48k.load(std::memory_order_relaxed);
    const uint64_t lstart = slot.loop_start_48k.load(std::memory_order_relaxed);
    const uint64_t lend = slot.loop_end_48k.load(std::memory_order_relaxed);
    if (active_ring_.load(std::memory_order_acquire) != idx) continue;
    uint64_t pos = mixed;
    if (lend > lstart && pos >= lend) {
      pos = lstart + ((pos - lstart) % (lend - lstart));
    } else if (total > 0u && pos >= total) {
      pos = pos % total;
    }
    return PlaybackTiming{
        static_cast<double>(pos) / static_cast<double>(kPlayerSampleRate),
        static_cast<double>(total) / static_cast<double>(kPlayerSampleRate),
        true,
    };
  }
  return {};
}

bool JukeboxPlayer::MixIntoPlanar(std::span<float, kPlayerPlanarFrameSamples> planar) noexcept {
  constexpr float kFadeStep = 1.0f / static_cast<float>(kPlayerFadeFrames);
  constexpr float kUnderrunDecay = 0.9f;

  // Acquire active ring slot without locks using seq_cst Dekker handshake.
  uint32_t idx = active_ring_.load(std::memory_order_acquire);
  if (idx >= kRingSlots) {
    applied_vol_ = 0.0f;
    return false;
  }
  in_mix_slot_.store(idx + 1u, std::memory_order_seq_cst);
  if (active_ring_.load(std::memory_order_seq_cst) != idx) {
    in_mix_slot_.store(0u, std::memory_order_release);
    idx = active_ring_.load(std::memory_order_acquire);
    if (idx >= kRingSlots) {
      applied_vol_ = 0.0f;
      return false;
    }
    in_mix_slot_.store(idx + 1u, std::memory_order_seq_cst);
    if (active_ring_.load(std::memory_order_seq_cst) != idx) {
      in_mix_slot_.store(0u, std::memory_order_release);
      return false;
    }
  }

  RingSlot& slot = rings_[idx];
  const float raw_vol =
      muted_.load(std::memory_order_relaxed) ? 0.0f : guest_bgm_vol_.load(std::memory_order_relaxed);
  const float target_vol =
      (std::isfinite(raw_vol) && raw_vol >= 0.0f) ? std::min(raw_vol, 4.0f) : 0.0f;
  const float start_vol = applied_vol_;
  const float vol_step = (target_vol - start_vol) / static_cast<float>(kPlayerPlanarChannelSamples);
  const float track_gain =
      (std::isfinite(slot.track_gain) && slot.track_gain >= 0.0f) ? slot.track_gain : 0.0f;
  const bool fading_out = slot.fade_out_req.load(std::memory_order_acquire);

  size_t r = slot.read_pos.load(std::memory_order_relaxed);
  const size_t w = slot.write_pos.load(std::memory_order_acquire);
  const size_t avail = w - r;
  const size_t take = std::min(avail, kPlayerPlanarChannelSamples);

  float fade_env = slot.fade_env;
  const bool mixed_active_audio = !(fading_out && fade_env <= 0.0f);
  float last_l = slot.last_l;
  float last_r = slot.last_r;
  float* out_l = planar.data();
  float* out_r = planar.data() + kPlayerPlanarChannelSamples;

  for (size_t i = 0; i < kPlayerPlanarChannelSamples; ++i) {
    float l = 0.0f;
    float r_s = 0.0f;
    if (i < take) {
      const size_t pos = ((r + i) & kRingMask) * 2u;
      l = SanitizeSample(slot.data[pos + 0u]);
      r_s = SanitizeSample(slot.data[pos + 1u]);
      last_l = l;
      last_r = r_s;
    } else {
      last_l *= kUnderrunDecay;
      last_r *= kUnderrunDecay;
      l = last_l;
      r_s = last_r;
    }

    if (fading_out) {
      fade_env = std::max(0.0f, fade_env - kFadeStep);
    } else if (fade_env < 1.0f) {
      fade_env = std::min(1.0f, fade_env + kFadeStep);
    }

    const float v = start_vol + vol_step * static_cast<float>(i + 1u);
    const float gain = v * track_gain * fade_env;
    out_l[i] += l * gain;
    out_r[i] += r_s * gain;
  }

  slot.read_pos.store(r + take, std::memory_order_release);
  if (take > 0u) {
    slot.frames_mixed.fetch_add(take, std::memory_order_relaxed);
  }
  slot.fade_env = fade_env;
  slot.last_l = last_l;
  slot.last_r = last_r;
  applied_vol_ = target_vol;

  if (fading_out && fade_env <= 0.0f) {
    slot.fade_out_done.store(true, std::memory_order_release);
  }

  in_mix_slot_.store(0u, std::memory_order_release);
  return mixed_active_audio;
}

void JukeboxPlayer::WaitForReaderDrain(uint32_t slot_idx) noexcept {
  if (slot_idx >= kRingSlots) return;
  const uint32_t sentinel = slot_idx + 1u;
  while (in_mix_slot_.load(std::memory_order_seq_cst) == sentinel) {
    std::this_thread::yield();
  }
}

void JukeboxPlayer::ClearActiveSlot() {
  const uint32_t old = active_ring_.exchange(kNoRing, std::memory_order_seq_cst);
  if (old < kRingSlots) {
    WaitForReaderDrain(old);
  }
}

bool JukeboxPlayer::WaitForFadeOut(uint32_t slot_idx, uint64_t observed_cmd_gen) {
  if (slot_idx >= kRingSlots) return true;
  RingSlot& slot = rings_[slot_idx];
  slot.fade_out_req.store(true, std::memory_order_release);
  const auto deadline = std::chrono::steady_clock::now() + kFadeOutTimeout;
  while (!slot.fade_out_done.load(std::memory_order_acquire)) {
    if (std::chrono::steady_clock::now() >= deadline) break;
    std::unique_lock<std::mutex> lk(cmd_mu_);
    if (stop_thread_ || cmd_gen_ > observed_cmd_gen || AnyPendingReleaseLocked()) {
      return false;
    }
    cv_.wait_for(lk, std::chrono::milliseconds(5));
  }
  return true;
}

void JukeboxPlayer::DecoderMain() {
  while (true) {
    bool do_stop_thread = false;
    bool do_release = false;
    std::array<uint64_t, kNumGames> rel_snapshot{};
    std::optional<StopCmd> stop_cmd;
    std::optional<PlayCmd> play_cmd;
    uint64_t seen_cmd_gen = 0;

    {
      std::unique_lock<std::mutex> lk(cmd_mu_);
      cv_.wait_for(lk, track_open_ ? std::chrono::milliseconds(10) : std::chrono::milliseconds(500),
                   [&] {
                     return stop_thread_ || AnyPendingReleaseLocked() ||
                            pending_stop_.has_value() || pending_play_.has_value();
                   });
      if (stop_thread_) {
        do_stop_thread = true;
      } else if (AnyPendingReleaseLocked()) {
        do_release = true;
        for (size_t i = 0; i < kNumGames; ++i) {
          if (release_req_seq_[i] > release_ack_seq_[i]) {
            rel_snapshot[i] = release_req_seq_[i];
          }
        }
      } else if (pending_stop_.has_value()) {
        stop_cmd = std::move(pending_stop_);
        pending_stop_.reset();
        seen_cmd_gen = cmd_gen_;
      } else if (pending_play_.has_value()) {
        play_cmd = std::move(pending_play_);
        pending_play_.reset();
        seen_cmd_gen = cmd_gen_;
      }
    }

    if (do_stop_thread) {
      ClearActiveSlot();
      CloseCurrentTrack();
      std::lock_guard<std::mutex> lk(cmd_mu_);
      SetHostActiveLocked(false);
      return;
    }

    if (do_release) {
      const size_t open_idx = static_cast<size_t>(open_game_);
      if (track_open_ && open_idx < kNumGames && rel_snapshot[open_idx] > 0u) {
        ClearActiveSlot();
        CloseCurrentTrack();
      }
      {
        std::lock_guard<std::mutex> lk(cmd_mu_);
        for (size_t i = 0; i < kNumGames; ++i) {
          if (rel_snapshot[i] > release_ack_seq_[i]) {
            release_ack_seq_[i] = rel_snapshot[i];
          }
        }
        if (!decoder_track_open_ && !pending_play_.has_value()) {
          SetHostActiveLocked(false);
        }
      }
      done_cv_.notify_all();
      continue;
    }

    if (stop_cmd.has_value()) {
      const uint32_t cur = active_ring_.load(std::memory_order_acquire);
      if (stop_cmd->fade_out && cur < kRingSlots) {
        if (!WaitForFadeOut(cur, seen_cmd_gen)) {
          std::lock_guard<std::mutex> lk(cmd_mu_);
          // Re-queue Stop(true) when woken only by a ReleaseFilesForGame call so it is never lost.
          if (!stop_thread_ && cmd_gen_ == seen_cmd_gen && !pending_stop_.has_value()) {
            pending_stop_ = stop_cmd;
          }
          continue;
        }
      }
      ClearActiveSlot();
      CloseCurrentTrack();
      {
        std::lock_guard<std::mutex> lk(cmd_mu_);
        if (!pending_play_.has_value()) {
          SetHostActiveLocked(false);
        }
      }
      continue;
    }

    if (play_cmd.has_value()) {
      const uint32_t cur = active_ring_.load(std::memory_order_acquire);
      if (cur < kRingSlots) {
        if (!WaitForFadeOut(cur, seen_cmd_gen)) {
          std::lock_guard<std::mutex> lk(cmd_mu_);
          if (!stop_thread_ && cmd_gen_ == seen_cmd_gen) {
            if (!HasPendingReleaseLocked(play_cmd->track.game)) {
              if (!pending_play_.has_value()) {
                pending_play_ = std::move(play_cmd);
              }
            } else if (decoder_track_open_ && !HasPendingReleaseLocked(decoder_open_game_)) {
              if (!pending_stop_.has_value()) {
                pending_stop_ = StopCmd{true, seen_cmd_gen};
              }
            } else if (!pending_play_.has_value()) {
              SetHostActiveLocked(false);
            }
          }
          continue;
        }
      }
      ClearActiveSlot();
      CloseCurrentTrack();

      {
        std::lock_guard<std::mutex> lk(cmd_mu_);
        if (stop_thread_ || cmd_gen_ > seen_cmd_gen ||
            HasPendingReleaseLocked(play_cmd->track.game) ||
            IsGameSwappingLocked(play_cmd->track.game)) {
          if (!pending_play_.has_value()) {
            SetHostActiveLocked(false);
          }
          continue;
        }
      }

      if (!OpenTrack(play_cmd->track, play_cmd->game_root)) {
        REXLOG_WARN("[doa4][JUKEBOX] failed to open track '{}' ({})", play_cmd->track.id,
                    doa4::Utf8(play_cmd->track.file_path));
        {
          std::lock_guard<std::mutex> lk(cmd_mu_);
          if (!pending_play_.has_value()) {
            SetHostActiveLocked(false);
          }
        }
        if (play_cmd->on_open_failed) play_cmd->on_open_failed();
        continue;
      }

      open_failed_cb_ = play_cmd->on_open_failed;
      // Compute calibrated linear gain for this track.
      float gain = (std::isfinite(play_cmd->track.linear_gain) && play_cmd->track.linear_gain >= 0.0f)
                       ? play_cmd->track.linear_gain
                       : 1.0f;
      if (play_cmd->track.format == AudioFormat::kDoa4Xwb) {
        gain *= Doa4XsbVolumeToLinear(play_cmd->track.xsb_vol);
      }

      uint64_t total_48k = 0u;
      uint64_t loop_start_48k = 0u;
      uint64_t loop_end_48k = 0u;
      switch (open_format_) {
        case AudioFormat::kDoa4Xwb: {
          const uint64_t intro_48k =
              xwb_has_intro_ ? ScaleFramesTo48k(xwb_intro_.duration_samples, xwb_intro_.sample_rate)
                             : 0u;
          const uint64_t loop_48k =
              ScaleFramesTo48k(xwb_loop_.duration_samples, xwb_loop_.sample_rate);
          total_48k = intro_48k + loop_48k;
          loop_start_48k = intro_48k;
          loop_end_48k = total_48k;
          break;
        }
        case AudioFormat::kAdx: {
          const auto& hdr = adx_dec_.header();
          total_48k = ScaleFramesTo48k(hdr.total_samples, hdr.sample_rate);
          if (hdr.loop_enabled && hdr.loop_end_sample > hdr.loop_start_sample &&
              hdr.loop_end_sample <= hdr.total_samples) {
            loop_start_48k = ScaleFramesTo48k(hdr.loop_start_sample, hdr.sample_rate);
            loop_end_48k = ScaleFramesTo48k(hdr.loop_end_sample, hdr.sample_rate);
          } else {
            loop_start_48k = 0u;
            loop_end_48k = total_48k;
          }
          break;
        }
        case AudioFormat::kWav: {
          const uint32_t wav_total =
              wav_dec_.total_frames() > 0u ? wav_dec_.total_frames() : play_cmd->track.total_frames;
          total_48k = ScaleFramesTo48k(wav_total, src_sample_rate_);
          if (play_cmd->track.loop_end > play_cmd->track.loop_start &&
              play_cmd->track.loop_end <= wav_total) {
            loop_start_48k = ScaleFramesTo48k(play_cmd->track.loop_start, src_sample_rate_);
            loop_end_48k = ScaleFramesTo48k(play_cmd->track.loop_end, src_sample_rate_);
          } else {
            loop_start_48k = 0u;
            loop_end_48k = total_48k;
          }
          break;
        }
        case AudioFormat::kMp3: {
          const uint32_t mp3_sr =
              play_cmd->track.sample_rate > 0u ? play_cmd->track.sample_rate : src_sample_rate_;
          total_48k = ScaleFramesTo48k(play_cmd->track.total_frames, mp3_sr);
          loop_start_48k = 0u;
          loop_end_48k = total_48k;
          break;
        }
        case AudioFormat::kOpus: {
          const uint32_t opus_total =
              opus_dec_.total_frames() > 0u ? opus_dec_.total_frames() : play_cmd->track.total_frames;
          total_48k = opus_total;
          if (opus_dec_.loop_end() > opus_dec_.loop_start() && opus_dec_.loop_end() <= opus_total) {
            loop_start_48k = opus_dec_.loop_start();
            loop_end_48k = opus_dec_.loop_end();
          } else {
            loop_start_48k = 0u;
            loop_end_48k = total_48k;
          }
          break;
        }
      }
      if (total_48k == 0u && play_cmd->track.total_frames > 0u &&
          play_cmd->track.sample_rate > 0u) {
        total_48k = ScaleFramesTo48k(play_cmd->track.total_frames, play_cmd->track.sample_rate);
        loop_start_48k = 0u;
        loop_end_48k = total_48k;
      }

      // Pick inactive slot (cur was cleared to kNoRing; flip slot index for clean handoff).
      const uint32_t next_idx = (next_slot_hint_++) % kRingSlots;
      WaitForReaderDrain(next_idx);
      RingSlot& slot = rings_[next_idx];
      slot.write_pos.store(0u, std::memory_order_relaxed);
      slot.read_pos.store(0u, std::memory_order_relaxed);
      slot.fade_out_req.store(false, std::memory_order_relaxed);
      slot.fade_out_done.store(false, std::memory_order_relaxed);
      slot.frames_mixed.store(0u, std::memory_order_relaxed);
      slot.total_frames_48k.store(total_48k, std::memory_order_relaxed);
      slot.loop_start_48k.store(loop_start_48k, std::memory_order_relaxed);
      slot.loop_end_48k.store(loop_end_48k, std::memory_order_relaxed);
      slot.track_gain = gain;
      slot.fade_env = 0.0f;
      slot.last_l = 0.0f;
      slot.last_r = 0.0f;

      // Pre-fill ring before publishing so playback starts with zero underrun.
      size_t prefilled = 0u;
      bool ok = true;
      while (prefilled < kPrefillTargetFrames) {
        const size_t want = std::min(kDecodeBatchFrames, kPrefillTargetFrames - prefilled);
        size_t got = 0u;
        if (!FillResampledFrames(want, resampled_scratch_, got)) {
          ok = false;
          break;
        }
        if (got == 0u) break;
        const size_t w = slot.write_pos.load(std::memory_order_relaxed);
        for (size_t i = 0; i < got; ++i) {
          const size_t pos = ((w + i) & kRingMask) * 2u;
          slot.data[pos + 0u] = resampled_scratch_[i * 2u + 0u];
          slot.data[pos + 1u] = resampled_scratch_[i * 2u + 1u];
        }
        slot.write_pos.store(w + got, std::memory_order_release);
        prefilled += got;
      }

      if (!ok || prefilled == 0u) {
        REXLOG_WARN("[doa4][JUKEBOX] track '{}' decoded 0 frames or errored on open",
                    play_cmd->track.id);
        CloseCurrentTrack();
        {
          std::lock_guard<std::mutex> lk(cmd_mu_);
          if (!pending_play_.has_value()) {
            SetHostActiveLocked(false);
          }
        }
        if (play_cmd->on_open_failed) play_cmd->on_open_failed();
        continue;
      }

      // Check only whether this track's own game is being released or a newer command arrived.
      // An unrelated game's pending release will be acknowledged on the next loop iteration.
      bool superseded = false;
      {
        std::lock_guard<std::mutex> lk(cmd_mu_);
        superseded = stop_thread_ || cmd_gen_ > seen_cmd_gen ||
                     HasPendingReleaseLocked(play_cmd->track.game) ||
                     IsGameSwappingLocked(play_cmd->track.game);
        if (!superseded) {
          active_ring_.store(next_idx, std::memory_order_seq_cst);
          SetHostActiveLocked(true);
        }
      }
      if (superseded) {
        CloseCurrentTrack();
        std::lock_guard<std::mutex> lk(cmd_mu_);
        if (!pending_play_.has_value()) {
          SetHostActiveLocked(false);
        }
      }
      continue;
    }

    // Steady-state refill of active ring slot.
    if (track_open_) {
      const uint32_t idx = active_ring_.load(std::memory_order_acquire);
      if (idx < kRingSlots) {
        RingSlot& slot = rings_[idx];
        while (true) {
          {
            std::lock_guard<std::mutex> lk(cmd_mu_);
            if (stop_thread_ || AnyPendingReleaseLocked() || pending_stop_.has_value() ||
                pending_play_.has_value()) {
              break;
            }
          }
          const size_t w = slot.write_pos.load(std::memory_order_relaxed);
          const size_t r = slot.read_pos.load(std::memory_order_acquire);
          const size_t buffered = w - r;
          if (buffered >= kRefillHighWaterFrames) break;
          const size_t free_frames = kPlayerRingFrames - buffered;
          const size_t want = std::min(kDecodeBatchFrames, free_frames);
          if (want == 0u) break;

          size_t got = 0u;
          if (!FillResampledFrames(want, resampled_scratch_, got) || got == 0u) {
            REXLOG_WARN("[doa4][JUKEBOX] stream error/EOF on track '{}'; falling back to retail",
                        open_track_id_);
            OpenFailedFn cb = std::move(open_failed_cb_);
            ClearActiveSlot();
            CloseCurrentTrack();
            {
              std::lock_guard<std::mutex> lk(cmd_mu_);
              if (!pending_play_.has_value()) {
                SetHostActiveLocked(false);
              }
            }
            if (cb) cb();
            break;
          }
          for (size_t i = 0; i < got; ++i) {
            const size_t pos = ((w + i) & kRingMask) * 2u;
            slot.data[pos + 0u] = resampled_scratch_[i * 2u + 0u];
            slot.data[pos + 1u] = resampled_scratch_[i * 2u + 1u];
          }
          slot.write_pos.store(w + got, std::memory_order_release);
        }
      }
    }
  }
}

bool JukeboxPlayer::OpenTrack(const TrackInfo& track, const fs::path& game_root) {
  CloseCurrentTrack();
  open_game_ = track.game;
  open_format_ = track.format;
  open_track_id_ = track.id;
  pending_raw_.clear();
  pending_raw_pos_ = 0u;

  bool ok = false;
  switch (track.format) {
    case AudioFormat::kDoa4Xwb:
      ok = OpenDoa4Xwb(track, game_root);
      break;
    case AudioFormat::kAdx:
      ok = OpenAdx(track);
      break;
    case AudioFormat::kMp3:
      ok = OpenMp3(track);
      break;
    case AudioFormat::kWav:
      ok = OpenWav(track);
      break;
    case AudioFormat::kOpus:
      ok = OpenOpus(track);
      break;
  }
  if (!ok) {
    CloseCurrentTrack();
    return false;
  }
  resampler_.Reset(src_sample_rate_, kPlayerSampleRate);
  track_open_ = true;
  SetDecoderTrackOpen(true, open_game_);
  return true;
}

bool JukeboxPlayer::OpenDoa4Xwb(const TrackInfo& track, const fs::path& game_root) {
  // Empirical audit of all 86 entries in retail bgm_stream.xwb (DNBW v23, 24-byte entries):
  //   - 86/86 entries have loop_start == 32 (32-bit XMA1 packet header; packet 0, frame 0).
  //   - All 46 catalog xwb_loop_wave entries span the full wave (min loop_len ratio 0.9985).
  //   - Only short intro wave 40 (bgm_select intro, 7 pkts) ends early due to zero padding (49/2048 B).
  // Therefore full-wave looping from packet 0 via XmaStreamDecoder::Reset() matches retail exactly.
  if (track.xwb_loop_wave < 0) return false;
  const fs::path xwb_path = ResolveDoa4BgmXwb(game_root);
  if (xwb_path.empty()) return false;

  std::error_code ec;
  const uint64_t file_size = fs::file_size(xwb_path, ec);
  if (ec || file_size == 0u) return false;

  std::ifstream ifs(xwb_path, std::ios::binary);
  if (!ifs.is_open()) return false;

  auto read_at = [&](uint64_t off, void* dst, size_t n) -> bool {
    if (off > file_size || n > file_size - off) return false;
    ifs.clear();
    ifs.seekg(static_cast<std::streamoff>(off), std::ios::beg);
    return static_cast<bool>(ifs.read(static_cast<char*>(dst), static_cast<std::streamsize>(n)));
  };

  const auto info = containers::ParseXwbHeader(read_at, file_size);
  if (!info) return false;

  auto make_span = [&](int32_t idx, XwbWaveSpan& out) -> bool {
    if (idx < 0 || static_cast<size_t>(idx) >= info->entries.size()) return false;
    const auto& e = info->entries[static_cast<size_t>(idx)];
    if (e.sample_rate == 0u || e.channels == 0u || e.play_length == 0u) return false;
    const uint64_t abs_off = uint64_t(info->data_segment_offset) + uint64_t(e.play_offset);
    if (abs_off > file_size || uint64_t(e.play_length) > file_size - abs_off) return false;
    out = XwbWaveSpan{abs_off, e.play_length, e.sample_rate, e.duration_samples, e.channels};
    return true;
  };

  if (!make_span(track.xwb_loop_wave, xwb_loop_)) return false;
  xwb_has_intro_ = false;
  xwb_in_intro_ = false;
  if (track.xwb_intro_wave >= 0) {
    if (!make_span(track.xwb_intro_wave, xwb_intro_)) return false;
    xwb_has_intro_ = true;
    xwb_in_intro_ = true;
  }

  const XwbWaveSpan& first = xwb_in_intro_ ? xwb_intro_ : xwb_loop_;
  rex::apu::XmaFormat fmt;
  fmt.codec = rex::apu::XmaCodec::kXma1;
  fmt.sample_rate = first.sample_rate;
  fmt.channels = first.channels;
  fmt.block_size = kXmaPacketSize;
  if (!xma_dec_.Open(fmt)) return false;

  xwb_file_ = std::move(ifs);
  xwb_wave_pos_ = 0u;
  xwb_skip_remaining_ = first.duration_samples > 0u ? kXma1PrimingSamples : 0u;
  xwb_emitted_frames_ = 0u;
  xwb_eof_drained_ = false;
  xwb_has_prev_pkt_ = false;
  src_sample_rate_ = first.sample_rate;
  src_channels_ = first.channels;
  io_buf_.resize(kXmaPacketSize);
  return true;
}

bool JukeboxPlayer::OpenAdx(const TrackInfo& track) {
  if (track.file_path.empty()) return false;
  if (!adx_dec_.Open(track.file_path)) return false;
  src_sample_rate_ = adx_dec_.header().sample_rate;
  src_channels_ = 2u;  // StreamDecoder always emits stereo float (mono duplicated)
  return src_sample_rate_ > 0u;
}

bool JukeboxPlayer::OpenMp3(const TrackInfo& track) {
  if (track.file_path.empty()) return false;
  std::error_code ec;
  const uint64_t file_size = fs::file_size(track.file_path, ec);
  if (ec || file_size == 0u) return false;

  std::ifstream ifs(track.file_path, std::ios::binary);
  if (!ifs.is_open()) return false;

  uint64_t start = 0u;
  uint64_t end = 0u;
  if (!FindMp3AudioRange(ifs, file_size, start, end)) return false;
  if (!mp3_dec_.Open()) return false;

  ifs.clear();
  ifs.seekg(static_cast<std::streamoff>(start), std::ios::beg);
  if (!ifs) return false;

  mp3_file_ = std::move(ifs);
  mp3_audio_start_ = start;
  mp3_audio_end_ = end;
  mp3_pos_ = start;
  mp3_decoded_any_in_pass_ = false;
  io_buf_.resize(kMp3ChunkBytes);

  // Prime decoder to discover actual MP3 sample rate before resetting resampler.
  src_sample_rate_ = track.sample_rate > 0u ? track.sample_rate : kPlayerSampleRate;
  src_channels_ = 2u;
  size_t got = 0u;
  if (!DecodeMp3Chunk(pending_raw_, got)) return false;
  pending_raw_pos_ = 0u;
  return src_sample_rate_ > 0u;
}

bool JukeboxPlayer::OpenWav(const TrackInfo& track) {
  if (track.file_path.empty()) return false;
  if (!wav_dec_.Open(track.file_path, track.loop_start, track.loop_end)) return false;
  src_sample_rate_ = wav_dec_.sample_rate();
  src_channels_ = 2u;  // WavStreamReader always emits stereo float (mono duplicated)
  return src_sample_rate_ > 0u;
}

bool JukeboxPlayer::OpenOpus(const TrackInfo& track) {
  if (track.file_path.empty()) return false;
  if (!opus_dec_.Open(track.file_path, track.loop_start, track.loop_end)) return false;
  src_sample_rate_ = opus::kOpusSampleRate;
  src_channels_ = 2u;  // OpusStreamDecoder always emits 48 kHz stereo float
  return true;
}

void JukeboxPlayer::CloseCurrentTrack() {
  track_open_ = false;
  SetDecoderTrackOpen(false, open_game_);
  if (xwb_file_.is_open()) xwb_file_.close();
  xwb_has_intro_ = false;
  xwb_in_intro_ = false;
  xwb_wave_pos_ = 0u;
  xwb_skip_remaining_ = 0u;
  xwb_emitted_frames_ = 0u;
  xwb_eof_drained_ = false;
  xwb_has_prev_pkt_ = false;
  xma_dec_ = rex::apu::XmaStreamDecoder{};

  adx_dec_.Close();

  if (mp3_file_.is_open()) mp3_file_.close();
  mp3_audio_start_ = 0u;
  mp3_audio_end_ = 0u;
  mp3_pos_ = 0u;
  mp3_decoded_any_in_pass_ = false;
  mp3_dec_ = rex::apu::Mp3StreamDecoder{};

  wav_dec_.Close();
  opus_dec_.Close();

  pending_raw_.clear();
  pending_raw_pos_ = 0u;
  open_track_id_.clear();
  open_failed_cb_ = {};
}

bool JukeboxPlayer::DecodeXwbChunk(std::vector<float>& raw_stereo, size_t& out_frames) {
  raw_stereo.clear();
  out_frames = 0u;
  for (int guard = 0; guard < 32; ++guard) {
    const XwbWaveSpan& cur = xwb_in_intro_ ? xwb_intro_ : xwb_loop_;
    const bool reached_dur = cur.duration_samples > 0u && xwb_emitted_frames_ >= cur.duration_samples;
    if (xwb_wave_pos_ >= cur.length || reached_dur) {
      if (!reached_dur && !xwb_eof_drained_) {
        xwb_eof_drained_ = true;
        decode_scratch_.clear();
        xma_dec_.DrainEof(decode_scratch_);
        if (!decode_scratch_.empty() && cur.channels > 0u) {
          const size_t frames = decode_scratch_.size() / cur.channels;
          EmitTrimmedXwbFrames(decode_scratch_.data(), frames, cur.channels, cur.duration_samples,
                               xwb_skip_remaining_, xwb_emitted_frames_, raw_stereo, out_frames);
          if (out_frames > 0u) return true;
        }
        continue;
      }
      if (xwb_in_intro_) {
        xwb_in_intro_ = false;
        xwb_wave_pos_ = 0u;
        xwb_emitted_frames_ = 0u;
        xwb_eof_drained_ = false;
        xwb_has_prev_pkt_ = false;
        xwb_skip_remaining_ = xwb_loop_.duration_samples > 0u ? kXma1PrimingSamples : 0u;
        if (xwb_intro_.sample_rate != xwb_loop_.sample_rate ||
            xwb_intro_.channels != xwb_loop_.channels) {
          rex::apu::XmaFormat fmt;
          fmt.codec = rex::apu::XmaCodec::kXma1;
          fmt.sample_rate = xwb_loop_.sample_rate;
          fmt.channels = xwb_loop_.channels;
          fmt.block_size = kXmaPacketSize;
          if (!xma_dec_.Open(fmt)) return false;
          src_sample_rate_ = xwb_loop_.sample_rate;
          src_channels_ = xwb_loop_.channels;
          resampler_.Reset(src_sample_rate_, kPlayerSampleRate);
        } else {
          xma_dec_.Reset();
        }
      } else {
        xwb_wave_pos_ = 0u;
        xwb_emitted_frames_ = 0u;
        xwb_eof_drained_ = false;
        xwb_has_prev_pkt_ = false;
        xwb_skip_remaining_ = xwb_loop_.duration_samples > 0u ? kXma1PrimingSamples : 0u;
        xma_dec_.Reset();
      }
      continue;
    }

    const XwbWaveSpan& active = xwb_in_intro_ ? xwb_intro_ : xwb_loop_;
    const uint64_t remaining = uint64_t(active.length) - xwb_wave_pos_;
    const size_t want = static_cast<size_t>(std::min<uint64_t>(kXmaPacketSize, remaining));
    xwb_file_.clear();
    xwb_file_.seekg(static_cast<std::streamoff>(active.file_offset + xwb_wave_pos_), std::ios::beg);
    if (!xwb_file_.read(reinterpret_cast<char*>(io_buf_.data()), static_cast<std::streamsize>(want))) {
      return false;
    }
    xwb_wave_pos_ += want;

    const std::span<const uint8_t> pkt_span(io_buf_.data(), want);
    std::vector<uint8_t> cont_pkt;
    std::span<const uint8_t> decode_span = pkt_span;
    // A trailing packet with skip_bits > 16352 (e.g. 0x4000) means "no new frame starts here", not "empty":
    // if the previous packet had a pending frame spilling into this trailer (9 of 86 retail DOA4 BGM waves),
    // rewrite the trailer to carry just those continuation bits + 0x7FFF sentinel so FFmpeg decodes the final
    // frame instead of tripping MAX_FRAMESIZE; skip only when no frame is pending.
    if (xwb_wave_pos_ >= active.length && IsEmptyTrailingXma1Packet(pkt_span)) {
      if (xwb_has_prev_pkt_ && active.channels <= 2u &&
          RewriteTrailingXma1ContinuationPacket(xwb_prev_pkt_, pkt_span, cont_pkt)) {
        decode_span = cont_pkt;
        xwb_has_prev_pkt_ = false;
      } else {
        xwb_has_prev_pkt_ = false;
        continue;
      }
    } else if (want == kXmaPacketSize) {
      std::memcpy(xwb_prev_pkt_.data(), pkt_span.data(), kXmaPacketSize);
      xwb_has_prev_pkt_ = true;
    } else {
      xwb_has_prev_pkt_ = false;
    }

    decode_scratch_.clear();
    bool dec_ok = true;
    std::vector<std::vector<uint8_t>> subpackets;
    if (cont_pkt.empty() && want == kXmaPacketSize && active.channels <= 2u &&
        SplitOversizedXma1Packet(decode_span, subpackets)) {
      for (const auto& sub : subpackets) {
        if (!xma_dec_.DecodePacket(sub, decode_scratch_)) {
          dec_ok = false;
          break;
        }
      }
    } else {
      dec_ok = static_cast<bool>(xma_dec_.DecodePacket(decode_span, decode_scratch_));
    }
    if (!dec_ok) {
      // Tolerate isolated corrupt padding at wave end only if we already looped/decoded; fail hard otherwise.
      if (xwb_wave_pos_ >= active.length) continue;
      return false;
    }
    if (!decode_scratch_.empty() && active.channels > 0u) {
      const size_t frames = decode_scratch_.size() / active.channels;
      EmitTrimmedXwbFrames(decode_scratch_.data(), frames, active.channels, active.duration_samples,
                           xwb_skip_remaining_, xwb_emitted_frames_, raw_stereo, out_frames);
      if (out_frames > 0u) return true;
    }
  }
  return false;
}

bool JukeboxPlayer::DecodeMp3Chunk(std::vector<float>& raw_stereo, size_t& out_frames) {
  raw_stereo.clear();
  out_frames = 0u;
  uint32_t detected_sr = src_sample_rate_;
  uint32_t detected_ch = 0u;
  bool wrapped_this_call = false;

  for (int guard = 0; guard < 16; ++guard) {
    if (mp3_pos_ >= mp3_audio_end_) {
      if (wrapped_this_call || !mp3_decoded_any_in_pass_) return false;
      wrapped_this_call = true;
      mp3_pos_ = mp3_audio_start_;
      mp3_decoded_any_in_pass_ = false;
      mp3_dec_.Reset();
      mp3_file_.clear();
      mp3_file_.seekg(static_cast<std::streamoff>(mp3_audio_start_), std::ios::beg);
      if (!mp3_file_) return false;
    }

    const uint64_t remaining = mp3_audio_end_ - mp3_pos_;
    const size_t want = static_cast<size_t>(std::min<uint64_t>(kMp3ChunkBytes, remaining));
    mp3_file_.clear();
    mp3_file_.seekg(static_cast<std::streamoff>(mp3_pos_), std::ios::beg);
    if (!mp3_file_.read(reinterpret_cast<char*>(io_buf_.data()), static_cast<std::streamsize>(want))) {
      return false;
    }
    mp3_pos_ += want;
    const bool is_last_chunk = (mp3_pos_ >= mp3_audio_end_);

    decode_scratch_.clear();
    auto res = mp3_dec_.DecodeBytes(std::span<const uint8_t>(io_buf_.data(), want),
                                    decode_scratch_, detected_sr, detected_ch);
    if (!res) {
      if (is_last_chunk && mp3_decoded_any_in_pass_) {
        continue;
      }
      return false;
    }
    if (!decode_scratch_.empty() && detected_ch > 0u) {
      const size_t frames = decode_scratch_.size() / detected_ch;
      if (frames > 0u) {
        if (detected_sr > 0u && detected_sr != src_sample_rate_) {
          src_sample_rate_ = detected_sr;
          resampler_.Reset(src_sample_rate_, kPlayerSampleRate);
        }
        mp3_decoded_any_in_pass_ = true;
        AppendAsStereo(decode_scratch_.data(), frames, detected_ch, raw_stereo);
        out_frames = frames;
        return true;
      }
    }
  }
  return false;
}

bool JukeboxPlayer::DecodeRawChunk(std::vector<float>& raw_stereo, size_t& out_frames) {
  switch (open_format_) {
    case AudioFormat::kDoa4Xwb:
      return DecodeXwbChunk(raw_stereo, out_frames);
    case AudioFormat::kAdx: {
      raw_stereo.resize(kDecodeBatchFrames * 2u);
      size_t got = adx_dec_.ReadStereoFloat(raw_stereo.data(), kDecodeBatchFrames, true);
      if (got == 0u) {
        // Non-looping ADX tracks reach EOF under ReadStereoFloat(..., true); wrap cleanly to start.
        adx_dec_.Reset();
        got = adx_dec_.ReadStereoFloat(raw_stereo.data(), kDecodeBatchFrames, true);
      }
      if (got == 0u) return false;
      raw_stereo.resize(got * 2u);
      out_frames = got;
      return true;
    }
    case AudioFormat::kMp3:
      return DecodeMp3Chunk(raw_stereo, out_frames);
    case AudioFormat::kWav: {
      raw_stereo.resize(kDecodeBatchFrames * 2u);
      const size_t got = wav_dec_.ReadStereoFloat(raw_stereo.data(), kDecodeBatchFrames, true);
      if (got == 0u) return false;
      raw_stereo.resize(got * 2u);
      out_frames = got;
      return true;
    }
    case AudioFormat::kOpus: {
      raw_stereo.resize(kDecodeBatchFrames * 2u);
      const size_t got = opus_dec_.ReadStereoFloat(raw_stereo.data(), kDecodeBatchFrames, true);
      if (got == 0u) return false;
      raw_stereo.resize(got * 2u);
      out_frames = got;
      return true;
    }
  }
  return false;
}

bool JukeboxPlayer::FillResampledFrames(size_t max_frames, std::vector<float>& out_stereo,
                                        size_t& out_frames) {
  out_stereo.resize(max_frames * 2u);
  out_frames = 0u;
  int empty_guard = 0;

  while (out_frames < max_frames) {
    const size_t pending_total = pending_raw_.size() / 2u;
    if (pending_raw_pos_ >= pending_total) {
      size_t decoded_frames = 0u;
      if (!DecodeRawChunk(pending_raw_, decoded_frames) || decoded_frames == 0u) {
        return out_frames > 0u;
      }
      pending_raw_pos_ = 0u;
    }

    const size_t avail_in = (pending_raw_.size() / 2u) - pending_raw_pos_;
    size_t consumed = 0u;
    const size_t produced = resampler_.Process(
        pending_raw_.data() + pending_raw_pos_ * 2u, avail_in,
        out_stereo.data() + out_frames * 2u, max_frames - out_frames, &consumed);
    pending_raw_pos_ += consumed;
    out_frames += produced;

    if (produced == 0u && consumed == 0u) {
      if (++empty_guard > 8) return out_frames > 0u;
    } else {
      empty_guard = 0;
    }
  }

  out_stereo.resize(out_frames * 2u);
  return true;
}

}  // namespace doa4::jukebox
