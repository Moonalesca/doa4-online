// Host test for DOA ONLINE Max Ping policy, record codec & pre-join probe planner (src/retail/rpo_max_ping.{h,cpp}).
#include "../../src/retail/rpo_max_ping.h"
#include <algorithm>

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
using doa4::rpo::CreateLobbyMaxPingMenuState;
using doa4::rpo::CreateLobbyMaxPingStepResult;
using doa4::rpo::EncodeUtf16BeNullTerminated;
using doa4::rpo::FormatAlpha152Label;
using doa4::rpo::FormatCrossplayLabel;
using doa4::rpo::FormatMaxPingLabel;
using doa4::rpo::FormatJoinRefusalUtf16Be;
using doa4::rpo::FormatPingRefusalMessage;
using doa4::rpo::FormatPingRefusalUtf16Be;
using doa4::rpo::IsAllowedMaxPing;
using doa4::rpo::kAllowedMaxPings;
using doa4::rpo::kCreateAlpha152FirstTimeNotice;
using doa4::rpo::kCreateAlpha152HelpText;
using doa4::rpo::kCreateAlpha152Label;
using doa4::rpo::kCreateAlpha152RowIndex;
using doa4::rpo::kCreateCrossplayHelpText;
using doa4::rpo::kCreateCrossplayLabel;
using doa4::rpo::kCreateCrossplayRowIndex;
using doa4::rpo::kCreateFocusMoveSfxId;
using doa4::rpo::kCreateLobbyPageAddr;
using doa4::rpo::kCreateMaxPingHelpText;
using doa4::rpo::kCreateMaxPingLabel;
using doa4::rpo::kCreateMaxPingRowIndex;
using doa4::rpo::kCreateMaxPingSfxId;
using doa4::rpo::kDoa2uStagesRefusalText;
using doa4::rpo::kJoinNoticePageAddr;
using doa4::rpo::kJoinSearchLostNoticePageAddr;
using doa4::rpo::kLrApplyMessageToWidgets;
using doa4::rpo::kQuickMatchNoticePageAddr;
using doa4::rpo::kRecordKeyAlpha152;
using doa4::rpo::kRecordKeyCrossplay;
using doa4::rpo::kRecordKeyDoa2uCompat;
using doa4::rpo::kRecordKeyDoa2uStages;
using doa4::rpo::kRecordKeyMaxPing;
using doa4::rpo::PreJoinProbePlanner;
using doa4::rpo::PreJoinProbeResult;
using doa4::rpo::ReadRecordAlpha152;
using doa4::rpo::ReadRecordCrossplay;
using doa4::rpo::ReadRecordDoa2uCompat;
using doa4::rpo::ReadRecordDoa2uStages;
using doa4::rpo::ReadRecordMaxPing;
using doa4::rpo::SanitizeMaxPing;
using doa4::rpo::ShouldSwapJoinRefusalDialog;
using doa4::rpo::StepMaxPing;
using doa4::rpo::WriteRecordAlpha152;
using doa4::rpo::WriteRecordCrossplay;
using doa4::rpo::WriteRecordDoa2uStages;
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

  // Alpha-152 record codec & formatting.
  CHECK(std::string(kRecordKeyAlpha152) == "rpo_alpha152");
  CHECK(FormatAlpha152Label(false) == "No");
  CHECK(FormatAlpha152Label(true) == "Yes");
  Record arec;
  CHECK(!ReadRecordAlpha152(arec));
  WriteRecordAlpha152(&arec, true);
  CHECK(arec.count(kRecordKeyAlpha152) == 1);
  CHECK(arec[kRecordKeyAlpha152] == "1");
  CHECK(ReadRecordAlpha152(arec));
  WriteRecordAlpha152(&arec, false);
  CHECK(arec.find(kRecordKeyAlpha152) == arec.end());
  CHECK(!ReadRecordAlpha152(arec));
  for (const char* bad : {"", "0", "2", "true", "yes", "01", "1 ", " 1"}) {
    arec[kRecordKeyAlpha152] = bad;
    CHECK(!ReadRecordAlpha152(arec));
  }
  WriteRecordAlpha152(nullptr, true);

  // DOA2U stages & compat record codecs.
  CHECK(std::string(kRecordKeyDoa2uStages) == "rpo_doa2u_stages");
  CHECK(std::string(kRecordKeyDoa2uCompat) == "rpo_doa2u_compat");
  CHECK(std::string(kDoa2uStagesRefusalText) ==
        "This lobby requires DOA2U stages. Import DOA2U stages in Extras to join.");
  Record srec;
  CHECK(!ReadRecordDoa2uStages(srec));
  CHECK(ReadRecordDoa2uCompat(srec));
  WriteRecordDoa2uStages(&srec, true);
  CHECK(srec.count(kRecordKeyDoa2uStages) == 1 && srec[kRecordKeyDoa2uStages] == "1");
  CHECK(ReadRecordDoa2uStages(srec));
  WriteRecordDoa2uStages(&srec, false);
  CHECK(srec.find(kRecordKeyDoa2uStages) == srec.end());
  CHECK(!ReadRecordDoa2uStages(srec));
  for (const char* bad : {"", "0", "2", "true", "yes", "01", "1 ", " 1"}) {
    srec[kRecordKeyDoa2uStages] = bad;
    CHECK(!ReadRecordDoa2uStages(srec));
  }
  WriteRecordDoa2uStages(nullptr, true);
  srec[kRecordKeyDoa2uCompat] = "0";
  CHECK(!ReadRecordDoa2uCompat(srec));
  for (const char* compat : {"", "1", "2", "00", "false", "0 "}) {
    srec[kRecordKeyDoa2uCompat] = compat;
    CHECK(ReadRecordDoa2uCompat(srec));
  }
  srec.erase(kRecordKeyDoa2uCompat);
  CHECK(ReadRecordDoa2uCompat(srec));

  // Crossplay record codec & formatting.
  CHECK(std::string(kRecordKeyCrossplay) == "rpo_crossplay");
  CHECK(FormatCrossplayLabel(false) == "Off");
  CHECK(FormatCrossplayLabel(true) == "On");
  Record crec;
  CHECK(!ReadRecordCrossplay(crec));
  WriteRecordCrossplay(&crec, true);
  CHECK(crec.count(kRecordKeyCrossplay) == 1 && crec[kRecordKeyCrossplay] == "1");
  CHECK(ReadRecordCrossplay(crec));
  WriteRecordCrossplay(&crec, false);
  CHECK(crec.find(kRecordKeyCrossplay) == crec.end());
  CHECK(!ReadRecordCrossplay(crec));
  for (const char* bad : {"", "0", "2", "true", "yes", "01", "1 ", " 1"}) {
    crec[kRecordKeyCrossplay] = bad;
    CHECK(!ReadRecordCrossplay(crec));
  }
  WriteRecordCrossplay(nullptr, true);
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

// One direct answer beside three over the server at 360 ms (the host's router ate a direct probe, another was lost): the
// direct path works, so it waits for the second answer instead of judging the slower way over the server.
void TestPreJoinProbeLoneDirectAnswerWaits() {
  for (const bool second_comes : {true, false}) {
    PreJoinProbePlanner planner;
    planner.Start(0);
    CHECK(planner.TakeDueProbe(0) == std::optional<uint32_t>{0});
    CHECK(planner.TakeDueProbe(120) == std::optional<uint32_t>{1});
    CHECK(!planner.OnRelayReply(0, 140).done);
    CHECK(!planner.OnDirectReply(1, 180).done);  // rtt = 60
    CHECK(planner.TakeDueProbe(240) == std::optional<uint32_t>{2});
    CHECK(!planner.OnRelayReply(1, 260).done);
    CHECK(planner.TakeDueProbe(360) == std::optional<uint32_t>{3});
    CHECK(!planner.OnRelayReply(2, 380).done);  // the third over the server, past 360 ms
    CHECK(!planner.Tick(410).done);
    PreJoinProbeResult r;
    if (second_comes) {
      r = planner.OnDirectReply(3, 422);  // rtt = 62
      CHECK(r.done && r.path == 2 && r.rtt_ms == 60);
    } else {
      CHECK(planner.TakeDueProbe(480) == std::optional<uint32_t>{4});
      CHECK(!planner.Tick(999).done);
      r = planner.Tick(1000);
      CHECK(r.done && r.path == 1 && r.rtt_ms == 140);
    }
  }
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
  // no probe came back: nothing is known about the connection, so the text must not call it slow
  CHECK(FormatPingRefusalMessage(0xFFFF, 150) ==
        "Could not measure your ping to the host. This lobby has a ping limit, so please try again.");
  CHECK(FormatPingRefusalMessage(120, 0) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.");
  CHECK(FormatPingRefusalMessage(0xFFFF, 0) ==
        "Could not measure your ping to the host. This lobby has a ping limit, so please try again.");
}

std::string DecodeUtf16BeAscii(const std::vector<uint8_t>& bytes) {
  if (bytes.size() < 2 || (bytes.size() % 2) != 0) return "<bad-len>";
  if (bytes[bytes.size() - 2] != 0 || bytes[bytes.size() - 1] != 0) return "<no-nul>";
  std::string out;
  for (size_t i = 0; i + 2 < bytes.size(); i += 2) {
    const uint16_t u = static_cast<uint16_t>((static_cast<uint16_t>(bytes[i]) << 8) | bytes[i + 1]);
    CHECK(u != 0);
    if (u >= 128) return "<non-ascii>";
    out.push_back(static_cast<char>(u));
  }
  return out;
}

void TestCreateLobbyMaxPingMenuState() {
  using doa4::rpo::CustomFocus;
  using doa4::rpo::FormatDoa2uStagesLabel;
  using doa4::rpo::kCreateDoa2uStagesFirstTimeNotice;
  using doa4::rpo::kCreateDoa2uStagesHelpText;
  using doa4::rpo::kCreateDoa2uStagesLabel;
  using doa4::rpo::kCreateDoa2uStagesNoStagesHelpText;
  using doa4::rpo::kCreateDoa2uStagesRowIndex;
  using doa4::rpo::kCreateEditCancelSfxId;
  using doa4::rpo::kCreateEditEnterSfxId;
  using doa4::rpo::kCreateFlagRowIndex;
  using doa4::rpo::kCreateLanguageRowIndex;

  CHECK(kCreateLanguageRowIndex == 14);
  CHECK(kCreateFlagRowIndex == 15);
  CHECK(kCreateMaxPingRowIndex == 16);
  CHECK(kCreateAlpha152RowIndex == 17);
  CHECK(kCreateDoa2uStagesRowIndex == 18);
  CHECK(kCreateEditEnterSfxId == 0x3Cu);
  CHECK(kCreateEditCancelSfxId == 5u);
  CHECK(kCreateFocusMoveSfxId == 9u);
  CHECK(std::string(kCreateMaxPingLabel) == "Max Ping");
  CHECK(std::string(kCreateMaxPingHelpText) == "Set the maximum ping allowed to join this lobby.");
  CHECK(std::string(kCreateAlpha152Label) == "Alpha-152");
  CHECK(std::string(kCreateAlpha152HelpText) ==
        "Allow Alpha-152 in character select (matches with her are unranked).");
  CHECK(std::string(kCreateAlpha152FirstTimeNotice) ==
        "Matches in this lobby where Alpha-152 is picked are unranked and will not count for grade points or "
        "leaderboard stats.\nYou will still earn Zack Cash as normal.");
  CHECK(std::string(kCreateDoa2uStagesLabel) == "DOA2U Stages");
  CHECK(std::string(kCreateDoa2uStagesHelpText) ==
        "Require players to have DOA2U stages imported to join (matches on DOA2U stages are unranked).");
  CHECK(std::string(kCreateDoa2uStagesNoStagesHelpText) ==
        "Import DOA2U stages in Extras to require them for this lobby.");
  CHECK(std::string(kCreateDoa2uStagesFirstTimeNotice) ==
        "Matches on DOA2U stages are unranked and will not count for grade points or leaderboard stats.\nYou will "
        "still earn Zack Cash as normal.");
  CHECK(FormatDoa2uStagesLabel(false, false) == "Off");
  CHECK(FormatDoa2uStagesLabel(true, false) == "Off");
  CHECK(FormatDoa2uStagesLabel(false, true) == "Off");
  CHECK(FormatDoa2uStagesLabel(true, true) == "Required");

  CreateLobbyMaxPingMenuState menu;
  CHECK(!menu.open());
  CHECK(menu.focus() == CustomFocus::kNone);
  CHECK(!menu.editing());
  CHECK(!menu.alpha152_enabled());
  CHECK(!menu.confirmed_alpha152());
  CHECK(!menu.doa2u_stages_required());
  CHECK(!menu.confirmed_doa2u_stages());
  CHECK(menu.alpha152_label() == "No");
  CHECK(!menu.HandleInput(15, false, true, false, false, false, false).handled);

  // Open sanitizes invalid initial value to 0 ("Off") and resets Alpha-152 / DOA2U Stages / focus / editing.
  menu.Open(75, true);
  CHECK(menu.open());
  CHECK(menu.focus() == CustomFocus::kNone);
  CHECK(!menu.editing());
  CHECK(menu.has_local_doa2u_stages());
  CHECK(menu.value_ms() == 0);
  CHECK(menu.confirmed_ms() == 0);
  CHECK(menu.value_label() == "Off");
  CHECK(!menu.alpha152_enabled());
  CHECK(!menu.confirmed_alpha152());
  CHECK(menu.alpha152_label() == "No");
  CHECK(!menu.doa2u_stages_required());
  CHECK(!menu.confirmed_doa2u_stages());
  CHECK(menu.doa2u_stages_label() == "Off");

  // Native passthroughs: unrelated rows, Flag Up/Left/A/B, Language Up/Left/Right/A/B, Create Down/Left/Right.
  CHECK(!menu.HandleInput(7, false, true, false, false, false, false).handled);
  CHECK(!menu.HandleInput(14, true, false, false, false, false, false).handled);
  CHECK(!menu.HandleInput(14, false, false, true, false, false, false).handled);
  CHECK(!menu.HandleInput(14, false, false, false, true, false, false).handled);
  CHECK(!menu.HandleInput(14, false, false, false, false, true, false).handled);
  CHECK(!menu.HandleInput(14, false, false, false, false, false, true).handled);
  CHECK(!menu.HandleInput(15, true, false, false, false, false, false).handled);
  CHECK(!menu.HandleInput(15, false, false, true, false, false, false).handled);
  CHECK(!menu.HandleInput(15, false, false, false, false, true, false).handled);
  CHECK(!menu.HandleInput(15, false, false, false, false, false, true).handled);
  CHECK(!menu.HandleInput(0, false, true, false, false, false, false).handled);
  CHECK(!menu.HandleInput(0, false, false, true, false, false, false).handled);
  CHECK(!menu.HandleInput(0, false, false, false, true, false, false).handled);
  CHECK(menu.focus() == CustomFocus::kNone);

  // Language (14) + Down -> kMaxPing (16), kMaxPing + Up -> Language (14).
  CreateLobbyMaxPingStepResult r = menu.HandleInput(14, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && !r.editing && !r.exited_to_native_row.has_value());
  CHECK(r.sfx_id == kCreateFocusMoveSfxId && menu.focus() == CustomFocus::kMaxPing);
  r = menu.HandleInput(14, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{14});
  CHECK(r.sfx_id == kCreateFocusMoveSfxId && menu.focus() == CustomFocus::kNone);

  // Flag (15) + Right -> kMaxPing (16); kMaxPing + Left -> Flag (15); kMaxPing + Right -> Flag (15).
  r = menu.HandleInput(15, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, false, true, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{15});
  CHECK(r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing);
  r = menu.HandleInput(15, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{15});

  // Flag (15) + Down -> kAlpha152 (17); kAlpha152 + Up -> Flag (15).
  r = menu.HandleInput(15, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{15});
  CHECK(r.sfx_id == kCreateFocusMoveSfxId);

  // Full bottom grid traversal:
  // Flag -> Down -> Alpha-152 -> Right -> DOA2U Stages -> Left -> Alpha-152 -> Left -> DOA2U Stages
  // -> Up -> Max Ping -> Down -> DOA2U Stages -> Down -> Crossplay -> Down -> Create (0)
  // -> Up -> Crossplay -> Up -> DOA2U Stages (remembers right col).
  CHECK(menu.HandleInput(15, false, true, false, false, false, false).focus == CustomFocus::kAlpha152);
  r = menu.HandleInput(15, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kDoa2uStages && !r.doa2u_stages_changed && !r.alpha152_changed);
  CHECK(r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, false, true, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, false, true, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kDoa2uStages && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kDoa2uStages && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kCrossplay && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(15, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{0});
  CHECK(r.sfx_id == kCreateFocusMoveSfxId);
  // Create (0) + Up -> Crossplay (19), Crossplay + Up -> DOA2U Stages (18) (remembered right col).
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kCrossplay && r.sfx_id == kCreateFocusMoveSfxId);
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kDoa2uStages && r.sfx_id == kCreateFocusMoveSfxId);
  // Move back to Alpha-152, exit Down -> Crossplay -> Down -> Create (0) -> Up -> Crossplay -> Up -> Alpha-152.
  CHECK(menu.HandleInput(0, false, false, true, false, false, false).focus == CustomFocus::kAlpha152);
  CHECK(menu.HandleInput(0, false, true, false, false, false, false).focus == CustomFocus::kCrossplay);
  r = menu.HandleInput(0, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kNone && r.exited_to_native_row == uint16_t{0});
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kCrossplay);
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && r.sfx_id == kCreateFocusMoveSfxId);
  // Fresh open defaults Create (0) + Up -> Crossplay -> Up -> Alpha-152 (left col).
  menu.Open(0, true);
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kCrossplay);
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && r.sfx_id == kCreateFocusMoveSfxId);

  // Max Ping (16) edit mode: A enters (0x3C), Right steps with SFX 9, Up/Down ignored,
  // B reverts to 0 and stays browsing on kMaxPing (cancelled_page == false, sfx_id == 5).
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.focus == CustomFocus::kDoa2uStages);
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.focus == CustomFocus::kMaxPing && !menu.editing());
  // Idle frame while browsing does nothing.
  r = menu.HandleInput(0, false, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && !r.editing && r.sfx_id == 0);
  // A enters edit mode.
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && r.editing && menu.editing() && r.sfx_id == 0x3Cu);
  // Right steps 0 -> 50 -> 100 with SFX 9.
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.editing && r.value_changed && r.value_ms == 50 && r.sfx_id == 9u);
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.editing && r.value_changed && r.value_ms == 100 && r.sfx_id == 9u);
  // Up/Down ignored while editing.
  r = menu.HandleInput(0, true, false, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && r.editing && !r.value_changed &&
        !r.exited_to_native_row.has_value() && r.sfx_id == 0);
  r = menu.HandleInput(0, false, true, false, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && r.editing && !r.value_changed &&
        !r.exited_to_native_row.has_value() && r.sfx_id == 0);
  // B reverts to 0, exits edit, DOES NOT cancel page, stays on kMaxPing, SFX 5.
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && !r.editing && !menu.editing() && !r.cancelled_page &&
        r.value_ms == 0 && menu.value_ms() == 0 && r.sfx_id == 5u && menu.open());
  // Re-enter edit, step 0 -> 50 -> 100 -> 150, A confirms 150 and exits edit (SFX 0x3C).
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).value_ms == 50);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).value_ms == 100);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).value_ms == 150);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && r.focus == CustomFocus::kMaxPing && !r.editing && !menu.editing() && r.value_ms == 150 &&
        menu.value_ms() == 150 && r.sfx_id == 0x3Cu);
  // Step Left wraps cleanly while editing: 150 -> 100 -> 50 -> 0 -> 200.
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  for (uint16_t expected : {uint16_t{100}, uint16_t{50}, uint16_t{0}, uint16_t{200}}) {
    r = menu.HandleInput(0, false, false, true, false, false, false);
    CHECK(r.handled && r.editing && r.value_changed && r.value_ms == expected && r.sfx_id == 9u);
  }
  // Confirm 200 -> wait, revert with B back to 150!
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(!r.editing && menu.value_ms() == 200);
  // B while browsing cancels the Create Lobby page and reverts uncommitted Max Ping (back to 0).
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && r.cancelled_page && !r.editing && r.focus == CustomFocus::kNone && r.value_ms == 0 &&
        !menu.open());

  // Alpha-152 (17) edit flow: A enters, Left/Right toggles, B reverts / A confirms.
  menu.Open(50, true);
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kCrossplay);
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kAlpha152);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && r.editing && r.sfx_id == 0x3Cu);
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.editing && r.alpha152_changed && r.alpha152_enabled && r.sfx_id == 9u);
  CHECK(menu.alpha152_label() == "Yes");
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && !r.editing && !r.cancelled_page && r.focus == CustomFocus::kAlpha152 && !r.alpha152_enabled &&
        r.alpha152_changed && r.sfx_id == 5u);
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, true, false, false, false).alpha152_enabled);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && !r.editing && menu.alpha152_enabled() && r.sfx_id == 0x3Cu);

  // DOA2U Stages (18) with has_local_doa2u_stages == true: A enters, Left/Right toggles Off <-> Required, B reverts / A confirms.
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kDoa2uStages && !r.editing);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && r.editing && r.focus == CustomFocus::kDoa2uStages && r.sfx_id == 0x3Cu);
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.editing && r.doa2u_stages_changed && r.doa2u_stages_required && r.sfx_id == 9u);
  CHECK(menu.doa2u_stages_label() == "Required");
  r = menu.HandleInput(0, false, false, true, false, false, false);
  CHECK(r.handled && r.editing && r.doa2u_stages_changed && !r.doa2u_stages_required && r.sfx_id == 9u);
  CHECK(menu.doa2u_stages_label() == "Off");
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).doa2u_stages_required);
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && !r.editing && !r.cancelled_page && r.focus == CustomFocus::kDoa2uStages &&
        !r.doa2u_stages_required && r.doa2u_stages_changed && r.sfx_id == 5u);
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).doa2u_stages_required);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && !r.editing && menu.doa2u_stages_required() && r.sfx_id == 0x3Cu);

  // Confirm commits all three; reopening keeps Max Ping but ALWAYS resets Alpha-152, DOA2U Stages, & Crossplay to false.
  CHECK(menu.Confirm() == 50);
  CHECK(!menu.open() && menu.focus() == CustomFocus::kNone && !menu.editing());
  CHECK(menu.confirmed_ms() == 50 && menu.confirmed_alpha152() && menu.confirmed_doa2u_stages() &&
        !menu.confirmed_crossplay());

  // Crossplay (19) mutual exclusivity with Alpha-152 & DOA2U Stages, plus B-revert restoration.
  menu.Open(50, true);
  CHECK(kCreateCrossplayRowIndex == 19u);
  CHECK(std::string(kCreateCrossplayLabel) == "Xbox 360 Crossplay");
  CHECK(!std::string(kCreateCrossplayHelpText).empty());
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kCrossplay);
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kAlpha152);
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).alpha152_enabled);
  CHECK(!menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).focus == CustomFocus::kDoa2uStages);
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).doa2u_stages_required);
  CHECK(!menu.HandleInput(0, false, false, false, false, true, false).editing);
  // Move down to Crossplay, toggle ON -> automatically clears Alpha-152 and DOA2U Stages!
  CHECK(menu.HandleInput(0, false, true, false, false, false, false).focus == CustomFocus::kCrossplay);
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.editing && r.crossplay_changed && r.crossplay_enabled && r.alpha152_changed &&
        !r.alpha152_enabled && r.doa2u_stages_changed && !r.doa2u_stages_required);
  CHECK(menu.crossplay_label() == "On");
  // B while editing Crossplay reverts Crossplay OFF and restores Alpha-152 & DOA2U Stages!
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && !r.editing && !r.cancelled_page && !menu.crossplay_enabled() && menu.alpha152_enabled() &&
        menu.doa2u_stages_required());
  // Toggle Crossplay ON again and confirm with A, then Confirm() commits Crossplay=true and clears alpha/doa2u.
  CHECK(menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).crossplay_enabled);
  CHECK(!menu.HandleInput(0, false, false, false, false, true, false).editing);
  CHECK(menu.Confirm() == 50);
  CHECK(menu.confirmed_crossplay() && !menu.confirmed_alpha152() && !menu.confirmed_doa2u_stages());

  // DOA2U Stages (18) with has_local_doa2u_stages == false: A rejects without entering edit; Left/Right still browse.
  menu.Open(50, false);
  CHECK(!menu.has_local_doa2u_stages());
  CHECK(!menu.alpha152_enabled() && !menu.confirmed_alpha152());
  CHECK(!menu.doa2u_stages_required() && !menu.confirmed_doa2u_stages());
  CHECK(!menu.crossplay_enabled() && !menu.confirmed_crossplay());
  CHECK(menu.doa2u_stages_label() == "Off");
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kCrossplay);
  CHECK(menu.HandleInput(0, true, false, false, false, false, false).focus == CustomFocus::kAlpha152);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).focus == CustomFocus::kDoa2uStages);
  r = menu.HandleInput(0, false, false, false, false, true, false);
  CHECK(r.handled && r.rejected && !r.editing && !menu.editing() && !r.doa2u_stages_required &&
        !menu.doa2u_stages_required() && r.focus == CustomFocus::kDoa2uStages);
  r = menu.HandleInput(0, false, false, true, false, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && !r.doa2u_stages_changed && !r.alpha152_changed);
  CHECK(menu.HandleInput(0, false, false, false, true, false, false).focus == CustomFocus::kDoa2uStages);
  r = menu.HandleInput(0, false, false, false, true, false, false);
  CHECK(r.handled && r.focus == CustomFocus::kAlpha152 && !r.doa2u_stages_changed && !r.alpha152_changed);
  // Cancel via B while browsing kAlpha152 cancels the page.
  r = menu.HandleInput(0, false, false, false, false, false, true);
  CHECK(r.handled && r.cancelled_page && !menu.open() && menu.focus() == CustomFocus::kNone);
}

void TestUtf16BeEncoderAndRefusalDialog() {
  const std::vector<uint8_t> empty = EncodeUtf16BeNullTerminated("");
  CHECK(empty.size() == 2 && empty[0] == 0x00 && empty[1] == 0x00);

  const std::vector<uint8_t> hi = EncodeUtf16BeNullTerminated("Hi!");
  CHECK(hi.size() == 8);
  CHECK(hi[0] == 0x00 && hi[1] == 'H');
  CHECK(hi[2] == 0x00 && hi[3] == 'i');
  CHECK(hi[4] == 0x00 && hi[5] == '!');
  CHECK(hi[6] == 0x00 && hi[7] == 0x00);

  // Truncation respects max_chars and never leaves a dangling surrogate pair.
  const std::vector<uint8_t> trunc_ascii = EncodeUtf16BeNullTerminated("abcdef", 3);
  CHECK(DecodeUtf16BeAscii(trunc_ascii) == "abc");
  // U+1F600 (4-byte UTF-8 -> 2 UTF-16BE units: D83D DE00) fits in max_chars=2, skipped if max_chars=1.
  const std::vector<uint8_t> emoji_skip = EncodeUtf16BeNullTerminated("\xF0\x9F\x98\x80", 1);
  CHECK(emoji_skip.size() == 2 && emoji_skip[0] == 0x00 && emoji_skip[1] == 0x00);
  const std::vector<uint8_t> emoji_fit = EncodeUtf16BeNullTerminated("\xF0\x9F\x98\x80", 2);
  CHECK(emoji_fit.size() == 6);
  CHECK(emoji_fit[0] == 0xD8 && emoji_fit[1] == 0x3D && emoji_fit[2] == 0xDE && emoji_fit[3] == 0x00);
  CHECK(emoji_fit[4] == 0x00 && emoji_fit[5] == 0x00);

  // Full ping refusal dialog string + detail line in UTF-16BE.
  const std::vector<uint8_t> detail = FormatPingRefusalUtf16Be(185, 150);
  CHECK(DecodeUtf16BeAscii(detail) ==
        "Your connection speed doesn't meet the lobby criteria set by the host.\n(Your ping: 185 ms / Max: 150 ms)");
  const std::vector<uint8_t> plain = FormatPingRefusalUtf16Be(0xFFFF, 150);
  CHECK(DecodeUtf16BeAscii(plain) ==
        "Could not measure your ping to the host. This lobby has a ping limit, so please try again.");

  // The notice's text by the refusal's reason.
  CHECK(DecodeUtf16BeAscii(FormatJoinRefusalUtf16Be({.no_public_slot = true})) ==
        "No public slots are available in this lobby.");
  CHECK(DecodeUtf16BeAscii(FormatJoinRefusalUtf16Be({.lobby_full = true})) == "This lobby is full.");
  CHECK(FormatJoinRefusalUtf16Be({185, 150}) == detail);
  CHECK(FormatJoinRefusalUtf16Be({0xFFFF, 150}) == plain);
  CHECK(DecodeUtf16BeAscii(FormatJoinRefusalUtf16Be({.no_public_slot = true}, 9)) == "No public");
  CHECK(DecodeUtf16BeAscii(FormatJoinRefusalUtf16Be({.doa2u_stages_required = true})) ==
        "This lobby requires DOA2U stages. Import DOA2U stages in Extras to join.");

  // Dialog interception gate: only online join-failure pages via sub_824A43D8 (r3=1, r4=20).
  CHECK(ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, kJoinNoticePageAddr));
  CHECK(ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, kJoinSearchLostNoticePageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(false, kLrApplyMessageToWidgets, 1u, 20u, kJoinNoticePageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(true, 0x824AAC20u, 1u, 20u, kJoinNoticePageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 0u, 1u, kJoinNoticePageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 10u, kJoinNoticePageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, kCreateLobbyPageAddr));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, 0x82E6FDA4u));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, 0x82E7482Cu));
  CHECK(!ShouldSwapJoinRefusalDialog(true, kLrApplyMessageToWidgets, 1u, 20u, 0x82E745BCu));
}

// One result as the game keeps it (0x88 bytes): the sid, the four slot counts the row shows, the measured ping's pointer.
std::vector<uint8_t> GameResult(uint8_t sid_low, uint8_t open_pub, uint8_t open_priv, uint8_t filled_pub) {
  std::vector<uint8_t> e(0x88, 0xEE);
  const uint8_t sid[8] = {0x80, 0, 0, 0, 0, 0, 0, sid_low};
  std::copy(std::begin(sid), std::end(sid), e.begin());
  const uint8_t slots[4] = {open_pub, open_priv, filled_pub, 0};
  for (size_t i = 0; i < 4; ++i) {
    for (size_t b = 0; b < 4; ++b) e[0x44 + 4 * i + b] = b == 3 ? slots[i] : uint8_t(0);
  }
  e[0x87] = sid_low;  // the last byte moves with its entry
  return e;
}

void TestQuickMatchResults() {
  // ids of the entries Quick Match keeps; each must come through whole.
  const auto kept = [](const std::vector<std::vector<uint8_t>>& in, uint64_t invited_to) {
    std::vector<uint8_t> all;
    for (const auto& e : in) all.insert(all.end(), e.begin(), e.end());
    const std::vector<uint8_t> out =
        doa4::rpo::QuickMatchResults(all, [&](uint64_t sid) { return sid == invited_to; });
    std::vector<int> ids;
    CHECK(out.size() % 0x88 == 0);
    for (size_t at = 0; at + 0x88 <= out.size(); at += 0x88) {
      ids.push_back(out[at + 7]);
      const bool whole = std::any_of(in.begin(), in.end(), [&](const std::vector<uint8_t>& e) {
        return std::equal(e.begin(), e.end(), out.begin() + ptrdiff_t(at));
      });
      CHECK(whole);
    }
    return ids;
  };
  using Ids = std::vector<int>;
  constexpr uint64_t kNone = 0, kTo1 = 0x8000000000000001ull;
  const auto full = GameResult(1, 0, 0, 6), priv = GameResult(1, 0, 3, 3), free2 = GameResult(2, 1, 0, 5),
             full3 = GameResult(3, 0, 0, 2), free4 = GameResult(4, 5, 1, 1);
  // A full lobby with the better ping is left out, the free ones keep the game's order.
  CHECK(kept({full, free2, full3, free4}, kNone) == (Ids{2, 4}));
  CHECK(kept({free4, full, free2}, kNone) == (Ids{4, 2}));
  CHECK(kept({free2, free4}, kNone) == (Ids{2, 4}));
  // Only full ones: they stay, so the player still finds the lobby.
  CHECK(kept({full, full3}, kNone) == (Ids{1, 3}));
  CHECK(kept({full}, kNone) == (Ids{1}));
  CHECK(kept({}, kNone).empty());
  // Private slots free: for a player invited to that lobby only, and not when they are taken too.
  CHECK(kept({priv, free2}, kNone) == (Ids{2}));
  CHECK(kept({priv, free2}, kTo1) == (Ids{1, 2}));
  CHECK(kept({priv, full3}, kTo1) == (Ids{1}));
  CHECK(kept({priv, full3}, kNone) == (Ids{1, 3}));
  CHECK(kept({full, free2}, kTo1) == (Ids{2}));

  // Alpha-152 lobbies: offered only when no normal lobby can be entered, whatever their place in the ping order.
  const auto kept_alpha = [](const std::vector<std::vector<uint8_t>>& in, uint64_t invited_to,
                             std::initializer_list<uint8_t> alpha_lows) {
    std::vector<uint8_t> all;
    for (const auto& e : in) all.insert(all.end(), e.begin(), e.end());
    const std::vector<uint8_t> out = doa4::rpo::QuickMatchResults(
        all, [&](uint64_t sid) { return sid == invited_to; },
        [&](uint64_t sid) {
          for (uint8_t low : alpha_lows) {
            if ((sid & 0xFFu) == low) return true;
          }
          return false;
        });
    std::vector<int> ids;
    CHECK(out.size() % 0x88 == 0);
    for (size_t at = 0; at + 0x88 <= out.size(); at += 0x88) ids.push_back(out[at + 7]);
    return ids;
  };
  CHECK(kept_alpha({free2, free4}, kNone, {2}) == (Ids{4}));
  CHECK(kept_alpha({free2, free4}, kNone, {2, 4}) == (Ids{2, 4}));
  CHECK(kept_alpha({free2}, kNone, {2}) == (Ids{2}));
  CHECK(kept_alpha({priv, free2}, kTo1, {1, 2}) == (Ids{1, 2}));
  CHECK(kept_alpha({priv, free2}, kNone, {1, 2}) == (Ids{2}));
  CHECK(kept_alpha({priv, free4}, kTo1, {1}) == (Ids{4}));
  // A full normal lobby does not hide an open Alpha-152 one; with everything full the normal one stays in front.
  CHECK(kept_alpha({full, free2}, kNone, {2}) == (Ids{2}));
  CHECK(kept_alpha({full, full3}, kNone, {1}) == (Ids{3}));
  CHECK(kept_alpha({full, full3}, kNone, {1, 3}) == (Ids{1, 3}));
  CHECK(kept_alpha({full, full3}, kNone, {}) == (Ids{1, 3}));

  // DOA2U stage compatibility & required-room bucketing.
  const auto kept_doa2u = [](const std::vector<std::vector<uint8_t>>& in, uint64_t invited_to,
                             std::initializer_list<uint8_t> alpha_lows,
                             std::initializer_list<uint8_t> incompat_lows,
                             std::initializer_list<uint8_t> required_lows) {
    auto has_low = [](uint64_t sid, std::initializer_list<uint8_t> lows) {
      for (uint8_t low : lows) {
        if ((sid & 0xFFu) == low) return true;
      }
      return false;
    };
    std::vector<uint8_t> all;
    for (const auto& e : in) all.insert(all.end(), e.begin(), e.end());
    const std::vector<uint8_t> out = doa4::rpo::QuickMatchResults(
        all, [&](uint64_t sid) { return sid == invited_to; },
        [&](uint64_t sid) { return has_low(sid, alpha_lows); },
        [&](uint64_t sid) { return has_low(sid, incompat_lows); },
        [&](uint64_t sid) { return has_low(sid, required_lows); });
    std::vector<int> ids;
    CHECK(out.size() % 0x88 == 0);
    for (size_t at = 0; at + 0x88 <= out.size(); at += 0x88) ids.push_back(out[at + 7]);
    return ids;
  };
  CHECK(kQuickMatchNoticePageAddr == 0x82E6FD40u);
  // Incompatible room is hard-excluded even when it is the ONLY room.
  CHECK(kept_doa2u({free2}, kNone, {}, {2}, {}).empty());
  CHECK(kept_doa2u({full, full3}, kNone, {}, {1, 3}, {}).empty());
  CHECK(kept_doa2u({free2, free4}, kNone, {}, {2}, {}) == (Ids{4}));
  // Compatible required room sits in the special-rule bucket alongside Alpha-152.
  CHECK(kept_doa2u({free2, free4}, kNone, {}, {}, {2}) == (Ids{4}));
  CHECK(kept_doa2u({free2, free4}, kNone, {4}, {}, {2}) == (Ids{2, 4}));
  CHECK(kept_doa2u({full, free2}, kNone, {}, {}, {2}) == (Ids{2}));
  CHECK(kept_doa2u({full, full3}, kNone, {}, {}, {1}) == (Ids{3}));
  CHECK(kept_doa2u({full, full3}, kNone, {}, {}, {1, 3}) == (Ids{1, 3}));
  // Incompatible overrides required / alpha.
  CHECK(kept_doa2u({free2, free4}, kNone, {2}, {2}, {2, 4}) == (Ids{4}));

  // Crossplay lobbies bucket with special-rule lobbies so Quick Match prefers normal PC rollback rooms first.
  {
    std::vector<uint8_t> all;
    for (const auto& e : {free2, free4}) all.insert(all.end(), e.begin(), e.end());
    const std::vector<uint8_t> out = doa4::rpo::QuickMatchResults(
        all, [&](uint64_t) { return false; }, {}, {}, {}, [&](uint64_t sid) { return (sid & 0xFFu) == 2u; });
    CHECK(out.size() == 0x88 && out[7] == 4);
  }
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
  TestPreJoinProbeLoneDirectAnswerWaits();
  TestPreJoinProbeTimeoutAndWrap();
  TestFormatPingRefusalMessage();
  TestCreateLobbyMaxPingMenuState();
  TestUtf16BeEncoderAndRefusalDialog();
  TestQuickMatchResults();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
