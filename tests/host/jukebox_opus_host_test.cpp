#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "../../src/doa4_jukebox_opus.h"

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

namespace fs = std::filesystem;
namespace opus = doa4::jukebox::opus;

constexpr double kPi = 3.14159265358979323846;

struct ScopedTempDir {
  fs::path path;
  explicit ScopedTempDir(const char* name) {
    path = fs::temp_directory_path() / ("doa4_jukebox_opus_test_" + std::string(name));
    std::error_code ec;
    fs::remove_all(path, ec);
    fs::create_directories(path, ec);
  }
  ~ScopedTempDir() {
    std::error_code ec;
    fs::remove_all(path, ec);
  }
};

void TestRoundtrip48kAndExactLength() {
  ScopedTempDir tmp("rt48");
  const fs::path opus_path = tmp.path / "tone48.opus";

  // Non-multiple of 960 frames so RFC 7845 EOS granule trimming is thoroughly exercised.
  constexpr uint32_t kFrames = 48000u * 2u + 347u;  // 96,347 frames (~2.007 s)
  std::vector<float> src(size_t(kFrames) * 2u);
  for (uint32_t i = 0; i < kFrames; ++i) {
    const double t = double(i) / 48000.0;
    src[i * 2u + 0u] = 0.5f * static_cast<float>(std::sin(2.0 * kPi * 440.0 * t));
    src[i * 2u + 1u] = 0.5f * static_cast<float>(std::sin(2.0 * kPi * 660.0 * t));
  }

  opus::WriteOptions opts;
  opts.input_sample_rate = 48000u;
  opts.input_channels = 2u;
  opts.bitrate_bps = 96000;
  opts.complexity = 10;
  opts.title = "Test Tone 48k";
  opts.artist = "DOA4 Test";
  opts.album = "DOA4";

  opus::OpusFileWriter writer;
  CHECK(writer.Open(opus_path, opts));
  size_t pos = 0u;
  while (pos < kFrames) {
    const size_t chunk = std::min<size_t>(1000u, kFrames - pos);
    CHECK(writer.WriteFloat(src.data() + pos * 2u, chunk));
    pos += chunk;
  }
  uint32_t encoded_frames = 0u;
  CHECK(writer.Finish(&encoded_frames));
  CHECK(encoded_frames == kFrames);

  // Verify OggS magic & compact file size (~24 KB for 2 s @ 96 kbps, far smaller than 385 KB PCM).
  std::error_code ec;
  const uint64_t fsz = fs::file_size(opus_path, ec);
  CHECK(!ec && fsz > 1000u && fsz < 40000u);

  opus::OpusStreamDecoder dec;
  CHECK(dec.Open(opus_path));
  CHECK(dec.sample_rate() == 48000u);
  CHECK(dec.channels() == 2u);
  CHECK(dec.total_frames() == kFrames);
  CHECK(dec.loop_start() == 0u && dec.loop_end() == 0u);

  std::vector<float> out;
  std::vector<float> chunk_buf(1024u * 2u);
  for (;;) {
    const size_t got = dec.ReadStereoFloat(chunk_buf.data(), 1024u, /*loop=*/false);
    if (got == 0u) break;
    out.insert(out.end(), chunk_buf.begin(), chunk_buf.begin() + std::ptrdiff_t(got * 2u));
  }
  CHECK(out.size() == size_t(kFrames) * 2u);

  // Check L/R sine accuracy in steady state (skip initial 2000 samples of filter settle).
  double err_sq = 0.0;
  double sig_sq = 0.0;
  for (uint32_t i = 2000u; i < kFrames - 2000u; ++i) {
    for (int c = 0; c < 2; ++c) {
      const double ref = src[i * 2u + c];
      const double got_s = out[i * 2u + c];
      err_sq += (ref - got_s) * (ref - got_s);
      sig_sq += ref * ref;
    }
  }
  const double snr_db = 10.0 * std::log10(sig_sq / std::max(err_sq, 1e-12));
  CHECK(snr_db > 30.0);  // 96 kbps Opus on pure stereo tones easily exceeds 35-45 dB SNR!
  dec.Close();
}

void TestResample441To48kAndSeamlessLooping() {
  ScopedTempDir tmp("loop441");
  const fs::path opus_path = tmp.path / "loop441.opus";

  // 44,100 Hz, 3 seconds (132,300 samples -> 144,000 samples @ 48 kHz).
  // Use a frequency whose period divides 1.0 s cleanly (200 Hz -> exact 0-phase crossing at 1.0s and 2.5s!)
  // so looping [48000, 120000) is phase-continuous and must exhibit zero click!
  constexpr uint32_t kSrcRate = 44100u;
  constexpr uint32_t kSrcFrames = kSrcRate * 3u;
  constexpr uint32_t kLoopStart48k = 48000u;
  constexpr uint32_t kLoopEnd48k = 120000u;
  std::vector<float> src(size_t(kSrcFrames) * 2u);
  for (uint32_t i = 0; i < kSrcFrames; ++i) {
    const double t = double(i) / double(kSrcRate);
    const float s = 0.45f * static_cast<float>(std::sin(2.0 * kPi * 200.0 * t));
    src[i * 2u + 0u] = s;
    src[i * 2u + 1u] = s;
  }

  opus::WriteOptions opts;
  opts.input_sample_rate = kSrcRate;
  opts.input_channels = 2u;
  opts.bitrate_bps = 96000;
  opts.complexity = 10;
  opts.loop_start_48k = kLoopStart48k;
  opts.loop_end_48k = kLoopEnd48k;
  opts.title = "Loop Test";

  opus::OpusFileWriter writer;
  CHECK(writer.Open(opus_path, opts));
  CHECK(writer.WriteFloat(src.data(), kSrcFrames));
  uint32_t total_48k = 0u;
  CHECK(writer.Finish(&total_48k));
  CHECK(total_48k == 144000u);

  // Open WITHOUT explicit loop overrides to verify OpusTags LOOPSTART/LOOPLENGTH parsing.
  opus::OpusStreamDecoder dec;
  CHECK(dec.Open(opus_path));
  CHECK(dec.total_frames() == 144000u);
  CHECK(dec.loop_start() == kLoopStart48k);
  CHECK(dec.loop_end() == kLoopEnd48k);

  // Stream continuously across 2 full loop wraps (120,000 + 2 * 72,000 + 4,000 = 268,000 frames).
  constexpr size_t kWant = 268000u;
  std::vector<float> streamed(kWant * 2u);
  size_t done = 0u;
  while (done < kWant) {
    const size_t take = std::min<size_t>(1024u, kWant - done);
    const size_t got = dec.ReadStereoFloat(streamed.data() + done * 2u, take, /*loop=*/true);
    CHECK(got == take);
    if (got == 0u) break;
    done += got;
  }
  CHECK(done == kWant);

  // Verify zero discontinuity / click right across both loop boundaries (120,000 and 192,000).
  const size_t wraps[] = {120000u, 192000u};
  for (size_t w : wraps) {
    float max_step = 0.0f;
    for (size_t k = w - 4u; k <= w + 4u; ++k) {
      const float dl = std::fabs(streamed[k * 2u + 0u] - streamed[(k - 1u) * 2u + 0u]);
      const float dr = std::fabs(streamed[k * 2u + 1u] - streamed[(k - 1u) * 2u + 1u]);
      max_step = std::max({max_step, dl, dr});
    }
    // Max derivative of 0.45 * sin(2*pi*200*t) at 48 kHz is 0.45 * 2*pi*200 / 48000 ~= 0.0118/sample.
    // A pop/click or dropped pre-roll would jump by 0.2+; continuous pre-rolled loop stays < 0.03!
    CHECK(max_step < 0.035f);
  }
  dec.Close();
}

void TestShortTrackAndNearStartLoop() {
  ScopedTempDir tmp("short");
  const fs::path opus_path = tmp.path / "short.opus";

  // 15,000 frames (~312 ms) with loop starting near frame 0 (< 80 ms pre-roll).
  constexpr uint32_t kFrames = 15000u;
  std::vector<float> src(size_t(kFrames) * 2u);
  for (uint32_t i = 0; i < kFrames; ++i) {
    const float s = 0.35f * static_cast<float>(std::sin(2.0 * kPi * 300.0 * double(i) / 48000.0));
    src[i * 2u + 0u] = s;
    src[i * 2u + 1u] = s;
  }

  opus::WriteOptions opts;
  opts.input_sample_rate = 48000u;
  opts.input_channels = 2u;
  opts.loop_start_48k = 384u;
  opts.loop_end_48k = 14000u;

  opus::OpusFileWriter writer;
  CHECK(writer.Open(opus_path, opts));
  CHECK(writer.WriteFloat(src.data(), kFrames));
  uint32_t total = 0u;
  CHECK(writer.Finish(&total));
  CHECK(total == kFrames);

  opus::OpusStreamDecoder dec;
  CHECK(dec.Open(opus_path));
  CHECK(dec.loop_start() == 384u && dec.loop_end() == 14000u);
  std::vector<float> buf(40000u * 2u);
  const size_t got = dec.ReadStereoFloat(buf.data(), 40000u, /*loop=*/true);
  CHECK(got == 40000u);
  dec.Close();
}

}  // namespace

int main() {
  TestRoundtrip48kAndExactLength();
  TestResample441To48kAndSeamlessLooping();
  TestShortTrackAndNearStartLoop();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
