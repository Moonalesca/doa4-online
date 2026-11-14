// The retail online proof's asynchronous answers completed later (Task 5 round 4, build rp5e, ruling R53). No SDK: the
// host test (tests/host/rp_async_host_test.cpp) builds rp_async.cpp alone; rp_live.cpp keeps a Queue under its mutex.
//
// The property: a request the game starts with XMsgStartIORequest(Ex) and the stand-in answers is reported pending by
// the start call (the SDK marks the overlapped X_ERROR_IO_PENDING and returns it) and is completed by the stand-in's
// frame step (rp::OnFrame, the main thread, before the game's frame function) at a later frame, never inside the call
// and never before the frame after it; the answer (its checked reads and writes of guest memory) runs at completion.
// Between the call and the completion the game sees what a console shows: a request still pending.
//
// Timing (two skippable built-in names, rp_answers.h): async_later given: completion is deferred; skipped: the SDK
// completes inside the call, as build rp5d did (the hook members stay empty). async_short given: kShortDelay frames;
// skipped: kLongDelay frames (about what a network takes). A request made at frame c with delay d is due at the first
// frame step whose frame f has f - c >= max(d, 1) (unsigned, so a frame counter that wraps keeps the rule).
//
// Edges (each a decision, rp_live.cpp follows them):
//   - a second request on an overlapped that is still pending replaces the pending one: the older is dropped, never
//     completed (the reference supersedes it the same way, fork: src/xenia/kernel/kernel_state.cc:1262-1267);
//   - a cancel (XMsgCancelIORequest) of a pending request removes it and completes it now with X_ERROR_CANCELLED and
//     HRESULT_FROM_WIN32 of it, length 0 (fork: kernel_state.cc:1337-1353, xam_msg.cc:87-105); a cancel of anything
//     else takes the SDK's own path;
//   - more than kMaxPending requests pending: the newest is refused, completed at once with X_E_FAIL (the code the
//     reference gives a message it cannot serve, fork: src/xenia/kernel/xam/apps/xlivebase_app.cc:363-370), and logged;
//   - the request's message buffer is copied at the call (at most kMaxCopy bytes), as the reference copies it
//     (fork: src/xenia/kernel/xam/app_manager.cc:63-78); everything it points to is read at completion through the
//     checks of rounds 3 and 4, and a failed check completes the request with the answer's own error and writes nothing;
//   - a request still pending when the game quits is never completed (the frame step stops; nothing is freed).
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace doa4::rp::async {

inline constexpr uint32_t kShortDelay = 2;   // async_short: one whole game frame sees the request pending
inline constexpr uint32_t kLongDelay = 30;   // skip async_short: half a second at 60 frames a second
inline constexpr size_t kMaxPending = 8;     // requests pending at once
inline constexpr uint32_t kMaxCopy = 0x400;  // bytes of a message buffer copied at the call

inline constexpr uint32_t kPending = 997;                   // X_ERROR_IO_PENDING
inline constexpr uint32_t kCancelled = 0x4C7;               // X_ERROR_CANCELLED
inline constexpr uint32_t kCancelledExtended = 0x800704C7;  // HRESULT_FROM_WIN32(X_ERROR_CANCELLED)
inline constexpr uint32_t kRefused = 0x80004005;            // X_E_FAIL

struct Timing {
  bool later = false;  // completion deferred (async_later given)
  uint32_t delay = 0;  // frames (with later)
  bool operator==(const Timing&) const = default;
};
Timing TimingFor(bool skip_later, bool skip_short);

// True when a request made at `call_frame` with `delay` is due at the frame step of `frame`.
bool Due(uint32_t call_frame, uint32_t delay, uint32_t frame);

// The bytes of the message buffer copied at the call: `length` when the buffer is non-zero and 1 <= length <=
// kMaxCopy; otherwise nothing is copied (no value) and the answer is given buffer 0, which its checks refuse.
std::optional<uint32_t> CopySize(uint32_t buffer, uint32_t length);

struct Request {
  uint32_t overlapped = 0, app = 0, message = 0;
  uint32_t buffer = 0;  // the guest's own buffer (for the log)
  uint32_t copy = 0;    // the guest address of the copy (0: none)
  uint32_t length = 0;
  uint32_t call_frame = 0, delay = 0;
  bool operator==(const Request&) const = default;
};

enum class Added { kTaken, kReplaced, kRefused };

class Queue {
 public:
  // Adds `r`. kReplaced: a request on the same overlapped was pending and is dropped (`*dropped` set to it); kRefused:
  // kMaxPending were pending and `r` is not added.
  Added Add(const Request& r, std::optional<Request>* dropped);
  // Removes and returns every request due at `frame`, in the order they were added.
  std::vector<Request> TakeDue(uint32_t frame);
  // Removes and returns the request pending on `overlapped`, if any.
  std::optional<Request> Cancel(uint32_t overlapped);
  size_t Size() const { return q_.size(); }

 private:
  std::vector<Request> q_;
};

// What the overlapped is completed with: result, extended error, length.
struct Completion {
  uint32_t result = 0, extended = 0, length = 0;
  bool operator==(const Completion&) const = default;
};
// An answer's result, completed with the values the SDK's immediate completion uses for it (KernelState::
// CompleteOverlappedImmediate: extended error = result; length 0 on success, 0xFFFFFFFF otherwise), so the deferred and
// the inline routes differ in timing only.
Completion CompletionFor(uint32_t result);
// A cancelled request (fork: kernel_state.cc:1350-1351).
Completion CancelledCompletion();

}  // namespace doa4::rp::async
