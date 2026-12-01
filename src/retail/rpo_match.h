// Repeated inputs in DOA ONLINE room matches (match-wait plan Task 2): each input datagram the game sends also carries
// copies of the last few, packed into one datagram, so one lost datagram costs no wait. Task 3 adds the pure parts of
// the match wait (a short wait at the top of the game frame when the other fighter's input for the next lockstep tick
// has not arrived): the arrival table, the wait policy, the give-up counter and the meter line. This file is only pure
// code: no socket, no game memory, no SDK, no thread, no clock. The room carrier and the frame hook call it (later
// tasks); the host test tests/host/rpo_match_host_test.cpp pins every rule below.
//
// A plain type-9 input, as the game builds it (all big-endian):
//   +0  u16 = 28*count + 23        +2  u8 = 9 (type)             +3  u64 match id
//   +11 u16 voice length = 0       +13 u64 sender                +21 u32 frame (top bit set: a control code)
//   +25 count*28 input bytes       total size = BE16(+0) + 2, so 53, 81, 109 or 137 bytes for count 1..4.
// Source: the game's builder sub_8242F368, generated/default/dead_or_alive_4_recomp.11.cpp:18279-18385, read by a desk
// agent (MW-10). UNVERIFIED: no captured datagram exists; the plan's Task 8 (first pair run) is the first check of this
// layout against the real game. A game datagram's first u16 is at most 1208 (MW-10), so kBundleMagic can never begin
// one.
//
// The bundle (all big-endian): u16 kBundleMagic, u8 kBundleVersion, u8 n (1..5), then n pieces, each u16 length and
// that many bytes. Piece 0 is the primary (the input being sent now); pieces 1..n-1 are repeats, oldest first.

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::rpo::match {

using Bytes = std::vector<uint8_t>;

inline constexpr uint16_t kBundleMagic = 0xFFB1;  // MW-10: a game datagram's first u16 is at most 1208
inline constexpr uint8_t kBundleVersion = 1;
inline constexpr size_t kMaxRepeats = 4, kMaxBundle = 1210, kMaxInput = 137;
static_assert(4 + (kMaxRepeats + 1) * (2 + kMaxInput) <= kMaxBundle);  // 699: a full bundle always fits

struct InputInfo {  // from a type-9 input
  uint64_t match_id, sender;
  uint32_t frame;
};

// nullopt: not a plain type-9 input. Accepts only: size >= 53; byte +2 == 9; BE16(+11) == 0; BE16(+0) == 28*count + 23
// with count in 1..4; size == BE16(+0) + 2; the frame's top bit clear. Safe on any size, 0 bytes included.
std::optional<InputInfo> ParseInput(std::span<const uint8_t> d);

// The first u16 (big-endian) is kBundleMagic. False for fewer than 2 bytes.
bool IsBundle(std::span<const uint8_t> d);

// The caller's precondition: at most kMaxRepeats repeats, and the primary and every repeat pass ParseInput. With no
// repeat it returns the primary unchanged (no header).
Bytes PackBundle(std::span<const uint8_t> primary, std::span<const Bytes> repeats_oldest_first);

struct Unpacked {
  Bytes primary;
  std::vector<Bytes> repeats;  // oldest first
};

// nullopt = refuse the whole datagram. Refuses: fewer than 4 bytes; a first u16 other than kBundleMagic (so a plain
// input is refused); a version other than 1; n == 0 or n > 5; a piece's length field or its bytes running past the end;
// bytes left over after piece n; a primary or a repeat that fails ParseInput (so no piece is itself a bundle); a repeat
// whose sender or match id differs from the primary's. A bundle of one piece (n = 1) is accepted.
std::optional<Unpacked> UnpackBundle(std::span<const uint8_t> d);

// ---- Task 3: arrival table, wait policy, give-up counter, meter line ----

// Which input frames have arrived, per carrier member. NOT thread-safe by design: the carrier holds its own lock around
// every call.
//
// At most kArrivalRows rows, one per from_member (any uint32 value). A Note from a member with no row while every row
// is in use takes over the row whose last accepted note is OLDEST (the smallest remembered counter value) and goes on;
// a member owns only its own row, so one member cannot flush the table, only take over the single stalest row. A row
// holds the sender and the current match id of its last accepted input, the ONE match
// id it replaced (with its own has-flag: no field uses 0 as "none", so id 0 and sender 0 are ordinary values), and a
// window of the last kArrivalWindow frames ending at the highest frame noted. A cleared window also forgets the highest
// frame: the next frame is accepted whatever its number. Window arithmetic is done on differences (highest - frame,
// frame - highest), so frames near 0 and near 0xFFFFFFFF behave.
//
// Note(from, in):
//   1. no row for `from`: make one with this match id and sender (a full table gives up its stalest row, see above).
//   2. in.match_id is the row's REPLACED id: ignored (false, nothing changes). Only one replaced id is remembered: after
//      A, B, C a late A is taken as a new match (it clears C's window). Accepted: a datagram two matches old is not
//      expected.
//   3. in.match_id differs from the row's current id: the current id becomes the replaced id, the window is cleared,
//      the new id becomes current.
//   4. in.sender differs from the row's sender (same match id): the sender becomes the new one and the window is
//      cleared (one member is one sender per match; a change is a fresh start, never merged).
//   Then: a frame above the highest shifts the window (a jump of kArrivalWindow or more clears it) and returns true; a
//   frame inside the window returns true if it was not seen yet (and marks it), false if seen; a frame below the window
//   returns false and changes nothing.
// Has(match_id, sender, frame): some row has that CURRENT match id and that sender and the frame marked in its window.
// LastNoteSeq(sender): a table-wide counter rises by 1 on every Note that returned true; each row remembers the value of
//   its last such Note; this returns the largest remembered value among rows whose sender is `sender`, 0 if none. It
//   rises only when that sender delivers something new.
// Clear(): empties every row and does NOT reset the counter (a value handed out before never repeats).
inline constexpr size_t kArrivalRows = 8;
inline constexpr uint32_t kArrivalWindow = 64;  // frames; the window is one uint64_t, so at most 64
// Every shift of the window is by a difference already checked to be below kArrivalWindow, so 0..63: no shift by 64
// or more can happen (a shift by the word's width is undefined behaviour).
static_assert(kArrivalWindow >= 1 && kArrivalWindow <= 64);

class ArrivalTable {
 public:
  bool Note(uint32_t from_member, const InputInfo& in);
  bool Has(uint64_t match_id, uint64_t sender, uint32_t frame) const;
  uint32_t LastNoteSeq(uint64_t sender) const;
  void Clear();

 private:
  struct Row {
    uint32_t from_member = 0;
    uint64_t sender = 0, match_id = 0;
    bool has_replaced = false;
    uint64_t replaced_id = 0;
    bool has_frames = false;  // false: the window is empty and `highest` means nothing
    uint32_t highest = 0;
    uint64_t seen = 0;  // bit k: frame highest - k was noted
    uint32_t last_seq = 0;
  };
  Row rows_[kArrivalRows];
  size_t n_rows_ = 0;
  // uint32: wraps after 2^32 accepted notes. After a wrap the values start again below the one a GiveUp remembered, so a
  // given-up state stays given up (the safe direction: no waiting) until a Reset; the eviction order is also briefly
  // wrong then.
  uint32_t seq_ = 0;
};

// Read by the frame hook on the main thread, every frame.
// Every field defaults to false or 0, so a default-constructed WaitInputs does not wait.
struct WaitInputs {
  bool online_room = false, in_scope = false;  // in_scope: see Task 5 (the step ran LAST frame from an allowed caller)
  uint32_t state = 0, members = 0, end_armed = 0;  // netmatch +0, +4, +14528
  bool local_is_member = false, others_ready = false;  // others_ready: every other member's bit or table entry for T
  int cap_ms = 0;                                      // cvar rpo_match_wait_ms
};

// All of: online_room, in_scope, state == 3, members == 2, end_armed == 0, local_is_member, !others_ready, cap_ms > 0.
bool ShouldWait(const WaitInputs& w);

// kGiveUpAfter capped waits with no in-time arrival between them -> no waiting until the other fighter delivers
// something new. The count is reset ONLY by evidence that inputs arrive in time: a wait that ended early because the
// input came (OnWaitEnd(false)) or a frame where the input was already there (OnFrameWithoutWait(true)). A frame that
// did not wait for any other reason (out of scope, wrong state, not armed, cap 0) leaves the count alone, so a silent
// peer that makes ShouldWait flicker still costs at most kGiveUpAfter capped waits. Nothing but Armed and Reset clears a
// give-up.
//
// For the caller (Task 5): the sequence number given to Armed and OnWaitEnd is ArrivalTable::LastNoteSeq of the OTHER
// member's sender id, read once per frame, the same value to both. Armed is called only on a frame where ShouldWait is
// true; a frame where ShouldWait is false or Armed is false calls OnFrameWithoutWait with the others_ready the caller
// computed for this frame.
//
// INTENDED: ANY new frame from the other fighter re-arms the wait (a late frame, a repeat that was news), not only the
// tick the wait needs; that is the design's "until an input from that fighter arrives again". After a re-arm a silent
// peer costs up to kGiveUpAfter more capped frames.
inline constexpr int kGiveUpAfter = 8;

class GiveUp {
 public:
  // Not given up: true. Given up and last_note_seq greater than the one seen at the give-up: clears the give-up, true.
  // Otherwise false. Does not touch a pending JustGaveUp.
  bool Armed(uint32_t last_note_seq);
  // hit_cap: count += 1; at kGiveUpAfter: given up, last_note_seq remembered, count = 0, JustGaveUp pending.
  // !hit_cap: count = 0.
  void OnWaitEnd(bool hit_cap, uint32_t last_note_seq);
  // A frame that did not wait: others_ready (the input was there in time) sets count = 0; otherwise the count is left
  // alone. Neither clears a give-up nor a pending JustGaveUp.
  void OnFrameWithoutWait(bool others_ready);
  void Reset();               // new match id: count = 0, not given up, no pending JustGaveUp
  bool JustGaveUp();          // true once after each give-up (for the log line), then false until the next

 private:
  int count_ = 0;
  bool given_up_ = false;
  uint32_t seq_at_give_up_ = 0;
  bool pending_ = false;
};

struct MeterSecond {  // every field defaults to 0
  uint32_t ticks = 0, frames = 0, stalls = 0, waits = 0, wait_us_total = 0, wait_us_max = 0, capped = 0, late = 0,
           rep_used = 0, bundles_bad = 0, gave_up = 0;
};
enum class Scope { kFight, kSelect };  // printed as "fight" / "select"

// One line, single spaces, no trailing space or newline, fixed field order (wait_us prints wait_us_total, wait_max_us
// prints wait_us_max):
// "match-meter scope=fight delay=4 ticks=60 frames=60 stalls=0 waits=2 wait_us=3100 wait_max_us=2000 capped=0 late=0
//  rep_used=1 bundles_bad=0 gave_up=0"
std::string MeterLine(const MeterSecond& m, int delay, Scope scope);

}  // namespace doa4::rpo::match
