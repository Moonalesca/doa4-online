// Pure, SDK-free RFC 7845 Ogg Opus encoder & sample-accurate looping decoder for DOA4's Jukebox.
// Powered by vendored Xiph.Org libopus 1.5.2 (BSD 3-Clause, third_party/opus/).
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

struct OpusEncoder;
struct OpusDecoder;

namespace doa4::jukebox::opus {

inline constexpr uint32_t kOpusSampleRate = 48000u;
inline constexpr uint32_t kOpusChannels = 2u;
inline constexpr uint32_t kOpusFrameSamples = 960u;    // 20 ms @ 48 kHz
inline constexpr int kDefaultBitrateBps = 96000;       // 96 kbps stereo VBR (transparent music)
inline constexpr int kDefaultComplexity = 10;          // Maximum psychoacoustic quality

// Converts a frame index/count from `src_sample_rate` to Opus's native 48,000 Hz sample rate.
uint32_t ScaleFramesTo48k(uint64_t frames, uint32_t src_sample_rate) noexcept;

// High-quality 24-tap Blackman-Harris windowed-sinc streaming stereo resampler.
// Used when converting 44.1 kHz / other source tracks to native 48 kHz prior to Opus encoding.
class SincStereoResampler {
 public:
  void Reset(uint32_t src_rate, uint32_t dst_rate = kOpusSampleRate);

  // Appends interleaved stereo float frames and produces resampled frames into `out_stereo`.
  void Process(const float* in_stereo, size_t in_frames, std::vector<float>& out_stereo);

  // Flushes the final kernel tail so total output frames match round(total_in * dst_rate / src_rate).
  void Flush(std::vector<float>& out_stereo);

  uint64_t total_in_frames() const noexcept { return total_in_; }
  uint64_t total_out_frames() const noexcept { return total_out_; }

 private:
  void EmitAvailable(std::vector<float>& out_stereo, bool flushing, uint64_t max_out);

  uint32_t src_rate_ = kOpusSampleRate;
  uint32_t dst_rate_ = kOpusSampleRate;
  double step_ = 1.0;
  double cutoff_ = 0.96;
  double src_pos_ = 0.0;
  uint64_t buf_start_idx_ = 0;  // Logical input sample index of buf_[0] (shifted by kHalfTaps)
  std::vector<float> buf_;      // Interleaved stereo sliding window
  std::vector<float> phase_table_;  // (kPolyPhases + 1) * (2 * kHalfTaps) precomputed sinc kernels
  uint64_t total_in_ = 0;
  uint64_t total_out_ = 0;
};

struct WriteOptions {
  uint32_t input_sample_rate = kOpusSampleRate;
  uint32_t input_channels = kOpusChannels;
  int bitrate_bps = kDefaultBitrateBps;
  int complexity = kDefaultComplexity;
  uint32_t serial_number = 0x34414F44u;  // "DOA4"
  uint32_t loop_start_48k = 0;
  uint32_t loop_end_48k = 0;
  std::string title;
  std::string artist;
  std::string album;
};

// Streaming RFC 7845 Ogg Opus (.opus) file writer.
// Automatically resamples non-48 kHz input via SincStereoResampler, writes standard OpusHead
// and OpusTags (including LOOPSTART / LOOPLENGTH), and sets exact EOS granule end-trimming.
class OpusFileWriter {
 public:
  OpusFileWriter() = default;
  ~OpusFileWriter();

  OpusFileWriter(const OpusFileWriter&) = delete;
  OpusFileWriter& operator=(const OpusFileWriter&) = delete;

  bool Open(const std::filesystem::path& path, const WriteOptions& opts);
  // Feeds interleaved PCM float samples of `opts.input_channels` channels at `opts.input_sample_rate`.
  bool WriteFloat(const float* interleaved, size_t frames);
  // Flushes resampler + encoder lookahead, writes EOS page with exact granule trim, and closes file.
  // Returns true on success and stores exact 48 kHz frame count in `out_total_frames_48k` (if non-null).
  bool Finish(uint32_t* out_total_frames_48k = nullptr);
  void Abort();

 private:
  bool EncodeStereo48k(const float* stereo, size_t frames);
  bool EncodeCurrentFrame();
  bool PushOggPacket(const uint8_t* data, size_t len, int64_t granule_pos, bool force_flush);
  bool FlushOggPage(uint8_t header_type, int64_t granule_pos);
  bool WriteSinglePacketPage(const uint8_t* data, size_t len, uint8_t header_type,
                             int64_t granule_pos);

  std::ofstream ofs_;
  OpusEncoder* enc_ = nullptr;
  WriteOptions opts_{};
  uint16_t pre_skip_ = 0;
  uint32_t page_seq_ = 0;
  int64_t encoded_granule_ = 0;
  uint64_t total_frames_48k_ = 0;

  SincStereoResampler resampler_{};
  std::vector<float> stereo_in_scratch_;
  std::vector<float> resampled_scratch_;
  std::vector<float> frame_buf_;
  size_t frame_fill_ = 0;
  std::vector<uint8_t> pkt_scratch_;

  // Current Ogg page staging buffer (keeps every packet intact within a single page).
  std::vector<uint8_t> page_segs_;
  std::vector<uint8_t> page_body_;
  uint32_t page_pkt_count_ = 0;
  int64_t page_granule_ = 0;
};

// Streaming RFC 7845 Ogg Opus (.opus) file decoder with sample-accurate, click-free looping.
// Always outputs 48,000 Hz interleaved stereo float PCM.
class OpusStreamDecoder {
 public:
  OpusStreamDecoder() = default;
  ~OpusStreamDecoder();

  OpusStreamDecoder(const OpusStreamDecoder&) = delete;
  OpusStreamDecoder& operator=(const OpusStreamDecoder&) = delete;

  // Opens an Ogg Opus file and builds a compact Ogg page seek index.
  // If `override_loop_end > override_loop_start`, overrides embedded OpusTags LOOPSTART/LOOPLENGTH.
  bool Open(const std::filesystem::path& path, uint32_t override_loop_start_48k = 0,
            uint32_t override_loop_end_48k = 0);
  void Close();
  bool Reset();

  // Reads up to `max_frames` 48 kHz stereo float frames into `out_interleaved`.
  // When `loop` is true, seamlessly wraps at loop_end -> loop_start (or total_frames -> 0) using
  // RFC 7845 80 ms Opus pre-roll so there is zero click or timing drift.
  size_t ReadStereoFloat(float* out_interleaved, size_t max_frames, bool loop);

  bool is_open() const noexcept { return open_; }
  uint32_t sample_rate() const noexcept { return kOpusSampleRate; }
  uint32_t channels() const noexcept { return kOpusChannels; }
  uint32_t total_frames() const noexcept { return total_frames_; }
  uint32_t loop_start() const noexcept { return loop_start_; }
  uint32_t loop_end() const noexcept { return loop_end_; }

 private:
  struct PageEntry {
    uint64_t offset = 0;
    int64_t granule_pos = -1;
    uint32_t header_size = 0;
    uint32_t body_size = 0;
    bool continued = false;
    bool eos = false;
  };

  bool SeekToFrame(uint64_t target_frame);
  bool LoadPagePackets(size_t page_idx);
  bool DecodeNextPacket();

  std::ifstream ifs_;
  OpusDecoder* dec_ = nullptr;
  bool open_ = false;
  uint32_t serial_number_ = 0;
  uint16_t pre_skip_ = 0;
  float output_gain_linear_ = 1.0f;
  uint32_t total_frames_ = 0;
  uint32_t loop_start_ = 0;
  uint32_t loop_end_ = 0;

  std::vector<PageEntry> audio_pages_;
  size_t cur_page_idx_ = 0;
  std::vector<std::vector<uint8_t>> page_packets_;
  size_t cur_pkt_in_page_ = 0;
  std::vector<uint8_t> partial_pkt_;
  bool have_partial_pkt_ = false;

  int64_t decoder_granule_ = 0;
  int64_t discard_until_granule_ = 0;
  uint64_t cur_frame_ = 0;  // 0-based logical 48 kHz frame (granule - pre_skip_)

  std::vector<float> pcm_buf_;
  size_t pcm_pos_ = 0;
  size_t pcm_frames_ = 0;
  std::vector<float> decode_tmp_;
};

}  // namespace doa4::jukebox::opus
