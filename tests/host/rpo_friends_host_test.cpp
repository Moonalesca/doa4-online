// Host test for the pure client friends state store, DOA4 Rich Presence activity mapper,
// FIFO toast queue, and 84-byte big-endian XINVITE_INFO builder (src/retail/rpo_friends.{h,cpp}).
// Built and run by run_rpo_friends_test.bat. Pure: no file, no socket, no SDK or ImGui headers.

#include "../../src/retail/rpo_friends.h"
#include "../../src/retail/rp_session.h"
#include "../../src/retail/rpo_addr.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <string>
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

namespace fr = doa4::rpo::friends;
namespace wire = doa4::rpo::wire;
namespace rpo = doa4::rpo;
namespace session = doa4::rp::session;

static uint32_t Be32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}
static uint64_t Be64(const uint8_t* p) { return (uint64_t(Be32(p)) << 32) | uint64_t(Be32(p + 4)); }

static wire::Sid MakeSid(uint8_t tag) {
  return wire::Sid{0x80, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, tag};
}

static wire::FriendEntry MakeFriend(uint32_t num, std::string name, uint8_t flags = 0, uint8_t activity = 0) {
  wire::FriendEntry e;
  e.number = num;
  e.xuid = rpo::XuidOf(num);
  e.name = std::move(name);
  e.flags = flags;
  e.activity = activity;
  return e;
}

static wire::FriendInviteEntry MakeInvite(wire::Sid sid, uint32_t inviter_num, std::string inviter_name,
                                          uint16_t expires_s = 300, uint8_t pub_slots = 2, uint8_t priv_slots = 2,
                                          uint8_t filled_pub = 1, uint8_t filled_priv = 0, uint8_t cap = 4) {
  wire::FriendInviteEntry inv;
  inv.sid = sid;
  inv.inviter_number = inviter_num;
  inv.inviter_name = std::move(inviter_name);
  inv.pub_slots = pub_slots;
  inv.priv_slots = priv_slots;
  inv.filled_pub = filled_pub;
  inv.filled_priv = filled_priv;
  inv.effective_cap = cap;
  inv.expires_s = expires_s;
  return inv;
}

static void ActivityMappingMatchesRecon() {
  // 1. P2P session overrides everything
  CHECK(fr::ActivityFromContext(0, 0, false, false, true) == fr::Activity::kPrivate1v1);
  CHECK(fr::ActivityFromContext(8, 1, true, true, true) == fr::Activity::kPrivate1v1);
  CHECK(fr::ActivityFromContext(7, 10, true, false, true) == fr::Activity::kPrivate1v1);
  CHECK(uint8_t(fr::Activity::kPrivate1v1) == 11u);

  // 2. Active RPO room: guards brief presence_ctx == 0 flicker during online match loads
  CHECK(fr::ActivityFromContext(0, 0, true, false, false) == fr::Activity::kOnlineLobby);
  CHECK(fr::ActivityFromContext(0, 1, true, false, false) == fr::Activity::kOnlineLobby);
  CHECK(fr::ActivityFromContext(7, 10, true, false, false) == fr::Activity::kOnlineLobby);
  CHECK(fr::ActivityFromContext(3, 2, true, false, false) == fr::Activity::kOnlineLobby);
  CHECK(fr::ActivityFromContext(0, 0, true, true, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(7, 10, true, true, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(8, 0, true, false, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(9, 0, true, false, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(10, 0, true, false, false) == fr::Activity::kOnlineMatch);

  // 3. Not in P2P and not in RPO room: non-zero presence_ctx rows
  CHECK(fr::ActivityFromContext(7, 0, false, false, false) == fr::Activity::kOnlineLobby);
  CHECK(fr::ActivityFromContext(8, 0, false, false, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(9, 0, false, false, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(10, 0, false, false, false) == fr::Activity::kOnlineMatch);
  CHECK(fr::ActivityFromContext(3, 0, false, false, false) == fr::Activity::kTimeAttack);
  CHECK(fr::ActivityFromContext(3, 1, false, false, false) == fr::Activity::kTimeAttack);
  CHECK(fr::ActivityFromContext(4, 0, false, false, false) == fr::Activity::kSurvival);
  CHECK(fr::ActivityFromContext(5, 6, false, false, false) == fr::Activity::kSurvival);

  // presence_ctx == 2: mode_ctx == 1 -> Story, else Time Attack
  CHECK(fr::ActivityFromContext(2, 1, false, false, false) == fr::Activity::kStory);
  CHECK(fr::ActivityFromContext(2, 2, false, false, false) == fr::Activity::kTimeAttack);
  CHECK(fr::ActivityFromContext(2, 0, false, false, false) == fr::Activity::kTimeAttack);

  // presence_ctx == 1 || 11: mode_ctx == 7 -> Sparring, else Versus
  CHECK(fr::ActivityFromContext(1, 7, false, false, false) == fr::Activity::kSparring);
  CHECK(fr::ActivityFromContext(1, 3, false, false, false) == fr::Activity::kVersus);
  CHECK(fr::ActivityFromContext(1, 0, false, false, false) == fr::Activity::kVersus);
  CHECK(fr::ActivityFromContext(11, 7, false, false, false) == fr::Activity::kSparring);
  CHECK(fr::ActivityFromContext(11, 3, false, false, false) == fr::Activity::kVersus);
  CHECK(fr::ActivityFromContext(11, 0, false, false, false) == fr::Activity::kVersus);

  // 4. presence_ctx == 0: disambiguated by mode_ctx (ctx[0x0002])
  CHECK(fr::ActivityFromContext(0, 1, false, false, false) == fr::Activity::kStory);
  CHECK(fr::ActivityFromContext(0, 2, false, false, false) == fr::Activity::kTimeAttack);
  CHECK(fr::ActivityFromContext(0, 3, false, false, false) == fr::Activity::kVersus);
  CHECK(fr::ActivityFromContext(0, 5, false, false, false) == fr::Activity::kTeamBattle);
  CHECK(fr::ActivityFromContext(0, 6, false, false, false) == fr::Activity::kSurvival);
  CHECK(fr::ActivityFromContext(0, 7, false, false, false) == fr::Activity::kSparring);
  CHECK(fr::ActivityFromContext(0, 8, false, false, false) == fr::Activity::kWatch);
  CHECK(fr::ActivityFromContext(0, 9, false, false, false) == fr::Activity::kWatch);
  CHECK(fr::ActivityFromContext(0, 10, false, false, false) == fr::Activity::kOnlineMenus);
  CHECK(fr::ActivityFromContext(0, 0, false, false, false) == fr::Activity::kMenus);
  CHECK(fr::ActivityFromContext(0, 4, false, false, false) == fr::Activity::kMenus);
  CHECK(fr::ActivityFromContext(0, 11, false, false, false) == fr::Activity::kMenus);
  for (uint32_t m = 12; m <= 17; ++m) {
    CHECK(fr::ActivityFromContext(0, m, false, false, false) == fr::Activity::kMenus);
  }
  CHECK(fr::ActivityFromContext(0, 999, false, false, false) == fr::Activity::kMenus);

  // 5. Unknown presence_ctx falls back to kMenus
  CHECK(fr::ActivityFromContext(6, 1, false, false, false) == fr::Activity::kMenus);
  CHECK(fr::ActivityFromContext(12, 1, false, false, false) == fr::Activity::kMenus);
  CHECK(fr::ActivityFromContext(0xFFFFFFFFu, 10, false, false, false) == fr::Activity::kMenus);

  // 6. Verify numeric enum codes match wire spec (0..11)
  CHECK(uint8_t(fr::Activity::kMenus) == 0u);
  CHECK(uint8_t(fr::Activity::kStory) == 1u);
  CHECK(uint8_t(fr::Activity::kTimeAttack) == 2u);
  CHECK(uint8_t(fr::Activity::kSurvival) == 3u);
  CHECK(uint8_t(fr::Activity::kVersus) == 4u);
  CHECK(uint8_t(fr::Activity::kTeamBattle) == 5u);
  CHECK(uint8_t(fr::Activity::kSparring) == 6u);
  CHECK(uint8_t(fr::Activity::kWatch) == 7u);
  CHECK(uint8_t(fr::Activity::kOnlineMenus) == 8u);
  CHECK(uint8_t(fr::Activity::kOnlineLobby) == 9u);
  CHECK(uint8_t(fr::Activity::kOnlineMatch) == 10u);
  CHECK(uint8_t(fr::Activity::kPrivate1v1) == 11u);
}

static void XInviteInfoBinaryLayout() {
  CHECK(fr::kDoa4TitleId == 0x544307D1u);
  CHECK(fr::kXInviteInfoSize == 84u);

  const uint64_t invitee_xuid = rpo::XuidOf(42);
  const uint64_t inviter_xuid = rpo::XuidOf(7);
  const uint64_t sid = 0x80AABBCCDDEEFF01ull;
  const uint32_t host_number = 0x00010203u;

  const auto bytes = fr::BuildXInviteInfo(invitee_xuid, inviter_xuid, sid, host_number);
  CHECK(bytes.size() == 84u);

  // +0 (8B): xuidInvitee (big-endian, non-zero)
  CHECK(Be64(bytes.data() + 0) == invitee_xuid);
  CHECK(Be64(bytes.data() + 0) != 0ull);
  // +8 (8B): xuidInviter (big-endian)
  CHECK(Be64(bytes.data() + 8) == inviter_xuid);
  // +16 (4B): dwTitleID = 0x544307D1
  CHECK(Be32(bytes.data() + 16) == 0x544307D1u);
  CHECK(bytes[16] == 0x54u && bytes[17] == 0x43u && bytes[18] == 0x07u && bytes[19] == 0xD1u);
  // +20..+79 (60B): XSESSION_INFO via rp::session::InfoBytes(sid, int(host_number), HostForm::kPlayer)
  const auto expected_info = session::InfoBytes(sid, int(host_number), session::HostForm::kPlayer);
  CHECK(std::equal(expected_info.begin(), expected_info.end(), bytes.begin() + 20));
  CHECK(Be64(bytes.data() + 20) == sid);
  const auto expected_xnaddr = rpo::XnAddrOf(host_number);
  CHECK(std::equal(expected_xnaddr.begin(), expected_xnaddr.end(), bytes.begin() + 28));
  for (size_t i = 0; i < 16; ++i) {
    CHECK(bytes[64 + i] == uint8_t(i));
  }
  // +80 (4B): fFromGameInvite = 1
  CHECK(Be32(bytes.data() + 80) == 1u);
  CHECK(bytes[80] == 0u && bytes[81] == 0u && bytes[82] == 0u && bytes[83] == 1u);
}

static void StoreAppliesStatePushesAndDedupesInvites() {
  fr::Store store;
  {
    auto s0 = store.ReadSnapshot(1000);
    CHECK(!s0.synced);
    CHECK(s0.friends.empty());
    CHECK(s0.invites.empty());
  }

  // Initial ApplyState
  wire::FriendsState st;
  st.privacy_flags = wire::kPrivacyAppearOffline | wire::kPrivacyInviteOnlyRooms;
  st.friends.push_back(MakeFriend(10, "Alice", wire::kFriendFlagOnline, uint8_t(fr::Activity::kStory)));
  st.friends.push_back(MakeFriend(20, "Bob", 0, 0));
  st.incoming.push_back(wire::FriendReqEntry{30, "Kasumi"});
  st.outgoing.push_back(wire::FriendReqEntry{40, "Hayabusa"});
  st.invites.push_back(MakeInvite(MakeSid(1), 10, "Alice", 120));
  st.invites.push_back(MakeInvite(MakeSid(2), 10, "Alice", 0));  // already expired -> ignored
  store.ApplyState(st, 10000);

  auto snap = store.ReadSnapshot(10000);
  CHECK(snap.synced);
  CHECK(snap.appear_offline);
  CHECK(snap.invite_only_rooms);
  CHECK(snap.friends.size() == 2u);
  CHECK(snap.incoming.size() == 1u && snap.incoming[0].number == 30u);
  CHECK(snap.outgoing.size() == 1u && snap.outgoing[0].number == 40u);
  CHECK(snap.invites.size() == 1u && snap.invites[0].sid == MakeSid(1) && snap.invites[0].expires_s == 120u);

  // Presence push updates existing friend (rename + enter room + slot counts)
  wire::FriendPresencePush p1;
  p1.entry = MakeFriend(10, "AliceRenamed", wire::kFriendFlagOnline | wire::kFriendFlagInRoom | wire::kFriendFlagSameBuild,
                        uint8_t(fr::Activity::kOnlineLobby));
  p1.entry.sid = MakeSid(5);
  p1.entry.pub_slots = 4;
  p1.entry.priv_slots = 2;
  p1.entry.filled_pub = 2;
  p1.entry.filled_priv = 1;
  p1.entry.effective_cap = 6;
  store.ApplyPresencePush(p1, 11000, true, true);

  snap = store.ReadSnapshot(11000);
  CHECK(snap.friends.size() == 2u);
  CHECK(snap.friends[0].name == "AliceRenamed");
  CHECK(snap.friends[0].sid == MakeSid(5));
  CHECK(snap.friends[0].filled_pub == 2u && snap.friends[0].filled_priv == 1u && snap.friends[0].effective_cap == 6u);

  // Event pushes: ReqReceived, ReqAccepted, ReqDeclined, ReqCancelled, FriendRemoved
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqReceived, 50, "Ayane"}, 12000, true);
  CHECK(store.CurrentToast(12000) == "Ayane sent you a friend request \xE2\x80\x94 Esc > Friends");
  snap = store.ReadSnapshot(12000);
  CHECK(snap.incoming.size() == 2u && snap.incoming[1].number == 50u && snap.incoming[1].name == "Ayane");

  // Duplicate ReqReceived upserts rather than duplicating
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqReceived, 50, "Ayane2"}, 12100, false);
  snap = store.ReadSnapshot(12100);
  CHECK(snap.incoming.size() == 2u && snap.incoming[1].name == "Ayane2");

  // ReqAccepted removes from outgoing and adds placeholder friend
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqAccepted, 40, "Hayabusa"}, 18000, true);
  CHECK(store.CurrentToast(18000) == "Hayabusa is now your friend");
  snap = store.ReadSnapshot(18000);
  CHECK(snap.outgoing.empty());
  CHECK(snap.friends.size() == 3u);
  CHECK(store.IsFriendXuid(rpo::XuidOf(40)));

  // ReqCancelled removes from incoming
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqCancelled, 50, "Ayane2"}, 19000, true);
  snap = store.ReadSnapshot(19000);
  CHECK(snap.incoming.size() == 1u && snap.incoming[0].number == 30u);

  // Add outgoing then ReqDeclined removes it
  store.ApplyActionResult(wire::kFriendActionReqByNum, wire::FriendActionResult{1, wire::kFriendActionStatusOk, 60, "Zack"},
                          20000);
  snap = store.ReadSnapshot(20000);
  CHECK(snap.outgoing.size() == 1u && snap.outgoing[0].number == 60u);
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqDeclined, 60, "Zack"}, 21000, true);
  snap = store.ReadSnapshot(21000);
  CHECK(snap.outgoing.empty());

  // FriendRemoved removes from friends
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventFriendRemoved, 20, "Bob"}, 22000, true);
  snap = store.ReadSnapshot(22000);
  CHECK(snap.friends.size() == 2u);
  CHECK(!store.IsFriendXuid(rpo::XuidOf(20)));

  // Invite dedupe on (sid, inviter_number) & expiry recomputation + pruning
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(1), 10, "AliceRenamed", 300, 2, 2, 2, 1, 4)}, 25000, true);
  snap = store.ReadSnapshot(25000);
  CHECK(snap.invites.size() == 1u);
  CHECK(snap.invites[0].inviter_name == "AliceRenamed");
  CHECK(snap.invites[0].filled_pub == 2u && snap.invites[0].filled_priv == 1u);
  CHECK(snap.invites[0].expires_s == 300u);

  // 60 seconds later: expires_s recomputed to 240
  snap = store.ReadSnapshot(85000);
  CHECK(snap.invites.size() == 1u && snap.invites[0].expires_s == 240u);

  // Different sid adds second invite; DismissInvite removes only matching sid
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(9), 40, "Hayabusa", 100)}, 85000, false);
  snap = store.ReadSnapshot(85000);
  CHECK(snap.invites.size() == 2u);

  store.DismissInvite(MakeSid(9));
  snap = store.ReadSnapshot(85000);
  CHECK(snap.invites.size() == 1u && snap.invites[0].sid == MakeSid(1));

  // ClearInvitesForSid clears remaining invite
  store.ClearInvitesForSid(MakeSid(1));
  snap = store.ReadSnapshot(85000);
  CHECK(snap.invites.empty());

  // Expiry pruning at exact boundary now_ms >= expires_at_ms
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(10), 10, "Alice", 10)}, 100000, false);
  CHECK(store.ReadSnapshot(109999).invites.size() == 1u);
  CHECK(store.ReadSnapshot(109999).invites[0].expires_s == 1u);
  CHECK(store.ReadSnapshot(110000).invites.empty());

  // Cap at kMaxFriendInvites (32)
  for (uint8_t i = 0; i < 36; ++i) {
    store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(uint8_t(20 + i)), 10, "Alice", 300)}, 200000, false);
  }
  snap = store.ReadSnapshot(200000);
  CHECK(snap.invites.size() == wire::kMaxFriendInvites);
  // Oldest 4 dropped (20..23), newest 32 kept (24..55)
  CHECK(snap.invites.front().sid == MakeSid(24));
  CHECK(snap.invites.back().sid == MakeSid(55));

  // Search busy / result, join busy, local privacy, and Reset
  store.SetSearchBusy("ry");
  snap = store.ReadSnapshot(200000);
  CHECK(snap.search_busy && snap.last_search_query == "ry");
  wire::FriendSearchResult sr;
  sr.hits.push_back(wire::FriendSearchHit{77, "Ryu", wire::kFriendRelationNone});
  store.ApplySearchResult(sr);
  snap = store.ReadSnapshot(200000);
  CHECK(!snap.search_busy && snap.search_results.size() == 1u && snap.search_results[0].name == "Ryu");

  store.SetJoinBusy(true);
  CHECK(store.ReadSnapshot(200000).join_busy);
  store.SetJoinBusy(false);
  CHECK(!store.ReadSnapshot(200000).join_busy);

  store.SetPrivacyLocal(false, false);
  snap = store.ReadSnapshot(200000);
  CHECK(!snap.appear_offline && !snap.invite_only_rooms);

  store.Reset();
  snap = store.ReadSnapshot(200000);
  CHECK(!snap.synced);
  CHECK(snap.friends.empty() && snap.incoming.empty() && snap.outgoing.empty() && snap.invites.empty());
  CHECK(snap.search_results.empty() && snap.last_search_query.empty());
  CHECK(store.CurrentToast(200000).empty());
}

static void OfflinePushEmitsNoOnlineToast() {
  fr::Store store;

  // 1. ApplyState with online friends NEVER emits "is online" toasts
  wire::FriendsState st;
  st.friends.push_back(MakeFriend(10, "Alice", wire::kFriendFlagOnline, uint8_t(fr::Activity::kMenus)));
  st.friends.push_back(MakeFriend(20, "Bob", 0, 0));
  store.ApplyState(st, 1000);
  CHECK(store.CurrentToast(1000).empty());

  // 2. offline -> offline emits 0 toasts
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(20, "Bob", 0, 0)}, 2000, true, true);
  CHECK(store.CurrentToast(2000).empty());

  // 3. online -> online emits 0 toasts (even on activity/name change)
  store.ApplyPresencePush(
      wire::FriendPresencePush{MakeFriend(10, "Alice", wire::kFriendFlagOnline, uint8_t(fr::Activity::kStory))},
      3000, true, true);
  CHECK(store.CurrentToast(3000).empty());

  // 4. online -> offline emits 0 toasts
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(10, "Alice", 0, 0)}, 4000, true, true);
  CHECK(store.CurrentToast(4000).empty());

  // 5. offline -> online suppressed when notices_on == false
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(20, "Bob", wire::kFriendFlagOnline, 0)},
                          5000, false, true);
  CHECK(store.CurrentToast(5000).empty());

  // 6. offline -> online suppressed when online_notices_on == false
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(10, "Alice", wire::kFriendFlagOnline, 0)},
                          6000, true, false);
  CHECK(store.CurrentToast(6000).empty());

  // 7. Unknown friend inserted as online emits 0 "is online" toasts
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(99, "NewPal", wire::kFriendFlagOnline, 0)},
                          7000, true, true);
  CHECK(store.CurrentToast(7000).empty());

  // 8. offline -> online with notices_on && online_notices_on emits "<name> is online"
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(20, "Bob", 0, 0)}, 8000, true, true);
  CHECK(store.CurrentToast(8000).empty());
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(20, "Bob", wire::kFriendFlagOnline, 0)},
                          9000, true, true);
  CHECK(store.CurrentToast(9000) == "Bob is online");

  // 9. Invite toast respects notices_on even when online_notices_on is false (caller only passes notices_on)
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(3), 10, "Alice", 300)}, 15000, true);
  CHECK(store.CurrentToast(15000) == "Alice invited you to a lobby \xE2\x80\x94 Esc > Friends");

  // Invite toast suppressed when notices_on == false
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(4), 20, "Bob", 300)}, 25000, false);
  CHECK(store.CurrentToast(25000).empty());

  // Already-expired invite push (expires_s == 0) is ignored and emits NO toast (M-1)
  store.ApplyInvitePush(wire::FriendInvitePush{MakeInvite(MakeSid(5), 10, "Alice", 0)}, 26000, true);
  CHECK(store.CurrentToast(26000).empty());
  {
    const auto s = store.ReadSnapshot(26000);
    const bool has_sid5 = std::any_of(s.invites.begin(), s.invites.end(),
                                      [](const wire::FriendInviteEntry& e) { return e.sid == MakeSid(5); });
    CHECK(!has_sid5);
  }

  // 10. Newly accepted friend placeholder receiving initial online presence push emits NO duplicate "is online" toast,
  //     but a subsequent offline -> online transition DOES emit "<name> is online".
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqAccepted, 55, "Kasumi"}, 30000, true);
  CHECK(store.CurrentToast(30000) == "Kasumi is now your friend");
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(55, "Kasumi", wire::kFriendFlagOnline, 0)},
                          30100, true, true);
  CHECK(store.CurrentToast(35000).empty());  // no trailing "Kasumi is online" queued
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(55, "Kasumi", 0, 0)}, 36000, true, true);
  store.ApplyPresencePush(wire::FriendPresencePush{MakeFriend(55, "Kasumi", wire::kFriendFlagOnline, 0)},
                          37000, true, true);
  CHECK(store.CurrentToast(37000) == "Kasumi is online");
}

static void ToastQueueCapAndTiming() {
  CHECK(fr::kMaxQueuedToasts == 4u);
  CHECK(fr::kToastDurationMs == 5000u);

  fr::ToastQueue q;
  CHECK(q.Current(0).empty());
  CHECK(q.Size(0) == 0u);

  // Empty string is ignored
  q.Push("", 1000);
  CHECK(q.Size(1000) == 0u);
  CHECK(q.Current(1000).empty());

  // Push 5 toasts at t=1000..1004: T1 active, T2 dropped (oldest waiting), T3..T5 queued -> size 4
  q.Push("T1", 1000);
  q.Push("T2", 1001);
  q.Push("T3", 1002);
  q.Push("T4", 1003);
  CHECK(q.Size(1003) == 4u);
  q.Push("T5", 1004);
  CHECK(q.Size(1004) == 4u);

  // T1 active through 5999, rotates to T3 at 6000
  CHECK(q.Current(1004) == "T1");
  CHECK(q.Current(5999) == "T1");
  CHECK(q.Size(5999) == 4u);

  CHECK(q.Current(6000) == "T3");
  CHECK(q.Size(6000) == 3u);
  CHECK(q.Current(10999) == "T3");

  CHECK(q.Current(11000) == "T4");
  CHECK(q.Size(11000) == 2u);

  CHECK(q.Current(16000) == "T5");
  CHECK(q.Size(16000) == 1u);

  CHECK(q.Current(21000).empty());
  CHECK(q.Size(21000) == 0u);

  // Clear discards active and queued toasts
  q.Push("A", 30000);
  q.Push("B", 30001);
  CHECK(q.Size(30001) == 2u);
  q.Clear();
  CHECK(q.Size(30002) == 0u);
  CHECK(q.Current(30002).empty());
}

static void IsFriendXuidLookup() {
  fr::Store store;
  CHECK(!store.IsFriendXuid(0));
  CHECK(!store.IsFriendXuid(rpo::XuidOf(10)));

  wire::FriendsState st;
  st.friends.push_back(MakeFriend(10, "Alice", wire::kFriendFlagOnline));
  store.ApplyState(st, 1000);
  CHECK(store.IsFriendXuid(rpo::XuidOf(10)));
  CHECK(!store.IsFriendXuid(rpo::XuidOf(20)));
  CHECK(!store.IsFriendXuid(0));

  // Accept via event push immediately adds XUID
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqAccepted, 20, "Bob"}, 2000, false);
  CHECK(store.IsFriendXuid(rpo::XuidOf(20)));

  // Accept via ActionResult immediately adds XUID
  store.ApplyActionResult(wire::kFriendActionAccept,
                          wire::FriendActionResult{1, wire::kFriendActionStatusOk, 30, "Kasumi"}, 3000);
  CHECK(store.IsFriendXuid(rpo::XuidOf(30)));

  // AutoAccepted immediately adds XUID
  store.ApplyActionResult(wire::kFriendActionReqByName,
                          wire::FriendActionResult{2, wire::kFriendActionStatusAutoAccepted, 40, "Hayabusa"}, 4000);
  CHECK(store.IsFriendXuid(rpo::XuidOf(40)));

  // Remove via event push and ActionResult immediately removes XUID
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventFriendRemoved, 20, "Bob"}, 5000, false);
  CHECK(!store.IsFriendXuid(rpo::XuidOf(20)));
  store.ApplyActionResult(wire::kFriendActionRemove,
                          wire::FriendActionResult{3, wire::kFriendActionStatusOk, 30, "Kasumi"}, 6000);
  CHECK(!store.IsFriendXuid(rpo::XuidOf(30)));
  CHECK(store.IsFriendXuid(rpo::XuidOf(10)));
  CHECK(store.IsFriendXuid(rpo::XuidOf(40)));

  store.Reset();
  CHECK(!store.IsFriendXuid(rpo::XuidOf(10)));
}

static void ActionAndInviteNotices() {
  fr::Store store;
  wire::FriendsState st;
  st.friends.push_back(MakeFriend(10, "Alice", wire::kFriendFlagOnline));
  st.incoming.push_back(wire::FriendReqEntry{20, "Bob"});
  st.incoming.push_back(wire::FriendReqEntry{21, "Tina"});
  st.outgoing.push_back(wire::FriendReqEntry{30, "Zack"});
  store.ApplyState(st, 1000);

  // ReqByName Ok -> adds to outgoing + non-error notice
  store.ApplyActionResult(wire::kFriendActionReqByName,
                          wire::FriendActionResult{1, wire::kFriendActionStatusOk, 40, "Ryu"}, 2000);
  auto snap = store.ReadSnapshot(2000);
  CHECK(!snap.notice_is_error);
  CHECK(snap.notice_text == "Friend request sent to Ryu");
  CHECK(snap.outgoing.size() == 2u);

  // Cancel removes from outgoing
  store.ApplyActionResult(wire::kFriendActionCancel,
                          wire::FriendActionResult{2, wire::kFriendActionStatusOk, 30, "Zack"}, 3000);
  snap = store.ReadSnapshot(3000);
  CHECK(!snap.notice_is_error && !snap.notice_text.empty());
  CHECK(snap.outgoing.size() == 1u && snap.outgoing[0].number == 40u);

  // Decline removes from incoming
  store.ApplyActionResult(wire::kFriendActionDecline,
                          wire::FriendActionResult{3, wire::kFriendActionStatusOk, 20, "Bob"}, 4000);
  snap = store.ReadSnapshot(4000);
  CHECK(!snap.notice_is_error && !snap.notice_text.empty());
  CHECK(snap.incoming.size() == 1u && snap.incoming[0].number == 21u);

  // DeclineAll clears incoming
  store.ApplyActionResult(wire::kFriendActionDeclineAll,
                          wire::FriendActionResult{4, wire::kFriendActionStatusOk, 0, ""}, 5000);
  snap = store.ReadSnapshot(5000);
  CHECK(!snap.notice_is_error && !snap.notice_text.empty());
  CHECK(snap.incoming.empty());

  // AcceptAll moves incoming requests into friends and clears incoming
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqReceived, 61, "Hitomi"}, 5100, false);
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqReceived, 62, "Helena"}, 5200, false);
  store.ApplyActionResult(wire::kFriendActionAcceptAll,
                          wire::FriendActionResult{41, wire::kFriendActionStatusOk, 0, ""}, 5300);
  snap = store.ReadSnapshot(5300);
  CHECK(!snap.notice_is_error && !snap.notice_text.empty());
  CHECK(snap.incoming.empty());
  CHECK(store.IsFriendXuid(rpo::XuidOf(61)));
  CHECK(store.IsFriendXuid(rpo::XuidOf(62)));

  // Remove removes from friends
  store.ApplyActionResult(wire::kFriendActionRemove,
                          wire::FriendActionResult{5, wire::kFriendActionStatusOk, 10, "Alice"}, 6000);
  snap = store.ReadSnapshot(6000);
  CHECK(!snap.notice_is_error && snap.notice_text == "Removed: Alice");
  CHECK(!store.IsFriendXuid(rpo::XuidOf(10)));
  CHECK(snap.friends.size() == 2u);

  // Error statuses set notice_is_error == true and human-readable text
  const uint8_t err_statuses[] = {
      wire::kFriendActionStatusNotFound,
      wire::kFriendActionStatusSelf,
      wire::kFriendActionStatusAlreadyFriend,
      wire::kFriendActionStatusAlreadyRequested,
      wire::kFriendActionStatusListFull,
      wire::kFriendActionStatusTargetFull,
      wire::kFriendActionStatusTooManyPending,
      wire::kFriendActionStatusGone,
      wire::kFriendActionStatusInvalid,
  };
  for (uint8_t status : err_statuses) {
    store.ApplyActionResult(wire::kFriendActionReqByName, wire::FriendActionResult{6, status, 99, "Target"}, 7000);
    snap = store.ReadSnapshot(7000);
    CHECK(snap.notice_is_error);
    CHECK(!snap.notice_text.empty());
  }
  store.ApplyActionResult(wire::kFriendActionReqByName,
                          wire::FriendActionResult{7, wire::kFriendActionStatusListFull, 99, "Target"}, 7500);
  CHECK(store.ReadSnapshot(7500).notice_text == "Friend list is full");

  // kFriendActionStatusGone: Remove uses friends-list wording; request ops keep request wording (M-2)
  store.ApplyEventPush(wire::FriendEventPush{wire::kFriendEventReqAccepted, 88, "Leon"}, 7550, false);
  CHECK(store.IsFriendXuid(rpo::XuidOf(88)));
  store.ApplyActionResult(wire::kFriendActionRemove,
                          wire::FriendActionResult{71, wire::kFriendActionStatusGone, 88, "Leon"}, 7600);
  snap = store.ReadSnapshot(7600);
  CHECK(snap.notice_is_error);
  CHECK(snap.notice_text == "That player is no longer on your friends list.");
  CHECK(!store.IsFriendXuid(rpo::XuidOf(88)));

  store.ApplyActionResult(wire::kFriendActionAccept,
                          wire::FriendActionResult{72, wire::kFriendActionStatusGone, 89, "Bayman"}, 7700);
  snap = store.ReadSnapshot(7700);
  CHECK(snap.notice_is_error);
  CHECK(snap.notice_text == "That request is no longer active");

  // Invite results: single target, all-online 0/1/3, and every error status
  store.ApplyInviteResult(wire::FriendInviteResult{8, wire::kFriendInviteStatusOk, 1}, "Alice", 8000);
  snap = store.ReadSnapshot(8000);
  CHECK(!snap.notice_is_error && snap.notice_text.find("Alice") != std::string::npos);

  store.ApplyInviteResult(wire::FriendInviteResult{9, wire::kFriendInviteStatusOk, 0}, "", 8100);
  snap = store.ReadSnapshot(8100);
  CHECK(!snap.notice_is_error && !snap.notice_text.empty());

  store.ApplyInviteResult(wire::FriendInviteResult{10, wire::kFriendInviteStatusOk, 3}, "", 8200);
  snap = store.ReadSnapshot(8200);
  CHECK(!snap.notice_is_error && snap.notice_text.find("3") != std::string::npos);

  const uint8_t inv_errs[] = {
      wire::kFriendInviteStatusNotInRoom,
      wire::kFriendInviteStatusRoomFull,
      wire::kFriendInviteStatusNotFriend,
      wire::kFriendInviteStatusOffline,
      wire::kFriendInviteStatusAlreadyInRoom,
      wire::kFriendInviteStatusCooldown,
  };
  for (uint8_t status : inv_errs) {
    store.ApplyInviteResult(wire::FriendInviteResult{11, status, 0}, "Alice", 9000);
    snap = store.ReadSnapshot(9000);
    CHECK(snap.notice_is_error);
    CHECK(!snap.notice_text.empty());
  }

  // Notice expiry via SetNotice / ReadSnapshot
  store.SetNotice("Custom info", false, 10000, 2500);
  CHECK(store.ReadSnapshot(12499).notice_text == "Custom info");
  CHECK(!store.ReadSnapshot(12499).notice_is_error);
  CHECK(store.ReadSnapshot(12500).notice_text.empty());
  CHECK(!store.ReadSnapshot(12500).notice_is_error);
}

int main() {
  ActivityMappingMatchesRecon();
  XInviteInfoBinaryLayout();
  StoreAppliesStatePushesAndDedupesInvites();
  OfflinePushEmitsNoOnlineToast();
  ToastQueueCapAndTiming();
  IsFriendXuidLookup();
  ActionAndInviteNotices();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
