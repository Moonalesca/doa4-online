// The Live-call log's repeat fold (retail online proof, Task 2 fix round 1, ruling R21). No SDK: the host test
// (tests/host/rp_fold_host_test.cpp) builds rp_fold.cpp alone; rp_log.cpp uses it under the log's lock.
//
// Each line the SDK reports goes in with the game frame; the lines to write come out, each with the frame it is written
// at (so f= never goes down as the sequence number goes up). The rules:
//   1. Two lines are the same call when their texts are byte-equal (name, arguments, detail, result and the sdk/standin
//      word together). A different result is a different call.
//   2. A streak of a text is a run of its occurrences in which each comes at most kGap (60) frames after the one before.
//   3. The first kSingles (2) occurrences of a streak are written at once, unchanged. 4. Later ones are counted.
//   5. A summary of the counted occurrences is written (a) when one is counted kPeriod (600) or more frames after the
//      streak last wrote a line; (b) when the streak has ended: at the first report of any call whose frame is more than
//      kGap after the streak's last occurrence; (c) at Flush, which writes the pending count of every live streak and
//      leaves it live (its count starts again). A count of zero writes nothing.
//   6. A summary is the call's own text with a note inserted before its last " -> ":
//        <name> <args> (repeated: <n> more, f=<first>..<last>; <total> in all) -> <result> <sdk|standin>
//      <n> counts the occurrences since the streak's last written line, <first> and <last> are their frames, <total>
//      counts the whole streak including the two written singly. A text with no " -> " gets the note at its end.
//   7. Every written line is stamped with the frame at which it is written; a summary's own frames are in its note.
//   8. Ended streaks are forgotten once written: the table holds live streaks only. A text seen again starts a new one.
//   9. Ended streaks are looked for at most once per frame (frames come in non-decreasing order), before the line that
//      triggered the look: the summaries come first.
// Flush also forgets the streaks that have ended by its frame, after writing their counts (rule 8), and counts as that
// frame's look. Not thread-safe: the caller holds its own lock.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace doa4::rp {

struct FoldLine {
  uint32_t frame;    // the frame the line is written at (its f=)
  std::string text;  // the line without its sequence number and frame
};

class Fold {
 public:
  static constexpr uint32_t kSingles = 2;   // occurrences of a streak written singly
  static constexpr uint32_t kGap = 60;      // frames between two occurrences of one streak, at most
  static constexpr uint32_t kPeriod = 600;  // frames between a streak's written lines while it is counted

  // One reported line at `frame`: the lines to write, in order (ended streaks' summaries first).
  std::vector<FoldLine> Report(std::string_view text, uint32_t frame);
  // The pending count of every streak, stamped `frame`; the streaks ended by `frame` are forgotten.
  std::vector<FoldLine> Flush(uint32_t frame);
  // Streaks in the table.
  size_t Live() const { return streaks_.size(); }

 private:
  struct Streak {
    std::string text;
    uint32_t last = 0;        // frame of its last occurrence
    uint32_t last_write = 0;  // frame at which it last wrote a line
    uint64_t total = 0;       // occurrences in the streak
    uint64_t pending = 0;     // occurrences counted since its last written line
    uint32_t first_pending = 0, last_pending = 0;
  };
  static bool Ended(const Streak& s, uint32_t frame) { return frame > s.last && frame - s.last > kGap; }
  static FoldLine Summary(Streak& s, uint32_t frame);  // writes the note and starts the count again
  void Scan(uint32_t frame, std::vector<FoldLine>& out);

  std::vector<Streak> streaks_;  // in the order the streaks started
  bool scanned_ = false;
  uint32_t scan_frame_ = 0;
};

}  // namespace doa4::rp
