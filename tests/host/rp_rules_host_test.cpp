// Host test for the retail online proof's stand-in rules (src/retail/rp_rules.h, rp_rules.cpp): the loopback mapping
// both ways, the copy's own address structure, the Live id and the sign-in screen's notification schedule. Built and
// run by run_rp_rules_test.bat. Writes no file.
//
// Fixtures are chosen so the likeliest wrong versions fail: copy 1 and copy 2 both mapped (an index or port off by one
// swaps them or lands on 7300/7303); addresses whose octets differ so a byte-order slip shows (10.99.0.2 is 0x0A630002,
// never 0x0200630A); the port 1000 (0x03E8) whose two bytes differ; the delayed pair asked for on the start frame and
// on every frame up to the due one.

//
// Round 2 (ruling R42): the send rule (every send that is not 10.99.0.<k>:1000 for a known k is dropped), the sender
// shown to the game, the SDK's endpoint conversion to and from the OS's sockaddr_in (sdk-rp
// include/rex/system/xam/live_endpoint.h, checked on the struct's bytes with values that are not their own reverse:
// 127.0.0.1:7302 is 7F 00 00 01 and 1C 86), the sign-in rule's truth table, the Live connection notification's
// moments, and which hook members Install sets per mode.

#include "../../src/retail/rp_rules.h"

#include <winsock2.h>

#include <rex/system/xam/live_endpoint.h>

#include <cstdio>
#include <cstring>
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
  {  // sends: only 10.99.0.<k>:1000 for k 1 or 2 goes out, as 127.0.0.1:(7300 + k); everything else is dropped
    CHECK(RouteSend({0x0A630001u, 1000}) == (SendRoute{false, {0x7F000001u, 7301}}));
    CHECK(RouteSend({0x0A630002u, 1000}) == (SendRoute{false, {0x7F000001u, 7302}}));
    const Endpoint dropped[] = {
        {0x0A630002u, 1001},    // another port
        {0x0A630002u, 0},       // port 0
        {0x0A630002u, 0xE803},  // 1000 with its bytes swapped
        {0x0A630003u, 1000},    // k outside the range (3)
        {0x0A630000u, 1000},    // k 0
        {0x0A6300FFu, 1000},    // the guest net's broadcast
        {0xFFFFFFFFu, 1000},    // the broadcast address
        {0xC0A8003Eu, 1000},    // a real address (192.168.0.62)
        {0x08080808u, 1000},    // a public address
        {0x7F000001u, 7302},    // a host-form address
        {0x7F000001u, 1000},    // loopback with the game's port
        {0x0200630Au, 1000},    // 10.99.0.2 with its bytes swapped
        {0x00000000u, 1000},    // 0.0.0.0
    };
    int drops = 0;
    for (const Endpoint& e : dropped) drops += RouteSend(e) == SendRoute{} ? 1 : 0;
    CHECK(drops == int(sizeof(dropped) / sizeof(dropped[0])));
    CHECK(SendRoute{}.drop);
  }
  {  // the sender the game is shown: a mapped host endpoint as its guest form, any other sender as it is
    CHECK(ShownSender({0x7F000001u, 7302}) == (Endpoint{0x0A630002u, 1000}));
    CHECK(ShownSender({0x7F000001u, 7301}) == (Endpoint{0x0A630001u, 1000}));
    CHECK(ShownSender({0x7F000001u, 50000}) == (Endpoint{0x7F000001u, 50000}));
    CHECK(ShownSender({0xC0A8003Eu, 1000}) == (Endpoint{0xC0A8003Eu, 1000}));
    CHECK(ShownSender({0x7F000001u, 0x861C}) == (Endpoint{0x7F000001u, 0x861C}));  // 7302 reversed: not mapped
  }
  {  // the SDK's conversion to and from the OS's sockaddr_in, on bytes
    namespace live = rex::kernel::xam::live;
    sockaddr_in s;
    std::memset(&s, 0xAB, sizeof(s));
    live::ToSockaddr(rex::kernel::xam::LiveEndpoint{0x7F000001u, 7302}, s);
    const unsigned char addr[4] = {0x7F, 0x00, 0x00, 0x01};
    const unsigned char port[2] = {0x1C, 0x86};
    CHECK(std::memcmp(&s.sin_addr, addr, 4) == 0);
    CHECK(std::memcmp(&s.sin_port, port, 2) == 0);
    CHECK(s.sin_family == AF_INET);
    const unsigned char zero[8] = {};
    CHECK(std::memcmp(s.sin_zero, zero, 8) == 0);
    // what the OS's own helpers would make of it, read back as host values
    CHECK(s.sin_addr.S_un.S_un_b.s_b1 == 127 && s.sin_addr.S_un.S_un_b.s_b4 == 1);
    // a guest address whose four octets all differ, and a port whose bytes differ
    live::ToSockaddr(rex::kernel::xam::LiveEndpoint{0x0A630002u, 1000}, s);
    const unsigned char addr2[4] = {0x0A, 0x63, 0x00, 0x02};
    const unsigned char port2[2] = {0x03, 0xE8};
    CHECK(std::memcmp(&s.sin_addr, addr2, 4) == 0);
    CHECK(std::memcmp(&s.sin_port, port2, 2) == 0);
    // back: the bytes 7F 00 00 01 / 1C 86 read as 127.0.0.1:7302
    sockaddr_in r;
    std::memset(&r, 0, sizeof(r));
    std::memcpy(&r.sin_addr, addr, 4);
    std::memcpy(&r.sin_port, port, 2);
    const rex::kernel::xam::LiveEndpoint e = live::FromSockaddr(r);
    CHECK(e.address == 0x7F000001u && e.port == 7302);
    // the round trip through the OS form, then the mapping, gives the guest form
    live::ToSockaddr(rex::kernel::xam::LiveEndpoint{0x7F000001u, 7301}, s);
    const rex::kernel::xam::LiveEndpoint back = live::FromSockaddr(s);
    CHECK(ShownSender({back.address, back.port}) == (Endpoint{0x0A630001u, 1000}));
  }
  {  // the sign-in rule: every combination of the three skips and "delivered", for user 0 and users 1 to 3
    CHECK(OrderOf(false, false, false) == SigninOrder::kBoot);
    CHECK(OrderOf(false, false, true) == SigninOrder::kBoot);
    CHECK(OrderOf(false, true, false) == SigninOrder::kLate);
    CHECK(OrderOf(false, true, true) == SigninOrder::kNever);
    CHECK(OrderOf(true, false, false) == SigninOrder::kNever);
    CHECK(OrderOf(true, false, true) == SigninOrder::kNever);
    CHECK(OrderOf(true, true, false) == SigninOrder::kNever);
    CHECK(OrderOf(true, true, true) == SigninOrder::kNever);
    // {skip signin, skip signin_boot, skip signin_ui, delivered} -> user 0 gets 2
    struct Row {
      bool skip_signin, skip_boot, skip_ui, delivered, two;
    };
    const Row rows[] = {
        {false, false, false, false, true}, {false, false, false, true, true},   // boot order
        {false, false, true, false, true},  {false, false, true, true, true},    // boot order without the screen
        {false, true, false, false, false}, {false, true, false, true, true},    // late order: 2 only once delivered
        {false, true, true, false, false},  {false, true, true, true, false},    // both skipped: never
        {true, false, false, false, false}, {true, false, false, true, false},   // skip signin: never
        {true, false, true, false, false},  {true, false, true, true, false},
        {true, true, false, false, false},  {true, true, false, true, false},
        {true, true, true, false, false},   {true, true, true, true, false},
    };
    int right0 = 0, right_other = 0;
    for (const Row& r : rows) {
      const SigninOrder o = OrderOf(r.skip_signin, r.skip_boot, r.skip_ui);
      const std::optional<uint32_t> a = SigninAnswer(0, o, r.delivered);
      if (r.two ? (a && *a == 2) : !a) ++right0;
      for (uint32_t user : {1u, 2u, 3u, 0xFFu}) right_other += SigninAnswer(user, o, r.delivered) ? 0 : 1;
    }
    CHECK(right0 == 16);
    CHECK(right_other == 64);
  }
  {  // the Live connection notification: once, at its order's moment only
    const Notification live{0x02000001u, 0x001510F0u};
    LiveConnection boot(SigninOrder::kBoot, false);
    CHECK(!boot.AtSignin());
    CHECK(!boot.AtFrame(false));
    CHECK(boot.AtFrame(true) == live);
    CHECK(boot.Sent());
    CHECK(!boot.AtFrame(true));
    CHECK(!boot.AtSignin());
    LiveConnection late(SigninOrder::kLate, false);
    CHECK(!late.AtFrame(true));
    CHECK(late.AtSignin() == live);
    CHECK(!late.AtSignin());
    CHECK(!late.AtFrame(true));
    LiveConnection never(SigninOrder::kNever, false);
    CHECK(!never.AtFrame(true) && !never.AtSignin());
    LiveConnection skipped_boot(SigninOrder::kBoot, true), skipped_late(SigninOrder::kLate, true);
    CHECK(!skipped_boot.AtFrame(true) && !skipped_late.AtSignin() && !skipped_late.AtFrame(true));
    CHECK(kNotifyLiveBit == 0x2u);
  }
  {  // the hook members Install sets, per mode, diagnostics and xmsg lines
    const Members none{};
    Members after_only;
    after_only.after = true;
    Members on;
    on.signin_state = on.xuid = on.name = on.privilege = on.net = on.ui = on.address = on.after = true;
    Members on_xmsg = on;
    on_xmsg.xmsg = true;
    // round 3: xmsg is set under on when the file gave an xmsg line or the stats read is answered (stats_read not
    // skipped); with neither (skip stats_read and no xmsg line) it stays empty: the old path
    // round 4: later (xmsg_later and xmsg_cancel, and, under online, enumerate_later (M1 B3)) only under on, with xmsg
    // set, and with defer (async_later given)
    Members on_later = on_xmsg;
    on_later.later = true;
    // round 3a (review M3 of round 5): the file's xmsg lines as Answers::xmsg holds them; only a line of application
    // 0xFB or 0xFC answers (rp_answers.h AnswersMessage), so only such a line sets xmsg. Each map: whether it answers.
    const FileXmsg no_lines{};
    const FileXmsg xgi{{{0xFB, 0x000B0099}, 0}};
    const FileXmsg xlivebase{{{0xFC, 0x00058020}, 0x80004005}};
    const FileXmsg other{{{0xFA, 0x0007001B}, 0}};                       // answers nothing on either route
    const FileXmsg others{{{0xFA, 0x0007001B}, 0}, {{0xFD, 0x1}, 0}, {{0xFE, 0x2}, 0}};
    // one answering line among others, last and first in the map's order (a rule that reads only the first line or
    // only the last one fails one of the two)
    const FileXmsg mixed{{{0xFA, 0x0007001B}, 0}, {{0xFC, 0x00058020}, 0}};
    const FileXmsg mixed_first{{{0xFB, 0x000B0099}, 0}, {{0xFE, 0x2}, 0}};
    const std::array<std::pair<const FileXmsg*, bool>, 7> files = {{{&no_lines, false},
                                                                     {&xgi, true},
                                                                     {&xlivebase, true},
                                                                     {&other, false},
                                                                     {&others, false},
                                                                     {&mixed, true},
                                                                     {&mixed_first, true}}};
    for (const auto& [file, x] : files) {
      for (bool stats : {false, true}) {
        for (bool defer : {false, true}) {
          CHECK(MembersFor(InstallMode::kOff, false, *file, stats, defer) == none);
          CHECK(MembersFor(InstallMode::kOff, true, *file, stats, defer) == none);
          CHECK(MembersFor(InstallMode::kLog, false, *file, stats, defer) == none);
          CHECK(MembersFor(InstallMode::kLog, true, *file, stats, defer) == after_only);
          const Members want = !(x || stats) ? on : defer ? on_later : on_xmsg;
          CHECK(MembersFor(InstallMode::kOn, false, *file, stats, defer) == want);
          CHECK(MembersFor(InstallMode::kOn, true, *file, stats, defer) == want);
        }
      }
    }
    // the review's case by name: a file whose only line is another application's, with every built-in message answer
    // skipped, leaves xmsg, later and cancel empty (the SDK's dispatch exactly as before)
    CHECK(MembersFor(InstallMode::kOn, false, other, false, true) == on);
  }
  {  // round 3 (review F2): the address hook's answer by route, every route and one outside the three; route values
     // are the SDK's LiveRoute (0 bind, 1 sendto, 2 recvfrom)
    CHECK(kRouteBind == 0 && kRouteSendTo == 1 && kRouteRecvFrom == 2);
    // bind: 127.0.0.1, the game's port 1000 to 7300 + index; port 0 stays 0 (the send path's own bind, review M1)
    CHECK(AnswerAddress(kRouteBind, {0, 1000}, 1) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 7301}}));
    CHECK(AnswerAddress(kRouteBind, {0, 1000}, 2) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 7302}}));
    CHECK(AnswerAddress(kRouteBind, {0x0A630002u, 1000}, 2) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 7302}}));
    CHECK(AnswerAddress(kRouteBind, {0, 0}, 1) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 0}}));
    CHECK(AnswerAddress(kRouteBind, {0xC0A80105u, 5000}, 1) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 5000}}));
    // sendto: a mapped destination is used, every other dropped
    CHECK(AnswerAddress(kRouteSendTo, {0x0A630002u, 1000}, 1) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 7302}}));
    CHECK(AnswerAddress(kRouteSendTo, {0x0A630001u, 1000}, 2) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 7301}}));
    CHECK(AnswerAddress(kRouteSendTo, {0x0A630002u, 1001}, 1).kind == AddressKind::kDrop);
    CHECK(AnswerAddress(kRouteSendTo, {0x7F000001u, 7302}, 1).kind == AddressKind::kDrop);
    CHECK(AnswerAddress(kRouteSendTo, {0xFFFFFFFFu, 1000}, 1).kind == AddressKind::kDrop);
    // recvfrom: a known sender shown as its guest address, any other as it is
    CHECK(AnswerAddress(kRouteRecvFrom, {0x7F000001u, 7302}, 1) == (AddressAnswer{AddressKind::kUse, {0x0A630002u, 1000}}));
    CHECK(AnswerAddress(kRouteRecvFrom, {0x7F000001u, 5000}, 1) == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 5000}}));
    // a route value outside the three: no answer (the SDK's own path), for every endpoint tried
    for (int route : {3, -1, 255}) {
      CHECK(AnswerAddress(route, {0x0A630002u, 1000}, 1) == AddressAnswer{});
      CHECK(AnswerAddress(route, {0, 1000}, 1).kind == AddressKind::kNoAnswer);
    }
    CHECK(AddressAnswer{}.kind == AddressKind::kNoAnswer);
  }
  {  // round 3 (review M1): the SDK binds an unbound socket before an answered send, asking the address hook for the
     // local endpoint with 0.0.0.0:0 (live_endpoint.h)
    namespace live = rex::kernel::xam::live;
    CHECK(live::BindBeforeSend(true, false));
    CHECK(!live::BindBeforeSend(true, true));
    CHECK(!live::BindBeforeSend(false, false));
    CHECK(!live::BindBeforeSend(false, true));
    CHECK(live::kAnyLocal.address == 0u && live::kAnyLocal.port == 0u);
    const AddressAnswer local = AnswerAddress(kRouteBind, {live::kAnyLocal.address, live::kAnyLocal.port}, 2);
    CHECK(local == (AddressAnswer{AddressKind::kUse, {0x7F000001u, 0}}));
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
