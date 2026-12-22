// Host test for DOA ONLINE Max Ping policy, record codec & pre-join probe planner (src/retail/rpo_max_ping.{h,cpp}).
#include "../../src/retail/rpo_max_ping.h"

#include <cstdint>
#include <cstdio>
#include <iostream>
#include <limits>
#include <optional>
#include <string>

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::cerr << "FAIL line " << line << ": " << expr << "\n";
  }
}

#define CHECK(expr) Check(static_cast<bool>(expr), #expr, __LINE__)

using doa4::rp::meet::Record;
using doa4::rpo::FormatMaxPingLabel;
using doa4::rpo::FormatPingRefusalMessage;
using doa4::rpo::IsAllowedMaxPing;
using doa4::rpo::kAllowedMaxPings;
using doa4::rpo::kRecordKeyMaxPing;
using doa4::rpo::PreJoinProbePlanner;
using doa4::rpo::PreJoinProbeResult;
using doa4::rpo::ReadRecordMaxPing;
using doa4::rpo::SanitizeMaxPing;
using doa4::rpo::StepMaxPing;
using doa4::rpo::WriteRecordMaxPing;

void TestAllowedAndSanitize() {
  CHECK(kAllowedMaxPings.size() == 5);
  CHECK(kAllowedMaxPings[0] == 0);
  CHECK(kAllowedMaxPings[1] == 50);
  CHECK(kAllowedMaxPings[2] == 100);
  CHECK(kAllowedMaxPings[3] == 150);
  CHECK(kAllowedMaxPings[4] == 200);
  CHECK(std::string(kRecordKeyMaxPing) == "rpo_max_ping");

  for (uint16_t v : {uint16_t{0}, uint16_t{50}, uint16_t{100}, uint16_t{150}, uint16_t{200}}) {
    CHECK(IsAllowedMaxPing(v));
    CHECK(SanitizeMaxPing(v) == v);
  }

  for (uint16_t v : {uint16_t{1}, uint16_t{25}, uint16_t{49}, uint16_t{51}, uint16_t{75},
                     uint16_t{199}, uint16_t{201}, uint16_t{250}, uint16_t{300}, uint16_t{65535}}) {
    CHECK(!IsAllowedMaxPing(v));
    CHECK(SanitizeMaxPing(v) == 0);
  }

  CHECK(SanitizeMaxPing(-1) == 0);
  CHECK(SanitizeMaxPing(-50) == 0);
  CHECK(SanitizeMaxPing(70000) == 0);
  CHECK(SanitizeMaxPing(std::numeric_limits<int32_t>::min()) == 0);
  CHECK(SanitizeMaxPing(std::numeric_limits<int32_t>::max()) == 0);
}

void TestStepMaxPing() {
  CHECK(StepMaxPing(0, 1) == 50);
  CHECK(StepMaxPing(50, 1) == 100);
  CHECK(StepMaxPing(100, 1) == 150);
  CHECK(StepMaxPing(150, 1) == 200);
  CHECK(StepMaxPing(200, 1) == 0);

  CHECK(StepMaxPing(0, -1) == 200);
  CHECK(StepMaxPing(200, -1) == 150);
  CHECK(StepMaxPing(150, -1) == 100);
  CHECK(StepMaxPing(100, -1) == 50);
  CHECK(StepMaxPing(50, -1) == 0);

  CHECK(StepMaxPing(0, 2) == 100);
  CHECK(StepMaxPing(0, 5) == 0);
  CHECK(StepMaxPing(50, -2) == 200);
  CHECK(StepMaxPing(50, -7) == 200);
  CHECK(StepMaxPing(50, -8) == 150);
  CHECK(StepMaxPing(100, 0) == 100);

  // Invalid current value resets to index 0 (0 ms) before stepping.
  CHECK(StepMaxPing(75, 0) == 0);
  CHECK(StepMaxPing(75, 1) == 50);
  CHECK(StepMaxPing(75, -1) == 200);
}

void TestFormatMaxPingLabel() {
  CHECK(FormatMaxPingLabel(0) == "Off");
  CHECK(FormatMaxPingLabel(50) == "50 ms");
  CHECK(FormatMaxPingLabel(100) == "100 ms");
  CHECK(FormatMaxPingLabel(150) == "150 ms");
  CHECK(FormatMaxPingLabel(200) == "200 ms");
  CHECK(FormatMaxPingLabel(75) == "Off");
  CHECK(FormatMaxPingLabel(250) == "Off");
}

void TestRecordCodec() {
  Record rec;
  CHECK(ReadRecordMaxPing(rec) == 0);

  rec["name"] = "Lobby";
  WriteRecordMaxPing(&rec, 0);
  CHECK(rec.find(kRecordKeyMaxPing) == rec.end());
  CHECK(rec["name"] == "Lobby");
  CHECK(ReadRecordMaxPing(rec) == 0);

  for (uint16_t v : {uint16_t{50}, uint16_t{100}, uint16_t{150}, uint16_t{200}}) {
    WriteRecordMaxPing(&rec, v);
    CHECK(rec.count(kRecordKeyMaxPing) == 1);
    CHECK(rec[kRecordKeyMaxPing] == std::to_string(v));
    CHECK(ReadRecordMaxPing(rec) == v);
  }

  // Writing 0 or invalid value erases the key.
  WriteRecordMaxPing(&rec, 0);
  CHECK(rec.find(kRecordKeyMaxPing) == rec.end());
  CHECK(ReadRecordMaxPing(rec) == 0);

  WriteRecordMaxPing(&rec, 150);
  CHECK(ReadRecordMaxPing(rec) == 150);
  WriteRecordMaxPing(&rec, 250);
  CHECK(rec.find(kRecordKeyMaxPing) == rec.end());
  CHECK(ReadRecordMaxPing(rec) == 0);

  // Corrupt values read safely as 0.
  for (const char* bad : {"", "0", "25", "75", "250", "300", "abc", "-50", "+50", "050", "50 ", " 50", "50ms",
                          "9999999999"}) {
    rec[kRecordKeyMaxPing] = bad;
    CHECK(ReadRecordMaxPing(rec) == 0);
  }

  // Null pointer safety.
  WriteRecordMaxPing(nullptr, 100);
}

void TestPreJoinProbeScheduleAndEarlyDirect() {
  PreJoinProbePlanner planner;
  CHECK(!planner.active());
  CHECK(!planner.result().done);
  CHECK(!planner.TakeDueProbe(0).has_value());
  CHECK(planner.Tick(1000) == (PreJoinProbeResult{false, 0xFFFF, 0}));

  planner.Start(1000);
  CHECK(planner.active());
  CHECK(planner.sent_count() == 0);

  CHECK(planner.TakeDueProbe(1000) == std::optional<uint32_t>{0});
  CHECK(!planner.TakeDueProbe(1000).has_value());
  CHECK(!planner.TakeDueProbe(1119).has_value());
  CHECK(planner.TakeDueProbe(1120) == std::optional<uint32_t>{1});
  CHECK(!planner.TakeDueProbe(1239).has_value());
  CHECK(planner.TakeDueProbe(1240) == std::optional<uint32_t>{2});
  CHECK(planner.TakeDueProbe(1360) == std::optional<uint32_t>{3});
  CHECK(planner.TakeDueProbe(1480) == std::optional<uint32_t>{4});
  CHECK(!planner.TakeDueProbe(1600).has_value());
  CHECK(planner.sent_count() == 5);

  // Unsolicited / invalid probe ids are ignored.
  CHECK(!planner.OnDirectReply(5, 1500).done);
  CHECK(!planner.OnRelayReply(99, 1500).done);

  // Restart: 3 direct replies finish immediately (~265 ms) with path=2 and direct median even with 0 relay replies.
  planner.Start(0);
  CHECK(planner.TakeDueProbe(0) == std::optional<uint32_t>{0});
  PreJoinProbeResult r = planner.OnDirectReply(0, 30);
  CHECK(!r.done);

  // Duplicate direct reply for probe 0 (e.g. 2nd hole-punch PrePong) must not count twice.
  r = planner.OnDirectReply(0, 32);
  CHECK(!r.done);
  CHECK(planner.direct_count() == 1);

  CHECK(planner.TakeDueProbe(120) == std::optional<uint32_t>{1});
  r = planner.OnDirectReply(1, 160);  // rtt = 40
  CHECK(!r.done);
  CHECK(planner.direct_count() == 2);

  CHECK(planner.TakeDueProbe(240) == std::optional<uint32_t>{2});
  r = planner.OnDirectReply(2, 265);  // rtt = 25; sorted = {25, 30, 40}, median = 30
  CHECK(r.done);
  CHECK(r.path == 2);
  CHECK(r.rtt_ms == 30);
  CHECK(planner.relay_count() == 0);
  CHECK(!planner.TakeDueProbe(360).has_value());
}

void TestPreJoinProbeRelayWaitsUntil360() {
  PreJoinProbePlanner planner;
  planner.Start(0);

  CHECK(planner.TakeDueProbe(0) == std::optional<uint32_t>{0});
  CHECK(!planner.OnRelayReply(0, 45).done);   // rtt = 45

  CHECK(planner.TakeDueProbe(120) == std::optional<uint32_t>{1});
  CHECK(!planner.OnRelayReply(1, 180).done);  // rtt = 60

  CHECK(planner.TakeDueProbe(240) == std::optional<uint32_t>{2});
  PreJoinProbeResult r = planner.OnRelayReply(2, 290);  // rtt = 50; 3 relay replies, but elapsed=290 < 360
  CHECK(!r.done);
  CHECK(planner.relay_count() == 3);

  CHECK(!planner.Tick(359).done);
  r = planner.Tick(360);
  CHECK(r.done);
  CHECK(r.path == 1);
  CHECK(r.rtt_ms == 50);
}

void TestPreJoinProbeDirectWinsOverRelay() {
  PreJoinProbePlanner planner;
  planner.Start(0);

  CHECK(planner.TakeDueProbe(0) == std::optional<uint32_t>{0});
  CHECK(!planner.OnRelayReply(0, 70).done);  // relay rtt = 70

  CHECK(planner.TakeDueProbe(120) == std::optional<uint32_t>{1});
  CHECK(!planner.OnDirectReply(1, 155).done);  // direct rtt = 35
  CHECK(!planner.OnRelayReply(1, 200).done);   // relay rtt = 80

  CHECK(planner.TakeDueProbe(240) == std::optional<uint32_t>{2});
  CHECK(!planner.OnDirectReply(2, 285).done);  // direct rtt = 45 (2 direct replies)
  CHECK(!planner.OnRelayReply(2, 330).done);   // relay rtt = 90 (3 relay replies, elapsed 330 < 360)

  // At 360 ms, relay >= 3 & elapsed >= 360 finishes, and 2 direct replies beat 3 relay replies.
  const PreJoinProbeResult r = planner.Tick(360);
  CHECK(r.done);
  CHECK(r.path == 2);
  CHECK(r.rtt_ms == 35);  // lower middle of {35, 45}
}

void TestPreJoinProbeTimeoutAndWrap() {
  PreJoinProbePlanner planner;

  // 0 replies -> timeout at 1000 ms.
  planner.Start(500);
  CHECK(planner.TakeDueProbe(500) == std::optional<uint32_t>{0});
  CHECK(!planner.Tick(1499).done);
  PreJoinProbeResult r = planner.Tick(1500);
  CHECK(r.done);
  CHECK(r.path == 0);
  CHECK(r.rtt_ms == 0xFFFF);

  // 1 direct + 1 relay reply (< 2 each) -> timeout at 1000 ms with {true, 0xFFFF, 0}.
  planner.Start(0);
  CHECK(planner.TakeDueProbe(0) == std::optional<uint32_t>{0});
  CHECK(!planner.OnDirectReply(0, 20).done);
  CHECK(!planner.OnRelayReply(0, 40).done);
  CHECK(!planner.Tick(999).done);
  // Reply arriving at or after timeout (1000 ms) is ignored.
  CHECK(planner.TakeDueProbe(120) == std::optional<uint32_t>{1});
  r = planner.OnDirectReply(1, 1000);
  CHECK(r.done);
  CHECK(r.path == 0);
  CHECK(r.rtt_ms == 0xFFFF);

  // 2 relay replies + 1 direct reply at timeout -> picks relay (path=1).
  planner.Start(100);
  CHECK(planner.TakeDueProbe(100) == std::optional<uint32_t>{0});
  CHECK(!planner.OnRelayReply(0, 180).done);   // rtt = 80
  CHECK(!planner.OnDirectReply(0, 140).done);  // rtt = 40
  CHECK(planner.TakeDueProbe(220) == std::optional<uint32_t>{1});
  CHECK(!planner.OnRelayReply(1, 320).done);  // rtt = 100
  r = planner.Tick(1100);
  CHECK(r.done);
  CHECK(r.path == 1);
  CHECK(r.rtt_ms == 80);  // lower middle of {80, 100}

  // Wrap-around across uint32_t boundary.
  planner.Start(0xFFFFFE00u);
  CHECK(planner.TakeDueProbe(0xFFFFFE00u) == std::optional<uint32_t>{0});
  CHECK(planner.TakeDueProbe(0xFFFFFE78u) == std::optional<uint32_t>{1});  // +120 ms
  CHECK(planner.TakeDueProbe(0xFFFFFF68u) == std::optional<uint32_t>{2});  // +360 ms (missed +240, catches up)
  CHECK(!planner.OnRelayReply(0, 0xFFFFFE32u).done);                       // rtt = 50
  CHECK(!planner.OnRelayReply(1, 0xFFFFFEB4u).done);                       // rtt = 60
  r = planner.OnRelayReply(2, 0xFFFFFFAEu);                                // +430 ms >= 360, rtt = 70
  CHECK(r.done);
  CHECK(r.path == 1);
  CHECK(r.rtt_ms == 60);

  // Reset clears active state.
  planner.Reset();
  CHECK(!planner.active());
  CHECK(!planner.result().done);
}

void TestFormatPingRefusalMessage() {
  CHECK(FormatPingRefusalMessage(185, 150) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.\n(Your ping: 185 ms / Max: 150 ms)");
  CHECK(FormatPingRefusalMessage(0xFFFF, 150) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.");
  CHECK(FormatPingRefusalMessage(120, 0) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.");
  CHECK(FormatPingRefusalMessage(0xFFFF, 0) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.");
}

}  // namespace

int main() {
  TestAllowedAndSanitize();
  TestStepMaxPing();
  TestFormatMaxPingLabel();
  TestRecordCodec();
  TestPreJoinProbeScheduleAndEarlyDirect();
  TestPreJoinProbeRelayWaitsUntil360();
  TestPreJoinProbeDirectWinsOverRelay();
  TestPreJoinProbeTimeoutAndWrap();
  TestFormatPingRefusalMessage();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
