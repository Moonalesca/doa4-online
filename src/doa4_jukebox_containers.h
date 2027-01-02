// Pure, SDK-free audio container parsers & WAV PCM16 writer/reader:
//   - CRI AFS archive table parser (DOA2U / DOA3)
//   - Xbox 360 big-endian XWB wavebank header parser (v23 DOA4 / v40 DOAX2 / v42+)
//   - MP3 ID3v2.2 / v2.3 / v2.4 + ID3v1 tag parser (DOAX2)
//   - PCM16 WAV writer and streaming stereo float loop reader
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::jukebox::containers {

struct AfsEntry {
  uint32_t offset = 0;
  uint32_t size = 0;
  std::string name;
};

using ReadAtFn = std::function<bool(uint64_t off, void* dst, size_t n)>;

bool ParseAfsTable(const ReadAtFn& read_at, uint64_t file_size, std::vector<AfsEntry>& out);

struct XwbEntry {
  uint32_t play_offset = 0;
  uint32_t play_length = 0;
  // Raw wavebank loop region fields (v23 XMA1 stores bit/scaled units; v40+ stores sample units).
  uint32_t loop_start = 0;
  uint32_t loop_length = 0;
  uint32_t sample_rate = 0;
  uint32_t duration_samples = 0;
  uint8_t channels = 0;
  uint8_t format_tag = 0;
};

struct XwbInfo {
  uint32_t version = 0;
  uint32_t data_segment_offset = 0;
  std::vector<XwbEntry> entries;
};

// Parses a big-endian Xbox 360 XWB ("DNBW") wavebank header.
// Supports segment start offset 8 (version < 42) and 12 (version >= 42),
// and MiniWaveFormat 1-bit format tag (version < 34, e.g. DOA4 v23) and
// 2-bit format tag (version >= 34, e.g. DOAX2 v40).
std::optional<XwbInfo> ParseXwbHeader(const ReadAtFn& read_at, uint64_t file_size);

struct Id3Tags {
  std::string artist;
  std::string title;
  // Total bytes of the leading ID3v2 tag (header + body + optional v2.4 footer), 0 if none.
  size_t id3v2_size = 0;
};

Id3Tags ParseId3Tags(std::span<const uint8_t> head, std::span<const uint8_t> tail);

bool WriteWavPcm16(const std::filesystem::path& path, const int16_t* pcm, size_t frames,
                   uint32_t sample_rate, uint32_t channels);

class WavStreamReader {
 public:
  WavStreamReader() = default;
  ~WavStreamReader() = default;
  WavStreamReader(const WavStreamReader&) = delete;
  WavStreamReader& operator=(const WavStreamReader&) = delete;
  WavStreamReader(WavStreamReader&&) noexcept = default;
  WavStreamReader& operator=(WavStreamReader&&) noexcept = default;

  bool Open(const std::filesystem::path& path, uint32_t loop_start, uint32_t loop_end);
  void Close();
  bool is_open() const { return is_open_; }
  uint32_t sample_rate() const { return sample_rate_; }
  uint32_t channels() const { return channels_; }
  uint32_t total_frames() const { return total_frames_; }

  size_t ReadStereoFloat(float* out, size_t max_frames, bool loop);
  void Reset();

 private:
  std::ifstream file_;
  bool is_open_ = false;
  uint64_t data_offset_ = 0;
  uint32_t sample_rate_ = 0;
  uint32_t channels_ = 0;
  uint32_t total_frames_ = 0;
  uint32_t loop_start_ = 0;
  uint32_t loop_end_ = 0;
  uint32_t current_frame_ = 0;
  bool eof_ = true;
};

}  // namespace doa4::jukebox::containers
