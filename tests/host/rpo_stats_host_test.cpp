// Host test for the game's stats rows in memory and the wire's stats write (src/retail/rpo_stats.h, rpo_stats.cpp; real
// online plan Task 16a, rulings R122-R124, R133). Built and run by run_rpo_stats_test.bat (with rp_stats.cpp for the
// title table and the sum, rpo_wire.cpp, rpo_crypto.cpp over Monocypher, bcrypt.lib). Writes no file, opens no socket.
//
// Oracles: the brief's item 3 id map and value rule (prop_id = (nibble << 12) | low 12 bits; wire type by nibble: 0, 1,
// 5 -> 1; 2, 7 -> 2; 3 -> 3; 4 and 6 no value; 8-15 or bits 12-27 refused; raw = the record's hex read as an unsigned
// number, little-endian), WIRE.md:68 (PROP), item 4 (op from the title table, rp_stats.h:228-296; the fixtures name the
// table rows they rest on) and the plan's Step 1 rows. Expected raw bytes are written out as literals here.
//
// Wrong implementations each group excludes are named at the group.

#include "../../src/retail/rp_stats.h"
#include "../../src/retail/rpo_board_hold.h"  // M1 B3: kBoardViews and TopKeyOf (header-only)
#include "../../src/retail/rpo_stats.h"
#include "../../src/retail/rpo_wire.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <optional>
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

namespace rs = doa4::rpo::stats;
namespace wire = doa4::rpo::wire;
using Record = doa4::rp::meet::Record;
using Raw = std::array<uint8_t, 8>;
using ViewList = std::vector<std::pair<uint32_t, Record>>;

namespace {

constexpr uint64_t kOwn = 0x0009000000010203ull;

std::vector<std::string> g_stops;
// T1.7: outside the groups that expect a stop, a stop is a counted failure, never the code's debug assert (an abort
// would hide every later check).
int g_unexpected_stops = 0;
void DefaultStops() {
  rs::detail::SetStopHookForTest([](const std::string& what) {
    ++g_unexpected_stops;
    std::printf("FAIL unexpected stop: %s\n", what.c_str());
    std::fflush(stdout);
  });
}
void CatchStops() {
  g_stops.clear();
  rs::detail::SetStopHookForTest([](const std::string& what) { g_stops.push_back(what); });
}

wire::Prop P(uint16_t id, uint8_t type, Raw raw, uint8_t op = 0) {
  wire::Prop p;
  p.prop_id = id;
  p.op = op;
  p.type = type;
  p.raw = raw;
  return p;
}

wire::View V(uint32_t id, std::vector<wire::Prop> props) {
  wire::View v;
  v.view_id = id;
  v.props = std::move(props);
  return v;
}

// The PROP of `prop_id` in the write's view `view` (first such view), or none.
std::optional<wire::Prop> Find(const wire::StatsWrite& w, uint32_t view, uint16_t prop_id) {
  for (const wire::View& v : w.views) {
    if (v.view_id != view) continue;
    for (const wire::Prop& p : v.props)
      if (p.prop_id == prop_id) return p;
  }
  return std::nullopt;
}

size_t PropsIn(const wire::StatsWrite& w) {
  size_t n = 0;
  for (const wire::View& v : w.views) n += v.props.size();
  return n;
}

std::string Get(const std::optional<Record>& r, const std::string& key) {
  if (!r) return "<no row>";
  const auto it = r->find(key);
  return it == r->end() ? "<no key>" : it->second;
}

// ---- the id map and the value (item 3) ----
// Wrong versions: the low 16 bits as the id (0x20001009 would pass as 0x1009), the nibble kept in its place, a middle
// bit (12-27) not refused, nibble 5 or 0 sent as their own type, nibble 7 as type 1, big-endian raw, an int32's sign
// spread into raw[4..7], nibbles 4/6 sent with no value, nibbles 8-15 sent.
void IdMap() {
  CatchStops();
  struct Row {
    uint32_t id;
    const char* hex;
    uint16_t prop_id;
    uint8_t type;
    Raw raw;
  };
  const Row rows[] = {
      {0x00000005, "00000000", 0x0005, 1, {0, 0, 0, 0, 0, 0, 0, 0}},                              // context (calls.md 6b)
      {0x10000014, "80000001", 0x1014, 1, {0x01, 0, 0, 0x80, 0, 0, 0, 0}},                        // int32, top bit set
      {0x50000003, "3f800000", 0x5003, 1, {0x00, 0x00, 0x80, 0x3f, 0, 0, 0, 0}},                  // float 1.0
      {0x20000018, "0000000000002580", 0x2018, 2, {0x80, 0x25, 0, 0, 0, 0, 0, 0}},                // int64 9600
      {0x2000000b, "ffffffffffffffff", 0x200b, 2, {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff}},  // -1
      {0x70000002, "0102030405060708", 0x7002, 2, {8, 7, 6, 5, 4, 3, 2, 1}},                      // datetime
      {0x30000fff, "3ff0000000000000", 0x3fff, 3, {0, 0, 0, 0, 0, 0, 0xf0, 0x3f}},                // double 1.0
  };
  for (const Row& r : rows) {
    const std::optional<wire::Prop> p = rs::ToWireProp(0x99, r.id, r.hex);
    CHECK(p.has_value());
    if (!p) continue;
    CHECK(p->prop_id == r.prop_id);
    CHECK(p->type == r.type);
    CHECK(p->raw == r.raw);
    CHECK(p->op == 0);  // view 0x99 is in no table: a set
    const std::optional<std::pair<uint32_t, std::string>> back = rs::FromWireProp(*p);
    CHECK(back.has_value() && back->first == r.id && back->second == r.hex);
  }
  CHECK(g_stops.empty());
  // no value: wide string, binary (the proof stores none)
  CHECK(!rs::ToWireProp(0x99, 0x40000001, "00000000").has_value());
  CHECK(!rs::ToWireProp(0x99, 0x60000001, "0000000000000000").has_value());
  CHECK(g_stops.empty());  // skipped exactly as the proof skips them: no stop
  // refused: nibbles 8-15 and middle bits, each a stop (R34)
  const uint32_t refused[] = {0x80000001, 0xF0000FFF, 0x20001009, 0x28000009, 0x00010005};
  for (uint32_t id : refused) {
    g_stops.clear();
    CHECK(!rs::ToWireProp(0x99, id, "0000000000000001").has_value());
    CHECK(g_stops.size() == 1);
  }
  // the widest legal id: low 12 bits all set
  {
    const std::optional<wire::Prop> p = rs::ToWireProp(0x99, 0x20000fff, "0000000000000001");
    CHECK(p.has_value() && p->prop_id == 0x2fff);
  }
  // a value whose width is not its class's: left out, a stop
  g_stops.clear();
  CHECK(!rs::ToWireProp(0x99, 0x10000014, "0000000000000001").has_value());
  CHECK(!rs::ToWireProp(0x99, 0x20000018, "00000001").has_value());
  CHECK(!rs::ToWireProp(0x99, 0x20000018, "000000000000000g").has_value());
  CHECK(g_stops.size() == 3);
  DefaultStops();
}

// The read side (item 3): a prop whose wire type is not its nibble's, a type 1 with raw[4..7] not zero, nibbles 4/6 and
// 8-15: skipped. Wrong versions: the type read from the wire instead of the nibble, the high bytes ignored.
void FromWire() {
  CHECK(!rs::FromWireProp(P(0x2018, 1, {1, 0, 0, 0, 0, 0, 0, 0})).has_value());  // nibble 2 as type 1
  CHECK(!rs::FromWireProp(P(0x1014, 2, {1, 0, 0, 0, 0, 0, 0, 0})).has_value());  // nibble 1 as type 2
  CHECK(!rs::FromWireProp(P(0x3001, 2, {1, 0, 0, 0, 0, 0, 0, 0})).has_value());  // nibble 3 as type 2
  CHECK(!rs::FromWireProp(P(0x7001, 3, {1, 0, 0, 0, 0, 0, 0, 0})).has_value());  // nibble 7 as type 3
  CHECK(!rs::FromWireProp(P(0x5001, 2, {1, 0, 0, 0, 0, 0, 0, 0})).has_value());  // nibble 5 as type 2
  CHECK(!rs::FromWireProp(P(0x1014, 1, {1, 0, 0, 0, 0, 0, 0, 1})).has_value());  // int32, raw[7] set
  CHECK(!rs::FromWireProp(P(0x1014, 1, {1, 0, 0, 0, 1, 0, 0, 0})).has_value());  // int32, raw[4] set
  CHECK(!rs::FromWireProp(P(0x4001, 1, {})).has_value());
  CHECK(!rs::FromWireProp(P(0x6001, 2, {})).has_value());
  CHECK(!rs::FromWireProp(P(0x8001, 2, {})).has_value());
  CHECK(!rs::FromWireProp(P(0xF001, 2, {})).has_value());
  const auto ok = rs::FromWireProp(P(0x0005, 1, {0x78, 0x56, 0x34, 0x12, 0, 0, 0, 0}));
  CHECK(ok.has_value() && ok->first == 0x00000005 && ok->second == "12345678");
}

// ---- Views (items 3-5, R133) ----

// Plan Step 1: seed a sum property at 5, Apply +3: Read gives 8, the wire PROP is op 1 value 3 (not 8); applied twice
// (T2.8): 11, the second PROP still 3. Table: view 0x0B 0x20000009 sum (rp_stats.h:229). Wrong versions: the result
// on the wire, op from anything but the table, the in-memory row set to the written value, a second apply that adds
// to the seed instead of the row.
void SumAndSet() {
  rs::Views v;
  v.Seed({V(0x0B, {P(0x2009, 2, {5, 0, 0, 0, 0, 0, 0, 0})}), V(0x0E, {P(0x2015, 2, {5, 0, 0, 0, 0, 0, 0, 0})})});
  CHECK(Get(v.Read(0x0B), "p20000009") == "0000000000000005");
  const wire::StatsWrite w1 = v.Apply(kOwn, {{0x0B, {{"p20000009", "0000000000000003"}}}});
  CHECK(w1.xuid == kOwn);
  CHECK(Get(v.Read(0x0B), "p20000009") == "0000000000000008");
  const auto p1 = Find(w1, 0x0B, 0x2009);
  CHECK(p1.has_value() && p1->op == 1 && p1->type == 2 && p1->raw == (Raw{3, 0, 0, 0, 0, 0, 0, 0}));
  const wire::StatsWrite w2 = v.Apply(kOwn, {{0x0B, {{"p20000009", "0000000000000003"}}}});
  CHECK(Get(v.Read(0x0B), "p20000009") == "000000000000000b");
  const auto p2 = Find(w2, 0x0B, 0x2009);
  CHECK(p2.has_value() && p2->op == 1 && p2->raw == (Raw{3, 0, 0, 0, 0, 0, 0, 0}));
  // a set property: view 0x0E 0x20000015 last (rp_stats.h:236): op 0 with the new value
  const wire::StatsWrite w3 = v.Apply(kOwn, {{0x0E, {{"p20000015", "0000000000000003"}}}});
  CHECK(Get(v.Read(0x0E), "p20000015") == "0000000000000003");
  const auto p3 = Find(w3, 0x0E, 0x2015);
  CHECK(p3.has_value() && p3->op == 0 && p3->raw == (Raw{3, 0, 0, 0, 0, 0, 0, 0}));
}

// #0759: the same property is sum in view 0x0D and set in 0x0E (rp_stats.h:235-236), in ONE write (R133: one write
// carries all its views). Wrong versions: op by property alone, the views of one write split or reordered.
void SameIdTwoViews() {
  rs::Views v;
  v.Seed({V(0x0D, {P(0x2015, 2, {5, 0, 0, 0, 0, 0, 0, 0})}), V(0x0E, {P(0x2015, 2, {5, 0, 0, 0, 0, 0, 0, 0})})});
  const wire::StatsWrite w = v.Apply(kOwn, {{0x0D, {{"p20000015", "0000000000000003"}}},
                                            {0x0E, {{"p20000015", "0000000000000003"}}}});
  CHECK(w.views.size() == 2 && w.views[0].view_id == 0x0D && w.views[1].view_id == 0x0E);
  const auto sum = Find(w, 0x0D, 0x2015);
  const auto set = Find(w, 0x0E, 0x2015);
  CHECK(sum.has_value() && sum->op == 1);
  CHECK(set.has_value() && set->op == 0);
  CHECK(Get(v.Read(0x0D), "p20000015") == "0000000000000008");
  CHECK(Get(v.Read(0x0E), "p20000015") == "0000000000000003");
}

// calls.md 6b: p2000000b written ffffffffffffffff (-1) in view 0x0C, sum (rp_stats.h:231): raw eight 0xff, in memory
// 5 + (-1) = 4. An int32 sum (view 0x0D 0x10000014, rp_stats.h:234) whose value has the top bit set: raw 01 00 00 80 and
// zero high bytes. Wrong versions: a sign-extended int32 raw (the server refuses it, WIRE.md:73), a subtraction lost.
void NegativeAndInt32() {
  rs::Views v;
  v.Seed({V(0x0C, {P(0x200b, 2, {5, 0, 0, 0, 0, 0, 0, 0})})});
  const wire::StatsWrite w = v.Apply(kOwn, {{0x0C, {{"p2000000b", "ffffffffffffffff"}}},
                                            {0x0D, {{"p10000014", "80000001"}}}});
  const auto neg = Find(w, 0x0C, 0x200b);
  CHECK(neg.has_value() && neg->op == 1 && neg->type == 2 &&
        neg->raw == (Raw{0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff}));
  CHECK(Get(v.Read(0x0C), "p2000000b") == "0000000000000004");
  const auto i32 = Find(w, 0x0D, 0x1014);
  CHECK(i32.has_value() && i32->op == 1 && i32->type == 1 && i32->raw == (Raw{0x01, 0, 0, 0x80, 0, 0, 0, 0}));
  CHECK(Get(v.Read(0x0D), "p10000014") == "80000001");  // no row before: stored as written
}

// The in-memory merge keeps keys a write does not name (as Store::WriteStats, rp_stats.h:65); a view with no row takes
// the written record. Wrong versions: the row replaced by the written record.
void MergeKeepsKeys() {
  rs::Views v;
  v.Seed({V(0x0D, {P(0x200e, 2, {1, 0, 0, 0, 0, 0, 0, 0}), P(0x2010, 2, {2, 0, 0, 0, 0, 0, 0, 0})})});
  v.Apply(kOwn, {{0x0D, {{"p20000010", "0000000000000001"}}}});
  const std::optional<Record> r = v.Read(0x0D);
  CHECK(r.has_value() && r->size() == 2);
  CHECK(Get(r, "p2000000e") == "0000000000000001");
  CHECK(Get(r, "p20000010") == "0000000000000003");  // 0x0D 0x20000010 sum (rp_stats.h:233)
  CHECK(!v.Read(0x11).has_value());
  v.Apply(kOwn, {{0x11, {{"p2000000b", "0000000000000001"}, {"p00000005", "00000000"}}}});
  CHECK(Get(v.Read(0x11), "p2000000b") == "0000000000000001");
  CHECK(Get(v.Read(0x11), "p00000005") == "00000000");
}

// Two Apply calls have different write_ids (from OsRandom); neither is all zero.
void WriteIds() {
  rs::Views v;
  const wire::StatsWrite a = v.Apply(kOwn, {{0x0F, {{"p20000018", "0000000000002580"}}}});
  const wire::StatsWrite b = v.Apply(kOwn, {{0x0F, {{"p20000018", "0000000000002580"}}}});
  CHECK(a.write_id != b.write_id);
  CHECK(a.write_id != (std::array<uint8_t, 16>{}));
  CHECK(b.write_id != (std::array<uint8_t, 16>{}));
}

// A property the wire cannot carry is left out of the write AND of the row (both mirror the server), counted, a stop
// each; the rest of the write goes. A record key that is not p<8 hex> is left out the same way.
void LeftOut() {
  CatchStops();
  rs::Views v;
  const wire::StatsWrite w =
      v.Apply(kOwn, {{0x0D, {{"p20001009", "0000000000000001"}, {"p20000012", "0000000000000002"}, {"x1", "00000001"}}}});
  CHECK(PropsIn(w) == 1);
  CHECK(Find(w, 0x0D, 0x2012).has_value());
  CHECK(g_stops.size() == 2);
  CHECK(v.counters().left_out == 2);
  const std::optional<Record> r = v.Read(0x0D);
  CHECK(r.has_value() && r->size() == 1 && Get(r, "p20000012") == "0000000000000002");
  // a view whose every property is left out is not on the wire and makes no row
  g_stops.clear();
  const wire::StatsWrite w2 = v.Apply(kOwn, {{0x1E, {{"p80000001", "0000000000000001"}}}});
  CHECK(w2.views.empty());
  CHECK(!v.Read(0x1E).has_value());
  CHECK(g_stops.size() == 1);
  DefaultStops();
}

// Seed (item 3, WIRE.md:69): a VIEW with 0 props is "no row"; skipped props are counted; a view whose props are all
// skipped is no row; a second Seed replaces the first. Wrong versions: an empty row for an empty VIEW, a mismatched
// prop kept under its nibble's key.
void SeedRules() {
  rs::Views v;
  v.Seed({V(0x0B, {}),
          V(0x0C, {P(0x2009, 1, {1, 0, 0, 0, 0, 0, 0, 0}), P(0x200a, 2, {7, 0, 0, 0, 0, 0, 0, 0})}),
          V(0x10, {P(0x1014, 1, {1, 0, 0, 0, 0, 1, 0, 0})}),
          V(0x11, {P(0x3001, 3, {0, 0, 0, 0, 0, 0, 0xf0, 0x3f}), P(0x7002, 2, {9, 0, 0, 0, 0, 0, 0, 0})})});
  CHECK(!v.Read(0x0B).has_value());
  const std::optional<Record> c = v.Read(0x0C);
  CHECK(c.has_value() && c->size() == 1 && Get(c, "p2000000a") == "0000000000000007");
  CHECK(!v.Read(0x10).has_value());
  CHECK(Get(v.Read(0x11), "p30000001") == "3ff0000000000000");
  CHECK(Get(v.Read(0x11), "p70000002") == "0000000000000009");
  CHECK(v.counters().seed_skipped == 2);
  v.Seed({V(0x0D, {P(0x0005, 1, {})})});
  CHECK(!v.Read(0x0C).has_value());
  CHECK(Get(v.Read(0x0D), "p00000005") == "00000000");
}

// Item 3: Seed(Apply's write) reads back the same record, over one property of every class the wire carries.
void RoundTrip() {
  const Record rec = {{"p00000005", "00000000"},         {"p10000014", "fffffffe"},
                      {"p50000003", "3f800000"},         {"p20000047", "0009000000000001"},
                      {"p70000002", "0102030405060708"}, {"p30000003", "c000000000000000"}};
  rs::Views a;
  const wire::StatsWrite w = a.Apply(kOwn, {{0x1A, rec}});
  CHECK(PropsIn(w) == rec.size());
  // the write survives the codec (the client sends its Encode)
  const std::optional<wire::StatsWrite> d = wire::DecodeStatsWrite(wire::Encode(w));
  CHECK(d.has_value());
  rs::Views b;
  b.Seed(d ? d->views : std::vector<wire::View>{});
  const std::optional<Record> r = b.Read(0x1A);
  CHECK(r.has_value() && *r == rec);
  CHECK(a.Read(0x1A).has_value() && *a.Read(0x1A) == rec);  // 0x1A is all "last" (rp_stats.h:272-291)
}

// Item 12 (R127): under online the stand-in's view line says "queued" or "not kept (<reason>)", never "stored" or
// "off", and shows no total (the server sums). Wrong versions: the kOnline kind printed through another kind's text.
void StandInLine() {
  namespace ps = doa4::rp::stats;
  ps::Property p;
  p.id = 0x20000015;
  p.type_byte = 2;
  p.value = {0, 0, 0, 0, 0, 0, 0, 1};
  const ps::WriteView wv{0x0D, 1, 0x40001000};
  const std::vector<ps::SumNote> sums = {{0x20000015, "0000000000000001", "0000000000000003", ps::SumCase::kAdded}};
  const std::string queued = ps::WriteViewLine(kOwn, wv, {p}, {ps::StoreResult::Kind::kOnline, {}}, sums);
  const std::string kept = ps::WriteViewLine(kOwn, wv, {p}, {ps::StoreResult::Kind::kOnline, "client ended"}, sums);
  const auto ends = [](const std::string& s, const std::string& tail) {
    return s.size() >= tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
  };
  CHECK(ends(queued, "] store=queued"));
  CHECK(ends(kept, "] store=not kept (client ended)"));
  for (const std::string* s : {&queued, &kept}) {
    CHECK(s->find("stored") == std::string::npos);
    CHECK(s->find("off") == std::string::npos);
    CHECK(s->find("total=") == std::string::npos);
  }
}

// ======== Task 16b: the boards cache (rpo_stats.h "Boards"; brief items 3, 4, 7; R145-R150, R156) ========

namespace ps16 = doa4::rp::stats;

wire::BoardRow Row(uint32_t rank, uint64_t xuid, std::string name, std::vector<wire::Prop> props = {}) {
  wire::BoardRow r;
  r.rank = rank;
  r.xuid = xuid;
  r.name = std::move(name);
  r.props = std::move(props);
  return r;
}
// A page as the server answers the ask for `view` (its view and the view's rating prop): view 0x0F -> 0x2018.
wire::BoardPage PageOf(uint32_t view, uint16_t rating, uint32_t total, std::vector<wire::BoardRow> rows) {
  wire::BoardPage p;
  p.view_id = view;
  p.rating_prop = rating;
  p.total = total;
  p.rows = std::move(rows);
  return p;
}
rs::BoardKey Key(uint32_t view, uint8_t mode, uint32_t start, uint64_t xuid, uint8_t rows) {
  rs::BoardKey k;
  k.view = view;
  k.mode = mode;
  k.start_rank = start;
  k.xuid = xuid;
  k.rows = rows;
  return k;
}
bool SameKey(const std::optional<rs::BoardKey>& a, const rs::BoardKey& b) { return a && *a == b; }
std::vector<ps16::View> One(uint32_t view) { return {ps16::View{view, {1, 2}}}; }

// Item 3 (R147): the ask per type and every no-fetch reason. Oracles: the brief's map (type 0 pivot X -> mode 1 xuid X
// start 0; 1/2 pivot P -> mode 0 start P xuid 0; rows min(rows, 10)); rating ids from rp_stats.h's table (0x0F 65534 =
// 0x20000018 -> 0x2018; 0x04 65534 = 0x20000007 -> 0x2007, derive_out.txt). Wrong versions: type 0 sent as mode 0 (or
// 1/2 as mode 1), the pivot dropped, rows not capped (or capped at 9/11), a vote-total or by-rating create fetched,
// specs 2 fetched, the reasons' order.
void AskMap() {
  CHECK(rs::WirePropId(0x20000018) == std::optional<uint16_t>(0x2018));
  CHECK(rs::WirePropId(0x10000014) == std::optional<uint16_t>(0x1014));
  CHECK(rs::WirePropId(0x00000005) == std::optional<uint16_t>(0x0005));
  CHECK(!rs::WirePropId(0x20001018));  // bit 12 set: outside the map
  CHECK(!rs::WirePropId(0x40000018));  // a wide string: no value
  CHECK(!rs::WirePropId(0x60000018));  // binary
  CHECK(!rs::WirePropId(0x80000018));  // top bits 8
  CHECK(rs::RatingPropOf(0x0F) == std::optional<uint16_t>(0x2018));
  CHECK(rs::RatingPropOf(0x04) == std::optional<uint16_t>(0x2007));
  for (const uint32_t v : {0x30u, 0x31u, 0x32u, 0x33u}) {
    CHECK(rs::RatingPropOf(v) == std::optional<uint16_t>(0x2006));
  }
  CHECK(!rs::RatingPropOf(0x23));  // not in the table
  const uint64_t x = 0x0009000000ABCDEFull;
  rs::BoardAsk a = rs::AskFor(0, x, 10, One(0x0F));
  CHECK(a.reason.empty() && SameKey(a.key, Key(0x0F, 1, 0, x, 10)));
  {
    const rs::BoardAsk ta_ask = rs::AskFor(0, x, 10, {ps16::View{0x31, {1, 2, 3, 4}}});
    CHECK(ta_ask.reason.empty() && SameKey(ta_ask.key, Key(0x31, 1, 0, x, 10)));
    const std::optional<wire::Prop> wp = rs::ToWireProp(0x31, 0x20000006u, "000fffffffff5038");
    CHECK(wp && wp->prop_id == 0x2006u && wp->op == 0 && wp->type == 2);
  }
  a = rs::AskFor(1, 21, 10, One(0x04));
  CHECK(a.reason.empty() && SameKey(a.key, Key(0x04, 0, 21, 0, 10)));
  a = rs::AskFor(2, 31, 3, One(0x0F));
  CHECK(a.reason.empty() && SameKey(a.key, Key(0x0F, 0, 31, 0, 3)));
  CHECK(SameKey(rs::AskFor(1, 0x100000005ull, 10, One(0x0F)).key, Key(0x0F, 0, 0xFFFFFFFFu, 0, 10)));  // clamped
  // rows: 9 and 10 as asked, 11 and 100 -> 10
  CHECK(SameKey(rs::AskFor(0, x, 9, One(0x0F)).key, Key(0x0F, 1, 0, x, 9)));
  CHECK(SameKey(rs::AskFor(0, x, 11, One(0x0F)).key, Key(0x0F, 1, 0, x, 10)));
  CHECK(SameKey(rs::AskFor(0, x, 100, One(0x0F)).key, Key(0x0F, 1, 0, x, 10)));
  // no fetch, each refused BY its own check (the reason names it, #0810)
  a = rs::AskFor(3, x, 10, One(0x0F));
  CHECK(!a.key && a.reason == "by rating");
  a = rs::AskFor(0, x, 10, {ps16::View{0x0F, {1}}, ps16::View{0x04, {1}}});
  CHECK(!a.key && a.reason == "specs not 1");
  a = rs::AskFor(0, x, 10, {});
  CHECK(!a.key && a.reason == "specs not 1");
  for (const uint32_t v : {0x12u, 0x13u, 0x14u, 0x15u}) {
    a = rs::AskFor(1, 1, 10, One(v));
    CHECK(SameKey(a.key, Key(v, 0, 1, 0, 10)));
    CHECK(rs::RatingPropOf(v) == std::optional<uint16_t>(0x2047u));
  }
  CHECK(rs::AskFor(1, 1, 10, One(0x16)).key.has_value());
  CHECK(rs::AskFor(1, 1, 10, One(0x11)).key.has_value());
  a = rs::AskFor(1, 1, 10, One(0x23));
  CHECK(!a.key && a.reason == "no rating column");
  // the order: by rating before specs, specs before no rating column
  CHECK(rs::AskFor(3, x, 10, {}).reason == "by rating");
  CHECK(rs::AskFor(1, 1, 10, {ps16::View{0x12, {1}}, ps16::View{0x12, {1}}}).reason == "specs not 1");
}

// Item 4 (R148): Get after Put, Stale at 60,000 and not at 59,999 (and across the wrap), the names, the mismatch drop.
// Wrong versions: > for >= (fresh at 60,000), a signed difference (a stamp past now fresh; an age of 2^31 fresh), a
// difference that does not wrap (now < stamp read as age 0... or as huge), SanitiseName skipped, a mismatched page kept.
void BoardsFresh() {
  rs::Boards b;
  const rs::BoardKey k = Key(0x0F, 1, 0, 0x0009000000000007ull, 10);
  CHECK(b.Stale(k, 1000) && !b.Get(k, 1000) && !b.Held(k));  // nothing held
  const wire::BoardPage page = PageOf(0x0F, 0x2018, 7, {Row(1, 0x0009000000000003ull, "ab-c"),
                                                        Row(2, 0x0009000000000007ull, "kas umi")});
  CHECK(b.Put(k, page, 1000));
  std::optional<wire::BoardPage> got = b.Get(k, 1000);
  CHECK(got && got->view_id == 0x0F && got->rating_prop == 0x2018 && got->total == 7 && got->rows.size() == 2);
  if (got && got->rows.size() == 2) {
    CHECK(got->rows[0].name == "abc");  // the plan's Step 1 (server limits Task 9: case, single spaces kept)
    CHECK(got->rows[1].name == "kas umi");
    CHECK(got->rows[0].rank == 1 && got->rows[0].xuid == 0x0009000000000003ull);
  }
  CHECK(!b.Stale(k, 1000 + 59999) && b.Get(k, 1000 + 59999).has_value());
  CHECK(b.Stale(k, 1000 + 60000) && !b.Get(k, 1000 + 60000));
  CHECK(b.Held(k));  // stale, still held
  CHECK(b.Stale(k, 999));  // a stamp newer than now: stale (unsigned difference; R156)
  CHECK(b.Stale(k, 1000 + 0x80000000u));  // an age of 2^31: stale (a signed difference reads it as negative)
  // another key (rows 9) is its own page
  CHECK(b.Stale(Key(0x0F, 1, 0, 0x0009000000000007ull, 9), 1000));
  CHECK(b.Stale(Key(0x0F, 1, 1, 0x0009000000000007ull, 10), 1000));
  CHECK(b.Stale(Key(0x0F, 0, 0, 0x0009000000000007ull, 10), 1000));
  CHECK(b.Stale(Key(0x0F, 1, 0, 0x0009000000000008ull, 10), 1000));
  // across the uint32 wrap: stamp 0xFFFFFFF0, fresh at +59,999 (now 59,983), stale at +60,000
  rs::Boards w;
  CHECK(w.Put(k, page, 0xFFFFFFF0u));
  CHECK(!w.Stale(k, 0xFFFFFFF0u + 59999u) && w.Get(k, 59983u).has_value());
  CHECK(w.Stale(k, 0xFFFFFFF0u + 60000u));
  // a Put over a held key replaces it and restamps
  CHECK(b.Put(k, PageOf(0x0F, 0x2018, 9, {Row(4, 1, "")}), 70000));
  got = b.Get(k, 70000);
  CHECK(got && got->total == 9 && got->rows.size() == 1 && got->rows[0].name == "PLAYER" && b.Pages() == 1);
  // the mismatch drop: another view, another rating prop (each alone), counted; the held page is unchanged
  CHECK(!b.Put(k, PageOf(0x0E, 0x2018, 1, {Row(1, 1, "X")}), 70001));
  CHECK(!b.Put(k, PageOf(0x0F, 0x2015, 1, {Row(1, 1, "X")}), 70002));
  CHECK(b.counters().dropped == 2 && b.counters().puts == 2);
  got = b.Get(k, 70003);
  CHECK(got && got->total == 9);
  rs::Boards fresh;  // a dropped page leaves nothing behind
  CHECK(!fresh.Put(k, PageOf(0x0F, 0x2007, 1, {Row(1, 1, "X")}), 5) && !fresh.Held(k) && fresh.Pages() == 0);
  CHECK(fresh.Put(Key(0x04, 1, 0, 1, 10), PageOf(0x04, 0x2007, 1, {Row(1, 1, "X")}), 5));  // 0x04's own: kept
  // MarkStale(view): that view's pages stale (and Get none), another view's fresh
  rs::Boards m;
  const rs::BoardKey k4 = Key(0x04, 1, 0, 7, 10);
  CHECK(m.Put(k, page, 100) && m.Put(k4, PageOf(0x04, 0x2007, 1, {Row(1, 7, "A")}), 100));
  m.MarkStale(0x0F);
  CHECK(m.Stale(k, 100) && !m.Get(k, 100) && m.Held(k));
  CHECK(!m.Stale(k4, 100) && m.Get(k4, 100).has_value());
  CHECK(m.Put(k, page, 200) && !m.Stale(k, 200));  // a new Put clears the mark
}

// Item 4 (R148), "Limits" (M1 B3, R314: the bounds raised from 32 pages and 8 wants for the 21 prefetched views): at most
// 64 pages, the oldest STAMP evicted (the stamps are not in insertion order, so evicting the first inserted differs); at
// most 32 wants; a key wanted or in flight refused. Wrong versions: 63 or 65 pages, the first inserted evicted, a replace
// counted as an eviction, a 31-want cap (the 32nd refused), a 33rd want taken, a duplicate want or an in-flight key
// queued again. (This was BoardsBounds at 32 pages and 8 wants; the same steps at the new bounds.)
void Limits() {
  rs::Boards b;
  // 64 keys (start ranks 1..64), stamps 5000 + i except key 7 stamped 10 (the oldest), key 1 stamped 9000 (the newest)
  for (uint32_t i = 1; i <= 64; ++i) {
    const uint32_t stamp = i == 7 ? 10u : i == 1 ? 9000u : 5000u + i;
    CHECK(b.Put(Key(0x0F, 0, i, 0, 10), PageOf(0x0F, 0x2018, 1, {Row(i, i, "A")}), stamp));
  }
  CHECK(b.Pages() == 64 && b.counters().evicted == 0);  // the 64th evicts nothing
  CHECK(b.Put(Key(0x0F, 0, 7, 0, 10), PageOf(0x0F, 0x2018, 1, {Row(7, 7, "A")}), 9100));  // a replace: no eviction
  CHECK(b.Pages() == 64 && b.counters().evicted == 0);
  // now key 2 (stamp 5002) is the oldest; the 65th evicts it
  CHECK(b.Put(Key(0x0F, 0, 65, 0, 10), PageOf(0x0F, 0x2018, 1, {Row(65, 65, "A")}), 9200));
  CHECK(b.Pages() == 64 && b.counters().evicted == 1);
  CHECK(!b.Held(Key(0x0F, 0, 2, 0, 10)));
  CHECK(b.Held(Key(0x0F, 0, 1, 0, 10)) && b.Held(Key(0x0F, 0, 7, 0, 10)) && b.Held(Key(0x0F, 0, 3, 0, 10)) &&
        b.Held(Key(0x0F, 0, 65, 0, 10)));
  // across the wrap: a stamp just before the wrap is older than one just after it
  rs::Boards w;
  for (uint32_t i = 1; i <= 64; ++i) w.Put(Key(0x0F, 0, i, 0, 10), PageOf(0x0F, 0x2018, 1, {}), 10u + i);
  w.Put(Key(0x0F, 0, 5, 0, 10), PageOf(0x0F, 0x2018, 1, {}), 0xFFFFFFF0u);  // key 5: before the wrap, oldest at now 90
  for (uint32_t i = 1; i <= 64; ++i)
    if (i != 5) w.Put(Key(0x0F, 0, i, 0, 10), PageOf(0x0F, 0x2018, 1, {}), 20u + i);
  w.Put(Key(0x0F, 0, 80, 0, 10), PageOf(0x0F, 0x2018, 1, {}), 90);
  CHECK(!w.Held(Key(0x0F, 0, 5, 0, 10)) && w.Held(Key(0x0F, 0, 1, 0, 10)) && w.Pages() == 64);

  // wants
  rs::Boards q;
  for (uint32_t i = 1; i <= 32; ++i) CHECK(q.Want(Key(0x0F, 0, i, 0, 10)));  // the 32nd taken
  CHECK(!q.Want(Key(0x0F, 0, 33, 0, 10)));  // a 33rd waits: refused
  CHECK(!q.Want(Key(0x0F, 0, 3, 0, 10)));   // already wanted
  CHECK(q.counters().wants_refused == 2);
  CHECK(SameKey(q.NextWant(100), Key(0x0F, 0, 1, 0, 10)));  // the oldest want first
  CHECK(q.InFlight() == 1);
  CHECK(!q.Want(Key(0x0F, 0, 1, 0, 10)));   // in flight: refused
  CHECK(q.Want(Key(0x0F, 0, 33, 0, 10)));   // 31 wait now: the 32nd is taken (in flight is not counted)
  CHECK(!q.Want(Key(0x0F, 0, 34, 0, 10)));
  q.Done(Key(0x0F, 0, 1, 0, 10), false);
  CHECK(q.InFlight() == 0);
  CHECK(!q.Want(Key(0x0F, 0, 35, 0, 10)));  // still 32 waiting
  CHECK(SameKey(q.NextWant(200), Key(0x0F, 0, 2, 0, 10)));
  CHECK(q.Want(Key(0x0F, 0, 1, 0, 10)));    // done: wanted again
  CHECK(q.counters().wants_refused == 5);
  rs::Boards e;
  CHECK(!e.NextWant(100).has_value() && e.InFlight() == 0);
}

// M1 B3 (R314): each fetch fate from its producer. kWanted after Want, kInFlight after NextWant, kNone after Done(false),
// kFailed after Done(true) until the next Want (which clears it), kWaitingWrite for a wanted key of a view with an own
// write pending (R164), a fate per key, Clear clearing it. Wrong versions: Done(true) not kept (kNone), kFailed kept
// after a Want, kWaitingWrite read from the view's pending count without the want (a key never wanted), a fate per view.
void FateProducers() {
  rs::Boards b;
  const rs::BoardKey k = Key(0x0F, 1, 0, 7, 10);
  const rs::BoardKey k2 = Key(0x0F, 0, 1, 0, 10);
  CHECK(b.Fate(k) == rs::FetchFate::kNone);
  CHECK(b.Want(k) && b.Fate(k) == rs::FetchFate::kWanted);
  CHECK(SameKey(b.NextWant(10), k) && b.Fate(k) == rs::FetchFate::kInFlight);
  b.Done(k, false);
  CHECK(b.Fate(k) == rs::FetchFate::kNone);
  CHECK(b.Want(k) && SameKey(b.NextWant(20), k));
  b.Done(k, true);
  CHECK(b.Fate(k) == rs::FetchFate::kFailed && b.Fate(k2) == rs::FetchFate::kNone);
  CHECK(b.Want(k) && b.Fate(k) == rs::FetchFate::kWanted);  // the Want clears the drop
  CHECK(SameKey(b.NextWant(30), k) && b.Fate(k) == rs::FetchFate::kInFlight);
  b.Done(k, false);
  CHECK(b.Fate(k) == rs::FetchFate::kNone);
  // an own write pending: a wanted key of the view is held (kWaitingWrite); another view's want is kWanted; a key of
  // the view that is not wanted stays kNone
  b.WriteQueued(0x0F);
  CHECK(b.Fate(k) == rs::FetchFate::kNone);
  CHECK(b.Want(k) && b.Fate(k) == rs::FetchFate::kWaitingWrite);
  const rs::BoardKey k4 = Key(0x04, 1, 0, 7, 10);
  CHECK(b.Want(k4) && b.Fate(k4) == rs::FetchFate::kWanted);
  b.WriteAcked(0x0F);
  CHECK(b.Fate(k) == rs::FetchFate::kWanted);
  // Clear clears the fates
  CHECK(SameKey(b.NextWant(40), k));
  // fix 1 (R325, F3 c): a key IN FLIGHT whose view gets an own write pending is kInFlight (in flight is checked first).
  // Wrong: the pending write read first (kWaitingWrite: the hold's send clock stops while the fetch is out).
  b.WriteQueued(0x0F);
  CHECK(b.Fate(k) == rs::FetchFate::kInFlight);
  b.WriteAcked(0x0F);
  b.Done(k, true);
  CHECK(b.Fate(k) == rs::FetchFate::kFailed);
  b.Clear();
  CHECK(b.Fate(k) == rs::FetchFate::kNone && b.Fate(k4) == rs::FetchFate::kNone && !b.SentAt(k));
}

// M1 B3 (R314): WantFirst puts a key at the FRONT (kQueued), moves an already wanted key to the front (kPromoted), leaves
// a key in flight alone (kInFlight), and refuses at kMaxBoardWants (kRefusedFull, counted). Wrong versions: queued at
// the back, a wanted key queued twice, an in-flight key queued again, the cap not applied (33 waiting), a promoted key
// refused at the cap, kFailed not cleared by WantFirst.
void WantFirstOrder() {
  rs::Boards b;
  const rs::BoardKey a = Key(0x0F, 0, 1, 0, 10), c = Key(0x0F, 0, 2, 0, 10), d = Key(0x0F, 0, 3, 0, 10);
  const rs::BoardKey e = Key(0x0F, 0, 4, 0, 10);
  CHECK(b.Want(a) && b.Want(c));
  CHECK(b.WantFirst(d) == rs::WantResult::kQueued);
  CHECK(SameKey(b.NextWant(1), d));  // the front
  CHECK(b.WantFirst(c) == rs::WantResult::kPromoted);  // c was at the back (after a)
  CHECK(SameKey(b.NextWant(2), c) && SameKey(b.NextWant(3), a));
  CHECK(b.WantFirst(a) == rs::WantResult::kInFlight);
  CHECK(!b.NextWant(4).has_value() && b.InFlight() == 3);  // a was not queued again
  // a dropped key: WantFirst clears kFailed
  b.Done(a, true);
  CHECK(b.Fate(a) == rs::FetchFate::kFailed && b.SentAt(a) == std::optional<uint32_t>(3u));  // the precondition
  CHECK(b.WantFirst(a) == rs::WantResult::kQueued && b.Fate(a) == rs::FetchFate::kWanted);
  CHECK(!b.SentAt(a));  // fix 1 (R325, F2): WantFirst clears the send time too (wrong: only the fate cleared)
  // the cap: 32 waiting (a and 31 more), then a new key refused (counted), a waiting one still promoted
  for (uint32_t i = 10; i < 41; ++i) CHECK(b.Want(Key(0x0F, 0, i, 0, 10)));
  const uint32_t refused0 = b.counters().wants_refused;
  CHECK(b.WantFirst(e) == rs::WantResult::kRefusedFull && b.counters().wants_refused == refused0 + 1);
  CHECK(b.WantFirst(Key(0x0F, 0, 40, 0, 10)) == rs::WantResult::kPromoted);
  CHECK(SameKey(b.NextWant(5), Key(0x0F, 0, 40, 0, 10)) && SameKey(b.NextWant(6), a));
  CHECK(b.Fate(e) == rs::FetchFate::kNone);
}

// M1 B3 (R314): NextWant(now) records the send time; SentAt gives it in flight and after Done (dropped or not) until the
// next Want; none for a key never sent. Wrong versions: the time cleared at Done (a stale arrival's send lost), kept
// across a Want (the new hold's 10 s counted from the old send), one time for every key.
void SentAtKept() {
  rs::Boards b;
  const rs::BoardKey k = Key(0x0F, 1, 0, 7, 10), k2 = Key(0x04, 1, 0, 7, 10);
  CHECK(!b.SentAt(k));
  CHECK(b.Want(k) && b.Want(k2) && !b.SentAt(k));
  CHECK(SameKey(b.NextWant(1234), k) && b.SentAt(k) == std::optional<uint32_t>(1234u) && !b.SentAt(k2));
  CHECK(SameKey(b.NextWant(1300), k2) && b.SentAt(k2) == std::optional<uint32_t>(1300u));
  b.Done(k, false);
  CHECK(b.SentAt(k) == std::optional<uint32_t>(1234u));
  CHECK(b.Want(k) && !b.SentAt(k));
  CHECK(SameKey(b.NextWant(0xFFFFFFF0u), k) && b.SentAt(k) == std::optional<uint32_t>(0xFFFFFFF0u));
  b.Done(k, true);
  CHECK(b.SentAt(k) == std::optional<uint32_t>(0xFFFFFFF0u) && b.Fate(k) == rs::FetchFate::kFailed);
  CHECK(b.SentAt(k2) == std::optional<uint32_t>(1300u));
  // the bound (#0884): at most kMaxBoardPages (64) send times and drops, the oldest forgotten first. 65 keys sent and
  // dropped: the first forgotten (none, kNone), the second and the 65th kept. Wrong versions: unbounded (the first
  // kept), the newest forgotten, 63 kept.
  rs::Boards c;
  for (uint32_t i = 1; i <= 65; ++i) {
    const rs::BoardKey ki = Key(0x0F, 0, i, 0, 10);
    CHECK(c.Want(ki) && SameKey(c.NextWant(i), ki));
    c.Done(ki, true);
  }
  CHECK(!c.SentAt(Key(0x0F, 0, 1, 0, 10)) && c.Fate(Key(0x0F, 0, 1, 0, 10)) == rs::FetchFate::kNone);
  CHECK(c.SentAt(Key(0x0F, 0, 2, 0, 10)) == std::optional<uint32_t>(2u));
  CHECK(c.Fate(Key(0x0F, 0, 2, 0, 10)) == rs::FetchFate::kFailed);
  CHECK(c.SentAt(Key(0x0F, 0, 65, 0, 10)) == std::optional<uint32_t>(65u));
  CHECK(c.Fate(Key(0x0F, 0, 65, 0, 10)) == rs::FetchFate::kFailed);
}

// M1 B3 (R314, G5): the sign-in prefetch's keys: AskFor(0, own, 10, {view}) gives a key for each of the 21 board views
// (each view has a 65534 entry in the title table, rp_stats.h:237-), mode 1 around the own xuid. The views are the
// brief's literals, checked equal to board_hold::kBoardViews. Wrong versions: a view with no rating column in the list
// (no key: never prefetched), the list shorter.
void PrefetchKeys() {
  constexpr std::array<uint32_t, 29> kViews = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                               0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x1B,
                                               0x1C, 0x1D, 0x20, 0x21, 0x22, 0x30, 0x31, 0x32, 0x33};
  CHECK(doa4::rpo::board_hold::kBoardViews == kViews);
  for (const uint32_t v : kViews) {
    const rs::BoardAsk a = rs::AskFor(0, kOwn, 10, One(v));
    if (!a.key) std::printf("  view 0x%X: no key (%s)\n", v, a.reason.c_str());
    CHECK(SameKey(a.key, Key(v, 1, 0, kOwn, 10)));
    size_t ratings = 0;  // the view's 65534 (kRatingColumn) entries in the retail + custom title tables
    for (const ps16::TitleColumn& c : ps16::kTitleColumns) ratings += c.view == v && c.column == 65534;
    for (const ps16::TitleColumn& c : ps16::kCustomTitleColumns) ratings += c.view == v && c.column == 65534;
    CHECK(ratings == 1);
  }
}

// M1 B3 (R318): TopKeyOf(key) is the key AskFor gives a by-rank create at pivot 1: view and rows kept, mode 0,
// start_rank 1, xuid 0. Wrong versions: the xuid kept, mode 1 kept, start_rank 0, the rows reset to 10.
void TopKeyShape() {
  const uint64_t x = 0x0009000000ABCDEFull;
  const rs::BoardKey t = doa4::rpo::board_hold::TopKeyOf(Key(0x0F, 1, 0, x, 7));
  CHECK(t.view == 0x0F && t.rows == 7 && t.mode == 0 && t.start_rank == 1 && t.xuid == 0);
  CHECK(SameKey(rs::AskFor(1, 1, 7, One(0x0F)).key, t));
  CHECK(SameKey(rs::AskFor(1, 1, 10, One(0x04)).key, doa4::rpo::board_hold::TopKeyOf(Key(0x04, 1, 0, x, 10))));
}

// Item 7 (R150): the guest rows of a page. Oracles: FromWireProp's map (0x2018 type 2 raw 0x80 0x25 -> p20000018 =
// 9600; 0x0005 type 1 -> p00000005), rp_stats.h's table for 0x0F (column 1 = p00000005 type 0, 65534 = p20000018,
// column 2 = p20000015 type 2). Wrong versions: rows by position not by xuid, the page rank replaced by RowFromRecord's 1,
// a refused prop kept or not counted, the name dropped, a duplicate xuid answered twice from its first row.
void GuestRowsOfPage() {
  const wire::Prop gp = P(0x2018, 2, {0x80, 0x25, 0, 0, 0, 0, 0, 0});  // 9600
  const wire::Prop c1 = P(0x0005, 1, {0x07, 0, 0, 0, 0, 0, 0, 0});     // column 1: 7
  const wire::Prop bad = P(0x2015, 1, {1, 0, 0, 0, 0, 0, 0, 0});       // type 1 for a type 2 id: refused
  const wire::Prop c2 = P(0x2015, 2, {3, 0, 0, 0, 0, 0, 0, 0});        // column 2: 3
  const wire::BoardPage page =
      PageOf(0x0F, 0x2018, 40, {Row(12, 0x0009000000000005ull, "ABC", {gp, c1, bad}),
                                Row(11, 0x0009000000000009ull, "DEF", {c2}),
                                Row(13, 0x0009000000000005ull, "GHI", {})});  // the same xuid again, no prop
  uint32_t skipped = 0;
  const rs::GuestPage g = rs::GuestRows(page, &skipped);
  CHECK(skipped == 1);
  CHECK((g.ids == std::vector<uint64_t>{0x0009000000000005ull, 0x0009000000000009ull, 0x0009000000000005ull}));
  CHECK(static_cast<bool>(g.rows));
  if (!g.rows) return;
  std::optional<ps16::StoredRow> r = g.rows(0x0F, 0x0009000000000005ull, {1, 2});
  CHECK(r && r->rank == 12 && r->rating == 9600 && r->name == "ABC" && r->columns.size() == 2);
  if (r && r->columns.size() == 2) {
    CHECK(r->columns[0].id == 1 && r->columns[0].type == 1 && r->columns[0].value == 0x0000000700000000ull);
    CHECK(r->columns[1].id == 2 && r->columns[1].type == ps16::kTypeUnset);  // the refused prop is not held
  }
  r = g.rows(0x0F, 0x0009000000000009ull, {1, 2});
  CHECK(r && r->rank == 11 && r->rating == 0 && r->name == "DEF" && r->columns.size() == 2);
  if (r && r->columns.size() == 2) CHECK(r->columns[1].type == 2 && r->columns[1].value == 3);
  // the second row of xuid ...05: its own (rank 13, no prop: rating 0, no column, the name)
  r = g.rows(0x0F, 0x0009000000000005ull, {1, 2});
  CHECK(r && r->rank == 13 && r->rating == 0 && r->name == "GHI" && r->columns.empty());
  CHECK(!g.rows(0x0F, 0x0009000000000005ull, {1, 2}));  // each page row once
  CHECK(!g.rows(0x0F, 0x0009000000000001ull, {1, 2}));  // not on the page
  // another view than the page's: no row
  const rs::GuestPage h = rs::GuestRows(page, nullptr);
  CHECK(h.rows && !h.rows(0x0E, 0x0009000000000009ull, {1, 2}));
  // Time Attack Tag (0x02) & Survival Single (0x04): wire props 0x0005/0x0006/0x0007 (Flag/Character/Tag Partner)
  // decode to X_USER_DATA_TYPE INT32 (1) so DOA4's stats_GetColumnValue reads the real characters.
  const wire::BoardPage ta_tag = PageOf(
      0x02, 0x2006, 1,
      {Row(1, 0x0009000000000053ull, "Dwreck",
           {P(0x1005, 1, {0x34, 0x12, 0, 0, 0, 0, 0, 0}), P(0x0005, 1, {0x02, 0, 0, 0, 0, 0, 0, 0}),
            P(0x0006, 1, {0x05, 0, 0, 0, 0, 0, 0, 0}), P(0x0007, 1, {0x0E, 0, 0, 0, 0, 0, 0, 0}),
            P(0x2006, 2, {0x01, 0, 0, 0, 0, 0, 0, 0})})});
  uint32_t ta_skipped = 0;
  const rs::GuestPage ta_g = rs::GuestRows(ta_tag, &ta_skipped);
  CHECK(ta_skipped == 0 && ta_g.rows);
  if (ta_g.rows) {
    const std::optional<ps16::StoredRow> tr = ta_g.rows(0x02, 0x0009000000000053ull, {1, 2, 3, 4});
    CHECK(tr && tr->columns.size() == 4);
    if (tr && tr->columns.size() == 4) {
      CHECK(tr->columns[0].id == 1 && tr->columns[0].type == 1 && tr->columns[0].value == 0x0000123400000000ull);
      CHECK(tr->columns[1].id == 2 && tr->columns[1].type == 1 && tr->columns[1].value == 0x0000000200000000ull);
      CHECK(tr->columns[2].id == 3 && tr->columns[2].type == 1 && tr->columns[2].value == 0x0000000500000000ull);
      CHECK(tr->columns[3].id == 4 && tr->columns[3].type == 1 && tr->columns[3].value == 0x0000000E00000000ull);
    }
  }
}

// Fix round 1, F1 (R158): an own write's stale mark is never undone by a page the server may have answered before it
// applied the write. Wrong versions: Put clears the mark for any page (the 04df364 code), no generation compare (a
// fetch sent before the ACK and Put after it served fresh), no ACK bump, no pending check (a page Put while the write
// waits for its ACK served fresh), pending going below 0.
void BoardsOwnWrites() {
  const rs::BoardKey k = Key(0x0F, 1, 0, 7, 10);
  const rs::BoardKey k2 = Key(0x0F, 0, 1, 0, 10);
  const rs::BoardKey k4 = Key(0x04, 1, 0, 7, 10);
  const wire::BoardPage p0F = PageOf(0x0F, 0x2018, 1, {Row(1, 7, "A")});
  const wire::BoardPage p04 = PageOf(0x04, 0x2007, 1, {Row(1, 7, "A")});
  // (1) Want, NextWant, MarkStale, Put -> nothing served (the fetch was sent before the mark: an older generation)
  rs::Boards a;
  CHECK(a.Want(k) && SameKey(a.NextWant(0), k));
  a.MarkStale(0x0F);
  CHECK(a.Put(k, p0F, 100));
  a.Done(k, false);
  CHECK(!a.Get(k, 100) && a.Stale(k, 100) && a.Held(k) && a.counters().stale_puts == 1);
  // the control: a fetch sent after the mark (no write pending: MarkStale alone, e.g. an offline start) is fresh
  CHECK(a.Want(k) && SameKey(a.NextWant(0), k));
  CHECK(a.Put(k, p0F, 200));
  a.Done(k, false);
  CHECK(a.Get(k, 200).has_value() && a.counters().stale_puts == 1);
  // (2) fetches in flight at the hand-over (WriteQueued): one answered before the write's ACK -> nothing; one Put after
  // the ACK -> nothing (an older generation); a fetch sent after the ACK -> fresh; another view unaffected.
  // Fix round 2 (D1, R164): a key of a view with a write pending is HELD by NextWant (not sent; it keeps its place).
  rs::Boards b;
  CHECK(b.Put(k, p0F, 100) && b.Get(k, 100).has_value());
  CHECK(b.Want(k) && SameKey(b.NextWant(0), k));    // in flight before the hand-over
  CHECK(b.Want(k2) && SameKey(b.NextWant(0), k2));  // in flight before the hand-over
  b.WriteQueued(0x0F);
  CHECK(b.PendingWrites(0x0F) == 1 && !b.Get(k, 100));  // marked at the hand-over
  CHECK(b.Put(k, p0F, 150));  // answered before the ACK
  b.Done(k, false);
  CHECK(!b.Get(k, 150));
  CHECK(b.Want(k) && b.Want(k4));
  CHECK(SameKey(b.NextWant(0), k4));  // view 0x04: no write of its own; 0x0F's key k (wanted first) is held
  CHECK(!b.NextWant(0).has_value());  // only the held key waits
  b.WriteAcked(0x0F);
  CHECK(b.PendingWrites(0x0F) == 0);
  CHECK(b.Put(k2, p0F, 160));  // Put after the ACK, sent before it: an older generation
  b.Done(k2, false);
  CHECK(!b.Get(k2, 160));
  CHECK(b.Put(k4, p04, 160) && b.Get(k4, 160).has_value());
  b.Done(k4, false);
  CHECK(SameKey(b.NextWant(0), k));  // released at pending 0: sent after the ACK
  CHECK(b.Put(k, p0F, 170));
  b.Done(k, false);
  CHECK(b.Get(k, 170).has_value());
  CHECK(b.counters().stale_puts == 2 && b.counters().writes_queued == 1 && b.counters().writes_acked == 1);
  // two writes pending: the first ACK leaves one pending, so the key stays held; a fetch in flight from before stays
  // not fresh
  CHECK(b.Want(k2) && SameKey(b.NextWant(0), k2));
  b.WriteQueued(0x0F);
  b.WriteQueued(0x0F);
  b.WriteAcked(0x0F);
  CHECK(b.PendingWrites(0x0F) == 1);
  CHECK(b.Want(k) && !b.NextWant(0).has_value());
  CHECK(b.Put(k2, p0F, 180));
  b.Done(k2, false);
  CHECK(!b.Get(k2, 180));
  // a held key is never dropped: the wants cap still counts it (32 waiting, the 33rd refused; M1 B3 raised 8 to 32)
  for (uint32_t i = 10; i < 41; ++i) CHECK(b.Want(Key(0x0F, 0, i, 0, 10)));
  CHECK(!b.Want(Key(0x0F, 0, 41, 0, 10)));
  b.WriteAcked(0x0F);
  CHECK(SameKey(b.NextWant(190), k));  // the held key first (its place kept)
  for (uint32_t i = 10; i < 41; ++i) CHECK(SameKey(b.NextWant(190), Key(0x0F, 0, i, 0, 10)));
  for (uint32_t i = 10; i < 41; ++i) b.Done(Key(0x0F, 0, i, 0, 10), false);
  b.Done(k, false);
  b.WriteAcked(0x0F);
  b.WriteAcked(0x0F);  // one more than queued: never below 0
  CHECK(b.PendingWrites(0x0F) == 0);
  b.WriteQueued(0x0F);
  CHECK(b.PendingWrites(0x0F) == 1);  // NOT 0 (a count that went to -1 would read 0 here)
  // (3) a refused hand-over (WriteQueued then WriteAcked at once) and a write never sent (MarkStale): a fetch sent after
  // is fresh, as before the fix
  rs::Boards c;
  c.WriteQueued(0x0F);
  c.WriteAcked(0x0F);
  CHECK(c.Want(k) && SameKey(c.NextWant(0), k));
  CHECK(c.Put(k, p0F, 10));
  c.Done(k, false);
  CHECK(c.Get(k, 10).has_value());
  // a direct Put (no flight) counts as sent at the current generation: fresh with nothing pending
  rs::Boards d;
  d.MarkStale(0x0F);
  CHECK(d.Put(k, p0F, 10) && d.Get(k, 10).has_value());
}

// Fix round 1, R2 (R159): a page with a row of rank 0 is dropped (named "rank 0"), counted, not held; rank 1 is kept.
void BoardsRankZero() {
  rs::Boards b;
  const rs::BoardKey k = Key(0x0F, 1, 0, 7, 10);
  std::string why;
  CHECK(!b.Put(k, PageOf(0x0F, 0x2018, 2, {Row(1, 7, "A"), Row(0, 8, "B")}), 10, &why));
  CHECK(why == "rank 0" && b.counters().dropped == 1 && !b.Held(k));
  why.clear();
  CHECK(!b.Put(k, PageOf(0x0E, 0x2018, 1, {Row(1, 7, "A")}), 10, &why) && why == "mismatch");
  CHECK(b.Put(k, PageOf(0x0F, 0x2018, 2, {Row(1, 7, "A"), Row(2, 8, "B")}), 10) && b.Held(k));
  // fix round 1 (R4): Put's no-rating arm. A key whose view has no rating (0x23, not in the table) is dropped whatever
  // the page's rating prop, 0 included (no 04df364 test reached this arm)
  const rs::BoardKey none = Key(0x23, 1, 0, 7, 10);
  why.clear();
  CHECK(!b.Put(none, PageOf(0x23, 0, 1, {Row(1, 7, "A")}), 10, &why) && why == "mismatch" && !b.Held(none));
  CHECK(!b.Put(none, PageOf(0x23, 0x2018, 1, {Row(1, 7, "A")}), 10));
}

// Fix round 1, R1 (R159): a page row keeps the server's value of the stand-in's answered column (view 0x0D column 1,
// p2000000D, rp_stats.h kAnsweredColumns = 1): 5 stays 5, an absent one stays UNSET. The own-row path still answers 1.
void GuestRowsKeepServerValues() {
  const wire::Prop c1 = P(0x200D, 2, {5, 0, 0, 0, 0, 0, 0, 0});    // p2000000D = 5
  const wire::Prop rating = P(0x2015, 2, {9, 0, 0, 0, 0, 0, 0, 0});  // 0x0D's rating p20000015 = 9
  const wire::BoardPage page = PageOf(0x0D, 0x2015, 2, {Row(1, 0x0009000000000005ull, "A", {c1, rating}),
                                                        Row(2, 0x0009000000000006ull, "B", {rating})});
  const rs::GuestPage g = rs::GuestRows(page, nullptr);
  CHECK(static_cast<bool>(g.rows));
  if (!g.rows) return;
  std::optional<ps16::StoredRow> r = g.rows(0x0D, 0x0009000000000005ull, {1});
  CHECK(r && r->columns.size() == 1 && r->columns[0].type == 2 && r->columns[0].value == 5 && !r->columns[0].answered);
  r = g.rows(0x0D, 0x0009000000000006ull, {1});
  CHECK(r && r->columns.size() == 1 && r->columns[0].type == ps16::kTypeUnset);
  // the own-row path (the default) keeps R159's substitution: 1, marked
  const std::optional<ps16::StoredRow> own = ps16::RowFromRecord(0x0D, {{"p2000000d", "0000000000000005"}}, {1});
  CHECK(own && own->columns.size() == 1 && own->columns[0].value == 1 && own->columns[0].answered);
}

}  // namespace

int main() {
  DefaultStops();
  BoardsOwnWrites();
  BoardsRankZero();
  GuestRowsKeepServerValues();
  AskMap();
  BoardsFresh();
  Limits();
  FateProducers();
  WantFirstOrder();
  SentAtKept();
  PrefetchKeys();
  TopKeyShape();
  GuestRowsOfPage();
  StandInLine();
  IdMap();
  FromWire();
  SumAndSet();
  SameIdTwoViews();
  NegativeAndInt32();
  MergeKeepsKeys();
  WriteIds();
  LeftOut();
  SeedRules();
  RoundTrip();
  CHECK(g_unexpected_stops == 0);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
