// Real online, milestone 1, U16b-1 (R358; design notes/plans/2026-11-24-doa4-real-online-m1/
// 2026-11-28-world-ranking-message-design.md G1, G2): the KIND of a board create the frame step completed as failed,
// and the list of such marks. Header-only: the standard library only, nothing of the project (rpo_board_hold.h and
// rp_board_ui.h both include it); host-tested by tests/host/rp_board_ui_host_test.cpp (MarkListKinds).
//
// THE KINDS: kDownload = a board the server's page did not reach (B3's failure, its text "Failed to connect to the
// leaderboards. Please try again."); kNoWorld = a vote-totals board (rpo_stats.h kVoteTotalViews 0x12-0x15), which has
// no server tally, failed at once (W's text "World rankings are not available yet."); kNone = no mark.
//
// THE MARK LIST: keyed by the game object's overlapped, at most kMax entries in a fixed array (never allocates). A Mark
// of a held overlapped takes the new kind in place (its age kept, nothing dropped); a Mark of a new overlapped on a
// full list drops the OLDEST. Take gives the kind and removes it (kNone when absent); Clear removes it. Not thread-safe: its
// owner (rp_live.cpp) reads and writes it only under overlapped_mu.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace doa4::rp::board_fail {

enum class FailKind : uint8_t { kNone, kDownload, kNoWorld };

class FailMarks {
 public:
  static constexpr size_t kMax = 16;  // = rp_live.cpp:228 kMaxFailedMarks (a few game objects' overlapped values)

  void Mark(uint32_t overlapped, FailKind kind) {
    for (size_t i = 0; i < count_; ++i) {
      if (marks_[i].first == overlapped) {  // a re-mark: the new kind, in place
        marks_[i].second = kind;
        return;
      }
    }
    if (count_ == kMax) EraseAt(0);  // full: the oldest forgotten
    marks_[count_++] = {overlapped, kind};
  }

  FailKind Take(uint32_t overlapped) {
    for (size_t i = 0; i < count_; ++i) {
      if (marks_[i].first == overlapped) {
        const FailKind kind = marks_[i].second;
        EraseAt(i);
        return kind;
      }
    }
    return FailKind::kNone;
  }

  void Clear(uint32_t overlapped) { (void)Take(overlapped); }

  size_t size() const { return count_; }

 private:
  void EraseAt(size_t i) {  // keeps the rest in their order (oldest first)
    for (; i + 1 < count_; ++i) marks_[i] = marks_[i + 1];
    --count_;
  }

  std::array<std::pair<uint32_t, FailKind>, kMax> marks_{};  // [0, count_) held, oldest first
  size_t count_ = 0;
};

}  // namespace doa4::rp::board_fail
