// Host test for the retail online proof's three answers by reading and the room's member table (src/retail/rp_net.h,
// rp_net.cpp; Task 7 round 3b, second half, parts C and D): the QoS listen's flags and decision, the QoS data's record
// for the Putter (ledger ruling R94, with rp_session.cpp's Putter and a put that fails once), the QoS lookup's arguments
// and block bytes, the XNADDR to in_addr rule, and the member table's text. Built and run by run_rp_net_test.bat (with
// rp_rules.cpp for XnAddrBytes and rp_session.cpp for the Putter). Writes no file.
//
// Every expected byte is written out here from the reference's structures (fork: src/xenia/kernel/xam/xam_net.h:87-91
// and :139-158, xam_net.cc:1218-1384 and :767-793) with this file's own Put16/Put32 at literal offsets, never through
// rp_net. The XNADDR of copy k is written out literally from rp_rules.h's comment (10.99.0.k twice, port 1000,
// CC CC CC CC CC k, 10.99.0.k, 12 zeros, 01, 3 zeros).
//
// Fixtures chosen against the likeliest wrong versions: a ping (37) that is neither the reference's 10 nor the probes
// asked (8), so a swapped or constant field fails; a block address that is not a multiple of 0x100, so a data offset
// written in place of an address fails; an entry with no data between two with data, so a pointer written for it, or
// a data placed by entry index, fails; an entry whose data is empty (no DATA_RECEIVED, as the reference's size check);
// a probes value above 16 bits (truncated, as the reference's u16 field); a size at the QoS limit and one byte above;
// a hosted id that differs from the listen's id in its last byte only; an XNADDR one byte away from copy 1's.

#include "../../src/retail/rp_net.h"
#include "../../src/retail/rp_session.h"

#include <cstdio>
#include <map>
#include <string>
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

using namespace doa4::rp::net;
using Bytes = std::vector<uint8_t>;
using Data = std::vector<std::optional<Bytes>>;

static void Put16(Bytes& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 8);
  b[at + 1] = uint8_t(v);
}
static void Put32(Bytes& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
// One XNQOSINFO at `at` (xam_net.h:139-150).
static void Info(Bytes& b, size_t at, uint8_t flags, uint32_t probes, uint32_t len, uint32_t ptr, uint32_t ping) {
  b[at] = flags;
  b[at + 1] = 0;
  Put16(b, at + 2, probes);
  Put16(b, at + 4, probes);
  Put16(b, at + 6, len);
  Put32(b, at + 8, ptr);
  Put16(b, at + 12, ping);
  Put16(b, at + 14, ping);
  Put32(b, at + 16, 0x00500000);
  Put32(b, at + 20, 0x00500000);
}
static std::array<uint8_t, 36> XnAddr(uint8_t k) {
  return {10, 99, 0, k, 10, 99, 0, k, 0x03, 0xE8, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, k, 10, 99, 0, k,
          0,  0,  0, 0, 0,  0,  0, 0, 0,    0,    0,    0,    1,    0,    0,    0};
}
static std::array<uint8_t, 16> Name(const char* s) {
  std::array<uint8_t, 16> n{};
  for (size_t i = 0; i < 16 && s[i]; ++i) n[i] = uint8_t(s[i]);
  return n;
}

int main() {
  {  // the listen's flags, named in value order; an unknown bit as hex
    CHECK(ListenFlags(13) == "enable|set_data|bits_per_sec");
    CHECK(ListenFlags(4) == "set_data");
    CHECK(ListenFlags(16) == "release");
    CHECK(ListenFlags(2) == "disable");
    CHECK(ListenFlags(0) == "none");
    CHECK(ListenFlags(0x21) == "enable|0x20");
    CHECK(ListenFlags(0x1F) == "enable|disable|set_data|bits_per_sec|release");
    CHECK(kListenEnable == 1 && kListenDisable == 2 && kListenSetData == 4 && kListenSetBitsPerSec == 8 &&
          kListenRelease == 16);
  }
  {  // the listen's decision: one variable at a time from the put case
    const uint64_t id = 0x80123456789ABCDEull;
    CHECK(ListenDecision(13, 0x40001000, 304, id, id) == ListenAction::kPut);
    CHECK(ListenDecision(4, 0x40001000, 304, id, id) == ListenAction::kPut);
    CHECK(ListenDecision(9, 0x40001000, 304, id, id) == ListenAction::kNothing);   // no SET_DATA
    CHECK(ListenDecision(16, 0x40001000, 304, id, id) == ListenAction::kNothing);  // release keeps nothing
    CHECK(ListenDecision(13, 0, 304, id, id) == ListenAction::kNoData);
    CHECK(ListenDecision(13, 0x40001000, 0, id, id) == ListenAction::kNoData);
    CHECK(ListenDecision(13, 0x40001000, 4096, id, id) == ListenAction::kPut);  // at the limit
    CHECK(ListenDecision(13, 0x40001000, 4097, id, id) == ListenAction::kTooLarge);
    CHECK(ListenDecision(13, 0x40001000, 304, std::nullopt, id) == ListenAction::kNoId);
    CHECK(ListenDecision(13, 0x40001000, 304, id, std::nullopt) == ListenAction::kNotOurs);  // nothing hosted
    CHECK(ListenDecision(13, 0x40001000, 304, id, id ^ 1) == ListenAction::kNotOurs);        // another session
    CHECK(ActionText(ListenAction::kPut) == "put" && ActionText(ListenAction::kNotOurs) == "not this copy's session" &&
          ActionText(ListenAction::kNothing) == "nothing to keep" && ActionText(ListenAction::kNoData) == "no data" &&
          ActionText(ListenAction::kTooLarge) == "above 4096 bytes" && ActionText(ListenAction::kNoId) == "id not readable");
  }
  {  // the QoS data's record: one key, uppercase hex; only that form reads back
    const Bytes d = {0x00, 0xAB, 0x7F, 0x10};
    const doa4::rp::meet::Record r = QosRecord(d);
    CHECK(r.size() == 1 && r.count("qos") == 1 && r.at("qos") == "00AB7F10");
    CHECK(QosFromRecord(r) == d);
    const doa4::rp::meet::Record e = QosRecord(Bytes{});
    CHECK(e.size() == 1 && e.count("qos") == 1 && e.at("qos").empty());
    CHECK(QosFromRecord(e).has_value() && QosFromRecord(e)->empty());
    CHECK(!QosFromRecord({}).has_value());
    CHECK(!QosFromRecord({{"qos", "00AB7F10"}, {"x", "1"}}).has_value());
    CHECK(!QosFromRecord({{"qos", "00AB7"}}).has_value());     // odd length
    CHECK(!QosFromRecord({{"qos", "00ab7f10"}}).has_value());  // one form: uppercase
    CHECK(!QosFromRecord({{"qos", "00AG7F10"}}).has_value());
    Bytes big(4096);
    for (size_t i = 0; i < big.size(); ++i) big[i] = uint8_t(i * 7 + 3);
    const doa4::rp::meet::Record rb = QosRecord(big);
    CHECK(rb.count("qos") == 1 && rb.find("qos")->second.size() == 8192 && QosFromRecord(rb) == big);
  }
  {  // R94 for the QoS data: through the Putter, a put that fails once is put again at a later step with the same bytes
    int calls = 0;
    Bytes written;
    uint64_t written_id = 0;
    doa4::rp::session::Putter p([&](uint64_t id, const doa4::rp::meet::Record& rec) {
      ++calls;
      const std::optional<Bytes> b = QosFromRecord(rec);
      if (!b) return doa4::rp::meet::Status{false, "bad record"};
      if (calls == 1) return doa4::rp::meet::Status{false, "held"};
      written = *b;
      written_id = id;
      return doa4::rp::meet::Status{true, {}};
    });
    const Bytes d = {1, 2, 3, 4, 5};
    const doa4::rp::meet::Status first = p.Put(0x8000000000000042ull, QosRecord(d));
    CHECK(!first.ok && first.reason == "held" && calls == 1 && p.Waiting());
    const auto a = p.Step(101);
    CHECK(a.has_value() && a->status.ok && a->tries == 2 && a->id == 0x8000000000000042ull);
    CHECK(calls == 2 && written == d && written_id == 0x8000000000000042ull && !p.Waiting());
  }
  {  // review m6 of the first half (R96): the QoS put never drops a session record still waiting to be written. A Putter
     // holds one record (a newer Put drops a waiting one), so rp_live.cpp keeps the QoS data in a Putter of its own
     // (State::qos_putter) beside the session's (State::putter). Both over one fake store: the session put fails once,
     // the QoS put lands meanwhile, and the session's next step still writes the session record.
    struct File {
      std::optional<doa4::rp::meet::Record> session;
      std::optional<Bytes> qos;
    };
    std::map<uint64_t, File> files;
    int session_calls = 0;
    auto session_put = [&](uint64_t id, const doa4::rp::meet::Record& rec) {
      if (++session_calls == 1) return doa4::rp::meet::Status{false, "held"};
      files[id].session = rec;
      return doa4::rp::meet::Status{true, {}};
    };
    auto qos_put = [&](uint64_t id, const doa4::rp::meet::Record& rec) {
      const std::optional<Bytes> b = QosFromRecord(rec);
      if (!b) return doa4::rp::meet::Status{false, "not a QoS record"};
      files[id].qos = *b;
      return doa4::rp::meet::Status{true, {}};
    };
    const uint64_t id = 0x80ABCDEF01234567ull;
    const doa4::rp::meet::Record session_record = {{"host", "1"}, {"public", "16"}};
    const Bytes qos = {0x41, 0x4C, 0x50, 0x48, 0x41, 0x31};
    doa4::rp::session::Putter sessions(session_put), qos_data(qos_put);
    CHECK(!sessions.Put(id, session_record).ok && sessions.Waiting());
    CHECK(qos_data.Put(id, QosRecord(qos)).ok && !qos_data.Waiting());
    CHECK(sessions.Waiting());  // the QoS put left the session record waiting
    const auto a = sessions.Step(7);
    CHECK(a.has_value() && a->status.ok && !sessions.Waiting());
    CHECK(files.count(id) == 1 && files[id].session == session_record && files[id].qos == qos);
    // the hazard the two Putters avoid: one Putter given both, the QoS put drops the waiting session record
    session_calls = 0;
    files.clear();
    doa4::rp::session::Putter one([&](uint64_t i, const doa4::rp::meet::Record& rec) {
      return rec.count("qos") ? qos_put(i, rec) : session_put(i, rec);
    });
    CHECK(!one.Put(id, session_record).ok && one.Put(id, QosRecord(qos)).ok && !one.Waiting());
    CHECK(!one.Step(8).has_value() && !files[id].session.has_value());
  }
  {  // the lookup's 13 arguments
    std::vector<uint32_t> args = {1, 2, 0x100, 0x200, 0x300, 0, 0x400, 0x500, 8, 9, 0xA, 0xB, 0xC};
    const std::optional<LookupRequest> r = DecodeLookup(args);
    CHECK(r.has_value());
    if (r) {
      CHECK(r->consoles == 2 && r->xnaddrs == 0x100 && r->ids == 0x200 && r->keys == 0x300 && r->gateways == 0 &&
            r->gateway_addrs == 0x400 && r->service_ids == 0x500 && r->probes == 8 && r->bits == 9 && r->flags == 0xA &&
            r->event == 0xB && r->out == 0xC);
    }
    args.pop_back();
    CHECK(!DecodeLookup(args).has_value());
  }
  {  // the block: sizes
    CHECK(QosBlockSize({}) == 8);
    CHECK(QosBlockSize(Data{std::nullopt}) == 32);
    CHECK(QosBlockSize(Data{Bytes{1, 2, 3}, std::nullopt, Bytes{}}) == 8 + 72 + 3);
    CHECK(kQosHeaderSize == 8 && kQosInfoSize == 24 && kBitsPerSec == 0x500000);
  }
  {  // the block: data, none, empty; at an address that is not a multiple of 0x100
    const uint32_t at = 0x4A001234;
    const Data data = {Bytes{0x01, 0x02, 0x03}, std::nullopt, Bytes{}};
    Bytes want(83, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0);
    Info(want, 8, 0x0B, 8, 3, at + 80, 37);
    Info(want, 32, 0x03, 8, 0, 0, 37);
    Info(want, 56, 0x03, 8, 0, 0, 37);
    want[80] = 0x01;
    want[81] = 0x02;
    want[82] = 0x03;
    const Bytes got = BuildQos(at, 8, 37, data);
    CHECK(got.size() == 83 && got == want);
  }
  {  // the block: two data after a none, placed one after the other in the infos' order; probes above 16 bits
    const uint32_t at = 0x4A001234;
    const Data data = {std::nullopt, Bytes{0xAA, 0xBB}, Bytes{0xCC, 0xDD, 0xEE}};
    Bytes want(8 + 72 + 5, 0);
    Put32(want, 0, 3);
    Info(want, 8, 0x03, 0x2345, 0, 0, 999);
    Info(want, 32, 0x0B, 0x2345, 2, at + 80, 999);
    Info(want, 56, 0x0B, 0x2345, 3, at + 82, 999);
    want[80] = 0xAA;
    want[81] = 0xBB;
    want[82] = 0xCC;
    want[83] = 0xDD;
    want[84] = 0xEE;
    CHECK(BuildQos(at, 0x12345, 999, data) == want);
    CHECK(BuildQos(at, 8, 37, {}) == (Bytes{0, 0, 0, 0, 0, 0, 0, 0}));  // no console: count 0, nothing pending
  }
  {  // real online Task 15: one ping per entry. Entry 0 gets 10 and entry 1 gets 150, each at both rtt fields (+12 min,
     // +14 median, big-endian u16); the data placed as the one-ping block's
    const uint32_t at = 0x4A001234;
    const Data data = {Bytes{0x01, 0x02}, std::nullopt};
    Bytes want(8 + 48 + 2, 0);
    Put32(want, 0, 2);
    Info(want, 8, 0x0B, 8, 2, at + 56, 10);
    Info(want, 32, 0x03, 8, 0, 0, 150);
    want[56] = 0x01;
    want[57] = 0x02;
    const Bytes got = BuildQos(at, 8, std::vector<uint32_t>{10, 150}, data);
    CHECK(got == want);
    CHECK(got.size() == 58 && got[8 + 12] == 0 && got[8 + 13] == 10 && got[8 + 14] == 0 && got[8 + 15] == 10 &&
          got[32 + 12] == 0 && got[32 + 13] == 150 && got[32 + 14] == 0 && got[32 + 15] == 150);
    // the pings swapped: each entry's own
    const Bytes swapped = BuildQos(at, 8, std::vector<uint32_t>{150, 10}, data);
    CHECK(swapped.size() == 58 && swapped[8 + 13] == 150 && swapped[8 + 15] == 150 && swapped[32 + 13] == 10 &&
          swapped[32 + 15] == 10);
    // a ping above 16 bits: its low 16 bits, as the one-ping block's (the caller caps first)
    const Bytes wide = BuildQos(at, 8, std::vector<uint32_t>{0x10005, 0xFFFF}, data);
    CHECK(wide.size() == 58 && wide[8 + 12] == 0 && wide[8 + 13] == 5 && wide[32 + 12] == 0xFF && wide[32 + 13] == 0xFF);
    // the one-ping overload is this one with its ping repeated (the first fixture above, whose bytes are written out)
    const Data three = {Bytes{0x01, 0x02, 0x03}, std::nullopt, Bytes{}};
    CHECK(BuildQos(at, 8, 37, three) == BuildQos(at, 8, std::vector<uint32_t>{37, 37, 37}, three));
    CHECK(BuildQos(at, 8, std::vector<uint32_t>{37, 37, 37}, three).size() == 83);
    // R113: a ping count other than the entry count is refused with an EMPTY block
    CHECK(BuildQos(at, 8, std::vector<uint32_t>{10}, data).empty());
    CHECK(BuildQos(at, 8, std::vector<uint32_t>{10, 150, 7}, data).empty());
    CHECK(BuildQos(at, 8, std::vector<uint32_t>{}, data).empty());
    CHECK(BuildQos(at, 8, std::vector<uint32_t>{}, Data{}) == (Bytes{0, 0, 0, 0, 0, 0, 0, 0}));  // no console: count 0
  }
  {  // fix round 1 (R118): the QoS data's log fingerprint, 32-bit FNV-1a; values from a second implementation (Python,
     // np_runs/ro/t15/fnv_check.py); "foobar" is also the FNV reference suite's vector 0xBF9CF968
    CHECK(DataHash({}) == 0x811C9DC5u);
    const Bytes a = {'a'};
    CHECK(DataHash(a) == 0xE40C292Cu);
    const Bytes foobar = {'f', 'o', 'o', 'b', 'a', 'r'};
    CHECK(DataHash(foobar) == 0xBF9CF968u);
  }
  {  // XNADDR to in_addr: either copy's exact record; anything else none
    CHECK(InAddrFor(XnAddr(1)) == (std::array<uint8_t, 4>{10, 99, 0, 1}));
    CHECK(InAddrFor(XnAddr(2)) == (std::array<uint8_t, 4>{10, 99, 0, 2}));
    CHECK(!InAddrFor(XnAddr(3)).has_value());
    CHECK(!InAddrFor(XnAddr(0)).has_value());
    std::array<uint8_t, 36> near = XnAddr(1);
    near[15] = 2;  // abEnet of copy 2, the rest copy 1's
    CHECK(!InAddrFor(near).has_value());
    near = XnAddr(1);
    near[35] = 1;  // a reserved byte
    CHECK(!InAddrFor(near).has_value());
    const std::array<uint8_t, 36> zero{};
    CHECK(!InAddrFor(zero).has_value());
    CHECK(CopyOf(XnAddr(1)) == 1 && CopyOf(XnAddr(2)) == 2 && CopyOf(XnAddr(3)) == 0 && CopyOf(zero) == 0);
  }
  {  // the member table's names
    CHECK(NameText(Name("ALPHA1")) == "ALPHA1");
    CHECK(NameText(Name("BRA\x01VO")) == "BRA<01>VO");
    CHECK(NameText(Name("A<B")) == "A<3C>B");
    CHECK(NameText(Name("A\x7F\x80~ ")) == "A<7F><80>~ ");
    CHECK(NameText(Name("ABCDEFGHIJKLMNOP")) == "ABCDEFGHIJKLMNOP");  // 16 bytes, no 0
    std::array<uint8_t, 16> tail = Name("AB");
    tail[4] = 'X';
    CHECK(NameText(tail) == "AB +41420000580000000000000000000000");
    CHECK(NameText(Name("")) == "");
  }
  {  // the member table's text
    const std::vector<Member> two = {{Name("ALPHA1"), 0x0009000000000001ull}, {Name("BRAVO2"), 0x0009000000000002ull}};
    CHECK(RoomText(2, two) == "count=2 [0: name=ALPHA1 id=0009000000000001; 1: name=BRAVO2 id=0009000000000002]");
    CHECK(RoomText(1, two) == "count=1 [0: name=ALPHA1 id=0009000000000001]");
    CHECK(RoomText(0, {}) == "count=0 []");
    CHECK(RoomText(2, {{std::nullopt, 0x0009000000000001ull}, {Name("B"), std::nullopt}}) ==
          "count=2 [0: name=? id=0009000000000001; 1: name=B id=?]");
    CHECK(RoomText(2, {two[0]}) == "count=2 [0: name=ALPHA1 id=0009000000000001; 1: name=? id=?]");
    CHECK(RoomText(17, two) == "count=17 (above 16: not walked)");
    const std::vector<Member> sixteen(16, Member{Name("X"), 0xABCDEF0123456789ull});
    const std::string t16 = RoomText(16, sixteen);
    CHECK(t16.rfind("count=16 [0: name=X id=ABCDEF0123456789; ", 0) == 0 &&
          t16.find("; 15: name=X id=ABCDEF0123456789]") != std::string::npos);
    CHECK(kMemberTable == 0x833F81D0u && kMemberCountAt == 0x833F9A90u && kMemberStride == 396 && kMaxMembers == 16 &&
          kIdAt == 18 && kNameBytes == 16);
  }
  {  // LiveQosTracker: tracks live XNQOS blocks and refreshes wRttMinInMsecs/wRttMedInMsecs as measured RTT arrives
    LiveQosTracker tracker;
    const uint32_t block = 0x4A002000u;
    tracker.Track(block, {{kQosHeaderSize, 1001u, 150u}, {kQosHeaderSize + kQosInfoSize, 1002u, 140u}});
    CHECK(tracker.Count() == 1);

    // No measured pings yet -> no updates.
    auto upd = tracker.CollectUpdates([](uint32_t) -> std::optional<uint32_t> { return std::nullopt; });
    CHECK(upd.empty());

    // Relay RTT arrives for 1001 (90 ms); 1002 still unmeasured.
    upd = tracker.CollectUpdates([](uint32_t n) -> std::optional<uint32_t> {
      return n == 1001u ? std::optional<uint32_t>(90u) : std::nullopt;
    });
    CHECK(upd.size() == 1);
    if (upd.size() == 1) {
      CHECK(upd[0].guest_addr == block + kQosHeaderSize + 12u && upd[0].rtt_ms == 90u);
    }

    // Same 90 ms on next frame -> deduplicated (no write).
    upd = tracker.CollectUpdates([](uint32_t n) -> std::optional<uint32_t> {
      return n == 1001u ? std::optional<uint32_t>(90u) : std::nullopt;
    });
    CHECK(upd.empty());

    // Direct P2P switch drops 1001 to 28 ms and 1002 arrives at 70000 (clamped to 65535).
    upd = tracker.CollectUpdates([](uint32_t n) -> std::optional<uint32_t> {
      if (n == 1001u) return 28u;
      if (n == 1002u) return 70000u;
      return std::nullopt;
    });
    CHECK(upd.size() == 2);
    if (upd.size() == 2) {
      CHECK(upd[0].guest_addr == block + kQosHeaderSize + 12u && upd[0].rtt_ms == 28u);
      CHECK(upd[1].guest_addr == block + kQosHeaderSize + kQosInfoSize + 12u && upd[1].rtt_ms == 65535u);
    }

    // Releasing the block untracks it and returns true once; a duplicate release (e.g. after rollback re-eviction)
    // returns false so NetDll_XNetQosRelease skips double-freeing the SDK system heap.
    CHECK(tracker.Release(block));
    CHECK(!tracker.Release(block));
    CHECK(!tracker.Release(0u));
    CHECK(!tracker.Release(0x4A009000u));
    CHECK(tracker.Count() == 0);
    upd = tracker.CollectUpdates([](uint32_t) -> std::optional<uint32_t> { return 12u; });
    CHECK(upd.empty());
    // Re-tracking a recycled address allows releasing it cleanly again.
    tracker.Track(block, {{kQosHeaderSize, 1001u, 150u}});
    CHECK(tracker.Release(block));
    CHECK(!tracker.Release(block));
  }
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
