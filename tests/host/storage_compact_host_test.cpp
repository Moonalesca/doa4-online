// Host tests for src/doa4_storage_compact.cpp (costume D4SPACK2 packing, staged startup swaps,
// importer reuse cache pruning, colour cache cleanup, and unified Runner).
#include "../../src/doa4_storage_compact.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

#include "../../src/doa4_afs_overlay.h"
#include "../../src/doa4_gamefiles.h"
#include "../../src/doa4_suit_pack.h"

namespace fs = std::filesystem;
using namespace doa4::storage_compact;
using namespace doa4::suits;

static int g_checks = 0;
static int g_failures = 0;

#define CK(cond)                                                                             \
  do {                                                                                       \
    ++g_checks;                                                                              \
    if (!(cond)) {                                                                           \
      ++g_failures;                                                                          \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);                                    \
    }                                                                                        \
  } while (0)

static fs::path FreshRoot(const char* name) {
  const fs::path p = fs::temp_directory_path() / (std::string("doa4_storage_compact_test_") + name);
  std::error_code ec;
  fs::remove_all(p, ec);
  fs::create_directories(p, ec);
  return p;
}

static void WriteBytes(const fs::path& p, const std::vector<uint8_t>& data) {
  fs::create_directories(p.parent_path());
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  if (!data.empty()) out.write(reinterpret_cast<const char*>(data.data()), std::streamsize(data.size()));
}

static void WriteText(const fs::path& p, const std::string& text) {
  WriteBytes(p, std::vector<uint8_t>(text.begin(), text.end()));
}

static std::vector<uint8_t> MakeSyntheticXpr2(uint32_t hdr_body, uint8_t tag, size_t body_blocks) {
  std::vector<uint8_t> out(12 + hdr_body + body_blocks * 4096, 0);
  out[0] = 'X';
  out[1] = 'P';
  out[2] = 'R';
  out[3] = '2';
  out[4] = uint8_t(hdr_body >> 24);
  out[5] = uint8_t(hdr_body >> 16);
  out[6] = uint8_t(hdr_body >> 8);
  out[7] = uint8_t(hdr_body);
  const uint32_t dsz = uint32_t(body_blocks * 4096);
  out[8] = uint8_t(dsz >> 24);
  out[9] = uint8_t(dsz >> 16);
  out[10] = uint8_t(dsz >> 8);
  out[11] = uint8_t(dsz);
  for (size_t i = 0; i < hdr_body; ++i) out[12 + i] = uint8_t((tag + i) & 0xFF);
  // Shared compressible pattern across blocks + unique tail per tag
  for (size_t b = 0; b < body_blocks; ++b) {
    for (size_t j = 0; j < 4096; ++j) {
      const uint8_t val = (b + 1 == body_blocks) ? uint8_t((tag * 31 + j) & 0xFF) : uint8_t((b * 7 + j % 19) & 0xFF);
      out[12 + hdr_body + b * 4096 + j] = val;
    }
  }
  return out;
}

static std::vector<uint8_t> ReadSourceAll(const doa4::afs::Source& src) {
  std::vector<uint8_t> out(size_t(src.size()));
  CK(out.empty() || src.Read(0, out.data(), out.size()));
  return out;
}

static void TestPackAndInspectLooseDoa2uAndDoax2() {
  const fs::path ud = FreshRoot("loose_pack");
  // Plant DOA2U loose folder with .tpr, .cat, and .bin sidecar
  const fs::path doa2u = ud / "costumes" / "doa2u";
  const auto aya0 = MakeSyntheticXpr2(2048, 1, 16);
  const auto aya1 = MakeSyntheticXpr2(4096, 2, 16);
  const std::vector<uint8_t> aya_cat(32768, 0x3A);
  const std::vector<uint8_t> aya_bin(512, 0x55);
  WriteBytes(doa2u / "aya00-ed.tpr", aya0);
  WriteBytes(doa2u / "aya01-ed.tpr", aya1);
  WriteBytes(doa2u / "aya00-whole.cat", aya_cat);
  WriteBytes(doa2u / "aya00-ed-surface.bin", aya_bin);
  WriteText(doa2u / "manifest.txt", "doa4-costumes 2\n");

  // Plant loose colour_costumes + costumes_work/doa2u-reuse
  const auto alpha_red = MakeSyntheticXpr2(2048, 3, 12);
  WriteBytes(ud / "colour_costumes" / "alpha_red.tpr", alpha_red);
  WriteText(ud / "colour_costumes" / "manifest.txt", "alpha_red alpha_red.tpr\n");
  WriteBytes(ud / "costumes_work" / "doa2u-reuse" / "abc" / "x.tpr", std::vector<uint8_t>(90000, 0xBB));
  WriteBytes(ud / "costumes_work" / "doa2u-xbe" / "default.xbe", std::vector<uint8_t>(10000, 0xCC));
  // Active import marker that MUST NOT be deleted by PruneImporterReuseCache!
  WriteText(ud / "costumes_work" / "doa2u.ready", "keepme\n");

  const StorageSummary s1 = InspectStorage(ud);
  CK(s1.HasWork());
  CK(s1.costume_folders.size() == 2);
  CK(s1.costume_folders[0].id == "doa2u");
  CK(s1.costume_folders[0].packable_files == 3);
  CK(s1.costume_folders[1].id == "colour_costumes");
  CK(s1.costume_folders[1].packable_files == 1);
  CK(s1.reuse_cache_files == 2 && s1.reuse_cache_bytes == 100000);

  // Run unified Runner (unlocked folders -> both swap immediately!)
  Runner runner;
  Runner::Request req;
  req.user_data = ud;
  req.zstd_level = 6;
  std::atomic<bool> done{false};
  Result got;
  CK(runner.Start(req, [&](const Result& r) {
    got = r;
    done.store(true);
  }));
  while (!done.load()) std::this_thread::sleep_for(std::chrono::milliseconds(5));
  runner.Shutdown();

  CK(got.outcome == Outcome::kReady);
  CK(!got.restart_needed);
  CK(got.bytes_freed_now > 150000);

  // Verify reuse cache pruned WITHOUT touching doa2u.ready
  CK(!fs::exists(ud / "costumes_work" / "doa2u-reuse"));
  CK(!fs::exists(ud / "costumes_work" / "doa2u-xbe"));
  CK(fs::exists(ud / "costumes_work" / "doa2u.ready"));

  // Verify colour_costumes now uses D4SPACK2, loose alpha_red.tpr removed, manifest.txt preserved, byte-exact readback!
  const fs::path colours = ud / "colour_costumes";
  CK(fs::is_regular_file(colours / kZPackName));
  CK(fs::is_regular_file(colours / kZPackIndexName));
  CK(!fs::exists(colours / "alpha_red.tpr"));
  CK(fs::is_regular_file(colours / "manifest.txt"));
  {
    std::string cwhy;
    const auto cpack = SuitPack::Open(colours, &cwhy);
    CK(cpack != nullptr && cpack->is_zstd_pack() && cwhy.empty());
    if (cpack) CK(ReadSourceAll(*cpack->Find("alpha_red.tpr")) == alpha_red);
  }

  // Verify doa2u now uses D4SPACK2, loose .tpr/.cat removed, .bin preserved, byte-exact readback!
  CK(fs::is_regular_file(doa2u / kZPackName));
  CK(fs::is_regular_file(doa2u / kZPackIndexName));
  CK(!fs::exists(doa2u / "aya00-ed.tpr"));
  CK(!fs::exists(doa2u / "aya00-whole.cat"));
  CK(fs::is_regular_file(doa2u / "aya00-ed-surface.bin"));

  std::string why;
  const auto pack = SuitPack::Open(doa2u, &why);
  CK(pack != nullptr && pack->is_zstd_pack() && why.empty());
  if (pack) {
    CK(ReadSourceAll(*pack->Find("aya00-ed.tpr")) == aya0);
    CK(ReadSourceAll(*pack->Find("aya01-ed.tpr")) == aya1);
    CK(ReadSourceAll(*pack->Find("aya00-whole.cat")) == aya_cat);
  }

  // Re-inspect: nothing left to optimize!
  const StorageSummary s2 = InspectStorage(ud);
  CK(!s2.HasWork());
}

static void TestLockedFolderStagesAndSwapsAtStart() {
  const fs::path ud = FreshRoot("staged_swap");
  const fs::path suits_dir = ud / "doax2_suits";
  const auto s0 = MakeSyntheticXpr2(2048, 10, 12);
  const auto s1 = MakeSyntheticXpr2(2048, 11, 12);
  WriteBytes(suits_dir / "vks_ch_d_0.tpr", s0);
  WriteBytes(suits_dir / "vks_cs_a_0.tpr", s1);
  WriteText(suits_dir / "manifest.txt", "doax2-suits 1\n");

  // Hold an open FileSource on vks_ch_d_0.tpr (Windows no-write/delete sharing!) so Runner must stage it.
  {
    const auto held = doa4::afs::FileSource::Open(suits_dir / "vks_ch_d_0.tpr");
    CK(held != nullptr);
    Runner runner;
    Runner::Request req;
    req.user_data = ud;
    req.optimize_music = false;
    req.clear_reuse_cache = false;
    req.zstd_level = 6;
    std::atomic<bool> done{false};
    Result got;
    CK(runner.Start(req, [&](const Result& r) {
      got = r;
      done.store(true);
    }));
    while (!done.load()) std::this_thread::sleep_for(std::chrono::milliseconds(5));
    runner.Shutdown();

    CK(got.outcome == Outcome::kReady);
    CK(got.restart_needed);
    CK(got.bytes_pending_restart > 0);
    // Live folder still intact while locked
    CK(fs::is_regular_file(suits_dir / "vks_ch_d_0.tpr"));
    // Inspector reports pending_restart_swaps == 1 and does not queue it again
    const StorageSummary st = InspectStorage(ud);
    CK(st.pending_restart_swaps == 1);
    CK(st.costume_folders.empty());
  }

  // Simulate next startup (handles released): selective only_id skips non-matching slots, then empty swaps doax2_suits!
  std::vector<std::string> logs;
  CK(CompleteCostumePackSwapsAtStart(ud, {}, "colour_costumes") == 0);
  const size_t swapped = CompleteCostumePackSwapsAtStart(ud, [&](const std::string& s) { logs.push_back(s); });
  CK(swapped == 1);
  CK(fs::is_regular_file(suits_dir / kZPackIndexName));
  CK(!fs::exists(suits_dir / "vks_ch_d_0.tpr"));
  std::string why;
  const auto pack = SuitPack::Open(suits_dir, &why);
  CK(pack && pack->is_zstd_pack());
  if (pack) {
    CK(ReadSourceAll(*pack->Find("vks_ch_d_0.tpr")) == s0);
    CK(ReadSourceAll(*pack->Find("vks_cs_a_0.tpr")) == s1);
  }
}

static void TestStaleStagedPackDiscardedIfManifestChanged() {
  const fs::path ud = FreshRoot("stale_stage");
  const fs::path suits_dir = ud / "doax2_suits";
  const auto s0 = MakeSyntheticXpr2(2048, 20, 8);
  WriteBytes(suits_dir / "vks_ch_d_0.tpr", s0);
  WriteText(suits_dir / "manifest.txt", "doax2-suits 1\n# old\n");

  {
    const auto held = doa4::afs::FileSource::Open(suits_dir / "vks_ch_d_0.tpr");
    Runner runner;
    Runner::Request req;
    req.user_data = ud;
    req.optimize_music = false;
    req.clear_reuse_cache = false;
    req.zstd_level = 3;
    std::atomic<bool> done{false};
    runner.Start(req, [&](const Result&) { done.store(true); });
    while (!done.load()) std::this_thread::sleep_for(std::chrono::milliseconds(5));
    runner.Shutdown();
  }
  // Simulate a newer import replacing manifest.txt before restart!
  WriteText(suits_dir / "manifest.txt", "doax2-suits 1\n# newer import\n");
  const size_t swapped = CompleteCostumePackSwapsAtStart(ud);
  CK(swapped == 0);
  // Loose newer import stayed untouched and stale staging was discarded
  CK(fs::is_regular_file(suits_dir / "vks_ch_d_0.tpr"));
  CK(!fs::exists(suits_dir / kZPackIndexName));
}

static void TestInPlaceBackupRecoveryProgressAndCancel() {
  // 1. Interrupted swap recovery: live folder missing while .zpack_old exists + stale .zpack_tmp exists.
  {
    const fs::path ud = FreshRoot("inplace_recover");
    const fs::path suits_dir = ud / "doax2_suits";
    const fs::path backup_dir = ud / "doax2_suits.zpack_old";
    const fs::path stale_tmp = ud / "doax2_suits.zpack_tmp";
    const auto s0 = MakeSyntheticXpr2(2048, 30, 12);
    const auto s1 = MakeSyntheticXpr2(2048, 31, 12);
    const auto s2 = MakeSyntheticXpr2(2048, 32, 12);
    WriteBytes(backup_dir / "vks_ch_d_0.tpr", s0);
    WriteBytes(backup_dir / "vtn_ch_a_0.tpr", s1);
    WriteBytes(backup_dir / "vhy_cs_a_0.tpr", s2);
    WriteText(backup_dir / "manifest.txt", "doax2-suits 1\n");
    WriteText(stale_tmp / "garbage.tmp", "interrupted\n");

    std::atomic<bool> cancel{false};
    std::string why;
    uint64_t before = 0, after = 0;
    size_t progress_calls = 0;
    size_t last_done = 0, last_total = 0;
    const bool ok = PackCostumeFolderInPlace(
        suits_dir, 6, cancel, &why, &before, &after,
        [&](size_t done, size_t total, const std::string&) {
          ++progress_calls;
          CK(done >= last_done && done <= total);
          last_done = done;
          last_total = total;
        });
    CK(ok && why.empty());
    CK(before > 0 && after > 0 && after < before);
    CK(progress_calls >= 3 && last_done == last_total && last_total == 3);
    CK(!fs::exists(backup_dir));
    CK(!fs::exists(stale_tmp));
    CK(fs::is_regular_file(suits_dir / kZPackName));
    CK(fs::is_regular_file(suits_dir / kZPackIndexName));
    std::string open_why;
    const auto pack = SuitPack::Open(suits_dir, &open_why);
    CK(pack != nullptr && pack->is_zstd_pack() && open_why.empty());
    if (pack) {
      CK(ReadSourceAll(*pack->Find("vks_ch_d_0.tpr")) == s0);
      CK(ReadSourceAll(*pack->Find("vtn_ch_a_0.tpr")) == s1);
      CK(ReadSourceAll(*pack->Find("vhy_cs_a_0.tpr")) == s2);
    }
  }

  // 2. Cancellation during PackCostumeFolderInPlace removes .zpack_tmp and keeps original folder intact.
  {
    const fs::path ud = FreshRoot("inplace_cancel");
    const fs::path suits_dir = ud / "doax2_suits";
    const auto s0 = MakeSyntheticXpr2(2048, 40, 12);
    const auto s1 = MakeSyntheticXpr2(2048, 41, 12);
    WriteBytes(suits_dir / "vks_ch_d_0.tpr", s0);
    WriteBytes(suits_dir / "vtn_ch_a_0.tpr", s1);
    WriteText(suits_dir / "manifest.txt", "doax2-suits 1\n");

    std::atomic<bool> cancel{false};
    std::string why;
    const bool ok = PackCostumeFolderInPlace(
        suits_dir, 6, cancel, &why, nullptr, nullptr,
        [&](size_t, size_t, const std::string&) { cancel.store(true); });
    CK(!ok && why.find("cancel") != std::string::npos);
    CK(!fs::exists(ud / "doax2_suits.zpack_tmp"));
    CK(fs::is_regular_file(suits_dir / "vks_ch_d_0.tpr"));
    CK(!fs::exists(suits_dir / kZPackIndexName));
  }
}

int main() {
  TestPackAndInspectLooseDoa2uAndDoax2();
  TestLockedFolderStagesAndSwapsAtStart();
  TestStaleStagedPackDiscardedIfManifestChanged();
  TestInPlaceBackupRecoveryProgressAndCancel();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
