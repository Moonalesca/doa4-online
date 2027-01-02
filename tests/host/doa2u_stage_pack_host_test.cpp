// Host test for src/doa4_doa2u_stage_pack.h: a packed stage file reads back byte for byte at every offset, from several
// threads at once, and a damaged or cut-off pack is refused instead of handing wrong bytes to the game.
//
// With arguments (PACK ORIGINAL ...) it also compares real packs from tools/doa2u_stage_pack.py with their originals.
#include "../../src/doa4_doa2u_stage_pack.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

using doa4::afs::FileSource;
using doa4::afs::MemorySource;
using doa4::doa2u_stages::PackedSource;
using Bytes = std::vector<uint8_t>;

namespace {

int checks = 0;
int failures = 0;

#define CHECK(expr)                                               \
  do {                                                            \
    ++checks;                                                     \
    if (!(expr)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
      ++failures;                                                 \
    }                                                             \
  } while (0)

void Le32(Bytes& b, size_t at, uint32_t v) {
  for (int i = 0; i < 4; ++i) b[at + i] = uint8_t(v >> (8 * i));
}

void Seal(Bytes& p, uint32_t count) {
  Le32(p, 24, 0);
  Le32(p, 24, uint32_t(mz_crc32(0, p.data(), 0x1C + count * 12)));
}

// Written from the format's description, one layout for all blocks. `stored` keeps the blocks unzipped.
Bytes Pack(const Bytes& data, uint32_t block, uint32_t layout, bool stored = false) {
  static const std::vector<std::vector<int>> widths = {{}, {1, 1, 1, 1}, {2, 2, 2, 2}, {4, 4}, {2, 6, 4, 4}};
  const uint32_t count = uint32_t((data.size() + block - 1) / block);
  Bytes p(0x1C + count * 12);
  std::memcpy(p.data(), "D2SP", 4);
  Le32(p, 4, 1);
  Le32(p, 8, block);
  Le32(p, 12, count);
  Le32(p, 16, uint32_t(data.size()));
  for (uint32_t i = 0; i < count; ++i) {
    const Bytes b(data.begin() + i * block, data.begin() + std::min<size_t>(data.size(), size_t(i + 1) * block));
    Bytes m;
    int rec = 0;
    for (int w : widths[layout]) rec += w;
    const size_t whole = rec ? b.size() / rec * rec : 0;
    int col = 0;
    for (int w : widths[layout]) {
      for (size_t r = 0; r < whole; r += rec) m.insert(m.end(), b.begin() + r + col, b.begin() + r + col + w);
      col += w;
    }
    m.insert(m.end(), b.begin() + whole, b.end());
    mz_ulong n = mz_compressBound(mz_ulong(m.size()));
    Bytes z(n);
    mz_compress2(z.data(), &n, m.data(), mz_ulong(m.size()), 6);
    z.resize(n);
    if (stored || z.size() >= m.size()) z = m;
    Le32(p, 0x1C + i * 12, uint32_t(z.size()));
    Le32(p, 0x20 + i * 12, uint32_t(mz_crc32(0, b.data(), b.size())));
    Le32(p, 0x24 + i * 12, layout);
    p.insert(p.end(), z.begin(), z.end());
  }
  Seal(p, count);
  return p;
}

std::shared_ptr<PackedSource> Open(Bytes p) { return PackedSource::Open(std::make_shared<MemorySource>(std::move(p))); }

// Packs well in columns, never repeats a whole record, and every byte's place shows.
Bytes Picture(size_t n) {
  Bytes b(n);
  uint32_t x = 1;
  for (size_t i = 0; i < n; ++i) {
    x = x * 1103515245u + 12345u;
    b[i] = uint8_t((i % 16) * 16 + ((x >> 16) & 7));
  }
  return b;
}

void ReadsBackEverywhere() {
  constexpr uint32_t kB = 1000;  // not a multiple of any record
  for (uint32_t layout = 0; layout < PackedSource::kLayouts.size(); ++layout) {
    for (size_t size : {size_t(1), size_t(7), size_t(999), size_t(1000), size_t(1001), size_t(4321)}) {
      for (bool stored : {false, true}) {
        const Bytes d = Picture(size);
        auto s = Open(Pack(d, kB, layout, stored));
        CHECK(s && s->size() == size);
        if (!s) continue;
        Bytes all(size);
        CHECK(s->Read(0, all.data(), size) && all == d);
        bool same = true;
        for (size_t at = 0; at < size; at += 37) {
          for (size_t n : {size_t(1), size_t(64), size_t(1100), size_t(2500)}) {
            const size_t take = std::min(n, size - at);
            Bytes part(take);
            same = same && s->Read(at, part.data(), take) && std::equal(part.begin(), part.end(), d.begin() + at);
          }
        }
        CHECK(same);
        uint8_t one = 0;
        CHECK(s->Read(size, &one, 0) && !s->Read(size, &one, 1) && !s->Read(size + 1, &one, 0) &&
              !s->Read(~uint64_t(0), &one, 2));
      }
    }
  }
}

void ReadsFromSeveralThreads() {
  const Bytes d = Picture(200000);
  auto s = Open(Pack(d, 4096, 4));
  std::atomic<int> bad{0};
  std::vector<std::thread> t;
  for (int k = 0; k < 4; ++k) {
    t.emplace_back([&, k] {
      Bytes part(5000);
      for (int i = 0; i < 2000; ++i) {
        const size_t at = size_t(i * 7919 + k * 50021) % (d.size() - part.size());
        if (!s->Read(at, part.data(), part.size()) || !std::equal(part.begin(), part.end(), d.begin() + at)) ++bad;
      }
    });
  }
  for (auto& x : t) x.join();
  CHECK(bad == 0);
}

void RefusesDamage() {
  const Bytes d = Picture(10000);
  const Bytes good = Pack(d, 4096, 3);
  CHECK(Open(good) != nullptr);
  const size_t blocks_at = 0x1C + 3 * 12;
  bool refused = true;
  for (size_t i = 0; i < blocks_at; ++i) {
    Bytes p = good;
    p[i] ^= 1;
    refused = refused && !Open(p);
  }
  CHECK(refused);  // any one bit of the header or table
  int wrong = 0;
  for (size_t i = blocks_at; i < good.size(); i += 11) {
    Bytes p = good, all(d.size());
    p[i] ^= 0x10;
    auto s = Open(p);
    if (s && s->Read(0, all.data(), all.size()) && all != d) ++wrong;
  }
  CHECK(wrong == 0);  // a damaged block: no bytes rather than wrong ones
  Bytes stored = Pack(d, 4096, 0, true), all(d.size());
  stored[blocks_at + 5] ^= 1;
  auto s = Open(stored);
  CHECK(s && !s->Read(0, all.data(), 100) && !s->Read(0, all.data(), 100) && s->Read(5000, all.data(), 100));
  // blocks 0 and 1 are kept, damaged block 2 pushes one out: what was kept there must not come back as wrong bytes
  Bytes last = Pack(d, 4096, 0, true);
  last.back() ^= 1;
  s = Open(last);
  uint8_t was[2] = {};
  CHECK(s && s->Read(0, was, 1) && s->Read(4096, was + 1, 1) && !s->Read(9000, all.data(), 1));
  CHECK(s->Read(0, was, 1) && was[0] == d[0] && s->Read(4096, was + 1, 1) && was[1] == d[4096]);
  CHECK(!s->Read(1, was, ~size_t(0)));  // the end must not wrap round
  Bytes cut = good;
  cut.pop_back();
  CHECK(!Open(cut));
  Bytes more = good;
  more.push_back(0);
  CHECK(!Open(more));
  CHECK(!Open(Bytes(good.begin(), good.begin() + 20)) && !Open({}) && !PackedSource::Open(nullptr));
  // A table of blocks longer than the file is refused by the header alone. Its memory would be 1.6 GB here.
  struct Counted final : doa4::afs::Source {
    Bytes b;
    mutable int reads = 0;
    uint64_t size() const override { return b.size(); }
    bool Read(uint64_t offset, void* dst, size_t n) const override {
      ++reads;
      if (offset > b.size() || n > b.size() - offset) return false;
      std::memcpy(dst, b.data() + offset, n);
      return true;
    }
  };
  const auto many = std::make_shared<Counted>();
  many->b.assign(good.begin(), good.begin() + 0x1C);
  const uint32_t most = uint32_t(doa4::afs::kEntryLimit - 1u);
  for (uint32_t i = 0; i < 4u; ++i) {
    many->b[8 + i] = i == 0 ? 1 : 0;
    many->b[12 + i] = many->b[16 + i] = uint8_t(most >> (8 * i));
    many->b[20 + i] = 0;
  }
  CHECK(!PackedSource::Open(many));
  CHECK(many->reads == 1);

  // sealed again, so only the value itself is wrong
  const auto sealed = [&](size_t at, uint32_t v) {
    Bytes p = good;
    Le32(p, at, v);
    Seal(p, 3);
    return Open(p);
  };
  CHECK(sealed(4, 1) != nullptr);
  CHECK(!sealed(4, 2) && !sealed(8, 0) && !sealed(8, 8192) && !sealed(8, 0x40000000) && !sealed(16, 0) && !sealed(16, 20000));
  CHECK(!sealed(20, 1) && !sealed(0x24, 5) && !sealed(0x1C, 0) && !sealed(0x1C, 4097));
}

void RealFile(const char* pack, const char* original) {
  using Clock = std::chrono::steady_clock;
  auto file = FileSource::Open(pack);
  auto plain = FileSource::Open(original);
  auto s = PackedSource::Open(file);
  CHECK(s && plain && s->size() == plain->size());
  if (!s || !plain) return;
  Bytes a(s->size()), b(a.size());
  const auto t0 = Clock::now();
  for (size_t at = 0; at < a.size(); at += 65536) CHECK(s->Read(at, a.data() + at, std::min<size_t>(65536, a.size() - at)));
  const double ms = std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
  CHECK(plain->Read(0, b.data(), b.size()) && a == b);
  std::printf("%s: %llu -> %llu bytes, %s, unpacked in %.0f ms\n", pack, (unsigned long long)b.size(),
              (unsigned long long)file->size(), a == b ? "identical" : "DIFFERENT", ms);
}

}  // namespace

int main(int argc, char** argv) {
  ReadsBackEverywhere();
  ReadsFromSeveralThreads();
  RefusesDamage();
  for (int i = 1; i + 1 < argc; i += 2) RealFile(argv[i], argv[i + 1]);
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
