// Host test for the retail online proof's asynchronous answers completed later (src/retail/rp_async.h, rp_async.cpp;
// Task 5 round 4, ruling R53). Built and run by run_rp_async_test.bat. Writes no file.
//
// Fixtures are chosen so the likeliest wrong versions fail: a due rule off by one frame (> for >=, or due in the call's
// own frame with delay 0), the two delays swapped, a frame counter that wraps, a copy bound one byte loose, a queue
// bound one loose, a replacement that keeps the older request or grows the queue, due requests out of their order, and
// the completion values of the SDK's immediate route (length 0 on success, 0xFFFFFFFF on failure) mixed up.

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
    CHECK(CopySize(0x7018F500, 0x1C) == std::optional<uint32_t>(0x1C));
    CHECK(CopySize(0x7018F3D0, 0x28) == std::optional<uint32_t>(0x28));
    CHECK(CopySize(0x7018F500, 1) == std::optional<uint32_t>(1));
    CHECK(CopySize(0x7018F500, 0x400) == std::optional<uint32_t>(0x400));
    CHECK(!CopySize(0x7018F500, 0x401));
    CHECK(!CopySize(0x7018F500, 0));
    CHECK(!CopySize(0, 0x1C));
    CHECK(!CopySize(0x7018F500, 0xFFFFFFFFu));
  }
  {  // the queue: taken, then due in the order added; requests not yet due stay
    Queue q;
    std::optional<Request> dropped;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2, 0x0005000A), c = Req(0x401DB000, 7, 2);
    CHECK(q.Add(a, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Add(b, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Add(c, &dropped) == Added::kTaken && !dropped);
    CHECK(q.Size() == 3);
    CHECK(q.TakeDue(7).empty() && q.Size() == 3);
    const std::vector<Request> due8 = q.TakeDue(8);
    CHECK(due8.size() == 2 && due8[0] == a && due8[1] == b);
    CHECK(q.Size() == 1);
    CHECK(q.TakeDue(8).empty());  // taken once
    const std::vector<Request> due9 = q.TakeDue(9);
    CHECK(due9.size() == 1 && due9[0] == c && q.Size() == 0);
  }
  {  // the order on the queue's first take (probe r4 018: a take that reverses the queue survived the checks above,
     // which each made an even number of takes before reading the order)
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2, 0x0005000A), c = Req(0x401DB000, 6, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(b, nullptr) == Added::kTaken && q.Add(c, nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(8);
    CHECK(d.size() == 3 && d[0] == a && d[1] == b && d[2] == c);
  }
  {  // each request keeps its own delay (a long one does not hold a short one behind it)
    Queue q;
    const Request slow = Req(0x1000, 10, 30), fast = Req(0x2000, 11, 2);
    CHECK(q.Add(slow, nullptr) == Added::kTaken && q.Add(fast, nullptr) == Added::kTaken);
    const std::vector<Request> d = q.TakeDue(13);
    CHECK(d.size() == 1 && d[0] == fast);
    const std::vector<Request> d2 = q.TakeDue(40);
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
    CHECK(q.TakeDue(5).empty());  // first would have been due at 5: it is gone
    const std::vector<Request> d = q.TakeDue(6);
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
    const std::vector<Request> d = q.TakeDue(3);
    CHECK(d.size() == 7);  // the replacement (called at 2) is due at 4
    CHECK(q.TakeDue(4).size() == 1 && q.Size() == 0);
    // room again once the queue has drained below the bound
    CHECK(q.Add(Req(0x2000, 5, 2), &dropped) == Added::kTaken);
  }
  {  // a cancel removes the pending request and hands it back; anything else is not the queue's
    Queue q;
    const Request a = Req(0x401DAA74, 6, 2), b = Req(0x401DAE84, 6, 2);
    CHECK(q.Add(a, nullptr) == Added::kTaken && q.Add(b, nullptr) == Added::kTaken);
    const std::optional<Request> got = q.Cancel(0x401DAE84);
    CHECK(got && *got == b && q.Size() == 1);
    CHECK(!q.Cancel(0x401DAE84));
    CHECK(!q.Cancel(0x12345678));
    const std::vector<Request> d = q.TakeDue(8);
    CHECK(d.size() == 1 && d[0] == a);
  }
  {  // what the overlapped is completed with
    CHECK(CompletionFor(0) == (Completion{0, 0, 0}));
    CHECK(CompletionFor(0x80070057u) == (Completion{0x80070057u, 0x80070057u, 0xFFFFFFFFu}));
    CHECK(CompletionFor(0x80151802u) == (Completion{0x80151802u, 0x80151802u, 0xFFFFFFFFu}));
    CHECK(CancelledCompletion() == (Completion{0x4C7u, 0x800704C7u, 0}));
    CHECK(kPending == 997u && kRefused == 0x80004005u && kCancelled == 0x4C7u && kCancelledExtended == 0x800704C7u);
  }
  std::printf("%s: %d checks, %d failures\n", g_failures == 0 ? "PASSED" : "FAILED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
