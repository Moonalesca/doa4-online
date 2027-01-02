// Host test for DOA ONLINE post-match ready-up & back-out (src/retail/rpo_ready.{h,cpp}).
#include "../../src/retail/rpo_ready.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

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

using namespace doa4::rpo::ready;

constexpr uint64_t kLeader = 0x0009000000000001ull;
constexpr uint64_t kP2 = 0x0009000000000002ull;
constexpr uint64_t kP3 = 0x0009000000000003ull;

TickInput MakeInput(uint64_t now_ms, uint64_t local_xuid, int role, uint8_t qgen = 1,
                    uint8_t room_mode = 0) {
  TickInput in;
  in.now_ms = now_ms;
  in.room_mode = room_mode;
  in.queue_gen = qgen;
  in.local_xuid = local_xuid;
  in.role = role;
  in.required_count = 2;
  in.leaving = false;
  in.queue = {{kLeader, "Leader"}, {kP2, "Challenger"}};
  return in;
}

void TestCodecRoundTrip() {
  const Packet w{Kind::kWait, 0x0009000000123456ull, 7, 14};
  const auto bytes = Encode(w);
  CHECK(bytes.size() == kPacketSize);
  CHECK(bytes[0] == 0xFF && bytes[1] == 0xB2);
  CHECK(bytes[2] == kVersion);
  CHECK(bytes[3] == static_cast<uint8_t>(Kind::kWait));
  CHECK(bytes[12] == 7);
  CHECK(bytes[13] == 14);
  CHECK(IsPacket(bytes));
  const auto dec = Decode(bytes);
  CHECK(dec.has_value());
  CHECK(dec->kind == Kind::kWait);
  CHECK(dec->sender_xuid == 0x0009000000123456ull);
  CHECK(dec->queue_gen == 7);
  CHECK(dec->secs_left == 14);

  const Packet r{Kind::kReady, kP2, 255, 0};
  const auto rbytes = Encode(r);
  const auto rdec = Decode(rbytes);
  CHECK(rdec.has_value());
  CHECK(rdec->kind == Kind::kReady);
  CHECK(rdec->sender_xuid == kP2);
  CHECK(rdec->queue_gen == 255);
  CHECK(rdec->secs_left == 0);
}

void TestCodecRejectsMalformed() {
  std::vector<uint8_t> empty;
  CHECK(!IsPacket(empty));
  CHECK(!Decode(empty).has_value());

  std::array<uint8_t, 1> one{0xFF};
  CHECK(!IsPacket(one));
  CHECK(!Decode(one).has_value());

  auto good = Encode(Packet{Kind::kWait, kP2, 1, 10});
  std::vector<uint8_t> short13(good.begin(), good.begin() + 13);
  CHECK(IsPacket(short13));
  CHECK(!Decode(short13).has_value());

  std::vector<uint8_t> long15(good.begin(), good.end());
  long15.push_back(0);
  CHECK(IsPacket(long15));
  CHECK(!Decode(long15).has_value());

  auto bad_magic = good;
  bad_magic[1] = 0xB1;
  CHECK(!IsPacket(bad_magic));
  CHECK(!Decode(bad_magic).has_value());

  auto bad_ver = good;
  bad_ver[2] = 2;
  CHECK(!Decode(bad_ver).has_value());

  auto bad_kind0 = good;
  bad_kind0[3] = 0;
  CHECK(!Decode(bad_kind0).has_value());

  auto bad_kind3 = good;
  bad_kind3[3] = 3;
  CHECK(!Decode(bad_kind3).has_value());
}

void TestChallengerFlowA() {
  State s;
  auto in = MakeInput(1000, kP2, 0);
  auto out = s.Tick(in);
  CHECK(out.send_to_leader.has_value());
  CHECK(out.send_to_leader->kind == Kind::kWait);
  CHECK(out.send_to_leader->sender_xuid == kP2);
  CHECK(out.send_to_leader->queue_gen == 1);
  CHECK(out.send_to_leader->secs_left == 20);
  CHECK(out.leader_xuid == kLeader);
  CHECK(!out.trigger_back_out);
  CHECK(out.notify_challenger_turn);
  CHECK(out.hud.mode == HudMode::kChallengerWait);
  CHECK(out.hud.secs_left == 20);

  // Within heartbeat interval: no duplicate send, and no duplicate turn notification.
  in.now_ms = 1100;
  out = s.Tick(in);
  CHECK(!out.send_to_leader.has_value());
  CHECK(!out.notify_challenger_turn);
  CHECK(out.hud.mode == HudMode::kChallengerWait);

  // At +250 ms: heartbeat re-sent.
  in.now_ms = 1250;
  out = s.Tick(in);
  CHECK(out.send_to_leader.has_value());
  CHECK(out.send_to_leader->kind == Kind::kWait);

  // Press A -> immediately ready and sends READY.
  in.now_ms = 2000;
  in.press_a = true;
  out = s.Tick(in);
  CHECK(out.send_to_leader.has_value());
  CHECK(out.send_to_leader->kind == Kind::kReady);
  CHECK(!out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kChallengerReady);

  // Well past 20s timeout (stepping per frame): stays ready, does NOT auto-back out.
  in.press_a = false;
  for (uint64_t t = 2500; t <= 30000; t += 500) {
    in.now_ms = t;
    out = s.Tick(in);
    CHECK(!out.trigger_back_out);
  }
  CHECK(out.hud.mode == HudMode::kChallengerReady);
}

void TestChallengerFlowB() {
  State s;
  auto in = MakeInput(1000, kP2, 0);
  s.Tick(in);

  in.now_ms = 1500;
  in.press_b = true;
  auto out = s.Tick(in);
  CHECK(out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kBackingOut);

  // Subsequent ticks while backing out don't spam trigger_back_out.
  in.now_ms = 1600;
  in.press_b = false;
  in.leaving = true;
  out = s.Tick(in);
  CHECK(!out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kBackingOut);
}

void TestChallengerCanBackOutAfterReady() {
  State s;
  auto in = MakeInput(1000, kP2, 0);
  s.Tick(in);

  in.now_ms = 1200;
  in.press_a = true;
  auto out = s.Tick(in);
  CHECK(out.hud.mode == HudMode::kChallengerReady);

  in.now_ms = 1400;
  in.press_a = false;
  in.press_b = true;
  out = s.Tick(in);
  CHECK(out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kBackingOut);
  // Must retract READY with a WAIT packet so the leader re-gates until Type 8 sub-31 removes us.
  CHECK(out.send_to_leader.has_value());
  if (out.send_to_leader.has_value()) {
    CHECK(out.send_to_leader->kind == Kind::kWait);
    CHECK(out.send_to_leader->secs_left == 0);
  }
}

void TestChallengerTimeoutAutoLeaves() {
  State s;
  auto in = MakeInput(1000, kP2, 0);
  s.Tick(in);

  for (uint64_t t = 1500; t < 1000 + kTimeoutMs; t += 500) {
    in.now_ms = t;
    auto mid = s.Tick(in);
    CHECK(!mid.trigger_back_out);
  }
  in.now_ms = 1000 + kTimeoutMs - 1;
  auto out = s.Tick(in);
  CHECK(!out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kChallengerWait);
  CHECK(out.hud.secs_left == 1);

  in.now_ms = 1000 + kTimeoutMs;
  out = s.Tick(in);
  CHECK(out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kBackingOut);
}

void TestQueueGenChangeResetsChallenger() {
  State s;
  auto in = MakeInput(1000, kP2, 0, /*qgen=*/1);
  s.Tick(in);

  in.now_ms = 5000;
  in.press_a = true;
  auto out = s.Tick(in);
  CHECK(out.hud.mode == HudMode::kChallengerReady);

  // Queue generation bumps (e.g. someone left/joined, new matchup).
  in.now_ms = 6000;
  in.press_a = false;
  in.queue_gen = 2;
  out = s.Tick(in);
  CHECK(out.hud.mode == HudMode::kChallengerWait);
  CHECK(out.hud.secs_left == 20);
  CHECK(out.notify_challenger_turn);
  CHECK(out.send_to_leader.has_value());
  CHECK(out.send_to_leader->kind == Kind::kWait);
  CHECK(out.send_to_leader->queue_gen == 2);
}

void TestLeaderGatesOnWaitAndReleasesOnReady() {
  State s;
  s.OnPacket(Packet{Kind::kWait, kP2, 1, 13}, 1000);

  auto in = MakeInput(1100, kLeader, 1, /*qgen=*/1);
  auto out = s.Tick(in);
  CHECK(out.gate_leader_continue);
  CHECK(!out.fire_leader_continue);
  CHECK(out.hud.mode == HudMode::kNone);  // leader hasn't pressed A yet

  // Leader presses A -> held, waiting banner appears.
  s.NoteLeaderWantsContinue();
  in.now_ms = 1200;
  out = s.Tick(in);
  CHECK(out.gate_leader_continue);
  CHECK(!out.fire_leader_continue);
  CHECK(out.hud.mode == HudMode::kLeaderWait);
  CHECK(out.hud.peer_name == "Challenger");
  CHECK(out.hud.secs_left == 13);

  // Peer sends READY -> gate lifts and fires leader continue!
  s.OnPacket(Packet{Kind::kReady, kP2, 1, 0}, 1300);
  in.now_ms = 1350;
  out = s.Tick(in);
  CHECK(!out.gate_leader_continue);
  CHECK(out.fire_leader_continue);
  CHECK(out.hud.mode == HudMode::kNone);
}

void TestLeaderDoesNotGateOnSilentPeer() {
  State s;
  auto in = MakeInput(1000, kLeader, 1, /*qgen=*/1);
  auto out = s.Tick(in);
  CHECK(!out.gate_leader_continue);
  CHECK(!out.fire_leader_continue);
  CHECK(out.hud.mode == HudMode::kNone);
}

void TestLeaderIgnoresStaleQueueGen() {
  State s;
  // Stale READY from queue_gen 1 must NOT satisfy WAIT on queue_gen 2.
  s.OnPacket(Packet{Kind::kReady, kP2, 1, 0}, 1000);
  s.OnPacket(Packet{Kind::kWait, kP2, 2, 12}, 1100);

  auto in = MakeInput(1200, kLeader, 1, /*qgen=*/2);
  auto out = s.Tick(in);
  CHECK(out.gate_leader_continue);

  // Stale WAIT from queue_gen 1 must NOT gate queue_gen 3.
  in.queue_gen = 3;
  in.now_ms = 1300;
  out = s.Tick(in);
  CHECK(!out.gate_leader_continue);

  // Expired WAIT (> kPeerStaleMs) stops gating.
  s.OnPacket(Packet{Kind::kWait, kP2, 3, 10}, 1400);
  in.now_ms = 1400 + kPeerStaleMs + 1;
  out = s.Tick(in);
  CHECK(!out.gate_leader_continue);
}

void TestSkippedInSurvivalAndTournament() {
  State s;
  for (uint8_t mode : {uint8_t(1), uint8_t(2)}) {
    auto in = MakeInput(1000, kP2, 0, 1, mode);
    in.press_b = true;
    auto out = s.Tick(in);
    CHECK(!out.send_to_leader.has_value());
    CHECK(!out.trigger_back_out);
    CHECK(!out.gate_leader_continue);
    CHECK(out.hud.mode == HudMode::kNone);
  }
}

void TestPublishedHudExpiresAfterStaleMs() {
  PublishHud(HudState{HudMode::kChallengerWait, "", 12}, 5000);
  auto h = PublishedHud(5000 + kHudStaleMs);
  CHECK(h.mode == HudMode::kChallengerWait);
  CHECK(h.secs_left == 12);

  h = PublishedHud(5000 + kHudStaleMs + 1);
  CHECK(h.mode == HudMode::kNone);
}

void TestSpectatorInSlot2NotGatedInSingles() {
  State s;
  auto in = MakeInput(1000, kP3, -1, 1, 0);
  in.queue = {{kLeader, "Leader"}, {kP2, "Challenger"}, {kP3, "Waiting"}};
  in.required_count = 2;
  auto out = s.Tick(in);
  CHECK(!out.send_to_leader.has_value());
  CHECK(!out.trigger_back_out);
  CHECK(out.hud.mode == HudMode::kNone);
}

void TestLeaderDoesNotFireOnQueueGenChange() {
  State s;
  s.OnPacket(Packet{Kind::kWait, kP2, 1, 12}, 1000);
  auto in = MakeInput(1100, kLeader, 1, /*qgen=*/1);
  s.Tick(in);
  s.NoteLeaderWantsContinue();

  // Queue generation bumps (e.g. P2 dropped and P3 moved into slot 1) before P3 has sent kWait.
  in.now_ms = 1200;
  in.queue_gen = 2;
  in.queue = {{kLeader, "Leader"}, {kP3, "NewChallenger"}};
  auto out = s.Tick(in);
  CHECK(!out.fire_leader_continue);
  CHECK(out.hud.mode == HudMode::kNone);
}

void TestFourPlayerTagSlot3Participates() {
  constexpr uint64_t kP4 = 0x0009000000000004ull;
  State s;
  auto in = MakeInput(1000, kP4, 0, 1, /*room_mode=*/4);
  in.required_count = 4;
  in.queue = {{kLeader, "P1"}, {kP2, "P2"}, {kP3, "P3"}, {kP4, "P4"}};
  auto out = s.Tick(in);
  CHECK(out.hud.mode == HudMode::kChallengerWait);
  CHECK(out.notify_challenger_turn);
  CHECK(out.send_to_leader.has_value());
  CHECK(out.send_to_leader->sender_xuid == kP4);
}

void TestChallengerTurnNotificationAndChimeWav() {
  CHECK(kTimeoutMs == 20000u);

  // Leader never triggers challenger turn notification.
  {
    State s;
    auto in = MakeInput(1000, kLeader, 1, 1);
    auto out = s.Tick(in);
    CHECK(!out.notify_challenger_turn);
  }

  // Spectator in slot 2 does NOT trigger until promoted into slot 1 on queue_gen bump.
  {
    State s;
    auto in = MakeInput(1000, kP3, -1, 1);
    in.queue = {{kLeader, "Leader"}, {kP2, "P2"}, {kP3, "P3"}};
    auto out = s.Tick(in);
    CHECK(!out.notify_challenger_turn);

    in.now_ms = 1200;
    in.queue_gen = 2;
    in.role = 0;
    in.queue = {{kLeader, "Leader"}, {kP3, "P3"}};
    out = s.Tick(in);
    CHECK(out.notify_challenger_turn);
    CHECK(out.hud.mode == HudMode::kChallengerWait);
    CHECK(out.hud.secs_left == 20);

    // Subsequent frame does NOT re-trigger.
    in.now_ms = 1300;
    out = s.Tick(in);
    CHECK(!out.notify_challenger_turn);
  }

  // Challenger already pressing A on frame 1 skips turn notification.
  {
    State s;
    auto in = MakeInput(1000, kP2, 0, 1);
    in.press_a = true;
    auto out = s.Tick(in);
    CHECK(!out.notify_challenger_turn);
    CHECK(out.hud.mode == HudMode::kChallengerReady);
  }

  // Thread-safe one-shot latch.
  (void)TakeChallengerTurnNotification();
  CHECK(!TakeChallengerTurnNotification());
  NoteChallengerTurn();
  CHECK(TakeChallengerTurnNotification());
  CHECK(!TakeChallengerTurnNotification());

  // Synthesized WAV chime has valid RIFF/WAVE PCM header and non-zero energy in both notes.
  const std::vector<uint8_t> wav = BuildTurnChimeWav();
  CHECK(wav.size() > 44u);
  CHECK(wav[0] == 'R' && wav[1] == 'I' && wav[2] == 'F' && wav[3] == 'F');
  CHECK(wav[8] == 'W' && wav[9] == 'A' && wav[10] == 'V' && wav[11] == 'E');
  CHECK(wav[36] == 'd' && wav[37] == 'a' && wav[38] == 't' && wav[39] == 'a');
  const uint32_t data_bytes = static_cast<uint32_t>(wav[40]) | (static_cast<uint32_t>(wav[41]) << 8) |
                              (static_cast<uint32_t>(wav[42]) << 16) | (static_cast<uint32_t>(wav[43]) << 24);
  CHECK(data_bytes == wav.size() - 44u);
  const size_t n_samples = data_bytes / 2u;
  int32_t peak_note1 = 0;
  int32_t peak_note2 = 0;
  for (size_t i = 0; i < n_samples; ++i) {
    const uint16_t raw = static_cast<uint16_t>(wav[44u + i * 2u]) |
                         (static_cast<uint16_t>(wav[45u + i * 2u]) << 8);
    const int32_t s16 = static_cast<int16_t>(raw);
    const int32_t mag = s16 < 0 ? -s16 : s16;
    if (i < n_samples / 2u) {
      if (mag > peak_note1) peak_note1 = mag;
    } else {
      if (mag > peak_note2) peak_note2 = mag;
    }
  }
  CHECK(peak_note1 > 3000 && peak_note1 < 30000);
  CHECK(peak_note2 > 3000 && peak_note2 < 30000);

  // Volume scaling: 0% is pure silence, 50% is ~half peak of 100%, 200% is ~double without clipping,
  // and out-of-range inputs clamp cleanly to [kTurnChimeVolumeMin, kTurnChimeVolumeMax].
  auto peak_of = [](const std::vector<uint8_t>& buf) -> int32_t {
    int32_t peak = 0;
    const size_t n = (buf.size() - 44u) / 2u;
    for (size_t i = 0; i < n; ++i) {
      const uint16_t raw = static_cast<uint16_t>(buf[44u + i * 2u]) |
                           (static_cast<uint16_t>(buf[45u + i * 2u]) << 8);
      const int32_t s16 = static_cast<int16_t>(raw);
      const int32_t mag = s16 < 0 ? -s16 : s16;
      if (mag > peak) peak = mag;
    }
    return peak;
  };
  const int32_t peak_100 = peak_of(wav);
  const int32_t peak_0 = peak_of(BuildTurnChimeWav(0));
  const int32_t peak_neg = peak_of(BuildTurnChimeWav(-50));
  const int32_t peak_50 = peak_of(BuildTurnChimeWav(50));
  const int32_t peak_200 = peak_of(BuildTurnChimeWav(200));
  const int32_t peak_over = peak_of(BuildTurnChimeWav(999));
  CHECK(peak_0 == 0);
  CHECK(peak_neg == 0);
  CHECK(peak_50 > 0 && peak_50 < peak_100);
  CHECK(std::abs(peak_50 * 2 - peak_100) <= 4);
  CHECK(peak_200 > peak_100 && peak_200 < 32767);
  CHECK(std::abs(peak_200 - peak_100 * 2) <= 4);
  CHECK(peak_over == peak_200);
}

void TestShouldNotifyChallengerTurn() {
  CHECK(ShouldNotifyChallengerTurn(true, HudMode::kChallengerWait, true, true));
  // Disabled setting suppresses notification even when all other conditions hold.
  CHECK(!ShouldNotifyChallengerTurn(true, HudMode::kChallengerWait, true, false));
  // Missing latch, missing window, or non-wait HUD mode suppresses notification.
  CHECK(!ShouldNotifyChallengerTurn(false, HudMode::kChallengerWait, true, true));
  CHECK(!ShouldNotifyChallengerTurn(true, HudMode::kChallengerWait, false, true));
  for (HudMode m : {HudMode::kNone, HudMode::kChallengerReady, HudMode::kBackingOut, HudMode::kLeaderWait}) {
    CHECK(!ShouldNotifyChallengerTurn(true, m, true, true));
  }
  // Consuming the latch while disabled clears it so re-enabling later does not fire a stale ping.
  (void)TakeChallengerTurnNotification();
  NoteChallengerTurn();
  CHECK(!ShouldNotifyChallengerTurn(TakeChallengerTurnNotification(), HudMode::kChallengerWait, true, false));
  CHECK(!ShouldNotifyChallengerTurn(TakeChallengerTurnNotification(), HudMode::kChallengerWait, true, true));
}

}  // namespace

int main() {
  TestCodecRoundTrip();
  TestCodecRejectsMalformed();
  TestChallengerFlowA();
  TestChallengerFlowB();
  TestChallengerCanBackOutAfterReady();
  TestChallengerTimeoutAutoLeaves();
  TestQueueGenChangeResetsChallenger();
  TestLeaderGatesOnWaitAndReleasesOnReady();
  TestLeaderDoesNotGateOnSilentPeer();
  TestLeaderIgnoresStaleQueueGen();
  TestSkippedInSurvivalAndTournament();
  TestPublishedHudExpiresAfterStaleMs();
  TestSpectatorInSlot2NotGatedInSingles();
  TestLeaderDoesNotFireOnQueueGenChange();
  TestFourPlayerTagSlot3Participates();
  TestChallengerTurnNotificationAndChimeWav();
  TestShouldNotifyChallengerTurn();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
