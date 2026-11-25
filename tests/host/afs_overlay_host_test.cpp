// Host test for src/doa4_afs_overlay.cpp. Built and run by run_afs_overlay_test.bat.
// Optional real-archive check: DOA4_AFS_REAL=<config file> with lines
//   original <path>   golden <path>   replace <entry> <path>
// (golden = the stage-0 archive rebuild script's output (Python, not in this repository) for the same replacements).

#include "../../src/doa4_afs_overlay.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif

static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::afs;
namespace fs = std::filesystem;

static void Put32(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  for (int i = 0; i < 4; ++i) b[at + i] = uint8_t(v >> (8 * i));
}
static uint32_t Get32(const std::vector<uint8_t>& b, size_t at) {
  return uint32_t(b[at]) | uint32_t(b[at + 1]) << 8 | uint32_t(b[at + 2]) << 16 |
         uint32_t(b[at + 3]) << 24;
}
static std::vector<uint8_t> Bytes(int seed, size_t size) {
  std::vector<uint8_t> e(size);
  for (size_t i = 0; i < size; ++i) e[i] = uint8_t(seed * 37 + i * 11 + (i >> 8));
  return e;
}

// Three entries of 100, 3000 and 10 bytes, laid out as the game's archives are. The offsets are
// written out by hand (0x800, 0x1000, 0x2000; name table at 0x2800; end 0x3000), not computed
// with the rule under test.
static std::vector<uint8_t> ThreeEntryArchive() {
  std::vector<uint8_t> a(0x3000, 0);
  std::memcpy(a.data(), "AFS\0", 4);
  Put32(a, 4, 3);
  Put32(a, 8, 0x800);
  Put32(a, 12, 100);
  Put32(a, 16, 0x1000);
  Put32(a, 20, 3000);
  Put32(a, 24, 0x2000);
  Put32(a, 28, 10);
  Put32(a, 32, 0x2800);
  Put32(a, 36, 144);
  const auto put = [&](size_t at, const std::vector<uint8_t>& e) {
    std::memcpy(&a[at], e.data(), e.size());
  };
  put(0x800, Bytes(0, 100));
  put(0x1000, Bytes(1, 3000));
  put(0x2000, Bytes(2, 10));
  for (int i = 0; i < 3; ++i) {
    const std::string name = "e" + std::to_string(i) + ".bin";
    std::memcpy(&a[0x2800 + 48 * size_t(i)], name.data(), name.size());
  }
  // Name record i's last u32 = TOC word i: the count, entry 0's offset, entry 0's size.
  Put32(a, 0x2800 + 44, 3);
  Put32(a, 0x2800 + 48 + 44, 0x800);
  Put32(a, 0x2800 + 96 + 44, 100);
  return a;
}

static std::shared_ptr<const Source> Mem(std::vector<uint8_t> bytes) {
  return std::make_shared<MemorySource>(std::move(bytes));
}

static std::vector<uint8_t> ReadAll(const Overlay& o) {
  std::vector<uint8_t> out(size_t(o.size()));
  CHECK(o.Read(0, out.data(), out.size()));
  return out;
}

static void TestIdentity() {
  const std::vector<uint8_t> a = ThreeEntryArchive();
  std::string error;
  const auto o = Overlay::Build(Mem(a), {}, &error);
  CHECK(o != nullptr);
  if (!o) return;
  CHECK(o->size() == 0x3000);
  CHECK(o->original_size() == 0x3000);
  CHECK(ReadAll(*o) == a);
}

static void TestReplaceGrows() {
  const std::vector<uint8_t> a = ThreeEntryArchive();
  const std::vector<uint8_t> big = Bytes(9, 5000);
  std::string error;
  const auto o = Overlay::Build(Mem(a), {{1, Mem(big)}}, &error);
  CHECK(o != nullptr);
  if (!o) return;
  // e0 0x800/100, e1 0x1000/5000, e2 align(0x1000 + 5000) = 0x2800/10,
  // names align(0x280A) = 0x3000 (144 bytes), end align(0x3090) = 0x3800.
  CHECK(o->size() == 0x3800);
  const std::vector<uint8_t> b = ReadAll(*o);
  CHECK(std::memcmp(b.data(), "AFS\0", 4) == 0);
  CHECK(Get32(b, 4) == 3);
  CHECK(Get32(b, 8) == 0x800 && Get32(b, 12) == 100);
  CHECK(Get32(b, 16) == 0x1000 && Get32(b, 20) == 5000);
  CHECK(Get32(b, 24) == 0x2800 && Get32(b, 28) == 10);
  CHECK(Get32(b, 32) == 0x3000 && Get32(b, 36) == 144);
  CHECK(std::memcmp(&b[0x800], Bytes(0, 100).data(), 100) == 0);
  CHECK(std::memcmp(&b[0x1000], big.data(), big.size()) == 0);
  bool pad_zero = true;
  for (size_t i = 0x1000 + 5000; i < 0x2800; ++i) pad_zero = pad_zero && b[i] == 0;
  CHECK(pad_zero);
  CHECK(std::memcmp(&b[0x2800], Bytes(2, 10).data(), 10) == 0);
  CHECK(std::memcmp(&b[0x3000], "e0.bin", 6) == 0);
  CHECK(std::memcmp(&b[0x3030], "e1.bin", 6) == 0);
  CHECK(Get32(b, 0x3000 + 44) == 3);
  CHECK(Get32(b, 0x3000 + 48 + 44) == 0x800);
  CHECK(Get32(b, 0x3000 + 96 + 44) == 100);
  bool tail_zero = true;
  for (size_t i = 0x3090; i < 0x3800; ++i) tail_zero = tail_zero && b[i] == 0;
  CHECK(tail_zero);
  CHECK(o->entry_offset(2) == 0x2800 && o->entry_size(1) == 5000);
  CHECK(o->ReplacedEntryAt(0x1000) == 1);
  CHECK(o->ReplacedEntryAt(0x1000 + 4999) == 1);
  CHECK(o->ReplacedEntryAt(0x800) == -1);
  CHECK(o->ReplacedEntryAt(0x2800) == -1);
}

static void TestReplaceEntry0() {
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {{0, Mem(Bytes(7, 3000))}}, nullptr);
  CHECK(o != nullptr);
  if (!o) return;
  // e0 stays at 0x800 (3000 bytes), e1 align(0x13B8) = 0x1800, e2 align(0x23B8) = 0x2800,
  // names 0x3000, end 0x3800; name record 2 holds entry 0's new size.
  const std::vector<uint8_t> b = ReadAll(*o);
  CHECK(Get32(b, 8) == 0x800 && Get32(b, 12) == 3000);
  CHECK(Get32(b, 16) == 0x1800 && Get32(b, 24) == 0x2800 && Get32(b, 32) == 0x3000);
  CHECK(Get32(b, 0x3000 + 96 + 44) == 3000);
  CHECK(o->size() == 0x3800);
}

static void TestReadSlices() {
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {{1, Mem(Bytes(9, 5000))}}, nullptr);
  CHECK(o != nullptr);
  if (!o) return;
  const std::vector<uint8_t> all = ReadAll(*o);
  std::mt19937 rng(1234);
  bool all_equal = true;
  for (int k = 0; k < 500; ++k) {
    const size_t off = rng() % all.size();
    const size_t n = rng() % (all.size() - off + 1);
    std::vector<uint8_t> part(n);
    all_equal = all_equal && o->Read(off, part.data(), n) &&
                std::memcmp(part.data(), all.data() + off, n) == 0;
  }
  CHECK(all_equal);
  uint8_t two[2];
  CHECK(!o->Read(o->size() - 1, two, 2));
  CHECK(o->Read(o->size(), two, 0));
}

static void ExpectBuildError(std::vector<uint8_t> archive, std::vector<Replacement> repl,
                             const std::string& want) {
  std::string error;
  const auto o = Overlay::Build(Mem(std::move(archive)), std::move(repl), &error);
  const bool ok = !o && error.find(want) != std::string::npos;
  if (!ok) std::printf("  want an error containing '%s', got '%s'\n", want.c_str(), error.c_str());
  CHECK(ok);
}

static void TestRejects() {
  std::vector<uint8_t> a = ThreeEntryArchive();
  a[0] = 'X';
  ExpectBuildError(a, {}, "not an AFS archive");
  a = ThreeEntryArchive();
  Put32(a, 4, 0);
  ExpectBuildError(a, {}, "bad entry count");
  a = ThreeEntryArchive();
  Put32(a, 28, 0x10000);
  ExpectBuildError(a, {}, "entry 2 runs past the end");
  a = ThreeEntryArchive();
  Put32(a, 36, 100);
  ExpectBuildError(a, {}, "name table is not 48 bytes per entry");
  ExpectBuildError(ThreeEntryArchive(), {{3, Mem(Bytes(1, 10))}}, "replacement for entry 3 of 3");
  ExpectBuildError(ThreeEntryArchive(), {{1, Mem(Bytes(1, 10))}, {1, Mem(Bytes(2, 10))}},
                   "entry 1 replaced twice");
  ExpectBuildError(ThreeEntryArchive(), {{1, Mem({})}}, "replacement for entry 1 is empty");
}

static fs::path WriteTemp(const std::string& name, const std::vector<uint8_t>& bytes) {
  const fs::path p = fs::temp_directory_path() / name;
  std::ofstream(p, std::ios::binary)
      .write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
  return p;
}

// Temp file names carry this run's process id, so two runs at once never share a file.
#if defined(_WIN32)
static std::string RunTag() { return "doa4_afs_test_" + std::to_string(GetCurrentProcessId()) + "_"; }
#else
static std::string RunTag() { return "doa4_afs_test_" + std::to_string(getpid()) + "_"; }
#endif

// Deletes its file when it goes out of scope. Declared before the sources that hold the file open,
// so those close first: FileSource shares for read only, by design, and a delete fails while one
// is open.
struct TempFile {
  fs::path path;
  ~TempFile() {
    std::error_code ec;
    fs::remove(path, ec);
    CHECK(!ec);
  }
};

static void TestConcurrentReads() {
  const fs::path arch = WriteTemp(RunTag() + "archive.afs", ThreeEntryArchive());
  const TempFile arch_cleanup{arch};
  const fs::path repl = WriteTemp(RunTag() + "entry.bin", Bytes(9, 5000));
  const TempFile repl_cleanup{repl};
  auto original = FileSource::Open(arch);
  auto data = FileSource::Open(repl);
  CHECK(original && data);
  if (!original || !data) return;
  CHECK(original->size() == 0x3000);
  const auto o = Overlay::Build(original, {{1, data}}, nullptr);
  const auto ref = Overlay::Build(Mem(ThreeEntryArchive()), {{1, Mem(Bytes(9, 5000))}}, nullptr);
  CHECK(o && ref);
  if (!o || !ref) return;
  const std::vector<uint8_t> all = ReadAll(*ref);
  std::vector<int> bad(8, 0);
  std::vector<std::thread> threads;
  for (int t = 0; t < 8; ++t) {
    threads.emplace_back([&, t] {
      std::mt19937 rng(77 + t);
      for (int k = 0; k < 500; ++k) {
        const size_t off = rng() % all.size();
        const size_t n = 1 + rng() % std::min<size_t>(3000, all.size() - off);
        std::vector<uint8_t> part(n);
        if (!o->Read(off, part.data(), n) || std::memcmp(part.data(), all.data() + off, n) != 0) {
          ++bad[size_t(t)];
        }
      }
    });
  }
  for (auto& th : threads) th.join();
  int total = 0;
  for (int b : bad) total += b;
  CHECK(total == 0);
  CHECK(FileSource::Open(fs::temp_directory_path() / (RunTag() + "missing.afs")) == nullptr);
}

// ---- Edge checks, added after the mutation probe: each one kills a named mutant that the checks
// above let through (the probe's survivors f1 f2 g1 g2 i k2 m2 r w x y1 y2 z, plus the keep-alive
// mutants v1 v2). Every limit is pinned on both sides.

// A source of zeros that takes no memory, for sizes near the 4 GiB limit of the 32-bit TOC.
class ZeroSource final : public Source {
 public:
  explicit ZeroSource(uint64_t size) : size_(size) {}
  uint64_t size() const override { return size_; }
  bool Read(uint64_t offset, void* dst, size_t n) const override {
    if (offset > size_ || n > size_ - offset) return false;
    if (n) std::memset(dst, 0, n);
    return true;
  }

 private:
  uint64_t size_;
};

// A memory source that counts how many are alive.
class CountedSource final : public Source {
 public:
  CountedSource(std::vector<uint8_t> bytes, int* alive) : inner_(std::move(bytes)), alive_(alive) {
    ++*alive_;
  }
  ~CountedSource() override { --*alive_; }
  uint64_t size() const override { return inner_.size(); }
  bool Read(uint64_t offset, void* dst, size_t n) const override {
    return inner_.Read(offset, dst, n);
  }

 private:
  MemorySource inner_;
  int* alive_;
};

// The Source contract: Read fills all n bytes or returns false; a read may end exactly at the end
// but not pass it, whatever the offset. `want` holds the source's bytes (at least 16).
static void CheckSourceContract(const Source& s, const std::vector<uint8_t>& want) {
  const uint64_t size = want.size();
  uint8_t buf[16];
  CHECK(s.size() == size);
  CHECK(s.Read(size - 2, buf, 2) && buf[0] == want[size - 2] && buf[1] == want[size - 1]);
  CHECK(!s.Read(size - 1, buf, 2));
  CHECK(s.Read(size, buf, 0));
  CHECK(!s.Read(size + 1, buf, 0));
  CHECK(!s.Read(~uint64_t(0), buf, 1));
  CHECK(s.Read(0, buf, 16) && std::memcmp(buf, want.data(), 16) == 0);
}

static void TestEdges() {
  const std::vector<uint8_t> base = ThreeEntryArchive();
  std::string error;

  // An entry that is an exact multiple of 2048 bytes gets no padding (the real .tpr is 2688
  // sectors). e0 0x800/100, e1 align(0x864) = 0x1000/2048, e2 align(0x1800) = 0x1800/10,
  // names align(0x180A) = 0x2000, end align(0x2090) = 0x2800.
  {
    const auto o = Overlay::Build(Mem(base), {{1, Mem(Bytes(3, 2048))}}, &error);
    CHECK(o != nullptr);
    if (o) {
      CHECK(o->entry_offset(2) == 0x1800 && o->size() == 0x2800);
      const std::vector<uint8_t> b = ReadAll(*o);
      CHECK(Get32(b, 24) == 0x1800 && Get32(b, 32) == 0x2000);
      CHECK(std::memcmp(&b[0x1800], Bytes(2, 10).data(), 10) == 0);
      CHECK(std::memcmp(&b[0x2000], "e0.bin", 6) == 0);
    }
  }

  // The last entry can be replaced: e2 0x2000/3000, names align(0x2BB8) = 0x3000, end 0x3800.
  {
    const std::vector<uint8_t> last = Bytes(4, 3000);
    const auto o = Overlay::Build(Mem(base), {{2, Mem(last)}}, &error);
    CHECK(o != nullptr);
    if (o) {
      const std::vector<uint8_t> b = ReadAll(*o);
      CHECK(o->size() == 0x3800);
      CHECK(Get32(b, 24) == 0x2000 && Get32(b, 28) == 3000 && Get32(b, 32) == 0x3000);
      CHECK(std::memcmp(&b[0x2000], last.data(), last.size()) == 0);
      CHECK(o->ReplacedEntryAt(0x2000) == 2 && o->ReplacedEntryAt(0x3000) == -1);
      CHECK(std::memcmp(&b[0x3000 + 96], "e2.bin", 6) == 0);
    }
  }

  // Bytes the rewrite does not own are kept: the gap between the TOC and entry 0, and the parts of
  // a name record other than its last word.
  {
    std::vector<uint8_t> a = base;
    a[40] = 0xAB;
    a[0x7FF] = 0xCD;
    a[0x2800 + 48 + 33] = 0x5A;
    const auto same = Overlay::Build(Mem(a), {}, &error);
    CHECK(same != nullptr && ReadAll(*same) == a);
    const auto grown = Overlay::Build(Mem(a), {{1, Mem(Bytes(9, 5000))}}, &error);
    CHECK(grown != nullptr);
    if (grown) {
      const std::vector<uint8_t> b = ReadAll(*grown);
      CHECK(b[40] == 0xAB && b[0x7FF] == 0xCD && b[0x3000 + 48 + 33] == 0x5A);
    }
  }

  // Entry 0 may start right at the end of the TOC (8 + 8 * 3 + 8 = 40) but not before it.
  {
    std::vector<uint8_t> a = base;
    Put32(a, 8, 39);
    ExpectBuildError(a, {}, "entry 0 overlaps the TOC");
    Put32(a, 8, 40);
    const auto o = Overlay::Build(Mem(a), {}, &error);
    CHECK(o != nullptr);
    if (o) {
      // e0 40/100, e1 align(140) = 0x800/3000, e2 align(0x13B8) = 0x1800/10, names 0x2000, end 0x2800.
      CHECK(o->entry_offset(0) == 40 && o->entry_offset(1) == 0x800 && o->entry_offset(2) == 0x1800);
      CHECK(o->size() == 0x2800);
      const std::vector<uint8_t> b = ReadAll(*o);
      CHECK(Get32(b, 8) == 40 && Get32(b, 16) == 0x800 && Get32(b, 24) == 0x1800);
      CHECK(std::memcmp(&b[0x800], Bytes(1, 3000).data(), 3000) == 0);
    }
  }

  // The entry-count limit is 65536: 65537 is refused, 65536 is served. The big archive has zero-size
  // entries (all at `first`) and a 48-bytes-per-entry name table right after.
  {
    std::vector<uint8_t> a = base;
    Put32(a, 4, 0x10001);
    ExpectBuildError(a, {}, "bad entry count 65537");
    const uint32_t n = 0x10000;
    const uint32_t first = 0x80800;  // align(8 + 8 * n + 8)
    const uint32_t names_size = 48 * n;
    std::vector<uint8_t> big(size_t(first) + names_size, 0);
    std::memcpy(big.data(), "AFS\0", 4);
    Put32(big, 4, n);
    for (uint32_t i = 0; i < n; ++i) Put32(big, 8 + 8 * size_t(i), first);
    Put32(big, 8 + 8 * size_t(n), first);
    Put32(big, 12 + 8 * size_t(n), names_size);
    const auto o = Overlay::Build(Mem(std::move(big)), {}, &error);
    CHECK(o != nullptr);
    if (o) CHECK(o->size() == first + uint64_t(names_size) && o->entry_offset(n - 1) == first);
  }

  // The name table must be exactly 48 bytes per entry: a long one is refused as well as a short one.
  {
    std::vector<uint8_t> a = base;
    Put32(a, 36, 192);
    ExpectBuildError(a, {}, "name table is not 48 bytes per entry");
  }

  // A name table that ends exactly at the end of the file is fine.
  {
    std::vector<uint8_t> a = base;
    a.resize(0x2890);
    const auto o = Overlay::Build(Mem(a), {}, &error);
    CHECK(o != nullptr);
    if (o) {
      CHECK(o->original_size() == 0x2890 && o->size() == 0x3000);
      CHECK(ReadAll(*o) == base);
    }
  }

  // Entry size limit (Task 4; fix round 1, ruling C30). ptinfo mode 0 counts an entry in 2048-byte
  // sectors rounded up and refuses a count above 16 bits (E2122501, generated .63.cpp:23458-23490, 23515-23518):
  // the last size it takes is 65535 * 2048 = 134,215,680 bytes. Before Task 4 this block pinned a
  // 4 GiB limit per source and per archive; a 4 GiB source is now refused by the entry limit and the
  // served archive may pass 4 GiB (TestAppendOver4GiB). The edges are literals from the game's code,
  // not from kEntryLimit. Two replacements of 134,215,680 bytes are served:
  // e0 0x800/0x7FFF800, e1 0x8000000, e2 0xFFFF800, names 0x10000000, end 0x10000800
  // (np_runs/cl/t4/layout_numbers.txt, "I1: two replaced").
  {
    ExpectBuildError(base, {{1, std::make_shared<ZeroSource>(0x100000000ull)}},
                     "replacement for entry 1 is over 134215680 bytes");
    ExpectBuildError(base, {{1, std::make_shared<ZeroSource>(134215681ull)}},
                     "replacement for entry 1 is over 134215680 bytes");
    const auto z = [&] { return std::make_shared<ZeroSource>(134215680ull); };
    const auto o = Overlay::Build(Mem(base), {{0, z()}, {1, z()}}, &error);
    CHECK(o != nullptr);
    if (o) {
      CHECK(o->entry_offset(1) == 0x8000000 && o->entry_offset(2) == 0xFFFF800);
      CHECK(o->entry_size(0) == 0x7FFF800 && o->entry_size(1) == 0x7FFF800);
      CHECK(o->size() == 0x10000800ull);
      uint8_t e2[10], name[6];
      CHECK(o->Read(0xFFFF800, e2, 10) && std::memcmp(e2, Bytes(2, 10).data(), 10) == 0);
      CHECK(o->Read(0x10000000, name, 6) && std::memcmp(name, "e0.bin", 6) == 0);
    }
  }

  // The overlay keeps its sources alive once the caller lets go, and lets them go with itself.
  {
    int alive = 0;
    auto o = Overlay::Build(std::make_shared<CountedSource>(base, &alive),
                            {{1, std::make_shared<CountedSource>(Bytes(9, 5000), &alive)}}, &error);
    CHECK(o != nullptr && alive == 2);
    if (o) {
      const std::vector<uint8_t> b = ReadAll(*o);
      CHECK(std::memcmp(&b[0x1000], Bytes(9, 5000).data(), 5000) == 0);
      o.reset();
      CHECK(alive == 0);
    }
  }
}

// ---- Appended entries (costume library Task 4). Every expected offset comes from the brief's
// rules worked out by np_runs/cl/t4/layout_numbers.py (output layout_numbers.txt), not from the
// code under test. Each check's comment names the wrong version it excludes.

static void ExpectAppendError(std::vector<Replacement> repl, std::vector<Appended> app,
                              const std::vector<std::string>& want) {
  std::string error;
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), std::move(repl), std::move(app), &error);
  bool ok = !o;
  for (const std::string& w : want) ok = ok && error.find(w) != std::string::npos;
  if (!ok) std::printf("  want an error with every given part, got '%s'\n", error.c_str());
  CHECK(ok);
}

static std::string NameField(const uint8_t* p) {  // the 32-byte name, up to its first NUL
  size_t n = 0;
  while (n < 32 && p[n]) ++n;
  return std::string(reinterpret_cast<const char*>(p), n);
}

static bool AllEqual(const uint8_t* p, size_t n, uint8_t v) {
  for (size_t i = 0; i < n; ++i) {
    if (p[i] != v) return false;
  }
  return true;
}

// The limits, as literals from their definition (ptinfo mode 0: a sector count of at most 65535, so the first refused
// size is 65535 * 2048 + 1, ruling C30; ReadToc's 1-65536), not from the constants under test.
static void TestAppendConstants() {
  CHECK(kEntryLimit == 134215681ull);
  CHECK(kCountLimit == 65536u);
}

// Nothing appended: byte for byte the three-argument build, with and without a replacement. Excludes an appended
// path that changes the layout (moves entry 0, grows the TOC) when the list is empty.
static void TestAppendNone() {
  const std::vector<uint8_t> a = ThreeEntryArchive();
  std::string error;
  const auto none = Overlay::Build(Mem(a), {}, {}, &error);
  const auto old = Overlay::Build(Mem(a), {}, &error);
  CHECK(none && old);
  if (none && old) {
    CHECK(ReadAll(*none) == ReadAll(*old) && ReadAll(*none) == a);
    CHECK(none->entry_count() == 3);
  }
  const auto none_r = Overlay::Build(Mem(a), {{1, Mem(Bytes(9, 5000))}}, {}, &error);
  const auto old_r = Overlay::Build(Mem(a), {{1, Mem(Bytes(9, 5000))}}, &error);
  CHECK(none_r && old_r);
  if (none_r && old_r) CHECK(ReadAll(*none_r) == ReadAll(*old_r) && none_r->size() == 0x3800);
}

// Three appends (5000 bytes, the null placeholder, 2048 bytes) to the three-entry archive. The TOC (6 entries, ends at
// 0x40) still ends before entry 0, so entry 0 stays at 0x800; e3 0x2800/5000, e4 0x4000/16, e5 0x4800/2048, names
// 0x5000/288, end 0x5800.
static void TestAppendThree() {
  const std::vector<uint8_t> a = ThreeEntryArchive();
  const std::vector<uint8_t> x = Bytes(20, 5000), y = Bytes(21, 2048);
  std::string error;
  const auto o = Overlay::Build(Mem(a), {}, {{Mem(x)}, {nullptr}, {Mem(y)}}, &error);
  CHECK(o != nullptr);
  if (!o) {
    std::printf("  build: %s\n", error.c_str());
    return;
  }
  CHECK(o->entry_count() == 6);  // excludes an entry_count that reports the original's count
  CHECK(o->size() == 0x5800);
  const std::vector<uint8_t> b = ReadAll(*o);
  CHECK(b.size() == 0x5800);
  if (b.size() != 0x5800) return;
  // The count word and the TOC: excludes a count word left at 3 and appended entries missing from the TOC.
  CHECK(Get32(b, 4) == 6);
  const uint32_t want[6][2] = {{0x800, 100}, {0x1000, 3000}, {0x2000, 10},
                               {0x2800, 5000}, {0x4000, 16}, {0x4800, 2048}};
  for (int i = 0; i < 6; ++i) {
    CHECK(Get32(b, 8 + 8 * size_t(i)) == want[i][0] && Get32(b, 12 + 8 * size_t(i)) == want[i][1]);
    CHECK(o->entry_offset(uint32_t(i)) == want[i][0] && o->entry_size(uint32_t(i)) == want[i][1]);
  }
  CHECK(Get32(b, 8 + 48) == 0x5000 && Get32(b, 12 + 48) == 288);  // the name table's TOC words
  // The retail entries read back unchanged, the appended ones read back their bytes; the null one is 16 x 0x77 (not
  // zero bytes, not an empty entry, not 2048 bytes: e5 starts at 0x4800, not 0x5000).
  CHECK(std::memcmp(&b[0x800], Bytes(0, 100).data(), 100) == 0);
  CHECK(std::memcmp(&b[0x1000], Bytes(1, 3000).data(), 3000) == 0);
  CHECK(std::memcmp(&b[0x2000], Bytes(2, 10).data(), 10) == 0);
  CHECK(std::memcmp(&b[0x2800], x.data(), x.size()) == 0);
  CHECK(AllEqual(&b[0x4000], 16, 0x77));
  CHECK(std::memcmp(&b[0x4800], y.data(), y.size()) == 0);
  // Padding is zero: after the last retail entry, after the placeholder, after the name table.
  CHECK(AllEqual(&b[0x200A], 0x2800 - 0x200A, 0));
  CHECK(AllEqual(&b[0x4010], 0x4800 - 0x4010, 0));
  CHECK(AllEqual(&b[0x5120], 0x5800 - 0x5120, 0));
  // The name table after the last entry: the retail records' names kept, the appended ones c250_<entry number>, each
  // record's last word = TOC word i (count 6, then e0's offset and size, e1's offset and size, e2's offset). Excludes
  // the old table left at its old place, last words from the original TOC, and names numbered from 0.
  const size_t names = 0x5000;
  CHECK(NameField(&b[names]) == "e0.bin" && NameField(&b[names + 48]) == "e1.bin" &&
        NameField(&b[names + 96]) == "e2.bin");
  CHECK(NameField(&b[names + 144]) == "c250_00003");
  CHECK(NameField(&b[names + 192]) == "c250_00004");
  CHECK(NameField(&b[names + 240]) == "c250_00005");
  for (int i = 3; i < 6; ++i) CHECK(AllEqual(&b[names + 48 * size_t(i) + 10], 34, 0));
  const uint32_t last[6] = {6, 0x800, 100, 0x1000, 3000, 0x2000};
  for (int i = 0; i < 6; ++i) CHECK(Get32(b, names + 48 * size_t(i) + 44) == last[i]);
  // ReadToc of the served bytes accepts it, with the grown count.
  MemorySource served(b);
  std::string toc_error;
  const std::optional<Toc> toc = ReadToc(served, &toc_error);
  CHECK(toc.has_value());
  if (toc) CHECK(toc->count == 6 && toc->offsets[5] == 0x4800 && toc->names_offset == 0x5000);
  // An appended entry is not a replaced one (the first-read log stays for replacements).
  CHECK(o->ReplacedEntryAt(0x2800) == -1 && o->ReplacedEntryAt(0x4000) == -1);
  // A replacement and appends together: e1 replaced (5000 bytes) moves e2 to 0x2800 and the appended ones on.
  const auto both = Overlay::Build(Mem(a), {{1, Mem(Bytes(9, 5000))}}, {{Mem(x)}}, &error);
  CHECK(both != nullptr);
  if (both) {
    CHECK(both->entry_count() == 4 && both->entry_offset(2) == 0x2800 && both->entry_offset(3) == 0x3000);
    std::vector<uint8_t> e3(5000);
    CHECK(both->Read(0x3000, e3.data(), e3.size()) && e3 == x);
    CHECK(both->ReplacedEntryAt(0x1000) == 1);
  }
}

// Entry 0 well after the TOC (0x1000, the three-entry archive shifted by 0x800, gap bytes nonzero): three appends keep
// entry 0 at 0x1000 and the gap bytes past the longer TOC (ends 0x40). Excludes "with appends, entry 0 always goes to
// the TOC's end rounded up" (0x800 here), which every archive with entry 0 at 0x800 cannot tell apart (probe row O11).
// e0 0x1000, e1 0x1800, e2 0x2800, e3 0x3000/5000, e4 0x4800/16, e5 0x5000/2048, names 0x5800/288, end 0x6000.
static void TestAppendKeepsEntry0() {
  std::vector<uint8_t> a = ThreeEntryArchive();
  a.insert(a.begin() + 0x800, 0x800, uint8_t(0));
  Put32(a, 8, 0x1000);
  Put32(a, 16, 0x1800);
  Put32(a, 24, 0x2800);
  Put32(a, 32, 0x3000);
  Put32(a, 0x3000 + 48 + 44, 0x1000);  // name record 1's last word = entry 0's offset
  a[0x900] = 0xA5;                     // a gap byte past the grown TOC
  std::string error;
  const auto same = Overlay::Build(Mem(a), {}, &error);
  CHECK(same != nullptr && ReadAll(*same) == a);  // the shifted fixture is a well-formed archive
  const auto o = Overlay::Build(Mem(a), {}, {{Mem(Bytes(20, 5000))}, {nullptr}, {Mem(Bytes(21, 2048))}}, &error);
  CHECK(o != nullptr);
  if (!o) return;
  CHECK(o->entry_offset(0) == 0x1000 && o->entry_offset(3) == 0x3000 && o->entry_offset(5) == 0x5000);
  CHECK(o->size() == 0x6000);
  const std::vector<uint8_t> b = ReadAll(*o);
  if (b.size() != 0x6000) return;
  CHECK(Get32(b, 8) == 0x1000 && Get32(b, 8 + 48) == 0x5800);
  CHECK(std::memcmp(&b[0x1000], Bytes(0, 100).data(), 100) == 0);
  CHECK(b[0x900] == 0xA5);
  CHECK(AllEqual(&b[0x4800], 16, 0x77));
  CHECK(NameField(&b[0x5800 + 48 * 5]) == "c250_00005");
}

// The TOC outgrows entry 0's offset. 300 appends: 303 entries, TOC ends at 0x988 > 0x800, entry 0 moves to 0x1000;
// e1 0x1800, e2 0x2800, e3 0x3000 ... e302 0x98800, names 0x99000/14544, end 0x9D000.
// The edges: 251 appends end the TOC exactly at 0x800 (entry 0 stays), 252 end it at 0x808 (moves to 0x1000), 507 end
// it exactly at 0x1000 (moves to 0x1000, the TOC's end rounded up: excludes a rule that skips to the next sector when
// the end is already a multiple of 2048). "Keeps only when the TOC ends strictly before entry 0" gives the same 0x800
// at 251 (the end is a multiple of 2048); TestEdges' entry 0 at offset 40 (the TOC's end, not a multiple of 2048) is
// the check that tells it apart (mutation probe row O1).
static void TestAppendMovesEntry0() {
  const auto nulls = [](size_t k) { return std::vector<Appended>(k, Appended{nullptr}); };
  std::string error;
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {}, nulls(300), &error);
  CHECK(o != nullptr);
  if (o) {
    CHECK(o->entry_count() == 303);
    CHECK(o->entry_offset(0) == 0x1000 && o->entry_offset(1) == 0x1800 && o->entry_offset(2) == 0x2800);
    CHECK(o->entry_offset(3) == 0x3000 && o->entry_offset(302) == 0x98800);
    CHECK(o->size() == 0x9D000);
    const std::vector<uint8_t> b = ReadAll(*o);
    if (b.size() == 0x9D000) {
      CHECK(Get32(b, 4) == 303 && Get32(b, 8) == 0x1000 && Get32(b, 12) == 100);
      CHECK(Get32(b, 8 + 8 * 302) == 0x98800 && Get32(b, 8 + 8 * 303) == 0x99000);
      CHECK(std::memcmp(&b[0x1000], Bytes(0, 100).data(), 100) == 0);  // entry 0 at the moved offset
      CHECK(std::memcmp(&b[0x1800], Bytes(1, 3000).data(), 3000) == 0);
      CHECK(std::memcmp(&b[0x2800], Bytes(2, 10).data(), 10) == 0);
      CHECK(AllEqual(&b[0x988], 0x1000 - 0x988, 0));  // between the TOC's end and the moved entry 0
      CHECK(AllEqual(&b[0x98800], 16, 0x77));
      CHECK(NameField(&b[0x99000]) == "e0.bin" && NameField(&b[0x99000 + 48 * 302]) == "c250_00302");
      MemorySource served(b);
      std::string toc_error;
      const std::optional<Toc> toc = ReadToc(served, &toc_error);
      CHECK(toc.has_value() && toc->count == 303 && toc->offsets[0] == 0x1000);
    }
  }
  const auto at251 = Overlay::Build(Mem(ThreeEntryArchive()), {}, nulls(251), &error);
  const auto at252 = Overlay::Build(Mem(ThreeEntryArchive()), {}, nulls(252), &error);
  const auto at507 = Overlay::Build(Mem(ThreeEntryArchive()), {}, nulls(507), &error);
  CHECK(at251 && at252 && at507);
  if (at251 && at252 && at507) {
    CHECK(at251->entry_offset(0) == 0x800 && at251->entry_offset(253) == 0x7F800 && at251->size() == 0x83000);
    CHECK(at252->entry_offset(0) == 0x1000 && at252->entry_offset(254) == 0x80800 && at252->size() == 0x84000);
    CHECK(at507->entry_offset(0) == 0x1000 && at507->entry_offset(1) == 0x1800 && at507->size() == 0x106800);
    uint8_t e0[100];
    CHECK(at251->Read(0x800, e0, 100) && std::memcmp(e0, Bytes(0, 100).data(), 100) == 0);
    CHECK(at507->Read(0x1000, e0, 100) && std::memcmp(e0, Bytes(0, 100).data(), 100) == 0);
  }
}

// The entry limit on both sides, as literals from the game's code (ruling C30: ptinfo mode 0 takes at most 65535
// sectors): an appended entry of 134,215,681 bytes refused, naming archive entry 3 and the byte limit; 134,215,680
// built. 128 MiB itself (the old constant) is refused too. The count limit on both sides (3 + 65533 = 65536 built,
// 3 + 65534 refused by count, naming the entry). Each refusal is checked by its own text, so a removed guard that lets
// another refusal fire still goes red.
static void TestAppendLimits() {
  ExpectAppendError({}, {{std::make_shared<ZeroSource>(134215681ull)}},
                    {"appended entry 0 (archive entry 3)", "is over 134215680 bytes"});
  ExpectAppendError({}, {{Mem(Bytes(1, 10))}, {std::make_shared<ZeroSource>(134215681ull)}},
                    {"appended entry 1 (archive entry 4)", "is over 134215680 bytes"});
  ExpectAppendError({}, {{std::make_shared<ZeroSource>(134217728ull)}},
                    {"appended entry 0 (archive entry 3)", "is over 134215680 bytes"});
  ExpectAppendError({}, {{Mem({})}}, {"appended entry 0 (archive entry 3)", "is empty"});
  std::string error;
  {
    const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {},
                                  {{std::make_shared<ZeroSource>(134215680ull)}, {Mem(Bytes(5, 7))}}, &error);
    CHECK(o != nullptr);
    if (o) {
      // e3 0x2800/0x7FFF800, e4 align(0x2800 + 0x7FFF800) = 0x8002000 (layout_numbers.txt, "I1: append").
      CHECK(o->entry_size(3) == 134215680ull && o->entry_offset(4) == 0x8002000);
      uint8_t e4[7];
      CHECK(o->Read(0x8002000, e4, 7) && std::memcmp(e4, Bytes(5, 7).data(), 7) == 0);
    }
  }
  {
    const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {}, std::vector<Appended>(65533), &error);
    CHECK(o != nullptr);
    if (o) {
      // 65536 entries: the TOC ends at 0x80010, entry 0 moves to 0x80800; e65535 at 0x8080800, end 0x8381000.
      CHECK(o->entry_count() == 65536 && o->entry_offset(0) == 0x80800 && o->entry_offset(65535) == 0x8080800);
      CHECK(o->size() == 0x8381000);
      uint8_t last[16], count[4];
      CHECK(o->Read(0x8080800, last, 16) && AllEqual(last, 16, 0x77));
      CHECK(o->Read(4, count, 4) && count[0] == 0 && count[1] == 0 && count[2] == 1 && count[3] == 0);
    }
  }
  ExpectAppendError({}, std::vector<Appended>(65534),
                    {"appended entry 65533 (archive entry 65536)", "65536-entry limit"});
}

// A served size above 4 GiB: 40 synthetic appends of 65535 * 2048 = 134,215,680 bytes (the largest entry, no memory),
// then one real entry of 3000 bytes.
// e3 0x2800, e4 0x8002000, ... e42 0x137FEF000, e43 0x13FFEE800, names 0x13FFEF800/2112, end 0x13FFF0800. The TOC holds
// the low 32 bits of offsets past 4 GiB (e43: 0x3FFEE800); the game reads only entry 0's offset.
static void TestAppendOver4GiB() {
  std::vector<Appended> app;
  for (int i = 0; i < 40; ++i) app.push_back({std::make_shared<ZeroSource>(134215680ull)});
  const std::vector<uint8_t> real = Bytes(30, 3000);
  app.push_back({Mem(real)});
  std::string error;
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {}, std::move(app), &error);
  CHECK(o != nullptr);
  if (!o) {
    std::printf("  build: %s\n", error.c_str());
    return;
  }
  CHECK(o->size() > (1ull << 32));
  CHECK(o->size() == 0x13FFF0800ull);
  CHECK(o->entry_count() == 44 && o->entry_offset(4) == 0x8002000 && o->entry_offset(43) == 0x13FFEE800ull);
  std::vector<uint8_t> back(3000);
  CHECK(o->Read(0x13FFEE800ull, back.data(), back.size()) && back == real);
  uint8_t name[10], word[4];
  CHECK(o->Read(0x13FFEF800ull + 48 * 43, name, 10) && std::memcmp(name, "c250_00043", 10) == 0);
  CHECK(o->Read(8 + 8 * 43, word, 4) && Get32(std::vector<uint8_t>(word, word + 4), 0) == 0x3FFEE800u);
}

// The first-read log (ruling C29). doa4_afs_vfs.cpp's OverlayEntry::NoteRead (one per device and archive) asks its
// FirstReads which entry a read's offset starts in and logs "[doa4][AFS] <archive> entry <n> read: <FirstReadText>
// via <device>" the first time only. That VFS file needs the SDK and no host runner builds it, so this test drives the
// seam it calls: FirstReads::Note and FirstReadText.
// Layout (three-entry archive, e1 replaced by 5000 bytes, two appends: 5000 bytes and the placeholder): e0 0x800/100,
// e1 0x1000/5000, e2 0x2800/10, e3 0x3000/5000, e4 0x4800/16, names 0x5000.
static void TestFirstReads() {
  const std::vector<uint8_t> x = Bytes(20, 5000);
  std::string error;
  const auto o = Overlay::Build(Mem(ThreeEntryArchive()), {{1, Mem(Bytes(9, 5000))}}, {{Mem(x)}, {nullptr}}, &error);
  CHECK(o != nullptr);
  if (!o) return;
  CHECK(o->entry_offset(3) == 0x3000 && o->entry_offset(4) == 0x4800);
  FirstReads reads;
  // Retail entries, the header, padding and the name table: never reported (excludes reporting every entry).
  for (uint64_t at : {uint64_t(0), uint64_t(0x800), uint64_t(0x2800), uint64_t(0x3000 + 5000), uint64_t(0x5000)}) {
    CHECK(!reads.Note(*o, at).has_value());
  }
  CHECK(!reads.Note(*o, 0x800).has_value());  // a retail entry's second read: still nothing
  // An appended entry with data: reported once, by its archive entry number, as appended (excludes numbering from the
  // append list, and reporting it as replaced).
  const std::optional<FirstRead> a = reads.Note(*o, 0x3000 + 10);
  CHECK(a.has_value() && a->entry == 3 && a->appended && !a->placeholder);
  CHECK(!reads.Note(*o, 0x3000).has_value());         // once
  CHECK(!reads.Note(*o, 0x3000 + 4999).has_value());  // once, whatever the offset inside it
  // The placeholder: reported once, as appended and as the placeholder.
  const std::optional<FirstRead> p = reads.Note(*o, 0x4800);
  CHECK(p.has_value() && p->entry == 4 && p->appended && p->placeholder);
  CHECK(!reads.Note(*o, 0x4800 + 15).has_value());
  // A replaced entry: reported once, not as appended (today's behaviour).
  const std::optional<FirstRead> r = reads.Note(*o, 0x1000);
  CHECK(r.has_value() && r->entry == 1 && !r->appended && !r->placeholder);
  CHECK(!reads.Note(*o, 0x1000 + 100).has_value());
  // Once per FirstReads (the VFS keeps one per device and archive): a second one reports entry 3 again.
  FirstReads other;
  const std::optional<FirstRead> again = other.Note(*o, 0x3000);
  CHECK(again.has_value() && again->entry == 3 && again->appended);
  // The text after "read: ". A replaced entry: its label or "?", as before. An appended one says "appended", then its
  // label when it has one; the placeholder says "appended placeholder".
  const std::map<uint32_t, std::string> labels{{1, "suit A"}, {3, "suit B"}};
  CHECK(FirstReadText(FirstRead{1, false, false}, labels) == "suit A");
  CHECK(FirstReadText(FirstRead{2, false, false}, labels) == "?");
  CHECK(FirstReadText(FirstRead{3, true, false}, labels) == "appended suit B");
  CHECK(FirstReadText(FirstRead{5, true, false}, labels) == "appended");
  CHECK(FirstReadText(FirstRead{4, true, true}, labels) == "appended placeholder");
}

// The Source contract on both sources, and FileSource's share mode: while one is open nobody can
// write to the file or delete it (a checked file cannot change under the game); once it is closed
// both are possible again, which is the control for the first half.
static void TestSources() {
  const std::vector<uint8_t> content = Bytes(5, 4096);
  CheckSourceContract(MemorySource(content), content);

  const fs::path path = WriteTemp(RunTag() + "share.bin", content);
  const TempFile cleanup{path};
  auto src = FileSource::Open(path);
  CHECK(src != nullptr);
  if (!src) return;
  CheckSourceContract(*src, content);
#if defined(_WIN32)  // the share mode is Windows': POSIX has no mandatory open lock
  const auto can_open = [&](DWORD access) {
    HANDLE h = CreateFileW(path.c_str(), access,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    CloseHandle(h);
    return true;
  };
  CHECK(can_open(GENERIC_READ));
  CHECK(!can_open(GENERIC_WRITE));
  CHECK(!can_open(DELETE));
  src.reset();
  CHECK(can_open(GENERIC_WRITE));
  CHECK(can_open(DELETE));
#endif
}

// Byte-for-byte against afs_rebuild.py's output, when a config is given.
static void RealArchive() {
  const char* cfg = std::getenv("DOA4_AFS_REAL");
  if (!cfg || !cfg[0]) {
    std::printf("real archive: SKIPPED (DOA4_AFS_REAL unset)\n");
    return;
  }
  std::ifstream in(cfg);
  std::string line, original_path, golden_path;
  std::vector<Replacement> repl;
  while (std::getline(in, line)) {
    std::istringstream words(line);
    std::string key;
    words >> key;
    std::string rest;
    std::getline(words >> std::ws, rest);
    if (key == "original") original_path = rest;
    if (key == "golden") golden_path = rest;
    if (key == "replace") {
      std::istringstream r(rest);
      uint32_t entry = 0;
      std::string path;
      r >> entry;
      std::getline(r >> std::ws, path);
      repl.push_back({entry, FileSource::Open(fs::path(path))});
    }
  }
  auto original = FileSource::Open(fs::path(original_path));
  auto golden = FileSource::Open(fs::path(golden_path));
  CHECK(original && golden && !repl.empty());
  if (!original || !golden) return;
  const auto same = Overlay::Build(original, {}, nullptr);
  const auto o = Overlay::Build(original, repl, nullptr);
  CHECK(same && o);
  if (!same || !o) return;
  const auto equal_to = [](const Overlay& ov, const Source& want) {
    if (ov.size() != want.size()) return false;
    std::vector<uint8_t> x(1 << 22), y(1 << 22);
    for (uint64_t at = 0; at < want.size(); at += x.size()) {
      const size_t n = size_t(std::min<uint64_t>(x.size(), want.size() - at));
      if (!ov.Read(at, x.data(), n) || !want.Read(at, y.data(), n)) return false;
      if (std::memcmp(x.data(), y.data(), n) != 0) return false;
    }
    return true;
  };
  const bool identical = equal_to(*same, *original);
  const bool matches_golden = equal_to(*o, *golden);
  CHECK(identical);
  CHECK(matches_golden);
  std::printf("real archive: no replacement %s (%llu bytes); replaced %s afs_rebuild.py\n",
              identical ? "identical" : "DIFFERS", (unsigned long long)original->size(),
              matches_golden ? "identical to" : "DIFFERS from");
}

int main() {
  TestIdentity();
  TestReplaceGrows();
  TestReplaceEntry0();
  TestReadSlices();
  TestRejects();
  TestConcurrentReads();
  TestEdges();
  TestAppendConstants();
  TestAppendNone();
  TestAppendThree();
  TestAppendKeepsEntry0();
  TestAppendMovesEntry0();
  TestAppendLimits();
  TestAppendOver4GiB();
  TestFirstReads();
  TestSources();
  RealArchive();
  if (g_failures) {
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
  }
  std::printf("afs_overlay: all checks passed\n");
  return 0;
}
