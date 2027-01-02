#include "doa4_jukebox_adx.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace doa4::jukebox::adx {

namespace {

constexpr uint32_t kBlockSamples = 32u;
constexpr uint32_t kBlockBytesPerChannel = 18u;
constexpr uint32_t kMinHeaderBytes = 0x14u;
constexpr uint32_t kLoopHeaderEnd = 0x2Cu;
constexpr uint32_t kMaxSampleRate = 384000u;
constexpr uint8_t kEncryptedFlag = 0x08u;

constexpr double kPi = 3.1415926535897932384626433832795;
constexpr double kSqrt2 = 1.4142135623730950488016887242097;

uint16_t LoadBe16(const uint8_t* p) {
  return uint16_t((uint16_t(p[0]) << 8) | uint16_t(p[1]));
}

uint32_t LoadBe32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

int32_t SignExtend4(uint8_t nibble) {
  return (nibble & 0x08u) ? (int32_t(nibble) - 16) : int32_t(nibble);
}

}  // namespace

std::optional<Header> ParseHeader(std::span<const uint8_t> bytes) {
  if (bytes.size() < kMinHeaderBytes) return std::nullopt;
  const uint8_t* p = bytes.data();
  if (p[0] != 0x80u || p[1] != 0x00u) return std::nullopt;

  const uint32_t copyright_offset = LoadBe16(p + 0x02);
  const uint32_t data_offset = copyright_offset + 4u;
  if (data_offset < kMinHeaderBytes) return std::nullopt;

  const uint8_t encoding_type = p[0x04];
  const uint8_t block_size = p[0x05];
  const uint8_t sample_bitdepth = p[0x06];
  const uint8_t channels = p[0x07];
  const uint32_t sample_rate = LoadBe32(p + 0x08);
  const uint32_t total_samples = LoadBe32(p + 0x0C);
  const uint16_t highpass_freq = LoadBe16(p + 0x10);
  const uint8_t version = p[0x12];
  const uint8_t flags = p[0x13];

  if (encoding_type != 3u || block_size != kBlockBytesPerChannel || sample_bitdepth != 4u) {
    return std::nullopt;
  }
  if (channels != 1u && channels != 2u) return std::nullopt;
  if (sample_rate == 0u || sample_rate > kMaxSampleRate) return std::nullopt;
  if (version != 3u) return std::nullopt;
  if ((flags & kEncryptedFlag) != 0u) return std::nullopt;

  Header hdr;
  hdr.data_offset = data_offset;
  hdr.sample_rate = sample_rate;
  hdr.total_samples = total_samples;
  hdr.highpass_freq = highpass_freq;
  hdr.channels = channels;
  hdr.version = version;

  if (bytes.size() >= kLoopHeaderEnd && data_offset >= kLoopHeaderEnd) {
    const uint32_t loop_flag = LoadBe32(p + 0x18);
    const uint32_t loop_start = LoadBe32(p + 0x1C);
    const uint32_t loop_end = LoadBe32(p + 0x24);
    if (loop_flag != 0u && loop_end > loop_start &&
        (total_samples == 0u || loop_start < total_samples)) {
      hdr.loop_enabled = true;
      hdr.loop_start_sample = loop_start;
      hdr.loop_end_sample = loop_end;
    }
  }

  return hdr;
}

bool StreamDecoder::Open(const std::filesystem::path& path) {
  Close();

  std::ifstream ifs(path, std::ios::binary | std::ios::ate);
  if (!ifs.is_open()) return false;
  const std::streampos end_pos = ifs.tellg();
  if (end_pos < std::streampos(kMinHeaderBytes)) return false;
  file_size_ = uint64_t(end_pos);

  const size_t prefix_len = size_t(std::min<uint64_t>(file_size_, 64u));
  std::array<uint8_t, 64> prefix{};
  ifs.seekg(0, std::ios::beg);
  if (!ifs.read(reinterpret_cast<char*>(prefix.data()), std::streamsize(prefix_len))) {
    return false;
  }

  const auto parsed = ParseHeader(std::span<const uint8_t>(prefix.data(), prefix_len));
  if (!parsed.has_value()) return false;
  if (uint64_t(parsed->data_offset) > file_size_) return false;

  const uint64_t frame_group_bytes = uint64_t(kBlockBytesPerChannel) * uint64_t(parsed->channels);
  if (parsed->total_samples > 0u && (file_size_ - uint64_t(parsed->data_offset)) < frame_group_bytes) {
    return false;
  }

  file_ = std::move(ifs);
  header_ = *parsed;
  is_open_ = true;

  if (header_.loop_enabled) {
    effective_loop_end_ = (header_.total_samples > 0u)
                              ? std::min(header_.loop_end_sample, header_.total_samples)
                              : header_.loop_end_sample;
    if (effective_loop_end_ <= header_.loop_start_sample) {
      header_.loop_enabled = false;
      effective_loop_end_ = 0u;
    }
  } else {
    effective_loop_end_ = 0u;
  }

  // ADX v3 prediction filter coefficients from highpass cutoff and sample rate.
  if (header_.highpass_freq == 0u) {
    coef1_ = 0;
    coef2_ = 0;
  } else {
    const double ratio =
        std::clamp(double(header_.highpass_freq) / double(header_.sample_rate), 0.0, 0.49);
    const double a = kSqrt2 - std::cos(2.0 * kPi * ratio);
    const double b = kSqrt2 - 1.0;
    const double disc = std::max(0.0, (a + b) * (a - b));
    const double c = (a - std::sqrt(disc)) / b;
    coef1_ = static_cast<int32_t>(std::floor(c * 8192.0));
    coef2_ = static_cast<int32_t>(std::floor(-c * c * 4096.0));
  }

  Reset();
  return true;
}

void StreamDecoder::Close() {
  if (file_.is_open()) file_.close();
  file_size_ = 0;
  is_open_ = false;
  header_ = {};
  effective_loop_end_ = 0;
  coef1_ = 0;
  coef2_ = 0;
  hist1_.fill(0);
  hist2_.fill(0);
  block_stereo_.fill(0.0f);
  current_block_ = 0;
  block_pos_ = kBlockSamples;
  current_sample_ = 0;
  eof_ = true;
}

void StreamDecoder::Reset() {
  hist1_.fill(0);
  hist2_.fill(0);
  block_stereo_.fill(0.0f);
  current_block_ = 0;
  block_pos_ = kBlockSamples;
  current_sample_ = 0;
  eof_ = !is_open_;
}

bool StreamDecoder::DecodeBlockAt(uint32_t block_idx, bool output_to_buffer) {
  if (!is_open_) return false;
  const uint64_t group_bytes = uint64_t(kBlockBytesPerChannel) * uint64_t(header_.channels);
  const uint64_t offset = uint64_t(header_.data_offset) + uint64_t(block_idx) * group_bytes;
  if (offset > file_size_ || group_bytes > file_size_ - offset) return false;

  std::array<uint8_t, kBlockBytesPerChannel * 2u> raw{};
  file_.clear();
  file_.seekg(std::streamoff(offset), std::ios::beg);
  if (!file_.read(reinterpret_cast<char*>(raw.data()), std::streamsize(group_bytes))) {
    return false;
  }

  for (uint8_t ch = 0; ch < header_.channels; ++ch) {
    const uint8_t* blk = raw.data() + size_t(ch) * kBlockBytesPerChannel;
    const int32_t scale = int32_t(LoadBe16(blk) & 0x1FFFu) + 1;
    int32_t h1 = hist1_[ch];
    int32_t h2 = hist2_[ch];
    for (uint32_t i = 0; i < 16u; ++i) {
      const uint8_t byte = blk[2u + i];
      const int32_t nibs[2] = {SignExtend4(uint8_t(byte >> 4)), SignExtend4(uint8_t(byte & 0x0Fu))};
      for (uint32_t k = 0; k < 2u; ++k) {
        const int32_t pred = (coef1_ * h1 + coef2_ * h2) >> 12;
        const int32_t sample = std::clamp(nibs[k] * scale + pred, -32768, 32767);
        h2 = h1;
        h1 = sample;
        if (output_to_buffer) {
          const float f = float(sample) / 32768.0f;
          const uint32_t s_idx = i * 2u + k;
          if (header_.channels == 1u) {
            block_stereo_[s_idx * 2u + 0u] = f;
            block_stereo_[s_idx * 2u + 1u] = f;
          } else {
            block_stereo_[s_idx * 2u + ch] = f;
          }
        }
      }
    }
    hist1_[ch] = h1;
    hist2_[ch] = h2;
  }

  return true;
}

bool StreamDecoder::SeekToLoopStart() {
  if (!is_open_ || !header_.loop_enabled) return false;
  const uint32_t target_block = header_.loop_start_sample / kBlockSamples;
  const uint32_t target_pos = header_.loop_start_sample % kBlockSamples;

  // Prime filter history from the immediately preceding block so wrapped playback
  // matches pass 1 sample-for-sample at the loop boundary.
  hist1_.fill(0);
  hist2_.fill(0);
  if (target_block > 0u) {
    if (!DecodeBlockAt(target_block - 1u, false)) {
      hist1_.fill(0);
      hist2_.fill(0);
    }
  }
  if (!DecodeBlockAt(target_block, true)) {
    eof_ = true;
    return false;
  }
  current_block_ = target_block + 1u;
  block_pos_ = target_pos;
  current_sample_ = header_.loop_start_sample;
  eof_ = false;
  return true;
}

size_t StreamDecoder::ReadStereoFloat(float* interleaved_out, size_t max_frames, bool loop) {
  if (!is_open_ || !interleaved_out || max_frames == 0u || eof_) return 0u;

  const bool use_loop = loop && header_.loop_enabled && effective_loop_end_ > header_.loop_start_sample;
  size_t written = 0u;
  bool wrapped_without_progress = false;

  while (written < max_frames) {
    if (use_loop && current_sample_ >= effective_loop_end_) {
      if (wrapped_without_progress) break;
      if (!SeekToLoopStart()) break;
      wrapped_without_progress = true;
      continue;
    }
    if (!use_loop && header_.total_samples > 0u && current_sample_ >= header_.total_samples) {
      eof_ = true;
      break;
    }

    if (block_pos_ >= kBlockSamples) {
      if (!DecodeBlockAt(current_block_, true)) {
        if (use_loop && !wrapped_without_progress && SeekToLoopStart()) {
          wrapped_without_progress = true;
          continue;
        }
        eof_ = true;
        break;
      }
      ++current_block_;
      block_pos_ = 0u;
    }

    size_t avail = kBlockSamples - block_pos_;
    if (use_loop) {
      avail = std::min<size_t>(avail, size_t(effective_loop_end_ - uint32_t(current_sample_)));
    } else if (header_.total_samples > 0u) {
      avail = std::min<size_t>(avail, size_t(header_.total_samples - uint32_t(current_sample_)));
    }
    const size_t take = std::min(avail, max_frames - written);
    for (size_t i = 0; i < take; ++i) {
      interleaved_out[(written + i) * 2u + 0u] = block_stereo_[(block_pos_ + i) * 2u + 0u];
      interleaved_out[(written + i) * 2u + 1u] = block_stereo_[(block_pos_ + i) * 2u + 1u];
    }
    block_pos_ += uint32_t(take);
    current_sample_ += take;
    written += take;
    if (take > 0u) wrapped_without_progress = false;
  }

  return written;
}

}  // namespace doa4::jukebox::adx
