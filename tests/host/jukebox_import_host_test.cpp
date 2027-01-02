#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <mutex>
#include <span>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "../../src/doa4_jukebox_adx.h"
#include "../../src/doa4_jukebox_catalog.h"
#include "../../src/doa4_jukebox_containers.h"
#include "../../src/doa4_jukebox_import.h"
#include "../../src/doa4_jukebox_import_gate.h"
#include "../../src/doa4_jukebox_loudness.h"
#include "../../src/doa4_jukebox_opus.h"
#include "../../src/doa4_xdvdfs.h"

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
using namespace doa4::jukebox;
using namespace doa4::jukebox_import;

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

void PutLe16(std::vector<uint8_t>& buf, size_t off, uint16_t v) {
  buf[off + 0] = uint8_t(v & 0xFFu);
  buf[off + 1] = uint8_t((v >> 8) & 0xFFu);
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

void WriteBytes(const fs::path& path, std::span<const uint8_t> data) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(reinterpret_cast<const char*>(data.data()), std::streamsize(data.size()));
}

void WriteText(const fs::path& path, const std::string& text) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  ofs.write(text.data(), std::streamsize(text.size()));
}

std::string ReadText(const fs::path& path) {
  std::ifstream ifs(path, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
}

struct ScopedTempDir {
  fs::path path;
  explicit ScopedTempDir(const char* name) {
    path = fs::temp_directory_path() / ("doa4_jukebox_import_test_" + std::string(name));
    std::error_code ec;
    fs::remove_all(path, ec);
    fs::create_directories(path, ec);
  }
  ~ScopedTempDir() {
    std::error_code ec;
    fs::remove_all(path, ec);
  }
};

// Builds a valid ADX v3 stream with non-silent alternating square-ish energy so BS.1770-4
// measures a finite loudness strictly above the -70 LUFS absolute gate.
std::vector<uint8_t> BuildAdxV3(uint32_t sample_rate, uint8_t channels, uint32_t total_samples,
                                bool loop_enabled, uint32_t loop_start, uint32_t loop_end) {
  constexpr uint16_t kCopyrightOffset = 0x34u;
  constexpr uint32_t kDataOffset = kCopyrightOffset + 4u;
  const uint32_t num_blocks = (total_samples + 31u) / 32u;
  const size_t total_bytes = kDataOffset + size_t(num_blocks) * 18u * size_t(channels);
  std::vector<uint8_t> buf(total_bytes, 0u);

  buf[0] = 0x80u;
  buf[1] = 0x00u;
  PutBe16(buf, 0x02, kCopyrightOffset);
  buf[0x04] = 3u;
  buf[0x05] = 18u;
  buf[0x06] = 4u;
  buf[0x07] = channels;
  PutBe32(buf, 0x08, sample_rate);
  PutBe32(buf, 0x0C, total_samples);
  PutBe16(buf, 0x10, 0u);  // highpass 0 for simple predictable amplitude
  buf[0x12] = 3u;
  buf[0x13] = 0u;
  if (loop_enabled) {
    const uint32_t lsb = kDataOffset + (loop_start / 32u) * 18u * uint32_t(channels);
    const uint32_t leb = kDataOffset + ((loop_end + 31u) / 32u) * 18u * uint32_t(channels);
    PutBe32(buf, 0x18, 1u);
    PutBe32(buf, 0x1C, loop_start);
    PutBe32(buf, 0x20, lsb);
    PutBe32(buf, 0x24, loop_end);
    PutBe32(buf, 0x28, leb);
  }
  std::memcpy(buf.data() + kDataOffset - 6u, "(c)CRI", 6u);

  for (uint32_t b = 0; b < num_blocks; ++b) {
    const uint8_t nibble = (b & 1u) ? 0x04u : 0x0Cu;  // +4 / -4
    const uint8_t packed = uint8_t((nibble << 4) | nibble);
    for (uint8_t ch = 0; ch < channels; ++ch) {
      const size_t off = kDataOffset + (size_t(b) * channels + ch) * 18u;
      PutBe16(buf, off, 1200u);  // scale = 1201 -> amplitude ~4804 / 32768 (~ -16.7 dBFS)
      std::memset(buf.data() + off + 2u, packed, 16u);
    }
  }
  return buf;
}

struct AfsFileInput {
  std::string name;
  std::vector<uint8_t> data;
};

std::vector<uint8_t> BuildAfs(const std::vector<AfsFileInput>& files, bool include_names) {
  const uint32_t count = static_cast<uint32_t>(files.size());
  const uint32_t header_bytes = 8u + count * 8u + 8u;
  auto align2k = [](uint32_t v) { return (v + 2047u) & ~2047u; };

  uint32_t cursor = align2k(header_bytes);
  std::vector<uint32_t> offsets;
  offsets.reserve(count);
  for (const auto& f : files) {
    offsets.push_back(cursor);
    cursor = align2k(cursor + static_cast<uint32_t>(f.data.size()));
  }

  const uint32_t dir_off = include_names ? cursor : 0u;
  const uint32_t dir_sz = include_names ? (count * 48u) : 0u;
  const uint32_t total = include_names ? (dir_off + dir_sz) : cursor;

  std::vector<uint8_t> out(total, 0u);
  out[0] = 'A';
  out[1] = 'F';
  out[2] = 'S';
  out[3] = 0u;
  PutLe32(out, 4u, count);

  for (uint32_t i = 0; i < count; ++i) {
    PutLe32(out, 8u + i * 8u, offsets[i]);
    PutLe32(out, 8u + i * 8u + 4u, static_cast<uint32_t>(files[i].data.size()));
    if (!files[i].data.empty()) {
      std::memcpy(out.data() + offsets[i], files[i].data.data(), files[i].data.size());
    }
  }

  if (include_names) {
    PutLe32(out, 8u + count * 8u, dir_off);
    PutLe32(out, 8u + count * 8u + 4u, dir_sz);
    for (uint32_t i = 0; i < count; ++i) {
      const size_t n = std::min<size_t>(31u, files[i].name.size());
      std::memcpy(out.data() + dir_off + i * 48u, files[i].name.data(), n);
    }
  }
  return out;
}

std::vector<uint8_t> BuildId3v23Mp3(const std::string& title, const std::string& artist) {
  std::vector<uint8_t> frames;
  auto push_frame = [&](const char id[4], const std::string& text) {
    if (text.empty()) return;
    const uint32_t payload_sz = static_cast<uint32_t>(1u + text.size());
    const size_t start = frames.size();
    frames.resize(start + 10u + payload_sz, 0u);
    std::memcpy(frames.data() + start, id, 4u);
    PutBe32(frames, start + 4u, payload_sz);
    frames[start + 10u] = 3u;  // UTF-8
    std::memcpy(frames.data() + start + 11u, text.data(), text.size());
  };
  push_frame("TIT2", title);
  push_frame("TPE1", artist);

  std::vector<uint8_t> mp3;
  if (!frames.empty()) {
    mp3.resize(10u, 0u);
    mp3[0] = 'I';
    mp3[1] = 'D';
    mp3[2] = '3';
    mp3[3] = 3u;
    mp3[4] = 0u;
    PutSynchsafe32(mp3, 6u, static_cast<uint32_t>(frames.size()));
    mp3.insert(mp3.end(), frames.begin(), frames.end());
  }
  // Fake MPEG frame payload bytes (decoded by mock callback).
  mp3.push_back(0xFFu);
  mp3.push_back(0xFBu);
  mp3.push_back(0x90u);
  mp3.push_back(0x00u);
  mp3.resize(mp3.size() + 64u, 0x11u);
  return mp3;
}

struct XwbWaveSpec {
  uint32_t index = 0;
  uint32_t sample_rate = 44100;
  uint8_t channels = 2;
  uint32_t duration_samples = 0;
  uint32_t loop_start = 0;
  uint32_t loop_length = 0;
  std::vector<uint8_t> payload;
};

std::vector<uint8_t> BuildXwbV40(uint32_t entry_count, const std::vector<XwbWaveSpec>& specs) {
  constexpr uint32_t kBankDataOff = 0x30u;
  constexpr uint32_t kBankDataLen = 96u;
  constexpr uint32_t kEntrySize = 24u;
  const uint32_t meta_off = kBankDataOff + kBankDataLen;
  const uint32_t meta_len = entry_count * kEntrySize;
  const uint32_t data_off = (meta_off + meta_len + 0xFFFu) & ~0xFFFu;

  uint32_t cur_play = 0u;
  std::vector<uint32_t> play_offsets(specs.size(), 0u);
  for (size_t i = 0; i < specs.size(); ++i) {
    play_offsets[i] = cur_play;
    cur_play += static_cast<uint32_t>(specs[i].payload.size());
  }
  const uint32_t data_len = std::max<uint32_t>(16u, cur_play);

  std::vector<uint8_t> buf(data_off + data_len, 0u);
  std::memcpy(buf.data(), "DNBW", 4u);
  PutBe32(buf, 4u, 40u);  // v40 (DOAX2)
  PutBe32(buf, 8u, kBankDataOff);
  PutBe32(buf, 12u, kBankDataLen);
  PutBe32(buf, 16u, meta_off);
  PutBe32(buf, 20u, meta_len);
  PutBe32(buf, 40u, data_off);
  PutBe32(buf, 44u, data_len);

  PutBe32(buf, kBankDataOff + 0u, 0u);
  PutBe32(buf, kBankDataOff + 4u, entry_count);
  PutBe32(buf, kBankDataOff + 72u, kEntrySize);

  for (size_t i = 0; i < specs.size(); ++i) {
    const auto& s = specs[i];
    if (s.index >= entry_count) continue;
    const size_t eoff = meta_off + size_t(s.index) * kEntrySize;
    // v40 MiniWaveFormat: 2-bit format tag (XMA=2), 3-bit channels, 18-bit rate.
    const uint32_t mini_fmt = 2u | (uint32_t(s.channels & 0x7u) << 2) |
                              ((s.sample_rate & 0x3FFFFu) << 5);
    PutBe32(buf, eoff + 0u, s.duration_samples << 4);
    PutBe32(buf, eoff + 4u, mini_fmt);
    PutBe32(buf, eoff + 8u, play_offsets[i]);
    PutBe32(buf, eoff + 12u, static_cast<uint32_t>(s.payload.size()));
    PutBe32(buf, eoff + 16u, s.loop_start);
    PutBe32(buf, eoff + 20u, s.loop_length);
    if (!s.payload.empty()) {
      std::memcpy(buf.data() + data_off + play_offsets[i], s.payload.data(), s.payload.size());
    }
  }
  return buf;
}

std::vector<uint8_t> BuildMinimalXdvdfsIso(const std::string& filename,
                                           const std::vector<uint8_t>& file_data) {
  constexpr uint32_t kSector = doa4::xdvdfs::kSector;
  const uint32_t root_sector = 33u;
  const uint32_t file_sector = 34u;
  const uint32_t file_sectors = static_cast<uint32_t>((file_data.size() + kSector - 1u) / kSector);
  const uint32_t total_sectors = file_sector + std::max<uint32_t>(1u, file_sectors);

  std::vector<uint8_t> iso(size_t(total_sectors) * kSector, 0u);
  const size_t desc_off = 32u * kSector;
  std::memcpy(iso.data() + desc_off, "MICROSOFT*XBOX*MEDIA", 20u);
  PutLe32(iso, desc_off + 20u, root_sector);
  PutLe32(iso, desc_off + 24u, kSector);

  const size_t root_off = size_t(root_sector) * kSector;
  PutLe16(iso, root_off + 0u, 0u);
  PutLe16(iso, root_off + 2u, 0u);
  PutLe32(iso, root_off + 4u, file_sector);
  PutLe32(iso, root_off + 8u, static_cast<uint32_t>(file_data.size()));
  iso[root_off + 12u] = 0x20u;  // regular file
  iso[root_off + 13u] = static_cast<uint8_t>(filename.size());
  std::memcpy(iso.data() + root_off + 14u, filename.data(), filename.size());

  const size_t file_off = size_t(file_sector) * kSector;
  if (!file_data.empty()) {
    std::memcpy(iso.data() + file_off, file_data.data(), file_data.size());
  }
  return iso;
}

void FillStereoSineFloat(std::vector<float>& out, uint32_t sample_rate, size_t frames, float amp) {
  out.resize(frames * 2u);
  for (size_t i = 0; i < frames; ++i) {
    const float s = amp * static_cast<float>(std::sin(2.0 * kPi * 1000.0 * double(i) / double(sample_rate)));
    out[i * 2u + 0u] = s;
    out[i * 2u + 1u] = s;
  }
}

void FillStereoSineI16(std::vector<int16_t>& out, uint32_t sample_rate, size_t frames, float amp) {
  out.resize(frames * 2u);
  for (size_t i = 0; i < frames; ++i) {
    const double s = amp * std::sin(2.0 * kPi * 1000.0 * double(i) / double(sample_rate));
    const int16_t q = static_cast<int16_t>(std::clamp(std::lround(s * 32767.0), -32768L, 32767L));
    out[i * 2u + 0u] = q;
    out[i * 2u + 1u] = q;
  }
}

void TestPerCheckboxGates() {
  // Vanilla mode: costumes off, music on, music-only selectable.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, false, true, "off: vanilla mode", false, false);
    CHECK(!g.costumes_enabled);
    CHECK(g.costumes_why == "off: vanilla mode");
    CHECK(g.music_enabled);
    CHECK(g.start_enabled);
    CHECK(g.button_label == "Import DOA2U music...");
  }
  // Vanilla mode with Costumes still checked by default: effective selection is Music-only.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, true, true, "off: vanilla mode", false, false);
    CHECK(!g.costumes_enabled);
    CHECK(g.music_enabled);
    CHECK(g.start_enabled);
    CHECK(g.button_label == "Import DOA2U music...");
  }
  // Vanilla mode with only Costumes checked: Start disabled with costume reason.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, true, false, "off: vanilla mode", false, false);
    CHECK(!g.costumes_enabled);
    CHECK(g.music_enabled);
    CHECK(!g.start_enabled);
    CHECK(g.start_why == "off: vanilla mode");
    CHECK(g.button_label == "Import DOA2U costumes...");
  }
  // Online lobby connected (non-match): music-only stays enabled.
  {
    const auto g = EvaluateGate(Game::kDoaX2, true, true, true, "off: connected to online lobby", false, false);
    CHECK(!g.costumes_enabled);
    CHECK(g.music_enabled);
    CHECK(g.start_enabled);
    CHECK(g.button_label == "Import DOAX2 music...");
  }
  // Normal mode labels for all 3 games.
  {
    const auto g2 = EvaluateGate(Game::kDoa2u, true, true, true, {}, false, false);
    CHECK(g2.costumes_enabled && g2.music_enabled && g2.start_enabled);
    CHECK(g2.button_label == "Import DOA2U costumes & music...");

    const auto g3 = EvaluateGate(Game::kDoa3, true, true, true, {}, false, false);
    CHECK(g3.button_label == "Import DOA3 costumes & music...");
    const auto g3c = EvaluateGate(Game::kDoa3, true, true, false, {}, false, false);
    CHECK(g3c.button_label == "Import DOA3 costumes...");
    const auto g3m = EvaluateGate(Game::kDoa3, true, false, true, {}, false, false);
    CHECK(g3m.button_label == "Import DOA3 music...");

    const auto gx = EvaluateGate(Game::kDoaX2, true, true, true, {}, false, false);
    CHECK(gx.button_label == "Import DOAX2 swimsuits & music...");
    const auto gxc = EvaluateGate(Game::kDoaX2, true, true, false, {}, false, false);
    CHECK(gxc.button_label == "Import DOAX2 swimsuits...");
  }
  // Both unchecked -> Start disabled.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, false, false, {}, false, false);
    CHECK(g.costumes_enabled);
    CHECK(g.music_enabled);
    CHECK(!g.start_enabled);
  }
  // No source -> Start disabled.
  {
    const auto g = EvaluateGate(Game::kDoa2u, false, true, true, {}, false, false);
    CHECK(!g.start_enabled);
  }
  // session_locked -> both disabled and Start disabled.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, true, true, {}, true, false);
    CHECK(!g.costumes_enabled);
    CHECK(!g.music_enabled);
    CHECK(!g.start_enabled);
  }
  // DOA2U 3-checkbox combinations (costumes, stages, music).
  {
    const auto all3 = EvaluateGate(Game::kDoa2u, true, true, true, {}, false, false, true, true);
    CHECK(all3.costumes_enabled && all3.stages_enabled && all3.music_enabled && all3.start_enabled);
    CHECK(all3.button_label == "Import DOA2U costumes, stages & music...");

    const auto cs = EvaluateGate(Game::kDoa2u, true, true, false, {}, false, false, true, true);
    CHECK(cs.start_enabled && cs.button_label == "Import DOA2U costumes & stages...");

    const auto cm = EvaluateGate(Game::kDoa2u, true, true, true, {}, false, false, true, false);
    CHECK(cm.start_enabled && cm.button_label == "Import DOA2U costumes & music...");

    const auto sm = EvaluateGate(Game::kDoa2u, true, false, true, {}, false, false, true, true);
    CHECK(sm.start_enabled && sm.button_label == "Import DOA2U stages & music...");

    const auto c_only = EvaluateGate(Game::kDoa2u, true, true, false, {}, false, false, true, false);
    CHECK(c_only.start_enabled && c_only.button_label == "Import DOA2U costumes...");

    const auto s_only = EvaluateGate(Game::kDoa2u, true, false, false, {}, false, false, true, true);
    CHECK(s_only.start_enabled && s_only.button_label == "Import DOA2U stages...");

    const auto m_only = EvaluateGate(Game::kDoa2u, true, false, true, {}, false, false, true, false);
    CHECK(m_only.start_enabled && m_only.button_label == "Import DOA2U music...");

    const auto none = EvaluateGate(Game::kDoa2u, true, false, false, {}, false, false, true, false);
    CHECK(!none.start_enabled && none.button_label == "Import DOA2U...");
    CHECK(none.start_why == "Select costumes, stages, or music to import");

    // Vanilla mode disables Costumes & Stages while keeping Music selectable.
    const auto van_all = EvaluateGate(Game::kDoa2u, true, true, true, "off: vanilla mode", false, false, true, true);
    CHECK(!van_all.costumes_enabled && !van_all.stages_enabled && van_all.music_enabled && van_all.start_enabled);
    CHECK(van_all.stages_why == "off: vanilla mode");
    CHECK(van_all.button_label == "Import DOA2U music...");

    const auto van_s = EvaluateGate(Game::kDoa2u, true, false, false, "off: vanilla mode", false, false, true, true);
    CHECK(!van_s.stages_enabled && !van_s.start_enabled);
    CHECK(van_s.start_why == "off: vanilla mode");
    CHECK(van_s.button_label == "Import DOA2U stages...");

    // Session lock disables all three.
    const auto locked = EvaluateGate(Game::kDoa2u, true, true, true, {}, true, false, true, true);
    CHECK(!locked.costumes_enabled && !locked.stages_enabled && !locked.music_enabled && !locked.start_enabled);
  }
  // music_busy -> music disabled and Start disabled.
  {
    const auto g = EvaluateGate(Game::kDoa2u, true, false, true, {}, false, true);
    CHECK(!g.music_enabled);
    CHECK(!g.start_enabled);
  }
}

void TestDoa2uAndDoa3FolderExtraction() {
  ScopedTempDir tmp("doa2u_doa3");
  const fs::path ud = tmp.path / "ud";

  // --- DOA2U: case-insensitive DOA2/bgm.afs with valid ADX v3, dummy.adx, and duplicate slot 34 ---
  {
    const fs::path src = tmp.path / "doa2u_disc";
    const auto ks_adx = BuildAdxV3(44100u, 2u, 26460u, true, 320u, 24000u);
    const auto he_end_adx = BuildAdxV3(44100u, 2u, 26460u, false, 0u, 0u);
    const std::vector<uint8_t> dummy_bytes(64u, 0xAAu);

    std::vector<AfsFileInput> files;
    files.push_back({"bgm_doa2_ks.adx", ks_adx});
    files.push_back({"bgm_doa2_he_end.adx", he_end_adx});
    files.push_back({"dummy.adx", dummy_bytes});
    while (files.size() < 34u) {
      files.push_back({"dummy.adx", dummy_bytes});
    }
    // Slot 34 duplicate bgm_doa2_he_end.adx must be deduplicated cleanly.
    files.push_back({"bgm_doa2_he_end.adx", he_end_adx});
    CHECK(files.size() == 35u);

    WriteBytes(src / "doa2" / "BGM.AFS", BuildAfs(files, true));

    DecodeCallbacks decoders;
    const auto res = ImportGameMusic(
        Game::kDoa2u, src, ud, -18.0, decoders,
        [] { return false; }, {}, {});
    CHECK(res.outcome == MusicOutcome::kReady);
    CHECK(res.tracks_imported == 2);

    const fs::path out_dir = ud / "jukebox" / "doa2u";
    CHECK(fs::is_regular_file(out_dir / "manifest.json"));
    CHECK(fs::is_regular_file(out_dir / "bgm_doa2_ks.opus"));
    CHECK(fs::is_regular_file(out_dir / "bgm_doa2_he_end.opus"));
    CHECK(!fs::exists(out_dir / "bgm_doa2_ks.adx"));
    CHECK(!fs::exists(out_dir / "dummy.adx"));
    CHECK(!fs::exists(ud / "jukebox" / "doa2u.new"));
    CHECK(!fs::exists(ud / "jukebox" / "doa2u.old"));

    const uint32_t expected_total_48k = opus::ScaleFramesTo48k(26460u, 44100u);
    const uint32_t expected_ls_48k = opus::ScaleFramesTo48k(320u, 44100u);
    const uint32_t expected_le_48k = opus::ScaleFramesTo48k(24000u, 44100u);

    const auto raw_manifest = ReadGameManifest(out_dir / "manifest.json", out_dir);
    CHECK(raw_manifest.has_value() && raw_manifest->size() == 2u);
    if (raw_manifest && !raw_manifest->empty()) {
      const TrackInfo& m0 = (*raw_manifest)[0];
      CHECK(m0.id == "doa2u:bgm_doa2_ks");
      CHECK(m0.format == AudioFormat::kOpus);
      CHECK(m0.sample_rate == 48000u);
      CHECK(m0.channels == 2u);
      CHECK(m0.total_frames == expected_total_48k);
      CHECK(m0.loop_start == expected_ls_48k && m0.loop_end == expected_le_48k);
    }

    Catalog cat;
    cat.Load({}, ud);
    CHECK(cat.ImportedCount(Game::kDoa2u) == 2u);
    const TrackInfo* ks = cat.FindById("doa2u:bgm_doa2_ks");
    CHECK(ks != nullptr && ks->available);
    if (ks) {
      CHECK(ks->title == "Kasumi Theme");
      CHECK(ks->format == AudioFormat::kOpus);
      CHECK(ks->default_in_pool);
      CHECK(ks->sample_rate == 48000u);
      CHECK(ks->channels == 2u);
      CHECK(ks->total_frames == expected_total_48k);
      CHECK(ks->loop_start == expected_ls_48k);
      CHECK(ks->loop_end == expected_le_48k);
      CHECK(std::isfinite(ks->linear_gain) && ks->linear_gain > 0.0f);
      CHECK(std::isfinite(ks->gain_db));
      CHECK(std::isfinite(ks->lufs) && ks->lufs > loudness::kAbsoluteGateLufs);
      CHECK(ks->peak > 0.0f && ks->peak * ks->linear_gain <= loudness::kPeakCeiling + 1e-6f);
    }
    const TrackInfo* he = cat.FindById("doa2u:bgm_doa2_he_end");
    CHECK(he != nullptr && he->available && !he->default_in_pool);
    if (he) {
      CHECK(he->loop_start == 0u && he->loop_end == 0u);
    }
  }

  // --- DOA3: slot-order bgm.afs (no filename table) with 26 tracks + dummy slot 26 ---
  {
    const fs::path src = tmp.path / "doa3_disc";
    const auto track_adx = BuildAdxV3(44100u, 2u, 22050u, true, 64u, 20000u);
    const auto end_adx = BuildAdxV3(44100u, 2u, 22050u, false, 0u, 0u);
    std::vector<AfsFileInput> files;
    files.reserve(27u);
    for (size_t i = 0; i < 26u; ++i) {
      files.push_back({"", (i == 17u || i == 25u) ? end_adx : track_adx});
    }
    // Slot 26 dummy ("wwww") must be skipped.
    files.push_back({"", std::vector<uint8_t>(64u, 0x77u)});
    WriteBytes(src / "bgm.afs", BuildAfs(files, false));

    DecodeCallbacks decoders;
    const auto res = ImportGameMusic(
        Game::kDoa3, src, ud, -18.0, decoders,
        [] { return false; }, {}, {});
    CHECK(res.outcome == MusicOutcome::kReady);
    CHECK(res.tracks_imported == 26);
    CHECK(!fs::exists(ud / "jukebox" / "doa3.new"));

    Catalog cat;
    cat.Load({}, ud);
    CHECK(cat.ImportedCount(Game::kDoa3) == 26u);
    const TrackInfo* ks = cat.FindById("doa3:ks_sng");
    CHECK(ks != nullptr && ks->available && ks->title == "Eternity");
    if (ks) {
      CHECK(ks->format == AudioFormat::kOpus && ks->sample_rate == 48000u);
      CHECK(ks->loop_start == opus::ScaleFramesTo48k(64u, 44100u) &&
            ks->loop_end == opus::ScaleFramesTo48k(20000u, 44100u));
      CHECK(std::isfinite(ks->linear_gain) && ks->linear_gain > 0.0f);
    }
    const TrackInfo* sel = cat.FindById("doa3:sel_sng");
    CHECK(sel != nullptr && sel->available && !sel->default_in_pool);
  }
}

void TestDoaX2FolderExtraction() {
  ScopedTempDir tmp("doax2");
  const fs::path src = tmp.path / "doax2_disc";
  const fs::path ud = tmp.path / "ud";

  const auto bwitched = BuildId3v23Mp3("Custom Fit", "Custom Artist");
  const auto bahamen = BuildId3v23Mp3("", "");
  WriteBytes(src / "DAT" / "SOUND" / "SONGS" / "BWitched.mp3", bwitched);
  WriteBytes(src / "DAT" / "SOUND" / "SONGS" / "BahaMen1.mp3", bahamen);

  std::vector<XwbWaveSpec> waves;
  waves.push_back({8u, 48000u, 2u, 28800u, 384u, 28000u, std::vector<uint8_t>(32u, 0x08u)});
  // Wave 72 (bgm_rmx_hak): interior loop bounds [1000, 11000] preserved in manifest.
  waves.push_back({72u, 44100u, 2u, 26460u, 1000u, 10000u, std::vector<uint8_t>(32u, 0x48u)});
  // Wave 111 (bgm_ending): loop_length overshoots total_frames to verify clamping.
  waves.push_back({111u, 44100u, 2u, 26460u, 384u, 999999u, std::vector<uint8_t>(32u, 0x6Fu)});
  WriteBytes(src / "DAT" / "SOUND" / "bgm_stream.xwb", BuildXwbV40(112u, waves));

  DecodeCallbacks decoders;
  int mp3_calls = 0;
  int xma_calls = 0;
  decoders.decode_mp3 = [&](const fs::path&, const PcmFloatSink& sink) -> bool {
    ++mp3_calls;
    std::vector<float> pcm;
    FillStereoSineFloat(pcm, 44100u, 26460u, 0.25f);
    return sink(pcm.data(), 26460u, 44100u, 2u);
  };
  decoders.decode_xma = [&](std::span<const uint8_t> data, uint32_t sr, uint32_t ch,
                            uint32_t) -> std::optional<DecodedPcm16> {
    ++xma_calls;
    CHECK(!data.empty());
    CHECK(ch == 2u);
    DecodedPcm16 out;
    out.sample_rate = sr;
    out.channels = ch;
    const size_t frames = (sr == 48000u) ? 28800u : 26460u;
    FillStereoSineI16(out.samples, sr, frames, 0.25f);
    return out;
  };

  const auto res = ImportGameMusic(
      Game::kDoaX2, src, ud, -18.0, decoders,
      [] { return false; }, {}, {});
  CHECK(res.outcome == MusicOutcome::kReady);
  CHECK(res.tracks_imported == 5);
  CHECK(mp3_calls == 2);
  CHECK(xma_calls == 3);

  const fs::path out_dir = ud / "jukebox" / "doax2";
  CHECK(fs::is_regular_file(out_dir / "BWitched.opus"));
  CHECK(fs::is_regular_file(out_dir / "BahaMen1.opus"));
  CHECK(fs::is_regular_file(out_dir / "bgm_poledance_full.opus"));
  CHECK(fs::is_regular_file(out_dir / "bgm_rmx_hak.opus"));
  CHECK(fs::is_regular_file(out_dir / "bgm_ending.opus"));
  CHECK(!fs::exists(out_dir / "BWitched.mp3"));
  CHECK(!fs::exists(out_dir / "bgm_rmx_hak.wav"));
  CHECK(!fs::exists(ud / "jukebox" / "doax2.new"));

  // Confirm Opus files are readable by OpusStreamDecoder with embedded 48 kHz loop bounds.
  const uint32_t expected_rmx_total = opus::ScaleFramesTo48k(26460u, 44100u);
  const uint32_t expected_rmx_ls = opus::ScaleFramesTo48k(1000u, 44100u);
  const uint32_t expected_rmx_le = opus::ScaleFramesTo48k(11000u, 44100u);
  opus::OpusStreamDecoder od;
  CHECK(od.Open(out_dir / "bgm_rmx_hak.opus"));
  CHECK(od.sample_rate() == 48000u && od.channels() == 2u && od.total_frames() == expected_rmx_total);
  CHECK(od.loop_start() == expected_rmx_ls && od.loop_end() == expected_rmx_le);
  od.Close();

  Catalog cat;
  cat.Load({}, ud);
  CHECK(cat.ImportedCount(Game::kDoaX2) == 5u);

  const TrackInfo* bw = cat.FindById("doax2:BWitched");
  CHECK(bw != nullptr && bw->available);
  if (bw) {
    CHECK(bw->title == "Custom Fit");
    CHECK(bw->subtitle == "Custom Artist");
    CHECK(bw->format == AudioFormat::kOpus);
    CHECK(bw->sample_rate == 48000u);
    CHECK(std::isfinite(bw->linear_gain) && bw->linear_gain > 0.0f);
    CHECK(bw->lufs > loudness::kAbsoluteGateLufs);
  }
  const TrackInfo* bm = cat.FindById("doax2:BahaMen1");
  CHECK(bm != nullptr && bm->available);
  if (bm) {
    CHECK(bm->title == "Double Lovin'");
    CHECK(bm->subtitle == "Baha Men");
  }
  const TrackInfo* pole = cat.FindById("doax2:bgm_poledance_full");
  CHECK(pole != nullptr && pole->available && pole->default_in_pool);
  if (pole) {
    CHECK(pole->format == AudioFormat::kOpus && pole->sample_rate == 48000u);
  }
  const TrackInfo* rmx = cat.FindById("doax2:bgm_rmx_hak");
  CHECK(rmx != nullptr && rmx->available && rmx->default_in_pool);
  if (rmx) {
    CHECK(rmx->format == AudioFormat::kOpus);
    CHECK(rmx->loop_start == expected_rmx_ls && rmx->loop_end == expected_rmx_le);
    CHECK(std::isfinite(rmx->linear_gain) && rmx->linear_gain > 0.0f);
  }
  const TrackInfo* end = cat.FindById("doax2:bgm_ending");
  CHECK(end != nullptr && end->available && !end->default_in_pool);
  if (end) {
    CHECK(end->format == AudioFormat::kOpus);
    CHECK(end->loop_start == opus::ScaleFramesTo48k(384u, 44100u) &&
          end->loop_end == expected_rmx_total);
  }
}

void TestBeforeSwapReleaseCalledOnReimport() {
  ScopedTempDir tmp("swap_release");
  const fs::path src = tmp.path / "disc";
  const fs::path ud = tmp.path / "ud";
  const auto ks_adx = BuildAdxV3(44100u, 2u, 22050u, true, 0u, 20000u);
  WriteBytes(src / "bgm.afs", BuildAfs({{"bgm_doa2_ks.adx", ks_adx}}, true));

  DecodeCallbacks decoders;
  const auto first = ImportGameMusic(Game::kDoa2u, src, ud, -18.0, decoders, {}, {}, {});
  CHECK(first.outcome == MusicOutcome::kReady);

  const fs::path final_dir = ud / "jukebox" / "doa2u";
  const fs::path stage_dir = ud / "jukebox" / "doa2u.new";
  const fs::path old_dir = ud / "jukebox" / "doa2u.old";
  const fs::path sentinel = final_dir / "old_sentinel.txt";
  WriteText(sentinel, "old-generation");

  int release_calls = 0;
  bool sentinel_existed_before_swap = false;
  bool staged_manifest_existed = false;
  Game released_game = Game::kDoa4;

  const auto second = ImportGameMusic(
      Game::kDoa2u, src, ud, -18.0, decoders, {}, {}, [&](Game g) {
        ++release_calls;
        released_game = g;
        sentinel_existed_before_swap = fs::is_regular_file(sentinel);
        staged_manifest_existed = fs::is_regular_file(stage_dir / "manifest.json");
      });

  CHECK(second.outcome == MusicOutcome::kReady);
  CHECK(release_calls == 1);
  CHECK(released_game == Game::kDoa2u);
  CHECK(sentinel_existed_before_swap);
  CHECK(staged_manifest_existed);
  CHECK(!fs::exists(sentinel));
  CHECK(fs::is_regular_file(final_dir / "manifest.json"));
  CHECK(!fs::exists(stage_dir));
  CHECK(!fs::exists(old_dir));
}

void TestWrongSourceAndCancel() {
  ScopedTempDir tmp("wrong_cancel");
  const fs::path ud = tmp.path / "ud";
  const fs::path empty_src = tmp.path / "empty_disc";
  fs::create_directories(empty_src);

  // Pre-populate existing doa2u folder.
  const fs::path existing_dir = ud / "jukebox" / "doa2u";
  const fs::path existing_manifest = existing_dir / "manifest.json";
  const std::string sentinel_json = "{\"version\":1,\"game\":\"doa2u\",\"tracks\":[]}";
  WriteText(existing_manifest, sentinel_json);

  int release_calls = 0;
  DecodeCallbacks decoders;
  const auto wrong_doa2u = ImportGameMusic(
      Game::kDoa2u, empty_src, ud, -18.0, decoders, {}, {},
      [&](Game) { ++release_calls; });
  CHECK(wrong_doa2u.outcome == MusicOutcome::kWrongSource);
  CHECK(release_calls == 0);
  CHECK(ReadText(existing_manifest) == sentinel_json);
  CHECK(!fs::exists(ud / "jukebox" / "doa2u.new"));

  const auto wrong_doax2 = ImportGameMusic(
      Game::kDoaX2, empty_src, ud, -18.0, decoders, {}, {},
      [&](Game) { ++release_calls; });
  CHECK(wrong_doax2.outcome == MusicOutcome::kWrongSource);
  CHECK(release_calls == 0);

  // Cancel mid-extraction cleans up .new and preserves existing folder.
  const fs::path valid_src = tmp.path / "valid_disc";
  const auto adx = BuildAdxV3(44100u, 2u, 22050u, false, 0u, 0u);
  WriteBytes(valid_src / "bgm.afs",
             BuildAfs({{"bgm_doa2_ks.adx", adx},
                       {"bgm_doa2_ln.adx", adx},
                       {"bgm_doa2_gn.adx", adx}}, true));

  std::atomic<bool> cancel_flag{false};
  int progress_events = 0;
  const auto cancelled = ImportGameMusic(
      Game::kDoa2u, valid_src, ud, -18.0, decoders,
      [&] { return cancel_flag.load(); },
      [&](const MusicProgress& p) {
        ++progress_events;
        if (p.done >= 1) cancel_flag.store(true);
      },
      [&](Game) { ++release_calls; });
  CHECK(progress_events >= 1);
  CHECK(cancelled.outcome == MusicOutcome::kCancelled);
  CHECK(release_calls == 0);
  CHECK(ReadText(existing_manifest) == sentinel_json);
  CHECK(!fs::exists(ud / "jukebox" / "doa2u.new"));
  CHECK(!fs::exists(ud / "jukebox" / "doa2u.old"));
}

void TestXdvdfsIsoExtraction() {
  ScopedTempDir tmp("iso");
  const fs::path ud = tmp.path / "ud";
  const auto adx = BuildAdxV3(44100u, 2u, 22050u, true, 128u, 18000u);
  const auto afs = BuildAfs({{"bgm_doa2_ry.adx", adx}}, true);
  const fs::path iso_path = tmp.path / "doa2u.iso";
  WriteBytes(iso_path, BuildMinimalXdvdfsIso("bgm.afs", afs));

  DecodeCallbacks decoders;
  const auto res = ImportGameMusic(Game::kDoa2u, iso_path, ud, -18.0, decoders, {}, {}, {});
  CHECK(res.outcome == MusicOutcome::kReady);
  CHECK(res.tracks_imported == 1);

  Catalog cat;
  cat.Load({}, ud);
  const TrackInfo* ry = cat.FindById("doa2u:bgm_doa2_ry");
  CHECK(ry != nullptr && ry->available);
  if (ry) {
    CHECK(ry->title == "Ryu Hayabusa Theme");
    CHECK(ry->format == AudioFormat::kOpus && ry->sample_rate == 48000u);
    CHECK(ry->loop_start == opus::ScaleFramesTo48k(128u, 44100u) &&
          ry->loop_end == opus::ScaleFramesTo48k(18000u, 44100u));
    CHECK(std::isfinite(ry->linear_gain) && ry->linear_gain > 0.0f);
  }
}

void TestCompactLegacyMusicToOpus() {
  ScopedTempDir tmp("compact_legacy");
  const fs::path ud = tmp.path / "ud";
  const fs::path d2_dir = ud / "jukebox" / "doa2u";
  const auto ks_adx = BuildAdxV3(44100u, 2u, 26460u, true, 320u, 24000u);
  WriteBytes(d2_dir / "bgm_doa2_ks.adx", ks_adx);

  TrackInfo legacy;
  legacy.id = "doa2u:bgm_doa2_ks";
  legacy.title = "Kasumi Theme";
  legacy.subtitle = "DOA2 Ultimate";
  legacy.category = "Character";
  legacy.game = Game::kDoa2u;
  legacy.format = AudioFormat::kAdx;
  legacy.default_in_pool = true;
  legacy.available = true;
  legacy.file_path = "bgm_doa2_ks.adx";
  legacy.sample_rate = 44100u;
  legacy.channels = 2u;
  legacy.total_frames = 26460u;
  legacy.loop_start = 320u;
  legacy.loop_end = 24000u;
  CHECK(WriteGameManifest(d2_dir / "manifest.json", Game::kDoa2u, {legacy}));

  const auto before = InspectLegacyMusic(ud);
  CHECK(before.legacy_tracks == 1u);
  CHECK(before.legacy_bytes == ks_adx.size());
  CHECK(before.games.size() == 1u && before.games[0] == Game::kDoa2u);

  int releases = 0;
  DecodeCallbacks decoders;
  const auto res = CompactGameMusicToOpus(
      Game::kDoa2u, ud, -18.0, decoders, {}, {}, [&](Game) { ++releases; });
  CHECK(res.outcome == MusicOutcome::kReady);
  CHECK(res.tracks_imported == 1);
  CHECK(releases == 1);
  CHECK(fs::is_regular_file(d2_dir / "bgm_doa2_ks.opus"));
  CHECK(!fs::exists(d2_dir / "bgm_doa2_ks.adx"));

  const auto after = InspectLegacyMusic(ud);
  CHECK(after.legacy_tracks == 0u && after.games.empty());

  Catalog cat;
  cat.Load({}, ud);
  const TrackInfo* ks = cat.FindById("doa2u:bgm_doa2_ks");
  CHECK(ks != nullptr && ks->available && ks->format == AudioFormat::kOpus);
  if (ks) {
    CHECK(ks->sample_rate == 48000u);
    CHECK(ks->loop_start == opus::ScaleFramesTo48k(320u, 44100u));
    CHECK(ks->loop_end == opus::ScaleFramesTo48k(24000u, 44100u));
  }
}

void TestRunnerLifecycle() {
  ScopedTempDir tmp("runner");
  const fs::path src = tmp.path / "disc";
  const fs::path ud = tmp.path / "ud";
  const auto adx = BuildAdxV3(44100u, 2u, 22050u, false, 0u, 0u);
  WriteBytes(src / "bgm.afs", BuildAfs({{"bgm_doa2_ks.adx", adx}}, true));

  std::mutex mu;
  std::vector<std::function<void()>> posted;
  int progress_hits = 0;
  int result_hits = 0;
  MusicResult cb_result;
  bool busy_during_result = true;

  Runner runner;
  CHECK(!runner.busy());
  CHECK(!runner.result().has_value());

  Runner::RunRequest req;
  req.game = Game::kDoa2u;
  req.source = src;
  req.user_data = ud;
  req.reference_lufs = -18.0;
  req.post = [&](std::function<void()> fn) {
    std::lock_guard<std::mutex> lk(mu);
    posted.push_back(std::move(fn));
  };
  req.on_progress = [&](const MusicProgress&) { ++progress_hits; };
  req.on_result = [&](const MusicResult& r) {
    ++result_hits;
    cb_result = r;
    busy_during_result = runner.busy();
  };

  CHECK(runner.Start(std::move(req)));
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
  while (runner.busy() && std::chrono::steady_clock::now() < deadline) {
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  CHECK(!runner.busy());
  CHECK(runner.result().has_value());
  CHECK(runner.result()->outcome == MusicOutcome::kReady);
  CHECK(runner.result()->tracks_imported == 1);

  std::vector<std::function<void()>> drain;
  {
    std::lock_guard<std::mutex> lk(mu);
    drain.swap(posted);
  }
  for (auto& fn : drain) fn();
  CHECK(progress_hits >= 1);
  CHECK(result_hits == 1);
  CHECK(cb_result.outcome == MusicOutcome::kReady);
  CHECK(!busy_during_result);

  runner.Reset();
  CHECK(!runner.result().has_value());
  CHECK(runner.progress().done == 0);

  // Test Cancel + Shutdown on a slow DOAX2 mock decoder.
  const fs::path dx_src = tmp.path / "dx_disc";
  WriteBytes(dx_src / "dat" / "sound" / "songs" / "BWitched.mp3", BuildId3v23Mp3("T", "A"));
  std::atomic<bool> entered_decode{false};
  Runner::RunRequest req2;
  req2.game = Game::kDoaX2;
  req2.source = dx_src;
  req2.user_data = ud;
  req2.reference_lufs = -18.0;
  req2.decoders.decode_mp3 = [&](const fs::path&, const PcmFloatSink& sink) -> bool {
    entered_decode.store(true);
    std::vector<float> pcm(512u * 2u, 0.1f);
    for (int i = 0; i < 200; ++i) {
      if (!sink(pcm.data(), 512u, 44100u, 2u)) return false;
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return true;
  };

  CHECK(runner.Start(std::move(req2)));
  const auto enter_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
  while (!entered_decode.load() && std::chrono::steady_clock::now() < enter_deadline) {
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  CHECK(entered_decode.load());
  runner.Cancel();
  CHECK(runner.Shutdown(std::chrono::milliseconds(3000)));
  CHECK(!runner.busy());
  CHECK(runner.result().has_value());
  CHECK(runner.result()->outcome == MusicOutcome::kCancelled);
  CHECK(!fs::exists(ud / "jukebox" / "doax2.new"));
}

void TestRunnerThrowingCallbacksDoNotTerminate() {
  ScopedTempDir tmp("runner_throw");
  const fs::path src = tmp.path / "disc";
  const fs::path ud = tmp.path / "ud";
  const auto adx = BuildAdxV3(44100u, 2u, 22050u, false, 0u, 0u);
  WriteBytes(src / "bgm.afs", BuildAfs({{"bgm_doa2_ks.adx", adx}}, true));

  // Subcase A: throwing post() on result dispatch must not terminate the process.
  {
    Runner runner;
    Runner::RunRequest req;
    req.game = Game::kDoa2u;
    req.source = src;
    req.user_data = ud;
    req.reference_lufs = -18.0;
    req.post = [](std::function<void()>) { throw std::runtime_error("ui queue closed"); };
    req.on_result = [](const MusicResult&) {};

    CHECK(runner.Start(std::move(req)));
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (runner.busy() && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    CHECK(!runner.busy());
    CHECK(runner.result().has_value());
    CHECK(runner.result()->outcome == MusicOutcome::kReady);
  }

  // Subcase B: throwing synchronous on_result (null post) must not terminate the process.
  {
    Runner runner;
    Runner::RunRequest req;
    req.game = Game::kDoa2u;
    req.source = src;
    req.user_data = ud;
    req.reference_lufs = -18.0;
    req.on_result = [](const MusicResult&) { throw std::runtime_error("on_result boom"); };

    CHECK(runner.Start(std::move(req)));
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (runner.busy() && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    CHECK(!runner.busy());
    CHECK(runner.result().has_value());
    CHECK(runner.result()->outcome == MusicOutcome::kReady);
  }
}

void TestCancelBeforeSwapSkipsReleaseAndPreservesExisting() {
  ScopedTempDir tmp("cancel_swap");
  const fs::path ud = tmp.path / "ud";
  const std::string sentinel_json = "{\"version\":1,\"game\":\"doa2u\",\"tracks\":[]}";

  // Subcase A: cancel triggered during EmitProgress("Swapping") aborts before release/rename.
  {
    const fs::path src = tmp.path / "doa2u_disc";
    const auto adx = BuildAdxV3(44100u, 2u, 22050u, false, 0u, 0u);
    WriteBytes(src / "bgm.afs", BuildAfs({{"bgm_doa2_ks.adx", adx}}, true));

    const fs::path existing_manifest = ud / "jukebox" / "doa2u" / "manifest.json";
    WriteText(existing_manifest, sentinel_json);

    std::atomic<bool> cancel_flag{false};
    bool saw_swapping = false;
    int release_calls = 0;
    DecodeCallbacks decoders;
    const auto res = ImportGameMusic(
        Game::kDoa2u, src, ud, -18.0, decoders,
        [&] { return cancel_flag.load(); },
        [&](const MusicProgress& p) {
          if (p.phase == "Swapping") {
            saw_swapping = true;
            cancel_flag.store(true);
          }
        },
        [&](Game) { ++release_calls; });

    CHECK(saw_swapping);
    CHECK(res.outcome == MusicOutcome::kCancelled);
    CHECK(release_calls == 0);
    CHECK(ReadText(existing_manifest) == sentinel_json);
    CHECK(!fs::exists(ud / "jukebox" / "doa2u.new"));
    CHECK(!fs::exists(ud / "jukebox" / "doa2u.old"));
  }

  // Subcase B: detached worker after Runner::Shutdown() timeout never calls before_swap_release
  // or replaces <game>/.
  {
    const fs::path dx_src = tmp.path / "dx_disc";
    WriteBytes(dx_src / "dat" / "sound" / "songs" / "BWitched.mp3", BuildId3v23Mp3("T", "A"));
    const std::string dx_sentinel = "{\"version\":1,\"game\":\"doax2\",\"tracks\":[]}";
    const fs::path dx_manifest = ud / "jukebox" / "doax2" / "manifest.json";
    WriteText(dx_manifest, dx_sentinel);

    auto entered_decode = std::make_shared<std::atomic<bool>>(false);
    auto release_decode = std::make_shared<std::atomic<bool>>(false);
    auto release_calls = std::make_shared<std::atomic<int>>(0);

    Runner runner;
    Runner::RunRequest req;
    req.game = Game::kDoaX2;
    req.source = dx_src;
    req.user_data = ud;
    req.reference_lufs = -18.0;
    req.decoders.decode_mp3 = [entered_decode, release_decode](const fs::path&,
                                                               const PcmFloatSink& sink) -> bool {
      entered_decode->store(true);
      while (!release_decode->load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
      }
      // Ignore sink returning false and return true to ensure post-decode guards still block swap.
      std::vector<float> pcm(512u * 2u, 0.1f);
      sink(pcm.data(), 512u, 44100u, 2u);
      return true;
    };
    req.before_swap_release = [release_calls](Game) { ++(*release_calls); };

    CHECK(runner.Start(std::move(req)));
    const auto enter_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (!entered_decode->load() && std::chrono::steady_clock::now() < enter_deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    CHECK(entered_decode->load());

    // Bound expires while blocked in decode_mp3, so Shutdown detaches with disarmed+cancel set.
    CHECK(!runner.Shutdown(std::chrono::milliseconds(50)));
    release_decode->store(true);

    const auto exit_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (runner.busy() && std::chrono::steady_clock::now() < exit_deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    CHECK(!runner.busy());
    CHECK(release_calls->load() == 0);
    CHECK(ReadText(dx_manifest) == dx_sentinel);
    CHECK(!fs::exists(ud / "jukebox" / "doax2.new"));
    CHECK(!fs::exists(ud / "jukebox" / "doax2.old"));
  }
}

}  // namespace

int main() {
  TestPerCheckboxGates();
  TestDoa2uAndDoa3FolderExtraction();
  TestDoaX2FolderExtraction();
  TestBeforeSwapReleaseCalledOnReimport();
  TestWrongSourceAndCancel();
  TestXdvdfsIsoExtraction();
  TestCompactLegacyMusicToOpus();
  TestRunnerLifecycle();
  TestRunnerThrowingCallbacksDoNotTerminate();
  TestCancelBeforeSwapSkipsReleaseAndPreservesExisting();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
