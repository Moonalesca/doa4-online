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

}  // namespace

int main() {
  DefaultStops();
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
