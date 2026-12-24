// Pure Friends tab view model: formatting, sorting, badge count, and button enablement decisions.
// Zero ImGui, SDK, OS, or socket dependencies; mirrors src/doa4_online_view.{h,cpp}.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "retail/rpo_friends.h"

namespace doa4::friends_view {

struct RoomMemberInfo {
  uint32_t number = 0;
  uint64_t xuid = 0;
  std::string name;
  uint8_t relation = 0;  // wire::kFriendRelationNone / Outgoing / Incoming
};

struct In {
  bool rpo_online = false;
  bool in_rpo_room = false;
  uint64_t current_sid = 0;
  bool current_room_has_open_slot = false;
  bool in_p2p_session = false;
  bool in_rpo_match = false;
  rpo::friends::Snapshot snap;
  std::vector<RoomMemberInfo> current_room_non_friends;
  std::optional<uint32_t> confirm_remove_number;
};

struct FriendRow {
  uint32_t number = 0;
  uint64_t xuid = 0;
  std::string name;
  std::string status_text;
  bool show_join = false;
  bool join_enabled = false;
  std::string join_disabled_reason;
  bool show_invite = false;
  bool invite_enabled = false;
  std::string invite_disabled_reason;
  bool confirming_remove = false;
  uint64_t room_sid = 0;
};

struct InviteRow {
  uint64_t sid = 0;
  uint32_t inviter_number = 0;
  uint64_t inviter_xuid = 0;
  std::string inviter_name;
  std::string summary_text;
  bool join_enabled = false;
  std::string join_disabled_reason;
};

struct View {
  bool available = false;
  std::string unavailable_text;
  bool synced = false;
  int badge_count = 0;
  std::string tab_label;  // "Friends###friends_tab" or "Friends (N)###friends_tab"
  std::vector<InviteRow> invites;
  bool show_invite_all = false;
  bool invite_all_enabled = false;
  std::string invite_all_note;
  std::vector<RoomMemberInfo> room_add_rows;
  std::vector<FriendRow> online;
  std::vector<FriendRow> offline;
  std::vector<rpo::wire::FriendReqEntry> incoming;
  std::vector<rpo::wire::FriendReqEntry> outgoing;
  std::vector<rpo::wire::FriendSearchHit> search_results;
  bool search_busy = false;
  bool join_busy = false;
  bool appear_offline = false;
  bool invite_only_rooms = false;
  std::string notice_text;
  bool notice_is_error = false;
};

View Describe(const In& in);
std::string FormatActivity(const rpo::wire::FriendEntry& f);
uint64_t SidToU64(const rpo::wire::Sid& sid);

}  // namespace doa4::friends_view
