// Real online, milestone 1: the player's own stats rows in memory and the wire's stats write (plan Task 16a; rulings
// R122-R124, R133; design 7.4 "WELCOME carries the player's own stats views", 7.7). No SDK, no file, no socket.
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

namespace detail {
// R34's stop and report: with a hook set (host tests only) the hook gets the text and the caller goes on as a release
// build does; with none, a debug assert (a no-op under NDEBUG, then the caller drops, counts and logs).
void Stop(const std::string& what);
using StopHook = std::function<void(const std::string& what)>;
void SetStopHookForTest(StopHook hook);
}  // namespace detail

}  // namespace doa4::rpo::stats
