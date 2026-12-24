// The ranking board screens' hooks (real online M1 B3, Task 5; rulings R317-R323, R337-R341). The game build only; the
// addresses, the reasons and the pure rules: rp_board_ui.h (host-tested). Under online (rp_live.h BoardHoldsOn) a board
// create waits on the stand-in's hold list until the server's page lands; these hooks make the game's two board
// screens show the game's OWN "Downloading rankings..." after 500 ms instead of 5000 ms (P1 on S, P3 on W's wait
// screen), show our failure text when the stand-in failed a board request (P2 on S, W's failure on W's error dialog),
// and drop a hold when the game resets its request object (RESET, unconditional, R322).
//
// Every original always runs. Every guest read goes through Read32 / Read8 below (the mapped-range check of rp_live.cpp
// Mapped, :302-313: Memory::LookupHeap and BaseHeap::QueryRangeAccess): an unreadable address skips that action. The
// only guest writes are S+8, WB+40, S+92 and the failure text's own block (R338). A hook takes no stand-in lock itself:
// it calls BoardHoldsOn, BoardFailedTake and BoardDropHold (each locks inside), rp::LogLine (rp_switch.h:138, the log
// the other rp_live hooks write) and the guest functions named below (R339).
//
// Guest calls from a hook (tick, message push, pop, close) keep r3..r10 and lr: each is set for the call and put
// back after it, so the original (before) or the hooked function's caller (after) sees the registers it had. The tick is
// read through sub_82790138, the entry the game's own calls reach (np_det.cpp:387 hooks it under np's clock, so that
// clock is seen alike), only after the cheap filters pass, with lr set to the hooked function's own entry address (P1:
// 0x824BF090, P3: 0x824AAA18; never a return address, and np_det's SpinRead keys on lr, so the game's own call sites
// keep their own counts).
//
// Evidence (R341, R323): "board ui: <reset drop|loading early|failure text|W loading|W failure> @<overlapped 8 hex>"
// when a hook acts (M1 U16b-1, R358: also "W no world", W's dialog given the no-world text for a vote-totals board's
// mark, and "no world on S refused", such a mark taken by S, which shows no text for it); each is bounded by its
// mechanism to once per request per wait (a hold is dropped once; an adjusted start is >= 5000 ms old, so the gate is
// false until the game stores a new start; a failed mark is taken once). Each
// hook's first action writes once "board ui: <hook> thread 0x<n>" (rp_live.h CurrentThreadNumber), beside the frame
// step's "boards: frame step thread 0x<n>" (rp_live.cpp BoardStep).
//
// Threads: S's step and W's wait screen are screen code reached through tables (Task 0 recon Q1: INFERRED main thread);
// P2's state (g_fail) is kept for the one static S without a lock on that inference, which the thread lines check.

#include <atomic>
#include <cstdint>
#include <optional>

#include <rex/kernel/heap.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "../doa4_sdk.h"
#include "rp_board_ui.h"
#include "rp_live.h"
#include "rp_switch.h"
#include "rpo_max_ping_hooks.h"

REX_EXTERN(__imp__sub_8243EF68);  // RESET: the request object's reset (recomp.11.cpp:54230), r3 = O
REX_EXTERN(__imp__sub_824BF090);  // S's per-frame step (recomp.16.cpp:13634), r3 = its argument (kept for the original)
REX_EXTERN(__imp__sub_824AAA18);  // the wait screens' waiting method (recomp.15.cpp:38880), r3 = WB
REX_EXTERN(__imp__sub_824AAB58);  // the board wait screen's error method (recomp.15.cpp:39071), r3 = WB
REX_EXTERN(__imp__sub_823B2578);  // the game's dialog (called by sub_824AAB58 at recomp.15.cpp:39180), r6 = its text
REX_EXTERN(sub_82790138);  // GetTickCount: r3 = ms (np_det.cpp:387's hook when linked; the generated weak one if not)
REX_EXTERN(sub_823B26D8);  // the message push (r3 1, r4 10, r5 text, r6 0, r7 0: recomp.16.cpp:14163-14177)
REX_EXTERN(sub_823B29B8);  // the message pop (r3 0: recomp.16.cpp:13793-13797)
REX_EXTERN(sub_823B3570);  // fix 3: the message close (no argument, returns r3 = 1: recomp.7.cpp:24335-24358)

namespace {
namespace ui = doa4::rp::board_ui;
namespace live = doa4::rp::live;
namespace fail = doa4::rp::board_fail;  // M1 U16b-1 (R358): the failed mark's kind

constexpr uint32_t kLrS = 0x824BF090;  // the lr our guest calls from the S hook carry (sub_824BF090's entry)
constexpr uint32_t kLrW = 0x824AAA18;  // ... from the W wait hook (sub_824AAA18's entry)

rex::kernel::GuestAddressSpace* Mem() { return doa4::sdk::GuestSpace(); }

// rp_live.cpp Mapped: `size` bytes at `address` are guest memory with at least `access`.
bool Mapped(uint32_t address, uint32_t size, rex::memory::PageAccess access) {
  rex::kernel::GuestAddressSpace* memory = Mem();
  if (!memory || size == 0 || uint64_t(address) + size - 1 > 0xFFFFFFFFull) return false;
  rex::kernel::BaseHeap* heap = memory->LookupHeap(address);
  if (!heap || heap != memory->LookupHeap(address + size - 1)) return false;
  const rex::memory::PageAccess got = heap->QueryRangeAccess(address, address + size - 1);
  if (access == rex::memory::PageAccess::kReadWrite) return got == rex::memory::PageAccess::kReadWrite;
  return got != rex::memory::PageAccess::kNoAccess;
}

std::optional<uint32_t> Read32(uint32_t address) {
  if (!Mapped(address, 4, rex::memory::PageAccess::kReadOnly)) return std::nullopt;
  return rex::memory::load_and_swap<uint32_t>(Mem()->TranslateVirtual<uint8_t*>(address));
}
std::optional<uint16_t> Read16(uint32_t address) {
  if (!Mapped(address, 2, rex::memory::PageAccess::kReadOnly)) return std::nullopt;
  return rex::memory::load_and_swap<uint16_t>(Mem()->TranslateVirtual<uint8_t*>(address));
}
std::optional<uint8_t> Read8(uint32_t address) {
  if (!Mapped(address, 1, rex::memory::PageAccess::kReadOnly)) return std::nullopt;
  return *Mem()->TranslateVirtual<uint8_t*>(address);
}
bool Write32(uint32_t address, uint32_t value) {
  if (!Mapped(address, 4, rex::memory::PageAccess::kReadWrite)) return false;
  rex::memory::store_and_swap<uint32_t>(Mem()->TranslateVirtual<uint8_t*>(address), value);
  return true;
}

// r3..r10 and lr around a guest call made from a hook.
class Kept {
 public:
  explicit Kept(PPCContext& ctx)
      : ctx_(ctx), r3_(ctx.r3), r4_(ctx.r4), r5_(ctx.r5), r6_(ctx.r6), r7_(ctx.r7), r8_(ctx.r8), r9_(ctx.r9),
        r10_(ctx.r10), lr_(ctx.lr) {}
  ~Kept() {
    ctx_.r3 = r3_;
    ctx_.r4 = r4_;
    ctx_.r5 = r5_;
    ctx_.r6 = r6_;
    ctx_.r7 = r7_;
    ctx_.r8 = r8_;
    ctx_.r9 = r9_;
    ctx_.r10 = r10_;
    ctx_.lr = lr_;
  }
  Kept(const Kept&) = delete;
  Kept& operator=(const Kept&) = delete;

 private:
  PPCContext& ctx_;
  PPCRegister r3_, r4_, r5_, r6_, r7_, r8_, r9_, r10_;
  uint64_t lr_;
};

uint32_t Tick(PPCContext& ctx, uint8_t* base, uint32_t lr) {
  Kept kept(ctx);
  ctx.lr = lr;
  sub_82790138(ctx, base);
  return ctx.r3.u32;
}

void Push(PPCContext& ctx, uint8_t* base, uint32_t text) {
  Kept kept(ctx);
  ctx.r3.u64 = 1;
  ctx.r4.u64 = 10;
  ctx.r5.u64 = text;
  ctx.r6.u64 = 0;
  ctx.r7.u64 = 0;
  ctx.lr = kLrS;
  sub_823B26D8(ctx, base);
}

void Pop(PPCContext& ctx, uint8_t* base) {
  Kept kept(ctx);
  ctx.r3.u64 = 0;
  ctx.lr = kLrS;
  sub_823B29B8(ctx, base);
}

// Fix 3 (R345): the close takes no argument and returns r3 = 1; called as Pop is (r3 and lr come back through Kept).
void Close(PPCContext& ctx, uint8_t* base) {
  Kept kept(ctx);
  ctx.lr = kLrS;
  sub_823B3570(ctx, base);
}

// The failure text (R339): one system-heap block (Memory::SystemHeapAlloc, sdk-ro include/rex/system/xmemory.h:547, the
// call rp_live.cpp:583 / :741 / :2091 use), UTF-16BE with its zero terminator, built once at the first take (so before
// the first push), never freed. 0 when no block could be had: then no failure action is taken.
constexpr uint32_t kTextUnits = uint32_t(sizeof(ui::kFailureText) / sizeof(char16_t));  // the terminator included
uint32_t FailureText() {
  static const uint32_t block = [] {
    rex::kernel::GuestAddressSpace* memory = Mem();
    const uint32_t b = memory ? memory->SystemHeapAlloc(kTextUnits * 2) : 0;
    if (b == 0) return uint32_t(0);
    uint8_t* host = memory->TranslateVirtual<uint8_t*>(b);
    for (uint32_t i = 0; i < kTextUnits; ++i) {
      rex::memory::store_and_swap<uint16_t>(host + 2 * i, uint16_t(ui::kFailureText[i]));
    }
    return b;
  }();
  return block;
}

// M1 U16b-1 (R358, G2): W's text for a vote-totals board's mark (kNoWorld), built once like FailureText (at W's first
// no-world take), never freed, with its OWN unit count (kTextUnits sizes the failure text only; TextShown, the S
// path's, keeps it). 0 when no block could be had: then W is not armed and the game's dialog keeps its own words.
constexpr uint32_t kNoWorldUnits = uint32_t(sizeof(ui::kNoWorldText) / sizeof(char16_t));  // the terminator included
uint32_t NoWorldText() {
  static const uint32_t block = [] {
    rex::kernel::GuestAddressSpace* memory = Mem();
    const uint32_t b = memory ? memory->SystemHeapAlloc(kNoWorldUnits * 2) : 0;
    if (b == 0) return uint32_t(0);
    uint8_t* host = memory->TranslateVirtual<uint8_t*>(b);
    for (uint32_t i = 0; i < kNoWorldUnits; ++i) {
      rex::memory::store_and_swap<uint16_t>(host + 2 * i, uint16_t(ui::kNoWorldText[i]));
    }
    return b;
  }();
  return block;
}

// Fix 1 (F4): the push was accepted iff the game's message text (ui::kMessageText, rp_board_ui.h) now equals our block,
// unit by unit with the terminator, both read through Read16. An unreadable unit counts as not equal (refused).
bool TextShown(uint32_t text) {
  for (uint32_t i = 0; i < kTextUnits; ++i) {
    const std::optional<uint16_t> got = Read16(ui::kMessageText + 2 * i);
    const std::optional<uint16_t> want = Read16(text + 2 * i);
    if (!got || !want || *got != *want) return false;
  }
  return true;
}

// Fix 3 (R345): the current message as it stood immediately before our push (kind word, text units through the
// terminator, at most ui::kTextBufferUnits), for the leave frame's "the history slot still holds what our push saved".
struct Snapshot {
  uint32_t kind = 0;
  uint32_t units = 0;  // units held, the terminator included (== kTextBufferUnits when none was found)
  uint16_t text[ui::kTextBufferUnits] = {};
};
// The current message (kind word, text units through the terminator): false when a word or unit is unreadable.
bool ReadMessage(Snapshot& s) {
  const std::optional<uint32_t> kind = Read32(ui::kMessageKind);
  if (!kind) return false;
  s.kind = *kind;
  s.units = 0;
  while (s.units < ui::kTextBufferUnits) {
    const std::optional<uint16_t> unit = Read16(ui::kMessageText + 2 * s.units);
    if (!unit) return false;
    s.text[s.units++] = *unit;
    if (*unit == 0) break;
  }
  return true;
}
// Fix 4 (R346, L22dp): the current message read in S's state-4 call before the original, only when S will pop in that
// call (fix 5, R347 (i): ui::PreTaken, S+12 != 0 or S+16 != 0). A local of the S hook's body: it lives for that one
// call, so a `pre` from an earlier call can never reach a later push.
struct Pre {
  bool taken = false;  // S+0 == 4 and ui::PreTaken(S+12, S+16) before the original
  bool read = false;   // the message was readable (taken but unreadable: the snapshot counts as the same, invalid)
  Snapshot message;
};
// Fix 5 (R347 (ii)): the loading record, the message current right after S's state-3 step pushed its loading text
// (ui::LoadingRose). Static: each rise overwrites it, nothing else clears it; `unknown` = the last rise's read failed
// (every snapshot is then invalid until the next readable rise). `held` = a rise was seen since start-up.
struct LoadingRecord {
  bool held = false;
  bool unknown = false;
  Snapshot message;
};
// Reads the snapshot; returns SnapshotValid(present, kind, closing, same_as_s_own) with every read done (an unreadable
// word or unit: invalid). same_as_s_own (fix 5, R347) = SameAsSOwn(same as `pre`, the record unknown, same as the record).
bool TakeSnapshot(Snapshot& s, const Pre& pre, const LoadingRecord& record) {
  const std::optional<uint32_t> present = Read32(ui::kMessagePresent);
  const std::optional<uint32_t> closing = Read32(ui::kMessageClosing);
  if (!present || !closing || !ReadMessage(s)) return false;
  const bool same_as_pre = pre.taken && (!pre.read || ui::SameMessage(s.kind, s.text, s.units, pre.message.kind,
                                                                      pre.message.text, pre.message.units));
  const bool same_as_record =
      record.held && !record.unknown &&
      ui::SameMessage(s.kind, s.text, s.units, record.message.kind, record.message.text, record.message.units);
  return ui::SnapshotValid(*present, s.kind, *closing,
                           ui::SameAsSOwn(same_as_pre, record.held && record.unknown, same_as_record));
}
// The history slot equals the snapshot: its kind word and its text unit by unit through the snapshot's units (an
// unreadable unit counts as not equal).
bool HistoryMatches(const Snapshot& s) {
  const std::optional<uint32_t> kind = Read32(ui::kHistoryKind);
  if (!kind || *kind != s.kind) return false;
  for (uint32_t i = 0; i < s.units; ++i) {
    const std::optional<uint16_t> unit = Read16(ui::kHistoryText + 2 * i);
    if (!unit || *unit != s.text[i]) return false;
  }
  return true;
}

void ThreadLine(std::atomic<bool>& once, const char* hook) {
  if (!once.exchange(true, std::memory_order_relaxed)) {
    doa4::rp::LogLine(fmt::format("board ui: {} thread {:#x}", hook, live::CurrentThreadNumber()));
  }
}
void Evidence(const char* action, uint32_t overlapped) {
  doa4::rp::LogLine(fmt::format("board ui: {} @{:08X}", action, overlapped));
}
// The overlapped of the request object in `slot` (0 when none or unreadable): for the evidence lines only.
uint32_t OverlappedIn(uint32_t slot) {
  const std::optional<uint32_t> o = Read32(slot);
  return o && *o ? *o + ui::kOverlapped : 0;
}
// WB's vtable's poll slot is the board poll (R317, R338: the vtable at WB+0, its +44 slot).
bool BoardWait(uint32_t wb) {
  const std::optional<uint32_t> vt = Read32(wb);
  const std::optional<uint32_t> poll = vt ? Read32(*vt + ui::kVtablePoll) : std::nullopt;
  return poll && ui::IsBoardWait(*poll);
}

std::atomic<bool> g_thread_reset{false}, g_thread_s{false}, g_thread_w{false}, g_thread_we{false}, g_thread_wd{false};
ui::FailText g_fail;             // P2's state for the one static S
uint32_t g_fail_overlapped = 0;  // the overlapped of P2's last take
Snapshot g_snapshot;             // fix 3: taken before our push; read only while g_fail.saved()
LoadingRecord g_loading;         // fix 5 (R347 (ii)): S's own loading text, written at each rise of S+12 in state 3

// W's failure text (R340): armed by the error method's hook on its own thread, read by the dialog hook.
thread_local uint32_t t_w_text = 0;
thread_local bool t_w_swapped = false;

}  // namespace

// RESET (A1, R322): sub_8243EF68(r3 = O) clears the request object's state (O+32..O+72, frees O+48 / O+60; it never
// touches O+0 / O+4). It is called by sub_824BBEE0 / sub_824BC2D8 on a pending request before a create on the same O+4
// (W's tab change), and by the other request builders: a call on an overlapped without a hold drops nothing. Unconditional:
// BoardDropHold is called on every call, with no guest read (r3 + 4 is arithmetic).
REX_HOOK_RAW(sub_8243EF68) {
  const uint32_t overlapped = ctx.r3.u32 + ui::kOverlapped;
  if (live::BoardHoldsOn()) ThreadLine(g_thread_reset, "sub_8243EF68");
  if (live::BoardDropHold(overlapped)) Evidence("reset drop", overlapped);
  __imp__sub_8243EF68(ctx, base);
}

// S's step: P1 (R319) and P2 (R320, R337) share it.
REX_HOOK_RAW(sub_824BF090) {
  if (!live::BoardHoldsOn()) {
    __imp__sub_824BF090(ctx, base);
    return;
  }
  const uint32_t arg = ctx.r3.u32;  // the step's argument (fix 1, F3: P1's gate), read before any guest call
  const std::optional<uint32_t> state = Read32(ui::kS + ui::kSState);
  if (state && (g_fail.pushed() || *state == ui::kSError || *state == ui::kSCountdown)) {
    // P2 before the original: state 4 takes the mark (the original frees O in this same call); state 5 pops on its
    // leaving frame; our text still up in any other state pops at once (fix 1, F1), and then this frame may take.
    // Outside states 4 and 5 with nothing pushed Before is always kNone, so those frames skip the two reads.
    const std::optional<uint32_t> request = Read32(ui::kS + ui::kSRequest);
    const std::optional<uint32_t> count = Read32(ui::kS + ui::kSCount);
    if (request && count) {
      ui::FailText::Act act = g_fail.Before(*state, *request, *count);
      if (act == ui::FailText::Act::kPop) {
        // R342 (F6): pop only while the game's message text still shows ours (the state-5 pop and F1's stale pop alike)
        // R343 (fix 2): and only while the kind word is our push's kind (the game's close leaves the text, not the kind)
        // fix 3 (R345): ours current is popped only when the older message our push saved is still in the history
        // slot; otherwise closed (the pop would leave ours up, or bring back a stale message)
        const std::optional<uint32_t> kind = Read32(ui::kMessageKind);
        const bool saved_matches = g_fail.saved() && HistoryMatches(g_snapshot);
        switch (g_fail.Release(TextShown(FailureText()), kind ? *kind : 0, saved_matches)) {
          case ui::FailText::Leave::kPop:
            Pop(ctx, base);
            Evidence("failure text popped", g_fail_overlapped);
            break;
          case ui::FailText::Leave::kClose:
            Close(ctx, base);
            Evidence("failure text closed", g_fail_overlapped);
            break;
          case ui::FailText::Leave::kNone:
            Evidence("failure text gone", g_fail_overlapped);
            break;
        }
        act = g_fail.Before(*state, *request, *count);  // never kPop again: nothing is pushed now
      }
      if (act == ui::FailText::Act::kTake && FailureText() != 0) {
        ThreadLine(g_thread_s, "sub_824BF090");
        // M1 U16b-1 (R358): S takes only a download failure's mark; a no-world mark (W's) is spent here and refused
        const fail::FailKind kind = live::BoardFailedTake(*request + ui::kOverlapped);
        g_fail.Took(ui::STakes(kind));
        g_fail_overlapped = *request + ui::kOverlapped;  // the evidence line's object (O is freed by the original)
        if (kind == fail::FailKind::kNoWorld) Evidence("no world on S refused", g_fail_overlapped);  // once per take
      }
    }
  }
  // fix 4 (R346): this call's state-4 frame pops S's own loading text (S+12 != 0, recomp.16.cpp:13787-13800) before our
  // push; the message current now is `pre`, compared at TakeSnapshot below (equal = that pop changed nothing). Fix 5
  // (R347 (i)): also when S+16 != 0 (S pops S+16's message first, :13765-13780).
  Pre pre;
  if (state && *state == ui::kSError && g_fail.taken() && !g_fail.pushed()) {
    if (ui::PreTaken(Read32(ui::kS + ui::kSTextUp), Read32(ui::kS + ui::kSOther))) {
      pre.taken = true;
      pre.read = ReadMessage(pre.message);
    }
  }
  // fix 5 (R347 (ii)): S+12 before a state-3 call's original, for the loading record after it
  const std::optional<uint32_t> loading_before =
      state && *state == ui::kSWaiting ? Read32(ui::kS + ui::kSTextUp) : std::nullopt;
  if (state && *state == ui::kSWaiting) {
    // P1: before the original, so this frame's own compare (sub_824BF230 :14105-14110) sees the moved start
    const std::optional<uint32_t> inner = Read32(ui::kS + ui::kSInner);
    const std::optional<uint32_t> text_up = Read32(ui::kS + ui::kSTextUp);
    const std::optional<uint32_t> start = Read32(ui::kS + ui::kSStart);
    if (inner && text_up && start && ui::SEarlyGate(ui::SView{*state, *inner, *text_up, arg})) {
      const uint32_t tick = Tick(ctx, base, kLrS);
      if (ui::P1Adjust(ui::SView{*state, *inner, *text_up, arg}, tick, *start) &&
          Write32(ui::kS + ui::kSStart, ui::AdjustedStart(tick))) {
        ThreadLine(g_thread_s, "sub_824BF090");
        Evidence("loading early", OverlappedIn(ui::kS + ui::kSRequest));
      }
    }
  }
  __imp__sub_824BF090(ctx, base);
  // fix 5 (R347 (ii)): S's state-3 step pushed its loading text in this call (S+12 0 -> 1, recomp.16.cpp:14167-14181)
  if (state && *state == ui::kSWaiting && ui::LoadingRose(loading_before, Read32(ui::kS + ui::kSTextUp))) {
    g_loading.held = true;
    g_loading.unknown = !ReadMessage(g_loading.message);
  }
  // P2 after the original: the frame state 4 became 5 pushes the text once and raises the countdown (the r3 the
  // original returns is kept by Push)
  if (g_fail.taken() && !g_fail.pushed()) {
    const std::optional<uint32_t> after_state = Read32(ui::kS + ui::kSState);
    const uint32_t text = FailureText();
    const ui::FailText::After after = after_state ? g_fail.AfterOriginal(*after_state) : ui::FailText::After{};
    if (after.push && text != 0) {
      // fix 3 (R345): immediately before our push, same frame and thread; fix 4 (R346): against this call's `pre`;
      // fix 5 (R347): and against the loading record
      g_fail.Saved(TakeSnapshot(g_snapshot, pre, g_loading));
      Push(ctx, base, text);
      // fix 1 (F4): a push the game dropped (a higher-priority message is up) is not ours to raise or pop
      if (g_fail.Pushed(TextShown(text))) {
        if (after.raise) Write32(ui::kS + ui::kSCount, ui::kFailFrames);
        Evidence("failure text", g_fail_overlapped);
      } else {
        Evidence("failure text refused", g_fail_overlapped);
      }
    }
  }
}

// P3 (R317): W's board wait screen shows the game's own text at 500 ms. Filter: WB's vtable +44 is the board poll (the
// other four wait screens that use sub_824AAA18 and the Live session wait sub_824AB280 are left alone).
REX_HOOK_RAW(sub_824AAA18) {
  const uint32_t wb = ctx.r3.u32;
  if (live::BoardHoldsOn() && BoardWait(wb)) {
    const std::optional<uint8_t> text_up = Read8(wb + ui::kWbTextUp);
    const std::optional<uint8_t> error_up = Read8(wb + ui::kWbErrorUp);
    const std::optional<uint32_t> text_id = Read32(wb + ui::kWbTextId);
    const std::optional<uint32_t> start = Read32(wb + ui::kWbStart);
    if (text_up && error_up && text_id && start) {
      const ui::WView w{true, *text_up, *error_up, int32_t(*text_id)};
      if (ui::WEarlyGate(w)) {
        const uint32_t tick = Tick(ctx, base, kLrW);
        if (ui::P3Adjust(w, tick, *start) && Write32(wb + ui::kWbStart, ui::AdjustedStart(tick))) {
          ThreadLine(g_thread_w, "sub_824AAA18");
          Evidence("W loading", OverlappedIn(ui::kBoardWRequest));
        }
      }
    }
  }
  __imp__sub_824AAA18(ctx, base);
}

// W's failure (R340), first half: the error method (vtable 0x822993A8 +56) on its first call (WB+49 == 0: the original
// then shows the game's dialog through sub_823B2578 and sets WB+49) takes the mark for W's O + 4 while O still exists
// (sub_824AAAA8, the exit slot, frees it later), and arms the swap for that one call.
REX_HOOK_RAW(sub_824AAB58) {
  const uint32_t wb = ctx.r3.u32;
  uint32_t overlapped = 0;
  const char* evidence = "W failure";
  if (live::BoardHoldsOn()) {
    const std::optional<uint8_t> error_up = Read8(wb + ui::kWbErrorUp);
    const std::optional<uint32_t> request = Read32(ui::kBoardWRequest);
    if (error_up && request && ui::WTakeGate(BoardWait(wb), *error_up, *request)) {
      ThreadLine(g_thread_we, "sub_824AAB58");
      // M1 U16b-1 (R358, G2): the mark's kind picks the text (rp_board_ui.h WTextFor): the failure text for a download
      // failure, "World rankings are not available yet." for a vote-totals board, none without a mark. Armed only when
      // that text's block exists (else the game's dialog keeps its own words).
      const fail::FailKind kind = live::BoardFailedTake(*request + ui::kOverlapped);
      uint32_t text = 0;
      switch (ui::WTextFor(kind)) {
        case ui::WText::kFailure:
          text = FailureText();
          break;
        case ui::WText::kNoWorld:
          text = NoWorldText();
          evidence = "W no world";
          break;
        case ui::WText::kNone:
          break;
      }
      if (text != 0) {
        overlapped = *request + ui::kOverlapped;
        t_w_text = text;
      }
    }
  }
  t_w_swapped = false;
  __imp__sub_824AAB58(ctx, base);
  t_w_text = 0;
  if (t_w_swapped) Evidence(evidence, overlapped);
  t_w_swapped = false;
}

// W's failure, second half: the dialog's text (r6) becomes ours only while armed and only at the error method's own call
// (lr 0x824AAC20). Otherwise chain to Create Lobby / join ping-refusal dialog swap (rpo_max_ping_hooks.cpp).
REX_HOOK_RAW(sub_823B2578) {
  if (ui::SwapText(t_w_text != 0, uint32_t(ctx.lr))) {
    ctx.r6.u64 = t_w_text;
    t_w_text = 0;
    t_w_swapped = true;
    ThreadLine(g_thread_wd, "sub_823B2578");
  } else if (const uint32_t ping_msg = doa4::rpo::max_ping_hooks::MaybeSwapJoinRefusalDialog(ctx, base)) {
    ctx.r6.u64 = ping_msg;
  }
  __imp__sub_823B2578(ctx, base);
}
