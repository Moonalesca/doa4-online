// Host test of the guest call chain (src/rollback/rb_chain.h, plan T12 Step 1(a), ruling H12(a)). Built by
// run_rb_chain_test.bat with clang-cl, no CMake, no SDK. The stack is hand-built big-endian guest memory read through
// the ReadBe32 seam; the reader logs every address it is asked for, so a walk that reads outside the stack's [lo, hi)
// or at an unaligned address shows even where its chain happens to come out equal.

#include "../../src/rollback/rb_chain.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <map>
#include <set>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;

static void Check(const char* name, bool ok) {
  ++g_checks;
  if (!ok) ++g_failures;
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", name);
  std::fflush(stdout);
}

namespace {

using doa4::rb::GuestCallChain;

// The stack under test: [kLo, kHi). The fixture memory reaches 0x100 bytes past each end, so a walk that leaves the
// stack finds words there (and the read log shows it went).
constexpr uint32_t kLo = 0x70000000u;
constexpr uint32_t kHi = 0x70001000u;
constexpr uint32_t kMemLo = kLo - 0x100u;
constexpr uint32_t kMemHi = kHi + 0x100u;
constexpr uint32_t kLr = 0x82793120u;  // a return address inside sub_827930E0
constexpr uint32_t kSentinel = 0xDEADBEEFu;
constexpr size_t kOut = 20;

std::vector<uint8_t> g_mem(kMemHi - kMemLo, 0);
std::set<uint32_t> g_unreadable;  // word addresses whose read fails
std::vector<uint32_t> g_reads;   // every address asked for, in order
uint32_t g_poison = 0;           // what a failed read leaves in *out (a reader may write before it fails)

bool ReadFixture(uint32_t a, uint32_t* out) {
  g_reads.push_back(a);
  if (g_unreadable.count(a)) {
    *out = g_poison;  // a plausible value: a walk that ignores the failure goes on with it
    return false;
  }
  if (a < kMemLo || a > kMemHi - 4) return false;
  const uint8_t* p = &g_mem[a - kMemLo];
  *out = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  return true;
}

void PutBe(uint32_t a, uint32_t v) {
  uint8_t* p = &g_mem[a - kMemLo];
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t(v >> 16);
  p[2] = uint8_t(v >> 8);
  p[3] = uint8_t(v);
}

void PutLe(uint32_t a, uint32_t v) {
  uint8_t* p = &g_mem[a - kMemLo];
  p[0] = uint8_t(v);
  p[1] = uint8_t(v >> 8);
  p[2] = uint8_t(v >> 16);
  p[3] = uint8_t(v >> 24);
}

void Clear() {
  for (auto& b : g_mem) b = 0;
  g_unreadable.clear();
  g_poison = 0;
}

// Three frames from sp0 = kLo + 0x100: back pointers +0x200, +0x300, +0x400 (then 0), saved LRs at bp - 8.
constexpr uint32_t kSp0 = kLo + 0x100u;
constexpr uint32_t kRa1 = 0x82300010u, kRa2 = 0x82400020u, kRa3 = 0x82500030u;

void ThreeFrames(void (*put)(uint32_t, uint32_t)) {
  Clear();
  put(kLo + 0x100u, kLo + 0x200u);
  put(kLo + 0x1F8u, kRa1);
  put(kLo + 0x200u, kLo + 0x300u);
  put(kLo + 0x2F8u, kRa2);
  put(kLo + 0x300u, kLo + 0x400u);
  put(kLo + 0x3F8u, kRa3);
  put(kLo + 0x400u, 0u);
}

struct Walked {
  size_t n = 0;
  uint32_t out[kOut];
  bool reads_inside = true;   // every read address in [kLo, kHi)
  bool reads_aligned = true;  // every read address 4-aligned
};

Walked Walk(uint32_t r1, size_t max = 16, uint32_t lr = kLr, doa4::rb::ReadBe32 read = &ReadFixture) {
  Walked w;
  for (auto& v : w.out) v = kSentinel;
  g_reads.clear();
  w.n = GuestCallChain(read, lr, r1, kLo, kHi, w.out, max);
  for (uint32_t a : g_reads) {
    if (a < kLo || a >= kHi) w.reads_inside = false;
    if (a & 3u) w.reads_aligned = false;
  }
  return w;
}

bool Is(const Walked& w, std::initializer_list<uint32_t> want) {
  if (w.n != want.size()) return false;
  size_t i = 0;
  for (uint32_t v : want) {
    if (w.out[i++] != v) return false;
  }
  return w.out[w.n < kOut ? w.n : kOut - 1] == kSentinel || w.n >= kOut;
}

void TestThreeFrames() {
  std::printf("group: a three-frame chain\n");
  ThreeFrames(&PutBe);
  const Walked w = Walk(kSp0);
  Check("three frames: lr then the three saved LRs, nothing written past n", Is(w, {kLr, kRa1, kRa2, kRa3}));
  Check("three frames: every read inside [lo, hi) and aligned", w.reads_inside && w.reads_aligned);
}

void TestBackPointerStops() {
  std::printf("group: back pointer stops\n");
  {
    ThreeFrames(&PutBe);
    PutBe(kSp0, 0u);
    const Walked w = Walk(kSp0);
    Check("bp == 0 at the first frame: lr alone", Is(w, {kLr}));
  }
  {
    // A back pointer equal to its frame: a walk without "bp <= sp" would loop on frame 2 and repeat kRa2... until max.
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x200u, kLo + 0x200u);
    const Walked w = Walk(kSp0);
    Check("bp == sp (not above the frame): stops after frame 1 (NOT a repeated kRa2 up to max)", Is(w, {kLr, kRa1}));
  }
  {
    // A back pointer below its frame, with a valid-looking frame there.
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x200u, kLo + 0x180u);
    PutBe(kLo + 0x178u, 0x82600010u);
    const Walked w = Walk(kSp0);
    Check("bp < sp: stops after frame 1 (NOT 0x82600010 from the lower frame)", Is(w, {kLr, kRa1}));
  }
  {
    // A back pointer at hi, with a code address at hi - 8: a walk without "bp >= hi" takes it.
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x300u, kHi);
    PutBe(kHi - 8u, 0x82600040u);
    const Walked w = Walk(kSp0);
    Check("bp == hi: stops after frame 2 (NOT 0x82600040 from hi - 8)", Is(w, {kLr, kRa1, kRa2}));
    Check("bp == hi: every read inside [lo, hi)", w.reads_inside);
  }
  {
    // The last accepted back pointer, hi - 4: its saved LR at hi - 12 is taken.
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x300u, kHi - 4u);
    PutBe(kHi - 12u, 0x82600050u);
    PutBe(kHi - 4u, 0u);
    const Walked w = Walk(kSp0);
    Check("bp == hi - 4 (last accepted): its saved LR is taken", Is(w, {kLr, kRa1, kRa2, 0x82600050u}));
  }
  {
    // sp = lo and bp = lo + 4: bp - 8 = lo - 4 lies below the stack (a code address waits there).
    Clear();
    PutBe(kLo, kLo + 4u);
    PutBe(kLo - 4u, 0x82600060u);
    const Walked w = Walk(kLo);
    Check("bp = lo + 4 (bp - 8 below lo): lr alone (NOT 0x82600060 read at lo - 4)", Is(w, {kLr}));
    Check("bp = lo + 4: every read inside [lo, hi)", w.reads_inside);
  }
  {
    // sp = lo + 4 and bp = lo + 8: bp - 8 = lo, the first accepted saved-LR slot.
    Clear();
    PutBe(kLo, 0x82600070u);
    PutBe(kLo + 4u, kLo + 8u);
    PutBe(kLo + 8u, 0u);
    const Walked w = Walk(kLo + 4u);
    Check("bp = lo + 8 (bp - 8 == lo, accepted): its saved LR is taken", Is(w, {kLr, 0x82600070u}));
  }
  {
    // A back pointer not 4-aligned; the bytes at bp - 8 spell a code address.
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x200u, kLo + 0x302u);
    PutBe(kLo + 0x2FAu, 0x82600011u);
    const Walked w = Walk(kSp0);
    Check("bp not 4-aligned: stops after frame 1", Is(w, {kLr, kRa1}));
    Check("bp not 4-aligned: every read aligned", w.reads_aligned);
  }
}

void TestUnreadable() {
  std::printf("group: unreadable words\n");
  {
    // The failed read leaves a code address behind: a walk that ignores the failure takes it.
    ThreeFrames(&PutBe);
    g_unreadable.insert(kLo + 0x2F8u);
    g_poison = 0x82600099u;
    const Walked w = Walk(kSp0);
    Check("saved LR of frame 2 unreadable: stops after frame 1 (NOT the value the failed read left)", Is(w, {kLr, kRa1}));
  }
  {
    // The failed read leaves a valid next back pointer behind (frame 3's): a walk that ignores the failure goes on.
    ThreeFrames(&PutBe);
    g_unreadable.insert(kLo + 0x200u);
    g_poison = kLo + 0x300u;
    const Walked w = Walk(kSp0);
    Check("back pointer of frame 2 unreadable: stops after frame 1 (NOT the value the failed read left)", Is(w, {kLr, kRa1}));
  }
}

void TestReturnAddressRange() {
  std::printf("group: return address range\n");
  {
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x2F8u, 0x84000000u);
    Check("ra == 0x84000000 (first refused above): stops after frame 1", Is(Walk(kSp0), {kLr, kRa1}));
  }
  {
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x2F8u, 0x81FFFFFCu);
    Check("ra == 0x81FFFFFC (first refused below): stops after frame 1", Is(Walk(kSp0), {kLr, kRa1}));
  }
  {
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x2F8u, 0x83FFFFFCu);
    Check("ra == 0x83FFFFFC (last accepted): kept", Is(Walk(kSp0), {kLr, kRa1, 0x83FFFFFCu, kRa3}));
  }
  {
    ThreeFrames(&PutBe);
    PutBe(kLo + 0x2F8u, 0x82000000u);
    Check("ra == 0x82000000 (first accepted): kept", Is(Walk(kSp0), {kLr, kRa1, 0x82000000u, kRa3}));
  }
}

void TestStartOutside() {
  std::printf("group: r1 outside [lo, hi)\n");
  {
    // r1 below lo, with a frame there that would lead into the three-frame chain.
    ThreeFrames(&PutBe);
    PutBe(kLo - 0x10u, kSp0);
    PutBe(kSp0 - 8u, 0x82600090u);
    const Walked w = Walk(kLo - 0x10u);
    Check("r1 below lo: lr alone (NOT a walk into the stack)", Is(w, {kLr}));
    Check("r1 below lo: nothing read", g_reads.empty());
  }
  {
    ThreeFrames(&PutBe);
    PutBe(kHi, kHi + 0x10u);
    const Walked w = Walk(kHi);
    Check("r1 == hi: lr alone", Is(w, {kLr}));
    Check("r1 == hi: nothing read", g_reads.empty());
  }
  {
    // r1 == lo is inside: the walk runs (the stack's first word holds a back pointer into the chain).
    ThreeFrames(&PutBe);
    PutBe(kLo, kSp0);
    PutBe(kSp0 - 8u, 0x82600091u);
    Check("r1 == lo (first accepted): walks", Is(Walk(kLo), {kLr, 0x82600091u, kRa1, kRa2, kRa3}));
  }
}

void TestMax() {
  std::printf("group: max\n");
  ThreeFrames(&PutBe);
  Check("max 3: three entries, out[3] untouched", Is(Walk(kSp0, 3), {kLr, kRa1, kRa2}));
  Check("max 1: lr alone", Is(Walk(kSp0, 1), {kLr}));
  const Walked w = Walk(kSp0, 0);
  Check("max 0: nothing written", w.n == 0 && w.out[0] == kSentinel);
  Check("max 16 on three frames: four entries", Walk(kSp0, 16).n == 4);
}

void TestLrAlways() {
  std::printf("group: out[0] = lr\n");
  ThreeFrames(&PutBe);
  Check("lr 0 is still out[0]", Walk(kSp0, 16, 0u).out[0] == 0u);
  Check("lr outside the code range is still out[0]", Walk(kSp0, 16, 0x12345678u).out[0] == 0x12345678u);
  const Walked w = Walk(kSp0, 16, kLr, nullptr);
  Check("null reader: lr alone", Is(w, {kLr}));
}

void TestByteOrder() {
  std::printf("group: byte order control\n");
  ThreeFrames(&PutLe);
  const Walked w = Walk(kSp0);
  // Read big-endian, the little-endian back pointer 0x70000200 is 0x00020070: below sp, so the walk stops at once.
  Check("little-endian copy: lr alone (NOT the big-endian chain)", Is(w, {kLr}) && !Is(w, {kLr, kRa1, kRa2, kRa3}));
}

// ---- StackBounds and HookCallChain (T12 fix 1, ruling K4; review M2) ---------------------------------------------------
// Guest words by address, read through the ReadBe32 seam. This reader refuses nothing it holds (unaligned or low
// addresses included), so the KTHREAD and fiber-record word checks are StackBounds' own.
std::map<uint32_t, uint32_t> g_words;
std::vector<uint32_t> g_word_reads;

bool ReadWords(uint32_t a, uint32_t* out) {
  g_word_reads.push_back(a);
  auto it = g_words.find(a);
  if (it == g_words.end()) return false;
  *out = it->second;
  return true;
}

constexpr uint32_t kR13 = 0x7FFF0000u;         // the PCR
constexpr uint32_t kKthread = 0x7FFE0000u;     // [r13 + 256]
constexpr uint32_t kThreadLimit = 0x70000000u; // [KTHREAD + 0x60], the stack's low end
constexpr uint32_t kThreadBase = 0x70010000u;  // [KTHREAD + 0x5C], its high end
constexpr uint32_t kRec = 0x7FFD0000u;         // [KTHREAD + 0x164], the current fiber's record
constexpr uint32_t kFiberLo = 0x71000000u;     // [rec + 12]
constexpr uint32_t kFiberHi = 0x71010000u;     // [rec + 4]

// A KTHREAD at kthread whose thread stack is [kThreadLimit, kThreadBase) and whose fiber record is kRec.
void PutThread(uint32_t kthread) {
  g_words[kthread + 0x5Cu] = kThreadBase;
  g_words[kthread + 0x60u] = kThreadLimit;
  g_words[kthread + 0x164u] = kRec;
}

void ThreadFixture() {
  g_words.clear();
  g_words[kR13 + 256u] = kKthread;
  PutThread(kKthread);
  g_words[kRec + 12u] = kFiberLo;
  g_words[kRec + 4u] = kFiberHi;
}

struct Bounds {
  bool ok = false;
  uint32_t lo = 0xDEADBEEFu, hi = 0xDEADBEEFu;
};

Bounds BoundsAt(uint32_t r1) {
  Bounds b;
  g_word_reads.clear();
  b.ok = doa4::rb::StackBounds(&ReadWords, kR13, r1, &b.lo, &b.hi);
  return b;
}

void TestStackBounds() {
  std::printf("group: stack bounds\n");
  ThreadFixture();
  {
    const Bounds b = BoundsAt(0x70008000u);
    Check("r1 in the thread stack: [KTHREAD+0x60, KTHREAD+0x5C) (NOT +0x5C/+0x60 swapped)",
          b.ok && b.lo == kThreadLimit && b.hi == kThreadBase);
  }
  {
    const Bounds b = BoundsAt(kThreadLimit);
    Check("r1 == the thread stack's limit (first accepted): the thread stack", b.ok && b.lo == kThreadLimit);
  }
  {
    const Bounds b = BoundsAt(0x71008000u);
    Check("r1 outside the thread stack, inside the fiber record's: [rec+12, rec+4) (NOT [rec+4]/[rec+12] swapped)",
          b.ok && b.lo == kFiberLo && b.hi == kFiberHi);
  }
  {
    const Bounds b = BoundsAt(kThreadBase);
    Check("r1 == the thread stack's base (exclusive) and outside the fiber's: none", !b.ok);
  }
  {
    const Bounds b = BoundsAt(0x72000000u);
    Check("r1 outside both stacks: none, lo and hi untouched", !b.ok && b.lo == 0xDEADBEEFu && b.hi == 0xDEADBEEFu);
  }
  {
    ThreadFixture();
    g_words[kRec + 4u] = kFiberLo;  // an empty fiber range
    Check("a fiber record with lo == hi: none", !BoundsAt(0x71000000u).ok);
  }
  {
    ThreadFixture();
    g_words[kKthread + 0x164u] = 0u;
    Check("no fiber (word 0) and r1 outside the thread stack: none", !BoundsAt(0x71008000u).ok);
  }
  {
    // A KTHREAD word that is not 4-aligned, with a whole thread laid out at it: StackBounds refuses the word itself.
    ThreadFixture();
    g_words[kR13 + 256u] = kKthread + 2u;
    PutThread(kKthread + 2u);
    Check("KTHREAD word not 4-aligned: none (NOT the stack laid out at it)", !BoundsAt(0x70008000u).ok);
  }
  {
    // A KTHREAD word in the first 64 KiB (a null pointer's page), whose +0x5C and +0x60 lie above 0x10000.
    ThreadFixture();
    g_words[kR13 + 256u] = 0xFFF0u;
    PutThread(0xFFF0u);
    Check("KTHREAD word below 0x10000 (0xFFF0): none (NOT the stack laid out at it)", !BoundsAt(0x70008000u).ok);
  }
  {
    ThreadFixture();
    g_words[kKthread + 0x164u] = kRec + 2u;
    g_words[kRec + 2u + 12u] = kFiberLo;
    g_words[kRec + 2u + 4u] = kFiberHi;
    Check("fiber record word not 4-aligned: none", !BoundsAt(0x71008000u).ok);
  }
  {
    ThreadFixture();
    g_words.erase(kR13 + 256u);
    Check("[r13 + 256] unreadable: none", !BoundsAt(0x70008000u).ok);
  }
  {
    // The control: the same thread, KTHREAD word good, gives the stack (so the refusals above are the word checks).
    ThreadFixture();
    Check("control: the same fixture with a good KTHREAD word gives the thread stack", BoundsAt(0x70008000u).ok);
  }
}

void TestHookCallChain() {
  std::printf("group: hook call chain\n");
  using doa4::rb::HookCallChain;
  using doa4::rb::kChainMax;
  // 20 frames in the thread stack from r1 = limit + 0x100, 0x40 apart, each saved LR at bp - 8.
  ThreadFixture();
  const uint32_t r1 = kThreadLimit + 0x100u;
  for (uint32_t i = 0; i < 20; ++i) {
    const uint32_t sp = r1 + i * 0x40u, bp = sp + 0x40u;
    g_words[sp] = bp;
    g_words[bp - 8u] = 0x82300000u + i * 4u;
  }
  g_words[r1 + 20u * 0x40u] = 0u;
  uint32_t out[32];
  const size_t n = HookCallChain(&ReadWords, kLr, r1, kR13, out, kChainMax);
  Check("hook chain in the thread stack: lr plus 16 frames (kChainMax 17, theirs' depth), in order",
        n == 17 && out[0] == kLr && out[1] == 0x82300000u && out[16] == 0x8230003Cu);
  g_word_reads.clear();
  const size_t m = HookCallChain(&ReadWords, kLr, 0x72000000u, kR13, out, kChainMax);
  bool stack_read = false;
  for (uint32_t a : g_word_reads) stack_read = stack_read || (a >= kThreadLimit && a < kFiberHi);
  Check("hook chain with r1 outside both stacks: lr alone, no stack word read", m == 1 && out[0] == kLr && !stack_read);
}

}  // namespace

int main() {
  TestThreeFrames();
  TestBackPointerStops();
  TestUnreadable();
  TestReturnAddressRange();
  TestStartOutside();
  TestMax();
  TestLrAlways();
  TestByteOrder();
  TestStackBounds();
  TestHookCallChain();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
