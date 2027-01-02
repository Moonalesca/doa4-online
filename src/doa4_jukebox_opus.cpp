#include "doa4_jukebox_opus.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstring>
#include <limits>

#include <opus.h>

namespace doa4::jukebox::opus {

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr int kHalfTaps = 12;  // 24-tap Blackman-Harris windowed sinc (-11 .. +12)
constexpr int kTaps = 2 * kHalfTaps;
constexpr int kPolyPhases = 256;  // 256-phase polyphase table (~24 KB, <-108 dB interp error)
constexpr size_t kMaxOpusPacketBytes = 4096u;
constexpr uint32_t kMaxPacketsPerPage = 48u;  // ~0.96 s per Ogg page (fast seek, <0.3% overhead)
constexpr int64_t kOpusPreRollSamples = 3840;  // 80 ms @ 48 kHz (RFC 7845 §4.6)
constexpr int kMaxOpusFrameDecode = 5760;      // 120 ms max Opus packet @ 48 kHz

const std::array<uint32_t, 256>& OggCrcTable() {
  static const std::array<uint32_t, 256> kTable = []() {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256u; ++i) {
      uint32_t r = i << 24;
      for (int b = 0; b < 8; ++b) {
        r = (r & 0x80000000u) ? ((r << 1) ^ 0x04C11DB7u) : (r << 1);
      }
      t[i] = r;
    }
    return t;
  }();
  return kTable;
}

uint32_t ComputeOggCrc(const uint8_t* data, size_t len, uint32_t init = 0u) noexcept {
  const auto& tbl = OggCrcTable();
  uint32_t crc = init;
  for (size_t i = 0; i < len; ++i) {
    crc = (crc << 8) ^ tbl[((crc >> 24) ^ data[i]) & 0xFFu];
  }
  return crc;
}

void StoreLe16(uint8_t* dst, uint16_t v) noexcept {
  dst[0] = static_cast<uint8_t>(v & 0xFFu);
  dst[1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
}

void StoreLe32(uint8_t* dst, uint32_t v) noexcept {
  dst[0] = static_cast<uint8_t>(v & 0xFFu);
  dst[1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  dst[2] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  dst[3] = static_cast<uint8_t>((v >> 24) & 0xFFu);
}

void StoreLe64(uint8_t* dst, uint64_t v) noexcept {
  for (int i = 0; i < 8; ++i) {
    dst[i] = static_cast<uint8_t>((v >> (i * 8)) & 0xFFu);
  }
}

uint16_t LoadLe16(const uint8_t* p) noexcept {
  return static_cast<uint16_t>(uint32_t(p[0]) | (uint32_t(p[1]) << 8));
}

uint32_t LoadLe32(const uint8_t* p) noexcept {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) |
         (uint32_t(p[3]) << 24);
}

int64_t LoadLe64Signed(const uint8_t* p) noexcept {
  uint64_t v = 0u;
  for (int i = 0; i < 8; ++i) {
    v |= uint64_t(p[i]) << (i * 8);
  }
  return static_cast<int64_t>(v);
}

void AppendLe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
}

void AppendString(std::vector<uint8_t>& out, std::string_view s) {
  out.insert(out.end(), s.begin(), s.end());
}

bool ParseUnsignedDecimal(std::string_view s, uint64_t& out) noexcept {
  if (s.empty()) return false;
  uint64_t val = 0u;
  for (char c : s) {
    if (c < '0' || c > '9') return false;
    const uint64_t digit = static_cast<uint64_t>(c - '0');
    if (val > (std::numeric_limits<uint64_t>::max() - digit) / 10u) return false;
    val = val * 10u + digit;
  }
  out = val;
  return true;
}

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(a[i])) !=
        std::tolower(static_cast<unsigned char>(b[i]))) {
      return false;
    }
  }
  return true;
}

void ParseOpusTagsLoop(const uint8_t* data, size_t len, uint32_t& out_loop_start,
                       uint32_t& out_loop_end) {
  if (len < 16u || std::memcmp(data, "OpusTags", 8) != 0) return;
  size_t pos = 8u;
  const uint32_t vendor_len = LoadLe32(data + pos);
  pos += 4u;
  if (vendor_len > len - pos) return;
  pos += vendor_len;
  if (4u > len - pos) return;
  const uint32_t count = LoadLe32(data + pos);
  pos += 4u;

  bool has_start = false;
  bool has_length = false;
  bool has_end = false;
  uint64_t loop_start = 0u;
  uint64_t loop_length = 0u;
  uint64_t loop_end = 0u;

  for (uint32_t i = 0; i < count && pos + 4u <= len; ++i) {
    const uint32_t clen = LoadLe32(data + pos);
    pos += 4u;
    if (clen > len - pos) break;
    const std::string_view entry(reinterpret_cast<const char*>(data + pos), clen);
    pos += clen;
    const size_t eq = entry.find('=');
    if (eq == std::string_view::npos) continue;
    const std::string_view key = entry.substr(0, eq);
    const std::string_view val = entry.substr(eq + 1u);
    uint64_t num = 0u;
    if (EqualsIgnoreCaseAscii(key, "LOOPSTART") && ParseUnsignedDecimal(val, num)) {
      loop_start = num;
      has_start = true;
    } else if (EqualsIgnoreCaseAscii(key, "LOOPLENGTH") && ParseUnsignedDecimal(val, num)) {
      loop_length = num;
      has_length = true;
    } else if (EqualsIgnoreCaseAscii(key, "LOOPEND") && ParseUnsignedDecimal(val, num)) {
      loop_end = num;
      has_end = true;
    }
  }

  if (has_start) {
    uint64_t resolved_end = 0u;
    if (has_length && loop_length > 0u) {
      resolved_end = loop_start + loop_length;
    } else if (has_end && loop_end > loop_start) {
      resolved_end = loop_end;
    }
    if (resolved_end > loop_start && resolved_end <= std::numeric_limits<uint32_t>::max()) {
      out_loop_start = static_cast<uint32_t>(loop_start);
      out_loop_end = static_cast<uint32_t>(resolved_end);
    }
  }
}

bool ReadPagePayloadPackets(std::ifstream& ifs, uint64_t page_offset, uint32_t header_size,
                            uint32_t body_size, std::vector<uint8_t>& partial, bool& have_partial,
                            std::vector<std::vector<uint8_t>>& out_packets) {
  out_packets.clear();
  if (header_size < 27u) return false;
  std::vector<uint8_t> hdr(header_size);
  ifs.clear();
  ifs.seekg(static_cast<std::streamoff>(page_offset), std::ios::beg);
  if (!ifs.read(reinterpret_cast<char*>(hdr.data()), static_cast<std::streamsize>(header_size))) {
    return false;
  }
  const uint8_t seg_count = hdr[26];
  if (header_size != 27u + seg_count) return false;

  std::vector<uint8_t> body(body_size);
  if (body_size > 0u) {
    if (!ifs.read(reinterpret_cast<char*>(body.data()), static_cast<std::streamsize>(body_size))) {
      return false;
    }
  }

  size_t body_pos = 0u;
  for (uint8_t i = 0; i < seg_count; ++i) {
    const uint8_t lace = hdr[27u + i];
    if (body_pos + lace > body.size()) return false;
    if (!have_partial) {
      partial.clear();
      have_partial = true;
    }
    if (lace > 0u) {
      partial.insert(partial.end(), body.begin() + static_cast<std::ptrdiff_t>(body_pos),
                     body.begin() + static_cast<std::ptrdiff_t>(body_pos + lace));
      body_pos += lace;
    }
    if (lace < 255u) {
      out_packets.push_back(std::move(partial));
      partial.clear();
      have_partial = false;
    }
  }
  return true;
}

}  // namespace

uint32_t ScaleFramesTo48k(uint64_t frames, uint32_t src_sample_rate) noexcept {
  if (frames == 0u || src_sample_rate == 0u) return 0u;
  if (src_sample_rate == kOpusSampleRate) {
    return static_cast<uint32_t>(
        std::min<uint64_t>(frames, std::numeric_limits<uint32_t>::max()));
  }
  const double scaled = std::llround(static_cast<double>(frames) *
                                     static_cast<double>(kOpusSampleRate) /
                                     static_cast<double>(src_sample_rate));
  if (scaled <= 0.0) return 0u;
  if (scaled >= static_cast<double>(std::numeric_limits<uint32_t>::max())) {
    return std::numeric_limits<uint32_t>::max();
  }
  return static_cast<uint32_t>(scaled);
}

// ---- SincStereoResampler -----------------------------------------------------------------------

void SincStereoResampler::Reset(uint32_t src_rate, uint32_t dst_rate) {
  src_rate_ = (src_rate > 0u) ? src_rate : kOpusSampleRate;
  dst_rate_ = (dst_rate > 0u) ? dst_rate : kOpusSampleRate;
  step_ = static_cast<double>(src_rate_) / static_cast<double>(dst_rate_);
  cutoff_ = std::min(1.0, static_cast<double>(dst_rate_) / static_cast<double>(src_rate_)) * 0.96;
  src_pos_ = 0.0;
  buf_start_idx_ = 0u;
  total_in_ = 0u;
  total_out_ = 0u;
  buf_.clear();
  phase_table_.clear();
  if (src_rate_ != dst_rate_) {
    // Leading zero padding for taps [-11 .. -1] before logical sample 0 (placed at index kHalfTaps - 1).
    buf_.assign(static_cast<size_t>(kHalfTaps - 1) * 2u, 0.0f);

    // Precompute 257 normalized 24-tap Blackman-Harris windowed-sinc phases in [0.0, 1.0].
    phase_table_.resize(static_cast<size_t>(kPolyPhases + 1) * static_cast<size_t>(kTaps));
    for (int p = 0; p <= kPolyPhases; ++p) {
      const double frac = static_cast<double>(p) / static_cast<double>(kPolyPhases);
      double tmp[kTaps];
      double sum_w = 0.0;
      for (int tap = 0; tap < kTaps; ++tap) {
        const int k = tap - (kHalfTaps - 1);  // -11 .. +12
        const double x = static_cast<double>(k) - frac;
        const double u = (x + static_cast<double>(kHalfTaps)) / static_cast<double>(kTaps);
        const double win = 0.35875 - 0.48829 * std::cos(2.0 * kPi * u) +
                           0.14128 * std::cos(4.0 * kPi * u) - 0.01168 * std::cos(6.0 * kPi * u);
        const double sinc =
            (std::fabs(x) < 1e-9) ? cutoff_ : (std::sin(kPi * cutoff_ * x) / (kPi * x));
        tmp[tap] = sinc * win;
        sum_w += tmp[tap];
      }
      const double inv_w = (std::fabs(sum_w) > 1e-12) ? (1.0 / sum_w) : 1.0;
      float* row = phase_table_.data() + static_cast<size_t>(p) * static_cast<size_t>(kTaps);
      for (int tap = 0; tap < kTaps; ++tap) {
        row[tap] = static_cast<float>(tmp[tap] * inv_w);
      }
    }
  }
}

void SincStereoResampler::EmitAvailable(std::vector<float>& out_stereo, bool flushing,
                                        uint64_t max_out) {
  const uint64_t buf_frames = buf_.size() / 2u;
  if (buf_frames == 0u || phase_table_.empty()) return;

  const float* src_data = buf_.data();
  const float* tbl = phase_table_.data();

  while (true) {
    if (flushing && total_out_ >= max_out) break;
    const int64_t base_idx = static_cast<int64_t>(std::floor(src_pos_));
    // Logical sample `base_idx` sits at buffer offset `(base_idx + kHalfTaps - 1) - buf_start_idx_`.
    // Need taps `base_idx - (kHalfTaps - 1)` through `base_idx + kHalfTaps`.
    const int64_t first_buf = base_idx - static_cast<int64_t>(buf_start_idx_);
    const int64_t last_buf = first_buf + (kTaps - 1);
    if (first_buf < 0 || static_cast<uint64_t>(last_buf) >= buf_frames) break;

    const double phase_f = (src_pos_ - static_cast<double>(base_idx)) * static_cast<double>(kPolyPhases);
    const int p0 = std::clamp(static_cast<int>(phase_f), 0, kPolyPhases - 1);
    const float alpha = static_cast<float>(phase_f - static_cast<double>(p0));
    const float one_minus = 1.0f - alpha;
    const float* row0 = tbl + static_cast<size_t>(p0) * static_cast<size_t>(kTaps);
    const float* row1 = row0 + kTaps;
    const float* s = src_data + static_cast<size_t>(first_buf) * 2u;

    float acc_l = 0.0f;
    float acc_r = 0.0f;
    for (int tap = 0; tap < kTaps; ++tap) {
      const float w = row0[tap] * one_minus + row1[tap] * alpha;
      acc_l += s[tap * 2 + 0] * w;
      acc_r += s[tap * 2 + 1] * w;
    }

    out_stereo.push_back(acc_l);
    out_stereo.push_back(acc_r);
    src_pos_ += step_;
    ++total_out_;
  }

  // Compact consumed prefix periodically to keep sliding window small.
  const int64_t next_first = static_cast<int64_t>(std::floor(src_pos_)) -
                             static_cast<int64_t>(buf_start_idx_);
  if (next_first > 512) {
    const size_t drop = static_cast<size_t>(next_first);
    buf_.erase(buf_.begin(), buf_.begin() + static_cast<std::ptrdiff_t>(drop * 2u));
    buf_start_idx_ += drop;
  }
}

void SincStereoResampler::Process(const float* in_stereo, size_t in_frames,
                                  std::vector<float>& out_stereo) {
  out_stereo.clear();
  if (!in_stereo || in_frames == 0u) return;

  if (src_rate_ == dst_rate_) {
    out_stereo.assign(in_stereo, in_stereo + in_frames * 2u);
    total_in_ += in_frames;
    total_out_ += in_frames;
    return;
  }

  buf_.insert(buf_.end(), in_stereo, in_stereo + in_frames * 2u);
  total_in_ += in_frames;
  const size_t est = static_cast<size_t>(static_cast<double>(in_frames) / step_) + 16u;
  out_stereo.reserve(est * 2u);
  EmitAvailable(out_stereo, /*flushing=*/false, 0u);
}

void SincStereoResampler::Flush(std::vector<float>& out_stereo) {
  out_stereo.clear();
  if (src_rate_ == dst_rate_ || total_in_ == 0u) return;

  const uint64_t expected_out = static_cast<uint64_t>(
      std::llround(static_cast<double>(total_in_) * static_cast<double>(dst_rate_) /
                   static_cast<double>(src_rate_)));
  // Append trailing silence so the final kernel taps can cover up to expected_out.
  buf_.insert(buf_.end(), static_cast<size_t>(kHalfTaps + 8) * 2u, 0.0f);
  EmitAvailable(out_stereo, /*flushing=*/true, expected_out);
}

// ---- OpusFileWriter ----------------------------------------------------------------------------

OpusFileWriter::~OpusFileWriter() {
  Abort();
}

bool OpusFileWriter::Open(const std::filesystem::path& path, const WriteOptions& opts) {
  Abort();
  if (opts.input_sample_rate == 0u || opts.input_channels == 0u || opts.input_channels > 8u) {
    return false;
  }

  opts_ = opts;
  int err = OPUS_OK;
  enc_ = opus_encoder_create(static_cast<opus_int32>(kOpusSampleRate),
                             static_cast<int>(kOpusChannels), OPUS_APPLICATION_AUDIO, &err);
  if (!enc_ || err != OPUS_OK) {
    Abort();
    return false;
  }

  opus_encoder_ctl(enc_, OPUS_SET_BITRATE(opts_.bitrate_bps));
  opus_encoder_ctl(enc_, OPUS_SET_VBR(1));
  opus_encoder_ctl(enc_, OPUS_SET_VBR_CONSTRAINT(0));
  opus_encoder_ctl(enc_, OPUS_SET_COMPLEXITY(std::clamp(opts_.complexity, 0, 10)));
  opus_encoder_ctl(enc_, OPUS_SET_SIGNAL(OPUS_SIGNAL_MUSIC));
  opus_encoder_ctl(enc_, OPUS_SET_BANDWIDTH(OPUS_BANDWIDTH_FULLBAND));
  opus_encoder_ctl(enc_, OPUS_SET_FORCE_CHANNELS(static_cast<int>(kOpusChannels)));

  opus_int32 lookahead = 0;
  if (opus_encoder_ctl(enc_, OPUS_GET_LOOKAHEAD(&lookahead)) != OPUS_OK || lookahead < 0 ||
      lookahead > 65535) {
    lookahead = 312;
  }
  pre_skip_ = static_cast<uint16_t>(lookahead);

  ofs_.open(path, std::ios::binary | std::ios::trunc);
  if (!ofs_.is_open()) {
    Abort();
    return false;
  }

  page_seq_ = 0u;
  encoded_granule_ = 0;
  total_frames_48k_ = 0u;
  frame_buf_.assign(kOpusFrameSamples * kOpusChannels, 0.0f);
  frame_fill_ = 0u;
  pkt_scratch_.resize(kMaxOpusPacketBytes);
  page_segs_.clear();
  page_body_.clear();
  page_pkt_count_ = 0u;
  page_granule_ = 0;
  resampler_.Reset(opts_.input_sample_rate, kOpusSampleRate);

  // Page 0 (BOS): RFC 7845 §5.1 OpusHead (19 bytes).
  std::array<uint8_t, 19> head{};
  std::memcpy(head.data(), "OpusHead", 8);
  head[8] = 1u;  // version
  head[9] = static_cast<uint8_t>(kOpusChannels);
  StoreLe16(head.data() + 10, pre_skip_);
  StoreLe32(head.data() + 12, opts_.input_sample_rate);
  StoreLe16(head.data() + 16, 0u);  // output gain = 0 dB
  head[18] = 0u;                    // channel mapping family 0 (mono/stereo)
  if (!WriteSinglePacketPage(head.data(), head.size(), /*header_type=*/0x02u, 0)) {
    Abort();
    return false;
  }

  // Page 1: RFC 7845 §5.2 OpusTags (with standard VGM LOOPSTART/LOOPLENGTH tags when looping).
  std::vector<std::string> comments;
  if (!opts_.title.empty()) comments.push_back("TITLE=" + opts_.title);
  if (!opts_.artist.empty()) comments.push_back("ARTIST=" + opts_.artist);
  if (!opts_.album.empty()) comments.push_back("ALBUM=" + opts_.album);
  if (opts_.loop_end_48k > opts_.loop_start_48k) {
    comments.push_back("LOOPSTART=" + std::to_string(opts_.loop_start_48k));
    comments.push_back("LOOPLENGTH=" + std::to_string(opts_.loop_end_48k - opts_.loop_start_48k));
  }

  std::vector<uint8_t> tags;
  constexpr std::string_view kVendor = "doa4-jukebox/libopus-1.5.2";
  tags.reserve(16u + kVendor.size() + comments.size() * 32u);
  AppendString(tags, "OpusTags");
  AppendLe32(tags, static_cast<uint32_t>(kVendor.size()));
  AppendString(tags, kVendor);
  AppendLe32(tags, static_cast<uint32_t>(comments.size()));
  for (const std::string& c : comments) {
    AppendLe32(tags, static_cast<uint32_t>(c.size()));
    AppendString(tags, c);
  }
  if (!WriteSinglePacketPage(tags.data(), tags.size(), /*header_type=*/0x00u, 0)) {
    Abort();
    return false;
  }

  return true;
}

bool OpusFileWriter::WriteSinglePacketPage(const uint8_t* data, size_t len, uint8_t header_type,
                                           int64_t granule_pos) {
  std::vector<uint8_t> segs;
  size_t rem = len;
  while (rem >= 255u) {
    segs.push_back(255u);
    rem -= 255u;
  }
  segs.push_back(static_cast<uint8_t>(rem));
  if (segs.size() > 255u) return false;

  std::vector<uint8_t> page(27u + segs.size() + len);
  std::memcpy(page.data(), "OggS", 4);
  page[4] = 0u;
  page[5] = header_type;
  StoreLe64(page.data() + 6, static_cast<uint64_t>(granule_pos));
  StoreLe32(page.data() + 14, opts_.serial_number);
  StoreLe32(page.data() + 18, page_seq_++);
  StoreLe32(page.data() + 22, 0u);  // checksum placeholder
  page[26] = static_cast<uint8_t>(segs.size());
  std::memcpy(page.data() + 27u, segs.data(), segs.size());
  if (len > 0u) {
    std::memcpy(page.data() + 27u + segs.size(), data, len);
  }
  StoreLe32(page.data() + 22, ComputeOggCrc(page.data(), page.size()));

  ofs_.write(reinterpret_cast<const char*>(page.data()), static_cast<std::streamsize>(page.size()));
  return static_cast<bool>(ofs_);
}

bool OpusFileWriter::FlushOggPage(uint8_t header_type, int64_t granule_pos) {
  if (page_segs_.empty()) return true;
  std::vector<uint8_t> hdr(27u + page_segs_.size());
  std::memcpy(hdr.data(), "OggS", 4);
  hdr[4] = 0u;
  hdr[5] = header_type;
  StoreLe64(hdr.data() + 6, static_cast<uint64_t>(granule_pos));
  StoreLe32(hdr.data() + 14, opts_.serial_number);
  StoreLe32(hdr.data() + 18, page_seq_++);
  StoreLe32(hdr.data() + 22, 0u);
  hdr[26] = static_cast<uint8_t>(page_segs_.size());
  std::memcpy(hdr.data() + 27u, page_segs_.data(), page_segs_.size());

  uint32_t crc = ComputeOggCrc(hdr.data(), hdr.size(), 0u);
  crc = ComputeOggCrc(page_body_.data(), page_body_.size(), crc);
  StoreLe32(hdr.data() + 22, crc);

  ofs_.write(reinterpret_cast<const char*>(hdr.data()), static_cast<std::streamsize>(hdr.size()));
  if (!page_body_.empty()) {
    ofs_.write(reinterpret_cast<const char*>(page_body_.data()),
               static_cast<std::streamsize>(page_body_.size()));
  }
  page_segs_.clear();
  page_body_.clear();
  page_pkt_count_ = 0u;
  return static_cast<bool>(ofs_);
}

bool OpusFileWriter::PushOggPacket(const uint8_t* data, size_t len, int64_t granule_pos,
                                   bool force_flush) {
  const size_t needed_segs = (len / 255u) + 1u;
  if (needed_segs > 255u) return false;
  if (!page_segs_.empty() &&
      (page_segs_.size() + needed_segs > 255u || page_pkt_count_ >= kMaxPacketsPerPage)) {
    if (!FlushOggPage(/*header_type=*/0x00u, page_granule_)) return false;
  }

  size_t rem = len;
  while (rem >= 255u) {
    page_segs_.push_back(255u);
    rem -= 255u;
  }
  page_segs_.push_back(static_cast<uint8_t>(rem));
  page_body_.insert(page_body_.end(), data, data + len);
  ++page_pkt_count_;
  page_granule_ = granule_pos;

  if (force_flush) {
    return FlushOggPage(/*header_type=*/0x00u, page_granule_);
  }
  return true;
}

bool OpusFileWriter::EncodeCurrentFrame() {
  const opus_int32 nbytes =
      opus_encode_float(enc_, frame_buf_.data(), static_cast<int>(kOpusFrameSamples),
                        pkt_scratch_.data(), static_cast<opus_int32>(pkt_scratch_.size()));
  if (nbytes < 0) return false;
  encoded_granule_ += static_cast<int64_t>(kOpusFrameSamples);
  frame_fill_ = 0u;
  return PushOggPacket(pkt_scratch_.data(), static_cast<size_t>(nbytes), encoded_granule_, false);
}

bool OpusFileWriter::EncodeStereo48k(const float* stereo, size_t frames) {
  size_t pos = 0u;
  while (pos < frames) {
    const size_t take = std::min(frames - pos, static_cast<size_t>(kOpusFrameSamples) - frame_fill_);
    std::memcpy(frame_buf_.data() + frame_fill_ * 2u, stereo + pos * 2u,
                take * 2u * sizeof(float));
    frame_fill_ += take;
    pos += take;
    if (frame_fill_ == kOpusFrameSamples) {
      if (!EncodeCurrentFrame()) return false;
    }
  }
  return true;
}

bool OpusFileWriter::WriteFloat(const float* interleaved, size_t frames) {
  if (!enc_ || !ofs_.is_open()) return false;
  if (frames == 0u) return true;
  if (!interleaved) return false;

  // Convert input channel layout to clean finite stereo float.
  stereo_in_scratch_.resize(frames * 2u);
  const uint32_t ch = opts_.input_channels;
  if (ch == 1u) {
    for (size_t i = 0; i < frames; ++i) {
      const float s = std::isfinite(interleaved[i]) ? interleaved[i] : 0.0f;
      stereo_in_scratch_[i * 2u + 0u] = s;
      stereo_in_scratch_[i * 2u + 1u] = s;
    }
  } else {
    for (size_t i = 0; i < frames; ++i) {
      const float l = interleaved[i * ch + 0u];
      const float r = interleaved[i * ch + 1u];
      stereo_in_scratch_[i * 2u + 0u] = std::isfinite(l) ? l : 0.0f;
      stereo_in_scratch_[i * 2u + 1u] = std::isfinite(r) ? r : 0.0f;
    }
  }

  resampler_.Process(stereo_in_scratch_.data(), frames, resampled_scratch_);
  const size_t out_frames = resampled_scratch_.size() / 2u;
  if (out_frames == 0u) return true;
  total_frames_48k_ += out_frames;
  return EncodeStereo48k(resampled_scratch_.data(), out_frames);
}

bool OpusFileWriter::Finish(uint32_t* out_total_frames_48k) {
  if (!enc_ || !ofs_.is_open()) return false;

  // Flush remaining windowed-sinc resampler tail.
  resampler_.Flush(resampled_scratch_);
  const size_t tail_frames = resampled_scratch_.size() / 2u;
  if (tail_frames > 0u) {
    total_frames_48k_ += tail_frames;
    if (!EncodeStereo48k(resampled_scratch_.data(), tail_frames)) {
      Abort();
      return false;
    }
  }

  if (total_frames_48k_ == 0u) {
    Abort();
    return false;
  }

  // Feed `pre_skip_` trailing silence frames so the encoder lookahead flushes every final sample,
  // then zero-pad the last partial 20 ms Opus frame.
  const int64_t final_granule =
      static_cast<int64_t>(pre_skip_) + static_cast<int64_t>(total_frames_48k_);
  const size_t pad_needed =
      static_cast<size_t>(std::max<int64_t>(0, final_granule - (encoded_granule_ +
                                                                static_cast<int64_t>(frame_fill_))));
  if (pad_needed > 0u) {
    std::vector<float> zeros(pad_needed * 2u, 0.0f);
    if (!EncodeStereo48k(zeros.data(), pad_needed)) {
      Abort();
      return false;
    }
  }
  if (frame_fill_ > 0u) {
    std::fill(frame_buf_.begin() + static_cast<std::ptrdiff_t>(frame_fill_ * 2u),
              frame_buf_.end(), 0.0f);
    if (!EncodeCurrentFrame()) {
      Abort();
      return false;
    }
  }

  // Flush final EOS Ogg page with exact RFC 7845 end-trimming granule position.
  if (page_segs_.empty()) {
    // Edge case: previous packet flushed cleanly on page boundary; emit a trailing EOS page with
    // one extra silence packet trimmed back to final_granule would violate monotonicity, so avoid
    // flushing the last packet early above — page_segs_ is always non-empty after EncodeCurrentFrame
    // unless total_frames == 0.
    Abort();
    return false;
  }
  if (!FlushOggPage(/*header_type=*/0x04u, final_granule)) {
    Abort();
    return false;
  }

  ofs_.flush();
  const bool ok = ofs_.good();
  ofs_.close();
  opus_encoder_destroy(enc_);
  enc_ = nullptr;

  if (ok && out_total_frames_48k) {
    *out_total_frames_48k = static_cast<uint32_t>(
        std::min<uint64_t>(total_frames_48k_, std::numeric_limits<uint32_t>::max()));
  }
  return ok;
}

void OpusFileWriter::Abort() {
  if (enc_) {
    opus_encoder_destroy(enc_);
    enc_ = nullptr;
  }
  if (ofs_.is_open()) {
    ofs_.close();
  }
  page_segs_.clear();
  page_body_.clear();
  frame_fill_ = 0u;
}

// ---- OpusStreamDecoder -------------------------------------------------------------------------

OpusStreamDecoder::~OpusStreamDecoder() {
  Close();
}

bool OpusStreamDecoder::Open(const std::filesystem::path& path, uint32_t override_loop_start_48k,
                             uint32_t override_loop_end_48k) {
  Close();

  std::error_code ec;
  const uint64_t file_size = std::filesystem::file_size(path, ec);
  if (ec || file_size < 46u) return false;

  std::ifstream ifs(path, std::ios::binary);
  if (!ifs.is_open()) return false;

  // Scan Ogg page headers sequentially to index audio pages and parse OpusHead / OpusTags.
  std::vector<PageEntry> all_pages;
  all_pages.reserve(256u);
  uint64_t pos = 0u;
  uint32_t stream_serial = 0u;
  bool have_serial = false;

  std::array<uint8_t, 27> hdr{};
  std::array<uint8_t, 255> segs{};
  while (pos + 27u <= file_size) {
    ifs.clear();
    ifs.seekg(static_cast<std::streamoff>(pos), std::ios::beg);
    if (!ifs.read(reinterpret_cast<char*>(hdr.data()), 27)) break;
    if (std::memcmp(hdr.data(), "OggS", 4) != 0 || hdr[4] != 0u) break;

    const uint8_t flags = hdr[5];
    const int64_t granule = LoadLe64Signed(hdr.data() + 6);
    const uint32_t serial = LoadLe32(hdr.data() + 14);
    const uint8_t seg_count = hdr[26];
    const uint32_t header_size = 27u + seg_count;
    if (pos + header_size > file_size) break;
    if (seg_count > 0u) {
      if (!ifs.read(reinterpret_cast<char*>(segs.data()), seg_count)) break;
    }
    uint32_t body_size = 0u;
    for (uint8_t i = 0; i < seg_count; ++i) body_size += segs[i];
    if (pos + header_size + body_size > file_size) break;

    if (!have_serial) {
      stream_serial = serial;
      have_serial = true;
    }
    if (serial == stream_serial) {
      PageEntry pe;
      pe.offset = pos;
      pe.granule_pos = granule;
      pe.header_size = header_size;
      pe.body_size = body_size;
      pe.continued = (flags & 0x01u) != 0u;
      pe.eos = (flags & 0x04u) != 0u;
      all_pages.push_back(pe);
      if (pe.eos) break;
    }
    pos += uint64_t(header_size) + uint64_t(body_size);
  }

  if (all_pages.size() < 3u) return false;

  // Parse Page 0: OpusHead.
  std::vector<uint8_t> partial;
  bool have_partial = false;
  std::vector<std::vector<uint8_t>> pkts;
  if (!ReadPagePayloadPackets(ifs, all_pages[0].offset, all_pages[0].header_size,
                              all_pages[0].body_size, partial, have_partial, pkts) ||
      pkts.empty() || pkts[0].size() < 19u || std::memcmp(pkts[0].data(), "OpusHead", 8) != 0) {
    return false;
  }
  const auto& head = pkts[0];
  if ((head[8] & 0xF0u) != 0u) return false;  // major version must be 0 (RFC 7845 §5.1)
  const uint8_t ch = head[9];
  if (ch == 0u || ch > 2u || head[18] != 0u) return false;  // only channel mapping 0 (mono/stereo)

  const uint16_t pre_skip = LoadLe16(head.data() + 10);
  const int16_t gain_q78 = static_cast<int16_t>(LoadLe16(head.data() + 16));
  const float output_gain =
      (gain_q78 == 0) ? 1.0f : static_cast<float>(std::pow(10.0, double(gain_q78) / (256.0 * 20.0)));

  // Parse OpusTags (may span one or more pages starting at page 1).
  size_t first_audio_page = 1u;
  partial.clear();
  have_partial = false;
  uint32_t tag_loop_start = 0u;
  uint32_t tag_loop_end = 0u;
  while (first_audio_page < all_pages.size()) {
    pkts.clear();
    const auto& pe = all_pages[first_audio_page];
    if (!ReadPagePayloadPackets(ifs, pe.offset, pe.header_size, pe.body_size, partial, have_partial,
                                pkts)) {
      return false;
    }
    ++first_audio_page;
    if (!pkts.empty()) {
      ParseOpusTagsLoop(pkts[0].data(), pkts[0].size(), tag_loop_start, tag_loop_end);
      break;
    }
  }

  if (first_audio_page >= all_pages.size()) return false;

  audio_pages_.assign(all_pages.begin() + static_cast<std::ptrdiff_t>(first_audio_page),
                      all_pages.end());
  int64_t last_granule = -1;
  for (auto it = audio_pages_.rbegin(); it != audio_pages_.rend(); ++it) {
    if (it->granule_pos >= 0) {
      last_granule = it->granule_pos;
      break;
    }
  }
  if (last_granule <= static_cast<int64_t>(pre_skip)) {
    Close();
    return false;
  }

  int err = OPUS_OK;
  dec_ = opus_decoder_create(static_cast<opus_int32>(kOpusSampleRate),
                             static_cast<int>(kOpusChannels), &err);
  if (!dec_ || err != OPUS_OK) {
    Close();
    return false;
  }

  ifs_ = std::move(ifs);
  serial_number_ = stream_serial;
  pre_skip_ = pre_skip;
  output_gain_linear_ = output_gain;
  total_frames_ = static_cast<uint32_t>(std::min<int64_t>(
      last_granule - static_cast<int64_t>(pre_skip_), std::numeric_limits<uint32_t>::max()));

  // Resolve effective loop range: manifest override wins if valid, else OpusTags LOOPSTART/LOOPLENGTH.
  loop_start_ = 0u;
  loop_end_ = 0u;
  if (override_loop_end_48k > override_loop_start_48k && override_loop_start_48k < total_frames_) {
    loop_start_ = override_loop_start_48k;
    loop_end_ = std::min(override_loop_end_48k, total_frames_);
  } else if (tag_loop_end > tag_loop_start && tag_loop_start < total_frames_) {
    loop_start_ = tag_loop_start;
    loop_end_ = std::min(tag_loop_end, total_frames_);
  }

  decode_tmp_.resize(static_cast<size_t>(kMaxOpusFrameDecode) * kOpusChannels);
  pcm_buf_.resize(static_cast<size_t>(kMaxOpusFrameDecode) * kOpusChannels);
  open_ = true;

  if (!SeekToFrame(0u)) {
    Close();
    return false;
  }
  return true;
}

void OpusStreamDecoder::Close() {
  open_ = false;
  if (dec_) {
    opus_decoder_destroy(dec_);
    dec_ = nullptr;
  }
  if (ifs_.is_open()) {
    ifs_.close();
  }
  audio_pages_.clear();
  page_packets_.clear();
  partial_pkt_.clear();
  have_partial_pkt_ = false;
  cur_page_idx_ = 0u;
  cur_pkt_in_page_ = 0u;
  pcm_pos_ = 0u;
  pcm_frames_ = 0u;
  total_frames_ = 0u;
  loop_start_ = 0u;
  loop_end_ = 0u;
  cur_frame_ = 0u;
}

bool OpusStreamDecoder::Reset() {
  if (!open_) return false;
  return SeekToFrame(0u);
}

bool OpusStreamDecoder::SeekToFrame(uint64_t target_frame) {
  if (!open_ || !dec_ || audio_pages_.empty()) return false;
  if (target_frame >= total_frames_) target_frame = 0u;

  const int64_t target_granule =
      static_cast<int64_t>(pre_skip_) + static_cast<int64_t>(target_frame);
  const int64_t preroll_granule =
      (target_granule > static_cast<int64_t>(pre_skip_) + kOpusPreRollSamples)
          ? (target_granule - kOpusPreRollSamples)
          : 0;

  // Pick the latest non-continued audio page whose starting granule <= preroll_granule.
  size_t start_page = 0u;
  int64_t start_granule = 0;
  for (size_t i = 0; i < audio_pages_.size(); ++i) {
    if (audio_pages_[i].continued) continue;
    int64_t page_start = 0;
    if (i > 0u) {
      for (size_t j = i; j-- > 0u;) {
        if (audio_pages_[j].granule_pos >= 0) {
          page_start = audio_pages_[j].granule_pos;
          break;
        }
      }
    }
    if (page_start <= preroll_granule) {
      start_page = i;
      start_granule = page_start;
    } else {
      break;
    }
  }

  opus_decoder_ctl(dec_, OPUS_RESET_STATE);
  cur_page_idx_ = start_page;
  page_packets_.clear();
  cur_pkt_in_page_ = 0u;
  partial_pkt_.clear();
  have_partial_pkt_ = false;
  decoder_granule_ = start_granule;
  discard_until_granule_ = target_granule;
  cur_frame_ = target_frame;
  pcm_pos_ = 0u;
  pcm_frames_ = 0u;
  return true;
}

bool OpusStreamDecoder::LoadPagePackets(size_t page_idx) {
  if (page_idx >= audio_pages_.size()) return false;
  const auto& pe = audio_pages_[page_idx];
  return ReadPagePayloadPackets(ifs_, pe.offset, pe.header_size, pe.body_size, partial_pkt_,
                                have_partial_pkt_, page_packets_);
}

bool OpusStreamDecoder::DecodeNextPacket() {
  pcm_pos_ = 0u;
  pcm_frames_ = 0u;

  while (true) {
    while (cur_pkt_in_page_ >= page_packets_.size()) {
      if (cur_page_idx_ >= audio_pages_.size()) return false;
      if (!LoadPagePackets(cur_page_idx_++)) return false;
      cur_pkt_in_page_ = 0u;
    }

    const auto& pkt = page_packets_[cur_pkt_in_page_++];
    if (pkt.empty()) continue;

    const int decoded = opus_decode_float(dec_, pkt.data(), static_cast<opus_int32>(pkt.size()),
                                          decode_tmp_.data(), kMaxOpusFrameDecode, /*decode_fec=*/0);
    if (decoded <= 0) return false;

    const int64_t pkt_start = decoder_granule_;
    const int64_t pkt_end = pkt_start + decoded;
    decoder_granule_ = pkt_end;

    const int64_t max_valid_granule =
        static_cast<int64_t>(pre_skip_) + static_cast<int64_t>(total_frames_);
    const int64_t valid_start = std::max(pkt_start, discard_until_granule_);
    const int64_t valid_end = std::min(pkt_end, max_valid_granule);
    if (valid_end <= valid_start) {
      if (pkt_end >= max_valid_granule) return false;
      continue;
    }

    const size_t skip = static_cast<size_t>(valid_start - pkt_start);
    const size_t keep = static_cast<size_t>(valid_end - valid_start);
    const float gain = output_gain_linear_;
    if (gain == 1.0f) {
      std::memcpy(pcm_buf_.data(), decode_tmp_.data() + skip * 2u, keep * 2u * sizeof(float));
    } else {
      for (size_t i = 0; i < keep * 2u; ++i) {
        pcm_buf_[i] = decode_tmp_[skip * 2u + i] * gain;
      }
    }
    pcm_pos_ = 0u;
    pcm_frames_ = keep;
    discard_until_granule_ = valid_end;
    return true;
  }
}

size_t OpusStreamDecoder::ReadStereoFloat(float* out_interleaved, size_t max_frames, bool loop) {
  if (!open_ || !out_interleaved || max_frames == 0u) return 0u;

  const bool has_loop_range = (loop && loop_end_ > loop_start_);
  const uint64_t stop_at = has_loop_range ? uint64_t(loop_end_) : uint64_t(total_frames_);
  size_t written = 0u;
  int wrap_guard = 0;

  while (written < max_frames) {
    if (cur_frame_ >= stop_at) {
      if (!loop) break;
      if (++wrap_guard > 8) break;
      const uint64_t target = has_loop_range ? uint64_t(loop_start_) : 0u;
      if (!SeekToFrame(target)) break;
      continue;
    }

    if (pcm_pos_ >= pcm_frames_) {
      if (!DecodeNextPacket()) {
        if (!loop) break;
        if (++wrap_guard > 8) break;
        const uint64_t target = has_loop_range ? uint64_t(loop_start_) : 0u;
        if (!SeekToFrame(target)) break;
        continue;
      }
    }

    const size_t avail_buf = pcm_frames_ - pcm_pos_;
    const uint64_t avail_before_stop = stop_at - cur_frame_;
    const size_t take = static_cast<size_t>(
        std::min<uint64_t>({max_frames - written, avail_buf, avail_before_stop}));
    if (take == 0u) break;

    std::memcpy(out_interleaved + written * 2u, pcm_buf_.data() + pcm_pos_ * 2u,
                take * 2u * sizeof(float));
    pcm_pos_ += take;
    cur_frame_ += take;
    written += take;
    wrap_guard = 0;
  }

  return written;
}

}  // namespace doa4::jukebox::opus
