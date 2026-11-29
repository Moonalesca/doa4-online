// The ranking board screens' loading and failure text (real online M1 B3, Task 5; rulings R317-R323, R337-R341): the
// addresses the hooks read (each proven from the generated code, cited at its constant) and the PURE rules the hooks
// apply (rp_board_ui_hooks.cpp reads the guest values, asks these functions, and acts). Header-only: no SDK, no guest
// memory, nothing of the project but rp_board_fail.h (the mark kinds, itself the standard library only; M1 U16b-1,
// R358); host-tested by tests/host/rp_board_ui_host_test.cpp (run_rp_board_ui_test.bat).
//
// Screen S (world ranking > grade) is a static object; its per-frame step sub_824BF090 (recomp.16.cpp:13634) runs an
// outer state (S+0): 3 = waiting on the board request (sub_824BF230, inner state S+56: 1 = pending), 4 = the error or
// forced-close path (pops S's texts, frees the request, sets the 30-frame countdown S+92 and state 5 in the same call,
// :13765-13827), 5 = the countdown (:13828-13864: r11 = S+92 - 1; signed r11 <= 0 leaves for 6 and stores 0, else stores
// r11), 6 = done. In the pending state the game shows its own "Downloading rankings..." when the unsigned age
// tick - S+8 reaches 5000 ms (sub_824BF230 :14102-14112) and no text is up (S+12 == 0). P1 moves S+8 back so that compare
// fires at 500 ms; the 5000 immediate is never patched.
//
// Screen W's board wait screen WB (vtable 0x822993A8 in the image: +0 enter sub_824AA8D8, +36 exit sub_824AAAA8, +44 poll
// sub_824AAAE0, +48 wait sub_824AAA18, +56 error sub_824AAB58) waits in sub_824AAA18 (recomp.15.cpp:38880): signed
// WB+44 in [0, 1063), byte WB+48 == 0 (no text up), unsigned tick - WB+40 >= 5000 -> the game's own text (:38895-38949).
// P3 moves WB+40 back alike. The same sub_824AAA18 is the wait slot of four other wait screens and is called by the Live
// session wait sub_824AB280 (:40128): only a screen whose vtable's +44 slot is the board poll is touched.
#pragma once

#include <cstdint>
#include <optional>

#include "rp_board_fail.h"  // board_fail::FailKind (M1 U16b-1)

namespace doa4::rp::board_ui {

// ---- the clocks (R337: the game's own unsigned compare, cmplwi, recomp.16.cpp:14109 and recomp.15.cpp:38918) ----
inline constexpr uint32_t kEarlyMs = 500;   // our text time
inline constexpr uint32_t kGameMs = 5000;   // the game's own text time (never patched)

// True iff 500 <= tick - start < 5000 (uint32 arithmetic, so a start 3 ms in the future is ~4.29e9 old: false; a wrap
// across 0 is a plain age).
constexpr bool EarlyText(uint32_t tick, uint32_t start) {
  const uint32_t age = tick - start;
  return age >= kEarlyMs && age < kGameMs;
}
// The start that makes the game's own compare (age >= 5000) true at `tick`.
constexpr uint32_t AdjustedStart(uint32_t tick) { return tick - kGameMs; }

// ---- screen S (recomp.16.cpp: S = lis -31934 + addi -3096 = 0x8341F3E8, :13646-13651) ----
inline constexpr uint32_t kS = 0x8341F3E8;
inline constexpr uint32_t kSState = 0;     // outer state (:13654-13688)
inline constexpr uint32_t kSStart = 8;     // the wait's start tick (writers: init :13335, create :14041; reader :14106)
inline constexpr uint32_t kSTextUp = 12;   // the game's own text is up (:14117-14122, set :14181)
inline constexpr uint32_t kSRequest = 28;  // the board object P = S+24 (inline, :13808-13812); P+4 = O, the request object
inline constexpr uint32_t kSInner = 56;    // inner state, 1 = pending (:13913-13941, set :14043)
inline constexpr uint32_t kSCount = 92;    // state 5's countdown (:13817-13818, :13829-13862)
inline constexpr uint32_t kSWaiting = 3, kSError = 4, kSCountdown = 5;
inline constexpr uint32_t kSPending = 1;
inline constexpr uint32_t kFailFrames = 120;  // R320: the countdown raised from 30 to 120 frames (~2 s) under our text

// ---- W's board request and wait screen (recomp.15.cpp) ----
inline constexpr uint32_t kBoardW = 0x83405144;      // B_W: poll sub_824AAAE0 lis -31936 + addi 20804 (:39011-39014)
inline constexpr uint32_t kBoardWRequest = kBoardW + 4;  // *(B_W + 4) = W's O (sub_824BBE70 frees it, :38983-38989)
inline constexpr uint32_t kVtablePoll = 44;          // the wait screen's poll slot (sub_824AA968 :38807-38817)
inline constexpr uint32_t kBoardPoll = 0x824AAAE0;   // the board wait screen's poll (vtable 0x822993A8 +44, image)
inline constexpr uint32_t kWbStart = 40;    // enter sub_824AA8D8 stores the tick (:38727-38735); reader :38914
inline constexpr uint32_t kWbTextId = 44;   // signed, [0, 1063) shows text (:38895-38904)
inline constexpr uint32_t kWbTextUp = 48;   // byte (:38905-38910, stb :38730, :38946)
inline constexpr uint32_t kWbErrorUp = 49;  // byte: the error dialog is up (sub_824AAB58 :39085-39090, stb :39187)
inline constexpr int32_t kTextIds = 1063;
// The return address of sub_824AAB58's one sub_823B2578 call (recomp.15.cpp:39180-39182: lr = 0x824AAC20); its text is
// r6 (= r29, the string table 0x82F53BB8 + 640 + language * 4, :39111-39132, :39172).
inline constexpr uint32_t kWDialogReturn = 0x824AAC20;

// The request object O's overlapped (sub_8243EC18 cancels O + 4, recomp.11.cpp:53763-53767; R338): what the stand-in's
// hold list is keyed by (rp_live.h BoardFailedTake, BoardDropHold).
inline constexpr uint32_t kOverlapped = 4;

// The failure text (R339), UTF-16 code units written big-endian into one system-heap block with a zero terminator.
inline constexpr char16_t kFailureText[] = u"Failed to connect to the leaderboards. Please try again.";
// M1 U16b-1 (R358, design G2): W's dialog text for a vote-totals board (WORLD RANKING > Popularity / Strength, mark
// kind kNoWorld), every language, written as kFailureText is. kFailureText stays for every download failure.
inline constexpr char16_t kNoWorldText[] = u"World rankings are not available yet.";

// The game's message text buffer (fix 1, F4): sub_823B26D8 (recomp.7.cpp) keeps the current message's text at
// lis r11,-31974 + 22936 = 0x831A5998 (:22378-22384, r30) and copies the pushed text (r5, kept in r24 :22212) into it
// with sub_82A00AB0 only when it accepts the push (:22474-22501); a refused push (a kind 1/3 push while a kind 1/3
// message of higher priority is up, :22240-22268) returns at :22526 without writing it.
inline constexpr uint32_t kMessageText = 0x831A5998;
// The current message's kind word (fix 2, R343): lis r22,-32056 (0x82C80000, recomp.7.cpp:22210) - 25828 = 0x82C79B1C.
// An accepted push stores its kind r25 = r3 there (:22212, loc_823B28B4 :22472); our push's kind is 1 (the hook's
// r3 = 1, as S's own push, recomp.16.cpp:14163-14177). The close stores 0x7FFFFFFF (:24297-24301).
inline constexpr uint32_t kMessageKind = 0x82C79B1C;
inline constexpr uint32_t kPushKind = 1;
// Fix 3 (R344, R345): the pop sub_823B29B8 never reads r3; it only re-shows the history slot through sub_823B2578, which
// returns at once when the history kind is 0x7FFFFFFF (nothing saved). So with nothing older saved our pop leaves our
// text up; the close sub_823B3570 (recomp.7.cpp:24335-24358: step -1/7 into 0x831A598C, 1 into 0x831A5994) fades the
// current message out, and the draw code sub_823B2EF0 (:24274-24305) then stores 0 into the present word and
// 0x7FFFFFFF into the kind word.
// The present word: r26 = lis -31974 (recomp.7.cpp:22341) + 22928 = 0x831A5990 (the push's save test :22427; the draw
// code clears it :24294).
inline constexpr uint32_t kMessagePresent = 0x831A5990;
// The history slot the push saves the current message into (lis -31996 + 144 = 0x83040090, recomp.7.cpp:22433-22437):
// +0 the kind (stw r10 = the kind word :22443), +8 the text (r3 = +8 :22441, sub_82A00AB0 from the current text :22451).
inline constexpr uint32_t kHistoryKind = 0x83040090;
inline constexpr uint32_t kHistoryText = 0x83040098;
inline constexpr uint32_t kTextBufferUnits = 256;  // the snapshot reads at most this many units, the terminator included
// The push saves the current message only when its text differs from the pushed one (sub_82A00EF8 :22410), its kind is
// neither 0 nor 2 (:22417-22425) and the present word is non-zero (:22427-22431). A snapshot taken just before our push
// is worth comparing at our leave only on the last two terms (the hook cannot run the compare; a text equal to ours
// saves nothing, so the history then differs and the rule closes).
// Fix 4 (R346) adds three terms, each a message our leave's pop would bring back to stay:
// - the close word (lis -31974 + 22932 = 0x831A5994; the close sub_823B3570 stores 1, recomp.7.cpp:24335-24358, the draw
//   code clears it when the fade ends, :24274-24305) non-zero: a message in its own close fade (Q2, L22do);
// - the kind 0x7FFFFFFF (the draw code's "empty" kind, :24297-24301) (Q6);
// - `same_as_pre`: S's state-4 call (recomp.16.cpp:13761-13814, loc_824BF170) pops its own loading text with
//   sub_823B29B8 when S+12 != 0 (:13787-13800) and goes to state 5 in the same call, before our push. With nothing saved
//   under the loading text that pop changes nothing (it only re-shows the history slot), so the current message at our
//   push still equals the one the hook read before the original (`pre`): the text S meant to remove (L22dp).
inline constexpr uint32_t kMessageClosing = 0x831A5994;
inline constexpr uint32_t kEmptyKind = 0x7FFFFFFF;
// Fix 5 (R347, L22dq, L22dr): never restore a text S itself showed and meant to remove. `same_as_s_own` = the snapshot
// equals `pre` OR equals the loading record OR the record is unknown (SameAsSOwn below).
constexpr bool SnapshotValid(uint32_t present, uint32_t kind, uint32_t closing, bool same_as_s_own) {
  return present != 0 && kind != 0 && kind != 2
      && kind != kEmptyKind
      && closing == 0
      && !same_as_s_own;
}
// S+16: a message set into S from outside S's three functions (L22dr: S's own stores at recomp.16.cpp:13780 and :14137
// are clears). S's state-4 call pops it first when non-zero (loc_824BF170, :13765-13780) and then its loading text when
// S+12 != 0 (:13787-13800). With S+16's message pushed over the loading text, the first pop re-shows "loading" and the
// second changes nothing (L22dq): the message current before the call is S+16's, the one at our push is "loading".
inline constexpr uint32_t kSOther = 16;
// Fix 5 (R347 (i)): in S's state-4 call (with a mark taken and nothing pushed) `pre` is read before the original when
// S+16 != 0 OR S+12 != 0; an unreadable word counts as non-zero.
constexpr bool PreTaken(std::optional<uint32_t> text_up, std::optional<uint32_t> other) {
  return !text_up || *text_up != 0 || !other || *other != 0;
}
// Fix 5 (R347 (ii)), the loading record: S's state-3 step sub_824BF230 pushes the loading text and then stores S+12 = 1
// (recomp.16.cpp:14167-14181, the only store of 1 into S+12 in sub_824BF090 / sub_824BF230). In an S hook call whose
// state was 3, S+12 read 0 before the original and 1 after it is that push: the hook reads the current message into the
// record. Unreadable on either side: no rise (the record keeps what it held).
constexpr bool LoadingRose(std::optional<uint32_t> before, std::optional<uint32_t> after) {
  return before && *before == 0 && after && *after == 1;
}
constexpr bool SameAsSOwn(bool same_as_pre, bool record_unknown, bool same_as_record) {
  return same_as_pre || record_unknown || same_as_record;
}
// Two messages read as (kind, units held with the terminator) are the same: kinds equal, unit counts equal, every unit
// equal (fix 4: `same_as_pre` = the snapshot equals `pre`; the hook reads both through Read32 / Read16).
constexpr bool SameMessage(uint32_t kind_a, const uint16_t* a, uint32_t units_a, uint32_t kind_b, const uint16_t* b,
                           uint32_t units_b) {
  if (kind_a != kind_b || units_a != units_b) return false;
  for (uint32_t i = 0; i < units_a; ++i) {
    if (a[i] != b[i]) return false;
  }
  return true;
}

// ---- P1 (R319): S's early loading text ----
struct SView {
  uint32_t state = 0;    // S+0
  uint32_t inner = 0;    // S+56
  uint32_t text_up = 0;  // S+12
  uint32_t arg = 0;      // sub_824BF090's r3 (fix 1, F3): passed on as sub_824BF230's r30 (recomp.16.cpp :13649,
                         // :13728, :13897); the game's text needs r30 != 0 (:14113-14116)
};
// The cheap filter, before the tick is read.
constexpr bool SEarlyGate(const SView& s) {
  return s.arg != 0 && s.state == kSWaiting && s.inner == kSPending && s.text_up == 0;
}
constexpr bool P1Adjust(const SView& s, uint32_t tick, uint32_t start) {
  return SEarlyGate(s) && EarlyText(tick, start);
}

// ---- P3 (R317): W's early loading text ----
struct WView {
  bool board_wait = false;  // the screen's vtable +44 is kBoardPoll
  uint8_t text_up = 0;      // u8 WB+48
  uint8_t error_up = 0;     // u8 WB+49
  int32_t text_id = 0;      // WB+44
};
constexpr bool IsBoardWait(uint32_t poll_slot) { return poll_slot == kBoardPoll; }
constexpr bool WEarlyGate(const WView& w) {
  return w.board_wait && w.text_up == 0 && w.error_up == 0 && w.text_id >= 0 && w.text_id < kTextIds;
}
constexpr bool P3Adjust(const WView& w, uint32_t tick, uint32_t start) {
  return WEarlyGate(w) && EarlyText(tick, start);
}

// ---- P2 (R320, revised by R337): S's failure text ----
// Before the original, on S+0 == 4 (the frame that frees O): take the stand-in's failed mark for O + 4 (kTake). After the
// original, on S+0 == 5 with a mark taken and nothing pushed: push the text and raise S+92 to 120, once. Before the
// original, on S+0 == 5 with our text pushed and the frame state 5 leaves (signed S+92 - 1 <= 0, the game's own test):
// pop it (kPop). A forced close takes states 4 and 5 too: no mark, nothing happens.
// Fix 1 (F1): our text still up on a frame whose state is not 5 (S abandoned or re-initialised during the countdown)
// pops at once (kPop; the hook then asks Before again, so a state-4 frame still takes). Fix 1 (F4): after the push the
// hook reads the game's message text back (kMessageText); Pushed(accepted) records it: a refused push is never popped
// and spends the take.
class FailText {
 public:
  enum class Act { kNone, kTake, kPop };
  struct After {
    bool push = false;
    bool raise = false;
  };

  // `request` = *(S+28) (0: no request object, nothing to take).
  constexpr Act Before(uint32_t state, uint32_t request, uint32_t count) const {
    if (pushed_ && state != kSCountdown) return Act::kPop;
    if (state == kSError && request != 0 && !taken_ && !pushed_) return Act::kTake;
    if (state == kSCountdown && pushed_ && int32_t(count - 1u) <= 0) return Act::kPop;
    return Act::kNone;
  }
  constexpr void Took(bool taken) { taken_ = taken; }
  constexpr After AfterOriginal(uint32_t state) const {
    const bool now = state == kSCountdown && taken_ && !pushed_;
    return After{now, now};
  }
  // `accepted` = the game's message text equals our block after the push. Returns it: true -> raise S+92 and write
  // "failure text"; false -> no raise, no later pop, the take is spent ("failure text refused").
  constexpr bool Pushed(bool accepted) {
    pushed_ = accepted;
    if (!accepted) taken_ = saved_ = false;  // fix 3: a refused push discards its snapshot
    return accepted;
  }
  // Fix 3 (R345): the hook's snapshot of the current message, taken immediately before our push (same frame, same
  // thread): `valid` = SnapshotValid(present, kind, closing, same_as_pre) (fix 4, R346) and every word and unit was
  // readable. Kept until Release, Popped or a refusal.
  constexpr void Saved(bool valid) { saved_ = valid; }
  constexpr void Popped() { taken_ = pushed_ = saved_ = false; }
  // R342 (fix 1, F6): on kPop the hook reads the game's message text back (kMessageText) first. `still_shown` = it still
  // equals our block. Returns whether to call the pop: only while our text is still up (the game's own pop, e.g.
  // sub_823E70E0 state 8's button pop, recomp.9.cpp:753-760, or a later push may have removed or replaced it; then the
  // hook writes "failure text gone"). Our latch clears either way.
  // R343 (fix 2): the buffer alone is not enough: the draw code's close (sub_823B2EF0, recomp.7.cpp:24281-24305, after
  // sub_823B3570 sets 22932 = 1, :24335-24358) stores 0x7FFFFFFF into the kind word (kMessageKind) and leaves the
  // buffer as it was. Ours is current only when the text matches AND the kind word is our push's kind.
  // Fix 3 (R345): ours current is taken down by the pop only when our push saved an older message that is still in the
  // history slot (`saved_matches` = the history kind and text equal the snapshot, read at this frame); otherwise by the
  // close (nothing older to re-show, or a stale message the pop would bring back). Both routes into kPop (state 5's
  // leaving frame, fix 1's stale pop outside 5) come here.
  enum class Leave { kNone, kPop, kClose };
  constexpr Leave Release(bool text_matches, uint32_t kind, bool saved_matches) {
    const bool saved = saved_;
    Popped();
    if (!text_matches || kind != kPushKind) return Leave::kNone;  // "failure text gone"
    return saved && saved_matches ? Leave::kPop : Leave::kClose;
  }
  constexpr bool taken() const { return taken_; }
  constexpr bool pushed() const { return pushed_; }
  constexpr bool saved() const { return saved_; }

 private:
  bool taken_ = false;
  bool pushed_ = false;
  bool saved_ = false;
};

// ---- W's failure text (R340) ----
// In the error method sub_824AAB58 (r3 = WB), before its original: take the mark for W's O + 4 when the screen is the
// board wait screen, its dialog is not up yet (u8 WB+49 == 0: the original then calls sub_823B2578 once) and O exists.
constexpr bool WTakeGate(bool board_wait, uint8_t error_up, uint32_t request) {
  return board_wait && error_up == 0 && request != 0;
}
// In sub_823B2578: our text replaces r6 only while armed by that take and only at the error method's own call site.
constexpr bool SwapText(bool armed, uint32_t lr) { return armed && lr == kWDialogReturn; }

// ---- the mark's kind (M1 U16b-1, R358; design G1, G2) ----
// W's take gives the mark's kind; the text it swaps in: kFailure (kFailureText) for a download failure, kNoWorld
// (kNoWorldText) for a vote-totals board, kNone (nothing armed) for no mark.
enum class WText : uint8_t { kNone, kFailure, kNoWorld };
constexpr WText WTextFor(board_fail::FailKind kind) {
  switch (kind) {
    case board_fail::FailKind::kDownload: return WText::kFailure;
    case board_fail::FailKind::kNoWorld: return WText::kNoWorld;
    case board_fail::FailKind::kNone: break;
  }
  return WText::kNone;
}
// Screen S (grade) takes only a download failure's mark (its one text is kFailureText); a kNoWorld mark is W's.
constexpr bool STakes(board_fail::FailKind kind) { return kind == board_fail::FailKind::kDownload; }

}  // namespace doa4::rp::board_ui
