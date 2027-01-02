// Lock-free SPSC streaming stereo float BGM player for DOA4's Jukebox.
// Supports DOA4 XWB v23 (XMA1 intro+loop), DOA2U/DOA3 ADX v3, DOAX2 MP3, and DOAX2 WAV.
#pragma once

#include <array>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <mutex>
#include <optional>
#include <span>
#include <thread>
#include <vector>

#ifdef DOA4_JUKEBOX_HOST_TEST
namespace rex::apu {
enum class XmaCodec { kXma1, kXma2 };
struct XmaFormat {
  XmaCodec codec = XmaCodec::kXma1;
  uint32_t sample_rate = 0;
  uint32_t channels = 0;
  uint32_t block_size = 0;
};
class XmaStreamDecoder {
 public:
  bool Open(const XmaFormat& fmt) {
    channels_ = fmt.channels ? fmt.channels : 2u;
    open_ = true;
    return true;
  }
  void Reset() {}
  bool DecodePacket(std::span<const uint8_t>, std::vector<float>& out) {
    if (!open_) return false;
    out.assign(512u * channels_, 0.1f);
    return true;
  }
  void DrainEof(std::vector<float>&) {}

 private:
  uint32_t channels_ = 2u;
  bool open_ = false;
};
class Mp3StreamDecoder {
 public:
  bool Open() { return false; }
  void Reset() {}
  bool DecodeBytes(std::span<const uint8_t>, std::vector<float>&, uint32_t&, uint32_t&) {
    return false;
  }
};
}  // namespace rex::apu
#else
#include <rex/apu/audio_decode.h>
#endif

#include "doa4_jukebox_adx.h"
#include "doa4_jukebox_catalog.h"
#include "doa4_jukebox_containers.h"
#include "doa4_jukebox_loudness.h"
#include "doa4_jukebox_opus.h"

namespace doa4::jukebox {

inline constexpr uint32_t kPlayerSampleRate = 48000u;
inline constexpr size_t kPlayerRingFrames = 8192u;  // Power of 2; ~170.7 ms @ 48 kHz
inline constexpr size_t kPlayerFadeFrames = 1200u;  // 25 ms @ 48 kHz linear fade-in/out
inline constexpr size_t kPlayerPlanarChannelSamples = 256u;
inline constexpr size_t kPlayerPlanarFrameSamples = 6u * kPlayerPlanarChannelSamples;  // 1536

// Converts DOA4 bgm_stream.xsb volume byte (0..255) to the retail XACT linear gain at
// bgmVolume=100 and cue volume=1.0:
//   bankRec[0].vol (0.21) * tbl[180]^2 (doa4_sound.xgs Default=180 * Music=180) * tbl[xsb_vol],
// where tbl[k] = 10^(6/20) * (k/255)^2 (exact match to DAT_8203b0d8 / DAT_8203bca8).
float Doa4XsbVolumeToLinear(uint8_t xsb_vol) noexcept;

// Splits a single-stream 2048-byte XMA1 packet containing > 60 subframes (e.g. quiet intros/outros
// like DOA4's bgm_amazing) into valid sub-packets of <= 60 frames each so FFmpeg's 64-frame
// xma_decode_packet buffer never overflows. Returns false when no split is needed.
bool SplitOversizedXma1Packet(std::span<const uint8_t> pkt,
                              std::vector<std::vector<uint8_t>>& out_subpackets);

// Retail XAudio XMA1 priming delay (0x180 = 384 samples skipped at the start of every wave).
inline constexpr uint32_t kXma1PrimingSamples = 384u;
inline constexpr uint32_t kXmaPacketSize = 2048u;

// True when a 2048-byte XMA1 packet has no new frame starting inside it (skip_bits > 16352, e.g. 0x4000 /
// first_frame_offset = 16416 at the end of 9 retail DOA4 bgm_stream.xwb waves including bgm_select intro).
bool IsEmptyTrailingXma1Packet(std::span<const uint8_t> pkt) noexcept;

// Computes how many continuation bits of the final frame from `prev_pkt` spill into `trailer_pkt` (0 when
// `prev_pkt` ended cleanly with no pending cross-packet frame). Handles both frame-body overrun and 1..14 bit
// split 15-bit frame headers.
uint32_t PendingTrailingXma1Bits(std::span<const uint8_t> prev_pkt,
                                 std::span<const uint8_t> trailer_pkt) noexcept;

// When `trailer_pkt` has skip_bits > 16352 (which trips FFmpeg's MAX_FRAMESIZE clamp) AND `prev_pkt` had a
// pending frame spilling into `trailer_pkt`, rewrites `trailer_pkt` into a compact sub-packet carrying those
// exact continuation bits followed by a 0x7FFF end-of-packet sentinel. Returns false when no frame is pending
// (so the caller should skip the empty trailer packet).
bool RewriteTrailingXma1ContinuationPacket(std::span<const uint8_t> prev_pkt,
                                           std::span<const uint8_t> trailer_pkt,
                                           std::vector<uint8_t>& out_pkt);

// Skips leading XMA1 encoder priming samples (`skip_remaining`) and trims trailing encoder padding past
// `duration_samples` (when non-zero), appending kept stereo frames to `raw_stereo` and adding to `out_frames`.
void EmitTrimmedXwbFrames(const float* src, size_t frames, uint32_t channels, uint32_t duration_samples,
                          uint32_t& skip_remaining, uint64_t& emitted_frames,
                          std::vector<float>& raw_stereo, size_t& out_frames);

struct PlaybackTiming {
  double position_sec = 0.0;
  double duration_sec = 0.0;
  bool active = false;
};

class JukeboxPlayer {
 public:
  using ActiveChangedFn = void (*)(bool active);
  using OpenFailedFn = std::function<void()>;

  JukeboxPlayer() = default;
  ~JukeboxPlayer();

  JukeboxPlayer(const JukeboxPlayer&) = delete;
  JukeboxPlayer& operator=(const JukeboxPlayer&) = delete;
  JukeboxPlayer(JukeboxPlayer&&) = delete;
  JukeboxPlayer& operator=(JukeboxPlayer&&) = delete;

  // Optional lock-free notification invoked whenever IsHostTrackActive() transitions.
  // Invoked under internal command mutex (never on the audio thread); must not call back into this player.
  void SetActiveChangedCallback(ActiveChangedFn fn) noexcept {
    std::lock_guard<std::mutex> lk(cmd_mu_);
    active_changed_cb_ = fn;
  }

  void Start();
  // Stops decoder thread and closes all open files/decoders.
  // Callers must clear IAudioSystem::SetHostMixCallback(nullptr) BEFORE calling Shutdown().
  void Shutdown();

  // Queues playback of `track`. Returns false immediately if the track is unavailable.
  // On background open/decode failure, clears IsHostTrackActive() and invokes `on_open_failed`.
  bool Play(const TrackInfo& track, const std::filesystem::path& game_root,
            OpenFailedFn on_open_failed = {});

  // Stops playback (with 25 ms fade-out when `fade_out` is true).
  void Stop(bool fade_out);

  // Synchronously closes any open streaming file handles belonging to `game` on the decoder
  // thread before an atomic music-folder swap (Game::kCount releases all games).
  void ReleaseFilesForGame(Game game);
  // Atomically blocks new Play() calls for `game` under `cmd_mu_` and synchronously releases
  // any open/queued handles for `game` (paired with EndGameSwap).
  void BeginGameSwap(Game game);
  void EndGameSwap(Game game);

  // Lock-free state queries and live gain controls.
  bool IsHostTrackActive() const noexcept { return host_active_.load(std::memory_order_acquire); }
  PlaybackTiming GetTiming() const noexcept;
  void SetGuestBgmVolume(float vol) noexcept {
    const float clean = (vol >= 0.0f && vol <= 4.0f) ? vol : 0.0f;
    guest_bgm_vol_.store(clean, std::memory_order_relaxed);
  }
  void SetMuted(bool muted) noexcept { muted_.store(muted, std::memory_order_relaxed); }

  // Called on AudioSystem's mixing thread. Zero allocations, zero locks.
  // Mixes interleaved stereo frames into planar FL [0..255] and FR [256..511].
  // Returns true only when an active slot mixed audio into `planar`.
  bool MixIntoPlanar(std::span<float, kPlayerPlanarFrameSamples> planar) noexcept;

 private:
  static constexpr size_t kNumGames = static_cast<size_t>(Game::kCount);
  static constexpr uint32_t kRingSlots = 2u;
  static constexpr uint32_t kNoRing = 0xFFu;
  static constexpr size_t kRingMask = kPlayerRingFrames - 1u;

  struct RingSlot {
    std::array<float, kPlayerRingFrames * 2u> data{};
    alignas(64) std::atomic<size_t> write_pos{0};
    alignas(64) std::atomic<size_t> read_pos{0};
    std::atomic<bool> fade_out_req{false};
    std::atomic<bool> fade_out_done{false};
    alignas(64) std::atomic<uint64_t> frames_mixed{0};
    std::atomic<uint64_t> total_frames_48k{0};
    std::atomic<uint64_t> loop_start_48k{0};
    std::atomic<uint64_t> loop_end_48k{0};
    float track_gain = 1.0f;
    // Audio-thread-owned ramp state (reset by decoder thread before slot is published).
    float fade_env = 0.0f;
    float last_l = 0.0f;
    float last_r = 0.0f;
  };

  struct PlayCmd {
    TrackInfo track;
    std::filesystem::path game_root;
    OpenFailedFn on_open_failed;
    uint64_t seq = 0;
  };

  struct StopCmd {
    bool fade_out = false;
    uint64_t seq = 0;
  };

  struct XwbWaveSpan {
    uint64_t file_offset = 0;
    uint32_t length = 0;
    uint32_t sample_rate = 0;
    uint32_t duration_samples = 0;
    uint8_t channels = 0;
  };

  void SetHostActiveLocked(bool active) noexcept;
  void SetDecoderTrackOpen(bool open, Game game) noexcept;
  bool HasPendingReleaseLocked(Game game) const noexcept;
  bool AnyPendingReleaseLocked() const noexcept;
  bool IsGameSwappingLocked(Game game) const noexcept;
  void ReleaseFilesLocked(std::unique_lock<std::mutex>& lk, Game game);
  void DecoderMain();
  bool WaitForFadeOut(uint32_t slot_idx, uint64_t observed_cmd_gen);
  void WaitForReaderDrain(uint32_t slot_idx) noexcept;
  void ClearActiveSlot();

  bool OpenTrack(const TrackInfo& track, const std::filesystem::path& game_root);
  bool OpenDoa4Xwb(const TrackInfo& track, const std::filesystem::path& game_root);
  bool OpenAdx(const TrackInfo& track);
  bool OpenMp3(const TrackInfo& track);
  bool OpenWav(const TrackInfo& track);
  bool OpenOpus(const TrackInfo& track);
  void CloseCurrentTrack();

  // Decodes up to `max_frames` stereo 48 kHz frames into `out_stereo`.
  // Returns false on unrecoverable read/decode error.
  bool FillResampledFrames(size_t max_frames, std::vector<float>& out_stereo, size_t& out_frames);
  bool DecodeRawChunk(std::vector<float>& raw_stereo, size_t& out_frames);
  bool DecodeXwbChunk(std::vector<float>& raw_stereo, size_t& out_frames);
  bool DecodeMp3Chunk(std::vector<float>& raw_stereo, size_t& out_frames);

  std::array<RingSlot, kRingSlots> rings_{};
  std::atomic<uint32_t> active_ring_{kNoRing};
  std::atomic<uint32_t> in_mix_slot_{0};  // 0 = idle, slot_idx + 1 = audio thread reading slot

  std::atomic<bool> host_active_{false};
  std::atomic<float> guest_bgm_vol_{0.8f};
  std::atomic<bool> muted_{false};
  ActiveChangedFn active_changed_cb_ = nullptr;

  // Audio-thread-owned volume slew state (prevents clicks on mute toggle / pause ducking).
  float applied_vol_ = 0.0f;

  // Command channel (never touched on the audio thread).
  mutable std::mutex cmd_mu_;
  std::condition_variable cv_;
  std::condition_variable done_cv_;
  bool running_ = false;
  bool stop_thread_ = false;
  uint64_t cmd_gen_ = 0;
  std::optional<PlayCmd> pending_play_;
  std::optional<StopCmd> pending_stop_;
  std::array<uint64_t, kNumGames> release_req_seq_{};
  std::array<uint64_t, kNumGames> release_ack_seq_{};
  std::array<uint32_t, kNumGames> swapping_count_{};
  bool decoder_track_open_ = false;
  Game decoder_open_game_ = Game::kDoa4;
  std::thread decoder_thread_;

  // Decoder-thread-owned active stream state.
  bool track_open_ = false;
  Game open_game_ = Game::kDoa4;
  AudioFormat open_format_ = AudioFormat::kDoa4Xwb;
  std::string open_track_id_;
  OpenFailedFn open_failed_cb_;
  uint32_t next_slot_hint_ = 0u;
  uint32_t src_sample_rate_ = 48000u;
  uint32_t src_channels_ = 2u;
  loudness::StereoResampler resampler_{};

  // Scratch buffers reused on decoder thread.
  std::vector<float> pending_raw_;
  size_t pending_raw_pos_ = 0;
  std::vector<float> decode_scratch_;
  std::vector<float> resampled_scratch_;
  std::vector<uint8_t> io_buf_;

  // Format-specific handles (decoder thread only).
  std::ifstream xwb_file_;
  bool xwb_has_intro_ = false;
  bool xwb_in_intro_ = false;
  XwbWaveSpan xwb_intro_{};
  XwbWaveSpan xwb_loop_{};
  uint64_t xwb_wave_pos_ = 0;
  uint32_t xwb_skip_remaining_ = 0;
  uint64_t xwb_emitted_frames_ = 0;
  bool xwb_eof_drained_ = false;
  std::array<uint8_t, kXmaPacketSize> xwb_prev_pkt_{};
  bool xwb_has_prev_pkt_ = false;
  rex::apu::XmaStreamDecoder xma_dec_;

  adx::StreamDecoder adx_dec_;

  std::ifstream mp3_file_;
  uint64_t mp3_audio_start_ = 0;
  uint64_t mp3_audio_end_ = 0;
  uint64_t mp3_pos_ = 0;
  bool mp3_decoded_any_in_pass_ = false;
  rex::apu::Mp3StreamDecoder mp3_dec_;

  containers::WavStreamReader wav_dec_;
  opus::OpusStreamDecoder opus_dec_;
};

}  // namespace doa4::jukebox
