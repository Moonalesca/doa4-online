// The rollback exe's rung 2 rewind, pure part (plan T18, Amendment G4: G4-R3, G4-R4, G4-R6, G4-R11; G4-F B1, B2, B3,
// B6, M1, M8; ledger R404, R405): the np host state a kept load of frame F puts back (np's frame and staged input, the
// det frame), the re-run pad switch (DOA4_RB_RUNG2_PAD), the registry of every guest thread's virtual clock with its
// snapshot and restore, and the plain snapshot structs the glue fills. Standard C++ and net/np_core.h types only: no
// rex header, no guest memory, no logging. Host-tested by tests/host/rb_rewind_host_test.cpp (run_rb_rewind_test.bat);
// the np glue (np_rollback_glue.h, inside #if defined(DOA4_ROLLBACK)) calls it.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include "net/np_core.h"

namespace doa4::rb::rewind {

using np::FrameInput;
using np::ThreadClock;

// ---- the rewind (G4-R3, G4-T rows 1-2) ----
// After a kept load of F at the cut of F+8: np's frame counter (frames begun so far) becomes F + 1, the staged input
// frames[F] (the frame the original runs next), and the det frame F. kNoFrame (F >= frames.size()): nothing written.
enum class RewindStatus : uint8_t { kOk, kNoFrame };
struct RewindResult {
  RewindStatus status = RewindStatus::kNoFrame;
  uint32_t det_frame = 0;  // on kOk: the det frame to set (F)
};
RewindResult RewindForLoad(uint32_t F, const std::vector<FrameInput>& frames, uint32_t* frame, FrameInput* staged);

// ---- the re-run pad (G4-R6 as G4-F B6) ----
// DOA4_RB_RUNG2_PAD=<j>:<user>:<mask>: j and user decimal, mask decimal or 0x hex; j in 1..7, user in 0..3, mask
// exactly one of kA, kB, kX, kY (np_core.h). Refusals, in this order: "malformed" (not three fields of digits),
// "j out of range", "user out of range", "mask not one face button".
struct PadSwitch {
  uint32_t j = 0;
  uint32_t user = 0;
  uint16_t mask = 0;
  bool operator==(const PadSwitch&) const = default;
};
struct PadParse {
  bool ok = false;
  PadSwitch pad;
  std::string why;  // the refusal's name when !ok
};
PadParse ParsePadSwitch(std::string_view text);

// Armed at the restore (the re-run pass only): when np stages frame F + j, pad[user].buttons ^= mask. It disarms itself
// at the first staged frame >= F + 8; not armed (the first pass) it never applies. One mutex inside.
class RerunPad {
 public:
  void Arm(uint32_t F, const PadSwitch& pad);
  void Disarm();
  bool Armed() const;
  // True when it applied: *old_buttons / *new_buttons (and *user when given) report the change.
  bool Apply(uint32_t staged_frame, FrameInput* in, uint16_t* old_buttons, uint16_t* new_buttons,
             uint32_t* user = nullptr);

 private:
  mutable std::mutex mu_;
  bool armed_ = false;
  uint32_t f_ = 0;
  PadSwitch pad_;
};
RerunPad& ThePad();  // the one process-wide instance

// ---- the re-run hold (ledger R429 (b1), (b2); R430 (2); T19 Step 6a) ----
// Armed by the load (RunLoad's arm_hold, in place of the audio units' and the SDK lockstep values' restore): in the
// re-run's boundaries F + 1 .. F + 8 our host grants no audio and runs no CRI boundary pass, so the engine and the
// CRI server see the reference's sequence (they did not go back with the load). Boundary(frame), once per boundary
// (MiddlewareFrame): not armed -> {false, false}, nothing counted (the first pass); armed and frame <= F -> {false,
// false}, not counted, stays armed; armed and frame in F + 1 .. F + 8 -> hold, the boundary counted, and at F + 8 also
// finished; armed and frame > F + 8 -> {false, true} (the re-run left its window). Boundary never disarms: Finish
// does, after the held boundary's CRI and audio steps were noted. NoteCri / NoteAudio / NoteLimiter count only while
// armed. Arm zeroes the counts. One mutex inside.
struct HoldStep {
  bool hold = false;
  bool finished = false;
  bool operator==(const HoldStep&) const = default;
};
struct HoldCounts {
  uint32_t boundaries = 0, cri = 0, audio = 0, limiter = 0;
  bool operator==(const HoldCounts&) const = default;
};
class RerunHold {
 public:
  // Variable-depth hold: holds boundaries in (F, until_frame] with finished=true at until_frame.
  // If until_frame <= F, disarms immediately. If already armed and until_frame > F, updates f_ = F
  // and keeps until_ = max(until_, until_frame) so consecutive rollbacks never release audio early.
  void Arm(uint32_t F, uint32_t until_frame);
  void Arm(uint32_t F);
  void Disarm();
  bool Armed() const;
  uint32_t Until() const;
  HoldStep Boundary(uint32_t frame);
  void NoteCri();
  void NoteAudio();
  void NoteLimiter();
  HoldCounts Finish();  // disarms; the counts since Arm

 private:
  mutable std::mutex mu_;
  bool armed_ = false;
  uint32_t f_ = 0;
  uint32_t until_ = 0;
  HoldCounts counts_;
};
RerunHold& TheHold();  // the one process-wide instance

// ---- the clocks (G4-R11; G4-F B1, B2, M1) ----
// Rows are keyed by (clock pointer, thread id). Kinds are the savestate thread kinds: 1 and 2 are parked at the cut
// (copied and restored whole), 3 runs free (counted, not copied, not refused), 0 is unknown (refused at the snapshot).
// One mutex for every mutation and every iteration; nothing inside it logs, calls the SDK or blocks.
enum class ClockStatus : uint8_t { kOk, kUnparkedClock, kClockAfterSnapshot, kClockGone };
const char* ClockStatusName(ClockStatus s);

struct ClockResult {
  ClockStatus status = ClockStatus::kOk;
  uint32_t thread_id = 0;  // the refused row's thread id
  uint8_t kind = 0;        // the refused row's kind
  std::string kind_name;   // the refused row's kind name (as registered)
};

struct ClockCopy {
  ThreadClock* clock = nullptr;
  uint32_t thread_id = 0;
  uint8_t kind = 0;
  ThreadClock value;
  const char* kind_name = nullptr;  // the row's kind name (as registered): the kClockGone refusal names it (R414 C-4)
};
struct ClockKey {
  ThreadClock* clock = nullptr;
  uint32_t thread_id = 0;
  bool operator==(const ClockKey&) const = default;
};
struct ClockSnapshot {
  ClockResult result;                // kOk, or kUnparkedClock naming the first kind-0 row
  std::vector<ClockCopy> copied;     // every kind 1 and kind 2 row, whole
  std::vector<ClockKey> registered;  // every row registered at the snapshot (any kind)
  uint32_t n = 0, k1 = 0, k2 = 0, k3 = 0;  // on kOk n = k1 + k2 + k3
};

class ClockRegistry {
 public:
  void Register(ThreadClock* c, uint32_t thread_id, uint8_t kind, const char* kind_name);
  void Unregister(ThreadClock* c, uint32_t thread_id);
  ClockSnapshot Snapshot() const;
  // Writes nothing: the refusals Restore gives (the snapshot's own, kClockAfterSnapshot, kClockGone).
  ClockResult Check(const ClockSnapshot& snap) const;
  // Check first, every row before any write; then each copied struct written back whole. A refusal writes nothing.
  ClockResult Restore(const ClockSnapshot& snap);
  size_t Size() const;

 private:
  struct Row {
    ThreadClock* clock;
    uint32_t thread_id;
    uint8_t kind;
    const char* kind_name;
  };
  ClockResult CheckLocked(const ClockSnapshot& snap) const;
  mutable std::mutex mu_;
  std::vector<Row> rows_;
};
ClockRegistry& TheClocks();  // the one process-wide instance

// ---- snapshot structs (G4-T) ----
template <size_t N>
struct CountersSnap {
  std::array<uint32_t, N> values{};
  bool operator==(const CountersSnap&) const = default;
};
struct UnitsSnap {
  uint64_t units = 0;
  bool init = false;
  bool operator==(const UnitsSnap&) const = default;
};
struct AudioSnap {
  uint64_t done = 0, budget = 0, lock_base = 0;
  bool operator==(const AudioSnap&) const = default;
};

}  // namespace doa4::rb::rewind
