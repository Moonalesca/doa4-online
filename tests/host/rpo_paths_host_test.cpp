// Host test for the per-member path state of the room carrier (src/retail/rpo_paths.h, rpo_paths.cpp; real online
// plan Task 24, split 24a, rulings F1-F4, F9, F15). Built and run by run_rpo_paths_test.bat. Pure: no socket, no file,
// no clock (every time is a fake now passed in).
//
// Each check has a name; the wrong implementation a block excludes is named at the block.

#include "../../src/retail/rpo_paths.h"

#include <cstdint>
#include <cstdio>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(name, cond)                                                   \
  do {                                                                      \
    ++g_checks;                                                             \
    if (!(cond)) {                                                          \
      std::printf("FAIL %s (line %d): %s\n", name, __LINE__, #cond);        \
      std::fflush(stdout);                                                  \
      ++g_failures;                                                         \
    }                                                                       \
  } while (0)

using namespace doa4::rpo;
using Endpoint = doa4::np::rules::Endpoint;

static Endpoint E(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint16_t port) {
  Endpoint e;
  e.ip = {a, b, c, d};
  e.port = port;
  return e;
}

static const Endpoint kEp1 = E(8, 8, 8, 8, 7240);
static const Endpoint kEp2 = E(8, 8, 4, 4, 7241);

// Calls ShouldProbeDirect at every ms of [from, from + span) and OnDirectProbeSent whenever it is true; returns the
// offsets (now - from) of the trues.
static std::vector<uint32_t> Drive(PathState& p, uint32_t from, uint32_t span) {
  std::vector<uint32_t> out;
  for (uint32_t t = 0; t < span; ++t) {
    const uint32_t now = from + t;
    if (p.ShouldProbeDirect(now)) {
      out.push_back(t);
      p.OnDirectProbeSent(now);
    }
  }
  return out;
}

// A PathState introduced (usable) at `at` with answers at a1, a2, a3: switched to kDirect at a3.
static PathState Switched(uint32_t at, uint32_t a1, uint32_t a2, uint32_t a3) {
  PathState p;
  p.OnIntroduced(kEp1, true, at);
  p.OnDirectAnswer(a1);
  p.OnDirectAnswer(a2);
  p.OnDirectAnswer(a3);
  return p;
}

static void EndpointRule() {
  // Wrong versions: a list without 255.255.255.255 / 240.0.0.0/4 (F9); port 0 ignored; 172.16.0.0/12 read as /16 or
  // /8; allow_private also opening link-local, multicast, 0.0.0.0, 240/4 or port 0.
  const uint16_t P = 7240;
  CHECK("endpoint: plan 10.0.0.5 unusable", !EndpointUsable(E(10, 0, 0, 5, P), false));
  CHECK("endpoint: plan 192.168.1.9 unusable", !EndpointUsable(E(192, 168, 1, 9, P), false));
  CHECK("endpoint: plan 127.0.0.1 unusable", !EndpointUsable(E(127, 0, 0, 1, P), false));
  CHECK("endpoint: plan 169.254.1.1 unusable", !EndpointUsable(E(169, 254, 1, 1, P), false));
  CHECK("endpoint: plan 224.0.0.1 unusable", !EndpointUsable(E(224, 0, 0, 1, P), false));
  CHECK("endpoint: plan 0.0.0.0 unusable", !EndpointUsable(E(0, 0, 0, 0, P), false));
  CHECK("endpoint: plan 8.8.8.8 usable", EndpointUsable(E(8, 8, 8, 8, P), false));
  CHECK("endpoint: F9 255.255.255.255 unusable", !EndpointUsable(E(255, 255, 255, 255, P), false));
  CHECK("endpoint: F9 240.0.0.1 unusable", !EndpointUsable(E(240, 0, 0, 1, P), false));
  CHECK("endpoint: F9 8.8.8.8 port 0 unusable", !EndpointUsable(E(8, 8, 8, 8, 0), false));
  CHECK("endpoint: 172.15.255.255 usable", EndpointUsable(E(172, 15, 255, 255, P), false));
  CHECK("endpoint: 172.16.0.1 unusable", !EndpointUsable(E(172, 16, 0, 1, P), false));
  CHECK("endpoint: 172.31.255.255 unusable", !EndpointUsable(E(172, 31, 255, 255, P), false));
  CHECK("endpoint: 172.32.0.1 usable", EndpointUsable(E(172, 32, 0, 1, P), false));
  CHECK("endpoint: 223.255.255.255 usable", EndpointUsable(E(223, 255, 255, 255, P), false));
  // allow_private
  CHECK("endpoint private: 127.0.0.1 usable", EndpointUsable(E(127, 0, 0, 1, P), true));
  CHECK("endpoint private: 10.0.0.5 usable", EndpointUsable(E(10, 0, 0, 5, P), true));
  CHECK("endpoint private: 192.168.1.9 usable", EndpointUsable(E(192, 168, 1, 9, P), true));
  CHECK("endpoint private: 172.16.0.1 usable", EndpointUsable(E(172, 16, 0, 1, P), true));
  CHECK("endpoint private: 169.254.1.1 unusable", !EndpointUsable(E(169, 254, 1, 1, P), true));
  CHECK("endpoint private: 224.0.0.1 unusable", !EndpointUsable(E(224, 0, 0, 1, P), true));
  CHECK("endpoint private: 0.0.0.0 unusable", !EndpointUsable(E(0, 0, 0, 0, P), true));
  CHECK("endpoint private: 240.0.0.1 unusable", !EndpointUsable(E(240, 0, 0, 1, P), true));
  CHECK("endpoint private: port 0 unusable (127.0.0.1, 8.8.8.8)",
        !EndpointUsable(E(127, 0, 0, 1, 0), true) && !EndpointUsable(E(8, 8, 8, 8, 0), true));
}

static void Constants() {
  CHECK("constants: PathState values",
        PathState::kFastEveryMs == 250 && PathState::kFastForMs == 10000 && PathState::kSlowEveryMs == 5000 &&
            PathState::kBurst == 3 && PathState::kBurstGapMs == 250 && PathState::kSwitchAnswers == 3 &&
            PathState::kSwitchWithinMs == 2000 && PathState::kSilenceMs == 1500);
  CHECK("constants: caps", kDirectCapPerMember == 4 && kDirectCapTotal == 32 && kDirectCapWindowMs == 1000);
}

static void BeforeIntroduction() {
  PathState p;
  CHECK("intro: before any, kRelay", p.Current() == Path::kRelay);
  CHECK("intro: before any, EndpointUsable false and endpoint() empty",
        !p.EndpointUsable() && p.endpoint() == Endpoint{});
  CHECK("intro: before any, no probe in 0..29,999", Drive(p, 0, 30000).empty());
  // Wrong version: an answer recorded without an anchor.
  p.OnDirectAnswer(0);
  p.OnDirectAnswer(250);
  p.OnDirectAnswer(500);
  CHECK("intro: answers before any introduction never switch (no anchor)",
        p.Current() == Path::kRelay && p.Switches() == 0);
  // ... and are not kept for later: a usable introduction then one answer does not switch.
  p.OnIntroduced(kEp1, true, 600);
  p.OnDirectAnswer(700);
  CHECK("intro: answers before the introduction are not fresh after it", p.Current() == Path::kRelay);
}

static void UnusableIntroduction() {
  // Wrong versions: probing an unusable endpoint; switching to kDirect toward it.
  PathState p;
  p.OnIntroduced(E(10, 0, 0, 5, 7240), false, 0);
  CHECK("intro unusable: verdict and endpoint kept", !p.EndpointUsable() && p.endpoint() == E(10, 0, 0, 5, 7240));
  CHECK("intro unusable: no probe in 0..29,999", Drive(p, 0, 30000).empty());
  p.OnDirectAnswer(30000);
  p.OnDirectAnswer(30250);
  p.OnDirectAnswer(30500);
  CHECK("intro unusable: answers do not switch", p.Current() == Path::kRelay && p.Switches() == 0);
  // A later usable introduction anchors the fast phase at its now.
  p.OnIntroduced(kEp1, true, 31000);
  CHECK("intro unusable then usable: probe due at the introduction", p.ShouldProbeDirect(31000));
  CHECK("intro unusable then usable: EndpointUsable true", p.EndpointUsable() && p.endpoint() == kEp1);
}

static void SameMembersTwice() {
  {  // kDirect stays kDirect. Wrong version: any OnIntroduced resets (m7).
    PathState p = Switched(0, 0, 250, 500);
    CHECK("same MEMBERS kDirect: precondition kDirect", p.Current() == Path::kDirect && p.Switches() == 1);
    p.OnIntroduced(kEp1, true, 700);
    CHECK("same MEMBERS kDirect: stays kDirect, counts unchanged",
          p.Current() == Path::kDirect && p.Switches() == 1 && p.FallBacks() == 0);
    // ... and the silence timer is not moved by it: L is still the answer at 500.
    p.OnTick(1999);
    CHECK("same MEMBERS kDirect: silence still from 500 (1999 kDirect)", p.Current() == Path::kDirect);
    p.OnTick(2000);
    CHECK("same MEMBERS kDirect: silence still from 500 (2000 kRelay)", p.Current() == Path::kRelay);
  }
  {  // kRelay keeps its anchor, its sent slot and its answers.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectProbeSent(0);
    p.OnDirectProbeSent(250);
    p.OnDirectProbeSent(500);
    p.OnDirectAnswer(100);
    p.OnDirectAnswer(300);
    p.OnIntroduced(kEp1, true, 600);
    CHECK("same MEMBERS kRelay: anchor and sent slot kept (600 not due)", !p.ShouldProbeDirect(600));
    CHECK("same MEMBERS kRelay: next slot 750 (749 no, 750 yes)", !p.ShouldProbeDirect(749) && p.ShouldProbeDirect(750));
    p.OnDirectAnswer(650);  // 100, 300, 650: span 550
    CHECK("same MEMBERS kRelay: answers kept (third switches)", p.Current() == Path::kDirect && p.Switches() == 1);
  }
}

static void ChangedIntroduction() {
  {  // A changed endpoint while kDirect. Wrong versions: kDirect kept; no fall-back counted; answers kept; the fast
     // phase not re-anchored at that now.
    PathState p = Switched(0, 0, 250, 500);
    p.OnIntroduced(kEp2, true, 1234);
    CHECK("changed endpoint kDirect: kRelay", p.Current() == Path::kRelay);
    CHECK("changed endpoint kDirect: FallBacks 1, Switches 1", p.FallBacks() == 1 && p.Switches() == 1);
    CHECK("changed endpoint kDirect: the new endpoint", p.endpoint() == kEp2 && p.EndpointUsable());
    const std::vector<uint32_t> got = Drive(p, 1234, 1000);
    CHECK("changed endpoint kDirect: fast phase anchored at 1234 (trues at +0, +250, +500, +750)",
          got == std::vector<uint32_t>({0, 250, 500, 750}));
    p.OnDirectAnswer(2240);  // with 250 and 500 kept: span 1990, a wrong switch
    CHECK("changed endpoint kDirect: earlier answers forgotten (one fresh answer, kRelay)",
          p.Current() == Path::kRelay);
  }
  {  // Only the verdict changes (same endpoint, usable -> unusable) while kDirect.
    PathState p = Switched(0, 0, 250, 500);
    p.OnIntroduced(kEp1, false, 800);
    CHECK("changed verdict kDirect: kRelay, FallBacks 1", p.Current() == Path::kRelay && p.FallBacks() == 1);
    CHECK("changed verdict kDirect: EndpointUsable false", !p.EndpointUsable());
    CHECK("changed verdict kDirect: no probe after it", Drive(p, 800, 30000).empty());
  }
  {  // Changed endpoint while kRelay: no fall-back counted.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectProbeSent(0);  // under the old anchor nothing is due again before 250
    p.OnIntroduced(kEp2, true, 100);
    CHECK("changed endpoint kRelay: no fall-back counted", p.FallBacks() == 0 && p.Current() == Path::kRelay);
    CHECK("changed endpoint kRelay: re-anchored at 100", p.ShouldProbeDirect(100));
  }
}

static void Schedule() {
  // Wrong versions: slow phase as one probe per 5 s (m4); slow slots measured from the last send (m5); the fast
  // phase 11 s or 9 s; the slow phase every 5 s from the last fast probe.
  PathState p;
  p.OnIntroduced(kEp1, true, 0);
  const std::vector<uint32_t> got = Drive(p, 0, 30000);
  std::vector<uint32_t> want;
  for (uint32_t t = 0; t <= 9750; t += 250) want.push_back(t);
  for (uint32_t j : {10000u, 15000u, 20000u, 25000u}) {
    want.push_back(j);
    want.push_back(j + 250);
    want.push_back(j + 500);
  }
  CHECK("schedule: precondition 52 wanted (40 + 12)", want.size() == 52);
  CHECK("schedule: trues in 0..29,999 are 0..9750 step 250, then bursts at 10/15/20/25 s", got == want);
  if (got != want) {
    std::printf("  got %zu trues:", got.size());
    for (uint32_t t : got) std::printf(" %u", t);
    std::printf("\n");
  }
  // No half-open window (t - 1000, t] holds more than 4; the fast phase reaches 4 (the bound is met, not idle).
  size_t most = 0;
  for (uint32_t t = 0; t < 30000; ++t) {
    size_t n = 0;
    for (uint32_t s : got) n += (s <= t && t - s < 1000) ? 1 : 0;
    if (n > most) most = n;
  }
  CHECK("schedule: no window (t-1000, t] holds more than 4, and one holds 4", most == 4);
}

static void LateAndMissedSlots() {
  {  // A late send does not shift later slots. Wrong version: the next slot measured from the send (290).
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    CHECK("late send: due at 0..39 while unsent", p.ShouldProbeDirect(0) && p.ShouldProbeDirect(39));
    p.OnDirectProbeSent(40);
    uint32_t next = 0;
    for (uint32_t t = 40; t < 400 && next == 0; ++t)
      if (p.ShouldProbeDirect(t)) next = t;
    CHECK("late send: next true at 250 (not 290)", next == 250);
    p.OnDirectProbeSent(250);
    CHECK("late send: then on time, 499 no, 500 yes", !p.ShouldProbeDirect(499) && p.ShouldProbeDirect(500));
  }
  {  // A missed slot is never sent twice nor queued behind the next one.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectProbeSent(0);
    CHECK("missed slot: 900 due (slot 750)", p.ShouldProbeDirect(900));
    p.OnDirectProbeSent(900);
    CHECK("missed slot: not queued (999 not due), 1000 due", !p.ShouldProbeDirect(999) && p.ShouldProbeDirect(1000));
    p.OnDirectProbeSent(1000);
    CHECK("missed slot: whole slow burst missed: 10,600 due once (slot 10,500)", p.ShouldProbeDirect(10600));
    p.OnDirectProbeSent(10600);
    CHECK("missed slot: next burst at 15,000 (14,999 no)", !p.ShouldProbeDirect(14999) && p.ShouldProbeDirect(15000));
  }
}

static void Switch() {
  {  // Plan: 0, 250, 500 -> kDirect at the third, not before.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectAnswer(0);
    p.OnDirectAnswer(250);
    CHECK("switch plan: two answers kRelay", p.Current() == Path::kRelay);
    p.OnDirectAnswer(500);
    CHECK("switch plan: third kDirect", p.Current() == Path::kDirect && p.Switches() == 1);
    CHECK("switch: on kDirect ShouldProbeDirect is never true", Drive(p, 500, 3000).empty());
  }
  {  // F15 edge, accepted side: 0, 1000, 1999.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectAnswer(0);
    p.OnDirectAnswer(1000);
    CHECK("switch 0/1000/1999: kRelay after two", p.Current() == Path::kRelay);
    p.OnDirectAnswer(1999);
    CHECK("switch 0/1000/1999: kDirect at 1999", p.Current() == Path::kDirect && p.Switches() == 1);
  }
  {  // F15 edge, refused side: 0, 1000, 2000 (m1: <= 2000), then a 4th at 2100 switches (1000, 2000, 2100).
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectAnswer(0);
    p.OnDirectAnswer(1000);
    p.OnDirectAnswer(2000);
    CHECK("switch 0/1000/2000: still kRelay", p.Current() == Path::kRelay && p.Switches() == 0);
    p.OnDirectAnswer(2100);
    CHECK("switch 0/1000/2000/2100: kDirect at 2100 (span 1100)", p.Current() == Path::kDirect && p.Switches() == 1);
  }
  {  // Two answers never switch, however close.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectAnswer(5);
    p.OnDirectAnswer(5);
    CHECK("switch: two answers never switch", p.Current() == Path::kRelay && p.Switches() == 0);
  }
  {  // Nothing but OnDirectAnswer moves the switch: probes sent, ticks and the schedule do not count.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    for (uint32_t t = 0; t < 2000; t += 250) {
      p.OnDirectProbeSent(t);
      p.OnTick(t);
    }
    CHECK("switch: probes and ticks alone do not switch", p.Current() == Path::kRelay && p.Switches() == 0);
  }
  {  // OnTick on kRelay changes nothing (review 1, I1). Wrong version: the silence rule applied on kRelay too, so
     // every tick 1500 ms after the last answer (or after 0) counts a fall-back, clears the answers and re-anchors.
     // Ticks at 1800 and 1900 are 1800 and 1900 after the stamp 0 and 1500 and 1600 after the answer at 300.
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    p.OnDirectAnswer(100);
    p.OnDirectAnswer(300);
    p.OnDirectProbeSent(1750);  // slot 1750 sent
    p.OnTick(1800);
    p.OnTick(1900);
    CHECK("tick on kRelay: no fall-back counted", p.FallBacks() == 0 && p.Current() == Path::kRelay);
    CHECK("tick on kRelay: schedule unchanged (1900 not due, 2000 due)",
          !p.ShouldProbeDirect(1900) && p.ShouldProbeDirect(2000));
    p.OnDirectAnswer(1950);  // 100, 300, 1950: span 1850
    CHECK("tick on kRelay: collected answers kept (third switches)",
          p.Current() == Path::kDirect && p.Switches() == 1);
  }
}

static void FallBack() {
  {  // Answer at 0 that switched: OnTick(1499) kDirect, OnTick(1500) kRelay (m2: > 1500).
    PathState p = Switched(8000, 9000, 9500, 10000);  // switched by the answer at 10,000: L = 10,000
    CHECK("fall-back: precondition kDirect at 10,000", p.Current() == Path::kDirect);
    p.OnTick(10000 + 1499);
    CHECK("fall-back: 1499 after the switch still kDirect", p.Current() == Path::kDirect && p.FallBacks() == 0);
    p.OnTick(10000 + 1500);
    CHECK("fall-back: 1500 after the switch kRelay", p.Current() == Path::kRelay && p.FallBacks() == 1);
  }
  {  // L = the later answer: answer at +1000 after the switch at 0 -> relay at 2500, not 1500. Probes sent and
     // ticks do not move L.
    PathState p = Switched(0, 0, 250, 500);
    p.OnDirectAnswer(1500);
    p.OnDirectProbeSent(2900);
    p.OnTick(2000);
    p.OnTick(2999);
    CHECK("fall-back: L is the last answer (2999 kDirect)", p.Current() == Path::kDirect);
    p.OnTick(3000);
    CHECK("fall-back: L is the last answer (3000 kRelay)", p.Current() == Path::kRelay);
  }
  {  // Re-anchor on fall-back (m3) and fresh answers only (m9). Fall-back at F = 2620, off the 250 ms grid of the
     // first anchor (0), so the two anchors give different slots: re-anchored 2620, 2870; not re-anchored 2750.
    PathState p = Switched(0, 0, 250, 500);
    p.OnDirectAnswer(760);
    p.OnDirectAnswer(1120);  // L = 1120; the last three answers are 500, 760, 1120
    p.OnTick(2619);
    CHECK("fall-back F=2620: 2619 still kDirect", p.Current() == Path::kDirect);
    p.OnTick(2620);
    CHECK("fall-back F=2620: kRelay, FallBacks 1", p.Current() == Path::kRelay && p.FallBacks() == 1);
    CHECK("fall-back F=2620: probe due at F", p.ShouldProbeDirect(2620));
    p.OnDirectProbeSent(2620);
    CHECK("fall-back F=2620: re-anchored at F (2750 not due)", !p.ShouldProbeDirect(2750));
    CHECK("fall-back F=2620: re-anchored at F (2869 no, 2870 yes)",
          !p.ShouldProbeDirect(2869) && p.ShouldProbeDirect(2870));
    p.OnDirectAnswer(2700);  // with 760, 1120 kept: span 1940 -> a wrong switch
    CHECK("fall-back F=2620: one fresh answer, kRelay (old answers forgotten)", p.Current() == Path::kRelay);
    p.OnDirectAnswer(2950);
    CHECK("fall-back F=2620: two fresh answers do not switch", p.Current() == Path::kRelay && p.Switches() == 1);
    p.OnDirectAnswer(3200);
    CHECK("fall-back F=2620: three fresh within 2 s switch", p.Current() == Path::kDirect && p.Switches() == 2);
  }
  {  // Slow phase (F1): a burst's answers switch, a fall-back after 10 s restarts the fast phase (m3, m4).
    PathState p;
    p.OnIntroduced(kEp1, true, 0);
    Drive(p, 0, 10000);  // every fast slot sent
    CHECK("slow phase: burst slot 10,000 due", p.ShouldProbeDirect(10000));
    p.OnDirectProbeSent(10000);
    p.OnDirectAnswer(10040);
    CHECK("slow phase: burst slot 10,250 due", p.ShouldProbeDirect(10250));
    p.OnDirectProbeSent(10250);
    p.OnDirectAnswer(10290);
    CHECK("slow phase: burst slot 10,500 due", p.ShouldProbeDirect(10500));
    p.OnDirectProbeSent(10500);
    p.OnDirectAnswer(10540);
    CHECK("slow phase: a burst's three answers switch", p.Current() == Path::kDirect && p.Switches() == 1);
    p.OnTick(12040);
    CHECK("slow phase: fall-back at 12,040", p.Current() == Path::kRelay && p.FallBacks() == 1);
    const std::vector<uint32_t> got = Drive(p, 12040, 1000);
    CHECK("slow phase: after the fall-back the fast phase restarts (12,040 +0/+250/+500/+750)",
          got == std::vector<uint32_t>({0, 250, 500, 750}));
  }
}

static void Wrap() {
  {  // Schedule across the wrap: anchor 0xFFFFFF00; slot +250 = 0xFFFFFFFA sent on time; slot +500 = 244.
    PathState p;
    const uint32_t A = 0xFFFFFF00u;
    p.OnIntroduced(kEp1, true, A);
    CHECK("wrap: slot +0 due", p.ShouldProbeDirect(A));
    p.OnDirectProbeSent(A);
    CHECK("wrap: precondition A + 250 == 0xFFFFFFFA and A + 500 == 244",
          uint32_t(A + 250) == 0xFFFFFFFAu && uint32_t(A + 500) == 244u);
    CHECK("wrap: slot +250 (0xFFFFFFFA) due, not before", !p.ShouldProbeDirect(0xFFFFFFF9u) && p.ShouldProbeDirect(0xFFFFFFFAu));
    p.OnDirectProbeSent(0xFFFFFFFAu);
    CHECK("wrap: nothing due at 0xFFFFFFFF, 0, 243",
          !p.ShouldProbeDirect(0xFFFFFFFFu) && !p.ShouldProbeDirect(0) && !p.ShouldProbeDirect(243));
    CHECK("wrap: slot +500 due at 244", p.ShouldProbeDirect(244));
  }
  {  // A switch whose three answers straddle the wrap: 0xFFFFFC00, 0xFFFFFF00, 0x100 (span 0x500 = 1280).
    PathState p;
    p.OnIntroduced(kEp1, true, 0xFFFFF000u);
    p.OnDirectAnswer(0xFFFFFC00u);
    p.OnDirectAnswer(0xFFFFFF00u);
    CHECK("wrap switch: two answers kRelay", p.Current() == Path::kRelay);
    p.OnDirectAnswer(0x100u);
    CHECK("wrap switch: third after the wrap switches", p.Current() == Path::kDirect && p.Switches() == 1);
  }
  {  // Silence across the wrap: L = 0xFFFFFE00 (512 before the wrap); 987 is 1499 later, 988 is 1500.
    PathState p = Switched(0xFFFFF000u, 0xFFFFFA00u, 0xFFFFFC00u, 0xFFFFFE00u);
    CHECK("wrap silence: precondition kDirect", p.Current() == Path::kDirect);
    p.OnTick(987);
    CHECK("wrap silence: 1499 after L kDirect", p.Current() == Path::kDirect);
    p.OnTick(988);
    CHECK("wrap silence: 1500 after L kRelay", p.Current() == Path::kRelay);
  }
}

static void Cap() {
  {  // Records at 0, 250, 500, 750: Allow(1000) true (1000 - 0 is not < 1000); Allow(999) false (m6: <=).
    SendCap c(kDirectCapPerMember, kDirectCapWindowMs);
    for (uint32_t t : {0u, 250u, 500u, 750u}) {
      CHECK("cap 0/250/500/750: each allowed before it is recorded", c.Allow(t));
      c.Record(t);
    }
    CHECK("cap 0/250/500/750: Allow(999) false (4 in the window)", !c.Allow(999));
    CHECK("cap 0/250/500/750: Allow(1000) true (0 left the window)", c.Allow(1000));
    c.Record(1000);
    CHECK("cap: after a 5th record at 1000, Allow(1249) false, Allow(1250) true", !c.Allow(1249) && c.Allow(1250));
  }
  {  // F3: a late first send. Records at 40, 250, 500, 750: Allow(1000) false, Allow(1039) false, Allow(1040) true.
    SendCap c(kDirectCapPerMember, kDirectCapWindowMs);
    for (uint32_t t : {40u, 250u, 500u, 750u}) c.Record(t);
    CHECK("cap 40/250/500/750: Allow(1000) false", !c.Allow(1000));
    CHECK("cap 40/250/500/750: Allow(1039) false", !c.Allow(1039));
    CHECK("cap 40/250/500/750: Allow(1040) true", c.Allow(1040));
  }
  {  // Total cap: 32 records at one now refuse the 33rd at that now.
    SendCap c(kDirectCapTotal, kDirectCapWindowMs);
    for (int i = 0; i < 31; ++i) c.Record(5000);
    CHECK("cap total: the 32nd allowed after 31", c.Allow(5000));
    c.Record(5000);
    CHECK("cap total: the 33rd refused at the same now", !c.Allow(5000));
    CHECK("cap total: refused at 5999, allowed at 6000", !c.Allow(5999) && c.Allow(6000));
  }
  {  // Allow does not record.
    SendCap c(1, 1000);
    for (int i = 0; i < 5; ++i) c.Allow(0);
    CHECK("cap: Allow does not record", c.Allow(0));
    c.Record(0);
    CHECK("cap: Record does", !c.Allow(0));
  }
  {  // Across the wrap: records at 0xFFFFFD00, 0xFFFFFE00, 0xFFFFFF00, 0; 0xFFFFFD00 + 1000 = 232.
    SendCap c(4, 1000);
    for (uint32_t t : {0xFFFFFD00u, 0xFFFFFE00u, 0xFFFFFF00u, 0u}) c.Record(t);
    CHECK("cap wrap: Allow(231) false, Allow(232) true", !c.Allow(231) && c.Allow(232));
  }
}

static void DirectTrafficLiveness() {
  // Valid direct game traffic keeps an already-direct path alive past kSilenceMs, but never switches kRelay -> kDirect.
  PathState relay;
  relay.OnIntroduced(kEp1, true, 0);
  relay.OnDirectTraffic(100);
  relay.OnDirectTraffic(200);
  relay.OnDirectTraffic(300);
  CHECK("direct traffic: never switches kRelay -> kDirect", relay.Current() == Path::kRelay && relay.Switches() == 0);

  PathState p = Switched(0, 0, 250, 500);
  p.OnDirectTraffic(1400);  // refreshes last_direct_ to 1400
  p.OnTick(2000);           // 600 ms since traffic (< 1500), even though 1500 ms since last answer
  CHECK("direct traffic: keeps kDirect alive past answer silence", p.Current() == Path::kDirect && p.FallBacks() == 0);
  p.OnTick(2899);
  CHECK("direct traffic: still kDirect at 1400 + 1499", p.Current() == Path::kDirect);
  p.OnTick(2900);
  CHECK("direct traffic: falls back at 1400 + 1500", p.Current() == Path::kRelay && p.FallBacks() == 1);
}

static void RttAwareDirectSwitch() {
  // Missing RTT on either path allows direct switch as before.
  CHECK("rtt prefer: missing both -> true", ShouldPreferDirectOverRelay(std::nullopt, std::nullopt));
  CHECK("rtt prefer: missing relay -> true", ShouldPreferDirectOverRelay(220u, std::nullopt));
  CHECK("rtt prefer: missing direct -> true", ShouldPreferDirectOverRelay(std::nullopt, 200u));
  // Direct faster, equal, or within margin (< +15 ms) -> switch to direct.
  CHECK("rtt prefer: direct faster -> true", ShouldPreferDirectOverRelay(120u, 136u));
  CHECK("rtt prefer: equal -> true", ShouldPreferDirectOverRelay(100u, 100u));
  CHECK("rtt prefer: +14 ms worse -> true", ShouldPreferDirectOverRelay(214u, 200u));
  // Direct >= +15 ms worse than relay -> stay on relay (peers 906: 238 vs 223, 907: 224 vs 205).
  CHECK("rtt prefer: +15 ms worse -> false", !ShouldPreferDirectOverRelay(238u, 223u));
  CHECK("rtt prefer: +19 ms worse -> false", !ShouldPreferDirectOverRelay(224u, 205u));

  // PathState::OnDirectAnswer(..., allow_switch=false) keeps kRelay while retaining answer history so a later
  // answer once relay degrades promotes cleanly without waiting for 3 more probes.
  PathState p;
  p.OnIntroduced(kEp1, true, 0);
  p.OnDirectAnswer(0, false);
  p.OnDirectAnswer(250, false);
  p.OnDirectAnswer(500, false);
  CHECK("rtt gate: 3 answers with allow_switch=false stay on kRelay",
        p.Current() == Path::kRelay && p.Switches() == 0);
  p.OnDirectAnswer(750, true);
  CHECK("rtt gate: next answer with allow_switch=true promotes to kDirect",
        p.Current() == Path::kDirect && p.Switches() == 1);
  // Once on kDirect, allow_switch=false still refreshes liveness (no forced fallback on stale relay).
  p.OnDirectAnswer(1500, false);
  p.OnTick(2900);
  CHECK("rtt gate: on kDirect, answer refreshes liveness regardless of allow_switch",
        p.Current() == Path::kDirect && p.FallBacks() == 0);
}

int main() {
  EndpointRule();
  Constants();
  BeforeIntroduction();
  UnusableIntroduction();
  SameMembersTwice();
  ChangedIntroduction();
  Schedule();
  LateAndMissedSlots();
  Switch();
  FallBack();
  DirectTrafficLiveness();
  RttAwareDirectSwitch();
  Wrap();
  Cap();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
