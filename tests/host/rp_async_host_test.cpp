// Host test for the retail online proof's asynchronous answers completed later (src/retail/rp_async.h, rp_async.cpp;
// Task 5 round 4, ruling R53). Built and run by run_rp_async_test.bat. Writes no file.
//
// Fixtures are chosen so the likeliest wrong versions fail: a due rule off by one frame (> for >=, or due in the call's
// own frame with delay 0), the two delays swapped, a frame counter that wraps, a copy bound one byte loose, a queue
// bound one loose, a replacement that keeps the older request or grows the queue, due requests out of their order, and
// the completion values of the SDK's immediate route (length 0 on success, 0xFFFFFFFF on failure) mixed up.
// Round 3a: a copy one byte shorter than the answer's request (review F4: a need ignored, or tested with > for >=),
// and the running state of review F3: a take that drops the request at once (a restart or a cancel during its answer
// would then complete twice), a running request taken again, a restart that completes the running one, a cancel of a
// running one that completes it at once or never, a finish that completes twice.

#include "../../src/retail/rp_async.h"

#include <cstdint>
#include <cstdio>
#include <optional>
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

using namespace doa4::rp::async;

static Request Req(uint32_t overlapped, uint32_t call_frame, uint32_t delay, uint32_t message = 0x000B0021) {
  Request r;
  r.overlapped = overlapped;
  r.app = 0xFB;
  r.message = message;
  r.buffer = 0x7018F500;
  r.copy = 0x40001000 + overlapped % 0x1000;
  r.length = 0x1C;
  r.call_frame = call_frame;
  r.delay = delay;
  return r;
}

// Round 3a: the frame step's whole turn, take then finish each taken request (each must finish kComplete).
static std::vector<Request> TakeAll(Queue& q, uint32_t frame) {
  std::vector<Request> d = q.TakeDue(frame);
  for (const Request& r : d) CHECK(q.Finish(r) == Finished::kComplete);
  return d;
}

int main() {
  {  // the two names' effect: async_later decides deferred or inline, async_short the delay (2 or 30)
    CHECK(kShortDelay == 2u && kLongDelay == 30u);
    CHECK(TimingFor(false, false) == (Timing{true, 2}));
    CHECK(TimingFor(false, true) == (Timing{true, 30}));
    CHECK(!TimingFor(true, false).later);
    CHECK(!TimingFor(true, true).later);
  }
  {  // when a request is due: f - c >= max(d, 1)
    // delay 2, called in frame 6: pending through frames 6 and 7, due at the frame step of 8 and after
    CHECK(!Due(6, 2, 6));
    CHECK(!Due(6, 2, 7));
    CHECK(Due(6, 2, 8));
    CHECK(Due(6, 2, 9));
    // delay 30
    CHECK(!Due(100, 30, 129));
    CHECK(Due(100, 30, 130));
    // delay 1, and delay 0 taken as 1: never in the call's own frame, due at the next frame step
    CHECK(!Due(6, 1, 6));
    CHECK(Due(6, 1, 7));
    CHECK(!Due(6, 0, 6));
    CHECK(Due(6, 0, 7));
    // a counter that wraps
    CHECK(!Due(0xFFFFFFFFu, 2, 0));
    CHECK(Due(0xFFFFFFFFu, 2, 1));
    CHECK(!Due(0xFFFFFFFEu, 2, 0xFFFFFFFFu));
  }
  {  // the copy of the message buffer: 1 to kMaxCopy bytes from a non-zero buffer
    CHECK(kMaxCopy == 0x400u);
    CHECK(CopySize(0x7018F500, 0x1C, 0) == std::optional<uint32_t>(0x1C));
    CHECK(CopySize(0x7018F3D0, 0x28, 0) == std::optional<uint32_t>(0x28));
    CHECK(CopySize(0x7018F500, 1, 0) == std::optional<uint32_t>(1));
    CHECK(CopySize(0x7018F500, 0x400, 0) == std::optional<uint32_t>(0x400));
    CHECK(!CopySize(0x7018F500, 0x401, 0));
    CHECK(!CopySize(0x7018F500, 0, 0));
    CHECK(!CopySize(0, 0x1C, 0));
    CHECK(!CopySize(0x7018F500, 0xFFFFFFFFu, 0));
  }
  {  // round 3a (review F4): no copy shorter than the request the answer reads (0x1C stats, 0x28 storage path, 4 the
     // enumerate task's pointer); a longer one is copied whole; the other bounds hold with a need as before
    CHECK(CopySize(0x7018F500, 0x1C, 0x1C) == std::optional<uint32_t>(0x1C));
    CHECK(!CopySize(0x7018F500, 0x1B, 0x1C));  // one byte short
    CHECK(CopySize(0x7018F500, 0x1D, 0x1C) == std::optional<uint32_t>(0x1D));
    CHECK(CopySize(0x7018F3D0, 0x28, 0x28) == std::optional<uint32_t>(0x28));
    CHECK(!CopySize(0x7018F3D0, 0x1C, 0x28));  // a stats-sized length for a storage path request
    CHECK(!CopySize(0x7018F3D0, 3, 4));
    CHECK(CopySize(0x7018F3D0, 4, 4) == std::optional<uint32_t>(4));
    CHECK(!CopySize(0x7018F500, 0, 0x1C));
    CHECK(!CopySize(0, 0x1C, 0x1C));
    CHECK(!CopySize(0x7018F500, 0x401, 0x1C));
    CHECK(CopySize(0x7018F500, 0x400, 0x400) == std::optional<uint32_t>(0x400));
    CHECK(!CopySize(0x7018F500, 0x400, 0x401));  // a need above the copy bound is never met
  }
  {  // the queue: taken, then due in the order added; requests not yet due stay
    Queue q;
    std::optional<Request> dropped;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2, 0x0005000A), c = Req(0x401DB000, 7, 2);
    CHECK(q.Add(a, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Add(b, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Add(c, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Size() == 3);
    CHECK(TakeAll(q, 7).empty() && q.Size() == 3);
    const std::vector<Request> due8 = TakeAll(q, 8);
    CHECK(due8.size() == 2 && due8[0] == a && due8[1] == b);
    CHECK(q.Size() == 1);
    CHECK(TakeAll(q, 8).empty());  // taken once
    const std::vector<Request> due9 = TakeAll(q, 9);
    CHECK(due9.size() == 1 && due9[0] == c && q.Size() == 0);
  }
  {  // the order on the queue's first take (probe r4 018: a take that reverses the queue survived the checks above,
     // which each made an even number of takes before reading the order)
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2, 0x0005000A), c = Req(0x401DB000, 6, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(b, nullptr) == Added::kTaken && q.Add(c, nullptr) == Added::kTaken);
    const std::vector<Request> d = TakeAll(q, 8);
    CHECK(d.size() == 3 && d[0] == a && d[1] == b && d[2] == c);
  }
  {  // each request keeps its own delay (a long one does not hold a short one behind it)
    Queue q;
    const Request slow = Req(0x1000, 10, 30), fast = Req(0x2000, 11, 2);
    CHECK(q.Add(slow, nullptr) == Added::kTaken && q.Add(fast, nullptr) == Added::kTaken);
    const std::vector<Request> d = TakeAll(q, 13);
    CHECK(d.size() == 1 && d[0] == fast);
    const std::vector<Request> d2 = TakeAll(q, 40);
    CHECK(d2.size() == 1 && d2[0] == slow);
  }
  {  // a second request on a pending overlapped replaces it: the older is handed back, never completed; the newer is
     // due by its own call frame and goes after the others
    Queue q;
    std::optional<Request> dropped;
    const Request first = Req(0x401DAA74, 3, 2), other = Req(0x401DAE84, 4, 2), again = Req(0x401DAA74, 4, 2, 0x000B0022);
    CHECK(q.Add(first, &dropped) == Added::kTaken);
    CHECK(q.Add(other, &dropped) == Added::kTaken);
    CHECK(q.Add(again, &dropped) == Added::kReplaced && dropped && *dropped == first);
    CHECK(q.Size() == 2);
    CHECK(TakeAll(q, 5).empty());  // first would have been due at 5: it is gone
    const std::vector<Request> d = TakeAll(q, 6);
    CHECK(d.size() == 2 && d[0] == other && d[1] == again);
    // a replacement without an out pointer still replaces
    CHECK(q.Add(first, nullptr) == Added::kTaken && q.Add(again, nullptr) == Added::kReplaced && q.Size() == 1);
  }
  {  // the bound: kMaxPending pending, the next new overlapped is refused (not added); a replacement still goes in
    CHECK(kMaxPending == 8u);
    Queue q;
    std::optional<Request> dropped;
    for (uint32_t i = 0; i < 8; ++i) CHECK(q.Add(Req(0x1000 + 0x20 * i, 1, 2), &dropped) == Added::kTaken);
    CHECK(q.Size() == 8);
    CHECK(q.Add(Req(0x2000, 1, 2), &dropped) == Added::kRefused && !dropped);
    CHECK(q.Size() == 8);
    CHECK(q.Add(Req(0x1000 + 0x20 * 3, 2, 2, 0x5000A), &dropped) == Added::kReplaced && dropped &&
          dropped->call_frame == 1);
    CHECK(q.Size() == 8);
    const std::vector<Request> d = TakeAll(q, 3);
    CHECK(d.size() == 7);  // the replacement (called at 2) is due at 4
    CHECK(TakeAll(q, 4).size() == 1 && q.Size() == 0);
    // room again once the queue has drained below the bound
    CHECK(q.Add(Req(0x2000, 5, 2), &dropped) == Added::kTaken);
  }
  {  // a cancel removes the pending request and hands it back; anything else is not the queue's
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(b, nullptr) == Added::kTaken);
    std::optional<Request> got;
    CHECK(q.Cancel(0x401DAE84, &got) == Cancelled::kRemoved);
    CHECK(got && *got == b && q.Size() == 1);
    CHECK(q.Cancel(0x401DAE84, &got) == Cancelled::kNone);
    CHECK(q.Cancel(0x12345678, &got) == Cancelled::kNone);
    const std::vector<Request> d = TakeAll(q, 8);
    CHECK(d.size() == 1 && d[0] == a);
  }
  // ---- round 3a (review F3): a taken request is running until the frame step finishes it ----
  {  // taken once, running until Finish, finished once
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 30);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(b, nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(8);
    CHECK(d.size() == 1 && d[0] == a);
    CHECK(q.Size() == 2 && q.Running() == 1);  // still the queue's while its answer runs
    CHECK(q.TakeDue(9).empty());               // a running request is not taken again
    CHECK(q.Finish(a) == Finished::kComplete);
    CHECK(q.Size() == 1 && q.Running() == 0);
    CHECK(q.Finish(a) == Finished::kSuperseded);  // a second finish completes nothing
    CHECK(q.Finish(b) == Finished::kSuperseded);  // b is pending, not running: not the frame step's to finish
    CHECK(q.Size() == 1);
  }
  {  // a restart on the overlapped while its request runs: the running one is superseded, never completed; the new one
     // is pending by its own call frame
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), again = Req(0x401DAA74, 8, 2, 0x0005000A);
    CHECK(q.Add(a, nullptr) == Added::kTaken);
    CHECK(q.TakeDue(8).size() == 1);
    std::optional<Request> dropped;
    CHECK(q.Add(again, &dropped) == Added::kSuperseded);
    CHECK(!dropped);  // the running request's copy stays with the frame step
    CHECK(q.Size() == 1 && q.Running() == 0);
    CHECK(q.Finish(a) == Finished::kSuperseded);
    CHECK(q.Size() == 1);  // the newer one is untouched by the older one's finish
    CHECK(q.TakeDue(9).empty());
    const std::vector<Request> d = TakeAll(q, 10);
    CHECK(d.size() == 1 && d[0] == again && q.Size() == 0);
  }
  {  // a cancel while it runs: marked, completed once as cancelled by its Finish
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken);
    CHECK(q.TakeDue(8).size() == 1);
    std::optional<Request> removed;
    CHECK(q.Cancel(0x401DAA74, &removed) == Cancelled::kRunning);
    CHECK(!removed);  // not handed back: the canceller completes nothing
    CHECK(q.Cancel(0x401DAA74, &removed) == Cancelled::kRunning && !removed);  // again: still once
    CHECK(q.Finish(a) == Finished::kCancelled);
    CHECK(q.Size() == 0);
    CHECK(q.Cancel(0x401DAA74, &removed) == Cancelled::kNone);
  }
  {  // a cancel, then a restart, while it runs: the restart supersedes it; a cancel then takes the new pending one
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), again = Req(0x401DAA74, 8, 2, 0x0005000A);
    CHECK(q.Add(a, nullptr) == Added::kTaken);
    CHECK(q.TakeDue(8).size() == 1);
    std::optional<Request> removed;
    CHECK(q.Cancel(0x401DAA74, &removed) == Cancelled::kRunning);
    CHECK(q.Add(again, nullptr) == Added::kSuperseded);
    CHECK(q.Finish(a) == Finished::kSuperseded);
    CHECK(q.Cancel(0x401DAA74, &removed) == Cancelled::kRemoved && removed && *removed == again);
    CHECK(q.Size() == 0);
  }
  {  // running requests count toward the bound; a request on an overlapped already in the queue is never refused
    Queue q;
    for (uint32_t i = 0; i < 8; ++i) CHECK(q.Add(Req(0x1000 + 0x20 * i, 1, 2), nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(3);
    CHECK(d.size() == 8 && q.Running() == 8);
    CHECK(q.Add(Req(0x2000, 3, 2), nullptr) == Added::kRefused);
    CHECK(q.Add(Req(0x1000, 3, 2, 0x5000A), nullptr) == Added::kSuperseded);  // at the bound
    CHECK(q.Size() == 8 && q.Running() == 7);
    CHECK(d.size() == 8 && q.Finish(d[0]) == Finished::kSuperseded);  // size first: no index past a short take
    CHECK(d.size() == 8 && q.Finish(d[1]) == Finished::kComplete);
    CHECK(q.Size() == 7);
    CHECK(q.Add(Req(0x2000, 3, 2), nullptr) == Added::kTaken);  // room again
  }
  {  // Task 7 round 3b (review M-b): a declined start on an overlapped supersedes a pending answered request: dropped,
     // handed back once, never taken or completed afterwards; other overlappeds are untouched
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2, 0x000B0016), other = Req(0x401DAE84, 10, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(other, nullptr) == Added::kTaken);
    std::optional<Request> got;
    CHECK(q.Supersede(0x82E6DB20, &got) == Superseded::kDropped);
    CHECK(got.has_value() && *got == a);
    CHECK(q.Size() == 1);
    std::optional<Request> again;
    CHECK(q.Supersede(0x82E6DB20, &again) == Superseded::kNone && !again.has_value());  // dropped once only
    const std::vector<Request> d = q.TakeDue(12);
    CHECK(d.size() == 1 && d[0] == other);  // the dropped one is never taken
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kNone);
    CHECK(q.Supersede(0x12345678, nullptr) == Superseded::kNone);  // nothing there
  }
  {  // M-b: a declined start on the overlapped of a running answered request: it finishes without writing (Finish says
     // kSuperseded), a cancel of the overlapped is then not the queue's, and the bound counts it no more
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2, 0x000B0010);
    CHECK(q.Add(a, nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(12);
    CHECK(d.size() == 1 && q.Running() == 1);
    std::optional<Request> got;
    CHECK(q.Supersede(0x82E6DB20, &got) == Superseded::kRunning);
    CHECK(!got.has_value());  // its copy stays with the frame step
    CHECK(q.Size() == 0 && q.Running() == 0);
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kNone);
    CHECK(d.size() == 1 && q.Finish(d[0]) == Finished::kSuperseded);
    // a newer answered start after the declined one is a request of its own: taken, completed
    const Request b = Req(0x82E6DB20, 13, 2, 0x000B0016);
    CHECK(q.Add(b, nullptr) == Added::kTaken);
    const std::vector<Request> d2 = q.TakeDue(15);
    CHECK(d2.size() == 1 && d2[0] == b && q.Finish(b) == Finished::kComplete);
  }
  {  // M-b: a running request cancelled, then superseded by a declined start: completed by nobody (the SDK's own
     // completion of the newer message stands)
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.TakeDue(12).size() == 1);
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kRunning);
    CHECK(q.Supersede(0x82E6DB20, nullptr) == Superseded::kRunning);
    CHECK(q.Finish(a) == Finished::kSuperseded);
  }
  {  // review M-a: who settles a cancel. Running: the SDK's own cancel (it waits on the event the frame step's completion
     // sets), except on the completing thread itself; pending: the hook; nothing: the SDK
    CHECK(!CancelSettledHere(Cancelled::kRunning, false));
    CHECK(CancelSettledHere(Cancelled::kRunning, true));
    CHECK(CancelSettledHere(Cancelled::kRemoved, false) && CancelSettledHere(Cancelled::kRemoved, true));
    CHECK(!CancelSettledHere(Cancelled::kNone, false) && !CancelSettledHere(Cancelled::kNone, true));
    // the running request handed to the SDK is still marked: its finish completes it as cancelled, once
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.TakeDue(12).size() == 1);
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kRunning);
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kRunning);  // a second cancel while it runs: still running
    CHECK(q.Finish(a) == Finished::kCancelled);
    CHECK(q.Finish(a) == Finished::kSuperseded && q.Size() == 0);
  }
  {  // review m4 (R96): a running request whose answer asks again is pending again, due kRetryDelay frame later, with
     // one more retry; not due at the frame it was put back; the retried request is the one taken next
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2, 0x000B0016);
    CHECK(q.Add(a, nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(12);
    CHECK(d.size() == 1 && q.Retry(a, 12) == Retried::kRequeued);
    CHECK(q.Size() == 1 && q.Running() == 0);
    CHECK(q.TakeDue(12).empty());  // not at the same frame step
    const std::vector<Request> d2 = q.TakeDue(13);
    CHECK(d2.size() == 1 && d2[0].retries == 1 && d2[0].call_frame == 12 && d2[0].delay == kRetryDelay &&
          d2[0].copy == a.copy && d2[0].overlapped == a.overlapped);
    CHECK(d2.size() == 1 && q.Retry(d2[0], 13) == Retried::kRequeued);
    const std::vector<Request> d3 = q.TakeDue(14);
    CHECK(d3.size() == 1 && d3[0].retries == 2 && q.Finish(d3[0]) == Finished::kComplete && q.Size() == 0);
    CHECK(q.Finish(a) == Finished::kSuperseded);  // the original form is no longer in the queue
    CHECK(kMaxRetries == 3 && kRetryDelay == 1);
  }
  {  // m4: a retry asked while a cancel came: cancelled (removed); after a newer start or a declined start: superseded
    Queue q;
    const Request a = Req(0x82E6DB20, 10, 2, 0x000B0016);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.TakeDue(12).size() == 1);
    CHECK(q.Cancel(0x82E6DB20, nullptr) == Cancelled::kRunning);
    CHECK(q.Retry(a, 12) == Retried::kCancelled && q.Size() == 0);
    Queue q2;
    CHECK(q2.Add(a, nullptr) == Added::kTaken && q2.TakeDue(12).size() == 1);
    const Request b = Req(0x82E6DB20, 12, 2, 0x000B0010);
    CHECK(q2.Add(b, nullptr) == Added::kSuperseded);
    CHECK(q2.Retry(a, 12) == Retried::kSuperseded && q2.Size() == 1);  // b stays, pending
    Queue q3;
    CHECK(q3.Add(a, nullptr) == Added::kTaken && q3.TakeDue(12).size() == 1);
    CHECK(q3.Supersede(0x82E6DB20, nullptr) == Superseded::kRunning);
    CHECK(q3.Retry(a, 12) == Retried::kSuperseded && q3.Size() == 0);
  }
  {  // what the overlapped is completed with
    CHECK(CompletionFor(0) == (Completion{0, 0, 0}));
    CHECK(CompletionFor(0x80070057u) == (Completion{0x80070057u, 0x80070057u, 0xFFFFFFFFu}));
    CHECK(CompletionFor(0x80151802u) == (Completion{0x80151802u, 0x80151802u, 0xFFFFFFFFu}));
    CHECK(CancelledCompletion() == (Completion{0x4C7u, 0x800704C7u, 0}));
    CHECK(kPending == 997u && kRefused == 0x80004005u && kCancelled == 0x4C7u && kCancelledExtended == 0x800704C7u);
  }
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
