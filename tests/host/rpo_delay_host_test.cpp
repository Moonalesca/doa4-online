// Host test for the F1 input delay rules (src/retail/rpo_delay.h; F1 plan Task 1: manual input delay in DOA ONLINE
// rooms). Built and run by run_rpo_delay_test.bat. Pure: no file, no socket, no thread.
//
// The groups are the plan's Step 1 list, each row a CHECK, with fixtures on which the likeliest wrong version differs:
// - MarkRoundTrip / UnmarkRefuses: a marker is kMarkTag | N for N in 2-8 (Task 5c: the user's 2-8, 2026-11-30); a
//   received kMarkTag | 1 (an older F1 build, ruling R5c-5) unmarks as 2; every game wish (0-10), another tag, the tag
//   with low half 0, 9 or 0xFFFF and a value with only the low bits of the tag are refused (the other-tag and no-tag rows
//   carry a low half of 2, inside the range, so the tag is their one reason);
// - ManualFramesClamps (Review Focus 2): a hand-edited netplay_delay of 1, 0, -5, 9 or 99 is clamped to 2-8 (a saved 1
//   plays as 2); 2 and 8 stand;
// - ReadyWishOnlyHostManualOnline: all 8 combinations; only online + room host + manual writes;
// - WordCountClamps (Review Focus 3): min(count-1, 3), 0 for 0 or 1, 0xFFFFFFFF does not wrap;
// - PlanLeadRules: rows (a)-(h) of the plan, plus (i) a non-host's own setting is ignored and (j) the own marker comes
//   before a marked word (the branch order, which rows (a)-(h) leave open); (h) puts the mark in the LAST word of each
//   length, so a loop that stops one word early is seen; (l) a word kMarkTag | 1 plays as 2 (R5c-5);
// - NeverZero, Constants, Alert, RestoreAfterKeepsNewerValue (Review Focus 4), Texts, Lines (controller ruling R-P1's
//   ten strings, byte-equal), LastMatchStore (read before any note: the production initial value).

#include "../../src/retail/rpo_delay.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <span>
#include <string>
#include <string_view>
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

namespace dl = doa4::rpo::delay;
using dl::Source;

// Every ReadyWish value and every PlanLead.frames produced by the groups below (NeverZero reads them).
static std::vector<uint32_t> g_wishes;
static std::vector<std::optional<int>> g_plan_frames;

static std::optional<uint32_t> Wish(bool online, bool room_host, std::optional<int> manual) {
  std::optional<uint32_t> v = dl::ReadyWish(online, room_host, manual);
  if (v) g_wishes.push_back(*v);
  return v;
}

static dl::LeadPlan Plan(bool online, bool room_host, std::optional<int> manual, uint32_t own,
                         std::span<const uint32_t> words) {
  dl::LeadPlan p = dl::PlanLead(online, room_host, manual, own, words);
  g_plan_frames.push_back(p.frames);
  return p;
}

// ---- LastMatchStore: first, so the production initial value is read (no note has run) ----
static void LastMatchStore() {
  CHECK(!dl::LastMatchDelay().has_value());
  dl::NoteMatchDelay(5);
  CHECK(dl::LastMatchDelay() == std::optional<uint32_t>(5));
  dl::NoteMatchDelay(2);
  CHECK(dl::LastMatchDelay() == std::optional<uint32_t>(2));
}

static void MarkRoundTrip() {
  for (int n = 2; n <= 8; ++n) {
    CHECK(dl::Unmark(dl::Mark(n)) == std::optional<int>(n));
    CHECK(dl::Mark(n) != 0);
    CHECK(dl::Mark(n) > 10);
  }
}

static void UnmarkRefuses() {
  for (uint32_t v = 0; v <= 10; ++v) CHECK(!dl::Unmark(v).has_value());  // every game wish, the reset's 3, the game's 0
  CHECK(!dl::Unmark(0xFFFFFFFFu).has_value());
  CHECK(!dl::Unmark(dl::kMarkTag).has_value());            // low half 0
  CHECK(dl::Unmark(dl::kMarkTag | 1u) == std::optional<int>(2));  // an older F1 build's 1 plays as 2 (R5c-5)
  CHECK(!dl::Unmark(dl::kMarkTag | 9u).has_value());       // low half 9
  CHECK(!dl::Unmark(dl::kMarkTag | 0xFFFFu).has_value());  // low half 0xFFFF
  CHECK(!dl::Unmark(0x46320002u).has_value());             // another tag (low half 2: in range)
  CHECK(!dl::Unmark(0x00010002u).has_value());             // no tag (low half 2: in range)
}

static void ManualFramesClamps() {
  CHECK(!dl::ManualFrames(true, 4).has_value());
  CHECK(dl::ManualFrames(false, 4) == std::optional<int>(4));
  CHECK(dl::ManualFrames(false, 1) == std::optional<int>(2));  // a saved 1 plays as 2 (Task 5c)
  CHECK(dl::ManualFrames(false, 2) == std::optional<int>(2));
  CHECK(dl::ManualFrames(false, 8) == std::optional<int>(8));
  CHECK(dl::ManualFrames(false, 0) == std::optional<int>(2));
  CHECK(dl::ManualFrames(false, -5) == std::optional<int>(2));
  CHECK(dl::ManualFrames(false, 9) == std::optional<int>(8));
  CHECK(dl::ManualFrames(false, 99) == std::optional<int>(8));
}

static void ReadyWishOnlyHostManualOnline() {
  for (int online = 0; online <= 1; ++online) {
    for (int host = 0; host <= 1; ++host) {
      for (int manual = 0; manual <= 1; ++manual) {
        std::optional<int> m = manual ? std::optional<int>(3) : std::nullopt;
        std::optional<uint32_t> v = Wish(online != 0, host != 0, m);
        if (online && host && manual) {
          CHECK(v == std::optional<uint32_t>(dl::Mark(3)));
        } else {
          CHECK(!v.has_value());
        }
      }
    }
  }
}

static void WordCountClamps() {
  CHECK(dl::WordCount(0) == 0);
  CHECK(dl::WordCount(1) == 0);
  CHECK(dl::WordCount(2) == 1);
  CHECK(dl::WordCount(3) == 2);
  CHECK(dl::WordCount(4) == 3);
  CHECK(dl::WordCount(5) == 3);
  CHECK(dl::WordCount(0xFFFFFFFFu) == 3);
}

static void PlanLeadRules() {
  {  // (a) offline: nothing read, marked 0
    std::array<uint32_t, 1> w = {dl::Mark(5)};
    dl::LeadPlan p = Plan(false, false, std::nullopt, 4, w);
    CHECK(!p.frames.has_value() && p.source == Source::kNone && p.marked == 0);
  }
  {  // (b) host-self manual 2
    std::array<uint32_t, 1> w = {dl::Mark(5)};
    dl::LeadPlan p = Plan(true, true, 2, 4, w);
    CHECK(p.frames == std::optional<int>(2) && p.source == Source::kHostSelf && p.marked == 1);
  }
  {  // (c) non-host auto, mark in the middle word
    std::array<uint32_t, 3> w = {5, dl::Mark(3), 4};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(p.frames == std::optional<int>(3) && p.source == Source::kWord && p.word == 2 && p.marked == 1);
  }
  {  // (d) none marked
    std::array<uint32_t, 3> w = {4, 6, 2};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(!p.frames.has_value() && p.source == Source::kNone && p.marked == 0);
  }
  {  // (e) two marked: the first wins, both counted
    std::array<uint32_t, 2> w = {dl::Mark(3), dl::Mark(6)};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(p.frames == std::optional<int>(3) && p.source == Source::kWord && p.word == 1 && p.marked == 2);
  }
  {  // (f) non-host, own marker, no words
    dl::LeadPlan p = Plan(true, false, std::nullopt, dl::Mark(4), {});
    CHECK(p.frames == std::optional<int>(4) && p.source == Source::kOwnMarker && p.marked == 1);
  }
  {  // (g) host on Auto: a mark is honoured whoever sent it (Review Focus 5)
    std::array<uint32_t, 1> w = {dl::Mark(7)};
    dl::LeadPlan p = Plan(true, true, std::nullopt, 4, w);
    CHECK(p.frames == std::optional<int>(7) && p.source == Source::kWord && p.word == 1 && p.marked == 1);
  }
  {  // (h) words of length 0..3 all accepted; the mark in the LAST word of each length
    dl::LeadPlan p0 = Plan(true, false, std::nullopt, 4, {});
    CHECK(!p0.frames.has_value() && p0.source == Source::kNone && p0.marked == 0);
    std::array<uint32_t, 1> w1 = {dl::Mark(2)};
    dl::LeadPlan p1 = Plan(true, false, std::nullopt, 4, w1);
    CHECK(p1.frames == std::optional<int>(2) && p1.source == Source::kWord && p1.word == 1 && p1.marked == 1);
    std::array<uint32_t, 2> w2 = {4, dl::Mark(5)};
    dl::LeadPlan p2 = Plan(true, false, std::nullopt, 4, w2);
    CHECK(p2.frames == std::optional<int>(5) && p2.source == Source::kWord && p2.word == 2 && p2.marked == 1);
    std::array<uint32_t, 3> w3 = {4, 6, dl::Mark(8)};
    dl::LeadPlan p3 = Plan(true, false, std::nullopt, 4, w3);
    CHECK(p3.frames == std::optional<int>(8) && p3.source == Source::kWord && p3.word == 3 && p3.marked == 1);
  }
  {  // (i) a non-host's own manual setting is ignored (host-self needs room_host AND manual)
    std::array<uint32_t, 1> w = {dl::Mark(5)};
    dl::LeadPlan p = Plan(true, false, 2, 4, w);
    CHECK(p.frames == std::optional<int>(5) && p.source == Source::kWord && p.word == 1 && p.marked == 1);
  }
  {  // (j) the own marker comes before a marked word; both counted
    std::array<uint32_t, 1> w = {dl::Mark(6)};
    dl::LeadPlan p = Plan(true, false, std::nullopt, dl::Mark(4), w);
    CHECK(p.frames == std::optional<int>(4) && p.source == Source::kOwnMarker && p.marked == 2);
  }
  {  // (k) the room host's own Manual setting comes before a marker in its own wish (review round 1)
    dl::LeadPlan p = Plan(true, true, 2, dl::Mark(5), {});
    CHECK(p.frames == std::optional<int>(2) && p.source == Source::kHostSelf && p.marked == 1);
  }
  {  // (l) Task 5c, ruling R5c-5: a word holding kMarkTag | 1 (a room host on an older F1 build, same build id) is a
     // marker that plays as 2, so the lead writes 2 and the game's max never sees the marker value
    std::array<uint32_t, 1> w = {dl::kMarkTag | 1u};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(p.frames == std::optional<int>(2) && p.source == Source::kWord && p.word == 1 && p.marked == 1);
  }
}

static void NeverZero() {
  CHECK(!g_wishes.empty());
  for (uint32_t v : g_wishes) {
    CHECK(v != 0);
    std::optional<int> n = dl::Unmark(v);
    CHECK(n.has_value() && *n >= 2 && *n <= 8);
  }
  for (const std::optional<int>& f : g_plan_frames) {
    if (f) CHECK(*f >= 2 && *f <= 8);
  }
}

static void Constants() {
  CHECK(dl::kWishAt == 14616);           // 11:21009 (lwz 14616 in sub_82430730), 11:20349 (the max starts from it)
  CHECK(dl::kWordsAt == 14584);          // 11:20357 (the max reads the words from +14584)
  CHECK(dl::kDelayAt == 14612);          // 11:20378 (the max stores +14612)
  CHECK(dl::kCountAt == 4);              // 11:20348 (participants at netmatch+4)
  CHECK(dl::kModeWord == 0x830C1B70u);   // lis -31988 + 7024, 11:20329-20334
  CHECK(dl::kModeMask == 0x80000001u);   // 11:20329-20338
  CHECK(dl::kMarkTag == 0x46310000u);    // "F1" in the high half
  CHECK(dl::kMarkTagMask == 0xFFFF0000u);
  CHECK(dl::kMinFrames == 2);
  CHECK(dl::kMaxFrames == 8);
  CHECK(dl::kMaxWords == 3);
}

static void Alert() {
  CHECK(!dl::DelayInRange(0));
  CHECK(!dl::DelayInRange(11));
  CHECK(!dl::DelayInRange(dl::Mark(2)));
  CHECK(dl::DelayInRange(1));
  CHECK(dl::DelayInRange(4));
  CHECK(dl::DelayInRange(10));
  CHECK(dl::AlertLine(dl::Mark(2)) == "[doa4][F1] ALERT: match delay 1177616386 is outside 1-10");
}

static void RestoreAfterKeepsNewerValue() {
  CHECK(dl::RestoreAfter(5, dl::Mark(4), dl::Mark(4)) == 5);
  CHECK(dl::RestoreAfter(5, dl::Mark(4), 6) == 6);
  CHECK(dl::RestoreAfter(0, dl::Mark(2), dl::Mark(2)) == 0);
}

static void Texts() {
  CHECK(std::string_view(dl::kNoteHighPing) ==
        "If the game feels unresponsive on a high latency connection (100+ ping), the host can try setting the input "
        "delay manually to 3 frames and see if responsiveness improves.");
  CHECK(std::string_view(dl::kNoteWatch) ==
        "In DOA ONLINE rooms of 3 or more, a match the host only watches uses Auto.");
  CHECK(dl::LastMatchText(4) == "Last match: delay 4 frames");
  CHECK(dl::LastMatchText(1) == "Last match: delay 1 frame");
  CHECK(dl::LastMatchText(10) == "Last match: delay 10 frames");
}

static void Lines() {
  // R-P1 strings 1-3: ReadyLine
  CHECK(dl::ReadyLine(true, 2, 4, dl::Mark(2)) == "[doa4][F1] ready: host=yes setting=manual 2 wish=4 sent=mark 2");
  CHECK(dl::ReadyLine(false, std::nullopt, 4, std::nullopt) == "[doa4][F1] ready: host=no setting=auto wish=4 sent=left");
  CHECK(dl::ReadyLine(false, std::nullopt, dl::Mark(3), std::nullopt) ==
        "[doa4][F1] ready: host=no setting=auto wish=mark 3 sent=left");
  // R-P1 strings 4-7: LeadLine, each with the PlanLead of the same inputs
  {
    std::array<uint32_t, 2> w = {dl::Mark(2), 4};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(dl::LeadLine(false, std::nullopt, 4, w, p) ==
          "[doa4][F1] lead: host=no setting=auto own=4 words=mark 2,4 marked=1 source=word 1 -> 2");
  }
  {
    std::array<uint32_t, 3> w = {4, 6, 2};
    dl::LeadPlan p = Plan(true, false, std::nullopt, 4, w);
    CHECK(dl::LeadLine(false, std::nullopt, 4, w, p) ==
          "[doa4][F1] lead: host=no setting=auto own=4 words=4,6,2 marked=0 source=none -> left");
  }
  {
    std::array<uint32_t, 1> w = {dl::Mark(5)};
    dl::LeadPlan p = Plan(true, true, 2, 4, w);
    CHECK(dl::LeadLine(true, 2, 4, w, p) ==
          "[doa4][F1] lead: host=yes setting=manual 2 own=4 words=mark 5 marked=1 source=host -> 2");
  }
  {
    dl::LeadPlan p = Plan(true, false, std::nullopt, dl::Mark(4), {});
    CHECK(dl::LeadLine(false, std::nullopt, dl::Mark(4), {}, p) ==
          "[doa4][F1] lead: host=no setting=auto own=mark 4 words=- marked=1 source=own -> 4");
  }
  // R-P1 strings 8-10
  CHECK(dl::ModeBitLine() == "[doa4][F1] lead: mode bit set, left");
  CHECK(dl::StartLine(true, 2) == "[doa4][F1] start: role=lead delay=2");
  CHECK(dl::StartLine(false, 4) == "[doa4][F1] start: role=joiner delay=4");
  // R-P2: delay= always decimal, a marker value included (review round 1)
  CHECK(dl::StartLine(true, dl::Mark(2)) == "[doa4][F1] start: role=lead delay=1177616386");
  CHECK(dl::AlertLine(dl::Mark(2)) == "[doa4][F1] ALERT: match delay 1177616386 is outside 1-10");
}

int main() {
  LastMatchStore();  // first: before any note
  MarkRoundTrip();
  UnmarkRefuses();
  ManualFramesClamps();
  ReadyWishOnlyHostManualOnline();
  WordCountClamps();
  PlanLeadRules();
  Lines();      // adds its PlanLead results before NeverZero reads them
  NeverZero();
  Constants();
  Alert();
  RestoreAfterKeepsNewerValue();
  Texts();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
