// Real online, milestone 1, bug B3 (ruling R314; R318): the ranking boards' HOLDS, pure logic. Header-only; no SDK, no
// file, no socket, no lock (the later owner, rp_live.cpp's wiring, keeps a HoldList under its own lock).
//
// THE BUG AND THE FIX (design notes/plans/2026-11-24-doa4-real-online-m1/2026-11-27-b3-board-loading-design.md, sections
// 5.7 and 6). A board create used to answer at once from the cache (rpo_stats.h Boards), so a board opened with no fresh
// page showed the own row and the page reached only the next create. Now the game's board request is kept pending on a
// hold list until the server's page lands, a failure, or a deadline (G1, G3). This header decides, for one hold, what
// to do now (Decide); the wiring calls it every frame and acts on the verdict.
//
// DECIDE (rows checked in this order; the two ages, now - began and now - sent, by AgeMs below):
//   0. no_world (a vote-totals board, M1 U16b-1, R358)           -> kFail "no world rankings" (never served)
//   1. ready (the results block is final)                        -> kServeBuilt
//   2. want_refused                                              -> kFail "want refused"
//   3. no client                                                 -> kFail "no client"
//   4. a fresh page with rows                                    -> kServe
//   5. a fresh page, no row, total > 0, an around-me key (mode 1) -> kWantTop (R318: re-key to TopKeyOf, want it)
//   6. a fresh page, no row, otherwise                           -> kServeOwnRow
//   7. the fetch dropped (FetchFate kFailed)                     -> kFail "dropped"
//   8. now - began >= kHoldMaxMs                                 -> kFail "max wait"
//   9. sent, not kWaitingWrite, now - sent >= kHoldSendMs        -> kFail "no answer"
//  10. FetchFate kNone (not wanted, not in flight, no fresh page: a page stored stale) -> kWantAgain
//  11. otherwise                                                 -> kWait
// G3: the 10 s count from the moment the fetch is SENT (Boards::SentAt); a want held back by an own write's ACK
// (kWaitingWrite, R164) does not count it and is bounded by the 30 s cap instead. G7 and R318: an around-me page with
// no row of a board that has players is never answered empty (the game re-asks at rank max(1, T-8), forever on an empty
// by-rank page); the hold switches to the top page's key (TopKeyOf: mode 0, so row 5 cannot fire again) and serves it.
// Row 0 (M1 U16b-1, R358; design 2026-11-28-world-ranking-message-design.md G1, D4): a create whose views include a
// vote-totals view (HasVoteTotalView: rpo_stats.h kVoteTotalViews 0x12-0x15, which have no server tally) is failed at
// the first step with its own mark kind (FailKindOf: rp_board_fail.h kNoWorld, not the download failure's kDownload).
// Such views are never on the allow list, so the hold is `ready`: row 0 comes first or it would be served.
//
// THE ALLOW LIST (G5): a create is held only for types 0, 1 and 2 (never 3, by rating: no wire mode), rows <= 10, one
// spec, and a view of kBoardViews (every board view the two board screens use; the sign-in prefetch, rpo_live.h
// kPrefetchViews, wants the own page of each).
//
// THE HOLD LIST: at most kMaxHolds entries, marks (a create that may be held) and claims (its enumerate, with the
// game's overlapped) counted together. Mark keys by handle and replaces an unclaimed mark of the same handle; when full
// it drops the oldest unclaimed mark (counted marks_dropped), and refuses (false, counted marks_refused) when every entry
// is claimed. Claim: kClaimed for a marked handle and its enumerator; kAgain for a second enumerate on a claimed handle
// (answer 0x12); kNotMine for an unmarked handle or another enumerator. A claim on an overlapped another hold has
// replaces that hold, which is dropped, never completed (counted replaced). Remove(overlapped) gives the claimed hold
// back (its completion or its cancel); DropMark(handle) forgets an unclaimed mark. A Mark of a handle whose hold is
// already CLAIMED (fix 1, R326) adds a second, unclaimed entry beside it; both count toward kMaxHolds, and the next
// Claim of that handle and enumerator takes the new mark (what a handle close or reset does to the claimed hold is the
// wiring's).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "rp_board_fail.h"  // rp::board_fail::FailKind (M1 U16b-1)
#include "rp_enum.h"    // rp::stats_enum::Request
#include "rp_stats.h"   // rp::stats::View
#include "rpo_stats.h"  // stats::BoardKey, stats::FetchFate
#include "rpo_wire.h"   // wire::BoardPage

namespace doa4::rpo::board_hold {

// The online board views (M1 B3, R314, G5): retail 0x01, 0x02, 0x04-0x06, 0x08-0x0A, 0x0C, 0x0D, 0x0F-0x15
// (including WORLD RANKING Popularity / Strength aggregate views 0x12-0x15), 0x1C-0x1D, 0x21-0x22 + Time Attack Tag
// All Stages 0x31-0x33. Easy views (0x03, 0x07, 0x1B, 0x20, 0x30) are strictly local-only (doa4_easy_leaderboard.h).
inline constexpr std::array<uint32_t, 24> kBoardViews = {0x01, 0x02, 0x04, 0x05, 0x06, 0x08, 0x09, 0x0A,
                                                         0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,
                                                         0x15, 0x1C, 0x1D, 0x21, 0x22, 0x31, 0x32, 0x33};
inline constexpr uint32_t kHoldSendMs = 10000;  // G3: from the send
inline constexpr uint32_t kHoldMaxMs = 30000;   // the cap from the create, whatever the send waits for
inline constexpr size_t kMaxHolds = 8;

struct Hold {
  uint32_t overlapped = 0, handle = 0, enumerator = 0 /* the SDK object's guest address */, buffer = 0, length = 0,
           results = 0, size = 0;  // results/size: the block made at the create
  uint64_t own_row = 0;
  stats::BoardKey key;
  rp::stats_enum::Request request;
  std::vector<rp::stats::View> views;
  std::vector<uint32_t> guest_view_ids;  // original guest view IDs to restore into X_USER_STATS_VIEW on completion
  uint32_t began_ms = 0;
  bool ready = false /* the results block is final */, want_refused = false, enumerated = false /* claimed */;
  bool no_world = false;  // M1 U16b-1 (R358): a vote-totals board (HasVoteTotalView), failed by Decide's row 0
};

enum class Verdict { kWait, kWantAgain, kServeBuilt, kServe, kWantTop, kServeOwnRow, kFail };

// R318: the key AskFor gives a by-rank create at pivot 1 (the board's top page), the rows kept.
inline stats::BoardKey TopKeyOf(const stats::BoardKey& key) {
  stats::BoardKey top;
  top.view = key.view;
  top.mode = stats::kModeFromRank;
  top.start_rank = 1;
  top.xuid = 0;
  top.rows = key.rows;
  return top;
}

struct Decision {
  Verdict verdict;
  // kFail only: "no world rankings", "no client", "dropped", "no answer", "max wait" or "want refused"
  std::string why;
};

struct BoardState {
  std::optional<wire::BoardPage> fresh;  // Boards::Get at now
  stats::FetchFate fate = stats::FetchFate::kNone;
  std::optional<uint32_t> sent_ms;  // Boards::SentAt
  bool client_up = false;
};

// The age of a stamp at now (M1 B3 fix 1, R324): uint32_t(now - stamp) read as int32_t, a NEGATIVE value (a stamp up to
// 2^31 ms in the future) counted as 0. Why: the wiring reads the frame's now before a stamp can be taken later in the
// same frame (NextWant(Now()) inside the Boards step) or on another thread (began_ms), so a stamp a few ms newer than
// now is normal; the plain unsigned difference read it as about 4.29e9 and failed the hold at once. Ages 0 to 2^31 - 1
// are unchanged, so the clock's wrap still works (began 0xFFFFF000, now past 0).
inline uint32_t AgeMs(uint32_t now_ms, uint32_t stamp_ms) {
  const int32_t age = int32_t(now_ms - stamp_ms);
  return age < 0 ? 0u : uint32_t(age);
}

// M1 U16b-1 (R358, G1): true iff any of the create's views is a world-aggregate character-stats view
// (stats::kVoteTotalViews 0x12-0x15: WORLD RANKING > Popularity / Strength).
inline bool HasVoteTotalView(const std::vector<rp::stats::View>& views) {
  for (const rp::stats::View& view : views) {
    for (const uint32_t v : stats::kVoteTotalViews) {
      if (v == view.id) return true;
    }
  }
  return false;
}

inline Decision Decide(const Hold& hold, uint32_t now_ms, const BoardState& s) {
  if (hold.no_world) return {Verdict::kFail, "no world rankings"};  // row 0 (M1 U16b-1, R358)
  if (hold.ready) return {Verdict::kServeBuilt, ""};
  if (hold.want_refused) return {Verdict::kFail, "want refused"};
  if (!s.client_up) return {Verdict::kFail, "no client"};
  if (s.fresh) {
    if (!s.fresh->rows.empty()) return {Verdict::kServe, ""};
    if (s.fresh->total > 0 && hold.key.mode == stats::kModeAround) return {Verdict::kWantTop, ""};
    // Graceful fallback against older servers that do not aggregate 0x12-0x15 (and therefore return Total=0, Rows=[]):
    // never serve an own-row (rank 0) for 0x12-0x15, because DOA4's rank_ListScreenUpdate retries lbread_Page(0) in a
    // loop whenever pRows[0].dwRank != 1. Fail with "no world rankings" (FailKind::kNoWorld) instead.
    if (HasVoteTotalView(hold.views)) return {Verdict::kFail, "no world rankings"};
    return {Verdict::kServeOwnRow, ""};
  }
  if (s.fate == stats::FetchFate::kFailed) return {Verdict::kFail, "dropped"};
  if (AgeMs(now_ms, hold.began_ms) >= kHoldMaxMs) return {Verdict::kFail, "max wait"};
  if (s.sent_ms && s.fate != stats::FetchFate::kWaitingWrite && AgeMs(now_ms, *s.sent_ms) >= kHoldSendMs) {
    return {Verdict::kFail, "no answer"};
  }
  if (s.fate == stats::FetchFate::kNone) return {Verdict::kWantAgain, ""};
  return {Verdict::kWait, ""};
}

// The mark kind a failed hold's completion carries (rp_board_fail.h): kNoWorld for a no_world hold or an empty
// world-aggregate fallback ("no world rankings"), else kDownload.
inline rp::board_fail::FailKind FailKindOf(const Hold& hold, std::string_view why = "") {
  return (hold.no_world || why == "no world rankings") ? rp::board_fail::FailKind::kNoWorld
                                                       : rp::board_fail::FailKind::kDownload;
}

inline bool InAllowList(const rp::stats_enum::Request& request, const std::vector<rp::stats::View>& views) {
  if (request.type > 2 || request.rows > 10 || request.specs_count != 1 || views.size() != 1) return false;
  for (const uint32_t v : kBoardViews) {
    if (v == views[0].id) return true;
  }
  return false;
}

enum class ClaimResult { kClaimed, kAgain /* second enumerate on a claimed handle: answer 0x12 */, kNotMine };

struct HoldCounters {
  uint32_t marks_dropped = 0;  // the oldest unclaimed mark dropped for a new one (full)
  uint32_t marks_refused = 0;  // a Mark refused: every entry claimed
  uint32_t replaced = 0;       // a claimed hold dropped by a claim on its overlapped
};

// Not thread-safe: its owner keeps it under a lock.
class HoldList {
 public:
  bool Mark(Hold hold) {
    hold.enumerated = false;
    for (auto it = holds_.begin(); it != holds_.end(); ++it) {
      if (!it->enumerated && it->handle == hold.handle) {  // a new create on the same handle: the newest mark
        holds_.erase(it);
        holds_.push_back(std::move(hold));
        return true;
      }
    }
    if (holds_.size() >= kMaxHolds) {
      auto oldest = holds_.begin();
      while (oldest != holds_.end() && oldest->enumerated) ++oldest;
      if (oldest == holds_.end()) {
        ++counters_.marks_refused;
        return false;
      }
      holds_.erase(oldest);
      ++counters_.marks_dropped;
    }
    holds_.push_back(std::move(hold));
    return true;
  }

  ClaimResult Claim(uint32_t handle, uint32_t enumerator, uint32_t buffer, uint32_t length, uint32_t overlapped) {
    size_t mine = holds_.size();
    bool again = false;
    for (size_t i = 0; i < holds_.size(); ++i) {
      if (holds_[i].handle != handle || holds_[i].enumerator != enumerator) continue;
      if (!holds_[i].enumerated) {
        mine = i;
        break;
      }
      again = true;
    }
    if (mine == holds_.size()) return again ? ClaimResult::kAgain : ClaimResult::kNotMine;
    holds_[mine].buffer = buffer;
    holds_[mine].length = length;
    holds_[mine].overlapped = overlapped;
    holds_[mine].enumerated = true;
    for (size_t i = 0; i < holds_.size();) {  // another hold's overlapped: that hold is dropped, never completed
      if (i != mine && holds_[i].enumerated && holds_[i].overlapped == overlapped) {
        holds_.erase(holds_.begin() + std::ptrdiff_t(i));
        if (i < mine) --mine;
        ++counters_.replaced;
      } else {
        ++i;
      }
    }
    return ClaimResult::kClaimed;
  }

  std::optional<Hold> Remove(uint32_t overlapped) {
    for (auto it = holds_.begin(); it != holds_.end(); ++it) {
      if (it->enumerated && it->overlapped == overlapped) {
        Hold h = std::move(*it);
        holds_.erase(it);
        return h;
      }
    }
    return std::nullopt;
  }

  void DropMark(uint32_t handle) {
    for (auto it = holds_.begin(); it != holds_.end(); ++it) {
      if (!it->enumerated && it->handle == handle) {
        holds_.erase(it);
        return;
      }
    }
  }

  std::vector<Hold>& All() { return holds_; }
  const std::vector<Hold>& All() const { return holds_; }
  HoldCounters counters() const { return counters_; }

 private:
  std::vector<Hold> holds_;  // oldest first
  HoldCounters counters_;
};

// M1 B3 Task 3b (R335/R336): THE ENUMERATOR REFERENCES of the list's entries, kept by the owner beside its HoldList
// under the same lock. Every entry, mark or claim, has exactly one, keyed by the entry's pair (handle, enumerator):
// while a reference lives its object's guest address cannot be given to another object, so the pair names one entry (a
// handle key alone confuses a replace on the same handle and a claimed (H, A) beside a new mark (H, B), R326; R336c).
// Ref is the owner's reference type (rp_live.cpp: an SDK object_ref; the host test: a fake); no SDK type is named here.
template <class Ref>
struct KeptRef {
  uint32_t handle = 0, enumerator = 0;  // the entry's Hold::handle and Hold::enumerator
  Ref ref;
};

// The references a lock section took out of the kept set: a FIXED capacity of kMaxHolds (no allocation), released when
// the holder is destroyed, which the owner declares BEFORE its lock_guard so a last release runs after the lock.
template <class Ref>
struct OutRefs {
  std::array<Ref, kMaxHolds> refs{};
  size_t count = 0;
};

// Moves into `out` every kept reference whose (handle, enumerator) matches no entry of `list` (its entry left by a
// replace, an eviction, a Claim's replaced hold, Remove or DropMark), keeping the rest in their order, erased in place.
// It never allocates and never throws for a noexcept-movable Ref, and has no capacity precondition: run at a section's
// end, the orphans are at most kept.size() <= kMaxHolds. Were `out` full, an orphan would stay in `kept` (moved out by
// a later run), never released here.
template <class Ref>
void ReleaseOrphans(const HoldList& list, std::vector<KeptRef<Ref>>& kept, OutRefs<Ref>& out) {
  size_t w = 0;  // the next kept slot: entries [0, w) are the references kept so far, in their order
  for (size_t r = 0; r < kept.size(); ++r) {
    bool listed = false;
    for (const Hold& h : list.All()) {
      if (h.handle == kept[r].handle && h.enumerator == kept[r].enumerator) {
        listed = true;
        break;
      }
    }
    if (!listed && out.count < out.refs.size()) {
      out.refs[out.count++] = std::move(kept[r].ref);
      continue;
    }
    if (w != r) kept[w] = std::move(kept[r]);
    ++w;
  }
  kept.erase(kept.begin() + std::ptrdiff_t(w), kept.end());  // moved-from (empty) tails only: nothing released
}

}  // namespace doa4::rpo::board_hold
