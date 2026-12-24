// The Friends tab of the Esc menu: draws what doa4_friends_view decides and calls the app's
// friends/presence/invite callbacks. Mirrors src/doa4_online_tab.{h,cpp}.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "doa4_friends_view.h"

namespace doa4 {

struct FriendsHost {
  std::function<friends_view::In()> state;  // empty = unavailable
  std::function<void(const std::string& prefix)> search;
  std::function<void(const std::string& name)> request_by_name;
  std::function<void(uint32_t number)> request_by_number;
  std::function<void(uint32_t number)> accept;
  std::function<void(uint32_t number)> decline;
  std::function<void(uint32_t number)> cancel;
  std::function<void(uint32_t number)> remove;
  std::function<void()> accept_all;
  std::function<void()> decline_all;
  std::function<void(uint32_t number, const std::string& name)> invite;
  std::function<void()> invite_all;
  std::function<void(uint64_t sid, uint64_t inviter_xuid)> join_room;
  std::function<void(uint64_t sid)> dismiss_invite;
  std::function<void(bool appear_offline, bool invite_only_rooms)> set_privacy;
  std::function<void(bool notices_on, bool online_notices_on)> notice_prefs_changed;
};

class FriendsTab {
 public:
  void Draw(const FriendsHost& host, const friends_view::In& in, const friends_view::View& view,
            const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set);
  void ResetTransient();  // clears two-step confirm_remove_ when leaving the Friends tab
  std::optional<uint32_t> ConfirmRemoveNumber() const { return confirm_remove_; }
  static float WidestRow(const friends_view::View& view);

 private:
  char search_[16] = {};
  std::optional<uint32_t> confirm_remove_;
};

}  // namespace doa4
