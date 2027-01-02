// Pure, SDK-free CRI ADX v3 header parser and streaming stereo float decoder.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <span>

namespace doa4::jukebox::adx {

struct Header {
  uint32_t data_offset = 0;
  uint32_t sample_rate = 0;
  uint32_t total_samples = 0;
  uint32_t loop_start_sample = 0;
  uint32_t loop_end_sample = 0;
  uint16_t highpass_freq = 0;
  uint8_t channels = 0;
  uint8_t version = 0;
  bool loop_enabled = false;
};

// Parses a CRI ADX v3 header from a byte prefix (at least 20 bytes; 44+ bytes
// when copyright/data_offset >= 0x2C to include v3 loop fields at 0x18..0x2B).
// Returns std::nullopt for truncated, corrupt, encrypted, or unsupported headers.
std::optional<Header> ParseHeader(std::span<const uint8_t> bytes);

class StreamDecoder {
 public:
  StreamDecoder() = default;
  ~StreamDecoder() = default;
  StreamDecoder(const StreamDecoder&) = delete;
  StreamDecoder& operator=(const StreamDecoder&) = delete;
  StreamDecoder(StreamDecoder&&) noexcept = default;
  StreamDecoder& operator=(StreamDecoder&&) noexcept = default;

  bool Open(const std::filesystem::path& path);
  void Close();
  bool is_open() const { return is_open_; }
  const Header& header() const { return header_; }

  // Decodes up to max_frames interleaved stereo float frames [L, R, ...] in [-1, 1].
  // Mono ADX streams are duplicated to both L and R.
  // Returns frames written (0 at EOF when loop == false or on unrecoverable read error).
  size_t ReadStereoFloat(float* interleaved_out, size_t max_frames, bool loop);

  void Reset();

 private:
  bool DecodeBlockAt(uint32_t block_idx, bool output_to_buffer);
  bool SeekToLoopStart();

  std::ifstream file_;
  uint64_t file_size_ = 0;
  bool is_open_ = false;
  Header header_{};
  uint32_t effective_loop_end_ = 0;
  int32_t coef1_ = 0;
  int32_t coef2_ = 0;
  std::array<int32_t, 2> hist1_{};
  std::array<int32_t, 2> hist2_{};
  std::array<float, 32 * 2> block_stereo_{};
  uint32_t current_block_ = 0;
  uint32_t block_pos_ = 32;
  uint64_t current_sample_ = 0;
  bool eof_ = false;
};

}  // namespace doa4::jukebox::adx
