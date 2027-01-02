// Host test of the DOA2U one-pick import's disc extract (src/doa4_doa2u_import_disc.h, one-pick plan Task 4) on
// synthetic XDVDFS images (xdvdfs_fixtures.h): the afs folder found with case ignored at any depth (and which one wins
// when two hold datadvd.afs), the xbe from that folder first and then the root, the four outcomes that refuse, a cancel
// mid-file, a kept same-size file, the .part names and the progress calls. Files go under
// %TEMP%\doa4_doa2u_import_disc_test\data-<stamp>\<row>, each row in its own folder made fresh; the data folder is
// removed when every check passed. Each group prints "group <name>" (flushed) before its checks; a failed check prints
// "FAIL <file>:<line>: <expr>". Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_import_disc.h"
#include "xdvdfs_fixtures.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace imp = doa4::doa2u_import;
namespace fx = doa4::xdvdfs::fixtures;
namespace fs = std::filesystem;
using R = imp::DiscResult;

namespace {

fs::path g_data;

void Group(const char* name) {
  std::printf("group %s\n", name);
  std::fflush(stdout);
}

// Bytes that differ per seed and per position.
std::string Bytes(size_t n, int seed) {
  std::string s(n, '\0');
  for (size_t i = 0; i < n; ++i) s[i] = char((i * 31 + size_t(seed) * 77 + 5) % 251);
  return s;
}

std::string ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  if (!in) return "<missing>";
  return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

bool WriteAll(const fs::path& p, const std::string& data) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(data.data(), std::streamsize(data.size()));
  return bool(out);
}

// A fresh folder for one row (removed first, so an earlier failed row leaves nothing behind for this one).
fs::path Row(const char* name) {
  const fs::path dir = g_data / name;
  std::error_code ec;
  fs::remove_all(dir, ec);
  fs::create_directories(dir, ec);
  return dir;
}

fs::path WriteImage(const fs::path& row, const std::vector<fx::FakeFile>& files) {
  const fx::BuiltImage img = fx::BuildImage(files);
  const fs::path p = row / "disc.iso";
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(reinterpret_cast<const char*>(img.bytes.data()), std::streamsize(img.bytes.size()));
  return p;
}

bool Has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

// How many entries a folder holds (0 when it does not exist).
size_t Count(const fs::path& dir) {
  std::error_code ec;
  if (!fs::is_directory(dir, ec)) return 0;
  size_t n = 0;
  for (auto it = fs::directory_iterator(dir, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) ++n;
  return n;
}

struct Progress {
  std::vector<std::pair<uint64_t, uint64_t>> calls;
  std::function<void(uint64_t, uint64_t)> Fn() {
    return [this](uint64_t d, uint64_t t) { calls.emplace_back(d, t); };
  }
  bool Monotonic() const {
    for (size_t i = 1; i < calls.size(); ++i)
      if (calls[i].first < calls[i - 1].first || calls[i].second != calls[0].second) return false;
    return true;
  }
};

// An image held in memory whose reads fail when they touch [fail_lo, fail_hi).
class FaultSource : public doa4::xdvdfs::Source {
 public:
  explicit FaultSource(fx::BuiltImage img) : img_(std::move(img)) {}
  uint64_t size() const override { return img_.bytes.size(); }
  bool Read(uint64_t offset, void* dst, size_t n) override {
    if (offset > size() || n > size() - offset) return false;
    if (offset < fail_hi && offset + n > fail_lo) return false;
    std::memcpy(dst, img_.bytes.data() + offset, n);
    return true;
  }
  uint64_t fail_lo = 0, fail_hi = 0;

 private:
  fx::BuiltImage img_;
};

constexpr uint64_t kSmallChunk = 1000;

// The usual disc: the afs folder "Doa2" in mixed case, every name in another case than the importer's.
const std::string kDvd = Bytes(2500, 1), kHdd = Bytes(1200, 2), kHdd2 = Bytes(300, 3), kXbe = Bytes(700, 4);
const std::string kRootXbe = Bytes(650, 5);

void TestMixedCase() {
  Group("mixed case, xbe in the folder beside a root DOA2.xbe");
  const fs::path row = Row("mixed");
  const fs::path image = WriteImage(row, {{"Doa2/DataDVD.AFS", kDvd},
                                          {"Doa2/DATAHDD.afs", kHdd},
                                          {"Doa2/datahdd2.AFS", kHdd2},
                                          {"Doa2/doa2.XBE", kXbe},
                                          {"DOA2.xbe", kRootXbe},
                                          {"Doa2/other.bin", Bytes(10, 9)}});
  Progress pr;
  const fs::path target = row / "doa2u-disc";
  const R r = imp::ExtractDoa2uFiles(image, target, [] { return false; }, pr.Fn(), kSmallChunk);
  const fs::path out = target / "DOA2";
  CHECK(r.outcome == R::kOk);
  CHECK(Has(r.detail, "DOA2"));
  CHECK(ReadAll(out / "datadvd.afs") == kDvd);
  CHECK(ReadAll(out / "datahdd.afs") == kHdd);
  CHECK(ReadAll(out / "datahdd2.afs") == kHdd2);
  CHECK(ReadAll(out / "DOA2.xbe") == kXbe);  // the folder's xbe, not the root's
  CHECK(!fs::exists(out / "default.xbe"));
  CHECK(!fs::exists(out / "other.bin"));
  CHECK(Count(out) == 5);  // the four and source.txt; no .part file stays
  // Each name as the importer spells it (the directory lists the real case).
  std::vector<std::string> names;
  std::error_code ec;
  for (const auto& e : fs::directory_iterator(out, ec)) names.push_back(e.path().filename().string());
  std::sort(names.begin(), names.end());
  CHECK(names == (std::vector<std::string>{"DOA2.xbe", "datadvd.afs", "datahdd.afs", "datahdd2.afs", "source.txt"}));
  // Progress: total = the four files; at least one call per chunk (3 + 2 + 1 + 1); ends at total.
  const uint64_t total = kDvd.size() + kHdd.size() + kHdd2.size() + kXbe.size();
  CHECK(pr.calls.size() >= 7);
  CHECK(!pr.calls.empty() && pr.calls.back().first == total && pr.calls.back().second == total);
  CHECK(pr.Monotonic());
}

void TestXbePlaces() {
  Group("xbe: root fallback, the folder before the root, DOA2.xbe before default.xbe");
  {
    const fs::path row = Row("rootxbe");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"Default.XBE", kRootXbe}});
    // The default chunk (kDiscChunk) and empty callbacks.
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "default.xbe") == kRootXbe);
    CHECK(Count(row / "t" / "DOA2") == 5);
  }
  {
    const fs::path row = Row("folderfirst");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/default.xbe", kXbe},
                                            {"DOA2.xbe", kRootXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "default.xbe") == kXbe);
    CHECK(!fs::exists(row / "t" / "DOA2" / "DOA2.xbe"));
  }
  {
    const fs::path row = Row("nameorder");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/default.xbe", kRootXbe},
                                            {"DOA2/DOA2.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "DOA2.xbe") == kXbe);
    CHECK(!fs::exists(row / "t" / "DOA2" / "default.xbe"));
  }
  {
    const fs::path row = Row("afsatroot");
    const fs::path image = WriteImage(row, {{"datadvd.afs", kDvd},
                                            {"datahdd.afs", kHdd},
                                            {"datahdd2.afs", kHdd2},
                                            {"default.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == kDvd);
    CHECK(ReadAll(row / "t" / "DOA2" / "default.xbe") == kXbe);
  }
}

void TestWhichFolder() {
  Group("two folders hold datadvd.afs: the first in a depth-first walk sorted by name");
  {
    // "B" sorts before "a" by byte value; with case ignored "a" comes first. Given in the image B first.
    const fs::path row = Row("twofolders");
    const fs::path image = WriteImage(row, {{"B/datadvd.afs", Bytes(100, 20)},
                                            {"B/datahdd.afs", kHdd},
                                            {"B/datahdd2.afs", kHdd2},
                                            {"B/DOA2.xbe", kXbe},
                                            {"a/x/datadvd.afs", kDvd},
                                            {"a/x/datahdd.afs", kHdd},
                                            {"a/x/datahdd2.afs", kHdd2},
                                            {"a/x/DOA2.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == kDvd);
  }
  {
    // A folder comes before the folders inside it, though "x" (a folder) is listed first.
    const fs::path row = Row("nested");
    const fs::path image = WriteImage(row, {{"a/x/datadvd.afs", Bytes(100, 21)},
                                            {"a/x/datahdd.afs", kHdd},
                                            {"a/x/datahdd2.afs", kHdd2},
                                            {"a/datadvd.afs", kDvd},
                                            {"a/datahdd.afs", kHdd},
                                            {"a/datahdd2.afs", kHdd2},
                                            {"a/DOA2.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == kDvd);
  }
}

void TestNotDoa2u() {
  Group("not a DOA2U disc");
  {
    const fs::path row = Row("nodatadvd");
    const fs::path image = WriteImage(row, {{"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/datadvd.afs.bak", kDvd},
                                            {"default.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNotDoa2u);
    CHECK(Has(r.detail, "datadvd.afs"));
    CHECK(!fs::exists(row / "t"));  // nothing created
  }
  {
    const fs::path row = Row("nohdd2");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"datahdd2.afs", kHdd2},
                                            {"default.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNotDoa2u);
    CHECK(Has(r.detail, "datahdd2.afs"));
    CHECK(!fs::exists(row / "t"));
  }
  {
    const fs::path row = Row("noxbe");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/sub/default.xbe", kXbe}});
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNotDoa2u);
    CHECK(Has(r.detail, "DOA2.xbe"));
    CHECK(!fs::exists(row / "t"));
  }
  {
    const fs::path row = Row("notxbox");
    const fs::path image = row / "random.iso";
    CHECK(WriteAll(image, Bytes(100000, 30)));
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNotDoa2u);
    CHECK(Has(r.detail, "random.iso"));
    CHECK(!fs::exists(row / "t"));
  }
}

void TestReadErrors() {
  Group("read errors");
  {
    const fs::path row = Row("missingimage");
    const R r = imp::ExtractDoa2uFiles(row / "nothere.iso", row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kReadError);
    CHECK(Has(r.detail, "nothere.iso"));
  }
  {
    // A damaged table: the root table's sector points past the end.
    const fs::path row = Row("damaged");
    fx::BuiltImage img = fx::BuildImage({{"DOA2/datadvd.afs", kDvd}});
    const uint32_t far_sector = 0x00FFFFFF;
    std::memcpy(&img.bytes[32 * fx::kSector + 20], &far_sector, 4);
    const fs::path image = row / "damaged.iso";
    CHECK(WriteAll(image, std::string(img.bytes.begin(), img.bytes.end())));
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kReadError);
    CHECK(Has(r.detail, "damaged.iso"));
  }
  {
    // A read of datahdd.afs's data fails part-way (its second chunk); the first file was already copied.
    const fs::path row = Row("shortread");
    const std::vector<fx::FakeFile> files = {{"DOA2/datadvd.afs", kDvd},
                                             {"DOA2/datahdd.afs", kHdd},
                                             {"DOA2/datahdd2.afs", kHdd2},
                                             {"DOA2/DOA2.xbe", kXbe}};
    FaultSource probe(fx::BuildImage(files));
    doa4::xdvdfs::Error err;
    const auto vol = doa4::xdvdfs::ReadVolume(probe, &err);
    const doa4::xdvdfs::Entry* hdd = vol ? doa4::xdvdfs::FindFile(*vol, "DOA2/datahdd.afs") : nullptr;
    CHECK(hdd != nullptr);
    if (hdd) {
      FaultSource src(fx::BuildImage(files));
      src.fail_lo = hdd->offset + kSmallChunk + 10;
      src.fail_hi = hdd->offset + kSmallChunk + 11;
      const R r = imp::ExtractDoa2uFilesFrom(src, "fault.iso", row / "t", nullptr, nullptr, kSmallChunk);
      CHECK(r.outcome == R::kReadError);
      CHECK(Has(r.detail, "datahdd.afs"));
      CHECK(!fs::exists(row / "t" / "DOA2" / "datahdd.afs"));
      CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == kDvd);  // the first file was copied (M5)
    }
  }
}

void TestCancel() {
  Group("a cancel mid-file leaves no final name");
  const fs::path row = Row("cancel");
  const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                          {"DOA2/datahdd.afs", kHdd},
                                          {"DOA2/datahdd2.afs", kHdd2},
                                          {"DOA2/DOA2.xbe", kXbe}});
  Progress pr;
  int asked = 0;
  // Asked before each chunk: the first chunk of datadvd.afs is written, the second is cancelled.
  const auto cancelled = [&] { return ++asked >= 2; };
  const R r = imp::ExtractDoa2uFiles(image, row / "t", cancelled, pr.Fn(), kSmallChunk);
  const fs::path out = row / "t" / "DOA2";
  CHECK(r.outcome == R::kCancelled);
  CHECK(Has(r.detail, "datadvd.afs"));
  CHECK(!fs::exists(out / "datadvd.afs"));
  CHECK(!fs::exists(out / "datahdd.afs"));
  CHECK(!fs::exists(out / "datahdd2.afs"));
  CHECK(!fs::exists(out / "DOA2.xbe"));
  CHECK(asked == 2);
  CHECK(!pr.calls.empty() && pr.calls.back().first == kSmallChunk);
}

void TestKeepSameSize() {
  Group("the same image again: a file already there at the same size is kept; another size is replaced");
  const fs::path row = Row("keep");
  const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                          {"DOA2/datahdd.afs", kHdd},
                                          {"DOA2/datahdd2.afs", kHdd2},
                                          {"DOA2/DOA2.xbe", kXbe}});
  const fs::path out = row / "t" / "DOA2";
  CHECK(imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);  // writes the stamp
  const std::string same(kDvd.size(), 'Z');      // same size, other bytes: kept
  const std::string shorter(kHdd.size() - 1, 'Y');  // another size: replaced
  CHECK(WriteAll(out / "datadvd.afs", same));
  CHECK(WriteAll(out / "datahdd.afs", shorter));
  Progress pr;
  const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, pr.Fn(), kSmallChunk);
  CHECK(r.outcome == R::kOk);
  CHECK(ReadAll(out / "datadvd.afs") == same);
  CHECK(ReadAll(out / "datahdd.afs") == kHdd);
  CHECK(ReadAll(out / "datahdd2.afs") == kHdd2);
  CHECK(ReadAll(out / "DOA2.xbe") == kXbe);
  const uint64_t total = kDvd.size() + kHdd.size() + kHdd2.size() + kXbe.size();
  CHECK(!pr.calls.empty() && pr.calls.back().first == total && pr.calls.back().second == total);
  // The kept file counts at once: one call for it, then 2 + 1 + 1 chunks.
  CHECK(!pr.calls.empty() && pr.calls.front().first == kDvd.size());
  CHECK(pr.calls.size() == 5);
}

void TestSourceStamp() {
  Group("the source stamp: another image or no stamp keeps nothing; a retry of the same image keeps what it finished");
  const std::vector<fx::FakeFile> a = {{"DOA2/datadvd.afs", kDvd},
                                       {"DOA2/datahdd.afs", kHdd},
                                       {"DOA2/datahdd2.afs", kHdd2},
                                       {"DOA2/DOA2.xbe", kXbe}};
  {
    // The stamp's form: the absolute path, the size, the ticks; tab separated; LF; then what this version extracts.
    const fs::path row = Row("stampform");
    const fs::path image = WriteImage(row, a);
    CHECK(imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
    const std::string stamp = ReadAll(row / "t" / "DOA2" / "source.txt");
    const std::string prefix = fs::absolute(image).string() + "\t" + std::to_string(fs::file_size(image)) + "\t";
    CHECK(stamp.compare(0, prefix.size(), prefix) == 0);
    const size_t line = stamp.find('\n');
    CHECK(line > prefix.size() && line != std::string::npos && stamp.substr(line) == "\nextract 2\n");
    CHECK(!fs::exists(row / "t" / "DOA2" / "source.txt.tmp"));
  }
  {
    // Another image whose files have the same sizes (and default.xbe where the first had DOA2.xbe): nothing kept.
    const fs::path row = Row("otherimage");
    const fs::path image_a = WriteImage(row, a);
    CHECK(imp::ExtractDoa2uFiles(image_a, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
    const std::string dvd_b = Bytes(kDvd.size(), 41), hdd_b = Bytes(kHdd.size(), 42), hdd2_b = Bytes(kHdd2.size(), 43),
                      xbe_b = Bytes(kXbe.size(), 44);
    const fx::BuiltImage img_b = fx::BuildImage({{"DOA2/datadvd.afs", dvd_b},
                                                 {"DOA2/datahdd.afs", hdd_b},
                                                 {"DOA2/datahdd2.afs", hdd2_b},
                                                 {"DOA2/default.xbe", xbe_b}});
    const fs::path image_b = row / "other.iso";
    CHECK(WriteAll(image_b, std::string(img_b.bytes.begin(), img_b.bytes.end())));
    Progress pr;
    const R r = imp::ExtractDoa2uFiles(image_b, row / "t", nullptr, pr.Fn(), kSmallChunk);
    const fs::path out = row / "t" / "DOA2";
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(out / "datadvd.afs") == dvd_b);
    CHECK(ReadAll(out / "datahdd.afs") == hdd_b);
    CHECK(ReadAll(out / "datahdd2.afs") == hdd2_b);
    CHECK(ReadAll(out / "default.xbe") == xbe_b);
    CHECK(!fs::exists(out / "DOA2.xbe"));  // the first image's xbe is gone (find_xbe would prefer it)
    CHECK(pr.calls.size() == 7);           // every chunk copied: 3 + 2 + 1 + 1
    CHECK(Has(ReadAll(out / "source.txt"), "other.iso"));
  }
  {
    // No stamp beside same-size files: nothing kept.
    const fs::path row = Row("nostamp");
    const fs::path image = WriteImage(row, a);
    const fs::path out = row / "t" / "DOA2";
    CHECK(imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
    std::error_code ec;
    CHECK(fs::remove(out / "source.txt", ec));
    CHECK(WriteAll(out / "datadvd.afs", std::string(kDvd.size(), 'Z')));
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(ReadAll(out / "datadvd.afs") == kDvd);
    CHECK(fs::exists(out / "source.txt"));
  }
  {
    // A cancel in the second file, then the same image: the finished first file is kept, the rest is copied.
    const fs::path row = Row("cancelretry");
    const fs::path image = WriteImage(row, a);
    const fs::path out = row / "t" / "DOA2";
    int asked = 0;
    const R r1 = imp::ExtractDoa2uFiles(image, row / "t", [&] { return ++asked >= 5; }, nullptr, kSmallChunk);
    CHECK(r1.outcome == R::kCancelled);
    CHECK(Has(r1.detail, "datahdd.afs"));
    CHECK(ReadAll(out / "datadvd.afs") == kDvd);
    CHECK(!fs::exists(out / "datahdd.afs"));
    const std::string marked(kDvd.size(), 'Z');  // same size, other bytes: shows the file is kept, not copied again
    CHECK(WriteAll(out / "datadvd.afs", marked));
    Progress pr;
    const R r2 = imp::ExtractDoa2uFiles(image, row / "t", nullptr, pr.Fn(), kSmallChunk);
    CHECK(r2.outcome == R::kOk);
    CHECK(ReadAll(out / "datadvd.afs") == marked);
    CHECK(ReadAll(out / "datahdd.afs") == kHdd);
    CHECK(ReadAll(out / "datahdd2.afs") == kHdd2);
    CHECK(ReadAll(out / "DOA2.xbe") == kXbe);
    CHECK(!pr.calls.empty() && pr.calls.front().first == kDvd.size());
  }
}

void TestNoWriteAccess() {
  Group("a create or write failure in the target");
  {
    const fs::path row = Row("doa2isfile");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/DOA2.xbe", kXbe}});
    std::error_code ec;
    fs::create_directories(row / "t", ec);
    CHECK(WriteAll(row / "t" / "DOA2", "a file where the folder goes"));
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNoWriteAccess);
    CHECK(Has(r.detail, "DOA2"));
  }
  {
    const fs::path row = Row("partisfolder");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/DOA2.xbe", kXbe}});
    std::error_code ec;
    fs::create_directories(row / "t" / "DOA2" / "datahdd.afs.part", ec);
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNoWriteAccess);
    CHECK(Has(r.detail, "datahdd.afs"));
    CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == kDvd);
    CHECK(!fs::exists(row / "t" / "DOA2" / "datahdd.afs"));
  }
  {
    const fs::path row = Row("finalisfolder");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/DOA2.xbe", kXbe}});
    std::error_code ec;
    fs::create_directories(row / "t" / "DOA2" / "datahdd2.afs" / "inside", ec);
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
    CHECK(r.outcome == R::kNoWriteAccess);
    CHECK(Has(r.detail, "datahdd2.afs"));
    CHECK(fs::is_directory(row / "t" / "DOA2" / "datahdd2.afs" / "inside"));
  }
}

void TestConstants() {
  Group("constants");
  CHECK(imp::kDiscChunk == uint64_t(8) * 1024 * 1024);
}

using AfsItems = std::vector<std::pair<std::string, std::string>>;

void Put32(std::string& s, size_t off, uint32_t v) {
  s[off + 0] = char(v & 0xFFu);
  s[off + 1] = char((v >> 8) & 0xFFu);
  s[off + 2] = char((v >> 16) & 0xFFu);
  s[off + 3] = char((v >> 24) & 0xFFu);
}
uint32_t Get32(const std::string& s, size_t off) {
  return uint32_t(uint8_t(s[off])) | (uint32_t(uint8_t(s[off + 1])) << 8) |
         (uint32_t(uint8_t(s[off + 2])) << 16) | (uint32_t(uint8_t(s[off + 3])) << 24);
}

// A whole archive, laid out as DOA2U's are.
std::string BuildAfs(const AfsItems& items) {
  const uint32_t n = uint32_t(items.size());
  const size_t hdr_end = ((8 + (n + 1) * 8 + 2047) / 2048) * 2048;
  std::string out(hdr_end, '\0');
  out[0] = 'A'; out[1] = 'F'; out[2] = 'S'; out[3] = '\0';
  Put32(out, 4, n);
  size_t cur = hdr_end;
  for (uint32_t i = 0; i < n; ++i) {
    Put32(out, 8 + i * 8, uint32_t(cur));
    Put32(out, 8 + i * 8 + 4, uint32_t(items[i].second.size()));
    out.append(items[i].second);
    const size_t pad = ((items[i].second.size() + 2047) / 2048) * 2048 - items[i].second.size();
    out.append(pad, '\0');
    cur += items[i].second.size() + pad;
  }
  const size_t ft_sz = size_t(n) * 48;
  Put32(out, 8 + n * 8, uint32_t(cur));
  Put32(out, 8 + n * 8 + 4, uint32_t(ft_sz));
  std::string ft(ft_sz, '\0');
  for (uint32_t i = 0; i < n; ++i) {
    std::memcpy(ft.data() + i * 48, items[i].first.data(), std::min<size_t>(items[i].first.size(), 31));
  }
  out.append(ft);
  const size_t pad = ((ft_sz + 2047) / 2048) * 2048 - ft_sz;
  out.append(pad, '\0');
  return out;
}

// What the extract makes of such an archive, worked out here from the header's description: the same table and names, an
// entry that is not kept as offset 0 and size 0, the kept ones moved together, each at a multiple of 2048.
std::string Compacted(const AfsItems& items, const std::vector<bool>& kept) {
  const size_t n = items.size();
  std::string out(((8 + (n + 1) * 8 + 2047) / 2048) * 2048, '\0');
  std::string names(n * 48, '\0');
  std::memcpy(out.data(), "AFS", 3);
  Put32(out, 4, uint32_t(n));
  for (size_t i = 0; i < n; ++i) {
    std::memcpy(names.data() + i * 48, items[i].first.data(), items[i].first.size());
    if (!kept[i]) continue;
    Put32(out, 8 + i * 8, uint32_t(out.size()));
    Put32(out, 12 + i * 8, uint32_t(items[i].second.size()));
    out += items[i].second;
    out.resize((out.size() + 2047) / 2048 * 2048, '\0');
  }
  Put32(out, 8 + n * 8, uint32_t(out.size()));
  Put32(out, 12 + n * 8, uint32_t(names.size()));
  out += names;
  out.resize((out.size() + 2047) / 2048 * 2048, '\0');
  return out;
}

void TestSelectiveAfsCompaction() {
  Group("selective AFS compaction keeps costume entries and drops others");
  const std::string kas_xpr = Bytes(3000, 11);
  const std::string kas_cat = Bytes(1500, 12);
  const std::string stage_big = Bytes(60000, 13);
  const std::string dvd = BuildAfs({{"stage_WM.xpr", stage_big}, {"kas00.xpr", kas_xpr}, {"kas00.cat", kas_cat}});
  const std::string hdd = BuildAfs({{"stage_DS1.xpr", stage_big}, {"efc0.xpr", Bytes(20000, 14)}});
  const std::string hdd2 = BuildAfs({{"aya01.xpr", Bytes(2500, 15)}, {"stage_OH.xpr", stage_big}});

  const fs::path row = Row("selective_afs");
  const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", dvd},
                                          {"DOA2/datahdd.afs", hdd},
                                          {"DOA2/datahdd2.afs", hdd2},
                                          {"DOA2/DOA2.xbe", kXbe}});
  Progress pr;
  const fs::path target = row / "doa2u-disc";
  const R r = imp::ExtractDoa2uFiles(image, target, [] { return false; }, pr.Fn(), kSmallChunk);
  CHECK(r.outcome == R::kOk);
  CHECK(!pr.calls.empty() && pr.Monotonic() && pr.calls.back().first == pr.calls.back().second);
  const fs::path out = target / "DOA2";
  const std::string got_dvd = ReadAll(out / "datadvd.afs");
  const std::string got_hdd = ReadAll(out / "datahdd.afs");
  const std::string got_hdd2 = ReadAll(out / "datahdd2.afs");
  CHECK(got_dvd.size() < dvd.size());
  CHECK(got_hdd.size() < hdd.size());
  CHECK(got_hdd2.size() < hdd2.size());
  // Entry count preserved, stage entry 0 zeroed, costume entries 1 and 2 byte-exact!
  CHECK(got_dvd.substr(0, 4) == std::string("AFS\0", 4));
  CHECK(Get32(got_dvd, 4) == 3u);
  CHECK(Get32(got_dvd, 8) == 0u && Get32(got_dvd, 12) == 0u);
  const uint32_t off1 = Get32(got_dvd, 16), sz1 = Get32(got_dvd, 20);
  const uint32_t off2 = Get32(got_dvd, 24), sz2 = Get32(got_dvd, 28);
  CHECK(sz1 == kas_xpr.size() && got_dvd.substr(off1, sz1) == kas_xpr);
  CHECK(sz2 == kas_cat.size() && got_dvd.substr(off2, sz2) == kas_cat);
  // Filename table preserved and reachable.
  const uint32_t ftoff = Get32(got_dvd, 32), ftsz = Get32(got_dvd, 36);
  CHECK(ftsz == 3u * 48u && ftoff + ftsz <= got_dvd.size());
  CHECK(std::string(got_dvd.data() + ftoff + 48, 9) == "kas00.xpr");
  // The free-space check's number is what was written, far below the four whole files (0.4.46 review B3).
  const uint64_t written = got_dvd.size() + got_hdd.size() + got_hdd2.size() + kXbe.size();
  CHECK(imp::Doa2uExtractBytes(image) == written);
  CHECK(pr.calls.back().second == written);
  CHECK(written * 4 < dvd.size() + hdd.size() + hdd2.size());
  // Second call on same image keeps compacted files without rewriting.
  Progress pr2;
  const R r2 = imp::ExtractDoa2uFiles(image, target, [] { return false; }, pr2.Fn(), kSmallChunk);
  CHECK(r2.outcome == R::kOk);
  CHECK(pr2.calls.size() == 4);
}

// The entries the three stages are made from: the table in the design of the DOA2U stages, section 4.
const std::vector<std::string> kStageEntries = {
    "stage_GL1.xpr", "sGL1_dat.bin", "stage_BC.xpr", "sBC_dat.bin", "stage_SEA.xpr", "sSEA_dat.bin", "env_GL.wva",
    "env_BC.wva",    "env_SEA.wva",  "stage_GL2.xpr", "sGL2_dat.bin", "pdg01.xpr",    "pdg01.cat"};

std::string Upper(std::string s) {
  for (char& c : s) c = (c >= 'a' && c <= 'z') ? char(c - 'a' + 'A') : c;
  return s;
}

std::vector<fx::FakeFile> DiscOf(const AfsItems& dvd, const AfsItems& hdd, const AfsItems& hdd2) {
  return {{"DOA2/datadvd.afs", BuildAfs(dvd)},
          {"DOA2/datahdd.afs", BuildAfs(hdd)},
          {"DOA2/datahdd2.afs", BuildAfs(hdd2)},
          {"DOA2/DOA2.xbe", kXbe}};
}

void TestStageEntries() {
  Group("the entries of the three stages are kept, by their whole name, in each archive");
  CHECK(kStageEntries.size() == 13);
  // Names that only look like one of them, and a large stage that nobody asks for.
  const std::vector<std::string> others = {"stage_GL1x.xpr", "stage_GL3.xpr",     "xstage_GL1.xpr", "stage_GL1",
                                           "stage_GL1.cat",  "stage_GL1.xpr.bak", "sGL1_dat.bin2",  "sGL3_dat.bin",
                                           "env_GLX.wva",    "pdg02.xpr",         "pdg01.wva",      "stage_DS1.xpr"};
  AfsItems items, without;  // `without`: the same archive, but its stage entries have names that nobody asks for
  std::vector<bool> kept, kept_without;
  uint64_t stage_bytes = 0;
  int seed = 50;
  for (size_t i = 0; i < std::max(kStageEntries.size(), others.size()); ++i) {
    if (i < others.size()) {
      items.emplace_back(others[i], Bytes(i + 1 == others.size() ? 60000 : 900 + i, ++seed));
      without.push_back(items.back());
      kept.push_back(false);
      kept_without.push_back(false);
    }
    if (i < kStageEntries.size()) {
      items.emplace_back(kStageEntries[i], Bytes(1000 + 500 * i, ++seed));
      without.emplace_back("other" + std::to_string(i) + ".bin", items.back().second);
      kept.push_back(true);
      kept_without.push_back(false);
      stage_bytes += (items.back().second.size() + 2047) / 2048 * 2048;
    }
  }
  items.emplace_back("kas00.xpr", Bytes(3000, 11));
  without.push_back(items.back());
  kept.push_back(true);
  kept_without.push_back(true);
  AfsItems upper = items;
  for (auto& [name, data] : upper) name = Upper(name);

  const fs::path row = Row("stage_entries");
  const fs::path image = WriteImage(row, DiscOf(items, upper, items));
  CHECK(imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
  CHECK(ReadAll(row / "t" / "DOA2" / "datadvd.afs") == Compacted(items, kept));
  CHECK(ReadAll(row / "t" / "DOA2" / "datahdd.afs") == Compacted(upper, kept));
  CHECK(ReadAll(row / "t" / "DOA2" / "datahdd2.afs") == Compacted(items, kept));
  for (size_t i = 0; i < items.size(); ++i) {  // the same, entry by entry, so that a failure names one
    const std::string got = ReadAll(row / "t" / "DOA2" / "datahdd.afs");
    const bool is_kept = got.size() > 12 + i * 8 && Get32(got, 12 + i * 8) == items[i].second.size();
    if (is_kept != kept[i]) std::printf("  %s is %s\n", items[i].first.c_str(), is_kept ? "kept" : "dropped");
    CHECK(is_kept == kept[i]);
  }

  // The free-space figure grows by exactly these entries, in each of the three archives.
  const fs::path row2 = Row("stage_entries_without");
  const fs::path image2 = WriteImage(row2, DiscOf(without, without, without));
  const auto with_stages = imp::Doa2uExtractBytes(image), costumes_only = imp::Doa2uExtractBytes(image2);
  CHECK(with_stages && costumes_only && *with_stages == *costumes_only + 3 * stage_bytes);
  CHECK(imp::ExtractDoa2uFiles(image2, row2 / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
  CHECK(ReadAll(row2 / "t" / "DOA2" / "datadvd.afs") == Compacted(without, kept_without));
}

void TestCostumesOnly() {
  Group("archives without these entries give what they gave before");
  const AfsItems items = {{"kas00.xpr", Bytes(3000, 11)}, {"stage_DS1.xpr", Bytes(60000, 13)}, {"KAS00.CAT", Bytes(1500, 12)},
                          {"efc0.xpr", Bytes(20000, 14)}, {"zac123.xpr", Bytes(2048, 15)},     {"kas0x.xpr", Bytes(700, 16)},
                          {"tng01.cat", Bytes(1, 17)},    {"pdg00.xpr", Bytes(900, 18)}};
  const std::vector<bool> kept = {true, false, true, false, true, false, true, false};
  const fs::path row = Row("costumes_only");
  const fs::path image = WriteImage(row, DiscOf(items, items, items));
  CHECK(imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk).outcome == R::kOk);
  for (const char* name : {"datadvd.afs", "datahdd.afs", "datahdd2.afs"}) {
    CHECK(ReadAll(row / "t" / "DOA2" / name) == Compacted(items, kept));
  }
}

void TestOlderExtract() {
  Group("a finished folder of an older version is made anew, one of this version is used again");
  const std::vector<fx::FakeFile> files = {{"DOA2/datadvd.afs", kDvd},
                                           {"DOA2/datahdd.afs", kHdd},
                                           {"DOA2/datahdd2.afs", kHdd2},
                                           {"DOA2/DOA2.xbe", kXbe}};
  const std::vector<std::pair<std::string, std::string>> right = {
      {"datadvd.afs", kDvd}, {"datahdd.afs", kHdd}, {"datahdd2.afs", kHdd2}, {"DOA2.xbe", kXbe}};
  for (const bool from_source : {false, true}) {  // both ways in: a picked file, and an opened source
    const fs::path row = Row(from_source ? "older_source" : "older_file");
    const fs::path image = WriteImage(row, files), out = row / "t" / "DOA2";
    const auto extract = [&] {
      if (!from_source) return imp::ExtractDoa2uFiles(image, row / "t", nullptr, nullptr, kSmallChunk);
      FaultSource source(fx::BuildImage(files));
      return imp::ExtractDoa2uFilesFrom(source, "a.iso", row / "t", nullptr, nullptr, kSmallChunk);
    };
    // Other bytes at the same size show whether a file is kept or copied again.
    const auto mark_all = [&] {
      for (const auto& [name, data] : right) CHECK(WriteAll(out / name, std::string(data.size(), 'Z')));
    };
    CHECK(extract().outcome == R::kOk);
    const std::string stamp = ReadAll(out / "source.txt");
    const std::string added = "extract 2\n";
    CHECK(stamp.size() > added.size() && stamp.substr(stamp.size() - std::min(stamp.size(), added.size())) == added);
    const std::string old_stamp = stamp.substr(0, stamp.find('\n') + 1);  // all that the older version wrote
    CHECK(old_stamp + added == stamp);

    mark_all();
    CHECK(extract().outcome == R::kOk);
    for (const auto& [name, data] : right) CHECK(ReadAll(out / name) == std::string(data.size(), 'Z'));

    for (const std::string& other : {old_stamp, old_stamp + "extract 1\n", old_stamp + "extract 3\n", stamp + "more\n"}) {
      mark_all();
      CHECK(WriteAll(out / "source.txt", other));
      CHECK(extract().outcome == R::kOk);
      for (const auto& [name, data] : right) CHECK(ReadAll(out / name) == data);
      CHECK(ReadAll(out / "source.txt") == stamp);
      CHECK(Count(out) == 5);
    }
  }
}

// 0.4.46 review B3: the bytes the extract writes, asked before anything is copied.
void TestExtractBytes() {
  Group("the bytes an extract writes");
  {
    // afs files whose tables do not read as an AFS are copied whole: their full size counts
    const fs::path row = Row("bytes_whole");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd},
                                            {"DOA2/datahdd.afs", kHdd},
                                            {"DOA2/datahdd2.afs", kHdd2},
                                            {"DOA2/extra.bin", Bytes(50000, 31)},
                                            {"default.xbe", kXbe}});
    CHECK(imp::Doa2uExtractBytes(image) == kDvd.size() + kHdd.size() + kHdd2.size() + kXbe.size());
    CHECK(!fs::exists(row / "t"));
    Progress pr;
    const R r = imp::ExtractDoa2uFiles(image, row / "t", nullptr, pr.Fn(), kSmallChunk);
    CHECK(r.outcome == R::kOk);
    CHECK(!pr.calls.empty() && imp::Doa2uExtractBytes(image) == pr.calls.back().second);
  }
  {
    // not such a disc: the extract writes nothing, and says so better than a "needs ... MB free" line
    const fs::path row = Row("bytes_not");
    const fs::path image = WriteImage(row, {{"DOA2/datadvd.afs", kDvd}, {"default.xbe", kXbe}});
    CHECK(imp::Doa2uExtractBytes(image) == uint64_t(0));
    CHECK(WriteAll(row / "random.iso", Bytes(100000, 30)));
    CHECK(imp::Doa2uExtractBytes(row / "random.iso") == uint64_t(0));
    CHECK(!imp::Doa2uExtractBytes(row / "none.iso"));
  }
}

}  // namespace

int main() {
  const auto now = std::chrono::system_clock::now().time_since_epoch();
  g_data = fs::temp_directory_path() / "doa4_doa2u_import_disc_test" /
           ("data-" + std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(now).count()));
  std::error_code ec;
  fs::create_directories(g_data, ec);
  if (ec || !fs::is_directory(g_data)) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, 1);
    return 1;
  }
  TestConstants();
  TestMixedCase();
  TestXbePlaces();
  TestWhichFolder();
  TestNotDoa2u();
  TestReadErrors();
  TestCancel();
  TestKeepSameSize();
  TestSourceStamp();
  TestNoWriteAccess();
  TestSelectiveAfsCompaction();
  TestStageEntries();
  TestCostumesOnly();
  TestOlderExtract();
  TestExtractBytes();
  if (g_failures == 0) {
    fs::remove_all(g_data, ec);
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("data kept in %s\n", g_data.string().c_str());
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
