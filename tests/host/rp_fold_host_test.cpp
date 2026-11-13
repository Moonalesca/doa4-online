// Host test for the Live-call log's repeat fold (src/retail/rp_fold.h, rp_fold.cpp). Built and run by
// run_rp_fold_test.bat.
//
// The rules (Task 2 fix round 1, ruling R21):
// 1. two lines are the same call when their texts are byte-equal (a different result is a different call);
// 2. a streak of a text is a run of its occurrences, each at most 60 frames after the one before;
// 3. the first two occurrences of a streak are written at once, unchanged; 4. later ones are counted;
// 5. a summary of the counted ones is written (a) when one is counted 600 or more frames after the streak last wrote a
//    line, (b) when the streak has ended, at the first report of any call more than 60 frames after its last
//    occurrence, (c) at Flush, which leaves live streaks live (their counts start again); a zero count writes nothing;
// 6. a summary is the text with " (repeated: <n> more, f=<first>..<last>; <total> in all)" before its last " -> " (at
//    its end when it has none);
// 7. every written line is stamped with the frame it is written at;
// 8. ended streaks are forgotten once written; 9. the look for ended streaks comes before the triggering line.
// Flush also forgets the streaks that have ended by its frame, after writing their counts (rule 8).

#include "../../src/retail/rp_fold.h"

#include <cstdint>
#include <cstdio>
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

using doa4::rp::Fold;
using doa4::rp::FoldLine;
using Lines = std::vector<std::string>;

// "f=<frame> <text>" per written line, as the log shows it (without its sequence number).
static Lines Show(const std::vector<FoldLine>& written) {
  Lines out;
  for (const FoldLine& l : written) out.push_back("f=" + std::to_string(l.frame) + " " + l.text);
  return out;
}

// Equal, or one FAIL line naming the check and both sides.
static void Expect(const Lines& got, const Lines& want, int line) {
  ++g_checks;
  if (got == want) return;
  ++g_failures;
  std::printf("FAIL rp_fold_host_test.cpp:%d: got %zu line(s), want %zu\n", line, got.size(), want.size());
  for (const std::string& g : got) std::printf("   got:  %s\n", g.c_str());
  for (const std::string& w : want) std::printf("   want: %s\n", w.c_str());
  std::fflush(stdout);
}
#define EXPECT(got, ...) Expect((got), Lines(__VA_ARGS__), __LINE__)

static Lines Feed(Fold& fold, std::string_view text, uint32_t frame) { return Show(fold.Report(text, frame)); }

int main() {
  const std::string kSign = "XamUserGetSigninState 0x0 -> 0x1 sdk";

  {  // lines that differ pass through, each at once
    Fold f;
    EXPECT(Feed(f, "A 0x1 -> 0x0 sdk", 0), {"f=0 A 0x1 -> 0x0 sdk"});
    EXPECT(Feed(f, "B 0x1 -> 0x0 sdk", 0), {"f=0 B 0x1 -> 0x0 sdk"});
    EXPECT(Feed(f, "C @7018FC70 -> 0x0 sdk", 5), {"f=5 C @7018FC70 -> 0x0 sdk"});
    CHECK(f.Live() == 3);
  }
  {  // A B A in one frame writes all three; the third A is held
    Fold f;
    EXPECT(Feed(f, "A -> 0x0 sdk", 7), {"f=7 A -> 0x0 sdk"});
    EXPECT(Feed(f, "B -> 0x0 sdk", 7), {"f=7 B -> 0x0 sdk"});
    EXPECT(Feed(f, "A -> 0x0 sdk", 7), {"f=7 A -> 0x0 sdk"});
    EXPECT(Feed(f, "A -> 0x0 sdk", 7), {});
  }
  {  // the third identical line is held, so is the fourth
    Fold f;
    EXPECT(Feed(f, kSign, 10), {"f=10 " + kSign});
    EXPECT(Feed(f, kSign, 11), {"f=11 " + kSign});
    EXPECT(Feed(f, kSign, 12), {});
    EXPECT(Feed(f, kSign, 13), {});
  }
  {  // a streak of 700 consecutive frames: two singles, one summary at the 602nd occurrence, the rest at Flush
    Fold f;
    Lines all;
    int reports = 0;
    for (uint32_t frame = 0; frame < 700; ++frame) {
      for (const std::string& l : Feed(f, kSign, frame)) all.push_back(l);
      ++reports;
    }
    CHECK(reports == 700);  // the fixture's own size
    for (const std::string& l : Show(f.Flush(700))) all.push_back(l);
    EXPECT(all, {"f=0 " + kSign, "f=1 " + kSign,
                 "f=601 XamUserGetSigninState 0x0 (repeated: 600 more, f=2..601; 602 in all) -> 0x1 sdk",
                 "f=700 XamUserGetSigninState 0x0 (repeated: 98 more, f=602..699; 700 in all) -> 0x1 sdk"});
  }
  {  // the streak continues at a gap of 60 (measured from its last occurrence, not its last written line) and ends
     // at 61; the summary comes before the line whose report found the end, both stamped with that line's frame
    Fold f;
    EXPECT(Feed(f, "A -> 0x0 sdk", 0), {"f=0 A -> 0x0 sdk"});
    EXPECT(Feed(f, "A -> 0x0 sdk", 1), {"f=1 A -> 0x0 sdk"});
    EXPECT(Feed(f, "A -> 0x0 sdk", 2), {});
    EXPECT(Feed(f, "A -> 0x0 sdk", 62), {});  // 60 after 2 (61 after the last written line, at 1)
    EXPECT(Feed(f, "B -> 0x0 sdk", 122), {"f=122 B -> 0x0 sdk"});  // 60 after 62: A is still live
    EXPECT(Feed(f, "B -> 0x0 sdk", 123),
           {"f=123 A (repeated: 2 more, f=2..62; 4 in all) -> 0x0 sdk", "f=123 B -> 0x0 sdk"});  // 61 after 62
    CHECK(f.Live() == 1);
    EXPECT(Feed(f, "A -> 0x0 sdk", 124), {"f=124 A -> 0x0 sdk"});  // seen again later: a new streak, written singly
    CHECK(f.Live() == 2);
  }
  {  // the text itself returning at a gap of 61: the old streak's summary first, then the line as a new streak
    Fold f;
    Feed(f, "C -> 0x0 sdk", 0);
    Feed(f, "C -> 0x0 sdk", 1);
    EXPECT(Feed(f, "C -> 0x0 sdk", 2), {});
    EXPECT(Feed(f, "C -> 0x0 sdk", 63),
           {"f=63 C (repeated: 1 more, f=2..2; 3 in all) -> 0x0 sdk", "f=63 C -> 0x0 sdk"});
    EXPECT(Feed(f, "C -> 0x0 sdk", 64), {"f=64 C -> 0x0 sdk"});  // the new streak's second single
    EXPECT(Feed(f, "C -> 0x0 sdk", 65), {});
  }
  {  // the period: 599 frames after the last written line writes nothing, 600 writes the summary; the count restarts
    Fold f;
    Lines all;
    auto add = [&all](const Lines& ls) {
      for (const std::string& l : ls) all.push_back(l);
    };
    add(Feed(f, "P -> 0x0 sdk", 0));
    add(Feed(f, "P -> 0x0 sdk", 1));
    for (uint32_t frame = 60; frame <= 540; frame += 60) add(Feed(f, "P -> 0x0 sdk", frame));
    EXPECT(Feed(f, "P -> 0x0 sdk", 600), {});  // 599 after 1
    EXPECT(Feed(f, "P -> 0x0 sdk", 601), {"f=601 P (repeated: 11 more, f=60..601; 13 in all) -> 0x0 sdk"});
    for (uint32_t frame = 661; frame <= 1141; frame += 60) add(Feed(f, "P -> 0x0 sdk", frame));
    EXPECT(Feed(f, "P -> 0x0 sdk", 1200), {});  // 599 after 601
    EXPECT(Feed(f, "P -> 0x0 sdk", 1201), {"f=1201 P (repeated: 11 more, f=661..1201; 24 in all) -> 0x0 sdk"});
    EXPECT(all, {"f=0 P -> 0x0 sdk", "f=1 P -> 0x0 sdk"});  // nothing else in between
  }
  {  // two interleaved streaks keep their own counts
    Fold f;
    for (uint32_t frame = 0; frame < 10; ++frame) {
      Feed(f, "A -> 0x1 sdk", frame);
      if (frame % 2 == 0) Feed(f, "B -> 0x2 sdk", frame);
    }
    EXPECT(Show(f.Flush(10)), {"f=10 A (repeated: 8 more, f=2..9; 10 in all) -> 0x1 sdk",
                               "f=10 B (repeated: 3 more, f=4..8; 5 in all) -> 0x2 sdk"});
  }
  {  // a changed result is another call: written at once, and the old streak keeps its count for its own summary
    Fold f;
    Feed(f, "X 0x1 -> 0x0 sdk", 0);
    Feed(f, "X 0x1 -> 0x0 sdk", 1);
    Feed(f, "X 0x1 -> 0x0 sdk", 2);
    EXPECT(Feed(f, "X 0x1 -> 0x0 sdk", 3), {});
    EXPECT(Feed(f, "X 0x1 -> 0x5 sdk", 4), {"f=4 X 0x1 -> 0x5 sdk"});
    EXPECT(Feed(f, "Y -> 0x0 sdk", 70),
           {"f=70 X 0x1 (repeated: 2 more, f=2..3; 4 in all) -> 0x0 sdk", "f=70 Y -> 0x0 sdk"});
    CHECK(f.Live() == 1);
  }
  {  // a standin line folds like an sdk line; the word is part of the text, so sdk and standin are different calls
    Fold f;
    EXPECT(Feed(f, "S -> 0x1 standin", 0), {"f=0 S -> 0x1 standin"});
    EXPECT(Feed(f, "S -> 0x1 standin", 1), {"f=1 S -> 0x1 standin"});
    EXPECT(Feed(f, "S -> 0x1 standin", 2), {});
    EXPECT(Feed(f, "S -> 0x1 sdk", 2), {"f=2 S -> 0x1 sdk"});
    EXPECT(Feed(f, "S -> 0x1 sdk", 3), {"f=3 S -> 0x1 sdk"});
    EXPECT(Show(f.Flush(4)), {"f=4 S (repeated: 1 more, f=2..2; 3 in all) -> 0x1 standin"});
  }
  {  // a text with no " -> " gets the note at its end; with two, before the last
    Fold f;
    for (uint32_t frame = 0; frame < 3; ++frame) Feed(f, "FB:000B0041 note", frame);
    for (uint32_t frame = 0; frame < 4; ++frame) Feed(f, "M a -> b -> 0x1 sdk", frame);
    EXPECT(Show(f.Flush(5)), {"f=5 FB:000B0041 note (repeated: 1 more, f=2..2; 3 in all)",
                              "f=5 M a -> b (repeated: 2 more, f=2..3; 4 in all) -> 0x1 sdk"});
  }
  {  // Flush: nothing pending writes nothing, twice; a flushed streak stays live and counts again from zero
    Fold f;
    EXPECT(Show(f.Flush(0)), {});
    Feed(f, "A -> 0x0 sdk", 0);
    Feed(f, "A -> 0x0 sdk", 1);
    EXPECT(Show(f.Flush(1)), {});  // two singles, nothing counted
    EXPECT(Feed(f, "A -> 0x0 sdk", 2), {});
    EXPECT(Show(f.Flush(3)), {"f=3 A (repeated: 1 more, f=2..2; 3 in all) -> 0x0 sdk"});
    EXPECT(Show(f.Flush(3)), {});
    EXPECT(Feed(f, "A -> 0x0 sdk", 4), {});  // still the same streak: held, not a new single
    EXPECT(Show(f.Flush(5)), {"f=5 A (repeated: 1 more, f=4..4; 4 in all) -> 0x0 sdk"});
    CHECK(f.Live() == 1);
  }
  {  // the table holds live streaks only: empty once every streak has ended
    Fold f;
    Feed(f, "A -> 0x0 sdk", 0);
    Feed(f, "A -> 0x0 sdk", 1);
    Feed(f, "A -> 0x0 sdk", 2);
    Feed(f, "B -> 0x0 sdk", 0);
    CHECK(f.Live() == 2);
    EXPECT(Show(f.Flush(100)), {"f=100 A (repeated: 1 more, f=2..2; 3 in all) -> 0x0 sdk"});
    CHECK(f.Live() == 0);
    Fold g;
    Feed(g, "A -> 0x0 sdk", 0);
    Feed(g, "B -> 0x0 sdk", 0);
    EXPECT(Feed(g, "Z -> 0x0 sdk", 61), {"f=61 Z -> 0x0 sdk"});
    CHECK(g.Live() == 1);  // only Z
  }
  {  // N1 (Task 2's deferred item): a Flush summary is the streak's last write for the 600-frame rule. A streak on every
     // frame 0..700 with a Flush at 300: the next summary is due at 900 (300 + 600), so frames 301..700 write nothing.
     // A fold that kept counting from the last single (frame 1) would write a summary at 601.
    Fold f;
    Lines written;
    for (uint32_t frame = 0; frame <= 700; ++frame) {
      for (const std::string& l : Feed(f, "A -> 0x0 sdk", frame)) written.push_back(l);
      if (frame == 300) {
        for (const std::string& l : Show(f.Flush(300))) written.push_back(l);
      }
    }
    EXPECT(written, {"f=0 A -> 0x0 sdk", "f=1 A -> 0x0 sdk",
                     "f=300 A (repeated: 299 more, f=2..300; 301 in all) -> 0x0 sdk"});
    EXPECT(Show(f.Flush(700)), {"f=700 A (repeated: 400 more, f=301..700; 701 in all) -> 0x0 sdk"});
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
