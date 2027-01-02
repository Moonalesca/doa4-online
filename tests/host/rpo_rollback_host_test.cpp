// Host test for pure DOA ONLINE lobby rollback state machine (src/retail/rpo_rollback.h/.cpp).
// Standard C++20 only (no SDK, no Windows). Prints "PASSED: N checks, 0 failures".
#include "../../src/retail/rpo_rollback.h"
#include "../../src/rollback/rb_sfx.h"

#include <algorithm>
#include <array>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

using namespace doa4::rpo::rb_core;

int g_checks = 0;
uint32_t g_armed = 0, g_unprotected = 0, g_hangs = 0, g_answered = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check(static_cast<bool>(x), #x, __LINE__)

InputBytes MakeInput(uint32_t buttons, uint8_t tag = 0) {
  InputBytes b{};
  b[0] = uint8_t(buttons >> 24);
  b[1] = uint8_t(buttons >> 16);
  b[2] = uint8_t(buttons >> 8);
  b[3] = uint8_t(buttons);
  b[4] = tag;
  return b;
}

void TestSyncMatchAndCutKeys() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xAA01, 3, 2, xuids, 0, 2, 8);
  CHECK(eng.Active());
  CHECK(eng.Epoch() >= 1);
  const uint32_t ep1 = eng.Epoch();

  const int64_t k10 = MakeCutKey(ep1, 10);
  const int64_t k11 = MakeCutKey(ep1, 11);
  CHECK(k10 > 0);
  CHECK(k11 == k10 + 1);

  // Stalled / non-advancing cut-key dedup (Review Focus #1).
  CHECK(eng.ShouldSaveCut(k10));
  eng.NoteCutSaved(k10);
  CHECK(!eng.ShouldSaveCut(k10));
  CHECK(eng.ShouldSaveCut(k11));
  eng.NoteCutSaved(k11);
  CHECK(!eng.ShouldSaveCut(k11));

  // Match change increments epoch and resets cut dedup.
  eng.SyncMatch(0xAA02, 3, 2, xuids, 0, 2, 8);
  CHECK(eng.Epoch() == ep1 + 1);
  CHECK(MakeCutKey(eng.Epoch(), 10) > k11);
  CHECK(eng.ShouldSaveCut(MakeCutKey(eng.Epoch(), 10)));

  // state == 0 deactivates.
  eng.SyncMatch(0, 0, 2, xuids, 0, 2, 8);
  CHECK(!eng.Active());
}

void TestPredictionHitAndMispredictionRollback() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xBB01, 3, 2, xuids, 0, 1, 8);

  const InputBytes neutral{};
  const InputBytes p0_a = MakeInput(0x00001000, 1);
  const InputBytes p1_a = MakeInput(0x00002000, 2);
  const InputBytes p1_b = MakeInput(0x00004000, 3);

  // Seed ticks 1..10 with real inputs from both peers.
  for (uint32_t t = 1; t <= 10; ++t) {
    eng.RecordLocalInput(t, p0_a);
    eng.OnRemoteInput(0xBB01, 0x2002, t, p1_a);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    CHECK(!pred);
    CHECK(out[0] == p0_a);
    CHECK(out[1] == p1_a);
  }
  CHECK(eng.ConfirmedTick() == 10);
  CHECK(!eng.HasUnconfirmed(10));
  CHECK(!eng.CheckRollback(10).has_value());

  // Tick 11..13: local recorded, remote missing -> predict p1_a (last confirmed).
  for (uint32_t t = 11; t <= 13; ++t) {
    eng.RecordLocalInput(t, p0_a);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(pred);
    CHECK(out[0] == p0_a);
    CHECK(out[1] == p1_a);
  }
  CHECK(eng.ConfirmedTick() == 10);
  CHECK(eng.HasUnconfirmed(13));

  // Remote tick 11 arrives matching prediction -> hit, no rollback, confirmed advances to 11.
  eng.OnRemoteInput(0xBB01, 0x2002, 11, p1_a);
  CHECK(eng.ConfirmedTick() == 11);
  CHECK(!eng.CheckRollback(13).has_value());
  CHECK(eng.Summary().pred_hits == 1);
  CHECK(eng.Summary().pred_misses == 0);

  // Remote tick 12 arrives with p1_b != p1_a -> misprediction!
  eng.OnRemoteInput(0xBB01, 0x2002, 12, p1_b);
  CHECK(eng.Summary().pred_misses == 1);
  const auto plan = eng.CheckRollback(13);
  CHECK(plan.has_value());
  CHECK(plan->load_cut_tick == 11);
  CHECK(plan->first_resim_tick == 12);
  CHECK(plan->target_tick == 13);
  CHECK(plan->depth == 2);

  // Commit rollback -> enters re-sim; cut dedup resets to load_cut_tick (11).
  eng.BeginResim(*plan);
  CHECK(eng.ResimActive());
  CHECK(eng.ResimNextTick() == 12);
  CHECK(eng.ResimTargetTick() == 13);
  CHECK(eng.ResimFirstFrame());
  CHECK(!eng.ShouldSaveCut(MakeCutKey(eng.Epoch(), 11)));
  CHECK(eng.ShouldSaveCut(MakeCutKey(eng.Epoch(), 12)));

  // Re-sim tick 12 uses real p1_b; tick 13 re-predicts p1_b (new last confirmed!).
  {
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(12, true, out, &pred) == StepDecision::kAdvanceReal);
    CHECK(!pred);
    CHECK(out[0] == p0_a);
    CHECK(out[1] == p1_b);
    eng.CompleteResimTick();
    CHECK(eng.ResimActive());
    CHECK(eng.ResimNextTick() == 13);
  }
  {
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(13, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(pred);
    CHECK(out[0] == p0_a);
    CHECK(out[1] == p1_b);  // updated last confirmed!
    eng.CompleteResimTick();
    CHECK(!eng.ResimActive());
  }
  CHECK(eng.Summary().rollbacks == 1);
  CHECK(eng.Summary().max_depth == 2);
  CHECK(eng.Summary().resim_frames == 2);

  // Remote tick 13 arrives matching updated prediction p1_b -> zero second rollback!
  eng.OnRemoteInput(0xBB01, 0x2002, 13, p1_b);
  CHECK(!eng.CheckRollback(13).has_value());
  CHECK(eng.ConfirmedTick() == 13);
  CHECK(!eng.HasUnconfirmed(13));
  (void)neutral;
}

// A packet 128 ticks late shares its slot with a newer input: the newer one stays (rollback review B5).
void TestLateInputKeepsNewerSlot() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xCC05, 3, 2, xuids, 0, 1, 4);
  for (uint32_t t = 1; t <= 140; ++t) {
    eng.RecordLocalInput(t, MakeInput(t));
    if (t <= 138) eng.OnRemoteInput(0xCC05, 0x2002, t, MakeInput(t));
  }
  eng.OnRemoteInput(0xCC05, 0x2002, 140, MakeInput(0x140));  // 139 is still missing
  CHECK(eng.ConfirmedTick() == 138);
  eng.OnRemoteInput(0xCC05, 0x2002, 12, MakeInput(0xBAD));  // 140 - 128: the slot of 140
  eng.OnRemoteInput(0xCC05, 0x2002, 139, MakeInput(0x139));
  CHECK(eng.ConfirmedTick() == 140);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = true;
  CHECK(eng.PrepareTickInputs(140, true, out, &pred) == StepDecision::kAdvanceReal);
  CHECK(!pred && out[1] == MakeInput(0x140));
}

void TestWindowCapAndResendHistory128() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xCC01, 3, 2, xuids, 0, 1, 4);  // window = 4

  // Record 60 local inputs (> 32 guest ring slots) and confirm up to 50.
  for (uint32_t t = 1; t <= 60; ++t) {
    eng.RecordLocalInput(t, MakeInput(t, uint8_t(t & 0xFF)));
    if (t <= 50) eng.OnRemoteInput(0xCC01, 0x2002, t, MakeInput(0));
  }
  CHECK(eng.ConfirmedTick() == 50);
  CHECK(eng.LocalSentMaxTick() == 60);

  // Review Focus #2: GetLocalInput serves ticks older than 32 slots back (e.g. tick 10 while at tick 60).
  InputBytes got{};
  CHECK(eng.GetLocalInput(10, &got));
  CHECK(got == MakeInput(10, 10));
  CHECK(eng.GetLocalInput(60, &got));
  CHECK(got == MakeInput(60, 60));

  // Ticks 51..54 allowed within window=4; tick 55 blocked -> kWaitWindow + window_stalls (earlier ticks predicted).
  for (uint32_t t = 51; t <= 54; ++t) {
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[0] == MakeInput(t, uint8_t(t & 0xFF)));  // local always injected from 128-tick ring!
  }
  {
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(55, true, out, &pred) == StepDecision::kWaitWindow);
    CHECK(eng.Summary().window_stalls == 1);
  }
}

void TestFourPlayerTagConfirmedTick() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x10, 0x20, 0x30, 0x40};
  eng.SyncMatch(0xDD01, 3, 4, xuids, 1, 2, 8);  // delay=2 -> tick 1 pre-confirmed neutral (match_InitPeerMask)
  CHECK(eng.ConfirmedTick() == 1);

  // Tick 2: first real wire frame for delay=2.
  eng.RecordLocalInput(2, MakeInput(0x20));
  eng.OnRemoteInput(0xDD01, 0x10, 2, MakeInput(0x10));
  eng.OnRemoteInput(0xDD01, 0x30, 2, MakeInput(0x30));
  CHECK(eng.ConfirmedTick() == 1);  // 0x40 still missing for tick 2!

  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  CHECK(eng.PrepareTickInputs(2, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(pred);
  CHECK(out[0] == MakeInput(0x10));
  CHECK(out[1] == MakeInput(0x20));
  CHECK(out[2] == MakeInput(0x30));
  CHECK(out[3] == InputBytes{});  // neutral prediction for 0x40

  // Now 0x40 arrives with non-zero -> misprediction on tick 2, confirmed advances to 2.
  eng.OnRemoteInput(0xDD01, 0x40, 2, MakeInput(0x40));
  CHECK(eng.ConfirmedTick() == 2);
  const auto plan = eng.CheckRollback(2);
  CHECK(plan.has_value());
  CHECK(plan->load_cut_tick == 1);
  CHECK(plan->first_resim_tick == 2);
  CHECK(plan->depth == 1);
}

void TestFramePaceAndRbCapWire() {
  float ema = 0.0f;
  // No remote frame yet -> 0 (no pacing).
  CHECK(ComputeFramePaceUs(10, 0, 2, 60, &ema) == 0);

  // Perfectly synced at 44 ms RTT (L = 1.32f): local=100, remote_max=101 (delay=2 -> est_remote=99, diff=1.0, raw_ahead=-0.32).
  // Deadband holds exact 16667 us (60.000 Hz) — NEVER 15500 us (~64.5 Hz) which caused runaway drift!
  ema = -0.32f;
  int us = ComputeFramePaceUs(100, 101, 2, 44, &ema);
  CHECK(us == 16667);

  // Synced worst-case equal phase (+0.49f): still inside deadband (-0.75, +0.60) -> exact 16667 us (no mutual braking).
  ema = 0.49f;
  us = ComputeFramePaceUs(100, 101, 2, 17, &ema);  // raw_ahead = 100 - 99 - 0.51 = 0.49
  CHECK(us == 16667);

  // Mildly behind peer (-0.75f < ema <= -0.45f, e.g. 1-frame round-transition hitch at 120 ms RTT):
  // gentle catch-up (16367..16617 us, ~60.2-61.1 Hz, never below 60 FPS).
  ema = -0.60f;
  us = ComputeFramePaceUs(100, 100, 3, 120, &ema);  // raw_ahead = 100 - 97 - 3.60 = -0.60
  CHECK(us >= 16367 && us <= 16617);

  // Genuinely behind peer (<= -0.75f): 16000 us catch-up (~62.5 Hz).
  ema = -1.5f;
  us = ComputeFramePaceUs(98, 100, 2, 44, &ema);
  CHECK(us == 16000);

  // 1v1 synced upper deadband (+0.55f < +0.65f): still exact 16667 us (no mutual braking under quantization + jitter).
  ema = 0.55f;
  us = ComputeFramePaceUs(100, 100, 2, 48, &ema);  // raw_ahead = 100 - 98 - 1.44 = +0.56
  CHECK(us == 16667);

  // 1v1 ahead by ~0.7..1.0 frame (079.log M2/M6/M8 ran at +0.68..+0.88 while opponent ran at -0.68..-1.32):
  // gentle micro-brake (16697..16792 us, >= 59.55 Hz) so an ahead peer still converges even against a 60 Hz-locked
  // opponent; multi-peer Tag still holds exact 16667 us up to +2.50f.
  ema = 0.68f;
  us = ComputeFramePaceUs(100, 100, 2, 44, &ema);  // raw_ahead = 100 - 98 - 1.32 = +0.68
  CHECK(us >= 16697 && us <= 16792);
  ema = 1.00f;
  us = ComputeFramePaceUs(100, 100, 2, 33, &ema);  // raw_ahead = 100 - 98 - 1.0 = +1.00
  CHECK(us >= 16697 && us <= 16792);
  ema = 1.68f;
  us = ComputeFramePaceUs(100, 99, 2, 44, &ema);
  CHECK(us >= 16697 && us <= 16792);
  {
    const std::array<PeerPaceSample, 2> tag_peers = {{{99u, 44u}, {99u, 44u}}};
    float tag_ema = 1.68f;
    CHECK(ComputeFramePaceUs(100u, tag_peers, 2u, &tag_ema) == 16667);
  }

  // +3.0 frames ahead (ema >= 2.50): gentle braking above micro-brake band, capped at +500 us (17167 us, >= 58.25 Hz).
  ema = 3.0f;
  us = ComputeFramePaceUs(100, 98, 2, 33, &ema);  // raw_ahead = 100 - 96 - 1.0 = 3.0
  CHECK(us > 16792 && us < 17167);

  // +4.0 frames ahead: brakes harder than +3.0f, still <= 17167 us.
  ema = 4.0f;
  const int us2 = ComputeFramePaceUs(100, 97, 2, 33, &ema);  // raw_ahead = 4.0
  CHECK(us2 > us && us2 <= 17167);

  // Large opponent hitch (+6.0f ahead): capped at 17167 us (16667 + 500, never 55 FPS).
  ema = 6.0f;
  us = ComputeFramePaceUs(106, 99, 2, 33, &ema);
  CHECK(us == 17167);

  // Unknown RTT (e.g. 3s probe window after relay<->direct switch): hold exact 16667 us without corrupting EMA.
  ema = -0.25f;
  us = ComputeFramePaceUs(105, 100, 2, std::nullopt, &ema);
  CHECK(us == 16667);
  CHECK(ema == -0.25f);

  // 0xFFB3 RB_CAP wire format: strictly < 21 bytes (8 bytes) and byte +2 == 0x52 ('R' > 26).
  const auto pkt = PackRbCap(8);
  CHECK(pkt.size() == kRbCapBytes);
  CHECK(pkt.size() < 21);
  CHECK(pkt[0] == 0xFFu && pkt[1] == 0xB3u && pkt[2] == 0x52u);
  CHECK(IsRbCapPacket(pkt));
  const auto parsed = ParseRbCap(pkt);
  CHECK(parsed.has_value());
  CHECK(*parsed == 8);

  // Invalid / truncated / wrong magic refused.
  std::array<uint8_t, 8> bad = pkt;
  bad[1] = 0xB2u;
  CHECK(!IsRbCapPacket(bad));
  CHECK(!ParseRbCap(bad).has_value());
  CHECK(!ParseRbCap(std::span<const uint8_t>(pkt.data(), 4)).has_value());
}

void TestPhaseLockedPaceDeadline() {
  int64_t deadline = 0;
  // First call anchors deadline to now_us with zero sleep.
  CHECK(AdvancePaceDeadlineUs(1000000, 16667, &deadline) == 0);
  CHECK(deadline == 1000000);

  // Normal frame finishing 6667 us early sleeps 6667 us to land on exact 60 Hz phase (+16667).
  CHECK(AdvancePaceDeadlineUs(1010000, 16667, &deadline) == 6667);
  CHECK(deadline == 1016667);

  // Rollback resim burst runs 7333 us past deadline (now = 1040667 vs next = 1033334):
  // sleeps 0 on this frame AND preserves 60 Hz phase so the following fast frame sleeps to 1050001!
  CHECK(AdvancePaceDeadlineUs(1040667, 16667, &deadline) == 0);
  CHECK(deadline == 1033334);
  CHECK(AdvancePaceDeadlineUs(1044000, 16667, &deadline) == 6001);
  CHECK(deadline == 1050001);

  // Long stall (200 ms late): catch-up is clamped to at most 1 frame (16667 us) so we never burst multiple frames.
  CHECK(AdvancePaceDeadlineUs(1250001, 16667, &deadline) == 0);
  CHECK(deadline == 1250001 - 16667);

  // When braking (target_us > 16667): still preserves up to 1 frame (16667 us) of catch-up so single-frame resim
  // hiccups recover instead of permanently losing ticks during gentle braking.
  deadline = 2000000;
  CHECK(AdvancePaceDeadlineUs(2050000, 17167, &deadline) == 0);
  CHECK(deadline == 2050000 - 16667);
  // Small overrun while braking (5 ms late) keeps exact phase and recovers on the next fast frame.
  deadline = 3000000;
  CHECK(AdvancePaceDeadlineUs(3022167, 17167, &deadline) == 0);
  CHECK(deadline == 3017167);
  CHECK(AdvancePaceDeadlineUs(3025000, 17167, &deadline) == 9334);
  CHECK(deadline == 3034334);

  // target_us <= 0 resets deadline so next round re-anchors cleanly.
  CHECK(AdvancePaceDeadlineUs(2060000, 0, &deadline) == 0);
  CHECK(deadline == 0);
}

void TestProactiveResendGapVsStallAndCooldown() {
  // Cooldown is always >= 60 ms and >= 1.25 * RTT (never shorter than 1 full RTT!).
  CHECK(ProactiveResendCooldownUs(0) == 60000);
  CHECK(ProactiveResendCooldownUs(44) == 60000);
  CHECK(ProactiveResendCooldownUs(60) == 75000);
  CHECK(ProactiveResendCooldownUs(120) == 150000);

  // Gap age is aggressive (2 ticks); trailing-head stall age waits >= one_way + 4 ticks.
  const uint32_t gap_age = ProactiveResendMinAgeTicks(44, 2, /*is_gap=*/true);
  const uint32_t stall_age = ProactiveResendMinAgeTicks(44, 2, /*is_gap=*/false);
  CHECK(gap_age == 2u);
  CHECK(stall_age >= 6u);

  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA08u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 20; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 8; ++t) eng.OnRemoteInput(0xAA08u, 0x2222u, t, MakeInput(1));

  // Trailing head (max_remote_frame == 8, missing tick 9): NOT a gap -> suppressed until stall_min_age (6)!
  uint32_t p_idx = 99u, req_t = 0u;
  CHECK(!eng.NeedsProactiveResend(11u, 2u, 1000000, 60000, &p_idx, &req_t, 6u));
  CHECK(!eng.NeedsProactiveResend(14u, 2u, 1000000, 60000, &p_idx, &req_t, 6u));
  CHECK(eng.NeedsProactiveResend(15u, 2u, 1000000, 60000, &p_idx, &req_t, 6u));
  CHECK(p_idx == 1u && req_t == 9u);

  // Out-of-order gap (tick 10 arrives while tick 9 is still missing -> max_remote_frame == 10 > 9):
  // fires immediately at gap min_age = 2!
  RollbackEngine eng2;
  eng2.SyncMatch(0xAA09u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 20; ++t) eng2.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 8; ++t) eng2.OnRemoteInput(0xAA09u, 0x2222u, t, MakeInput(1));
  eng2.OnRemoteInput(0xAA09u, 0x2222u, 10u, MakeInput(1));  // out-of-order! tick 9 is a confirmed gap.
  CHECK(eng2.NeedsProactiveResend(11u, 2u, 1000000, 60000, &p_idx, &req_t, 6u));
  CHECK(p_idx == 1u && req_t == 9u);
}

void TestHasAllRemoteReal() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x10, 0x20, 0x30, 0x40};
  eng.SyncMatch(0xAA10u, 3u, 4u, xuids, 1u, /*delay=*/2u, /*window=*/8u);
  CHECK(!eng.HasAllRemoteReal(2u));
  eng.OnRemoteInput(0xAA10u, 0x10, 2u, MakeInput(1));
  eng.OnRemoteInput(0xAA10u, 0x30, 2u, MakeInput(2));
  CHECK(!eng.HasAllRemoteReal(2u));
  eng.OnRemoteInput(0xAA10u, 0x40, 2u, MakeInput(3));
  CHECK(eng.HasAllRemoteReal(2u));
  CHECK(!eng.HasAllRemoteReal(3u));
}

void TestDelay1InitialTickConfirmed() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA01u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
  CHECK(eng.ConfirmedTick() == 0u);
  CHECK(!eng.HasRealInput(0u, 1u));
  CHECK(!eng.HasRealInput(1u, 1u));

  // If local tick 1 (frame 0 + delay) is NOT recorded yet, confirmed tick stays at 0 even when tick 2+ arrive.
  eng.OnRemoteInput(0xAA01u, 0x2222u, 1u, MakeInput(0x10));
  eng.RecordLocalInput(2u, MakeInput(0x20));
  eng.OnRemoteInput(0xAA01u, 0x2222u, 2u, MakeInput(0x21));
  CHECK(eng.ConfirmedTick() == 0u);

  // Once tick 1 local input is absorbed (via OnLocalInputStored or ring mirror), confirmed jumps directly to 2!
  eng.RecordLocalInput(1u, MakeInput(0x11));
  CHECK(eng.HasRealInput(0u, 1u));
  CHECK(eng.ConfirmedTick() == 2u);
}

void TestGetRealInputPreservedAfterRollback() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA02u, 3u, 2u, xuids, 1u, /*delay=*/2u, /*window=*/8u);
  // Pre-send local inputs up to tick 12 (current tick 10 + delay 2), with distinct payloads.
  for (uint32_t t = 2; t <= 12; ++t) {
    eng.RecordLocalInput(t, MakeInput(static_cast<uint8_t>(0x40u + t)));
  }
  for (uint32_t t = 2; t <= 8; ++t) {
    eng.OnRemoteInput(0xAA02u, 0x1111u, t, MakeInput(0x01u));
  }
  // Predict ticks 9 and 10 (remote missing), then real remote 9 arrives with a different button -> depth-2 rollback!
  std::array<InputBytes, kMaxParticipants> inputs{};
  bool pred = false;
  CHECK(eng.PrepareTickInputs(9u, true, inputs, &pred) == StepDecision::kAdvancePredicted);
  CHECK(eng.PrepareTickInputs(10u, true, inputs, &pred) == StepDecision::kAdvancePredicted);
  eng.OnRemoteInput(0xAA02u, 0x1111u, 9u, MakeInput(0x99u));
  const auto plan = eng.CheckRollback(10u);
  CHECK(plan.has_value());
  CHECK(plan->load_cut_tick == 8u);
  CHECK(plan->depth == 2u);
  eng.BeginResim(*plan);

  // After LoadRpoCut(8) + BeginResim, local real inputs 9..12 (beyond load_cut_tick + delay) AND remote real input 9
  // must all remain retrievable via GetRealInput so the guest ring can be restored before any lockstep wait.
  InputBytes got{};
  for (uint32_t t = 9; t <= 12; ++t) {
    CHECK(eng.GetRealInput(1u, t, &got));
    CHECK(got == MakeInput(static_cast<uint8_t>(0x40u + t)));
  }
  CHECK(eng.GetRealInput(0u, 9u, &got));
  CHECK(got == MakeInput(0x99u));
  CHECK(!eng.GetRealInput(0u, 10u, &got));
}

void TestResimConfirmedCutPruning() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA03u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 12; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 8; ++t) eng.OnRemoteInput(0xAA03u, 0x2222u, t, MakeInput(1));
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  CHECK(eng.PrepareTickInputs(9u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(eng.PrepareTickInputs(10u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(eng.PrepareTickInputs(11u, true, out, &pred) == StepDecision::kAdvancePredicted);
  // Real inputs arrive for 9 and 10 (10 is confirmed; 11 still unconfirmed). Mispred at 9 -> load cut 8, resim 9..11.
  eng.OnRemoteInput(0xAA03u, 0x2222u, 9u, MakeInput(0x55));
  eng.OnRemoteInput(0xAA03u, 0x2222u, 10u, MakeInput(0x56));
  CHECK(eng.ConfirmedTick() == 10u);
  const auto plan = eng.CheckRollback(11u);
  CHECK(plan.has_value());
  CHECK(plan->load_cut_tick == 8u);
  eng.BeginResim(*plan);
  // Done tick 9 < confirmed_tick (10): cannot ever be rolled back to again -> skip cut!
  CHECK(!eng.ShouldSaveResimCut(9u));
  // Done tick 10 == confirmed_tick (10): earliest future load_cut_tick -> MUST save cut!
  CHECK(eng.ShouldSaveResimCut(10u));
  eng.NoteCutSaved(MakeCutKey(eng.Epoch(), 10u));
  // Deduplicated once saved.
  CHECK(!eng.ShouldSaveResimCut(10u));
  // Done tick 11 > confirmed_tick (10): MUST save cut!
  CHECK(eng.ShouldSaveResimCut(11u));

  // Depth-2 rollback where first_resim_tick is the new confirmed tick (next tick still unconfirmed):
  // load_cut_tick is deduplicated by BeginResim's NoteCutSaved, while first_resim_tick MUST be saved on Path [A]!
  RollbackEngine eng2;
  eng2.SyncMatch(0xAA05u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 12; ++t) eng2.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 8; ++t) eng2.OnRemoteInput(0xAA05u, 0x2222u, t, MakeInput(1));
  CHECK(eng2.PrepareTickInputs(9u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(eng2.PrepareTickInputs(10u, true, out, &pred) == StepDecision::kAdvancePredicted);
  eng2.OnRemoteInput(0xAA05u, 0x2222u, 9u, MakeInput(0x77));
  CHECK(eng2.ConfirmedTick() == 9u);
  const auto plan2 = eng2.CheckRollback(10u);
  CHECK(plan2.has_value());
  CHECK(plan2->load_cut_tick == 8u);
  CHECK(plan2->depth == 2u);
  eng2.BeginResim(*plan2);
  // Before tick 9 finishes (resim_next == 9, done_tick == 8): deduplicated against load_cut_tick (8).
  CHECK(!eng2.ShouldSaveResimCut(8u));
  // After tick 9 finishes (resim_next == 10, done_tick == 9 == confirmed_tick): MUST save cut 9 so tick 10 can roll back to 9!
  eng2.CompleteResimTick();
  CHECK(eng2.ResimNextTick() == 10u);
  CHECK(eng2.ShouldSaveResimCut(eng2.ResimNextTick() - 1u));
}

void TestProactiveResendRequestAndCooldown() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA04u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 15; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 8; ++t) eng.OnRemoteInput(0xAA04u, 0x2222u, t, MakeInput(1));
  // Remote tick 9 is missing; confirmed == 8.
  uint32_t p_idx = 99u, req_t = 0u;
  // Too young (current 11 < 9 + 3 = 12): no resend yet.
  CHECK(!eng.NeedsProactiveResend(11u, 3u, 1000000, 50000, &p_idx, &req_t));
  // Reaches age 3 (current 12 >= 9 + 3): fires resend for participant 1, tick 9!
  CHECK(eng.NeedsProactiveResend(12u, 3u, 1000000, 50000, &p_idx, &req_t));
  CHECK(p_idx == 1u);
  CHECK(req_t == 9u);
  CHECK(eng.Summary().proactive_resends == 1u);
  // Within cooldown (20 ms < 50 ms): suppressed.
  CHECK(!eng.NeedsProactiveResend(13u, 3u, 1020000, 50000, &p_idx, &req_t));
  // After cooldown (60 ms >= 50 ms): fires again.
  CHECK(eng.NeedsProactiveResend(14u, 3u, 1060000, 50000, &p_idx, &req_t));
  CHECK(req_t == 9u);
  CHECK(eng.Summary().proactive_resends == 2u);
  // Once tick 9 arrives, confirmed advances to 9; tick 10 is now the earliest missing tick.
  eng.OnRemoteInput(0xAA04u, 0x2222u, 9u, MakeInput(1));
  CHECK(eng.NeedsProactiveResend(14u, 3u, 1065000, 50000, &p_idx, &req_t));
  CHECK(req_t == 10u);
}

void TestOutOfOrderPacketEnforcesWindowCap() {
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA06u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 30; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 10; ++t) eng.OnRemoteInput(0xAA06u, 0x2222u, t, MakeInput(1));
  CHECK(eng.ConfirmedTick() == 10u);

  // Tick 11 is dropped, while ticks 12..25 all arrive out-of-order!
  for (uint32_t t = 12; t <= 25; ++t) eng.OnRemoteInput(0xAA06u, 0x2222u, t, MakeInput(2));
  CHECK(eng.ConfirmedTick() == 10u);

  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  // Tick 11 is predicted (distance 1 <= 8).
  CHECK(eng.PrepareTickInputs(11u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(pred);
  CHECK(eng.HasPredictedBefore(12u));
  // Ticks 12..18 advance with real inputs (distance 2..8 <= 8).
  for (uint32_t t = 12; t <= 18; ++t) {
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    CHECK(!pred);
  }
  // Tick 19 has all_real == true, BUT tick 11 is still unconfirmed (19 - 10 = 9 > window 8):
  // MUST stall with kWaitWindow so rollback depth never exceeds 8 or evicts cut 10 from the 20-frame ring!
  CHECK(eng.PrepareTickInputs(19u, true, out, &pred) == StepDecision::kWaitWindow);
  CHECK(eng.Summary().window_stalls == 1u);

  // When tick 11 finally arrives (mispredicted), rollback depth is bounded to 8 (18 - 11 + 1 = 8), never 20 or 33!
  eng.OnRemoteInput(0xAA06u, 0x2222u, 11u, MakeInput(0x99));
  CHECK(eng.ConfirmedTick() == 25u);
  const auto plan = eng.CheckRollback(18u);
  CHECK(plan.has_value());
  CHECK(plan->load_cut_tick == 10u);
  CHECK(plan->depth == 8u);

  // Second check: if tick 11 matches prediction (hit), tick 19 immediately unblocks to kAdvanceReal.
  RollbackEngine eng2;
  eng2.SyncMatch(0xAA07u, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 2; t <= 30; ++t) eng2.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 2; t <= 10; ++t) eng2.OnRemoteInput(0xAA07u, 0x2222u, t, MakeInput(1));
  for (uint32_t t = 12; t <= 25; ++t) eng2.OnRemoteInput(0xAA07u, 0x2222u, t, MakeInput(1));
  CHECK(eng2.PrepareTickInputs(11u, true, out, &pred) == StepDecision::kAdvancePredicted);
  for (uint32_t t = 12; t <= 18; ++t) CHECK(eng2.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  CHECK(eng2.PrepareTickInputs(19u, true, out, &pred) == StepDecision::kWaitWindow);
  eng2.OnRemoteInput(0xAA07u, 0x2222u, 11u, MakeInput(1));  // matches prediction!
  CHECK(!eng2.CheckRollback(18u).has_value());
  CHECK(!eng2.HasPredictedBefore(19u));
  CHECK(eng2.PrepareTickInputs(19u, true, out, &pred) == StepDecision::kAdvanceReal);
}

void TestAnalogFloatJitterDoesNotMispredict() {
  // Identical pad_buttons (bytes 0..3) with jittering raw analog floats (bytes 4..27) must count as a
  // prediction hit and never trigger false rollbacks (e.g. resting stick drift or unpatched peer floats).
  InputBytes prev{};
  prev[0] = 0x04;  // left stick octant bit
  prev[3] = 0x10;  // button bit
  prev[4] = 0x3C; prev[5] = 0x23; prev[6] = 0xD7; prev[7] = 0x0A;  // ~0.01f

  InputBytes jitter = prev;
  jitter[4] = 0x3C; jitter[5] = 0x30; jitter[6] = 0x00; jitter[7] = 0x00;  // slightly different float
  jitter[27] = 0xFF;

  InputBytes diff_btn = prev;
  diff_btn[3] = 0x11;

  CHECK(InputsEqualForRollback(prev, jitter));
  CHECK(!InputsEqualForRollback(prev, diff_btn));

  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xEE01, 3, 2, xuids, 0, /*delay=*/1, /*window=*/8);
  eng.RecordLocalInput(1, MakeInput(0));
  eng.OnRemoteInput(0xEE01, 0x2002, 1, prev);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  CHECK(eng.PrepareTickInputs(1, true, out, &pred) == StepDecision::kAdvanceReal);

  // Predict tick 2 (uses `prev`), then receive `jitter` (same pad_buttons, different floats) -> HIT, no rollback!
  eng.RecordLocalInput(2, MakeInput(0));
  CHECK(eng.PrepareTickInputs(2, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(pred);
  eng.OnRemoteInput(0xEE01, 0x2002, 2, jitter);
  CHECK(!eng.CheckRollback(2).has_value());
  CHECK(eng.Summary().pred_hits == 1);
  CHECK(eng.Summary().pred_misses == 0);
  // Real wire bytes are still stored verbatim in history.
  InputBytes stored{};
  CHECK(eng.GetRealInput(1, 2, &stored));
  CHECK(stored == jitter);

  // Tick 3: receive `diff_btn` (buttons changed) -> MISS and rollback!
  eng.RecordLocalInput(3, MakeInput(0));
  CHECK(eng.PrepareTickInputs(3, true, out, &pred) == StepDecision::kAdvancePredicted);
  eng.OnRemoteInput(0xEE01, 0x2002, 3, diff_btn);
  CHECK(eng.CheckRollback(3).has_value());
  CHECK(eng.Summary().pred_hits == 1);
  CHECK(eng.Summary().pred_misses == 1);
}

void TestLiveSfxTickRollbackDedup() {
  // Mirrors rpo_rollback_runtime.cpp OnFrameHead + OnMatchStepPre + SfxJournal:
  // On a live pass where v.tick == current_tick (e.g. 10), OnMatchStepPre advances next_tick = 11.
  // Any grab/hold/hit SFX played during that tick MUST be tagged with LiveSfxTick(10) == 11 so that:
  //  1. PruneConfirmed(10) on the next frame does NOT delete tick 11's unconfirmed SFX.
  //  2. BeginResim(plan->first_resim_tick == 11) moves tick 11's SFX into prev_entries_,
  //     deduplicating it on a 1-frame rollback and cancelling it if it turns out to be a phantom.
  RollbackEngine eng;
  doa4::rb::sfx::SfxJournal sfx;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xFF01, 3, 2, xuids, 0, 1, 8);

  const InputBytes p0 = MakeInput(0x00001000, 1);
  const InputBytes p1_a = MakeInput(0x00002000, 2);
  const InputBytes p1_b = MakeInput(0x00004000, 3);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;

  // Confirm ticks 1..10.
  for (uint32_t t = 1; t <= 10; ++t) {
    eng.RecordLocalInput(t, p0);
    eng.OnRemoteInput(0xFF01, 0x2002, t, p1_a);
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    eng.NoteTickAdvanced(t);
  }
  CHECK(eng.ConfirmedTick() == 10);

  // Live pass at v.tick == 10: steps next_tick = 11 (predicted) and plays grab SFX 0x555 (handle 77).
  const uint32_t sfx_tick_11 = LiveSfxTick(10);
  eng.RecordLocalInput(11, p0);
  CHECK(eng.PrepareTickInputs(11, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(!sfx.TryDedup(sfx_tick_11, 0x555u).has_value());
  sfx.RecordPlayed(sfx_tick_11, 0x555u, 77);
  eng.NoteTickAdvanced(11);

  // Next live pass at v.tick == 11: PruneConfirmed(10) runs before tick 11 mispredicts!
  sfx.PruneConfirmed(static_cast<int32_t>(eng.ConfirmedTick()));
  CHECK(sfx.LiveCount() == 1);  // tick 11 is still unconfirmed; must NOT be pruned!

  // Remote tick 11 arrives with different buttons -> 1-frame rollback (load_cut=10, first_resim=11, target=11).
  eng.OnRemoteInput(0xFF01, 0x2002, 11, p1_b);
  const auto plan1 = eng.CheckRollback(11);
  CHECK(plan1.has_value());
  CHECK(plan1->load_cut_tick == 10);
  CHECK(plan1->first_resim_tick == 11);
  CHECK(plan1->target_tick == 11);
  eng.BeginResim(*plan1);
  sfx.BeginResim(plan1->first_resim_tick);

  // Re-sim tick 11 plays the same grab SFX 0x555 -> MUST deduplicate and return original handle 77!
  const std::optional<int32_t> deduped = sfx.TryDedup(plan1->first_resim_tick, 0x555u);
  CHECK(deduped.has_value() && *deduped == 77);
  eng.CompleteResimTick();
  CHECK(sfx.EndResim().empty());

  // Now test 2-frame rollback where first_resim_tick (12) plays a phantom hold SFX (0x666, handle 88)
  // and second tick (13) plays a surviving hit SFX (0x777, handle 89).
  const uint32_t sfx_tick_12 = LiveSfxTick(11);
  eng.RecordLocalInput(12, p0);
  CHECK(eng.PrepareTickInputs(12, true, out, &pred) == StepDecision::kAdvancePredicted);
  sfx.RecordPlayed(sfx_tick_12, 0x666u, 88);
  eng.NoteTickAdvanced(12);

  // Confirmed tick is now 11; pruning 11 must preserve tick 12's SFX.
  CHECK(eng.ConfirmedTick() == 11);
  sfx.PruneConfirmed(static_cast<int32_t>(eng.ConfirmedTick()));
  CHECK(sfx.LiveCount() == 1);

  const uint32_t sfx_tick_13 = LiveSfxTick(12);
  eng.RecordLocalInput(13, p0);
  CHECK(eng.PrepareTickInputs(13, true, out, &pred) == StepDecision::kAdvancePredicted);
  sfx.RecordPlayed(sfx_tick_13, 0x777u, 89);
  eng.NoteTickAdvanced(13);

  eng.OnRemoteInput(0xFF01, 0x2002, 12, p1_a);
  const auto plan2 = eng.CheckRollback(13);
  CHECK(plan2.has_value());
  CHECK(plan2->first_resim_tick == 12);
  CHECK(plan2->target_tick == 13);
  eng.BeginResim(*plan2);
  sfx.BeginResim(plan2->first_resim_tick);
  // Tick 12 no longer plays 0x666 (phantom); tick 13 still plays 0x777 (deduped -> handle 89).
  eng.CompleteResimTick();
  const std::optional<int32_t> deduped13 = sfx.TryDedup(eng.ResimNextTick(), 0x777u);
  CHECK(deduped13.has_value() && *deduped13 == 89);
  eng.CompleteResimTick();
  const std::vector<int32_t> cancelled = sfx.EndResim();
  CHECK(cancelled.size() == 1 && cancelled[0] == 88);
}

void TestPrepareTickInputsStallsWhenMispredictionPending() {
  // Regression for Match 1 max_depth=9 > window=8: when tick 11 was predicted, ticks 12..18 arrived out-of-order,
  // and tick 11 then arrives inside OnMatchStepPre's DrainCarrierInputsLocked with a MISPREDICTION,
  // AdvanceConfirmedTick() advances confirmed_tick_ to 18. PrepareTickInputs(19) MUST still return kWaitWindow
  // instead of advancing tick 19 before OnFrameHead runs CheckRollback(18), keeping depth <= window_!
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAA08u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;

  for (uint32_t t = 1; t <= 10; ++t) {
    eng.RecordLocalInput(t, MakeInput(0));
    eng.OnRemoteInput(0xAA08u, 0x2222u, t, MakeInput(1));
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  }
  CHECK(eng.ConfirmedTick() == 10u);

  // Record local 11..20 and out-of-order remote 12..19 (tick 11 missing).
  for (uint32_t t = 11; t <= 20; ++t) eng.RecordLocalInput(t, MakeInput(0));
  for (uint32_t t = 12; t <= 19; ++t) eng.OnRemoteInput(0xAA08u, 0x2222u, t, MakeInput(1));

  // Predict tick 11, then advance 12..18 (now 8 ticks past confirmed=10).
  CHECK(eng.PrepareTickInputs(11u, true, out, &pred) == StepDecision::kAdvancePredicted);
  for (uint32_t t = 12; t <= 18; ++t) {
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  }

  // Now tick 11 arrives mid-frame (OnMatchStepPre) with a DIFFERENT input (misprediction!):
  // confirmed_tick_ jumps to 19, yet earliest_mispred_tick_ is 11!
  eng.OnRemoteInput(0xAA08u, 0x2222u, 11u, MakeInput(99));
  CHECK(eng.ConfirmedTick() == 19u);

  // PrepareTickInputs(19) MUST stall (kWaitWindow) while misprediction at 11 is pending rollback!
  CHECK(eng.PrepareTickInputs(19u, true, out, &pred) == StepDecision::kWaitWindow);

  // Shallow pending misprediction (tick - earliest_mispred_tick_ < window_) must NOT cause an unnecessary frame stall:
  // predict tick 11, advance 12..14, then mispredict at 11 -> advancing tick 15 yields depth = 15 - 11 + 1 = 5 <= 8.
  {
    RollbackEngine shallow;
    shallow.SyncMatch(0xAA09u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 10; ++t) {
      shallow.RecordLocalInput(t, MakeInput(0));
      shallow.OnRemoteInput(0xAA09u, 0x2222u, t, MakeInput(1));
      CHECK(shallow.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    }
    for (uint32_t t = 11; t <= 16; ++t) shallow.RecordLocalInput(t, MakeInput(0));
    for (uint32_t t = 12; t <= 15; ++t) shallow.OnRemoteInput(0xAA09u, 0x2222u, t, MakeInput(1));
    CHECK(shallow.PrepareTickInputs(11u, true, out, &pred) == StepDecision::kAdvancePredicted);
    for (uint32_t t = 12; t <= 14; ++t) {
      CHECK(shallow.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    }
    shallow.OnRemoteInput(0xAA09u, 0x2222u, 11u, MakeInput(99));
    CHECK(shallow.PrepareTickInputs(15u, true, out, &pred) == StepDecision::kAdvanceReal);
    CHECK(shallow.Summary().window_stalls == 0u);
  }

  // CheckRollback(18) yields depth == 8 (<= window), NOT 9!
  const auto plan = eng.CheckRollback(18u);
  CHECK(plan.has_value());
  if (plan) {
    CHECK(plan->load_cut_tick == 10u);
    CHECK(plan->first_resim_tick == 11u);
    CHECK(plan->target_tick == 18u);
    CHECK(plan->depth == 8u);
  }
}

void TestLoadRefusedClearsStalePredictionsAcrossRoundBoundary() {
  // Regression for dead_or_alive_4_013.log: when rollback load is refused mid-round (e.g. kSitesDiffer),
  // remaining predicted ticks from that round used to keep `used_predicted = true`, so late-arriving remote
  // inputs during lockstep fallback re-armed `has_mispred_` at the old round's tick. When the next round
  // called ClearRoundFallback(), CheckRollback() immediately asked for a ~1000-frame rollback to the
  // previous round ("driver not ready"), knocking the next round into lockstep too.
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xAB10u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;

  const InputBytes p0 = MakeInput(0x0001u);
  const InputBytes p1_old = MakeInput(0x0010u);
  const InputBytes p1_new = MakeInput(0x0020u);

  for (uint32_t t = 1; t <= 10; ++t) {
    eng.RecordLocalInput(t, p0);
    eng.OnRemoteInput(0xAB10u, 0x2222u, t, p1_old);
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  }

  // Predict ticks 11..14 (4 frames ahead).
  for (uint32_t t = 11; t <= 14; ++t) {
    eng.RecordLocalInput(t, p0);
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(pred);
  }

  // Tick 11 arrives with misprediction -> rollback refused (e.g. kSitesDiffer).
  eng.OnRemoteInput(0xAB10u, 0x2222u, 11u, p1_new);
  CHECK(eng.CheckRollback(14u).has_value());
  CHECK(eng.NoteLoadRefused(0, true) == LoadRefusal::kRetry);
  CHECK(eng.NoteLoadRefused(kLoadRetryLimitUs, true) == LoadRefusal::kGaveUp);
  CHECK(eng.RoundFallback());
  CHECK(!eng.HasPendingMisprediction());
  CHECK(!eng.CheckRollback(14u).has_value());

  // Remaining ticks 12..14 arrive during lockstep fallback with different inputs -> MUST NOT re-arm misprediction!
  for (uint32_t t = 12; t <= 14; ++t) {
    eng.OnRemoteInput(0xAB10u, 0x2222u, t, p1_new);
  }
  CHECK(!eng.HasPendingMisprediction());

  // Run lockstep through the rest of the round (ticks 15..99).
  for (uint32_t t = 15; t <= 99; ++t) {
    eng.RecordLocalInput(t, p0);
    eng.OnRemoteInput(0xAB10u, 0x2222u, t, p1_new);
    CHECK(eng.PrepareTickInputs(t, /*allow_predict=*/false, out, &pred) == StepDecision::kAdvanceReal);
  }

  // Next round starts at tick 100: ClearRoundFallback() re-enables rollback cleanly with zero stale plan!
  eng.ClearRoundFallback();
  CHECK(!eng.RoundFallback());
  CHECK(!eng.HasPendingMisprediction());
  CHECK(!eng.CheckRollback(100u).has_value());

  // Verify normal rollback works again in the new round.
  eng.RecordLocalInput(100u, p0);
  eng.OnRemoteInput(0xAB10u, 0x2222u, 100u, p1_new);
  CHECK(eng.PrepareTickInputs(100u, true, out, &pred) == StepDecision::kAdvanceReal);
  eng.RecordLocalInput(101u, p0);
  eng.RecordLocalInput(102u, p0);
  CHECK(eng.PrepareTickInputs(101u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(eng.PrepareTickInputs(102u, true, out, &pred) == StepDecision::kAdvancePredicted);
  eng.OnRemoteInput(0xAB10u, 0x2222u, 101u, p1_old);
  const auto plan = eng.CheckRollback(102u);
  CHECK(plan.has_value());
  if (plan) {
    CHECK(plan->load_cut_tick == 100u);
    CHECK(plan->first_resim_tick == 101u);
    CHECK(plan->depth == 2u);
  }
}

// Brings `eng` to the state after a rolled-back knockout. Ticks 97..100 are predicted and tick 100 shows a knockout;
// the peer's real tick 97 (a guard) undoes it, and 97..100 are simulated again with 98..100 still predicted. The fight
// state byte then goes "knockout" -> "round", which OnFrameHead reads as a new round and calls ClearRoundFallback().
void RunToUndoneKnockout(RollbackEngine& eng, uint64_t match_id, const InputBytes& idle, const InputBytes& guard) {
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  for (uint32_t t = 1; t <= 102; ++t) eng.RecordLocalInput(t, idle);
  for (uint32_t t = 1; t <= 96; ++t) eng.OnRemoteInput(match_id, 0x2222u, t, idle);
  for (uint32_t t = 1; t <= 96; ++t) CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  for (uint32_t t = 97; t <= 100; ++t) {
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
  }
  eng.OnRemoteInput(match_id, 0x2222u, 97u, guard);
  const auto plan = eng.CheckRollback(100u);
  CHECK(plan.has_value() && plan->load_cut_tick == 96u && plan->depth == 4u);
  if (!plan) return;
  eng.BeginResim(*plan);
  for (uint32_t guard_steps = 0; eng.ResimActive() && guard_steps < 16u; ++guard_steps) {
    (void)eng.PrepareTickInputs(eng.ResimNextTick(), true, out, &pred);
    eng.CompleteResimTick();
  }
  CHECK(!eng.ResimActive());
  CHECK(!eng.RoundFallback());
}

void TestUndoneKnockoutKeepsPredictedMarkers() {
  // The re-simulated ticks 98..100 used predictions. If the "new round" call forgets that, a real input that differs
  // from its prediction plans no rollback and the two copies stay apart for the rest of the match.
  const InputBytes idle = MakeInput(0), guard = MakeInput(0x0004u), other = MakeInput(0x0008u);
  RollbackEngine eng;
  RunToUndoneKnockout(eng, 0xAB20u, idle, guard);

  eng.ClearRoundFallback();

  eng.OnRemoteInput(0xAB20u, 0x2222u, 98u, guard);  // as predicted
  CHECK(!eng.HasPendingMisprediction());
  eng.OnRemoteInput(0xAB20u, 0x2222u, 99u, other);  // not as predicted
  const auto plan = eng.CheckRollback(100u);
  CHECK(plan.has_value());
  if (plan) {
    CHECK(plan->load_cut_tick == 98u);
    CHECK(plan->first_resim_tick == 99u);
    CHECK(plan->depth == 2u);
  }
}

void TestUndoneKnockoutKeepsPendingMisprediction() {
  // The same, with the differing input already in before the "new round" call (it arrived inside the last match step).
  const InputBytes idle = MakeInput(0), guard = MakeInput(0x0004u), other = MakeInput(0x0008u);
  RollbackEngine eng;
  RunToUndoneKnockout(eng, 0xAB21u, idle, guard);
  eng.OnRemoteInput(0xAB21u, 0x2222u, 98u, other);
  CHECK(eng.HasPendingMisprediction());

  eng.ClearRoundFallback();

  CHECK(eng.HasPendingMisprediction());
  const auto plan = eng.CheckRollback(100u);
  CHECK(plan.has_value() && plan->load_cut_tick == 97u && plan->depth == 3u);
}

// Ticks 1..10 real, 11..14 predicted, and the peer's real tick `wrong_tick` differs from its prediction. Local inputs are
// sent through tick 20.
void RunToMisprediction(RollbackEngine& eng, uint64_t match_id, uint32_t wrong_tick, const InputBytes& old_input,
                        const InputBytes& new_input) {
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  for (uint32_t t = 1; t <= 20; ++t) eng.RecordLocalInput(t, MakeInput(0x0001u));
  for (uint32_t t = 1; t <= 10; ++t) {
    eng.OnRemoteInput(match_id, 0x2222u, t, old_input);
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
  }
  for (uint32_t t = 11; t <= 14; ++t) {
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
  }
  eng.OnRemoteInput(match_id, 0x2222u, wrong_tick, new_input);
  CHECK(eng.CheckRollback(14u).has_value());
}

void TestRefusedLoadHoldsTheTickUntilItLoads() {
  // The state after a refused load is the wrong one. Stepping it with real inputs (the old "lockstep this round") keeps
  // the error for the rest of the match, so the tick is held and the same load is asked again.
  const InputBytes old_input = MakeInput(0x0010u), new_input = MakeInput(0x0020u);
  RollbackEngine eng;
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  RunToMisprediction(eng, 0xAC01u, 12u, old_input, new_input);
  CHECK(!eng.LoadHeld());

  constexpr int64_t kFrame = 16667;
  const int64_t t0 = 7'000'000;  // a clock that does not start at 0
  CHECK(eng.NoteLoadRefused(t0, true) == LoadRefusal::kRetry);
  CHECK(eng.LoadHeld());
  CHECK(!eng.RoundFallback());
  // No step, whether tick 15's inputs are in or not, and whether prediction is allowed or not.
  CHECK(eng.PrepareTickInputs(15u, true, out, &pred) == StepDecision::kWaitWindow);
  CHECK(eng.PrepareTickInputs(15u, false, out, &pred) == StepDecision::kWaitWindow);
  for (uint32_t t = 13; t <= 15; ++t) eng.OnRemoteInput(0xAC01u, 0x2222u, t, new_input);
  CHECK(eng.PrepareTickInputs(15u, true, out, &pred) == StepDecision::kWaitWindow);
  CHECK(eng.PrepareTickInputs(15u, false, out, &pred) == StepDecision::kWaitWindow);
  CHECK(eng.Summary().window_stalls == 0u);  // not a stall for a late peer

  // The next head asks for the same rollback. Tick 11 arrives during the hold and was wrong too: the plan reaches back.
  auto plan = eng.CheckRollback(14u);
  CHECK(plan.has_value() && plan->load_cut_tick == 11u && plan->depth == 3u);
  CHECK(eng.NoteLoadRefused(t0 + kFrame, true) == LoadRefusal::kRetry);
  eng.OnRemoteInput(0xAC01u, 0x2222u, 11u, new_input);
  plan = eng.CheckRollback(14u);
  CHECK(plan.has_value() && plan->load_cut_tick == 10u && plan->first_resim_tick == 11u && plan->depth == 4u);
  CHECK(eng.LoadHeld());
  CHECK(eng.PrepareTickInputs(15u, true, out, &pred) == StepDecision::kWaitWindow);
  // Every input to tick 15 is in, but ticks 11..14 ran on wrong ones: nothing past tick 10 may be published as final.
  CHECK(eng.ConfirmedTick() == 15u && eng.SettledTick() == 10u);
  CHECK(eng.Summary().load_refused == 1u);  // one refused rollback, however many tries it takes
  if (!plan) return;

  // The third try loads: the hold ends, and 11..14 run again on the real inputs.
  eng.BeginResim(*plan);
  CHECK(!eng.LoadHeld());
  for (uint32_t t = 11; t <= 14; ++t) {
    CHECK(eng.ResimActive() && eng.ResimNextTick() == t);
    CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvanceReal);
    CHECK(out[1] == new_input);
    eng.CompleteResimTick();
  }
  CHECK(!eng.ResimActive());
  CHECK(!eng.HasPendingMisprediction());
  CHECK(eng.SettledTick() == 15u);
  CHECK(eng.PrepareTickInputs(15u, true, out, &pred) == StepDecision::kAdvanceReal);

  // A refusal much later is a new one with its own time limit.
  CHECK(eng.PrepareTickInputs(16u, true, out, &pred) == StepDecision::kAdvancePredicted);
  eng.OnRemoteInput(0xAC01u, 0x2222u, 16u, old_input);
  CHECK(eng.CheckRollback(16u).has_value());
  CHECK(eng.NoteLoadRefused(t0 + 60'000'000, true) == LoadRefusal::kRetry);
  CHECK(eng.LoadHeld());
  CHECK(eng.Summary().load_refused == 2u);
}

void TestRefusedLoadGivesUpAtTheLimit() {
  // A load that never succeeds must not freeze the match: at the limit the round goes on in lockstep, as before.
  const InputBytes old_input = MakeInput(0x0010u), new_input = MakeInput(0x0020u);
  RollbackEngine eng;
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  RunToMisprediction(eng, 0xAC02u, 11u, old_input, new_input);
  const int64_t t0 = 7'000'000;
  CHECK(eng.NoteLoadRefused(t0, true) == LoadRefusal::kRetry);
  CHECK(eng.NoteLoadRefused(t0 + kLoadRetryLimitUs - 1, true) == LoadRefusal::kRetry);
  CHECK(eng.LoadHeld() && !eng.RoundFallback());
  CHECK(eng.CheckRollback(14u).has_value());
  CHECK(eng.SettledTick() == 10u);
  CHECK(eng.NoteLoadRefused(t0 + kLoadRetryLimitUs, true) == LoadRefusal::kGaveUp);
  CHECK(eng.SettledTick() == eng.ConfirmedTick());
  CHECK(!eng.LoadHeld() && eng.RoundFallback());
  CHECK(!eng.HasPendingMisprediction());
  CHECK(!eng.CheckRollback(14u).has_value());
  CHECK(eng.Summary().load_refused == 1u);
  // The match steps again on real inputs, and only on those.
  CHECK(eng.PrepareTickInputs(15u, false, out, &pred) == StepDecision::kWaitLockstep);
  for (uint32_t t = 12; t <= 15; ++t) eng.OnRemoteInput(0xAC02u, 0x2222u, t, new_input);
  CHECK(!eng.HasPendingMisprediction());
  CHECK(eng.PrepareTickInputs(15u, false, out, &pred) == StepDecision::kAdvanceReal);
}

void TestRefusedLoadLimitIsNotExtended() {
  // An earlier wrong tick found during the hold deepens the plan; the time limit still runs from the first refusal.
  const InputBytes old_input = MakeInput(0x0010u), new_input = MakeInput(0x0020u);
  RollbackEngine eng;
  RunToMisprediction(eng, 0xAC06u, 12u, old_input, new_input);
  const int64_t t0 = 7'000'000;
  CHECK(eng.NoteLoadRefused(t0, true) == LoadRefusal::kRetry);
  eng.OnRemoteInput(0xAC06u, 0x2222u, 11u, new_input);
  CHECK(eng.NoteLoadRefused(t0 + kLoadRetryLimitUs - 1, true) == LoadRefusal::kRetry);
  CHECK(eng.NoteLoadRefused(t0 + kLoadRetryLimitUs, true) == LoadRefusal::kGaveUp);
}

void TestLostCutGivesUpAtOnce() {
  // Holding everyone for a load that can never work only adds a freeze.
  const InputBytes old_input = MakeInput(0x0010u), new_input = MakeInput(0x0020u);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  {  // Lost at the first refusal.
    RollbackEngine eng;
    RunToMisprediction(eng, 0xAC07u, 11u, old_input, new_input);
    CHECK(eng.NoteLoadRefused(7'000'000, false) == LoadRefusal::kGaveUp);
    CHECK(!eng.LoadHeld() && eng.RoundFallback() && !eng.HasPendingMisprediction());
    CHECK(eng.Summary().load_refused == 1u);
    CHECK(eng.PrepareTickInputs(15u, false, out, &pred) == StepDecision::kWaitLockstep);
  }
  {  // Lost during the hold.
    RollbackEngine eng;
    RunToMisprediction(eng, 0xAC08u, 11u, old_input, new_input);
    CHECK(eng.NoteLoadRefused(7'000'000, true) == LoadRefusal::kRetry);
    CHECK(eng.NoteLoadRefused(7'016'667, false) == LoadRefusal::kGaveUp);
    CHECK(!eng.LoadHeld() && eng.RoundFallback());
    CHECK(eng.Summary().load_refused == 1u);
  }
}

void TestRefusedLoadHoldEndsWithTheMatch() {
  const InputBytes old_input = MakeInput(0x0010u), new_input = MakeInput(0x0020u);
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  {  // The match ends during the hold.
    RollbackEngine eng;
    RunToMisprediction(eng, 0xAC03u, 11u, old_input, new_input);
    CHECK(eng.NoteLoadRefused(1000, true) == LoadRefusal::kRetry);
    CHECK(eng.LoadHeld());
    eng.SyncMatch(0u, 0u, 0u, xuids, 0u, 1u, 8u);
    CHECK(!eng.Active() && !eng.LoadHeld());
  }
  {  // The next match (a new id with no gap) starts free, and its first refusal has the whole limit.
    RollbackEngine eng;
    RunToMisprediction(eng, 0xAC04u, 11u, old_input, new_input);
    CHECK(eng.NoteLoadRefused(1000, true) == LoadRefusal::kRetry);
    RunToMisprediction(eng, 0xAC05u, 11u, old_input, new_input);
    CHECK(!eng.LoadHeld());
    CHECK(eng.NoteLoadRefused(1000 + kLoadRetryLimitUs, true) == LoadRefusal::kRetry);
  }
}

// DOA4_RPO_SIM_REFUSE_LOADS=every,tries: which load attempts are refused.
void TestLoadRefuserPicksAttempts() {
  using Act = LoadRefuser::Act;
  {  // Off: nothing, and a rollback seen while off is not counted.
    LoadRefuser r;
    for (int i = 0; i < 5; ++i) CHECK(r.Next(0u, 3u, false) == Act::kNone);
    CHECK(r.Next(2u, 1u, false) == Act::kNone);
    CHECK(r.Next(2u, 1u, false) == Act::kRefuse);
  }
  {  // Every 3rd rollback, 2 attempts: the third attempt of that rollback goes through.
    LoadRefuser r;
    for (int round = 0; round < 2; ++round) {
      CHECK(r.Next(3u, 2u, false) == Act::kNone);
      CHECK(r.Next(3u, 2u, false) == Act::kNone);
      CHECK(r.Next(3u, 2u, false) == Act::kRefuse);
      CHECK(r.Next(3u, 2u, true) == Act::kRefuse);
      CHECK(r.Next(3u, 2u, true) == Act::kNone);
    }
  }
  {  // A real refusal's retry is no new rollback, and is not refused by the switch.
    LoadRefuser r;
    CHECK(r.Next(2u, 1u, false) == Act::kNone);
    CHECK(r.Next(2u, 1u, true) == Act::kNone);
    CHECK(r.Next(2u, 1u, false) == Act::kRefuse);
  }
  {  // Refusals left from a rollback that was given up do not reach the next one.
    LoadRefuser r;
    CHECK(r.Next(2u, 9u, false) == Act::kNone);
    CHECK(r.Next(2u, 9u, false) == Act::kRefuse);
    CHECK(r.Next(2u, 9u, false) == Act::kNone);
    CHECK(r.Next(2u, 9u, true) == Act::kNone);
  }
  {  // tries 0: the cut is lost instead, once.
    LoadRefuser r;
    CHECK(r.Next(2u, 0u, false) == Act::kNone);
    CHECK(r.Next(2u, 0u, false) == Act::kLoseCut);
    CHECK(r.Next(2u, 0u, true) == Act::kNone);
  }
}

void TestZeroDelayRollbackAndPacing() {
  RollbackEngine eng;
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  eng.SyncMatch(0xEE01, 3, 2, xuids, 0, 0, 7);
  CHECK(eng.Active());
  CHECK(eng.Delay() == 0u);
  CHECK(eng.ConfirmedTick() == 0u);

  const InputBytes p0_a = MakeInput(0x00001000, 1);
  const InputBytes p1_a = MakeInput(0x00002000, 2);
  const InputBytes p1_b = MakeInput(0x00004000, 3);

  // Tick 1: local recorded for same tick (send_tick = next_tick + 0 = 1), remote arrives -> kAdvanceReal.
  eng.RecordLocalInput(1u, p0_a);
  eng.OnRemoteInput(0xEE01, 0x2002, 1u, p1_a);
  std::array<InputBytes, kMaxParticipants> out{};
  bool pred = false;
  CHECK(eng.PrepareTickInputs(1u, true, out, &pred) == StepDecision::kAdvanceReal);
  CHECK(!pred);
  CHECK(out[0] == p0_a);
  CHECK(out[1] == p1_a);
  CHECK(eng.ConfirmedTick() == 1u);

  // Tick 2: local input recorded immediately for tick 2; remote still in flight -> predicted p1_a, local is real p0_a.
  eng.RecordLocalInput(2u, p0_a);
  CHECK(eng.PrepareTickInputs(2u, true, out, &pred) == StepDecision::kAdvancePredicted);
  CHECK(pred);
  CHECK(out[0] == p0_a);
  CHECK(out[1] == p1_a);

  // Remote tick 2 arrives with p1_b != p1_a -> 1-frame rollback cleanly planned.
  eng.OnRemoteInput(0xEE01, 0x2002, 2u, p1_b);
  const auto plan = eng.CheckRollback(2u);
  CHECK(plan.has_value());
  if (plan) {
    CHECK(plan->load_cut_tick == 1u);
    CHECK(plan->first_resim_tick == 2u);
    CHECK(plan->depth == 1u);
  }

  // Time-sync pacer at delay == 0: remote sends tick+1, so at local_tick=100, RTT=20 ms (~0.60f one-way),
  // synced remote max frame is ~100 -> raw_ahead = 100 - (100 - 0) - 0.6 = -0.6 (inside deadband -> 16667 us).
  float ema = 0.0f;
  CHECK(ComputeFramePaceUs(100u, 100u, 0u, 20u, &ema) == 16667);
}

void TestLocalSendSpan() {
  // lead == delay: exactly the one tick every build sent, and nothing when it went out before a rollback
  SendSpan s = LocalSendSpan(/*next_tick=*/50, /*match_delay=*/1, /*lead=*/1, /*sent_max=*/50);
  CHECK(!s.Empty() && s.first == 51 && s.last == 51);
  CHECK(LocalSendSpan(50, 1, 1, 51).Empty());
  CHECK(LocalSendSpan(50, 1, 1, 53).Empty());
  // the first step of a match: ticks before next_tick + delay are not this step's
  s = LocalSendSpan(1, 2, 2, 0);
  CHECK(!s.Empty() && s.first == 3 && s.last == 3);
  // the lead goes up: every tick in between, without a hole
  s = LocalSendSpan(50, 1, 3, 50);
  CHECK(!s.Empty() && s.first == 51 && s.last == 53);
  // it stays up: one tick a step
  s = LocalSendSpan(51, 1, 3, 53);
  CHECK(!s.Empty() && s.first == 54 && s.last == 54);
  // it goes down: nothing until the ticks sent ahead are used up, then the next one follows on
  CHECK(LocalSendSpan(52, 1, 1, 54).Empty());
  CHECK(LocalSendSpan(53, 1, 1, 54).Empty());
  s = LocalSendSpan(54, 1, 1, 54);
  CHECK(!s.Empty() && s.first == 55 && s.last == 55);
  // a lead below the delay is not a thing: the delay counts
  s = LocalSendSpan(50, 3, 1, 52);
  CHECK(!s.Empty() && s.first == 53 && s.last == 53);
}

void TestSentInputsAreKept() {
  SentInputs sent;
  const InputBytes a = MakeInput(0x1000, 1), b = MakeInput(0x2000, 2);
  CHECK(sent.Keep(0xAB, 7, b) == b);  // nothing sent yet
  sent.Note(0xAB, 7, a);
  CHECK(sent.Keep(0xAB, 7, b) == a);   // on its way already: it stays
  CHECK(sent.Keep(0xAB, 8, b) == b);   // another tick
  CHECK(sent.Keep(0xAB, 39, b) == b);  // the same slot, 32 ticks on
  CHECK(sent.Keep(0xCD, 7, b) == b);   // another match
  sent.Note(0xAB, 39, b);
  CHECK(sent.Keep(0xAB, 39, a) == b);
  CHECK(sent.Keep(0xAB, 7, b) == b);  // its slot is tick 39's now
  CHECK(sent.MaxTick() == 39);
  sent.Note(0xCD, 8, a);  // a new match forgets the old one's ticks
  CHECK(sent.MaxTick() == 8);
  CHECK(sent.Keep(0xAB, 39, a) == a);
  CHECK(sent.Keep(0xCD, 39, a) == a);
  CHECK(sent.Keep(0xCD, 8, b) == a);
}

void TestSentInputsAnswerAfterTheEnd() {
  SentInputs sent;
  for (uint32_t t = 60; t <= 105; ++t) sent.Note(0xAB, t, MakeInput(t, 1));
  const auto is = [&sent](uint32_t t, uint32_t end) {
    const InputBytes* b = sent.AnswerAfterEnd(0xAB, t, end);
    return b && *b == MakeInput(t, 1);
  };
  CHECK(is(100, 100));  // the last tick played
  CHECK(is(90, 100));   // as far behind as the largest lead allows
  CHECK(is(74, 100));   // the oldest of the 32
  CHECK(sent.AnswerAfterEnd(0xAB, 73, 100) == nullptr);   // not kept any more
  CHECK(sent.AnswerAfterEnd(0xAB, 101, 100) == nullptr);  // sent, but beyond the end: the game says where it ended
  CHECK(sent.AnswerAfterEnd(0xCD, 100, 100) == nullptr);  // another match
}

void TestSentInputsReachAResetEngine() {
  const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
  SentInputs sent;
  RollbackEngine eng;
  eng.SyncMatch(0xAB, 3, 2, xuids, 0, 1, 8);
  for (uint32_t t = 1; t <= 55; ++t) {
    eng.RecordLocalInput(t, MakeInput(t, 1));
    sent.Note(0xAB, t, MakeInput(t, 1));
  }
  const auto left = [&](uint32_t t) {
    InputBytes b{};
    return eng.GetLocalInput(t, &b) && b == MakeInput(t, 1);
  };
  eng.RecordLocalInput(56, MakeInput(56, 2));  // an engine that knows more keeps what it has
  sent.GiveTo(eng, 0xAB, 51);
  CHECK(eng.LocalSentMaxTick() == 56);
  eng.Reset();
  eng.SyncMatch(0xAB, 3, 2, xuids, 0, 1, 8);
  CHECK(eng.LocalSentMaxTick() < 51);
  sent.GiveTo(eng, 0xCD, 51);  // another match's
  CHECK(eng.LocalSentMaxTick() < 51);
  sent.GiveTo(eng, 0xAB, 51);
  CHECK(eng.LocalSentMaxTick() == 55);
  CHECK(left(51) && left(55) && !left(50));
  // A tick that is not in the record (the game's own first send) stays unknown: it is not made up.
  SentInputs gap;
  gap.Note(0xAB, 51, MakeInput(51, 1));
  gap.Note(0xAB, 53, MakeInput(53, 1));
  eng.Reset();
  eng.SyncMatch(0xAB, 3, 2, xuids, 0, 1, 8);
  gap.GiveTo(eng, 0xAB, 51);
  InputBytes none{};
  CHECK(left(51) && left(53) && !eng.GetLocalInput(52, &none));
  const SendSpan next = LocalSendSpan(51, 1, 7, eng.LocalSentMaxTick());
  CHECK(next.first == 54 && next.last == 58);
}

// Two copies of one match, each with its own lead: intro, a fight, the break, a fight, the winner scene and the game's own
// end. Copy 0 (the lead) stops at kEnd and tells copy 1, which plays up to kEnd with end_armed set: it stores the pad for
// tick + delay but no longer sends. A time unit is a quarter of a frame, a step's own work two of them. Every pad sample is unique, so any tick the
// copies play with different bytes shows.
struct LeadModel {
  static constexpr uint32_t kEnd = 440;
  static bool Fight(uint32_t tick) { return (tick >= 60 && tick < 200) || (tick >= 260 && tick < 400); }

  struct Packet {
    int at;
    uint32_t tick;
    InputBytes bytes;
    bool request = false;  // asks for the tick instead
  };
  struct Copy {
    RollbackEngine eng;
    SentInputs sent;
    std::vector<Packet> in;
    std::array<InputBytes, 32> ring{};  // this copy's own row of the guest's 32 slots
    std::array<std::array<InputBytes, 2>, kEnd + 1> used{};
    uint32_t tick = 0;
    int next_time = 0;
    int called = -1;  // when the step now waiting was first tried
    int asked = 0;    // when it last asked for a tick
    int intro_end = 0;
    uint32_t most_ahead = 0;
  };

  Copy c[2];
  uint64_t rng;
  uint32_t samples = 0;
  int end_at = INT_MAX;  // when copy 1 hears of the end
  uint32_t armed_steps = 0;
  uint64_t ended_rollbacks = 0;  // copy 0's, whose engine has let go of the match
  uint32_t loss = 0;             // lost packets, in 100
  bool answer_after_end = true;  // false: only the game's own handler answers once copy 0 has ended (the control)
  uint32_t answered = 0;         // requests that only AnswerAfterEnd could serve
  explicit LeadModel(uint64_t seed) : rng(seed * 2654435761u + 1) {}
  uint32_t Rand(uint32_t n) {
    rng = rng * 6364136223846793005ull + 1442695040888963407ull;
    return uint32_t(rng >> 33) % n;
  }

  void Send(Copy& to, int at, uint32_t tick, const InputBytes& bytes, bool request = false) {
    if (loss != 0 && Rand(100) < loss) return;
    to.in.push_back({at, tick, bytes, request});
  }

  // Copy i is asked for a tick: from the engine while it runs, after the end as OnType9Receive and the game's handler do
  // (sub_8242FA90 state 2: from 2 * delay ticks before the end).
  void Answer(uint32_t i, uint32_t tick, uint32_t delay, int at) {
    InputBytes b{};
    if (c[i].eng.Active()) {
      if (c[i].eng.GetLocalInput(tick, &b)) Send(c[i ^ 1], at, tick, b);
    } else if (tick <= kEnd && tick + 2 * delay >= kEnd && tick + 1 <= kEnd + delay) {
      Send(c[i ^ 1], at, tick, c[i].ring[tick & 31u]);
    } else if (const InputBytes* sent = answer_after_end ? c[i].sent.AnswerAfterEnd(kMatch, tick, kEnd) : nullptr) {
      ++answered;
      Send(c[i ^ 1], at, tick, *sent);
    }
  }

  // A step that waits asks for the first missing tick, at most every 5 frames.
  void Ask(uint32_t i, uint32_t next, int now, int one_way) {
    if (now - c[i].asked < 20) return;
    c[i].asked = now;
    InputBytes b{};
    for (uint32_t t = next > 16 ? next - 16 : 1; t <= next; ++t) {
      if (c[i].eng.GetRealInput(i ^ 1, t, &b)) continue;
      Send(c[i ^ 1], now + one_way, t, {}, /*request=*/true);
      return;
    }
  }

  static constexpr uint64_t kMatch = 0xF00D;

  // `lead_of(copy, tick)` is the lead outside the fight; `keep` false leaves the sent bytes unprotected (the control).
  template <typename LeadOf>
  bool Run(uint32_t delay, int one_way, int jitter, int late, bool keep, LeadOf lead_of) {
    const uint64_t xuids[4] = {0x1001, 0x2002, 0, 0};
    for (uint32_t i = 0; i < 2; ++i) c[i].eng.SyncMatch(kMatch, 3, 2, xuids, i, delay, 8);
    c[1].next_time = int(Rand(uint32_t(late) + 1));  // it starts later too
    for (uint32_t i = 0; delay > 0 && i < 2; ++i) {  // the game's own first send, frame 0 + delay
      const InputBytes b = MakeInput(++samples, uint8_t(i));
      c[i].eng.RecordLocalInput(delay, b);
      c[i].ring[delay & 31u] = b;
      Send(c[i ^ 1], c[i].next_time + one_way, delay, b);
    }
    for (int now = 0; now < 40000 && (c[0].tick < kEnd || c[1].tick < kEnd); ++now) {
      for (uint32_t i = 0; i < 2; ++i) {
        Copy& me = c[i];
        Copy& peer = c[i ^ 1];
        for (size_t p = 0; p < me.in.size();) {
          if (me.in[p].at > now) {
            ++p;
            continue;
          }
          const Packet got = me.in[p];
          me.in.erase(me.in.begin() + long(p));
          if (got.request) {
            Answer(i, got.tick, delay, now + one_way);
          } else {
            me.eng.OnRemoteInput(kMatch, xuids[i ^ 1], got.tick, got.bytes);
          }
        }
        if (now < me.next_time || me.tick >= kEnd) continue;
        if (me.called < 0) me.called = now;
        std::array<InputBytes, kMaxParticipants> inputs{};
        bool pred = false;
        if (const auto plan = me.eng.CheckRollback(me.tick)) {
          me.eng.BeginResim(*plan);
          while (me.eng.ResimActive()) {
            const uint32_t r = me.eng.ResimNextTick();
            (void)me.eng.PrepareTickInputs(r, true, inputs, &pred);
            me.used[r] = {inputs[0], inputs[1]};
            me.eng.CompleteResimTick();
          }
        }
        const uint32_t next = me.tick + 1;
        const bool fight = Fight(me.tick);
        if (i == 1 && now >= end_at) {
          if (!me.eng.HasAllRemoteReal(next)) {
            Ask(i, next, now, one_way);
            continue;
          }
          ++armed_steps;
          for (uint32_t t = next; t <= std::max(next, me.eng.LocalSentMaxTick()); ++t) {
            InputBytes b{};
            if (me.eng.GetLocalInput(t, &b)) me.ring[t & 31u] = b;
          }
          InputBytes stored = MakeInput(++samples, uint8_t(i));
          if (keep) stored = me.sent.Keep(kMatch, next + delay, stored);
          me.ring[(next + delay) & 31u] = stored;
          me.eng.RecordLocalInput(next + delay, stored);
          InputBytes other{};
          CHECK(me.eng.GetRealInput(i ^ 1, next, &other));
          me.used[next][i] = me.ring[next & 31u];
          me.used[next][i ^ 1] = other;
        } else {
          const bool low = fight || me.eng.HasUnconfirmed(me.tick);
          const uint32_t lead = low ? delay : std::max(delay, lead_of(i, me.tick));
          const SendSpan span = LocalSendSpan(next, delay, lead, me.eng.LocalSentMaxTick());
          for (uint32_t t = span.first; !span.Empty() && t <= span.last; ++t) {
            const InputBytes b = MakeInput(++samples, uint8_t(i));
            me.eng.RecordLocalInput(t, b);
            me.sent.Note(kMatch, t, b);
            me.ring[t & 31u] = b;
            Send(peer, now + one_way + int(Rand(uint32_t(jitter) + 1)), t, b);
            me.most_ahead = std::max(me.most_ahead, t - next);
          }
          const StepDecision d = me.eng.PrepareTickInputs(next, fight && me.tick >= 10, inputs, &pred);
          if (d != StepDecision::kAdvanceReal && d != StepDecision::kAdvancePredicted) {
            Ask(i, next, now, one_way);
            continue;
          }
          me.used[next] = {inputs[0], inputs[1]};
        }
        me.tick = next;
        me.eng.NoteTickAdvanced(next);
        me.next_time = std::max(me.called + 4, now + 2);
        me.called = -1;
        if (i == 1 && next == kEnd - 8) me.next_time += late;  // it hitches and falls behind copy 0
        if (next == 60) me.intro_end = now;
        if (i == 0 && next == kEnd) {
          end_at = now + one_way;
          if (const auto done = me.eng.SyncMatch(kMatch, 2, 2, xuids, i, delay, 8)) {  // state 2: the engine lets go of it
            ended_rollbacks = done->rollbacks;
          }
        }
      }
    }
    if (c[0].tick != kEnd || c[1].tick != kEnd) {
      if (!answer_after_end) return false;
      std::fprintf(stderr, "model stopped at ticks %u and %u, delay %u, one way %d\n", c[0].tick, c[1].tick, delay, one_way);
      return false;
    }
    return true;
  }
  uint32_t Different() const {
    uint32_t n = 0;
    for (uint32_t t = 1; t <= kEnd; ++t) n += c[0].used[t] != c[1].used[t];
    return n;
  }
};

void TestLeadModelPlaysTheSameInputs() {
  uint32_t unprotected_differ = 0, armed = 0;
  for (uint64_t seed = 1; seed <= 200; ++seed) {
    const uint32_t delay = uint32_t(seed % 4);
    const int one_way = 1 + int(seed % 9), jitter = int(seed % 5);
    // the wildest use: each copy's lead jumps at random, step by step
    LeadModel m(seed);
    CHECK(m.Run(delay, one_way, jitter, 40, true, [&m](uint32_t, uint32_t) { return m.Rand(11); }));
    armed += m.armed_steps > 0;
    CHECK(m.Different() == 0);
    CHECK(m.c[0].most_ahead == 10 && m.c[1].most_ahead == 10);
    CHECK(m.ended_rollbacks + m.c[1].eng.Summary().rollbacks > 0 || int(delay) * 4 >= one_way + jitter);
    // the control: without keeping what was sent, the game's own store at the end changes a tick on one side only
    LeadModel u(seed);
    CHECK(u.Run(delay, one_way, jitter, 40, false, [&u](uint32_t, uint32_t) { return u.Rand(11); }));
    unprotected_differ += u.Different() != 0;
  }
  g_armed = armed;
  g_unprotected = unprotected_differ;
  // The same with lost packets. The control answers requests after the end as the game does: copy 1 then waits for good in
  // some matches (the review of 2026-12-24).
  uint32_t hangs = 0, answered = 0;
  for (uint64_t seed = 1; seed <= 200; ++seed) {
    LeadModel m(seed), u(seed);
    m.loss = u.loss = 30;
    u.answer_after_end = false;
    const uint32_t delay = m.Rand(3);
    const int one_way = 2 + int(m.Rand(18));
    (void)u.Rand(3), (void)u.Rand(18);
    CHECK(m.Run(delay, one_way, 4, 40, true, [&m](uint32_t, uint32_t) { return m.Rand(11); }));
    CHECK(m.Different() == 0);
    answered += m.answered != 0;
    hangs += !u.Run(delay, one_way, 4, 40, true, [&u](uint32_t, uint32_t) { return u.Rand(11); });
  }
  g_hangs = hangs;
  g_answered = answered;
  CHECK(answered >= 20);
  CHECK(hangs >= 20);
  CHECK(armed >= 150);
  CHECK(unprotected_differ >= 120);
}

void TestPerPeerFramePaceMixedPingTag() {
  // 4-player Tag scenario from log 229: peer A has 57 ms RTT (1.71f one-way) and is lagging 3.5 frames behind
  // (est_remote = 94.8 -> max_remote_frame = 100 at delay=5 -> raw_ahead_A = 100 - 95 - 1.71 = +3.29).
  // Peer B has 195 ms RTT (5.85f one-way) and is synced (max_remote_frame = 99 -> raw_ahead_B = 100 - 94 - 5.85 = +0.15).
  // Old code combined min_remote_frame(99) with max_rtt(195) -> raw_ahead=+0.15, hiding peer A's +3.29f lag!
  // Per-peer ComputeFramePaceUs takes max_i(ahead_i) = +3.29 and detects peer A's lag accurately.
  const std::array<PeerPaceSample, 2> peers = {{
      {100u, 57u},
      {99u, 195u},
  }};
  float ema = 3.29f;
  const int us = ComputeFramePaceUs(100u, peers, 5u, &ema);
  CHECK(us > 16667 && us <= 17167);
  CHECK(ema > 3.0f);

  // Unknown RTT on ANY peer holds exact 16667 us without corrupting EMA.
  const std::array<PeerPaceSample, 2> missing_rtt = {{
      {100u, 57u},
      {99u, std::nullopt},
  }};
  const float saved_ema = ema;
  CHECK(ComputeFramePaceUs(100u, missing_rtt, 5u, &ema) == 16667);
  CHECK(ema == saved_ema);

  // Any peer with max_remote_frame == 0 returns 0 (no pacing yet).
  const std::array<PeerPaceSample, 2> unstarted = {{
      {100u, 57u},
      {0u, 195u},
  }};
  CHECK(ComputeFramePaceUs(100u, unstarted, 5u, &ema) == 0);
}

void TestStallResendRangeCooldownAndDiag() {
  // Stall cooldown is 0.75 * RTT clamped to [50 ms, 90 ms].
  CHECK(StallResendCooldownUs(0) == 50000);
  CHECK(StallResendCooldownUs(40) == 50000);
  CHECK(StallResendCooldownUs(80) == 60000);
  CHECK(StallResendCooldownUs(100) == 75000);
  CHECK(StallResendCooldownUs(200) == 90000);

  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0x3333u, 0};
  eng.SyncMatch(0xBB01u, 3u, 3u, xuids, 0u, /*delay=*/2u, /*window=*/8u);
  for (uint32_t t = 1; t <= 20; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 1; t <= 5; ++t) {
    eng.OnRemoteInput(0xBB01u, 0x2222u, t, MakeInput(2));
    eng.OnRemoteInput(0xBB01u, 0x3333u, t, MakeInput(3));
  }
  // Peer 2 (0x3333) keeps sending up to tick 13; Peer 1 (0x2222) drops ticks 6, 7, 9 while tick 8 and 10 arrive (gap!).
  for (uint32_t t = 6; t <= 13; ++t) eng.OnRemoteInput(0xBB01u, 0x3333u, t, MakeInput(3));
  eng.OnRemoteInput(0xBB01u, 0x2222u, 8u, MakeInput(2));
  eng.OnRemoteInput(0xBB01u, 0x2222u, 10u, MakeInput(2));
  CHECK(eng.ConfirmedTick() == 5u);
  CHECK(eng.ParticipantMaxRemoteFrame(1u) == 10u);
  CHECK(eng.ParticipantMaxRemoteFrame(2u) == 13u);

  const auto diag = eng.DiagnoseWindowStall(13u);
  CHECK(diag.has_value());
  if (diag) {
    CHECK(diag->participant_idx == 1u);
    CHECK(diag->earliest_missing_tick == 6u);
    CHECK(diag->is_gap == true);
  }

  // CollectMissingTicksForStall returns earliest kMaxStallBurst (4) missing ticks in [6..13] for peer 1 (6, 7, 9, 11),
  // skipping already-received ticks 8 & 10, keeping stall relay load below d4ro's 240/s UDP rate limit.
  std::array<StallResendReq, kMaxWindow> reqs{};
  bool any_gap = false;
  const size_t n1 = eng.CollectMissingTicksForStall(13u, 1000000, 50000, reqs, &any_gap);
  CHECK(any_gap == true);
  CHECK(n1 == kMaxStallBurst);
  CHECK(reqs[0].participant_idx == 1u && reqs[0].tick == 6u);
  CHECK(reqs[1].tick == 7u && reqs[2].tick == 9u && reqs[3].tick == 11u);
  CHECK(eng.Summary().proactive_resends == kMaxStallBurst);

  // Within cooldown (40 ms < 50 ms): suppressed.
  CHECK(eng.CollectMissingTicksForStall(13u, 1040000, 50000, reqs, &any_gap) == 0u);
  // After cooldown (55 ms >= 50 ms): fires again.
  CHECK(eng.CollectMissingTicksForStall(13u, 1055000, 50000, reqs, &any_gap) == kMaxStallBurst);

  // Post-wait re-check semantics: PrepareTickInputs with count_stall=false returns kWaitWindow without incrementing
  // window_stalls; once missing tick 6 arrives (matching prediction), re-check advances with 0 window_stalls!
  std::array<InputBytes, kMaxParticipants> out{};
  bool used_pred = false;
  for (uint32_t t = 6; t <= 13; ++t) {
    CHECK(eng.PrepareTickInputs(t, true, out, &used_pred) == StepDecision::kAdvancePredicted ||
          eng.PrepareTickInputs(t, true, out, &used_pred) == StepDecision::kAdvanceReal);
  }
  CHECK(eng.Summary().window_stalls == 0u);
  CHECK(eng.PrepareTickInputs(14u, true, out, &used_pred, /*count_stall=*/false) == StepDecision::kWaitWindow);
  CHECK(eng.Summary().window_stalls == 0u);
  // Missing tick 6 arrives during the 8 ms wait -> confirmed advances to 6 -> re-check for tick 14 advances!
  eng.OnRemoteInput(0xBB01u, 0x2222u, 6u, MakeInput(2));
  CHECK(eng.ConfirmedTick() == 6u);
  CHECK(!eng.HasPendingMisprediction());
  const StepDecision recheck = eng.PrepareTickInputs(14u, true, out, &used_pred, /*count_stall=*/false);
  CHECK(recheck == StepDecision::kAdvancePredicted);
  CHECK(eng.Summary().window_stalls == 0u);
}

void TestProactiveResendDoesNotStarveStallBurst() {
  // Regression for dead_or_alive_4_237.log Match 5 (L8876: wstall frames=10 resends=0):
  // 1) Even if NeedsProactiveResend fired 10 ms earlier on tick 15 (before hitting window edge),
  //    CollectMissingTicksForStall on tick 16 MUST NOT be suppressed by NeedsProactiveResend's cooldown.
  // 2) Once at the window edge (current_tick - confirmed_tick_ >= window_), NeedsProactiveResend yields
  //    so OnFrameHead does not send a redundant single-path request ahead of OnMatchStepPre's both-paths burst.
  RollbackEngine eng;
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};
  eng.SyncMatch(0xBB02u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
  for (uint32_t t = 1; t <= 20; ++t) eng.RecordLocalInput(t, MakeInput(1));
  for (uint32_t t = 1; t <= 8; ++t) eng.OnRemoteInput(0xBB02u, 0x2222u, t, MakeInput(2));
  CHECK(eng.ConfirmedTick() == 8u);

  uint32_t p_idx = 99u, req_t = 0u;
  // Tick 15 (7 ticks past confirmed=8 < window 8): proactive resend fires at t=1000000 us.
  CHECK(eng.NeedsProactiveResend(15u, 2u, 1000000, 60000, &p_idx, &req_t, 6u));
  CHECK(p_idx == 1u && req_t == 9u);

  // 16 ms later, tick 16 hits the window edge (16 - 8 == 8 >= window):
  // NeedsProactiveResend yields (returns false), and CollectMissingTicksForStall fires immediately!
  CHECK(!eng.NeedsProactiveResend(16u, 2u, 1016000, 60000, &p_idx, &req_t, 6u));
  std::array<StallResendReq, kMaxWindow> reqs{};
  bool any_gap = false;
  const size_t n = eng.CollectMissingTicksForStall(16u, 1016000, 50000, reqs, &any_gap);
  CHECK(n == kMaxStallBurst);
  CHECK(reqs[0].participant_idx == 1u && reqs[0].tick == 9u);
  // Stall cooldown still throttles back-to-back stall bursts within 50 ms.
  CHECK(eng.CollectMissingTicksForStall(16u, 1032000, 50000, reqs, &any_gap) == 0u);
  CHECK(eng.CollectMissingTicksForStall(16u, 1070000, 50000, reqs, &any_gap) == kMaxStallBurst);
}

void TestTrailingHeadSlowFpsSuppressesResends() {
  // Regression for 0.4.48/0.4.49 Match 4 (45 FPS peer, 0% packet loss, gap=0):
  // When a peer is streaming sequential ticks slower than 60 Hz (e.g. 22 ms/tick = 45 FPS), its frontier
  // (max_remote_frame) keeps advancing steadily without gaps. Trailing-head resends (both CollectMissingTicksForStall
  // and NeedsProactiveResend) MUST stay suppressed while silence < kTrailingHeadQuietUs (80 ms), yet still rescue:
  //   1) real trailing-head blackouts once silence >= kTrailingHeadQuietUs (and duplicates must not reset silence),
  //   2) confirmed out-of-order gaps (is_gap == true) immediately,
  //   3) another silent peer in a multi-peer Tag room, and
  //   4) match startup before any remote tick has arrived.
  const uint64_t xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0, 0};

  // 1) Steady 45 FPS peer (1 tick every 22 ms) pinned at window edge for 10 ticks -> 0 resends!
  {
    RollbackEngine eng;
    eng.SyncMatch(0xBB10u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    int64_t now = 1000000;
    for (uint32_t t = 1; t <= 125; ++t) eng.RecordLocalInput(t, MakeInput(1));
    for (uint32_t t = 1; t <= 100; ++t) eng.OnRemoteInput(0xBB10u, 0x2222u, t, MakeInput(2), now);
    CHECK(eng.ConfirmedTick() == 100u);

    std::array<StallResendReq, kMaxWindow> reqs{};
    bool any_gap = false;
    uint32_t p_idx = 99u, req_t = 0u;
    for (uint32_t step = 0; step < 10; ++step) {
      const uint32_t confirmed = 100u + step;
      // 16 ms after previous tick arrived: local is 7..8 ticks ahead, peer's next tick arrives in 6 ms.
      const int64_t check_us = now + 16000;
      CHECK(!eng.NeedsProactiveResend(confirmed + 7u, 2u, check_us, 60000, &p_idx, &req_t, 6u));
      CHECK(eng.CollectMissingTicksForStall(confirmed + 8u, check_us, 50000, reqs, &any_gap) == 0u);
      CHECK(!any_gap);
      now += 22000;  // 45 FPS arrival
      eng.OnRemoteInput(0xBB10u, 0x2222u, confirmed + 1u, MakeInput(2), now);
    }
    CHECK(eng.ConfirmedTick() == 110u);
    CHECK(eng.Summary().proactive_resends == 0u);

    // 2) Duplicate / old packet arriving mid-blackout MUST NOT refresh last_remote_advance_us.
    eng.OnRemoteInput(0xBB10u, 0x2222u, 110u, MakeInput(2), now + 50000);
    eng.OnRemoteInput(0xBB10u, 0x2222u, 109u, MakeInput(2), now + 60000);

    // Still < kTrailingHeadQuietUs (79.999 ms since tick 110 advanced frontier): suppressed.
    CHECK(!eng.NeedsProactiveResend(117u, 2u, now + kTrailingHeadQuietUs - 1, 60000, &p_idx, &req_t, 6u));
    CHECK(eng.CollectMissingTicksForStall(118u, now + kTrailingHeadQuietUs - 1, 50000, reqs, &any_gap) == 0u);

    // Once >= kTrailingHeadQuietUs (80 ms) of frontier silence elapses: BOTH rescue paths fire!
    CHECK(eng.NeedsProactiveResend(117u, 2u, now + kTrailingHeadQuietUs, 60000, &p_idx, &req_t, 6u));
    CHECK(p_idx == 1u && req_t == 111u);
    const size_t n = eng.CollectMissingTicksForStall(118u, now + kTrailingHeadQuietUs, 50000, reqs, &any_gap);
    CHECK(n == kMaxStallBurst);
    CHECK(!any_gap);
    CHECK(reqs[0].participant_idx == 1u && reqs[0].tick == 111u);
  }

  // 3) Out-of-order gap (is_gap == true) fires IMMEDIATELY even if frontier advanced 10 ms ago.
  {
    RollbackEngine eng;
    eng.SyncMatch(0xBB11u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 120; ++t) eng.RecordLocalInput(t, MakeInput(1));
    for (uint32_t t = 1; t <= 100; ++t) eng.OnRemoteInput(0xBB11u, 0x2222u, t, MakeInput(2), 2000000);
    // Tick 101 dropped, tick 102 arrives 22 ms later -> frontier advances to 102, opening a confirmed gap at 101!
    eng.OnRemoteInput(0xBB11u, 0x2222u, 102u, MakeInput(2), 2022000);

    uint32_t p_idx = 99u, req_t = 0u;
    CHECK(eng.NeedsProactiveResend(103u, 2u, 2032000, 60000, &p_idx, &req_t, 6u));
    CHECK(p_idx == 1u && req_t == 101u);

    std::array<StallResendReq, kMaxWindow> reqs{};
    bool any_gap = false;
    const size_t n = eng.CollectMissingTicksForStall(108u, 2032000, 50000, reqs, &any_gap);
    CHECK(n == kMaxStallBurst);
    CHECK(any_gap == true);
    CHECK(reqs[0].participant_idx == 1u && reqs[0].tick == 101u);
    CHECK(reqs[1].tick == 103u);  // tick 102 already present
  }

  // 4) 3-player Tag: a slow-FPS Peer 1 must not suppress resends for a blacked-out Peer 2.
  {
    RollbackEngine eng;
    const uint64_t tag_xuids[kMaxParticipants] = {0x1111u, 0x2222u, 0x3333u, 0};
    eng.SyncMatch(0xBB12u, 3u, 3u, tag_xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 120; ++t) eng.RecordLocalInput(t, MakeInput(1));
    for (uint32_t t = 1; t <= 100; ++t) {
      eng.OnRemoteInput(0xBB12u, 0x2222u, t, MakeInput(2), 3000000);  // Peer 1: active 16 ms ago
      eng.OnRemoteInput(0xBB12u, 0x3333u, t, MakeInput(3), 2900000);  // Peer 2: silent 116 ms ago
    }
    const int64_t check_us = 3016000;
    uint32_t p_idx = 99u, req_t = 0u;
    CHECK(eng.NeedsProactiveResend(107u, 2u, check_us, 60000, &p_idx, &req_t, 6u));
    CHECK(p_idx == 2u && req_t == 101u);

    std::array<StallResendReq, kMaxWindow> reqs{};
    bool any_gap = false;
    const size_t n = eng.CollectMissingTicksForStall(108u, check_us, 50000, reqs, &any_gap);
    CHECK(n == kMaxStallBurst);
    CHECK(reqs[0].participant_idx == 2u && reqs[0].tick == 101u);
  }

  // 5) Startup (no remote tick ever arrived -> last_remote_advance_us == 0): NOT suppressed.
  {
    RollbackEngine eng;
    eng.SyncMatch(0xBB13u, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 12; ++t) eng.RecordLocalInput(t, MakeInput(1));
    uint32_t p_idx = 99u, req_t = 0u;
    CHECK(eng.NeedsProactiveResend(7u, 2u, 4000000, 60000, &p_idx, &req_t, 6u));
    CHECK(p_idx == 1u && req_t == 1u);
    std::array<StallResendReq, kMaxWindow> reqs{};
    bool any_gap = false;
    const size_t n = eng.CollectMissingTicksForStall(8u, 4000000, 50000, reqs, &any_gap);
    CHECK(n == kMaxStallBurst);
    CHECK(reqs[0].participant_idx == 1u && reqs[0].tick == 1u);
  }
}

void TestLeadModelSpeed() {
  // 1 frame for the fight at 1.5 frames one way: the intro waits on every step. With a lead of 2 it does not.
  LeadModel slow(1), fast(1), one_sided(1);
  CHECK(slow.Run(1, 9, 0, 0, true, [](uint32_t, uint32_t) { return 1u; }));
  CHECK(fast.Run(1, 9, 0, 0, true, [](uint32_t, uint32_t) { return 2u; }));
  CHECK(one_sided.Run(1, 9, 0, 0, true, [](uint32_t i, uint32_t) { return i == 0 ? 2u : 1u; }));
  CHECK(slow.c[0].intro_end >= 60 * 4 + 20);
  CHECK(fast.c[0].intro_end <= 60 * 4 + 12 && fast.c[1].intro_end <= 60 * 4 + 12);
  CHECK(slow.Different() == 0 && fast.Different() == 0 && one_sided.Different() == 0);
  // the fight itself runs on the match's delay again: as many ticks to roll back as before
  CHECK(fast.c[0].eng.Summary().max_depth == slow.c[0].eng.Summary().max_depth);
}

void TestCatchupVblankRateAndPhaseConvergence() {
  // CatchupVblankRateHz: 0.0 (title 60 Hz default) when inactive, synced, or braking; quantized catch-up Hz when
  // pace_us < 16667, clamped to [60.25, 62.5].
  CHECK(CatchupVblankRateHz(0) == 0.0);
  CHECK(CatchupVblankRateHz(-100) == 0.0);
  CHECK(CatchupVblankRateHz(16667) == 0.0);
  CHECK(CatchupVblankRateHz(16707) == 0.0);
  CHECK(CatchupVblankRateHz(17167) == 0.0);
  CHECK(CatchupVblankRateHz(16000) == 62.5);
  CHECK(CatchupVblankRateHz(10000) == 62.5);  // clamped
  const double mild = CatchupVblankRateHz(16517);
  CHECK(mild >= 60.25 && mild <= 61.0);
  const double tiny = CatchupVblankRateHz(16617);
  CHECK(tiny == 60.25);

  // Closed-loop two-peer simulation reproducing 079.log vs 261.log (44 ms RTT, delay=1, peer A starting 1.0 frame
  // ahead of peer B). Both scenarios must converge so neither side stays locked in permanent asymmetric rollbacks.
  auto simulate = [](bool peer_b_can_speed_up, int max_ticks) {
    constexpr double kRttMs = 44.0;
    constexpr double kOneWayUs = kRttMs * 500.0;  // 22,000 us
    constexpr uint32_t kDelay = 1u;
    // Track continuous wall-clock time (us) at which each peer reaches tick k.
    std::vector<double> send_time_a(static_cast<size_t>(max_ticks) + 20, 1e18);
    std::vector<double> send_time_b(static_cast<size_t>(max_ticks) + 20, 1e18);
    double t_a = 0.0;
    double t_b = 16667.0;  // B starts 1.0 full frame behind A!
    float ema_a = 0.68f;
    float ema_b = -0.68f;
    uint32_t tick_a = 10u, tick_b = 10u;
    for (uint32_t k = 1; k <= 10u; ++k) {
      send_time_a[k] = t_a - double(10u - k) * 16667.0;
      send_time_b[k] = t_b - double(10u - k) * 16667.0;
    }
    auto max_arrived = [&](const std::vector<double>& sends, uint32_t up_to, double now) {
      uint32_t best = 0;
      for (uint32_t k = 1; k <= up_to; ++k) {
        if (sends[k] + kOneWayUs <= now) best = k + kDelay;
      }
      return best;
    };
    while (tick_a < uint32_t(max_ticks) && tick_b < uint32_t(max_ticks)) {
      if (t_a <= t_b) {
        const uint32_t rm = max_arrived(send_time_b, tick_b, t_a);
        const int pace = ComputeFramePaceUs(tick_a, rm, kDelay, uint32_t(kRttMs), &ema_a);
        const double hz = CatchupVblankRateHz(pace);
        const double vblank_us = hz > 0.0 ? (1000000.0 / hz) : 16666.6667;
        const double step_us = std::max(double(pace > 0 ? pace : 16667), vblank_us);
        send_time_a[tick_a + 1u] = t_a + 2000.0;
        ++tick_a;
        t_a += step_us;
      } else {
        const uint32_t rm = max_arrived(send_time_a, tick_a, t_b);
        const int pace = ComputeFramePaceUs(tick_b, rm, kDelay, uint32_t(kRttMs), &ema_b);
        const double hz = peer_b_can_speed_up ? CatchupVblankRateHz(pace) : 0.0;
        const double vblank_us = hz > 0.0 ? (1000000.0 / hz) : 16666.6667;
        const double step_us = std::max(double(pace > 0 ? pace : 16667), vblank_us);
        send_time_b[tick_b + 1u] = t_b + 2000.0;
        ++tick_b;
        t_b += step_us;
      }
    }
    // Phase difference (frames) at same tick = (send_time_b[n] - send_time_a[n]) / 16667.0
    const uint32_t n = std::min(tick_a, tick_b) - 1u;
    struct SimResult {
      double phase_diff;
      float final_ema_a;
      float final_ema_b;
    };
    return SimResult{std::fabs(send_time_b[n] - send_time_a[n]) / 16666.6667, ema_a, ema_b};
  };

  // Scenario A: both peers have live vblank catch-up -> 1.0-frame split closes within 2 seconds (120 ticks).
  const auto res_both = simulate(/*peer_b_can_speed_up=*/true, 120);
  CHECK(res_both.phase_diff < 0.35);
  CHECK(res_both.final_ema_a < 0.50f);
  CHECK(res_both.final_ema_b > -0.50f);

  // Scenario B: peer B is hard-locked at 60 Hz (e.g. VSync on 60 Hz monitor or older build) ->
  // peer A's gentle 1v1 micro-braking still pushes across the depth-2 packet boundary (~0.56f at 44 ms RTT)
  // within 10 seconds (600 ticks), dropping peer A's EMA out of the +0.68 depth-2 regime (old code stayed stuck at 1.00).
  const auto res_locked_b = simulate(/*peer_b_can_speed_up=*/false, 600);
  CHECK(res_locked_b.phase_diff < 0.60);
  CHECK(res_locked_b.final_ema_a < 0.65f);
}

void TestRbCapFlagsAndSuggestionWire() {
  // 0xFFB3 RB_CAP with kRbCapFlagSuggestions.
  const auto cap_sug = PackRbCap(8, kRbCapFlagSuggestions);
  CHECK(cap_sug.size() == kRbCapBytes);
  CHECK(cap_sug[5] == 0x01u);
  CHECK(ParseRbCap(cap_sug) == 8u);
  const auto cap_sug_ex = ParseRbCapEx(cap_sug);
  CHECK(cap_sug_ex.has_value());
  CHECK(cap_sug_ex->window == 8u);
  CHECK(cap_sug_ex->flags == 0x01u);

  // Legacy 0xFFB3 RB_CAP (flags == 0).
  const auto cap_legacy = PackRbCap(8);
  CHECK(cap_legacy.size() == kRbCapBytes);
  CHECK(cap_legacy[5] == 0u);
  const auto cap_legacy_ex = ParseRbCapEx(cap_legacy);
  CHECK(cap_legacy_ex.has_value());
  CHECK(cap_legacy_ex->window == 8u);
  CHECK(cap_legacy_ex->flags == 0u);

  // SuggestionMatchKey XORs high and low 32-bit halves.
  const uint32_t key = SuggestionMatchKey(0x1122334455667788ull);
  CHECK(key == (0x11223344u ^ 0x55667788u));

  // 0xFFB5 RB_SUG pack & parse round-trip.
  const RbSuggestion orig{key, 123u, 0x89ABCDEFu, 2u};
  const auto pkt = PackRbSuggestion(orig);
  CHECK(pkt.size() == kRbSugBytes);
  CHECK(pkt.size() < 21);
  CHECK(pkt[0] == 0xFFu && pkt[1] == 0xB5u && pkt[2] == 0x53u && pkt[3] == 1u);
  CHECK(pkt[17] == 0u);
  CHECK(IsRbSuggestionPacket(pkt));
  const auto parsed = ParseRbSuggestion(pkt);
  CHECK(parsed.has_value());
  CHECK(parsed->match_key == orig.match_key);
  CHECK(parsed->tick == orig.tick);
  CHECK(parsed->pad_buttons == orig.pad_buttons);
  CHECK(parsed->seq == orig.seq);

  // Reject truncated (17 bytes).
  CHECK(!ParseRbSuggestion(std::span<const uint8_t>(pkt.data(), 17)).has_value());
  // Reject oversized (19 and >= 21 bytes).
  std::array<uint8_t, 21> oversized{};
  std::memcpy(oversized.data(), pkt.data(), pkt.size());
  CHECK(!ParseRbSuggestion(std::span<const uint8_t>(oversized.data(), 19)).has_value());
  CHECK(!ParseRbSuggestion(oversized).has_value());
  // Reject wrong version.
  auto bad_ver = pkt;
  bad_ver[3] = 2u;
  CHECK(!ParseRbSuggestion(bad_ver).has_value());
  // Reject seq == 0.
  auto bad_seq = pkt;
  bad_seq[16] = 0u;
  CHECK(!ParseRbSuggestion(bad_seq).has_value());
  // Reject wrong tag.
  auto bad_tag = pkt;
  bad_tag[2] = kRbCapTag;
  CHECK(!IsRbSuggestionPacket(bad_tag));
  CHECK(!ParseRbSuggestion(bad_tag).has_value());
}

void TestEncodeDoa4PadButtonsAndTapMirror() {
  // Build a 24-entry identity remap table covering low-16 buttons, LT/RT, and LS/RS bits.
  PadBitRemapTable test_id{};
  for (size_t i = 0; i < 12; ++i) {
    test_id[i] = PadBitRemapPair{1u << i, 1u << i};
  }
  test_id[12] = PadBitRemapPair{0x1000u, 0x1000u};
  test_id[13] = PadBitRemapPair{0x2000u, 0x2000u};
  test_id[14] = PadBitRemapPair{0x00010000u, 0x00010000u};
  test_id[15] = PadBitRemapPair{0x00020000u, 0x00020000u};
  test_id[16] = PadBitRemapPair{0x01000000u, 0x01000000u};
  test_id[17] = PadBitRemapPair{0x02000000u, 0x02000000u};
  test_id[18] = PadBitRemapPair{0x04000000u, 0x04000000u};
  test_id[19] = PadBitRemapPair{0x08000000u, 0x08000000u};
  test_id[20] = PadBitRemapPair{0x10000000u, 0x10000000u};
  test_id[21] = PadBitRemapPair{0x20000000u, 0x20000000u};
  test_id[22] = PadBitRemapPair{0x40000000u, 0x40000000u};
  test_id[23] = PadBitRemapPair{0x80000000u, 0x80000000u};

  // octant_mode == 0 box deadzones for LT, RT, LS, RS.
  {
    PadMgrConfig cfg{};
    cfg.octant_mode = 0;
    cfg.ls_dz = 7849;
    cfg.rs_dz = 8689;
    cfg.trig_dz = 30;

    RawPadSnapshot raw{};
    raw.buttons = 0x3005u;
    raw.lt = 30;
    raw.rt = 31;
    raw.lx = 7849;
    raw.ly = -7849;
    raw.rx = 8689;
    raw.ry = -8689;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == (0x3005u | 0x00020000u));

    raw.buttons = 0;
    raw.lt = 31;
    raw.rt = 0;
    raw.lx = -7850;
    raw.ly = 7850;
    raw.rx = 8690;
    raw.ry = -8690;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == (0x00010000u | 0x05000000u | 0xA0000000u));

    raw.lx = 7850;
    raw.ly = -7850;
    raw.rx = -8690;
    raw.ry = 8690;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == (0x00010000u | 0x0A000000u | 0x50000000u));
  }

  // octant_mode == 1 dual trigger check, circular radius check, all 8 octants + boundaries + int16_t(-32768).
  {
    PadMgrConfig cfg{};
    cfg.octant_mode = 1;
    cfg.ls_dz = 7849;
    cfg.rs_dz = 8689;
    cfg.trig_dz = 30;
    cfg.ls_rad = 12000;
    cfg.rs_rad = 13000;
    cfg.lt_dz2 = 100;
    cfg.rt_dz2 = 120;

    // Dual trigger threshold: > trig_dz AND > lt_dz2 / rt_dz2.
    RawPadSnapshot raw{};
    raw.lt = 100;
    raw.rt = 120;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == 0u);
    raw.lt = 101;
    raw.rt = 121;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == (0x00010000u | 0x00020000u));

    // Circular radius deadzone: (8000, 8000) is outside box dz 7849, but 8000^2 + 8000^2 = 128M <= 12000^2 = 144M -> 0.
    raw = RawPadSnapshot{};
    raw.lx = 8000;
    raw.ly = 8000;
    raw.rx = 9000;
    raw.ry = 9000;  // 9000^2 + 9000^2 = 162M <= 13000^2 = 169M -> 0.
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == 0u);

    // Just outside circular radius: (9000, 9000) on LS (162M > 144M) -> Up-Right (0x09000000).
    raw.lx = 9000;
    raw.ly = 9000;
    raw.rx = 0;
    raw.ry = 0;
    CHECK(EncodeDoa4PadButtons(raw, cfg, test_id) == 0x09000000u);

    // All 8 octants for LS and RS.
    struct OctantCase {
      int16_t x;
      int16_t y;
      uint32_t ls_bits;
    };
    const OctantCase cases[] = {
        {0, 20000, 0x01000000u},       // Up
        {20000, 20000, 0x09000000u},   // Up-Right
        {20000, 0, 0x08000000u},       // Right (y == 0, x > 0)
        {20000, -20000, 0x0A000000u},  // Down-Right
        {0, -20000, 0x02000000u},      // Down
        {-20000, -20000, 0x06000000u}, // Down-Left
        {-20000, 0, 0x04000000u},      // Left (y == 0, x < 0)
        {-20000, 20000, 0x05000000u},  // Up-Left
        // tan(22.5°) and tan(67.5°) boundaries (y > 0):
        {4142, 10000, 0x01000000u},    // d = -0.4142 > -0.41421356 -> Up
        {4143, 10000, 0x09000000u},    // d = -0.4143 < -0.41421356 -> Up-Right
        {24142, 10000, 0x09000000u},   // d = -2.4142 > -2.41421356 -> Up-Right
        {24143, 10000, 0x08000000u},   // d = -2.4143 <= -2.41421356 -> Right
        // tan(22.5°) and tan(67.5°) boundaries (y < 0):
        {-4142, -10000, 0x02000000u},  // d = -0.4142 > -0.41421356 -> Down
        {-4143, -10000, 0x06000000u},  // d = -0.4143 < -0.41421356 -> Down-Left
        {-24142, -10000, 0x06000000u}, // d = -2.4142 > -2.41421356 -> Down-Left
        {-24143, -10000, 0x04000000u}, // d = -2.4143 <= -2.41421356 -> Left
        // Extreme int16_t(-32768) under UBSan:
        {-32768, 0, 0x04000000u},
        {0, -32768, 0x02000000u},
        {-32768, -32768, 0x06000000u},
    };
    cfg.ls_rad = 0;
    cfg.rs_rad = 0;
    for (const auto& c : cases) {
      RawPadSnapshot ls_raw{};
      ls_raw.lx = c.x;
      ls_raw.ly = c.y;
      CHECK(EncodeDoa4PadButtons(ls_raw, cfg, test_id) == c.ls_bits);

      RawPadSnapshot rs_raw{};
      rs_raw.rx = c.x;
      rs_raw.ry = c.y;
      CHECK(EncodeDoa4PadButtons(rs_raw, cfg, test_id) == (c.ls_bits << 4));
    }
  }

  // Non-identity 24-entry remap table (permuting bits) verifies Stage 2 ORs out_mask iff (raw_word & in_mask) != 0.
  {
    PadBitRemapTable perm{};
    perm[0] = PadBitRemapPair{0x00001000u, 0x00000001u};
    perm[1] = PadBitRemapPair{0x00010000u, 0x00000002u};
    perm[2] = PadBitRemapPair{0x01000000u, 0x00000004u};
    perm[3] = PadBitRemapPair{0x10000000u, 0x00000008u};
    perm[23] = PadBitRemapPair{0x00000001u | 0x00000002u, 0x80000000u};

    PadMgrConfig cfg{};
    cfg.octant_mode = 1;
    RawPadSnapshot raw{};
    raw.buttons = 0x1002u;
    raw.lt = 100;
    raw.ly = 20000;
    raw.ry = 20000;
    CHECK(EncodeDoa4PadButtons(raw, cfg, perm) == (0x00000001u | 0x00000002u | 0x00000004u | 0x00000008u | 0x80000000u));

    raw.buttons = 0x2000u;
    raw.lt = 0;
    raw.ly = 0;
    raw.ry = 0;
    CHECK(EncodeDoa4PadButtons(raw, cfg, perm) == 0u);
  }

  // Verify bits 14 and 15 (0x4000, 0x8000) pass through Stage 1 as well.
  {
    PadBitRemapTable high16{};
    high16[0] = PadBitRemapPair{0x4000u, 0x4000u};
    high16[1] = PadBitRemapPair{0x8000u, 0x8000u};
    PadMgrConfig cfg{};
    RawPadSnapshot raw{};
    raw.buttons = 0xC000u;
    CHECK(EncodeDoa4PadButtons(raw, cfg, high16) == 0xC000u);
  }

  // MidframeTapMirror: short tap latching & checkpoint release.
  {
    MidframeTapMirror mirror;
    mirror.Reset(0u);
    CHECK(mirror.Step(0x1000u) == 0x1000u);
    CHECK(mirror.Step(0u) == 0x1000u);  // short tap remains latched!

    mirror.Reset(0x1000u);
    CHECK(mirror.Step(0u) == 0u);  // already-held button released!
  }

  // Opposite D-pad cancellation (Up 0x0001 vs Down 0x0002, Left 0x0004 vs Right 0x0008).
  {
    CHECK(OppositeDpadMask(0x0001u) == 0x0002u);
    CHECK(OppositeDpadMask(0x0002u) == 0x0001u);
    CHECK(OppositeDpadMask(0x0004u) == 0x0008u);
    CHECK(OppositeDpadMask(0x0008u) == 0x0004u);
    CHECK(OppositeDpadMask(0x1000u) == 0u);

    MidframeTapMirror mirror;
    mirror.Reset(0u);
    CHECK(mirror.Step(0x0004u) == 0x0004u);  // Left latched
    CHECK(mirror.Step(0x0008u) == 0x0008u);  // Right clears latched Left!
    CHECK(mirror.Step(0u) == 0x0008u);       // Right remains latched, Left stays cleared

    mirror.Reset(0u);
    CHECK(mirror.Step(0x0001u) == 0x0001u);  // Up latched
    CHECK(mirror.Step(0x0002u) == 0x0002u);  // Down clears latched Up!
    CHECK(mirror.Step(0u) == 0x0002u);
  }
}

void TestRelaySuggestionBudget() {
  RelaySuggestionBudget budget;
  budget.Reset();

  // Disabled for 0 or >= 2 relay targets (3-4p relayed Tag protection).
  CHECK(!budget.Allow(0, 0));
  CHECK(!budget.Allow(0, 2));
  CHECK(!budget.Allow(0, 3));

  // Burst 3 at t=0 for single relay target.
  CHECK(budget.Allow(0, 1));
  CHECK(budget.Allow(0, 1));
  CHECK(budget.Allow(0, 1));
  CHECK(!budget.Allow(0, 1));  // 4th immediate call rejected

  // Non-monotonic timestamp does not grant tokens.
  CHECK(!budget.Allow(-100000, 1));

  // +40 ms = 1 token at 25/sec.
  CHECK(budget.Allow(40000, 1));
  CHECK(!budget.Allow(40000, 1));

  // Still disabled for >= 2 targets even after full refill.
  CHECK(!budget.Allow(1000000, 2));

  // Reset restores full burst.
  budget.Reset();
  CHECK(budget.Allow(2000000, 1));
  CHECK(budget.Allow(2000000, 1));
  CHECK(budget.Allow(2000000, 1));
  CHECK(!budget.Allow(2000000, 1));
}

void TestRollbackEngineSuggestions() {
  const uint64_t xuids[kMaxParticipants] = {0x1001u, 0x2002u, 0, 0};
  const InputBytes zero_in{};

  // 1. Exact-tick suggestion hit (0 rollback).
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x1122334455667788ull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    CHECK(eng.ConfirmedTick() == 5u);

    eng.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x00001000u, 1u);
    CHECK(eng.Summary().sug_recv == 1u);

    eng.RecordLocalInput(6u, zero_in);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(6u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(pred);
    CHECK(out[1] == MakeInput(0x00001000u, 0u));
    CHECK(eng.Summary().sug_used == 1u);

    eng.OnRemoteInput(match_id, 0x2002u, 6u, MakeInput(0x00001000u, 7u));
    CHECK(!eng.CheckRollback(6u).has_value());
    CHECK(eng.Summary().sug_hit == 1u);
    CHECK(eng.Summary().sug_miss == 0u);
    CHECK(eng.Summary().pred_hits == 1u);
    CHECK(eng.Summary().pred_misses == 0u);
  }

  // 2. Suggestion mismatch triggers normal rollback.
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x2233445566778899ull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 6; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng.OnRemoteSuggestion(mkey, 0x2002u, 7u, 0x00001000u, 1u);
    eng.RecordLocalInput(7u, zero_in);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x00001000u, 0u));

    eng.OnRemoteInput(match_id, 0x2002u, 7u, MakeInput(0x00002000u, 0u));
    const auto plan = eng.CheckRollback(7u);
    CHECK(plan.has_value());
    CHECK(plan->first_resim_tick == 7u);
    CHECK(eng.Summary().sug_miss == 1u);
    CHECK(eng.Summary().pred_misses == 1u);
  }

  // 3. Carry-forward of newer suggestion, cleared once canonical tick arrives.
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x33445566778899AAull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x00004000u, 1u);

    // Predict tick 6 (exact suggestion) and tick 7 (carries forward 0x4000 because last_sug_tick 6 > last_confirmed_tick 5).
    eng.RecordLocalInput(6u, zero_in);
    eng.RecordLocalInput(7u, zero_in);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(6u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x00004000u, 0u));
    CHECK(eng.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x00004000u, 0u));
    CHECK(eng.Summary().sug_used == 2u);

    // Once canonical tick 6 arrives (0x4000), last_confirmed_tick == 6 == last_sug_tick; predicting tick 7
    // (or re-predicting after a rollback) falls back to last_confirmed_bytes with used_from_sug == false.
    eng.OnRemoteInput(match_id, 0x2002u, 6u, MakeInput(0x00004000u, 0u));
    CHECK(eng.Summary().sug_hit == 1u);
    // Re-predict tick 7 via a second engine or after clearing/resim; use a clean sub-check for direct fallback:
    RollbackEngine eng2;
    eng2.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng2.RecordLocalInput(t, zero_in);
      eng2.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng2.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x00004000u, 1u);
    eng2.OnRemoteInput(match_id, 0x2002u, 6u, MakeInput(0x00004000u, 0u));
    eng2.RecordLocalInput(7u, zero_in);
    CHECK(eng2.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x00004000u, 0u));
    CHECK(eng2.Summary().sug_used == 0u);  // used_from_sug == false (last_confirmed_bytes fallback)
  }

  // 4. Guards (spoofing, wrong match_key, seq ordering, stale & wraparound ticks, reset).
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x445566778899AABBull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    // Out-of-order canonical tick 7 arrives (confirmed_tick_ stays 5, last_confirmed_tick == 7).
    eng.OnRemoteInput(match_id, 0x2002u, 7u, MakeInput(0x00000001u, 0u));
    CHECK(eng.ConfirmedTick() == 5u);
    CHECK(eng.ParticipantMaxRemoteFrame(1u) == 7u);

    // Reject wrong match_key, local xuid, unknown xuid, seq==0, stale ticks, far ticks, already has_real.
    eng.OnRemoteSuggestion(mkey ^ 1u, 0x2002u, 6u, 0x10u, 1u);
    eng.OnRemoteSuggestion(mkey, 0x1001u, 6u, 0x10u, 1u);
    eng.OnRemoteSuggestion(mkey, 0x9999u, 6u, 0x10u, 1u);
    eng.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x10u, 0u);
    eng.OnRemoteSuggestion(mkey, 0x2002u, 5u, 0x10u, 1u);  // <= confirmed_tick_
    eng.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x10u, 1u);  // <= last_confirmed_tick (7)
    eng.OnRemoteSuggestion(mkey, 0x2002u, 7u, 0x10u, 1u);  // already has_real & <= last_confirmed_tick
    eng.OnRemoteSuggestion(mkey, 0x2002u, 5u + kHistoryTicks / 2u + 1u, 0x10u, 1u);
    CHECK(eng.Summary().sug_recv == 0u);
    CHECK(eng.ConfirmedTick() == 5u);
    CHECK(eng.ParticipantMaxRemoteFrame(1u) == 7u);

    // Valid tick 8, seq 2; then out-of-order seq 1 and duplicate seq 2 are rejected; seq 3 overwrites.
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x0000AAAAu, 2u);
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x0000BBBBu, 1u);
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x0000CCCCu, 2u);
    CHECK(eng.Summary().sug_recv == 1u);
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x0000DDDDu, 3u);
    CHECK(eng.Summary().sug_recv == 2u);
    // Suggestion must never modify ConfirmedTick or ParticipantMaxRemoteFrame.
    CHECK(eng.ConfirmedTick() == 5u);
    CHECK(eng.ParticipantMaxRemoteFrame(1u) == 7u);

    // Already has_real at tick 6 (even if last_confirmed_tick were somehow < 6, verify has_real guard explicitly):
    RollbackEngine eng_real;
    eng_real.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    eng_real.OnRemoteInput(match_id, 0x2002u, 6u, MakeInput(0x22u));
    eng_real.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x33u, 1u);
    CHECK(eng_real.Summary().sug_recv == 0u);

    // Verify seq 3 value (0xDDDD) is what PrepareTickInputs uses for tick 8.
    eng.RecordLocalInput(6u, zero_in);
    eng.OnRemoteInput(match_id, 0x2002u, 6u, zero_in);
    eng.RecordLocalInput(7u, zero_in);
    eng.RecordLocalInput(8u, zero_in);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(8u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x0000DDDDu, 0u));

    // Ring wraparound: suggestion stored at tick 10 is NOT read when predicting tick 10 + 128 = 138.
    RollbackEngine eng_wrap;
    eng_wrap.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng_wrap.RecordLocalInput(t, zero_in);
      eng_wrap.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng_wrap.OnRemoteSuggestion(mkey, 0x2002u, 10u, 0x0000EEEEu, 1u);
    for (uint32_t t = 6; t <= 137; ++t) {
      eng_wrap.RecordLocalInput(t, zero_in);
      eng_wrap.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    CHECK(eng_wrap.ConfirmedTick() == 137u);
    eng_wrap.RecordLocalInput(138u, zero_in);
    CHECK(eng_wrap.PrepareTickInputs(138u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == zero_in);
    CHECK(eng_wrap.Summary().sug_used == 0u);

    // Match reset clears last_sug_* so a new match does not carry forward an older suggestion.
    const uint64_t match_id2 = 0x5566778899AABBCCull;
    const uint32_t mkey2 = SuggestionMatchKey(match_id2);
    eng.SyncMatch(match_id2, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id2, 0x2002u, t, zero_in);
    }
    eng.OnRemoteSuggestion(mkey2, 0x2002u, 6u, 0x00007777u, 1u);
    const uint64_t match_id3 = 0x66778899AABBCCDDull;
    eng.SyncMatch(match_id3, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id3, 0x2002u, t, zero_in);
    }
    eng.RecordLocalInput(7u, zero_in);
    CHECK(eng.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == zero_in);
    CHECK(eng.Summary().sug_used == 0u);
  }

  // 5. Approach A non-rollback invariant + sug_late_diff.
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x778899AABBCCDDEEull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 7; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng.RecordLocalInput(8u, zero_in);
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    CHECK(eng.PrepareTickInputs(8u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == zero_in);

    // Late disagreeing suggestion -> increments sug_late_diff, NEVER triggers rollback.
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x00008000u, 1u);
    CHECK(!eng.CheckRollback(8u).has_value());
    CHECK(!eng.HasPendingMisprediction());
    CHECK(eng.Summary().sug_late_diff == 1u);

    // Same-buttons late suggestion does NOT increment sug_late_diff.
    eng.OnRemoteSuggestion(mkey, 0x2002u, 8u, 0x00000000u, 2u);
    CHECK(!eng.CheckRollback(8u).has_value());
    CHECK(eng.Summary().sug_late_diff == 1u);
  }

  // 6. Re-sim preservation.
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x8899AABBCCDDEEFFull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 6; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng.OnRemoteSuggestion(mkey, 0x2002u, 9u, 0x00003000u, 1u);

    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    for (uint32_t t = 7; t <= 9; ++t) {
      eng.RecordLocalInput(t, zero_in);
      CHECK(eng.PrepareTickInputs(t, true, out, &pred) == StepDecision::kAdvancePredicted);
    }
    CHECK(eng.Summary().sug_used == 1u);  // tick 9 used exact suggestion

    // Canonical tick 7 mispredicts -> BeginResim 7..9.
    eng.OnRemoteInput(match_id, 0x2002u, 7u, MakeInput(0x00000010u));
    const auto plan = eng.CheckRollback(9u);
    CHECK(plan.has_value());
    CHECK(plan->first_resim_tick == 7u);
    CHECK(plan->target_tick == 9u);
    eng.BeginResim(*plan);

    CHECK(eng.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvanceReal);
    eng.CompleteResimTick();
    CHECK(eng.PrepareTickInputs(8u, true, out, &pred) == StepDecision::kAdvancePredicted);
    eng.CompleteResimTick();
    CHECK(eng.PrepareTickInputs(9u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x00003000u, 0u));
    CHECK(eng.Summary().sug_used == 1u);  // L2: tick 9 already counted on live pass (no double-count on re-sim)
    eng.CompleteResimTick();
    CHECK(!eng.ResimActive());

    eng.OnRemoteInput(match_id, 0x2002u, 9u, MakeInput(0x00003000u));
    CHECK(eng.Summary().sug_hit == 1u);
  }

  // 7. Telemetry formatting + NoteSuggestionsSent + TakeMeterDelta.
  {
    RollbackEngine eng;
    const uint64_t match_id = 0x99AABBCCDDEEFF00ull;
    const uint32_t mkey = SuggestionMatchKey(match_id);
    eng.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng.RecordLocalInput(t, zero_in);
      eng.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }

    // All suggestion counters 0 -> sug= omitted from both MeterLine and SummaryLine.
    RollbackEngine inactive_eng;
    inactive_eng.NoteSuggestionsSent(5u);
    CHECK(inactive_eng.Summary().sug_sent == 0u);
    const MeterDelta empty_delta = eng.TakeMeterDelta();
    const std::string empty_meter = MeterLine(match_id, 1u, 8u, empty_delta, 0.0f, 16667);
    const std::string empty_summary = SummaryLine(eng.Summary());
    CHECK(empty_meter.find("sug=") == std::string::npos);
    CHECK(empty_summary.find("sug=") == std::string::npos);

    // Produce sug_sent=3, sug_recv=2, sug_used=2, sug_hit=1, sug_miss=1, sug_late_diff=1.
    std::array<InputBytes, kMaxParticipants> out{};
    bool pred = false;
    RollbackEngine eng_tel;
    eng_tel.SyncMatch(match_id, 3u, 2u, xuids, 0u, /*delay=*/1u, /*window=*/8u);
    for (uint32_t t = 1; t <= 5; ++t) {
      eng_tel.RecordLocalInput(t, zero_in);
      eng_tel.OnRemoteInput(match_id, 0x2002u, t, zero_in);
    }
    eng_tel.NoteSuggestionsSent(3u);

    // Tick 6: recv #1, used #1, hit #1.
    eng_tel.OnRemoteSuggestion(mkey, 0x2002u, 6u, 0x1000u, 1u);
    eng_tel.RecordLocalInput(6u, zero_in);
    CHECK(eng_tel.PrepareTickInputs(6u, true, out, &pred) == StepDecision::kAdvancePredicted);
    eng_tel.OnRemoteInput(match_id, 0x2002u, 6u, MakeInput(0x1000u));

    // Tick 7: predicted without sug (fallback 0x1000), then late recv #2 (0x2000) -> late_diff #1.
    eng_tel.RecordLocalInput(7u, zero_in);
    CHECK(eng_tel.PrepareTickInputs(7u, true, out, &pred) == StepDecision::kAdvancePredicted);
    eng_tel.OnRemoteSuggestion(mkey, 0x2002u, 7u, 0x2000u, 1u);

    // Tick 8: carries forward tick 7's suggestion (last_sug_tick 7 > last_confirmed_tick 6) -> used #2 -> canonical 0x3000 -> miss #1.
    eng_tel.RecordLocalInput(8u, zero_in);
    CHECK(eng_tel.PrepareTickInputs(8u, true, out, &pred) == StepDecision::kAdvancePredicted);
    CHECK(out[1] == MakeInput(0x2000u, 0u));
    eng_tel.OnRemoteInput(match_id, 0x2002u, 8u, MakeInput(0x3000u));

    const MeterDelta d = eng_tel.TakeMeterDelta();
    CHECK(d.sug_sent == 3u && d.sug_recv == 2u && d.sug_used == 2u && d.sug_hit == 1u && d.sug_miss == 1u &&
          d.sug_late_diff == 1u);
    const std::string meter = MeterLine(match_id, 1u, 8u, d, 0.0f, 16667);
    const std::string summary = SummaryLine(eng_tel.Summary());
    CHECK(meter.find(" sug=3/2/2(1/1,late=1)") != std::string::npos);
    CHECK(summary.find(" sug=3/2/2(1/1,late=1)") != std::string::npos);

    // TakeMeterDelta reset meter_ to 0.
    const MeterDelta zero_d = eng_tel.TakeMeterDelta();
    CHECK(zero_d.sug_sent == 0u && zero_d.sug_recv == 0u && zero_d.sug_used == 0u && zero_d.sug_hit == 0u &&
          zero_d.sug_miss == 0u && zero_d.sug_late_diff == 0u);
    CHECK(MeterLine(match_id, 1u, 8u, zero_d, 0.0f, 16667).find("sug=") == std::string::npos);
  }
}

void TestComputeMidframePollWindow() {
  constexpr int64_t kOffsetsUs[3] = {4500, 8500, 12000};

  // Normal 60 Hz (last_pace_us = 16667 and 0): arms and permits all 3 checkpoints with >= 4.5 ms buffer.
  for (const int pace_us : {16667, 0}) {
    const int64_t wake_us = 1000000;
    const int64_t arm_us = wake_us + 500;
    const MidframePollWindow win = ComputeMidframePollWindow(wake_us, arm_us, pace_us);
    CHECK(win.arm);
    CHECK(win.anchor_us == wake_us);
    CHECK(win.window_end_us == wake_us + 12167);
    const int64_t next_frame_us = win.anchor_us + 16667;
    for (const int64_t off : kOffsetsUs) {
      const int64_t cp_us = win.anchor_us + off;
      CHECK(cp_us > arm_us + 1000);
      CHECK(cp_us <= win.window_end_us);
      CHECK(next_frame_us - cp_us >= 4500);
    }
  }

  // 62.5 Hz catch-up (last_pace_us = 16000): window_end = anchor + 11500 (permits 4500/8500, excludes 12000).
  {
    const int64_t wake_us = 2000000;
    const int64_t arm_us = wake_us + 500;
    const MidframePollWindow win = ComputeMidframePollWindow(wake_us, arm_us, 16000);
    CHECK(win.arm);
    CHECK(win.anchor_us == wake_us);
    CHECK(win.window_end_us == wake_us + 11500);
    CHECK(win.anchor_us + kOffsetsUs[0] > arm_us + 1000);
    CHECK(win.anchor_us + kOffsetsUs[0] <= win.window_end_us);
    CHECK(win.anchor_us + kOffsetsUs[1] > arm_us + 1000);
    CHECK(win.anchor_us + kOffsetsUs[1] <= win.window_end_us);
    CHECK(win.anchor_us + kOffsetsUs[2] > win.window_end_us);
  }

  // Single-frame overrun skips arming, and the next normal frame after a 33 ms hitch immediately recovers.
  {
    const int64_t wake_us = 3000000;
    const MidframePollWindow skip = ComputeMidframePollWindow(wake_us, wake_us + 12000, 16667);
    CHECK(!skip.arm);
    CHECK(skip.anchor_us == 0);
    CHECK(skip.window_end_us == 0);

    const int64_t next_wake_us = wake_us + 33000;
    const MidframePollWindow rec = ComputeMidframePollWindow(next_wake_us, next_wake_us + 500, 16667);
    CHECK(rec.arm);
    CHECK(rec.anchor_us == next_wake_us);
    CHECK(rec.window_end_us == next_wake_us + 12167);
  }

  // 59.94 Hz (1,000 consecutive frames spaced by 16683 us): remains armed on frame 1000 with zero drift.
  {
    int64_t wake_us = 4000000;
    for (int frame = 1; frame <= 1000; ++frame) {
      const int64_t arm_us = wake_us + 500;
      const MidframePollWindow win = ComputeMidframePollWindow(wake_us, arm_us, 16667);
      CHECK(win.arm);
      CHECK(win.anchor_us == wake_us);
      CHECK(win.window_end_us == wake_us + 12167);
      wake_us += 16683;
    }
  }
}

void TestSceneFramePaceAndLeadTransition() {
  // 1) Synced peers with +/-1 frame lead mismatch (e.g. 0.4.53 lead=4 vs 0.4.52 lead=3 at 53 ms RTT -> 1.59f one-way):
  //    Peer A sees max_remote_frame = 100 + 3 - 2 = 101 -> est = 97 -> raw_ahead = 100 - 97 - 1.59 = +1.41? Wait:
  //    Exact continuous sync: max_remote_frame = local_tick + 3 - 1.59 = 101.41 -> integer 101 or 102 (avg 101.41):
  //    ahead_A = 100 - (101.41 - 4) - 1.59 = +1.00f; ahead_B = -1.00f.
  //    Both stay inside the (-1.25f, +1.25f) scene deadband -> exact 16667 us (zero artificial skew!).
  {
    float ema_a = 1.00f;
    const PeerPaceSample p_a{102u, 53u};  // raw_ahead = 100 - (102 - 4) - 1.59 = +0.41
    CHECK(ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&p_a, 1), 4u, &ema_a) == 16667);
    float ema_hi = 1.10f;
    const PeerPaceSample p_hi{101u, 53u};  // raw_ahead = 100 - (101 - 4) - 1.59 = +1.41 -> ema = 1.146 < 1.25
    CHECK(ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&p_hi, 1), 4u, &ema_hi) == 16667);
    float ema_lo = -1.00f;
    const PeerPaceSample p_lo{103u, 53u};  // raw_ahead = 100 - (103 - 4) - 1.59 = -0.59 -> inside deadband
    CHECK(ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&p_lo, 1), 4u, &ema_lo) == 16667);
  }

  // 2) Aquarium 53 ms round-reset hitch: Peer B hitches 2.2 frames behind -> Peer A brakes gently, Peer B catches up.
  {
    float ema_a = 2.0f;
    const PeerPaceSample p_behind{100u, 53u};  // raw_ahead = 100 - (100 - 4) - 1.59 = +2.41
    const int pace_a = ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&p_behind, 1), 4u, &ema_a);
    CHECK(pace_a > 16667 && pace_a <= 17167);

    float ema_b = -2.0f;
    const PeerPaceSample p_ahead{105u, 53u};  // raw_ahead = 100 - (105 - 4) - 1.59 = -2.59
    const int pace_b = ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&p_ahead, 1), 4u, &ema_b);
    CHECK(pace_b == 16000);
  }

  // 3) Missing RTT holds 16667 without corrupting EMA; max_remote_frame == 0 returns 0.
  {
    float ema = 0.5f;
    const PeerPaceSample no_rtt{102u, std::nullopt};
    CHECK(ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&no_rtt, 1), 4u, &ema) == 16667);
    CHECK(ema == 0.5f);
    const PeerPaceSample zero_frame{0u, 53u};
    CHECK(ComputeSceneFramePaceUs(100u, std::span<const PeerPaceSample>(&zero_frame, 1), 4u, &ema) == 0);
  }

  // 4) PaceLeadTracker: fresh start is immediately ready; dropping lead 4 -> 1 at 53 ms RTT resets ema & settles for
  //    (4 - 1) + ceil(53/33) + 1 = 6 ticks; rising lead 1 -> 4 settles for ceil(53/33) + 1 = 3 ticks; Reset() clears.
  {
    PaceLeadTracker tr;
    float ema = 1.25f;
    CHECK(!tr.Step(/*pace_lead=*/4u, /*rtt_ms=*/53u, &ema));
    CHECK(ema == 1.25f);  // steady first tick does not clobber
    CHECK(!tr.Step(4u, 53u, &ema));

    // Intro -> FIGHT! (4 -> 1): settles 6 ticks and zeroes ema.
    int settled = 0;
    for (int k = 0; k < 10; ++k) {
      if (tr.Step(1u, 53u, &ema)) {
        ++settled;
        CHECK(ema == 0.0f);
      } else {
        break;
      }
    }
    CHECK(settled == 6);
    CHECK(!tr.Step(1u, 53u, &ema));

    // FIGHT! -> KO! (1 -> 4): settles 3 ticks and zeroes ema.
    ema = -0.9f;
    settled = 0;
    for (int k = 0; k < 10; ++k) {
      if (tr.Step(4u, 53u, &ema)) {
        ++settled;
        CHECK(ema == 0.0f);
      } else {
        break;
      }
    }
    CHECK(settled == 3);
    CHECK(!tr.Step(4u, 53u, &ema));

    // Reset allows starting fresh at a different lead with zero settle hold.
    tr.Reset();
    ema = 0.25f;
    CHECK(!tr.Step(2u, 53u, &ema));
    CHECK(ema == 0.25f);
  }
}

void TestSuggestionRingScanAndOncePerTickUsed() {
  constexpr uint64_t kMatchId = 0xCAFEBABE12345678ull;
  const uint32_t kKey = SuggestionMatchKey(kMatchId);
  const uint64_t xuids[kMaxParticipants] = {0x1111ull, 0x2222ull, 0, 0};

  // L1: An out-of-order suggestion for tick t+1 (tick 8) must NOT hide a usable earlier
  //     suggestion for tick t-1 (tick 6) when predicting tick 7.
  {
    RollbackEngine eng;
    (void)eng.SyncMatch(kMatchId, 3u, 2u, xuids, 0u, 1u, 8u);
    InputBytes neutral{};
    for (uint32_t t = 1u; t <= 5u; ++t) {
      eng.RecordLocalInput(t, neutral);
      eng.OnRemoteInput(kMatchId, xuids[1], t, neutral);
    }
    eng.RecordLocalInput(6u, neutral);
    eng.RecordLocalInput(7u, neutral);
    eng.RecordLocalInput(8u, neutral);

    eng.OnRemoteSuggestion(kKey, xuids[1], 6u, 0x4000u, 1u);
    eng.OnRemoteSuggestion(kKey, xuids[1], 8u, 0x9000u, 1u);  // out-of-order tick t+1

    std::array<InputBytes, kMaxParticipants> inputs{};
    bool used_pred = false;
    CHECK(eng.PrepareTickInputs(7u, true, inputs, &used_pred) == StepDecision::kAdvancePredicted);
    CHECK(used_pred);
    CHECK(inputs[1][0] == 0x00u && inputs[1][1] == 0x00u && inputs[1][2] == 0x40u &&
          inputs[1][3] == 0x00u);
    CHECK(eng.Summary().sug_used == 1u);
  }

  // L2: Tick 9 predicted from a suggestion on live pass AND again on re-sim counts sug_used ONCE
  //     (so sug_used == sug_hit + sug_miss).
  {
    RollbackEngine eng;
    (void)eng.SyncMatch(kMatchId, 3u, 2u, xuids, 0u, 1u, 8u);
    InputBytes neutral{};
    for (uint32_t t = 1u; t <= 6u; ++t) {
      eng.RecordLocalInput(t, neutral);
      eng.OnRemoteInput(kMatchId, xuids[1], t, neutral);
    }
    for (uint32_t t = 7u; t <= 9u; ++t) {
      eng.RecordLocalInput(t, neutral);
    }
    eng.OnRemoteSuggestion(kKey, xuids[1], 9u, 0x3000u, 1u);

    std::array<InputBytes, kMaxParticipants> inputs{};
    bool used_pred = false;
    CHECK(eng.PrepareTickInputs(7u, true, inputs, &used_pred) == StepDecision::kAdvancePredicted);
    CHECK(eng.PrepareTickInputs(8u, true, inputs, &used_pred) == StepDecision::kAdvancePredicted);
    CHECK(eng.PrepareTickInputs(9u, true, inputs, &used_pred) == StepDecision::kAdvancePredicted);
    CHECK(eng.Summary().sug_used == 1u);

    // Trigger rollback on tick 7 (canonical != neutral).
    InputBytes miss_7{};
    miss_7[2] = 0x10u;
    eng.OnRemoteInput(kMatchId, xuids[1], 7u, miss_7);
    const auto plan = eng.CheckRollback(9u);
    CHECK(plan.has_value());
    eng.BeginResim(*plan);
    while (eng.ResimActive()) {
      const uint32_t rt = eng.ResimNextTick();
      (void)eng.PrepareTickInputs(rt, true, inputs, &used_pred);
      eng.CompleteResimTick();
    }
    // Re-sim of tick 9 used suggestion 0x3000 again, but sug_used must NOT double-count.
    CHECK(inputs[1][2] == 0x30u);
    CHECK(eng.Summary().sug_used == 1u);

    InputBytes canon_9{};
    canon_9[2] = 0x30u;
    eng.OnRemoteInput(kMatchId, xuids[1], 9u, canon_9);
    CHECK(eng.Summary().sug_hit == 1u);
    CHECK(eng.Summary().sug_miss == 0u);
    CHECK(eng.Summary().sug_used == eng.Summary().sug_hit + eng.Summary().sug_miss);
  }
}

}  // namespace

int main() {
  TestSyncMatchAndCutKeys();
  TestPredictionHitAndMispredictionRollback();
  TestLateInputKeepsNewerSlot();
  TestWindowCapAndResendHistory128();
  TestFourPlayerTagConfirmedTick();
  TestFramePaceAndRbCapWire();
  TestPhaseLockedPaceDeadline();
  TestProactiveResendGapVsStallAndCooldown();
  TestHasAllRemoteReal();
  TestDelay1InitialTickConfirmed();
  TestGetRealInputPreservedAfterRollback();
  TestResimConfirmedCutPruning();
  TestProactiveResendRequestAndCooldown();
  TestOutOfOrderPacketEnforcesWindowCap();
  TestAnalogFloatJitterDoesNotMispredict();
  TestLiveSfxTickRollbackDedup();
  TestPrepareTickInputsStallsWhenMispredictionPending();
  TestLoadRefusedClearsStalePredictionsAcrossRoundBoundary();
  TestUndoneKnockoutKeepsPredictedMarkers();
  TestUndoneKnockoutKeepsPendingMisprediction();
  TestRefusedLoadHoldsTheTickUntilItLoads();
  TestRefusedLoadGivesUpAtTheLimit();
  TestRefusedLoadLimitIsNotExtended();
  TestLostCutGivesUpAtOnce();
  TestRefusedLoadHoldEndsWithTheMatch();
  TestLoadRefuserPicksAttempts();
  TestZeroDelayRollbackAndPacing();
  TestLocalSendSpan();
  TestSentInputsAreKept();
  TestSentInputsAnswerAfterTheEnd();
  TestSentInputsReachAResetEngine();
  TestLeadModelPlaysTheSameInputs();
  TestLeadModelSpeed();
  TestPerPeerFramePaceMixedPingTag();
  TestStallResendRangeCooldownAndDiag();
  TestProactiveResendDoesNotStarveStallBurst();
  TestTrailingHeadSlowFpsSuppressesResends();
  TestCatchupVblankRateAndPhaseConvergence();
  TestRbCapFlagsAndSuggestionWire();
  TestEncodeDoa4PadButtonsAndTapMirror();
  TestRelaySuggestionBudget();
  TestRollbackEngineSuggestions();
  TestComputeMidframePollWindow();
  TestSceneFramePaceAndLeadTransition();
  TestSuggestionRingScanAndOncePerTickUsed();
  std::printf("lead model: %u of 200 matches ended armed, %u of 200 differ when sent inputs are not kept\n", g_armed,
              g_unprotected);
  std::printf("lead model, 30%% loss: %u of 200 needed an answer after the end, %u of 200 hang without it\n", g_answered,
              g_hangs);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
