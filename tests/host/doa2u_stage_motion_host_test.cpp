// Host test of the DOA2U stages' motion.bin reader (src/doa4_doa2u_stage_motion.h) on made-up files: every type and
// empty tables, each kind of damage with its own text, a good file cut at every length, and every bit of its header
// turned over. The sample file is the one of tests/tools/test_stage_tables.py, byte for byte: both tests hold its
// SHA-256, so the Python writer and this reader agree on the format. A failed check prints "FAIL <file>:<line>: <expr>".
// Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_stage_digest.h"
#include "../../src/doa4_doa2u_stage_motion.h"
#include "../../src/doa4_sha256.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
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

using doa4::doa2u_stages::Motion;
using doa4::doa2u_stages::ParseMotion;
using Bytes = std::vector<uint8_t>;
using Dims = std::array<uint32_t, 3>;

namespace {

constexpr size_t kHead = 12, kEntry = 45;

struct Entry {
  std::string name;
  uint8_t type;
  Dims dims;
  Bytes data;
};

void PutU32(Bytes& out, uint32_t v) {
  for (int i = 0; i < 4; ++i) out.push_back(uint8_t(v >> (8 * i)));
}

void PutEntry(Bytes& out, std::string name, uint8_t type, Dims dims, uint32_t offset, uint32_t length) {
  name.resize(24);
  out.insert(out.end(), name.begin(), name.end());
  out.push_back(type);
  for (uint32_t d : dims) PutU32(out, d);
  PutU32(out, offset);
  PutU32(out, length);
}

Bytes Head(uint32_t count, const char* mark = "D2MO", uint32_t version = 1) {
  Bytes out(mark, mark + 4);
  PutU32(out, version);
  PutU32(out, count);
  return out;
}

// A motion file made by hand.
Bytes Build(const std::vector<Entry>& entries, const char* mark = "D2MO", uint32_t version = 1) {
  const size_t at = kHead + kEntry * entries.size();
  Bytes head = Head(uint32_t(entries.size()), mark, version), body;
  for (const Entry& e : entries) {
    while ((at + body.size()) % 16) body.push_back(0);
    PutEntry(head, e.name, e.type, e.dims, uint32_t(at + body.size()), uint32_t(e.data.size()));
    body.insert(body.end(), e.data.begin(), e.data.end());
  }
  head.insert(head.end(), body.begin(), body.end());
  return head;
}

Bytes With(Bytes file, size_t zeros) {
  file.resize(file.size() + zeros);
  return file;
}

float FloatAt(int i) { return float(i) * 0.5f - 1.0f; }
int16_t ShortAt(int i) { return int16_t(i * 1000 - 4000); }

Bytes Sample() {
  Bytes floats(6 * 4), shorts(8 * 2);
  for (int i = 0; i < 6; ++i) {
    const float v = FloatAt(i);
    std::memcpy(&floats[size_t(i) * 4], &v, 4);
  }
  for (int i = 0; i < 8; ++i) {
    const int16_t v = ShortAt(i);
    std::memcpy(&shorts[size_t(i) * 2], &v, 2);
  }
  std::vector<Entry> entries;
  entries.push_back({"Empty", 1, {0, 0, 0}, {}});
  entries.push_back({"EmptyRows", 2, {0, 3, 0}, {}});
  entries.push_back({"Flat", 2, {8, 0, 0}, shorts});
  entries.push_back({"Solid", 2, {2, 2, 2}, shorts});
  entries.push_back({"Table", 1, {2, 3, 0}, floats});
  return Build(entries);
}

constexpr const char* kSampleSha256 = "a401ebb9641a3b42b94718a1546b9996192c06394cb2ff39e6da89cfa7977273";

std::string Hex(const std::array<uint8_t, 32>& digest) {
  std::string out;
  char two[3];
  for (uint8_t b : digest) {
    std::snprintf(two, sizeof(two), "%02x", b);
    out += two;
  }
  return out;
}

// The refusal's text, or "read" when the file was taken.
std::string Refusal(const Bytes& file) {
  std::string error;
  return ParseMotion(file, &error) ? "read" : error;
}

bool HoldsTheSample(const Motion& m) {
  const auto table = m.Floats("Table");
  const auto flat = m.Shorts("Flat"), solid = m.Shorts("Solid");
  if (table.size() != 6 || flat.size() != 8 || solid.size() != 8) return false;
  for (int i = 0; i < 6; ++i) {
    if (table[size_t(i)] != FloatAt(i)) return false;
  }
  for (int i = 0; i < 8; ++i) {
    if (flat[size_t(i)] != ShortAt(i) || solid[size_t(i)] != ShortAt(i)) return false;
  }
  return m.Dims("Table") == Dims{2, 3, 0} && m.Dims("Flat") == Dims{8, 0, 0} && m.Dims("Solid") == Dims{2, 2, 2} &&
         m.Dims("Empty") == Dims{0, 0, 0} && m.Dims("EmptyRows") == Dims{0, 3, 0};
}

void TestSample() {
  const Bytes file = Sample();
  CHECK(Hex(doa4::Sha256(file)) == kSampleSha256);
  std::string error = "untouched";
  auto m = ParseMotion(file, &error);
  CHECK(m.has_value());
  CHECK(error == "untouched");
  if (!m) return;
  CHECK(HoldsTheSample(*m));
  // a table that is absent, of the other type, or empty
  CHECK(m->Floats("Nowhere").empty() && m->Shorts("Nowhere").empty() && m->Dims("Nowhere") == (Dims{0, 0, 0}));
  CHECK(m->Floats("Flat").empty() && m->Shorts("Table").empty());
  CHECK(m->Floats("Empty").empty() && m->Shorts("EmptyRows").empty());
  CHECK(m->Floats("Tabl").empty() && m->Floats("Table2").empty() && m->Floats("").empty());
  // spans outlive a move of the Motion
  const auto table = m->Floats("Table");
  Motion moved = std::move(*m);
  CHECK(moved.Floats("Table").data() == table.data() && table.size() == 6 && table[5] == FloatAt(5));
  CHECK(HoldsTheSample(moved));
  // bytes after the last table are no matter; a file without tables is a good one; no error text asked for
  CHECK(Refusal(With(file, 5)) == "read");
  CHECK(Refusal(Head(0)) == "read");
  CHECK(!ParseMotion({}, nullptr).has_value());
}

void TestDamage() {
  const Bytes one(4), two(8);
  const Entry a{"A", 1, {1, 0, 0}, one};
  const Bytes sample = Sample();
  CHECK(Refusal(Build({a}, "D2MX")) == "not a motion file");
  CHECK(Refusal(Build({a}, "D2MO", 2)) == "motion file version 2, not 1");
  CHECK(Refusal(Bytes(sample.begin(), sample.begin() + 11)) == "the file ends inside its header");
  CHECK(Refusal(With(Head(0xFFFFFFFFu), 200)) == "the file ends inside its list of tables");
  CHECK(Refusal(Build({{"", 1, {1, 0, 0}, one}})) == "table 0 has a bad name");
  CHECK(Refusal(Build({{std::string("A\0B", 3), 1, {1, 0, 0}, one}})) == "table 0 has a bad name");
  CHECK(Refusal(Build({{"A B", 1, {1, 0, 0}, one}})) == "table 0 has a bad name");
  CHECK(Refusal(Build({a, a})) == "table A is in the file twice");
  CHECK(Refusal(Build({{"B", 1, {1, 0, 0}, one}, a})) == "table A is out of order");
  CHECK(Refusal(Build({{"A", 3, {1, 0, 0}, one}})) == "table A has the unknown type 3");
  CHECK(Refusal(Build({{"A", 0, {1, 0, 0}, one}})) == "table A has the unknown type 0");
  const std::string sizes = "the sizes of table A do not match its length";
  CHECK(Refusal(Build({{"A", 1, {0, 0, 4}, {}}})) == sizes);
  CHECK(Refusal(Build({{"A", 1, {2, 0, 0}, one}})) == sizes);
  CHECK(Refusal(Build({{"A", 1, {1, 0, 0}, two}})) == sizes);
  CHECK(Refusal(Build({{"A", 2, {1, 0, 0}, one}})) == sizes);
  CHECK(Refusal(Build({{"A", 1, {0x80000000u, 0x80000000u, 8}, {}}})) == sizes);
  CHECK(Refusal(Build({{"A", 1, {0x40000000u, 0, 0}, {}}})) == sizes);
  const std::string wide = "table A has more than 4096 columns or layers";
  CHECK(Refusal(Build({{"A", 1, {0, 4097, 0}, {}}})) == wide);
  CHECK(Refusal(Build({{"A", 2, {0, 1, 4097}, {}}})) == wide);
  CHECK(Refusal(Build({{"A", 2, {0, 4096, 4096}, {}}})) == "read");
  Bytes f = Head(1);
  PutEntry(f, "A", 1, {0x60000000u, 0, 0}, 64, 0x80000000u);  // 4 times the rows, cut to 32 bits, is the length
  CHECK(Refusal(With(f, 20)) == sizes);
  const std::string place = "table A starts at a bad place";
  f = Head(1);
  PutEntry(f, "A", 1, {1, 0, 0}, 66, 4);
  CHECK(Refusal(With(f, 20)) == place);
  f = Head(1);
  PutEntry(f, "A", 1, {1, 0, 0}, 48, 4);
  CHECK(Refusal(With(f, 20)) == place);
  f = Head(2);
  PutEntry(f, "A", 1, {8, 0, 0}, 112, 32);
  PutEntry(f, "B", 1, {1, 0, 0}, 128, 4);
  CHECK(Refusal(With(f, 64)) == "table B starts at a bad place");
  const std::string past = "table A runs past the end of the file";
  f = Build({{"A", 1, {2, 0, 0}, two}});
  CHECK(Refusal(f) == "read");
  f.pop_back();
  CHECK(Refusal(f) == past);
  f = Head(1);
  PutEntry(f, "A", 1, {0x20, 0, 0}, 0xFFFFFFF0u, 0x80);
  CHECK(Refusal(With(f, 64)) == past);
  // a name that fills its place
  CHECK(Refusal(Build({{std::string(24, 'A'), 1, {1, 0, 0}, one}})) == "read");
}

void TestCutAnywhere() {
  const Bytes file = Sample();
  for (size_t n = 0; n < file.size(); ++n) {
    std::string error;
    CHECK(!ParseMotion(Bytes(file.begin(), file.begin() + ptrdiff_t(n)), &error).has_value());
    CHECK(!error.empty());
  }
}

// Every bit of the header and the list turned over, and every byte of them made 0 and 255: refused with a text, or read
// as another file. Never the same tables again. A read outside the file would go unseen here: the reader works on plain
// pointers, which the hardened vector does not watch. A build with -fsanitize=address would show it.
void TestHeaderBits() {
  const Bytes file = Sample();
  const size_t end = kHead + kEntry * 5;
  int refused = 0, read = 0;
  for (size_t at = 0; at < end; ++at) {
    for (int k = 0; k < 10; ++k) {
      Bytes changed = file;
      changed[at] = k < 8 ? uint8_t(changed[at] ^ (1u << k)) : k == 8 ? uint8_t(0) : uint8_t(255);
      if (changed == file) continue;
      std::string error;
      const auto m = ParseMotion(changed, &error);
      if (m) {
        ++read;
        CHECK(!HoldsTheSample(*m) || at < kHead + kEntry);  // the empty table may change its name or type
      } else {
        ++refused;
        CHECK(!error.empty());
      }
    }
  }
  CHECK(refused > 1000);
  CHECK(read > 0);
}

void TestStageContentFingerprint() {
  const Bytes dat = {0x44, 0x32, 0x55, 0x43, 0x00, 0x01, 0x02, 0x03};
  const Bytes motion = Sample();
  Bytes combined = dat;
  combined.insert(combined.end(), motion.begin(), motion.end());
  const auto expected = doa4::Sha256(combined);
  const auto got = doa4::doa2u_stages::ComputeStageContentFingerprint(dat, motion);
  CHECK(got == expected);
  CHECK(Hex(got).size() == 64u);
  // Order matters: stage_dat.bin MUST precede motion.bin to match manifest.txt (tools/doa2u_importer/stages/run.py).
  CHECK(got != doa4::doa2u_stages::ComputeStageContentFingerprint(motion, dat));
  // Empty inputs hash cleanly via streaming Sha256Hasher.
  CHECK(doa4::doa2u_stages::ComputeStageContentFingerprint({}, {}) == doa4::Sha256({}));
  CHECK(doa4::doa2u_stages::IsCanonicalStageName("frozen_peaks"));
  CHECK(doa4::doa2u_stages::IsCanonicalStageName("new_zack_island"));
  CHECK(doa4::doa2u_stages::IsCanonicalStageName("aquarium"));
  CHECK(!doa4::doa2u_stages::IsCanonicalStageName("01_frozen_peaks"));
  CHECK(!doa4::doa2u_stages::IsCanonicalStageName("custom_dev_stage"));
}

}  // namespace

int main() {
  TestSample();
  TestDamage();
  TestCutAnywhere();
  TestHeaderBits();
  TestStageContentFingerprint();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
