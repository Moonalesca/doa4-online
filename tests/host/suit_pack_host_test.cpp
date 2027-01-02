// Host test for src/doa4_suit_pack.cpp (the swimsuit import's shared storage: suits.pack + suits.idx). Every file it writes is
// under <temp>/doa4_suit_pack_test/. The expected bytes are always the bytes the test handed in, never the module's own output.
// Last line: "suit_pack: N checks, 0 failures" or "suit_pack: N checks, M failures".

#include "../../src/doa4_suit_pack.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <random>
#include <string>
#include <thread>
#include <vector>

#include "../../src/doa4_gamefiles.h"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace doa4::suits;
namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;

static std::atomic<int> g_checks{0}, g_failures{0};
#define CK(cond)                                                    \
  do {                                                              \
    ++g_checks;                                                     \
    if (!(cond)) {                                                  \
      ++g_failures;                                                 \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);           \
      std::fflush(stdout);                                          \
    }                                                               \
  } while (0)

static Bytes Noise(uint32_t seed, size_t n) {
  std::mt19937 rng(seed);
  Bytes b(n);
  for (uint8_t& x : b) x = uint8_t(rng());
  return b;
}
static Bytes Join(std::initializer_list<Bytes> parts) {
  Bytes out;
  for (const Bytes& p : parts) out.insert(out.end(), p.begin(), p.end());
  return out;
}
static Bytes ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  return Bytes(std::istreambuf_iterator<char>(in), {});
}
static void WriteAll(const fs::path& p, const Bytes& b) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(reinterpret_cast<const char*>(b.data()), std::streamsize(b.size()));
}
static fs::path Fresh(const char* name) {
  const fs::path p = fs::temp_directory_path() / "doa4_suit_pack_test" / name;
  std::error_code ec;
  fs::remove_all(p, ec);
  fs::create_directories(p);
  return p;
}
static bool Same(const doa4::afs::Source* s, const Bytes& want) {
  if (!s || s->size() != want.size()) return false;
  Bytes got(want.size());
  return s->Read(0, got.data(), got.size()) && got == want;
}
using Files = std::vector<std::pair<std::string, Bytes>>;
static uint64_t WritePack(const fs::path& dir, const Files& files, uint32_t part = kPackPart) {
  SuitPackWriter w;
  std::string why;
  CK(w.Create(dir, &why, part));
  for (const auto& [n, b] : files) CK(w.Add(n, b.data(), b.size(), &why));
  CK(w.Close(&why));
  WriteAll(dir / kPackIndexName, w.Index());
  return w.pack_size();
}
static void Sign(Bytes* index) {  // the checksum of a hand-edited index, so that only the edit is wrong
  index->resize(index->size() - 40);
  const std::string sha = doa4::gamefiles::Sha1Hex(index->data(), index->size());
  index->insert(index->end(), sha.begin(), sha.end());
}

static const Bytes A = Noise(1, 4096), B = Noise(2, 4096), C = Noise(3, 4096), D = Noise(4, 4096), T = Noise(5, 100);

static Files Sample() {
  return {{"one.tpr", Join({A, B, C, T})},         // four blocks, the last one short
          {"two.tpr", Join({D, B, C, T})},         // only D is new
          {"three.cat", Join({C, B, A, A, T})},    // nothing new, another order and a repeat
          {"tail.cat", T},                         // shorter than a block
          {"empty.cat", {}}};
}

static void TestRoundTrip() {
  const fs::path dir = Fresh("round_trip");
  const Files files = Sample();
  const uint64_t size = WritePack(dir, files);
  CK(size == 4 * 4096 + 100);  // A, B, C, D and T once each
  CK(fs::file_size(dir / kPackName) == size);
  std::string why;
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack && why.empty());
  if (!pack) return;
  CK(pack->file_count() == files.size());
  CK(!pack->Find("four.tpr") && !pack->Find("one.tp") && !pack->Find(""));
  for (const auto& [n, b] : files) CK(Same(pack->Find(n).get(), b));
  // Every kind of partial read, across the seams between blocks.
  const Bytes& want = files[2].second;
  const auto s = pack->Find("three.cat");
  size_t bad = 0, tried = 0;
  for (size_t at : {size_t(0), size_t(1), size_t(4095), size_t(4096), size_t(8191), size_t(12289), size_t(16384), size_t(16483), want.size()}) {
    for (size_t n : {size_t(0), size_t(1), size_t(2), size_t(4096), size_t(4097), size_t(9000), want.size()}) {
      Bytes got(n, 0xEE);
      const bool fits = at + n <= want.size();
      ++tried;
      const bool read = s->Read(at, got.data(), n);
      if (read != fits || (fits && !std::equal(got.begin(), got.end(), want.begin() + ptrdiff_t(at)))) ++bad;
    }
  }
  CK(tried == 63 && bad == 0);
  uint8_t x = 0;
  CK(!s->Read(want.size() + 1, &x, 0) && !s->Read(~uint64_t(0), &x, 1) && !s->Read(1, &x, ~size_t(0)));
}

// The same files in a pack cut into small parts, at places that are no block's edge: the same bytes, each part of its size.
static void TestParts() {
  const Files files = Sample();
  const fs::path whole = Fresh("parts_whole");
  WritePack(whole, files);
  const Bytes all = ReadAll(whole / kPackName);  // the control: the uncut pack, 16484 bytes
  CK(all.size() == 16484);
  for (uint32_t part : {uint32_t(5000), uint32_t(4096), uint32_t(100), uint32_t(16484), uint32_t(16483)}) {
    const fs::path dir = Fresh("parts");
    WritePack(dir, files, part);
    const size_t count = (all.size() + part - 1) / part;
    Bytes joined;
    size_t sized = 0;
    for (size_t i = 0; i < count; ++i) {
      const Bytes b = ReadAll(dir / (i == 0 ? std::string("suits.pack") : "suits.pack." + std::to_string(i)));
      if (b.size() == (i + 1 < count ? part : all.size() - part * (count - 1))) ++sized;
      joined.insert(joined.end(), b.begin(), b.end());
    }
    CK(sized == count && joined == all);
    CK(!fs::exists(dir / ("suits.pack." + std::to_string(count))));  // no empty part after a full last one
    std::string why;
    const auto pack = SuitPack::Open(dir, &why);
    CK(pack && why.empty());
    if (!pack) continue;
    for (const auto& [n, b] : files) CK(Same(pack->Find(n).get(), b));
    const Bytes& want = files[2].second;
    const auto s = pack->Find("three.cat");
    size_t bad = 0;
    for (size_t at = 0; at < want.size(); at += 97) {
      Bytes got(std::min<size_t>(5001, want.size() - at));
      if (!s->Read(at, got.data(), got.size()) || !std::equal(got.begin(), got.end(), want.begin() + ptrdiff_t(at))) ++bad;
    }
    CK(bad == 0);
  }
  // A part that is missing, short or long is named.
  const fs::path dir = Fresh("parts_damage");
  WritePack(dir, files, 5000);
  std::string why;
  const Bytes second = ReadAll(dir / "suits.pack.2");
  CK(second.size() == 5000);
  Bytes longer = second;
  longer.push_back(0);
  WriteAll(dir / "suits.pack.2", longer);
  CK(!SuitPack::Open(dir, &why) && why == "suits.pack.2 is 5001 bytes, the index says 5000");
  fs::remove(dir / "suits.pack.2");
  CK(!SuitPack::Open(dir, &why) && why == "suits.pack.2 is missing or in use");
  WriteAll(dir / "suits.pack.2", second);
  CK(SuitPack::Open(dir, &why) && why.empty());
}

// A source outlives the pack object it came from: the game keeps the sources only.
static void TestSourceKeepsPack() {
  const fs::path dir = Fresh("keeps");
  const Files files = Sample();
  WritePack(dir, files);
  std::string why;
  std::shared_ptr<const doa4::afs::Source> s;
  {
    const auto pack = SuitPack::Open(dir, &why);
    if (pack) s = pack->Find("two.tpr");
  }
  CK(Same(s.get(), files[1].second));
}

static void TestNoIndexIsLoose() {
  const fs::path dir = Fresh("loose");
  std::string why = "stale";
  CK(!SuitPack::Open(dir, &why) && why.empty());
  WriteAll(dir / kPackName, A);  // a pack with no index: an import that never finished
  why = "stale";
  CK(!SuitPack::Open(dir, &why) && why.empty());
  why = "stale";
  CK(!SuitPack::Open(dir / "nowhere", &why) && why.empty());
}

static void TestDamage() {
  const fs::path dir = Fresh("damage");
  WritePack(dir, Sample());
  const Bytes index = ReadAll(dir / kPackIndexName), pack = ReadAll(dir / kPackName);
  std::string why;
  const auto refused = [&](const Bytes& idx, const char* needle) {
    WriteAll(dir / kPackIndexName, idx);
    why.clear();
    const bool null = !SuitPack::Open(dir, &why);
    if (!null || why.find(needle) == std::string::npos) std::printf("  opened %d, why '%s', wanted '%s'\n", !null, why.c_str(), needle);
    return null && why.find(needle) != std::string::npos;
  };
  // Any one flipped byte, and any shorter length, is refused.
  size_t opened = 0;
  for (size_t i = 0; i < index.size(); ++i) {
    Bytes b = index;
    b[i] ^= 0x10;
    WriteAll(dir / kPackIndexName, b);
    if (SuitPack::Open(dir, &why) || why.empty()) ++opened;
  }
  for (size_t n = 0; n < index.size(); ++n) {
    WriteAll(dir / kPackIndexName, Bytes(index.begin(), index.begin() + ptrdiff_t(n)));
    if (SuitPack::Open(dir, &why) || why.empty()) ++opened;
  }
  CK(index.size() > 100 && opened == 0);
  // A correct checksum over wrong contents: every field that is used as a size or an offset is checked by itself.
  // Layout: magic 8, pack size 8, part size 4, count 4, then "empty.cat" (names are sorted): 2 + 9, size 8, extents 4; then
  // "one.tpr" at 47.
  const auto put = [](Bytes b, size_t at, uint64_t v, size_t n) {
    for (size_t i = 0; i < n; ++i) b[at + i] = uint8_t(v >> (8 * i));
    Sign(&b);
    return b;
  };
  const size_t one = 47, one_size = one + 2 + 7, one_extents = one_size + 8, one_offset = one_extents + 4, one_length = one_offset + 8;
  CK(std::string(index.begin() + ptrdiff_t(one + 2), index.begin() + ptrdiff_t(one + 9)) == "one.tpr");
  CK(refused(put(index, one_offset, pack.size(), 8), "outside the pack"));
  CK(refused(put(index, one_offset, ~uint64_t(0), 8), "outside the pack"));
  CK(refused(put(index, one_length, 0, 4), "outside the pack"));
  CK(refused(put(index, one_length, pack.size() + 1, 4), "outside the pack"));
  CK(refused(put(index, one_size, 1, 8), "size"));
  CK(refused(put(index, one_extents, 0xFFFFFFFF, 4), "ends early"));
  CK(refused(put(index, one, 0xFFFF, 2), "damaged"));
  CK(refused(put(index, 20, 6, 4), "damaged"));   // more files than there are
  CK(refused(put(index, 20, 4, 4), "length"));    // fewer
  CK(refused(put(index, 16, 0, 4), "part size"));
  CK(refused(put(index, 16, 16, 4), "part size"));  // 1,031 parts
  CK(refused(put(index, 16, 17, 4), "suits.pack is 16484 bytes, the index says 17"));  // 970: allowed
  CK(refused(put(index, one, 0, 2), "damaged"));
  CK(refused(put(index, 7, '2', 1), "version"));
  {
    Bytes b = index;  // a name twice: "tail.cat" and "three.cat" are longer than "two.tpr", which is "one.tpr" renamed
    const std::string all(b.begin(), b.end());
    const size_t two = all.find("two.tpr");
    CK(two != std::string::npos);
    std::copy_n("one.tpr", 7, b.begin() + ptrdiff_t(two));
    Sign(&b);
    CK(refused(b, "file name"));
  }
  // The pack itself.
  WriteAll(dir / kPackIndexName, index);
  WriteAll(dir / kPackName, Bytes(pack.begin(), pack.end() - 1));
  CK(!SuitPack::Open(dir, &why) && why.find("the index says") != std::string::npos);
  fs::remove(dir / kPackName);
  CK(!SuitPack::Open(dir, &why) && why.find("missing") != std::string::npos);
  WriteAll(dir / kPackName, pack);
  CK(SuitPack::Open(dir, &why) && why.empty());  // the control: put back, it opens
}

static void TestWriterRefusals() {
  const fs::path dir = Fresh("refusals");
  std::string why;
  SuitPackWriter w;
  CK(!w.Add("a", A.data(), A.size(), &why));  // not created
  CK(!w.Create(dir / "no" / "folder", &why) && !why.empty());
  CK(w.Create(dir, &why));
  CK(w.Add("a", A.data(), A.size(), &why));
  CK(!w.Add("a", B.data(), B.size(), &why));  // the name is taken: nothing is written
  CK(!w.Add("", B.data(), B.size(), &why));
  CK(w.pack_size() == 4096);
  w.InterruptNextAddForTest();
  CK(!w.Add("b", B.data(), B.size(), &why));
  CK(!w.Add("c", C.data(), C.size(), &why));  // after a failed write nothing more is taken
  why.clear();
  CK(!w.Close(&why) && !why.empty());
  CK(fs::file_size(dir / kPackName) == 4096 + 2048);  // what the interrupted write left
  CK(fs::remove(dir / kPackName));                     // and the file is not held open
}

// Many threads adding suits that share most blocks: every file reads back, and no shared block is stored twice.
static void TestManyThreads() {
  const fs::path dir = Fresh("threads");
  constexpr int kThreads = 8, kFiles = 160;
  Files files;
  for (int i = 0; i < kFiles; ++i) {
    Bytes own = Noise(1000 + uint32_t(i), 4096);
    files.push_back({"f" + std::to_string(i), Join({A, own, B, C, D, Noise(2000 + uint32_t(i), 700)})});
  }
  SuitPackWriter w;
  std::string why;
  CK(w.Create(dir, &why));
  std::atomic<int> next{0}, failed{0};
  std::vector<std::thread> pool;
  for (int t = 0; t < kThreads; ++t) {
    pool.emplace_back([&] {
      for (int i; (i = next++) < kFiles;) {
        std::string e;
        if (!w.Add(files[size_t(i)].first, files[size_t(i)].second.data(), files[size_t(i)].second.size(), &e)) ++failed;
      }
    });
  }
  for (std::thread& t : pool) t.join();
  CK(failed == 0);
  CK(w.Close(&why));
  CK(w.pack_size() == uint64_t(4 * 4096 + kFiles * (4096 + 700)));
  WriteAll(dir / kPackIndexName, w.Index());
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack != nullptr);
  if (!pack) return;
  std::atomic<int> wrong{0}, right{0};
  pool.clear();
  for (int t = 0; t < kThreads; ++t) {
    pool.emplace_back([&] {
      for (int i = 0; i < kFiles; ++i) (Same(pack->Find(files[size_t(i)].first).get(), files[size_t(i)].second) ? right : wrong)++;
    });
  }
  for (std::thread& t : pool) t.join();
  CK(wrong == 0 && right == kThreads * kFiles);
}

#if defined(_WIN32)
static uint64_t OnDisk(const fs::path& p) {
  DWORD high = 0;
  const DWORD low = GetCompressedFileSizeW(p.c_str(), &high);
  return (uint64_t(high) << 32) | low;
}
static bool OnNtfs(const fs::path& p) {
  wchar_t name[32] = L"";
  return GetVolumeInformationW((p.root_path()).c_str(), nullptr, 0, nullptr, nullptr, nullptr, name, 32) && std::wstring(name) == L"NTFS";
}
#endif

static Bytes Soft(size_t n) {  // compressible, and no two blocks alike
  Bytes soft(n);
  for (size_t i = 0; i < n; ++i) soft[i] = uint8_t(i % 7 == 0 ? i / 4096 : i % 13);
  return soft;
}

// Every part is compressed, and `stop` ends it between two parts.
static void TestCompressParts() {
  const fs::path dir = Fresh("compress_parts");
  const Bytes soft = Soft(size_t(1) << 20);
  constexpr uint32_t kPart = 128 << 10;
  SuitPackWriter w;
  std::string why;
  CK(w.Create(dir, &why, kPart) && w.Add("soft", soft.data(), soft.size(), &why) && w.Close(&why));
  WriteAll(dir / kPackIndexName, w.Index());
  const uint64_t count = w.part_count();
  CK(count == (w.pack_size() + kPart - 1) / kPart && count >= 4);
  why.clear();
  CK(w.Compress([] { return true; }, &why) == 0 && why.empty());
#if defined(_WIN32)
  if (OnNtfs(dir)) {
    const auto packed = [&] {
      uint64_t n = 0;
      for (uint64_t i = 0; i < count; ++i) n += OnDisk(dir / PackPartName(i)) < fs::file_size(dir / PackPartName(i));
      return n;
    };
    CK(packed() == 0);
    int asked = 0;
    CK(w.Compress([&] { return ++asked > 2; }, &why) == 2 && asked == 3 && packed() == 2);
    CK(w.Compress([] { return false; }, &why) == count && why.empty() && packed() == count);
  }
#endif
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack && Same(pack->Find("soft").get(), soft));
}

static void TestCompress() {
  const fs::path dir = Fresh("compress");
  std::string why;
  CK(!CompressOnDisk(dir / "missing", &why) && !why.empty());
  const Bytes soft = Soft(size_t(4) << 20);
  WritePack(dir, {{"soft", soft}});
  const uint64_t size = fs::file_size(dir / kPackName);
  why.clear();
  const bool done = CompressOnDisk(dir / kPackName, &why);
  CK(done || !why.empty());
#if defined(_WIN32)
  const uint64_t on_disk = OnDisk(dir / kPackName);
  CK(done || !OnNtfs(dir));  // where it must work
  std::printf("compress: %s, %llu bytes on disk for %llu (%s)\n", done ? "done" : "NOT DONE", (unsigned long long)on_disk,
              (unsigned long long)size, why.c_str());
  CK(done ? on_disk < size / 2 : on_disk >= size);
#endif
  CK(fs::file_size(dir / kPackName) == size);
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack && Same(pack->Find("soft").get(), soft));
}

// Helper: build a synthetic Xbox 360 XPR2 buffer with a given header size and texture body.
static Bytes MakeXpr2(uint32_t header_body_size, uint8_t hdr_tag, const Bytes& tex_data) {
  Bytes out(12 + header_body_size + tex_data.size(), 0);
  out[0] = 'X';
  out[1] = 'P';
  out[2] = 'R';
  out[3] = '2';
  out[4] = uint8_t(header_body_size >> 24);
  out[5] = uint8_t(header_body_size >> 16);
  out[6] = uint8_t(header_body_size >> 8);
  out[7] = uint8_t(header_body_size);
  const uint32_t dsz = uint32_t(tex_data.size());
  out[8] = uint8_t(dsz >> 24);
  out[9] = uint8_t(dsz >> 16);
  out[10] = uint8_t(dsz >> 8);
  out[11] = uint8_t(dsz);
  for (size_t i = 0; i < header_body_size; ++i) out[12 + i] = uint8_t((hdr_tag + i) & 0xFF);
  if (!tex_data.empty()) std::memcpy(out.data() + 12 + header_body_size, tex_data.data(), tex_data.size());
  return out;
}

static void TestZPackRoundTripAndXpr2Dedup() {
  const fs::path dir = Fresh("zpack_roundtrip");
  CK(PackGroupKey("aya00-ed.tpr") == "aya");
  CK(PackGroupKey("VKS_ch_d_0.tpr") == "vks");
  CK(PackGroupKey("12.bin") == "_misc");

  // Two XPR2 files with DIFFERENT header sizes (3000 vs 5100) sharing identical 4 KiB texture blocks!
  // Naive offset-0 4 KiB chunking would miss the shared texture blocks; XPR2-aligned chunking catches them all.
  const Bytes shared_tex = Join({Soft(4096 * 16), A, B, C, D});
  const Bytes own0 = Noise(101, 4096 * 4);
  const Bytes own1 = Noise(102, 4096 * 4 + 333);
  const Bytes aya0 = MakeXpr2(3000, 0x11, Join({shared_tex, own0}));
  const Bytes aya1 = MakeXpr2(5100, 0x22, Join({shared_tex, own1}));
  const Bytes aya_cat = Join({Soft(4096 * 6), Noise(555, 777)});
  const Bytes kas0 = MakeXpr2(2048, 0x33, Join({Soft(4096 * 20), C, D}));
  const Bytes empty_file;

  SuitPackZWriter w;
  std::string why;
  CK(w.Create(dir, &why, 9));
  // Group 0: aya
  CK(w.AddToGroup("aya00-ed.tpr", aya0.data(), aya0.size(), &why));
  CK(w.AddToGroup("aya01-ed.tpr", aya1.data(), aya1.size(), &why));
  CK(w.AddToGroup("aya00-whole.cat", aya_cat.data(), aya_cat.size(), &why));
  CK(w.FinishGroup(&why));
  // Group 1: kas + empty
  CK(w.AddToGroup("kas00-ed.tpr", kas0.data(), kas0.size(), &why));
  CK(w.AddToGroup("empty.bin", empty_file.data(), 0, &why));
  CK(w.Close(&why));

  CK(w.group_count() == 2);
  CK(w.file_count() == 5);
  CK(w.compressed_size() < w.raw_input_size() / 4);  // substantial lossless shrinkage

  WriteAll(dir / kZPackIndexName, w.Index());
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack != nullptr && why.empty());
  if (!pack) return;
  CK(pack->is_zstd_pack());
  CK(pack->zstd_group_count() == 2);
  CK(pack->file_count() == 5);
  CK(Same(pack->Find("aya00-ed.tpr").get(), aya0));
  CK(Same(pack->Find("aya01-ed.tpr").get(), aya1));
  CK(Same(pack->Find("aya00-whole.cat").get(), aya_cat));
  CK(Same(pack->Find("kas00-ed.tpr").get(), kas0));
  CK(Same(pack->Find("empty.bin").get(), empty_file));
  CK(pack->Find("missing.tpr") == nullptr);
}

static void TestZPackDamage() {
  const fs::path dir = Fresh("zpack_damage");
  const Bytes a = Join({Soft(4096 * 4), A});
  const Bytes b = Join({Soft(4096 * 4), B});
  SuitPackZWriter w;
  std::string why;
  CK(w.Create(dir, &why, 3));
  CK(w.AddToGroup("a.tpr", a.data(), a.size(), &why));
  CK(w.AddToGroup("b.tpr", b.data(), b.size(), &why));
  CK(w.Close(&why));
  const Bytes idx = w.Index();
  const Bytes zpack = ReadAll(dir / kZPackName);
  WriteAll(dir / kZPackIndexName, idx);
  CK(SuitPack::Open(dir, &why) != nullptr);

  // Corrupt index checksum
  Bytes bad_idx = idx;
  bad_idx[0] ^= 1;
  WriteAll(dir / kZPackIndexName, bad_idx);
  CK(!SuitPack::Open(dir, &why) && why.find("version") != std::string::npos);

  bad_idx = idx;
  bad_idx[10] ^= 1;
  WriteAll(dir / kZPackIndexName, bad_idx);
  CK(!SuitPack::Open(dir, &why) && why.find("checksum") != std::string::npos);

  // Missing suits.zpack
  WriteAll(dir / kZPackIndexName, idx);
  fs::remove(dir / kZPackName);
  CK(!SuitPack::Open(dir, &why) && why.find("missing") != std::string::npos);

  // Corrupted compressed bytes inside suits.zpack -> Open succeeds, Read fails cleanly (zstd frame checksum)
  {
    Bytes bad_zpack = zpack;
    if (!bad_zpack.empty()) bad_zpack[bad_zpack.size() / 2] ^= 0xFF;
    WriteAll(dir / kZPackName, bad_zpack);
    const auto pack = SuitPack::Open(dir, &why);
    CK(pack != nullptr);
    if (pack) {
      auto src = pack->Find("a.tpr");
      CK(src != nullptr);
      Bytes out(a.size());
      CK(!src->Read(0, out.data(), out.size()));
    }
  }

  // Restore valid pack -> works again
  WriteAll(dir / kZPackName, zpack);
  const auto ok_pack = SuitPack::Open(dir, &why);
  CK(ok_pack && Same(ok_pack->Find("a.tpr").get(), a) && Same(ok_pack->Find("b.tpr").get(), b));
}

static void TestZPackManyThreads() {
  const fs::path dir = Fresh("zpack_threads");
  Files files;
  SuitPackZWriter w;
  std::string why;
  CK(w.Create(dir, &why, 3));
  for (int g = 0; g < 6; ++g) {
    for (int f = 0; f < 5; ++f) {
      std::string name = std::string(1, char('a' + g)) + "aa" + std::to_string(f) + ".tpr";
      Bytes data = MakeXpr2(1024 + uint32_t(f * 256), uint8_t(g * 10 + f),
                            Join({Soft(4096 * 8), Noise(uint32_t(g * 100 + f), 4096 * 2)}));
      CK(w.AddToGroup(name, data.data(), data.size(), &why));
      files.push_back({name, std::move(data)});
    }
    CK(w.FinishGroup(&why));
  }
  CK(w.Close(&why));
  WriteAll(dir / kZPackIndexName, w.Index());
  const auto pack = SuitPack::Open(dir, &why);
  CK(pack != nullptr);
  if (!pack) return;
  std::atomic<int> wrong{0}, right{0};
  std::vector<std::thread> pool;
  for (int t = 0; t < 8; ++t) {
    pool.emplace_back([&] {
      for (const auto& [name, want] : files) {
        (Same(pack->Find(name).get(), want) ? right : wrong)++;
      }
    });
  }
  for (std::thread& t : pool) t.join();
  CK(wrong == 0 && right == int(8 * files.size()));
}

static void TestZPackParallelDeterminismAndCancel() {
  const fs::path dir_st = Fresh("zpack_det_st");
  const fs::path dir_mt = Fresh("zpack_det_mt");
  const fs::path dir_cx = Fresh("zpack_det_cx");

  std::vector<std::vector<std::pair<std::string, Bytes>>> groups;
  for (int g = 0; g < 8; ++g) {
    std::vector<std::pair<std::string, Bytes>> grp;
    for (int f = 0; f < 4; ++f) {
      std::string name = std::string(1, char('a' + g)) + "aa" + std::to_string(f) + ".tpr";
      Bytes data = MakeXpr2(1024 + uint32_t(f * 128), uint8_t(g * 17 + f),
                            Join({Soft(4096 * 6), Noise(uint32_t(g * 100 + f), 4096 * 2)}));
      grp.push_back({std::move(name), std::move(data)});
    }
    groups.push_back(std::move(grp));
  }

  std::string why_st, why_mt;
  SuitPackZWriter w_st, w_mt;
  CK(w_st.Create(dir_st, &why_st, 6, 1));
  CK(w_mt.Create(dir_mt, &why_mt, 6, 4));
  for (const auto& grp : groups) {
    for (const auto& [name, data] : grp) {
      CK(w_st.AddToGroup(name, data.data(), data.size(), &why_st));
      CK(w_mt.AddToGroup(name, data.data(), data.size(), &why_mt));
    }
    CK(w_st.FinishGroup(&why_st));
    CK(w_mt.FinishGroup(&why_mt));
  }
  CK(w_st.Close(&why_st));
  CK(w_mt.Close(&why_mt));

  const Bytes idx_st = w_st.Index();
  const Bytes idx_mt = w_mt.Index();
  const Bytes pack_st = ReadAll(dir_st / kZPackName);
  const Bytes pack_mt = ReadAll(dir_mt / kZPackName);
  CK(idx_st == idx_mt);
  CK(pack_st == pack_mt);
  CK(w_st.group_count() == 8 && w_mt.group_count() == 8);
  CK(w_st.compressed_size() == w_mt.compressed_size());

  WriteAll(dir_mt / kZPackIndexName, idx_mt);
  const auto pack = SuitPack::Open(dir_mt, &why_mt);
  CK(pack != nullptr && pack->is_zstd_pack());
  if (pack) {
    for (const auto& grp : groups) {
      for (const auto& [name, data] : grp) {
        CK(Same(pack->Find(name).get(), data));
      }
    }
  }

  // Cancellation during batched parallel compression stops cleanly and releases file handles.
  std::atomic<bool> cancel{false};
  SuitPackZWriter w_cx;
  std::string why_cx;
  CK(w_cx.Create(dir_cx, &why_cx, 6, 4, &cancel));
  for (size_t g = 0; g < 3; ++g) {
    for (const auto& [name, data] : groups[g]) {
      CK(w_cx.AddToGroup(name, data.data(), data.size(), &why_cx));
    }
    CK(w_cx.FinishGroup(&why_cx));
  }
  cancel.store(true);
  CK(!w_cx.Close(&why_cx));
  CK(why_cx.find("cancel") != std::string::npos);
  std::error_code rm_ec;
  fs::remove_all(dir_cx, rm_ec);
  CK(!rm_ec);
}

int main() {
  TestRoundTrip();
  TestParts();
  TestSourceKeepsPack();
  TestNoIndexIsLoose();
  TestDamage();
  TestWriterRefusals();
  TestManyThreads();
  TestCompress();
  TestCompressParts();
  TestZPackRoundTripAndXpr2Dedup();
  TestZPackDamage();
  TestZPackManyThreads();
  TestZPackParallelDeterminismAndCancel();
  const int checks = g_checks.load();
  const int failures = g_failures.load();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return g_failures ? 1 : 0;
}
