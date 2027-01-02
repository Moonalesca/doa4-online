#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <span>
#include <string>
#include <vector>

#include "../../src/doa4_jukebox_adx.h"
#include "../../src/doa4_jukebox_containers.h"
#include "../../src/doa4_jukebox_loudness.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check((x), #x, __LINE__)

constexpr double kPi = 3.14159265358979323846;

void PutBe16(std::vector<uint8_t>& buf, size_t off, uint16_t v) {
  buf[off + 0] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 1] = uint8_t(v & 0xFFu);
}

void PutBe32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t((v >> 24) & 0xFFu);
  buf[off + 1] = uint8_t((v >> 16) & 0xFFu);
  buf[off + 2] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 3] = uint8_t(v & 0xFFu);
}

void PutLe32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t(v & 0xFFu);
  buf[off + 1] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 2] = uint8_t((v >> 16) & 0xFFu);
  buf[off + 3] = uint8_t((v >> 24) & 0xFFu);
}

void PutSynchsafe32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t((v >> 21) & 0x7Fu);
  buf[off + 1] = uint8_t((v >> 14) & 0x7Fu);
  buf[off + 2] = uint8_t((v >> 7) & 0x7Fu);
  buf[off + 3] = uint8_t(v & 0x7Fu);
}

std::filesystem::path MakeTempFilePath(const char* name) {
  return std::filesystem::temp_directory_path() / ("doa4_jukebox_audio_test_" + std::string(name));
}

void WriteAllBytes(const std::filesystem::path& path, const std::vector<uint8_t>& data) {
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(reinterpret_cast<const char*>(data.data()), std::streamsize(data.size()));
}

std::vector<uint8_t> BuildSyntheticAdxV3(uint32_t sample_rate, uint8_t channels,
                                         uint32_t total_samples, bool loop_enabled,
                                         uint32_t loop_start, uint32_t loop_end,
                                         uint16_t highpass_freq = 500) {
  // copyright_offset = 0x34 -> data_offset = 0x38 (56 bytes), leaving room for v3 loop fields
  // at 0x18..0x2B and "(c)CRI" at 0x32..0x37.
  const uint16_t copyright_offset = 0x34;
  const uint32_t data_offset = uint32_t(copyright_offset) + 4u;
  const uint32_t num_blocks = (total_samples + 31u) / 32u;
  const size_t total_bytes = size_t(data_offset) + size_t(num_blocks) * 18u * size_t(channels);
  std::vector<uint8_t> buf(total_bytes, 0);

  buf[0] = 0x80;
  buf[1] = 0x00;
  PutBe16(buf, 0x02, copyright_offset);
  buf[0x04] = 3;   // standard ADX fixed-coef encoding
  buf[0x05] = 18;  // block size
  buf[0x06] = 4;   // bits per sample
  buf[0x07] = channels;
  PutBe32(buf, 0x08, sample_rate);
  PutBe32(buf, 0x0C, total_samples);
  PutBe16(buf, 0x10, highpass_freq);
  buf[0x12] = 3;  // version 3
  buf[0x13] = 0;  // flags (unencrypted)

  if (loop_enabled) {
    const uint32_t lsb = data_offset + (loop_start / 32u) * 18u * uint32_t(channels);
    const uint32_t leb = data_offset + ((loop_end + 31u) / 32u) * 18u * uint32_t(channels);
    PutBe32(buf, 0x18, 1u);
    PutBe32(buf, 0x1C, loop_start);
    PutBe32(buf, 0x20, lsb);
    PutBe32(buf, 0x24, loop_end);
    PutBe32(buf, 0x28, leb);
  }

  std::memcpy(buf.data() + data_offset - 6, "(c)CRI", 6);

  // Fill each 18-byte channel block with a distinct non-zero scale and nibble pattern
  // so every block produces distinct finite non-silent audio.
  for (uint32_t b = 0; b < num_blocks; ++b) {
    for (uint8_t ch = 0; ch < channels; ++ch) {
      const size_t pos = size_t(data_offset) + (size_t(b) * channels + ch) * 18u;
      const uint16_t raw_scale = uint16_t(120u + b * 40u + ch * 25u);
      PutBe16(buf, pos, raw_scale);
      for (size_t i = 0; i < 16; ++i) {
        const uint8_t hi = uint8_t(((b * 3u + i + ch) & 0x07u) + 1u);         // +1..+8 (or wrap)
        const uint8_t lo = uint8_t((0x10u - (((b + i * 2u + ch) & 0x05u) + 1u)) & 0x0Fu);  // negative
        buf[pos + 2 + i] = uint8_t(((hi & 0x0Fu) << 4) | lo);
      }
    }
  }
  return buf;
}

void TestAdxHeaderAndLoopWrap() {
  using namespace doa4::jukebox;
  const auto adx_bytes = BuildSyntheticAdxV3(44100, 2, 128, true, 32, 96, 500);

  const auto hdr = adx::ParseHeader(adx_bytes);
  CHECK(hdr.has_value());
  if (!hdr.has_value()) return;
  CHECK(hdr->version == 3);
  CHECK(hdr->channels == 2);
  CHECK(hdr->sample_rate == 44100u);
  CHECK(hdr->total_samples == 128u);
  CHECK(hdr->highpass_freq == 500u);
  CHECK(hdr->data_offset == 0x38u);
  CHECK(hdr->loop_enabled);
  CHECK(hdr->loop_start_sample == 32u);
  CHECK(hdr->loop_end_sample == 96u);

  // Prefix-only span (20 bytes) parses base header without crashing, loop disabled when truncated.
  const auto short_hdr = adx::ParseHeader(std::span<const uint8_t>(adx_bytes.data(), 20));
  CHECK(short_hdr.has_value());
  if (short_hdr.has_value()) {
    CHECK(short_hdr->sample_rate == 44100u);
    CHECK(!short_hdr->loop_enabled);
  }

  // Corrupt / truncated / encrypted / wrong-magic inputs are rejected.
  CHECK(!adx::ParseHeader(std::span<const uint8_t>(adx_bytes.data(), 10)).has_value());
  auto bad_magic = adx_bytes;
  bad_magic[0] = 0x00;
  CHECK(!adx::ParseHeader(bad_magic).has_value());
  auto encrypted = adx_bytes;
  encrypted[0x13] = 0x08;
  CHECK(!adx::ParseHeader(encrypted).has_value());
  auto bad_rate = adx_bytes;
  PutBe32(bad_rate, 0x08, 0u);
  CHECK(!adx::ParseHeader(bad_rate).has_value());

  const auto path = MakeTempFilePath("loop_test.adx");
  WriteAllBytes(path, adx_bytes);

  adx::StreamDecoder dec;
  CHECK(dec.Open(path));
  CHECK(dec.header().loop_start_sample == 32u);

  // Read 160 stereo frames with looping enabled:
  //   frames [0..31]   -> pass 1 block 0
  //   frames [32..95]  -> pass 1 blocks 1..2 (loop body)
  //   frames [96..159] -> wrapped back to frame 32, must match frames [32..95] exactly!
  std::vector<float> out(160 * 2, 0.0f);
  const size_t got = dec.ReadStereoFloat(out.data(), 160, true);
  CHECK(got == 160u);

  bool all_finite = true;
  float max_abs = 0.0f;
  for (float s : out) {
    if (!std::isfinite(s)) all_finite = false;
    max_abs = std::max(max_abs, std::fabs(s));
  }
  CHECK(all_finite);
  CHECK(max_abs > 0.005f);

  // Exact sample wrap check from frame 96 back to frame 32 across all 64 looped frames (L & R).
  bool exact_wrap = true;
  for (size_t f = 0; f < 64; ++f) {
    if (out[(32 + f) * 2 + 0] != out[(96 + f) * 2 + 0] ||
        out[(32 + f) * 2 + 1] != out[(96 + f) * 2 + 1]) {
      exact_wrap = false;
      break;
    }
  }
  CHECK(exact_wrap);

  // Reset + non-looping decode stops cleanly at total_samples = 128.
  dec.Reset();
  std::vector<float> full(200 * 2, 0.0f);
  const size_t non_loop = dec.ReadStereoFloat(full.data(), 200, false);
  CHECK(non_loop == 128u);
  CHECK(dec.ReadStereoFloat(full.data(), 32, false) == 0u);

  // Non-block-aligned loop check: loop_start=40, loop_end=100, total=128.
  const auto unaligned_bytes = BuildSyntheticAdxV3(44100, 2, 128, true, 40, 100, 500);
  const auto unaligned_path = MakeTempFilePath("unaligned_loop.adx");
  WriteAllBytes(unaligned_path, unaligned_bytes);
  CHECK(dec.Open(unaligned_path));
  std::vector<float> uout(160 * 2, 0.0f);
  CHECK(dec.ReadStereoFloat(uout.data(), 160, true) == 160u);
  bool unaligned_wrap = true;
  for (size_t f = 0; f < 60; ++f) {
    if (uout[(40 + f) * 2 + 0] != uout[(100 + f) * 2 + 0] ||
        uout[(40 + f) * 2 + 1] != uout[(100 + f) * 2 + 1]) {
      unaligned_wrap = false;
      break;
    }
  }
  CHECK(unaligned_wrap);

  // Mono ADX duplicates L == R.
  const auto mono_bytes = BuildSyntheticAdxV3(22050, 1, 64, false, 0, 0, 500);
  const auto mono_path = MakeTempFilePath("mono_test.adx");
  WriteAllBytes(mono_path, mono_bytes);
  CHECK(dec.Open(mono_path));
  std::vector<float> mout(64 * 2, 0.0f);
  CHECK(dec.ReadStereoFloat(mout.data(), 64, false) == 64u);
  bool mono_dup = true;
  for (size_t f = 0; f < 64; ++f) {
    if (mout[f * 2 + 0] != mout[f * 2 + 1]) mono_dup = false;
  }
  CHECK(mono_dup);

  dec.Close();
  std::error_code ec;
  std::filesystem::remove(path, ec);
  std::filesystem::remove(unaligned_path, ec);
  std::filesystem::remove(mono_path, ec);
}

void TestLoudnessMeterCalibration() {
  using namespace doa4::jukebox;

  // Verify both reference constants exist and match empirical DOA4 calibration.
  CHECK(loudness::kDefaultDoa4ReferenceLufs == -18.0);
  CHECK(loudness::kDoa4ReferenceBgmLufs == -25.4);

  // 1 kHz stereo sine at -14 dBFS peak -> within +/-0.3 LU of -14.0 LUFS at both 48 kHz and 44.1 kHz.
  for (uint32_t sr : {48000u, 44100u}) {
    const size_t frames = size_t(sr) * 3u;
    const double amp = std::pow(10.0, -14.0 / 20.0);
    std::vector<float> sine(frames * 2u, 0.0f);
    for (size_t i = 0; i < frames; ++i) {
      const float s = float(amp * std::sin(2.0 * kPi * 1000.0 * double(i) / double(sr)));
      sine[i * 2u + 0u] = s;
      sine[i * 2u + 1u] = s;
    }
    loudness::Meter meter;
    meter.Reset(sr, 2u);
    meter.Feed(sine.data(), frames);
    const auto m = meter.Finish();
    CHECK(m.valid);
    CHECK(std::isfinite(m.integrated_lufs));
    CHECK(std::fabs(m.integrated_lufs - (-14.0)) <= 0.3);
    CHECK(std::fabs(m.sample_peak - float(amp)) <= 0.002f);

    const auto g = loudness::ComputeCalibratedGain(m, -18.0);
    CHECK(std::isfinite(g.gain_db));
    CHECK(std::isfinite(g.linear_gain));
    CHECK(std::fabs(g.gain_db - (-4.0f)) <= 0.35f);
    CHECK(!g.peak_clamped);
  }

  // Silent all-zero input returns valid=false, finite -70.0 LUFS sentinel, and unity gain without NaN/Inf.
  {
    loudness::Meter meter;
    meter.Reset(48000u, 2u);
    std::vector<float> zeros(48000u * 2u, 0.0f);
    meter.Feed(zeros.data(), 48000u);
    const auto m = meter.Finish();
    CHECK(!m.valid);
    CHECK(std::isfinite(m.integrated_lufs));
    CHECK(m.integrated_lufs == -70.0);
    CHECK(std::isfinite(m.sample_peak));
    CHECK(m.sample_peak == 0.0f);
    const auto g = loudness::ComputeCalibratedGain(m, -18.0);
    CHECK(std::isfinite(g.gain_db));
    CHECK(std::isfinite(g.linear_gain));
    CHECK(g.gain_db == 0.0f);
    CHECK(g.linear_gain == 1.0f);
    CHECK(!g.peak_clamped);
  }

  // Short (<400 ms) input returns valid=false with finite integrated_lufs and sample_peak.
  {
    loudness::Meter meter;
    meter.Reset(48000u, 2u);
    std::vector<float> short_buf(4800u * 2u, 0.25f);  // 100 ms
    meter.Feed(short_buf.data(), 4800u);
    const auto m = meter.Finish();
    CHECK(!m.valid);
    CHECK(std::isfinite(m.integrated_lufs));
    CHECK(m.integrated_lufs == -70.0);
    CHECK(std::isfinite(m.sample_peak));
    CHECK(std::fabs(m.sample_peak - 0.25f) <= 1e-6f);
  }

  // Invalid sample rate returns valid=false with finite integrated_lufs and sample_peak.
  {
    loudness::Meter meter;
    meter.Reset(0u, 2u);
    const auto m = meter.Finish();
    CHECK(!m.valid);
    CHECK(std::isfinite(m.integrated_lufs));
    CHECK(m.integrated_lufs == -70.0);
    CHECK(std::isfinite(m.sample_peak));
  }

  // Non-finite input samples do not poison the meter into NaN/Inf.
  {
    loudness::Meter meter;
    meter.Reset(48000u, 2u);
    std::vector<float> bad(48000u * 2u, std::numeric_limits<float>::quiet_NaN());
    bad[0] = std::numeric_limits<float>::infinity();
    meter.Feed(bad.data(), 48000u);
    const auto m = meter.Finish();
    CHECK(!m.valid);
    CHECK(std::isfinite(m.integrated_lufs));
    CHECK(m.integrated_lufs == -70.0);
    CHECK(std::isfinite(m.sample_peak));
    const auto g = loudness::ComputeCalibratedGain(m, -18.0);
    CHECK(std::isfinite(g.linear_gain) && g.linear_gain == 1.0f);
  }

  // Brickwalled peak=1.0f track with quiet LUFS clamps peak * linear_gain <= 0.89f and sets peak_clamped=true.
  {
    const loudness::Measurement quiet_peaky{-28.0, 1.0f, true};
    const auto g = loudness::ComputeCalibratedGain(quiet_peaky, -18.0);
    CHECK(g.peak_clamped);
    CHECK(std::isfinite(g.linear_gain));
    CHECK(std::isfinite(g.gain_db));
    CHECK(quiet_peaky.sample_peak * g.linear_gain <= 0.89f);
    CHECK(quiet_peaky.sample_peak * g.linear_gain >= 0.889f);
  }

  // Loud track clamps gain_db >= -24.0f.
  {
    const loudness::Measurement very_loud{15.0, 1.0f, true};
    const auto g = loudness::ComputeCalibratedGain(very_loud, -18.0);
    CHECK(g.gain_db >= -24.0f);
    CHECK(std::fabs(g.gain_db - (-24.0f)) <= 0.001f);
    CHECK(!g.peak_clamped);
  }

  // Quiet track with tiny peak clamps gain_db <= +12.0f.
  {
    const loudness::Measurement very_quiet{-45.0, 0.05f, true};
    const auto g = loudness::ComputeCalibratedGain(very_quiet, -18.0);
    CHECK(g.gain_db <= 12.0f);
    CHECK(std::fabs(g.gain_db - 12.0f) <= 0.001f);
    CHECK(!g.peak_clamped);
  }

  // Invalid / non-finite reference_lufs or externally supplied non-finite integrated_lufs returns unity gain safely.
  {
    const loudness::Measurement valid_m{-18.0, 0.5f, true};
    const auto g = loudness::ComputeCalibratedGain(valid_m, std::numeric_limits<double>::quiet_NaN());
    CHECK(g.linear_gain == 1.0f && g.gain_db == 0.0f && !g.peak_clamped);
    const loudness::Measurement inf_m{-std::numeric_limits<double>::infinity(), 0.5f, true};
    const auto g2 = loudness::ComputeCalibratedGain(inf_m, -18.0);
    CHECK(std::isfinite(g2.linear_gain) && g2.linear_gain == 1.0f && g2.gain_db == 0.0f && !g2.peak_clamped);
  }
}

void TestResampler() {
  using namespace doa4::jukebox;

  // 44.1 kHz -> 48 kHz sine continuity and expected frame count.
  const uint32_t src_rate = 44100u;
  const uint32_t dst_rate = 48000u;
  const size_t in_frames = src_rate;  // 1 second
  std::vector<float> in(in_frames * 2u, 0.0f);
  for (size_t i = 0; i < in_frames; ++i) {
    const float s = float(0.5 * std::sin(2.0 * kPi * 440.0 * double(i) / double(src_rate)));
    in[i * 2u + 0u] = s;
    in[i * 2u + 1u] = -s;
  }

  loudness::StereoResampler rs;
  rs.Reset(src_rate, dst_rate);
  std::vector<float> out(50000u * 2u, 0.0f);
  size_t consumed = 0;
  const size_t produced = rs.Process(in.data(), in_frames, out.data(), 50000u, &consumed);

  CHECK(consumed == in_frames);
  CHECK(produced >= 47990u && produced <= 48010u);

  bool finite = true;
  bool smooth = true;
  double max_err = 0.0;
  for (size_t i = 0; i < produced; ++i) {
    const float l = out[i * 2u + 0u];
    const float r = out[i * 2u + 1u];
    if (!std::isfinite(l) || !std::isfinite(r)) finite = false;
    if (i > 10 && i + 10 < produced) {
      const float expected = float(0.5 * std::sin(2.0 * kPi * 440.0 * double(i) / double(dst_rate)));
      max_err = std::max(max_err, std::fabs(double(l - expected)));
      if (std::fabs(l + r) > 1e-5f) smooth = false;
      if (std::fabs(l - out[(i - 1) * 2u]) > 0.05f) smooth = false;
    }
  }
  CHECK(finite);
  CHECK(smooth);
  CHECK(max_err < 0.005);

  // Passthrough when src_rate == dst_rate is exact.
  rs.Reset(48000u, 48000u);
  std::vector<float> same(256u * 2u, 0.0f);
  size_t same_consumed = 0;
  const size_t same_produced = rs.Process(in.data(), 256u, same.data(), 256u, &same_consumed);
  CHECK(same_consumed == 256u);
  CHECK(same_produced == 256u);
  CHECK(same[17] == in[17]);

  // Zero sample rate fails safely.
  rs.Reset(0u, 48000u);
  CHECK(rs.Process(in.data(), 64u, same.data(), 64u, &same_consumed) == 0u);
  CHECK(same_consumed == 0u);
}

void TestAfsXwbId3Wav() {
  using namespace doa4::jukebox;

  // 1) Synthetic AFS with filename table (2 entries).
  {
    std::vector<uint8_t> afs(4096, 0);
    afs[0] = 'A';
    afs[1] = 'F';
    afs[2] = 'S';
    afs[3] = 0;
    PutLe32(afs, 4, 2u);
    PutLe32(afs, 8, 2048u);   // entry 0 offset
    PutLe32(afs, 12, 128u);   // entry 0 size
    PutLe32(afs, 16, 2200u);  // entry 1 offset
    PutLe32(afs, 20, 64u);    // entry 1 size
    PutLe32(afs, 24, 3072u);  // filename table offset
    PutLe32(afs, 28, 96u);    // filename table size (2 * 48)
    std::memcpy(afs.data() + 3072, "track_one.adx", 13);
    std::memcpy(afs.data() + 3072 + 48, "dummy.adx", 9);

    auto read_mem = [&afs](uint64_t off, void* dst, size_t n) {
      if (off > afs.size() || n > afs.size() - off) return false;
      std::memcpy(dst, afs.data() + off, n);
      return true;
    };

    std::vector<containers::AfsEntry> entries;
    CHECK(containers::ParseAfsTable(read_mem, afs.size(), entries));
    CHECK(entries.size() == 2u);
    if (entries.size() == 2u) {
      CHECK(entries[0].offset == 2048u && entries[0].size == 128u && entries[0].name == "track_one.adx");
      CHECK(entries[1].offset == 2200u && entries[1].size == 64u && entries[1].name == "dummy.adx");
    }

    // Truncated/overflowing AFS entry rejected without modifying existing out.
    PutLe32(afs, 20, 0xFFFF0000u);
    std::vector<containers::AfsEntry> bad_out;
    CHECK(!containers::ParseAfsTable(read_mem, afs.size(), bad_out));
  }

  // 2) Synthetic big-endian XWB v23 (1-bit format tag, seg_start=8) and v40 (2-bit format tag, seg_start=8)
  //    plus v42 header offset check (seg_start=12).
  auto build_xwb = [](uint32_t version, uint32_t mini_fmt, uint32_t duration_samples,
                      uint32_t play_len, uint32_t loop_start, uint32_t loop_len) {
    const uint32_t seg_start = (version < 42u) ? 8u : 12u;
    const uint32_t bank_off = 64u;
    const uint32_t bank_len = 96u;
    const uint32_t meta_off = 160u;
    const uint32_t meta_len = 24u;
    const uint32_t data_off = 2048u;
    std::vector<uint8_t> xwb(data_off + play_len, 0);
    std::memcpy(xwb.data(), "DNBW", 4);
    PutBe32(xwb, 4, version);
    // seg 0: BankData
    PutBe32(xwb, seg_start + 0, bank_off);
    PutBe32(xwb, seg_start + 4, bank_len);
    // seg 1: EntryMetaData
    PutBe32(xwb, seg_start + 8, meta_off);
    PutBe32(xwb, seg_start + 12, meta_len);
    // seg 4: EntryWaveData
    PutBe32(xwb, seg_start + 32, data_off);
    PutBe32(xwb, seg_start + 36, play_len);

    // BankData
    PutBe32(xwb, bank_off + 0, 0x00000001u);  // streaming
    PutBe32(xwb, bank_off + 4, 1u);           // entry count
    PutBe32(xwb, bank_off + 72, 24u);         // entry metadata size
    PutBe32(xwb, bank_off + 76, 64u);         // entry name size
    PutBe32(xwb, bank_off + 80, 2048u);       // alignment

    // Entry 0 metadata (24 bytes)
    PutBe32(xwb, meta_off + 0, (duration_samples << 4) | 0u);
    PutBe32(xwb, meta_off + 4, mini_fmt);
    PutBe32(xwb, meta_off + 8, 0u);
    PutBe32(xwb, meta_off + 12, play_len);
    PutBe32(xwb, meta_off + 16, loop_start);
    PutBe32(xwb, meta_off + 20, loop_len);
    return xwb;
  };

  {
    // XWB v23: DOA4 layout 0x800BB805 -> tag=1 (XMA), ch=2, sr=48000.
    const auto xwb23 = build_xwb(23u, 0x800BB805u, 480000u, 1024u, 0x20u, 0x5000u);
    auto read_mem = [&xwb23](uint64_t off, void* dst, size_t n) {
      if (off > xwb23.size() || n > xwb23.size() - off) return false;
      std::memcpy(dst, xwb23.data() + off, n);
      return true;
    };
    const auto info = containers::ParseXwbHeader(read_mem, xwb23.size());
    CHECK(info.has_value());
    if (info.has_value()) {
      CHECK(info->version == 23u);
      CHECK(info->data_segment_offset == 2048u);
      CHECK(info->entries.size() == 1u);
      const auto& e = info->entries[0];
      CHECK(e.format_tag == 1u);
      CHECK(e.channels == 2u);
      CHECK(e.sample_rate == 48000u);
      CHECK(e.duration_samples == 480000u);
      CHECK(e.play_offset == 0u);
      CHECK(e.play_length == 1024u);
      CHECK(e.loop_start == 0x20u);
      CHECK(e.loop_length == 0x5000u);
    }
  }

  {
    // XWB v40: DOAX2 layout 0x82158889 -> tag=1 (XMA), ch=2, sr=44100.
    const auto xwb40 = build_xwb(40u, 0x82158889u, 441000u, 2048u, 384u, 440000u);
    auto read_mem = [&xwb40](uint64_t off, void* dst, size_t n) {
      if (off > xwb40.size() || n > xwb40.size() - off) return false;
      std::memcpy(dst, xwb40.data() + off, n);
      return true;
    };
    const auto info = containers::ParseXwbHeader(read_mem, xwb40.size());
    CHECK(info.has_value());
    if (info.has_value()) {
      CHECK(info->version == 40u);
      CHECK(info->data_segment_offset == 2048u);
      CHECK(info->entries.size() == 1u);
      const auto& e = info->entries[0];
      CHECK(e.format_tag == 1u);
      CHECK(e.channels == 2u);
      CHECK(e.sample_rate == 44100u);
      CHECK(e.duration_samples == 441000u);
      CHECK(e.play_length == 2048u);
      CHECK(e.loop_start == 384u);
      CHECK(e.loop_length == 440000u);
    }
  }

  {
    // XWB v42 (seg_start=12) parses cleanly too.
    const auto xwb42 = build_xwb(42u, 0x82177009u, 96000u, 512u, 0u, 96000u);
    auto read_mem = [&xwb42](uint64_t off, void* dst, size_t n) {
      if (off > xwb42.size() || n > xwb42.size() - off) return false;
      std::memcpy(dst, xwb42.data() + off, n);
      return true;
    };
    const auto info = containers::ParseXwbHeader(read_mem, xwb42.size());
    CHECK(info.has_value());
    if (info.has_value()) {
      CHECK(info->version == 42u);
      CHECK(info->entries.size() == 1u);
      CHECK(info->entries[0].sample_rate == 48000u);
    }
  }

  // 3) ID3v2.3 (TIT2 UTF-16LE BOM + TPE1 Latin-1) and ID3v1 fallback, plus id3v2_size with v2.4 footer.
  {
    std::vector<uint8_t> v2;
    auto push_frame = [&v2](const char id[4], const std::vector<uint8_t>& payload) {
      for (int i = 0; i < 4; ++i) v2.push_back(uint8_t(id[i]));
      const size_t sz_off = v2.size();
      v2.resize(sz_off + 4, 0);
      PutBe32(v2, sz_off, uint32_t(payload.size()));
      v2.push_back(0);
      v2.push_back(0);
      v2.insert(v2.end(), payload.begin(), payload.end());
    };
    std::vector<uint8_t> head(10, 0);
    head[0] = 'I';
    head[1] = 'D';
    head[2] = '3';
    head[3] = 3;  // ID3v2.3
    // TIT2: UTF-16LE with BOM: "Beach"
    std::vector<uint8_t> tit2 = {0x01, 0xFF, 0xFE, 'B', 0, 'e', 0, 'a', 0, 'c', 0, 'h', 0};
    push_frame("TIT2", tit2);
    // TPE1: Latin-1: "Caf\xE9" -> UTF-8 "Caf\xC3\xA9"
    std::vector<uint8_t> tpe1 = {0x00, 'C', 'a', 'f', 0xE9};
    push_frame("TPE1", tpe1);
    PutSynchsafe32(head, 6, uint32_t(v2.size()));
    head.insert(head.end(), v2.begin(), v2.end());

    const auto tags = containers::ParseId3Tags(head, {});
    CHECK(tags.title == "Beach");
    CHECK(tags.artist == "Caf\xC3\xA9");
    CHECK(tags.id3v2_size == head.size());
  }

  {
    // ID3v2.4 with footer flag sets id3v2_size = 10 + tag_size + 10.
    std::vector<uint8_t> head(10, 0);
    head[0] = 'I';
    head[1] = 'D';
    head[2] = '3';
    head[3] = 4;     // ID3v2.4
    head[5] = 0x10;  // footer present
    PutSynchsafe32(head, 6, 128u);
    const auto tags = containers::ParseId3Tags(head, {});
    CHECK(tags.id3v2_size == 148u);
  }

  {
    // ID3v1 fallback when no ID3v2 header exists.
    std::vector<uint8_t> tail(128, 0);
    std::memcpy(tail.data(), "TAG", 3);
    std::memcpy(tail.data() + 3, "Island Theme   ", 15);
    std::memcpy(tail.data() + 33, "Sunset Band", 11);
    const auto tags = containers::ParseId3Tags({}, tail);
    CHECK(tags.title == "Island Theme");
    CHECK(tags.artist == "Sunset Band");
    CHECK(tags.id3v2_size == 0u);
  }

  // 4) WAV write + streaming loop read-back.
  {
    const size_t frames = 64u;
    std::vector<int16_t> pcm(frames * 2u, 0);
    for (size_t i = 0; i < frames; ++i) {
      pcm[i * 2u + 0u] = int16_t(i * 100);
      pcm[i * 2u + 1u] = int16_t(-int32_t(i) * 100);
    }
    const auto wav_path = MakeTempFilePath("roundtrip.wav");
    CHECK(containers::WriteWavPcm16(wav_path, pcm.data(), frames, 48000u, 2u));

    containers::WavStreamReader reader;
    CHECK(reader.Open(wav_path, 16u, 48u));
    std::vector<float> out(80u * 2u, 0.0f);
    // Pass 1: frames [0..47], then wrap to [16..47] -> total 80 frames.
    CHECK(reader.ReadStereoFloat(out.data(), 80u, true) == 80u);
    CHECK(std::fabs(out[16u * 2u + 0u] - float(1600) / 32768.0f) < 1e-6f);
    CHECK(std::fabs(out[48u * 2u + 0u] - out[16u * 2u + 0u]) < 1e-6f);
    CHECK(std::fabs(out[79u * 2u + 1u] - out[47u * 2u + 1u]) < 1e-6f);

    // Reset + non-looping stops at total_frames = 64.
    reader.Reset();
    std::vector<float> full(100u * 2u, 0.0f);
    CHECK(reader.ReadStereoFloat(full.data(), 100u, false) == 64u);
    CHECK(reader.ReadStereoFloat(full.data(), 16u, false) == 0u);

    reader.Close();
    std::error_code ec;
    std::filesystem::remove(wav_path, ec);
  }
}

}  // namespace

int main() {
  TestAdxHeaderAndLoopWrap();
  TestLoudnessMeterCalibration();
  TestResampler();
  TestAfsXwbId3Wav();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
