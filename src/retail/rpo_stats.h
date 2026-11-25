// Real online, milestone 1: the player's own stats rows in memory and the wire's stats write (plan Task 16a; rulings
// R122-R124, R133; design 7.4 "WELCOME carries the player's own stats views", 7.7), and the ranking boards' cache (Task
// 16b, below). No SDK, no file, no socket.
//
// THE ID MAP (R122). The game's property ids are 32-bit with the type in the top four bits (rp_stats.h; ValueSize reads
// the size from them); the wire's PROP has a u16 prop_id and a type 1-3 (WIRE.md:68). prop_id = (id >> 28) << 12 |
// (id & 0xFFF), defined only when (id & 0x0FFFF000) == 0. The wire type by the id's top four bits, as the proof sizes the
// value: 0 (context), 1 (int32), 5 (float) -> type 1, the value's 4 bytes in raw[0..3], raw[4..7] zero; 2 (int64),
// 7 (datetime) -> type 2; 3 (double) -> type 3. Bits 4 and 6 (wide string, binary) carry no value: such a property is
// skipped, as the proof skips it. Top bits 8-15, non-zero bits 12-27, a record key that is not "p" and 8 hex digits, or a
// value whose width is not its type's (8 hex digits for a 4-byte type, 16 for an 8-byte one): THAT property is left out
// of the wire write and of the in-memory row, counted (left_out) and stopped on (detail::Stop: a debug assert, R34's
// stop and report); the rest of the write goes. A value is the proof's record value (8 or 16 hex digits, rp_stats.h:63-64,
// either case) read as an unsigned number N; raw = N little-endian (WIRE.md:68 "the value in the low bytes, the rest
// zero"). The read side inverts the map: the id from prop_id >> 12 and prop_id & 0xFFF, the value as 8 lowercase hex
// digits (4-byte types) or 16; a prop whose wire type is not its top bits' type, a type 1 prop with non-zero raw[4..7],
// or top bits 4, 6, 8-15, is skipped and counted (seed_skipped).
//
// THE OP (R123): a PROP's op is 1 (sum) when rp_stats.h FindTitleProperty(view, id) is non-null and its `sum` is true,
// else 0 (set; a property the view's table does not hold, a view not in the table). A sum PROP carries the WRITTEN value
// (the delta), never the summed result. The in-memory row applies rp_stats.h SumCombine(view) to the same written record
// (one table decides both): a sum adds to the row's value (AddHex: 8 digits as 32-bit, 16 as 64-bit, wrapping; the server
// refuses a wrapping sum with status 2 instead), a set replaces it, and keys the write does not name are kept (as the
// proof's Store::WriteStats merge).
//
// Views (R124, R133): the player's own rows, one Record per view id. Seed replaces every row with the WELCOME's views (a
// VIEW with 0 props, or with every prop skipped, is "no row", WIRE.md:69). Apply takes ONE game write (all its views, in
// the game's order; a view twice applies in turn, as the server does) and returns ONE wire::StatsWrite: a fresh write_id
// from rpo::crypto OsRandom (a failed OsRandom is counted and the id made from a process counter and the clock instead),
// the xuid as given, one VIEW per written view that has at least one property the wire carries. It applies the same
// properties to the rows. Its own mutex, a leaf (nothing else is called while it is held), held for each whole call:
// StatsEnum runs on a guest thread's synchronous hook and StatsRead/StatsWrite on the frame step.
//
// What one hostile WELCOME can make this keep (#0884): at most 255 views of at most 64 props (the codec's bounds; one
// frame holds at most about 5400 props in all), each a key of 9 bytes and a value of 8 or 16 hex digits, until the
// process ends; nothing else is done with them but answering the game's own reads.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "rp_meet.h"
#include "rp_stats.h"  // Task 16b: the proof's views and rows source (GuestRows, AskFor)
#include "rpo_wire.h"

namespace doa4::rpo::stats {

// One property of a game write as a PROP (op from the title table for `view`); no value when the wire does not carry
// it (top bits 4 or 6: skipped, no stop) or cannot (the header's left-out cases: detail::Stop is called).
std::optional<wire::Prop> ToWireProp(uint32_t view, uint32_t id, const std::string& hex);
// A PROP as the game's (id, value hex); no value when it is skipped (the header's read side).
std::optional<std::pair<uint32_t, std::string>> FromWireProp(const wire::Prop& prop);

struct ViewsCounters {
  uint32_t left_out = 0;         // properties of game writes the wire cannot carry
  uint32_t seed_skipped = 0;     // WELCOME props skipped
  uint32_t random_failures = 0;  // OsRandom failed for a write_id
};

class Views {
 public:
  void Seed(const std::vector<wire::View>& views);
  std::optional<rp::meet::Record> Read(uint32_t view) const;
  wire::StatsWrite Apply(uint64_t xuid, const std::vector<std::pair<uint32_t, rp::meet::Record>>& views);
  ViewsCounters counters() const;
  void Clear();  // every row and counter (the process's test reset)

 private:
  mutable std::mutex mu_;  // a leaf: held for each whole call, never across a call out
  std::map<uint32_t, rp::meet::Record> rows_;
  ViewsCounters counters_;
  uint64_t fallback_ids_ = 0;
};

// ======== Boards (plan Task 16, part 16b; rulings R145-R153, R156) ========
//
// THE ASK (R147). A game create (rp_enum.h Request: type, pivot, rows; its decoded specs) becomes a BOARD_READ key:
// type 0 (by id) with pivot X -> mode 1 (around xuid), xuid X, start_rank 0; type 1 (rank) or 2 (rank per spec) with
// pivot P -> mode 0 (from rank), start_rank P (clamped to 32 bits, R156), xuid 0; rows = min(game rows,
// wire::kMaxBoardRows). The ask's rating_prop is RatingPropOf(view): the view's 65534 property (rp_stats.h
// kTitleColumns) through the id map (WirePropId, THE ID MAP above). No key, with the reason the create's log line names,
// for (checked in this order): type 3 "by rating" (no wire mode); a specs count other than 1 "specs not 1"; views 0x12 to
// 0x15 "vote totals" (kVoteTotalViews); a view with no 65534 entry "no rating column"; a rating id outside the map "no
// wire rating" (no view of the title table has one: the branch guards a table regenerated later).
//
// THE CACHE (R148; a deviation from plan :403's signatures). Pages by BoardKey {view, mode, start_rank, xuid, rows},
// equality on all five. Stale(key, now) is true when no page is held for the key, when an own stats write marked it
// (MarkStale), or when now - stamp >= kBoardFreshMs by UNSIGNED 32-bit difference (rp::async::NowMs wraps; a stamp newer
// than `now`, possible when the reader read its clock before a Put, therefore reads stale: the harmless direction, the
// own row and one more fetch). Get(key, now) gives the page only while it is not Stale. Put(key, page, now) stamps the
// page with `now`, passes every row name through SanitiseName (rpo_identity.h; before the lock: a pure function) and
// drops it, counted, when its view_id is not the key's view or its rating_prop is not RatingPropOf(key.view); a Put of a
// key not held while kMaxBoardPages pages are held first evicts the page with the oldest stamp (the largest unsigned age
// at `now`), counted. Want(key) queues a fetch; false, counted, for a key already wanted or in flight, or while
// kMaxBoardWants keys wait to be sent (keys in flight are not counted there: OnFrame keeps at most two). NextWant() moves
// the oldest wanted key to in flight; Done(key) ends its flight (after its Put or its drop). One leaf mutex, held for each
// whole call, never across a call out.
//
// THE GUEST ROWS (R150). GuestRows(page) gives the ids (the page's xuids in page order) and a rows source for rp_enum.h
// BuildPageResults: for each id, the next unused page row of that xuid (so a page naming one xuid twice gives each row
// once): its props mapped back by FromWireProp (a prop it refuses is skipped and counted in *skipped) into a record, the
// row from rp_stats.h RowFromRecord(view, record, asked columns) (rank 1, rating 0, no column when the record gives no
// row), then rank = the page row's rank and name = its name.
//
// What one hostile BOARD can make the game keep (R153, #0884): a page is at most 10 rows (the codec) of a 15-byte name
// and 64 props of 12 bytes each, so about 8 KB; the cache keeps at most 32 pages (about 250 KB) until they are evicted or
// the process ends, and answers each for at most 60 s after its Put; the wants at most 8 keys. Each create's results
// block is the size the game's own request gives (rp_enum.h BufferSize), page or not.
inline constexpr uint32_t kBoardFreshMs = 60000;
inline constexpr size_t kMaxBoardPages = 32;
inline constexpr size_t kMaxBoardWants = 8;
inline constexpr uint8_t kModeFromRank = 0, kModeAround = 1;  // BOARD_READ mode (WIRE.md:58)
// vote totals: no player board, R145
inline constexpr std::array<uint32_t, 4> kVoteTotalViews = {0x12, 0x13, 0x14, 0x15};

// The id map alone: the wire prop_id of a game property id, or none outside the map (top bits 4, 6, 8-15, or non-zero
// bits 12-27). No stop (ToWireProp's stops are for game writes).
std::optional<uint16_t> WirePropId(uint32_t id);
// The view's rating property (its 65534 entry) as a wire prop_id, or none.
std::optional<uint16_t> RatingPropOf(uint32_t view);

struct BoardKey {
  uint32_t view = 0;
  uint8_t mode = 0;
  uint32_t start_rank = 0;
  uint64_t xuid = 0;
  uint8_t rows = 0;
  bool operator==(const BoardKey&) const = default;
};
struct BoardAsk {
  std::optional<BoardKey> key;
  std::string reason;  // empty with a key
};
BoardAsk AskFor(uint32_t type, uint64_t pivot, uint32_t rows, const std::vector<rp::stats::View>& views);

struct BoardsCounters {
  uint32_t puts = 0, dropped = 0, evicted = 0, wants_refused = 0;
};

class Boards {
 public:
  std::optional<wire::BoardPage> Get(const BoardKey& key, uint32_t now_ms) const;
  bool Stale(const BoardKey& key, uint32_t now_ms) const;
  bool Held(const BoardKey& key) const;  // a page is held for the key, fresh or stale
  bool Put(const BoardKey& key, wire::BoardPage page, uint32_t now_ms);  // false: dropped
  bool Want(const BoardKey& key);
  std::optional<BoardKey> NextWant();
  void Done(const BoardKey& key);
  void MarkStale(uint32_t view);
  size_t InFlight() const;
  size_t Pages() const;
  BoardsCounters counters() const;
  void Clear();  // every page, want and counter (the process's test reset)

 private:
  struct Page {
    BoardKey key;
    wire::BoardPage page;
    uint32_t stamp = 0;
    bool stale = false;
  };
  mutable std::mutex mu_;  // a leaf: held for each whole call, never across a call out
  std::vector<Page> pages_;
  std::vector<BoardKey> wants_, flying_;
  BoardsCounters counters_;
};

struct GuestPage {
  std::vector<uint64_t> ids;
  rp::stats::RowsSource rows;
};
GuestPage GuestRows(const wire::BoardPage& page, uint32_t* skipped);

namespace detail {
// R34's stop and report: with a hook set (host tests only) the hook gets the text and the caller goes on as a release
// build does; with none, a debug assert (a no-op under NDEBUG, then the caller drops, counts and logs).
void Stop(const std::string& what);
using StopHook = std::function<void(const std::string& what)>;
void SetStopHookForTest(StopHook hook);
}  // namespace detail

}  // namespace doa4::rpo::stats
