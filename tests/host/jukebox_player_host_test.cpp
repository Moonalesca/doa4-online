// Host test for JukeboxPlayer, Runtime swap guard, and ImportGameMusic after_swap RAII contract.
// Compiles SDK-free using DOA4_JUKEBOX_HOST_TEST stubs for XMA/MP3 decoders and IAudioSystem.
#include "../../src/doa4_jukebox_import.h"
#include "../../src/doa4_jukebox_player.h"
#include "../../src/doa4_jukebox_runtime.h"

#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <print>
#include <span>
#include <string>
#include <thread>
#include <vector>

namespace rex::apu {
class IAudioSystem {
 public:
  virtual ~IAudioSystem() = default;
  virtual void SetHostMixCallback(
      std::function<bool(std::span<float, doa4::jukebox::kPlayerPlanarFrameSamples>)>) = 0;
};
}  // namespace rex::apu

namespace {

namespace fs = std::filesystem;
using namespace doa4::jukebox;
using namespace doa4::jukebox_import;

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::println("FAIL line {}: {}", line, expr);
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

struct FakeAudioSystem : rex::apu::IAudioSystem {
  std::function<bool(std::span<float, kPlayerPlanarFrameSamples>)> cb;
  void SetHostMixCallback(
      std::function<bool(std::span<float, kPlayerPlanarFrameSamples>)> fn) override {
    cb = std::move(fn);
  }
};

std::atomic<bool> g_cb_active{false};
void TestActiveChangedCb(bool active) {
  g_cb_active.store(active, std::memory_order_release);
}

void WriteLe16(std::vector<uint8_t>& out, uint16_t v) {
  out.push_back(uint8_t(v & 0xFFu));
  out.push_back(uint8_t((v >> 8) & 0xFFu));
}

void WriteLe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(uint8_t(v & 0xFFu));
  out.push_back(uint8_t((v >> 8) & 0xFFu));
  out.push_back(uint8_t((v >> 16) & 0xFFu));
  out.push_back(uint8_t((v >> 24) & 0xFFu));
}

void WriteBe16(std::vector<uint8_t>& buf, size_t off, uint16_t v) {
  buf[off + 0] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 1] = uint8_t(v & 0xFFu);
}

void WriteBe32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t((v >> 24) & 0xFFu);
  buf[off + 1] = uint8_t((v >> 16) & 0xFFu);
  buf[off + 2] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 3] = uint8_t(v & 0xFFu);
}

void PutLe32At(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t(v & 0xFFu);
  buf[off + 1] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 2] = uint8_t((v >> 16) & 0xFFu);
  buf[off + 3] = uint8_t((v >> 24) & 0xFFu);
}

std::vector<uint8_t> BuildAdxV3(uint32_t sample_rate, uint8_t channels, uint32_t total_samples) {
  constexpr uint16_t kCopyrightOffset = 0x34u;
  constexpr uint32_t kDataOffset = kCopyrightOffset + 4u;
  const uint32_t num_blocks = (total_samples + 31u) / 32u;
  std::vector<uint8_t> buf(kDataOffset + size_t(num_blocks) * 18u * size_t(channels), 0u);
  buf[0] = 0x80u;
  buf[1] = 0x00u;
  WriteBe16(buf, 0x02, kCopyrightOffset);
  buf[0x04] = 3u;
  buf[0x05] = 18u;
  buf[0x06] = 4u;
  buf[0x07] = channels;
  WriteBe32(buf, 0x08, sample_rate);
  WriteBe32(buf, 0x0C, total_samples);
  WriteBe16(buf, 0x10, 0u);
  buf[0x12] = 3u;
  buf[0x13] = 0u;
  std::memcpy(buf.data() + kDataOffset - 6u, "(c)CRI", 6u);
  for (uint32_t b = 0; b < num_blocks; ++b) {
    const uint8_t nibble = (b & 1u) ? 0x04u : 0x0Cu;
    const uint8_t packed = uint8_t((nibble << 4) | nibble);
    for (uint8_t ch = 0; ch < channels; ++ch) {
      const size_t off = kDataOffset + (size_t(b) * channels + ch) * 18u;
      WriteBe16(buf, off, 1200u);
      std::memset(buf.data() + off + 2u, packed, 16u);
    }
  }
  return buf;
}

std::vector<uint8_t> BuildSingleFileAfs(const std::string& name, const std::vector<uint8_t>& data) {
  auto align2k = [](uint32_t v) { return (v + 2047u) & ~2047u; };
  const uint32_t data_off = align2k(8u + 8u + 8u);
  const uint32_t dir_off = align2k(data_off + static_cast<uint32_t>(data.size()));
  const uint32_t dir_sz = 48u;
  std::vector<uint8_t> out(dir_off + dir_sz, 0u);
  out[0] = 'A';
  out[1] = 'F';
  out[2] = 'S';
  out[3] = 0u;
  PutLe32At(out, 4u, 1u);
  PutLe32At(out, 8u, data_off);
  PutLe32At(out, 12u, static_cast<uint32_t>(data.size()));
  std::memcpy(out.data() + data_off, data.data(), data.size());
  PutLe32At(out, 16u, dir_off);
  PutLe32At(out, 20u, dir_sz);
  std::memcpy(out.data() + dir_off, name.data(), std::min<size_t>(31u, name.size()));
  return out;
}

void WriteBytes(const fs::path& path, const std::vector<uint8_t>& bytes) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
}

void WriteConstantPcm16Wav(const fs::path& path, uint32_t sample_rate, uint32_t frames,
                           int16_t left_sample, int16_t right_sample) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  const uint32_t data_bytes = frames * 4u;
  std::vector<uint8_t> buf;
  buf.reserve(44u + data_bytes);
  buf.insert(buf.end(), {'R', 'I', 'F', 'F'});
  WriteLe32(buf, 36u + data_bytes);
  buf.insert(buf.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
  WriteLe32(buf, 16u);
  WriteLe16(buf, 1u);  // PCM
  WriteLe16(buf, 2u);  // stereo
  WriteLe32(buf, sample_rate);
  WriteLe32(buf, sample_rate * 4u);
  WriteLe16(buf, 4u);
  WriteLe16(buf, 16u);
  buf.insert(buf.end(), {'d', 'a', 't', 'a'});
  WriteLe32(buf, data_bytes);
  for (uint32_t i = 0; i < frames; ++i) {
    WriteLe16(buf, static_cast<uint16_t>(left_sample));
    WriteLe16(buf, static_cast<uint16_t>(right_sample));
  }
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(reinterpret_cast<const char*>(buf.data()), static_cast<std::streamsize>(buf.size()));
}

TrackInfo MakeWavTrack(Game game, const std::string& id, const fs::path& wav_path,
                       float linear_gain = 1.0f) {
  TrackInfo t;
  t.id = id;
  t.title = id;
  t.subtitle = "Test";
  t.category = "Stage";
  t.game = game;
  t.format = AudioFormat::kWav;
  t.available = true;
  t.default_in_pool = true;
  t.file_path = wav_path;
  t.sample_rate = 48000u;
  t.channels = 2u;
  t.linear_gain = linear_gain;
  return t;
}

bool WaitUntil(const std::function<bool()>& pred,
               std::chrono::milliseconds timeout = std::chrono::milliseconds(1500)) {
  const auto deadline = std::chrono::steady_clock::now() + timeout;
  while (std::chrono::steady_clock::now() < deadline) {
    if (pred()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  return pred();
}

void TestXsbVolumeCurve() {
  CHECK(Doa4XsbVolumeToLinear(0u) == 0.0f);
  const float v113 = Doa4XsbVolumeToLinear(113u);
  const float v127 = Doa4XsbVolumeToLinear(127u);
  const float v165 = Doa4XsbVolumeToLinear(165u);
  const float v180 = Doa4XsbVolumeToLinear(180u);
  const float v255 = Doa4XsbVolumeToLinear(255u);
  CHECK(v113 < v127 && v127 < v165 && v165 < v180 && v180 < v255);
  // Verified live bgm_eat (svol=165, bgmVolume=0.80 -> 0.138716 predicted vs 0.138713 measured).
  CHECK(std::fabs(v165 * 0.80f - 0.138716f) <= 1e-4f);
  // Full scale: 0.21 * tbl[180]^2 * tbl[255].
  const float expected_255 = 0.21f * 0.98839214f * 1.99526231f;
  CHECK(std::fabs(v255 - expected_255) <= 2e-4f);
}

void TestMixFadeMuteFiniteGuard(const fs::path& tmp) {
  const fs::path wav = tmp / "tone.wav";
  WriteConstantPcm16Wav(wav, 48000u, 9600u, 16384, -16384);  // ~+0.5 / -0.5

  JukeboxPlayer player;
  player.SetActiveChangedCallback(&TestActiveChangedCb);
  g_cb_active.store(false, std::memory_order_relaxed);
  player.Start();
  player.SetGuestBgmVolume(1.0f);
  player.SetMuted(false);

  std::array<float, kPlayerPlanarFrameSamples> planar{};
  // Idle player must report false (nothing mixed into planar).
  CHECK(!player.MixIntoPlanar(planar));

  const TrackInfo t = MakeWavTrack(Game::kDoa2u, "doa2u:tone", wav, 1.0f);
  CHECK(player.Play(t, {}));

  // Wait until the decoder thread pre-fills and publishes the ring slot.
  bool got_signal = WaitUntil([&] {
    planar.fill(0.0f);
    return player.MixIntoPlanar(planar) && std::fabs(planar[255]) > 1e-4f;
  });
  CHECK(got_signal);
  CHECK(player.IsHostTrackActive());
  CHECK(g_cb_active.load(std::memory_order_acquire));

  // After ~1200 frames (5 blocks of 256), fade-in reaches 1.0 and L/R match +/-0.5.
  for (int b = 0; b < 8; ++b) {
    planar.fill(0.0f);
    player.MixIntoPlanar(planar);
  }
  CHECK(std::fabs(planar[255] - 0.5f) <= 0.01f);
  CHECK(std::fabs(planar[kPlayerPlanarChannelSamples + 255] - (-0.5f)) <= 0.01f);

  // Non-finite guest volume must be sanitized to 0.0 (never emit NaN/Inf).
  player.SetGuestBgmVolume(std::numeric_limits<float>::quiet_NaN());
  planar.fill(0.0f);
  player.MixIntoPlanar(planar);
  bool all_finite = true;
  for (float s : planar) {
    if (!std::isfinite(s)) all_finite = false;
  }
  CHECK(all_finite);
  CHECK(std::fabs(planar[255]) <= 1e-5f);

  player.SetGuestBgmVolume(std::numeric_limits<float>::infinity());
  planar.fill(0.0f);
  player.MixIntoPlanar(planar);
  CHECK(std::fabs(planar[255]) <= 1e-5f);

  // Mute slews output down cleanly to silence.
  player.SetGuestBgmVolume(1.0f);
  planar.fill(0.0f);
  player.MixIntoPlanar(planar);
  CHECK(std::fabs(planar[255] - 0.5f) <= 0.01f);
  player.SetMuted(true);
  planar.fill(0.0f);
  player.MixIntoPlanar(planar);
  CHECK(std::fabs(planar[0]) > std::fabs(planar[255]));
  CHECK(std::fabs(planar[255]) <= 1e-5f);

  // Fade-out stop keeps host active during fade, then clears cleanly once faded out.
  player.SetMuted(false);
  player.Stop(true);
  for (int b = 0; b < 8; ++b) {
    planar.fill(0.0f);
    player.MixIntoPlanar(planar);
  }
  CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
  CHECK(!g_cb_active.load(std::memory_order_acquire));
  planar.fill(0.0f);
  CHECK(!player.MixIntoPlanar(planar));

  // Missing/unreadable file triggers failure callback and drops host_active_ back to false.
  std::atomic<bool> failed{false};
  const TrackInfo missing = MakeWavTrack(Game::kDoa3, "doa3:missing", tmp / "nope.wav", 1.0f);
  CHECK(player.Play(missing, {}, [&] { failed.store(true, std::memory_order_release); }));
  CHECK(WaitUntil([&] { return failed.load(std::memory_order_acquire); }));
  CHECK(!player.IsHostTrackActive());
  CHECK(!g_cb_active.load(std::memory_order_acquire));

  // Non-finite track linear_gain falls back to 1.0f without emitting NaN/Inf.
  const TrackInfo nan_gain =
      MakeWavTrack(Game::kDoa2u, "doa2u:nan_gain", wav, std::numeric_limits<float>::quiet_NaN());
  CHECK(player.Play(nan_gain, {}));
  bool nan_ok = WaitUntil([&] {
    planar.fill(0.0f);
    player.MixIntoPlanar(planar);
    return std::fabs(planar[255]) > 1e-4f;
  });
  CHECK(nan_ok);
  all_finite = true;
  for (float s : planar) {
    if (!std::isfinite(s)) all_finite = false;
  }
  CHECK(all_finite);

  player.Shutdown();
  CHECK(!player.IsHostTrackActive());
  CHECK(!g_cb_active.load(std::memory_order_acquire));
  CHECK(!player.MixIntoPlanar(planar));
}

void TestConcurrencyAndReleaseRegressions(const fs::path& tmp) {
  const fs::path wav2 = tmp / "doa2u_track.wav";
  const fs::path wav3 = tmp / "doa3_track.wav";
  WriteConstantPcm16Wav(wav2, 48000u, 9600u, 12000, 12000);
  WriteConstantPcm16Wav(wav3, 48000u, 9600u, 8000, 8000);

  const TrackInfo t2 = MakeWavTrack(Game::kDoa2u, "doa2u:t", wav2, 1.0f);
  const TrackInfo t3 = MakeWavTrack(Game::kDoa3, "doa3:t", wav3, 1.0f);

  JukeboxPlayer player;
  player.SetActiveChangedCallback(&TestActiveChangedCb);
  g_cb_active.store(false, std::memory_order_relaxed);
  player.Start();
  player.SetGuestBgmVolume(1.0f);

  std::array<float, kPlayerPlanarFrameSamples> planar{};
  auto pump_until_active = [&]() {
    return WaitUntil([&] {
      planar.fill(0.0f);
      player.MixIntoPlanar(planar);
      return std::fabs(planar[255]) > 1e-4f;
    });
  };

  // Critical #2 Trace A (same game): Play(kDoa2u) immediately preempted by ReleaseFilesForGame(kDoa2u).
  for (int iter = 0; iter < 15; ++iter) {
    CHECK(player.Play(t2, {}));
    player.ReleaseFilesForGame(Game::kDoa2u);
    CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
    CHECK(g_cb_active.load(std::memory_order_acquire) == player.IsHostTrackActive());
  }

  // Critical #2 Trace A (different game): Play(kDoa2u) immediately followed by ReleaseFilesForGame(kDoa3)
  // must NOT drop kDoa2u or leave host_active_ stuck true with silence.
  CHECK(player.Play(t2, {}));
  player.ReleaseFilesForGame(Game::kDoa3);
  CHECK(pump_until_active());
  CHECK(player.IsHostTrackActive());
  CHECK(g_cb_active.load(std::memory_order_acquire));

  // Critical #2 Trace B: kDoa2u playing -> Stop(true) interrupted by ReleaseFilesForGame(kDoa3)
  // must NOT lose Stop(true) or leave host_active_ stuck true.
  player.Stop(true);
  player.ReleaseFilesForGame(Game::kDoa3);
  for (int b = 0; b < 8; ++b) {
    planar.fill(0.0f);
    player.MixIntoPlanar(planar);
  }
  CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
  CHECK(!g_cb_active.load(std::memory_order_acquire));
  planar.fill(0.0f);
  CHECK(!player.MixIntoPlanar(planar));

  // Bonus Trace: kDoa2u playing -> Play(kDoa3) immediately followed by ReleaseFilesForGame(kDoa3)
  // must finish fading out kDoa2u cleanly and drop host_active_ to false.
  CHECK(player.Play(t2, {}));
  CHECK(pump_until_active());
  CHECK(player.Play(t3, {}));
  player.ReleaseFilesForGame(Game::kDoa3);
  for (int b = 0; b < 8; ++b) {
    planar.fill(0.0f);
    player.MixIntoPlanar(planar);
  }
  CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
  CHECK(!g_cb_active.load(std::memory_order_acquire));
  planar.fill(0.0f);
  CHECK(!player.MixIntoPlanar(planar));

  // Critical #3: concurrent ReleaseFilesForGame(kDoa2u) + ReleaseFilesForGame(kDoa3) while kDoa2u plays.
  // After ReleaseFilesForGame(kDoa2u) returns, wav2 MUST be closed and deletable/renamable immediately.
  const fs::path wav2_tmp = tmp / "doa2u_swap.wav";
  const fs::path wav2_moved = tmp / "doa2u_swap.old.wav";
  WriteConstantPcm16Wav(wav2_tmp, 48000u, 9600u, 10000, 10000);
  const TrackInfo t2_swap = MakeWavTrack(Game::kDoa2u, "doa2u:swap", wav2_tmp, 1.0f);
  CHECK(player.Play(t2_swap, {}));
  CHECK(pump_until_active());

  std::atomic<bool> rel2_ok{false};
  std::thread th2([&] {
    player.ReleaseFilesForGame(Game::kDoa2u);
    std::error_code ec;
    fs::rename(wav2_tmp, wav2_moved, ec);
    rel2_ok.store(!ec, std::memory_order_release);
  });
  std::thread th3([&] { player.ReleaseFilesForGame(Game::kDoa3); });
  th2.join();
  th3.join();
  CHECK(rel2_ok.load(std::memory_order_acquire));
  CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
  CHECK(!g_cb_active.load(std::memory_order_acquire));
  planar.fill(0.0f);
  CHECK(!player.MixIntoPlanar(planar));

  // Critical #1 stress: concurrent Play / Stop / Release never desync g_cb_active from IsHostTrackActive().
  std::atomic<bool> done{false};
  std::thread s1([&] {
    for (int i = 0; i < 40; ++i) {
      player.Play(t2, {});
      player.Stop((i % 2) == 0);
    }
    done.store(true, std::memory_order_release);
  });
  std::thread s2([&] {
    while (!done.load(std::memory_order_acquire)) {
      player.ReleaseFilesForGame(Game::kDoa2u);
      player.ReleaseFilesForGame(Game::kDoa3);
    }
  });
  s1.join();
  s2.join();
  player.Stop(false);
  CHECK(WaitUntil([&] { return !player.IsHostTrackActive(); }));
  CHECK(g_cb_active.load(std::memory_order_acquire) == player.IsHostTrackActive());

  // Direct JukeboxPlayer::BeginGameSwap / EndGameSwap TOCTOU regression:
  // Even if Play(track_of_swapping_game) is called directly (simulating preemption between
  // Runtime unlocking mu_ and calling player_.Play), Play MUST return false, keep host_active_
  // false, open no file handle, and allow immediate fs::rename of the swapping file.
  {
    JukeboxPlayer p;
    p.SetActiveChangedCallback(&TestActiveChangedCb);
    g_cb_active.store(false, std::memory_order_relaxed);
    p.Start();
    p.SetGuestBgmVolume(1.0f);

    const fs::path swap_wav = tmp / "player_swap_direct.wav";
    const fs::path swap_moved = tmp / "player_swap_direct.moved.wav";
    WriteConstantPcm16Wav(swap_wav, 48000u, 9600u, 11000, 11000);
    const TrackInfo t_swap = MakeWavTrack(Game::kDoa2u, "doa2u:direct_swap", swap_wav, 1.0f);
    const TrackInfo t_other = MakeWavTrack(Game::kDoa3, "doa3:direct_other", wav3, 1.0f);

    p.BeginGameSwap(Game::kDoa2u);
    CHECK(!p.Play(t_swap, {}));
    CHECK(!p.IsHostTrackActive());
    CHECK(!g_cb_active.load(std::memory_order_acquire));
    std::error_code ec;
    fs::rename(swap_wav, swap_moved, ec);
    CHECK(!ec);
    ec.clear();
    fs::rename(swap_moved, swap_wav, ec);
    CHECK(!ec);

    // Unrelated game plays fine while DOA2U is swapping.
    CHECK(p.Play(t_other, {}));
    CHECK(WaitUntil([&] { return p.IsHostTrackActive(); }));
    // Nested BeginGameSwap(kDoa2u) keeps kDoa2u locked until matching EndGameSwap calls finish.
    p.BeginGameSwap(Game::kDoa2u);
    p.EndGameSwap(Game::kDoa2u);
    CHECK(!p.Play(t_swap, {}));
    p.EndGameSwap(Game::kDoa2u);
    CHECK(p.Play(t_swap, {}));

    // Multi-threaded Play / BeginGameSwap / EndGameSwap stress:
    // Whenever BeginGameSwap(kDoa2u) returns, swap_wav MUST be safely renamable!
    std::atomic<bool> stop_stress{false};
    std::atomic<bool> rename_ok{true};
    std::thread play_thr([&] {
      while (!stop_stress.load(std::memory_order_acquire)) {
        p.Play(t_swap, {});
      }
    });
    std::thread swap_thr([&] {
      for (int i = 0; i < 25; ++i) {
        p.BeginGameSwap(Game::kDoa2u);
        std::error_code rec;
        fs::rename(swap_wav, swap_moved, rec);
        if (rec) rename_ok.store(false, std::memory_order_release);
        rec.clear();
        fs::rename(swap_moved, swap_wav, rec);
        if (rec) rename_ok.store(false, std::memory_order_release);
        p.EndGameSwap(Game::kDoa2u);
      }
      stop_stress.store(true, std::memory_order_release);
    });
    swap_thr.join();
    play_thr.join();
    CHECK(rename_ok.load(std::memory_order_acquire));

    p.Stop(false);
    CHECK(WaitUntil([&] { return !p.IsHostTrackActive(); }));
    CHECK(g_cb_active.load(std::memory_order_acquire) == p.IsHostTrackActive());
    p.Shutdown();
  }

  player.Shutdown();
}

void TestRuntimeSwapWindowGuard(const fs::path& tmp) {
  const fs::path game_root = tmp / "doa4_root";
  const fs::path user_data = tmp / "ud";
  const fs::path doa2u_dir = user_data / "jukebox" / "doa2u";
  const fs::path doa3_dir = user_data / "jukebox" / "doa3";
  fs::create_directories(game_root);
  fs::create_directories(doa2u_dir);
  fs::create_directories(doa3_dir);

  const fs::path wav2 = doa2u_dir / "track2.wav";
  const fs::path wav3 = doa3_dir / "track3.wav";
  WriteConstantPcm16Wav(wav2, 48000u, 9600u, 12000, 12000);
  WriteConstantPcm16Wav(wav3, 48000u, 9600u, 9000, 9000);

  TrackInfo t2 = MakeWavTrack(Game::kDoa2u, "doa2u:00", wav2, 0.5f);
  TrackInfo t3 = MakeWavTrack(Game::kDoa3, "doa3:00", wav3, 0.5f);
  CHECK(WriteGameManifest(doa2u_dir / "manifest.json", Game::kDoa2u, {t2}));
  CHECK(WriteGameManifest(doa3_dir / "manifest.json", Game::kDoa3, {t3}));

  FakeAudioSystem fake_audio;
  Runtime runtime;
  runtime.Initialize(game_root, user_data, &fake_audio);
  SetActiveRuntime(&runtime);
  CHECK(static_cast<bool>(fake_audio.cb));
  CHECK(runtime.ImportedCount(Game::kDoa2u) == 1u);
  CHECK(runtime.ImportedCount(Game::kDoa3) == 1u);

  // During BeginGameSwap(kDoa2u), DOA2U tracks cannot be previewed or opened, while DOA3 still works.
  CHECK(runtime.StartPreview("doa2u:00"));
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  runtime.BeginGameSwap(Game::kDoa2u);
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(!runtime.StartPreview("doa2u:00"));
  CHECK(runtime.StartPreview("doa3:00"));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa3:00");
  runtime.EndGameSwap(Game::kDoa2u);
  CHECK(runtime.StartPreview("doa2u:00"));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:00");

  // Also test OnGuestPlayBgm keeps retail (does not play DOA2U track) while DOA2U is swapping.
  Config cfg = runtime.GetConfig();
  cfg.enabled_games[static_cast<size_t>(Game::kDoa2u)] = true;
  cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa2u:00"};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.StopPreviewAndRestoreMenu();
  runtime.BeginGameSwap(Game::kDoa2u);
  runtime.OnGuestPlayBgm(0x8000001fu, 0u, 0u, false);
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));
  runtime.EndGameSwap(Game::kDoa2u);
  runtime.OnGuestPlayBgm(0x8000001fu, 0u, 0u, false);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:00");

  // Changing Main Menu slot without prior preview applies immediately with force_restore = true.
  cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa3:00"};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.StopPreviewAndRestoreMenu(false);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:00");
  runtime.StopPreviewAndRestoreMenu(true);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa3:00");
  CHECK(!runtime.NowPlaying()->is_preview);

  // Switching back to Default stops host track cleanly without prior preview.
  cfg.menu_slot = SlotConfig{SlotMode::kDefault, {}};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.StopPreviewAndRestoreMenu(true);
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));

  // Non-Main-Menu cue must NOT be force-restored on Save & Close without prior preview.
  runtime.OnGuestPlayBgm(0x80000022u, 9u, 1u, false);
  cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa3:00"};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.StopPreviewAndRestoreMenu(true);
  CHECK(!runtime.NowPlaying().has_value());

  SetActiveRuntime(nullptr);
  runtime.Shutdown();
  CHECK(!fake_audio.cb);
}

void TestImportAfterSwapRaii(const fs::path& tmp) {
  const fs::path empty_src = tmp / "fake_doa2u_empty";
  const fs::path ud = tmp / "imp_ud";
  fs::create_directories(empty_src);
  fs::create_directories(ud);

  // Wrong source: before_swap never runs, so after_swap must not run either.
  int before_calls = 0;
  int after_calls = 0;
  auto res = ImportGameMusic(
      Game::kDoa2u, empty_src, ud, -25.4, {}, [] { return false; }, {},
      [&](Game) { ++before_calls; }, [&](Game) { ++after_calls; });
  CHECK(res.outcome == MusicOutcome::kWrongSource);
  CHECK(before_calls == 0);
  CHECK(after_calls == 0);

  // Build valid 1-track DOA2U bgm.afs source.
  const fs::path valid_src = tmp / "fake_doa2u_valid";
  const auto adx = BuildAdxV3(48000u, 2u, 24000u);
  WriteBytes(valid_src / "bgm.afs", BuildSingleFileAfs("m00.adx", adx));

  // Cancel raised inside before_swap_release: after_swap MUST still fire via RAII SwapGuard.
  std::atomic<bool> cancel_now{false};
  before_calls = 0;
  after_calls = 0;
  auto res_cancel = ImportGameMusic(
      Game::kDoa2u, valid_src, ud, -25.4, {},
      [&] { return cancel_now.load(std::memory_order_acquire); }, {},
      [&](Game) {
        ++before_calls;
        cancel_now.store(true, std::memory_order_release);
      },
      [&](Game) { ++after_calls; });
  CHECK(res_cancel.outcome == MusicOutcome::kCancelled);
  CHECK(before_calls == 1);
  CHECK(after_calls == 1);

  // Normal success: both callbacks fire once, in order.
  std::vector<int> order;
  auto res_ok = ImportGameMusic(
      Game::kDoa2u, valid_src, ud, -25.4, {}, [] { return false; }, {},
      [&](Game) { order.push_back(1); }, [&](Game) { order.push_back(2); });
  CHECK(res_ok.outcome == MusicOutcome::kReady);
  CHECK(res_ok.tracks_imported == 1);
  CHECK(order.size() == 2u && order[0] == 1 && order[1] == 2);
}

void TestPlaybackTiming(const fs::path& tmp) {
  // 1.0 s (48,000 frames @ 48 kHz) WAV with loop window [0.25 s, 0.75 s).
  const fs::path wav = tmp / "timing_loop.wav";
  WriteConstantPcm16Wav(wav, 48000u, 48000u, 8192, -8192);

  JukeboxPlayer player;
  player.Start();
  player.SetGuestBgmVolume(1.0f);
  player.SetMuted(false);

  CHECK(!player.GetTiming().active);

  TrackInfo t = MakeWavTrack(Game::kDoaX2, "doax2:timing_loop", wav, 1.0f);
  t.total_frames = 48000u;
  t.loop_start = 12000u;  // 0.25 s
  t.loop_end = 36000u;    // 0.75 s
  CHECK(player.Play(t, {}));

  CHECK(WaitUntil([&] { return player.GetTiming().active; }));
  const PlaybackTiming t0 = player.GetTiming();
  CHECK(t0.active);
  CHECK(std::fabs(t0.duration_sec - 1.0) <= 1e-4);
  CHECK(std::fabs(t0.position_sec - 0.0) <= 1e-4);

  // Mix 50 blocks (12,800 frames) waiting for decoder refills so no block underruns on slow timer ticks.
  std::array<float, kPlayerPlanarFrameSamples> planar{};
  auto pump_blocks = [&](int count) {
    for (int b = 0; b < count; ++b) {
      const double before = player.GetTiming().position_sec;
      bool advanced = false;
      for (int tries = 0; tries < 40; ++tries) {
        planar.fill(0.0f);
        CHECK(player.MixIntoPlanar(planar));
        if (std::fabs(player.GetTiming().position_sec - before) > 1e-6) {
          advanced = true;
          break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
      }
      CHECK(advanced);
    }
  };
  pump_blocks(50);
  const PlaybackTiming t1 = player.GetTiming();
  CHECK(t1.active);
  CHECK(t1.position_sec > 0.20 && t1.position_sec < 0.35);

  // Mix 100 more blocks (total 38,400 frames -> past loop_end 36,000, wrapped back into [0.25, 0.75)).
  pump_blocks(100);
  const PlaybackTiming t2 = player.GetTiming();
  CHECK(t2.active);
  CHECK(t2.position_sec >= 0.25 - 1e-3 && t2.position_sec < 0.75);

  player.Stop(false);
  CHECK(WaitUntil([&] { return !player.GetTiming().active; }));
  player.Shutdown();

  // Verify Runtime::NowPlaying() exposes live position_sec and duration_sec.
  const fs::path rt_ud = tmp / "timing_rt_ud";
  const fs::path x2_dir = rt_ud / "jukebox" / "doax2";
  fs::create_directories(x2_dir);
  const fs::path wav_rt = x2_dir / "bgm_ending.wav";
  WriteConstantPcm16Wav(wav_rt, 48000u, 96000u, 4096, 4096);  // 2.0 s
  TrackInfo m = MakeWavTrack(Game::kDoaX2, "doax2:bgm_ending", wav_rt, 1.0f);
  m.total_frames = 96000u;
  CHECK(WriteGameManifest(x2_dir / "manifest.json", Game::kDoaX2, {m}));

  FakeAudioSystem audio;
  Runtime rt;
  rt.Initialize({}, rt_ud, &audio);
  CHECK(rt.StartPreview("doax2:bgm_ending"));
  const auto np_init = rt.NowPlaying();
  CHECK(np_init.has_value());
  if (np_init) {
    CHECK(std::fabs(np_init->duration_sec - 2.0) <= 1e-3);
  }
  CHECK(WaitUntil([&] {
    planar.fill(0.0f);
    return audio.cb && audio.cb(planar);
  }));
  for (int b = 0; b < 20; ++b) {
    planar.fill(0.0f);
    audio.cb(planar);
  }
  const auto np_playing = rt.NowPlaying();
  CHECK(np_playing.has_value());
  if (np_playing) {
    CHECK(std::fabs(np_playing->duration_sec - 2.0) <= 1e-3);
    CHECK(np_playing->position_sec > 0.05 && np_playing->position_sec < 0.5);
  }

  // Verify OnGuestMenuZoneChanged switches cleanly across Main Menu, Character Select, and DOA Online.
  rt.StopPreviewAndRestoreMenu();
  Config cfg = rt.GetConfig();
  cfg.menu_slot = {SlotMode::kDefault, ""};
  cfg.char_select_slot = {SlotMode::kPinned, "doax2:bgm_ending"};
  cfg.online_slot = {SlotMode::kPinned, "doax2:bgm_ending"};
  CHECK(rt.UpdateConfig(cfg, false));
  rt.OnGuestPlayBgm(kCueMainMenu, 0, 0, false, MenuZone::kMainMenu);
  CHECK(!rt.NowPlaying().has_value());
  rt.OnGuestMenuZoneChanged(MenuZone::kCharSelect);
  const auto np_cs = rt.NowPlaying();
  CHECK(np_cs.has_value() && np_cs->track_id == "doax2:bgm_ending");
  rt.OnGuestMenuZoneChanged(MenuZone::kMainMenu);
  CHECK(!rt.NowPlaying().has_value());
  rt.OnGuestMenuZoneChanged(MenuZone::kOnlineMenu);
  const auto np_online = rt.NowPlaying();
  CHECK(np_online.has_value() && np_online->track_id == "doax2:bgm_ending");
  rt.OnGuestMenuZoneChanged(MenuZone::kMainMenu);
  CHECK(!rt.NowPlaying().has_value());

  // When char_select_slot is Default ("Same as Main Menu"), moving Main Menu -> Character Select
  // keeps the active Main Menu track playing seamlessly without dropping it.
  cfg.menu_slot = {SlotMode::kPinned, "doax2:bgm_ending"};
  cfg.char_select_slot = {SlotMode::kDefault, ""};
  cfg.online_slot = {SlotMode::kPinned, "doax2:bgm_ending"};
  CHECK(rt.UpdateConfig(cfg, false));
  rt.OnGuestPlayBgm(kCueMainMenu, 0, 0, false, MenuZone::kMainMenu);
  CHECK(rt.NowPlaying().has_value() && rt.NowPlaying()->track_id == "doax2:bgm_ending");
  rt.OnGuestMenuZoneChanged(MenuZone::kCharSelect);
  CHECK(rt.NowPlaying().has_value() && rt.NowPlaying()->track_id == "doax2:bgm_ending");

  // Online Lobby (kOnlineLobby) always keeps retail audio (neither online_slot nor menu_slot).
  rt.OnGuestPlayBgm(kCueMainMenu, 0, 0, false, MenuZone::kOnlineLobby);
  CHECK(!rt.NowPlaying().has_value());
  rt.OnGuestMenuZoneChanged(MenuZone::kOnlineMenu);
  CHECK(rt.NowPlaying().has_value() && rt.NowPlaying()->track_id == "doax2:bgm_ending");
  rt.OnGuestMenuZoneChanged(MenuZone::kOnlineLobby);
  CHECK(!rt.NowPlaying().has_value());

  rt.Shutdown();
}

void TestSplitOversizedXma1Packet() {
  // Helper to pack N synthetic frames of `frame_bits` bits each after `skip_bits` into a 2048B XMA1 packet.
  auto build_xma1_pkt = [](uint32_t skip_bits, size_t n_frames, uint32_t frame_bits,
                           uint32_t trailing_bits) {
    std::vector<uint8_t> pkt(2048u, 0xFFu);
    const uint32_t hdr = 0x08000000u | ((skip_bits & 0x7FFFu) << 11);
    pkt[0] = static_cast<uint8_t>((hdr >> 24) & 0xFFu);
    pkt[1] = static_cast<uint8_t>((hdr >> 16) & 0xFFu);
    pkt[2] = static_cast<uint8_t>((hdr >> 8) & 0xFFu);
    pkt[3] = static_cast<uint8_t>(hdr & 0xFFu);
    auto write_bits = [&](uint32_t bp, uint32_t val, int nbits) {
      for (int i = nbits - 1; i >= 0; --i) {
        const uint32_t b = bp + static_cast<uint32_t>(nbits - 1 - i);
        if ((val >> i) & 1u) {
          pkt[b >> 3] |= static_cast<uint8_t>(1u << (7u - (b & 7u)));
        } else {
          pkt[b >> 3] &= static_cast<uint8_t>(~(1u << (7u - (b & 7u))));
        }
      }
    };
    uint32_t bp = 32u;
    for (uint32_t i = 0; i < skip_bits; ++i) write_bits(bp++, (i & 1u), 1);
    for (size_t f = 0; f < n_frames; ++f) {
      write_bits(bp, frame_bits, 15);
      for (uint32_t k = 15u; k + 1u < frame_bits; ++k) {
        write_bits(bp + k, static_cast<uint32_t>((f + k) & 1u), 1);
      }
      write_bits(bp + frame_bits - 1u, 1u, 1);  // more_frames = 1
      bp += frame_bits;
    }
    if (trailing_bits > 0u && bp + 15u <= 16384u) {
      // Partial cross-packet frame whose length exceeds remaining bits in the 2048B packet.
      const uint32_t partial_len = std::min<uint32_t>(0x7FFEu, (16384u - bp) + trailing_bits);
      write_bits(bp, partial_len, 15);
    }
    return pkt;
  };

  auto count_sub_frames = [](const std::vector<uint8_t>& sub) {
    const uint32_t hdr = (uint32_t(sub[0]) << 24) | (uint32_t(sub[1]) << 16) |
                         (uint32_t(sub[2]) << 8) | uint32_t(sub[3]);
    const uint32_t skip = (hdr >> 11) & 0x7FFFu;
    const uint32_t total_bits = static_cast<uint32_t>(sub.size() * 8u);
    uint32_t bp = 32u + skip;
    size_t count = (skip > 0u) ? 1u : 0u;
    while (bp + 15u <= total_bits) {
      const uint32_t byte_pos = bp >> 3;
      const uint32_t shift = bp & 7u;
      const uint32_t raw24 = (uint32_t(sub[byte_pos]) << 16) |
                             (byte_pos + 1u < sub.size() ? uint32_t(sub[byte_pos + 1u]) << 8 : 0u) |
                             (byte_pos + 2u < sub.size() ? uint32_t(sub[byte_pos + 2u]) : 0u);
      const uint32_t fsz = (raw24 >> (9u - shift)) & 0x7FFFu;
      if (fsz == 0u || fsz == 0x7FFFu || bp + fsz > total_bits) break;
      ++count;
      bp += fsz;
    }
    return count;
  };

  // Normal 40-frame packet does NOT split.
  std::vector<std::vector<uint8_t>> subs;
  CHECK(!SplitOversizedXma1Packet(build_xma1_pkt(0u, 40u, 128u, 0u), subs));
  CHECK(subs.empty());

  // 73-frame quiet packet (like bgm_amazing pkt 0: skip=0, 62-bit frames + trailing partial frame)
  // splits cleanly into <= 60-frame sub-packets preserving total frame count and exact trailing bytes.
  const auto pkt73 = build_xma1_pkt(0u, 73u, 62u, 145u);
  CHECK(SplitOversizedXma1Packet(pkt73, subs));
  CHECK(subs.size() >= 2u);
  size_t sum = 0u;
  for (const auto& s : subs) {
    CHECK(s.size() >= 4u && s.size() <= 2048u);
    const size_t c = count_sub_frames(s);
    CHECK(c > 0u && c <= 60u);
    sum += c;
  }
  CHECK(sum == 73u);
  // Final sub-packet payload ends identically to the original 2048-byte packet (cross-packet tail exact).
  CHECK(subs.back().size() > 24u);
  CHECK(std::memcmp(subs.back().data() + subs.back().size() - 20u,
                    pkt73.data() + pkt73.size() - 20u, 20u) == 0);

  // 64 complete frames + nonzero skip_bits = 65 total frames (like bgm_amazing pkt 3141).
  const auto pkt65 = build_xma1_pkt(589u, 64u, 62u, 100u);
  CHECK(SplitOversizedXma1Packet(pkt65, subs));
  CHECK(subs.size() >= 2u);
  size_t sum65 = 0u;
  for (const auto& s : subs) {
    const size_t c = count_sub_frames(s);
    CHECK(c > 0u && c <= 60u);
    sum65 += c;
  }
  CHECK(sum65 == 65u);
}

void TestOpusPlaybackAndTiming(const fs::path& tmp) {
  const fs::path opus_path = tmp / "player_loop.opus";
  constexpr uint32_t kFrames = 48000u;  // 1.0 s @ 48 kHz
  std::vector<float> pcm(size_t(kFrames) * 2u);
  for (uint32_t i = 0; i < kFrames; ++i) {
    const float s = 0.5f * std::sin(2.0f * 3.14159265f * 440.0f * float(i) / 48000.0f);
    pcm[i * 2u + 0u] = s;
    pcm[i * 2u + 1u] = s;
  }

  opus::WriteOptions wopts;
  wopts.input_sample_rate = 48000u;
  wopts.input_channels = 2u;
  wopts.loop_start_48k = 12000u;
  wopts.loop_end_48k = 36000u;
  opus::OpusFileWriter writer;
  CHECK(writer.Open(opus_path, wopts));
  CHECK(writer.WriteFloat(pcm.data(), kFrames));
  uint32_t total = 0u;
  CHECK(writer.Finish(&total));
  CHECK(total == kFrames);

  TrackInfo tr;
  tr.id = "doa2u:opus_test";
  tr.title = "Opus Loop Test";
  tr.game = Game::kDoa2u;
  tr.format = AudioFormat::kOpus;
  tr.available = true;
  tr.file_path = opus_path;
  tr.sample_rate = 48000u;
  tr.channels = 2u;
  tr.total_frames = kFrames;
  tr.loop_start = 12000u;
  tr.loop_end = 36000u;
  tr.linear_gain = 1.0f;

  JukeboxPlayer player;
  player.Start();
  player.SetGuestBgmVolume(1.0f);
  CHECK(player.Play(tr, {}));

  std::array<float, kPlayerPlanarFrameSamples> planar{};
  bool mixed_any = false;
  float peak = 0.0f;
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
  while (std::chrono::steady_clock::now() < deadline && !mixed_any) {
    planar.fill(0.0f);
    if (player.MixIntoPlanar(planar)) {
      for (size_t i = 0; i < 512u; ++i) {
        CHECK(std::isfinite(planar[i]));
        peak = std::max(peak, std::fabs(planar[i]));
      }
      if (peak > 0.05f) mixed_any = true;
    } else {
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
  }
  CHECK(mixed_any);
  CHECK(peak > 0.05f);

  const PlaybackTiming timing = player.GetTiming();
  CHECK(timing.active);
  CHECK(std::fabs(timing.duration_sec - 1.0) < 0.02);
  CHECK(timing.position_sec >= 0.0 && timing.position_sec <= 1.0);

  player.Stop(false);
  player.Shutdown();
}

void TestXwbGaplessHelpers() {
  // Empty trailing continuation packet (e.g., bgm_select intro Wave 40 pkt 6: 0x62000000 -> skip_bits=16384).
  std::vector<uint8_t> pkt(2048u, 0u);
  pkt[0] = 0x62u;
  CHECK(IsEmptyTrailingXma1Packet(pkt));
  // Normal packet (skip_bits = 0) is NOT an empty trailer.
  pkt[0] = 0x08u;
  CHECK(!IsEmptyTrailingXma1Packet(pkt));
  // Short packet rejected.
  CHECK(!IsEmptyTrailingXma1Packet(std::span<const uint8_t>(pkt.data(), 100u)));

  // Priming skip (384 frames) + duration_samples trim across chunks.
  uint32_t skip_rem = kXma1PrimingSamples;
  uint64_t emitted = 0u;
  std::vector<float> out;
  size_t out_frames = 0u;
  std::vector<float> chunk1(512u * 2u);
  for (size_t i = 0; i < 512u; ++i) {
    chunk1[i * 2u + 0u] = float(i);
    chunk1[i * 2u + 1u] = -float(i);
  }
  EmitTrimmedXwbFrames(chunk1.data(), 512u, 2u, 200u, skip_rem, emitted, out, out_frames);
  CHECK(skip_rem == 0u);
  CHECK(emitted == 128u);
  CHECK(out_frames == 128u);
  CHECK(out.size() == 128u * 2u);
  CHECK(out[0] == 384.0f && out[1] == -384.0f);

  // Second chunk trims strictly at duration_samples = 200 (keeps only 72 more frames).
  out.clear();
  out_frames = 0u;
  EmitTrimmedXwbFrames(chunk1.data(), 512u, 2u, 200u, skip_rem, emitted, out, out_frames);
  CHECK(emitted == 200u);
  CHECK(out_frames == 72u);
  CHECK(out.size() == 72u * 2u);

  // Subsequent chunks emit nothing once duration_samples reached.
  out.clear();
  out_frames = 0u;
  EmitTrimmedXwbFrames(chunk1.data(), 512u, 2u, 200u, skip_rem, emitted, out, out_frames);
  CHECK(out_frames == 0u && out.empty());

  // Helper to write big-endian bits into a synthetic 2048-byte XMA1 packet.
  auto put_bits = [](std::vector<uint8_t>& buf, uint32_t bp, uint32_t val, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) {
      const uint32_t bit = (val >> (n - 1u - i)) & 1u;
      const uint32_t pos = bp + i;
      if (bit != 0u) {
        buf[pos >> 3] |= static_cast<uint8_t>(1u << (7u - (pos & 7u)));
      } else {
        buf[pos >> 3] &= static_cast<uint8_t>(~(1u << (7u - (pos & 7u))));
      }
    }
  };
  auto make_hdr = [](uint32_t seq, uint32_t skip_bits, uint32_t skip_pkts) -> uint32_t {
    return ((seq & 0xFu) << 28) | (2u << 26) | ((skip_bits & 0x7FFFu) << 11) | (skip_pkts & 0xFFu);
  };

  // Case 1: prev_pkt has a frame overrunning into a 0x4000 trailer by 329 bits (uninitialized garbage past 32+329).
  {
    std::vector<uint8_t> prev(kXmaPacketSize, 0u);
    put_bits(prev, 0u, make_hdr(5u, 0u, 0u), 32u);
    // Frame 0: starts at bit 32, length 16000, more_frames = 1 at bit 16031.
    put_bits(prev, 32u, 16000u, 15u);
    put_bits(prev, 32u + 16000u - 1u, 1u, 1u);
    // Frame 1: starts at bit 16032 (352 bits left in prev), length 681 -> overrun = 681 - 352 = 329 bits.
    put_bits(prev, 16032u, 681u, 15u);

    std::vector<uint8_t> trailer(kXmaPacketSize, 0x5Au);  // non-zero garbage past overrun
    put_bits(trailer, 0u, make_hdr(6u, 0x4000u, 0u), 32u);
    for (size_t i = 0; i < 41u; ++i) trailer[4u + i] = static_cast<uint8_t>(0x10u + i);
    trailer[4u + 41u] = 0x00u;  // MSB=0 (bit 329, more_frames=0), lower 7 bits garbage 0

    CHECK(PendingTrailingXma1Bits(prev, trailer) == 329u);
    std::vector<uint8_t> rewritten;
    CHECK(RewriteTrailingXma1ContinuationPacket(prev, trailer, rewritten));
    // Expected size: 4 header + 42 payload bytes (ceil(329/8)) + 2 sentinel 0xFF bytes = 48.
    CHECK(rewritten.size() == 48u);
    const uint32_t out_hdr = (uint32_t(rewritten[0]) << 24) | (uint32_t(rewritten[1]) << 16) |
                             (uint32_t(rewritten[2]) << 8) | uint32_t(rewritten[3]);
    CHECK(((out_hdr >> 28) & 0xFu) == 6u);
    CHECK(((out_hdr >> 11) & 0x7FFFu) == 329u);
    CHECK((out_hdr & 0xFFu) == 0u);
    CHECK(rewritten[4u] == 0x10u && rewritten[4u + 40u] == static_cast<uint8_t>(0x10u + 40u));
    // Bit 329 is preserved (0 in MSB), lower 7 bits padded with 1s -> 0x7F, followed by 0xFF, 0xFF.
    CHECK(rewritten[4u + 41u] == 0x7Fu);
    CHECK(rewritten[46u] == 0xFFu && rewritten[47u] == 0xFFu);
  }

  // Case 2: prev_pkt ends cleanly with more_frames == 0 -> no pending bits, trailer skipped cleanly.
  {
    std::vector<uint8_t> prev(kXmaPacketSize, 0u);
    put_bits(prev, 0u, make_hdr(1u, 0u, 0u), 32u);
    put_bits(prev, 32u, 1000u, 15u);
    put_bits(prev, 32u + 1000u - 1u, 0u, 1u);  // more_frames = 0

    std::vector<uint8_t> trailer(kXmaPacketSize, 0u);
    put_bits(trailer, 0u, make_hdr(2u, 0x4000u, 0u), 32u);

    CHECK(PendingTrailingXma1Bits(prev, trailer) == 0u);
    std::vector<uint8_t> rewritten;
    CHECK(!RewriteTrailingXma1ContinuationPacket(prev, trailer, rewritten));
    CHECK(rewritten.empty());
  }

  // Case 3: split 15-bit frame header (5 bits at end of prev_pkt, 10 bits at start of trailer_pkt).
  {
    std::vector<uint8_t> prev(kXmaPacketSize, 0u);
    put_bits(prev, 0u, make_hdr(2u, 0u, 0u), 32u);
    // Frame 0 ends at bit 16379 (leaving rem = 5 bits in prev_pkt).
    put_bits(prev, 32u, 16347u, 15u);
    put_bits(prev, 32u + 16347u - 1u, 1u, 1u);
    // Frame 1 length = 400 (0b00000_0110010000): top 5 bits = 0 in prev, low 10 bits = 400 in trailer.
    put_bits(prev, 16379u, 0u, 5u);

    std::vector<uint8_t> trailer(kXmaPacketSize, 0u);
    put_bits(trailer, 0u, make_hdr(3u, 0x4000u, 0u), 32u);
    put_bits(trailer, 32u, 400u, 10u);

    CHECK(PendingTrailingXma1Bits(prev, trailer) == 395u);  // 400 - 5
    std::vector<uint8_t> rewritten;
    CHECK(RewriteTrailingXma1ContinuationPacket(prev, trailer, rewritten));
    const uint32_t out_hdr = (uint32_t(rewritten[0]) << 24) | (uint32_t(rewritten[1]) << 16) |
                             (uint32_t(rewritten[2]) << 8) | uint32_t(rewritten[3]);
    CHECK(((out_hdr >> 11) & 0x7FFFu) == 395u);
  }
}

bool WriteMinimalXwbV23ForRuntime(const fs::path& path, uint32_t entry_count) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  constexpr uint32_t kBankDataOff = 0x30u;
  constexpr uint32_t kBankDataLen = 96u;
  constexpr uint32_t kEntrySize = 24u;
  const uint32_t entry_meta_off = kBankDataOff + kBankDataLen;
  const uint32_t entry_meta_len = entry_count * kEntrySize;
  const uint32_t data_off = (entry_meta_off + entry_meta_len + 0xFFFu) & ~0xFFFu;
  constexpr uint32_t kDataLen = 4096u;
  std::vector<uint8_t> buf(data_off + kDataLen, 0u);
  buf[0] = 'D';
  buf[1] = 'N';
  buf[2] = 'B';
  buf[3] = 'W';
  WriteBe32(buf, 4, 23u);
  WriteBe32(buf, 8, kBankDataOff);
  WriteBe32(buf, 12, kBankDataLen);
  WriteBe32(buf, 16, entry_meta_off);
  WriteBe32(buf, 20, entry_meta_len);
  WriteBe32(buf, 40, data_off);
  WriteBe32(buf, 44, kDataLen);
  WriteBe32(buf, kBankDataOff, 1u);
  WriteBe32(buf, kBankDataOff + 4, entry_count);
  WriteBe32(buf, kBankDataOff + 72, kEntrySize);
  for (uint32_t i = 0; i < entry_count; ++i) {
    const size_t eo = entry_meta_off + size_t(i) * kEntrySize;
    WriteBe32(buf, eo + 0, 48000u << 4);
    WriteBe32(buf, eo + 4, 1u | (2u << 1) | (48000u << 4));
    WriteBe32(buf, eo + 12, kDataLen);
  }
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write(reinterpret_cast<const char*>(buf.data()), std::streamsize(buf.size()));
  return bool(out);
}

void TestRuntimeStreamerModeLiveToggleAndPreview(const fs::path& tmp) {
  const fs::path root = tmp / "streamer_mode_rt";
  const fs::path game_root = root / "game";
  const fs::path user_data = root / "user";
  const fs::path doa2u_dir = user_data / "jukebox" / "doa2u";
  fs::create_directories(doa2u_dir);

  CHECK(WriteMinimalXwbV23ForRuntime(game_root / "SOUND" / "bgm_stream.xwb", 86u));
  const fs::path wav_dreamon = doa2u_dir / "dreamon.wav";
  WriteConstantPcm16Wav(wav_dreamon, 48000u, 9600u, 11000, 11000);
  TrackInfo t_dreamon = MakeWavTrack(Game::kDoa2u, "doa2u:dreamon", wav_dreamon, 0.5f);
  CHECK(WriteGameManifest(doa2u_dir / "manifest.json", Game::kDoa2u, {t_dreamon}));

  FakeAudioSystem fake_audio;
  Runtime runtime;
  runtime.Initialize(game_root, user_data, &fake_audio);
  CHECK(!runtime.IsStreamerMode());

  // 1. Live toggle ON while previewing doa4:bgm_eat with has_last_guest_ctx_ == false.
  CHECK(runtime.StartPreview("doa4:bgm_eat"));
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa4:bgm_eat");
  runtime.SetStreamerMode(true);
  CHECK(runtime.IsStreamerMode());
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));

  // 2. With Streamer Mode ON, DOA4 Aerosmith previews are rejected synchronously;
  // safe DOA4 tracks and non-DOA4 tracks still preview and stay playing across SetStreamerMode(true).
  CHECK(!runtime.StartPreview("doa4:bgm_eat"));
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(!runtime.StartPreview("doa4:bgm_amazing"));
  CHECK(!runtime.NowPlaying().has_value());

  CHECK(runtime.StartPreview("doa4:bgm_kas"));
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa4:bgm_kas");
  runtime.SetStreamerMode(true);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa4:bgm_kas");
  CHECK(runtime.IsHostTrackActive());
  runtime.StopPreviewAndRestoreMenu();
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));

  CHECK(runtime.StartPreview("doa2u:dreamon"));
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:dreamon");
  runtime.SetStreamerMode(true);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:dreamon");
  CHECK(runtime.IsHostTrackActive());
  runtime.StopPreviewAndRestoreMenu();
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));

  // 3. Active non-preview pinned doa4:bgm_eat on Main Menu: suppressed while ON,
  // and falls back to retail immediately when toggled ON mid-track.
  Config cfg = runtime.GetConfig();
  cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa4:bgm_eat"};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.OnGuestPlayBgm(kCueMainMenu, 0u, 0u, false);
  CHECK(!runtime.NowPlaying().has_value());

  runtime.SetStreamerMode(false);
  CHECK(!runtime.IsStreamerMode());
  runtime.OnGuestPlayBgm(kCueMainMenu, 0u, 0u, false);
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa4:bgm_eat");
  runtime.SetStreamerMode(true);
  CHECK(!runtime.NowPlaying().has_value());
  CHECK(WaitUntil([&] { return !runtime.IsHostTrackActive(); }));

  // 4. Active non-preview mixed playlist {doa4:bgm_eat, doa2u:dreamon}: toggling ON
  // mid-track immediately advances to the safe track instead of stopping dead.
  cfg = runtime.GetConfig();
  cfg.preset = Preset::kPlaylist1;
  cfg.play_order = PlayOrder::kInOrder;
  cfg.custom_playlists[0].tracks = {"doa4:bgm_eat", "doa2u:dreamon"};
  cfg.menu_slot = SlotConfig{SlotMode::kPlaylist, {}};
  CHECK(runtime.UpdateConfig(cfg, true));
  runtime.SetStreamerMode(false);
  runtime.OnGuestPlayBgm(kCueMainMenu, 0u, 0u, false);
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa4:bgm_eat");
  runtime.SetStreamerMode(true);
  CHECK(runtime.NowPlaying().has_value());
  CHECK(runtime.NowPlaying()->track_id == "doa2u:dreamon");
  CHECK(WaitUntil([&] { return runtime.IsHostTrackActive(); }));

  runtime.Shutdown();
}

}  // namespace

int main() {
  const fs::path tmp = fs::temp_directory_path() / "doa4_jukebox_player_host_test";
  std::error_code ec;
  fs::remove_all(tmp, ec);
  fs::create_directories(tmp, ec);

  TestXsbVolumeCurve();
  TestMixFadeMuteFiniteGuard(tmp);
  TestConcurrencyAndReleaseRegressions(tmp);
  TestRuntimeSwapWindowGuard(tmp);
  TestImportAfterSwapRaii(tmp);
  TestPlaybackTiming(tmp);
  TestSplitOversizedXma1Packet();
  TestXwbGaplessHelpers();
  TestOpusPlaybackAndTiming(tmp);
  TestRuntimeStreamerModeLiveToggleAndPreview(tmp);

  fs::remove_all(tmp, ec);

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
