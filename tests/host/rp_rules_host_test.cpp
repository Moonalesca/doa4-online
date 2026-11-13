// Host test for the retail online proof's stand-in rules (src/retail/rp_rules.h, rp_rules.cpp): the loopback mapping
// both ways, the copy's own address structure, the Live id and the sign-in screen's notification schedule. Built and
// run by run_rp_rules_test.bat. Writes no file.
//
// Fixtures are chosen so the likeliest wrong versions fail: copy 1 and copy 2 both mapped (an index or port off by one
// swaps them or lands on 7300/7303); addresses whose octets differ so a byte-order slip shows (10.99.0.2 is 0x0A630002,
// never 0x0200630A); the port 1000 (0x03E8) whose two bytes differ; the delayed pair asked for on the start frame and
// on every frame up to the due one.

#include "../../src/retail/rp_rules.h"

#include <cstdio>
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

using namespace doa4::rp;

int main() {
  {  // the copy's guest address and Live id
    CHECK(GuestAddress(1) == 0x0A630001u);
    CHECK(GuestAddress(2) == 0x0A630002u);
    CHECK(Xuid(1) == 0x0009000000000001ull);
    CHECK(Xuid(2) == 0x0009000000000002ull);
  }
  {  // guest to host: 10.99.0.<k>:1000 -> 127.0.0.1:(7300 + k), for k 1 and 2 only
    CHECK(GuestToHost({0x0A630001u, 1000}) == (Endpoint{0x7F000001u, 7301}));
    CHECK(GuestToHost({0x0A630002u, 1000}) == (Endpoint{0x7F000001u, 7302}));
    CHECK(!GuestToHost({0x0A630000u, 1000}));  // k 0
    CHECK(!GuestToHost({0x0A630003u, 1000}));  // k 3
    CHECK(!GuestToHost({0x0A630001u, 1001}));  // another port
    CHECK(!GuestToHost({0x0A630001u, 0xE803}));  // 1000 with its bytes swapped
    CHECK(!GuestToHost({0x0100630Au, 1000}));  // 10.99.0.1 with its bytes swapped
    CHECK(!GuestToHost({0x0A640001u, 1000}));  // 10.100.0.1
    CHECK(!GuestToHost({0x7F000001u, 7301}));  // a host endpoint is not a guest one
    CHECK(!GuestToHost({0xFFFFFFFFu, 1000}));  // broadcast
  }
  {  // host to guest: 127.0.0.1:(7300 + k) -> 10.99.0.<k>:1000, for k 1 and 2 only
    CHECK(HostToGuest({0x7F000001u, 7301}) == (Endpoint{0x0A630001u, 1000}));
    CHECK(HostToGuest({0x7F000001u, 7302}) == (Endpoint{0x0A630002u, 1000}));
    CHECK(!HostToGuest({0x7F000001u, 7300}));
    CHECK(!HostToGuest({0x7F000001u, 7303}));
    CHECK(!HostToGuest({0x7F000002u, 7301}));  // 127.0.0.2
    CHECK(!HostToGuest({0x0100007Fu, 7301}));  // 127.0.0.1 with its bytes swapped
    CHECK(!HostToGuest({0x7F000001u, 0x851C}));  // 7301 with its bytes swapped
    CHECK(!HostToGuest({0xC0A80001u, 7301}));  // a LAN sender
    // the two directions are inverses on the mapped endpoints
    for (int k = 1; k <= 2; ++k) {
      const auto h = GuestToHost({GuestAddress(k), 1000});
      CHECK(h && HostToGuest(*h) == (Endpoint{GuestAddress(k), 1000}));
    }
  }
  {  // bind: always 127.0.0.1; the game's port 1000 becomes 7300 + index; other ports kept
    CHECK(BindHost({0x00000000u, 1000}, 1) == (Endpoint{0x7F000001u, 7301}));
    CHECK(BindHost({0x00000000u, 1000}, 2) == (Endpoint{0x7F000001u, 7302}));
    CHECK(BindHost({0x0A630002u, 1000}, 2) == (Endpoint{0x7F000001u, 7302}));
    CHECK(BindHost({0xC0A80005u, 1000}, 1) == (Endpoint{0x7F000001u, 7301}));
    CHECK(BindHost({0x00000000u, 0}, 1) == (Endpoint{0x7F000001u, 0}));
    CHECK(BindHost({0x00000000u, 3074}, 2) == (Endpoint{0x7F000001u, 3074}));
  }
  {  // the XNADDR bytes of copy 2 (copy 1 differs in the four address copies and the last MAC byte only)
    const std::array<uint8_t, 36> want2 = {
        10, 99, 0, 2,                     // ina
        10, 99, 0, 2,                     // inaOnline
        0x03, 0xE8,                       // wPortOnline 1000, big-endian
        0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 2,  // abEnet
        10, 99, 0, 2,                     // abOnline.ina
        0, 0, 0, 0,                       // spi
        0, 0, 0, 0, 0, 0, 0, 0,           // xbox_id
        1,                                // platform_type Xbox360
        0, 0, 0};
    CHECK(XnAddrBytes(2) == want2);
    std::array<uint8_t, 36> want1 = want2;
    want1[3] = want1[7] = want1[15] = want1[19] = 1;
    CHECK(XnAddrBytes(1) == want1);
    CHECK(kXnAddrStatus == 0xE4u);
  }
  {  // the schedule: 9 with 1 at the start; 0xA with 1 then 9 with 0 exactly kSigninUiDelay (12) frames later, once
    CHECK(kSigninUiDelay == 12);
    SigninSchedule s;
    CHECK(!s.Pending());
    CHECK(s.Due(0).empty());
    std::vector<Notification> now;
    CHECK(s.Start(1758, now));
    CHECK(now == (std::vector<Notification>{{0x9, 1}}));
    CHECK(s.Pending());
    bool early = false;
    for (uint32_t f = 1758; f < 1770; ++f) early = early || !s.Due(f).empty();
    CHECK(!early);  // not on the start frame, not on any frame before 1770
    CHECK(s.Due(1770) == (std::vector<Notification>{{0xA, 1}, {0x9, 0}}));
    CHECK(!s.Pending());
    CHECK(s.Due(1770).empty());  // once
    CHECK(s.Due(5000).empty());
    // a second start while pending gives nothing and is refused; after the pair it starts again
    SigninSchedule t;
    std::vector<Notification> a, b;
    CHECK(t.Start(10, a));
    CHECK(!t.Start(15, b) && b.empty());
    CHECK(t.Due(21).empty());  // the first start's due frame stands (22), the refused one moved nothing
    CHECK(t.Due(22).size() == 2);
    std::vector<Notification> c;
    CHECK(t.Start(30, c) && c.size() == 1);
    // a frame skipped (the hook ran late): the pair comes on the first frame at or after the due one
    CHECK(t.Due(41).empty());
    CHECK(t.Due(45).size() == 2);
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
