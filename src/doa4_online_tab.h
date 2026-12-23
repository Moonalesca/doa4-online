// The Online tab of the Esc menu (netplay phase 1, Task 14): draws what doa4_online_view decides and calls the app's
// lobby callbacks. Ported in layout from DOA2U doa2u_ui.cpp 893-1014: status, event, your code + Copy, join field +
// Join + Host + Last code, reach out, Start / Leave / Disconnect, input delay, the match box (F9), version and build id, "Open
// session logs". No decision lives here that the view could make (the view is host-tested).

#pragma once

#include <functional>
#include <string>
#include <string_view>

#include "doa4_online_view.h"
#include "retail/rpo_live.h"  // real online Task 17: the player name field (PendingName, SetPendingName, TimedText)

namespace doa4 {

// The app's side of the tab (MenuHost::online). Every callback runs on the UI thread. Empty `state` = no netplay.
struct OnlineHost {
  // A snapshot of the lobby / session and the settings. `tab_shown`: the Online tab is drawing (it may then compute
  // the build id; every other caller passes false, so an offline game that never opens the tab never hashes it).
  std::function<online_view::In(bool tab_shown)> state;
  std::function<void(const std::string& code)> join;         // creates the lobby when none exists, then joins
  std::function<void()> host;                                // creates the lobby when none exists, then hosts
  std::function<void(const std::string& code)> reach_out;
  std::function<void()> disconnect;
  std::function<void()> start_session;
  std::function<void()> leave_session;
  std::function<void(bool automatic, int frames)> set_delay;
  std::function<void()> shown_changed;                       // the match box or FPS setting changed (the overlay follows it)
  std::function<void()> check_updates;                       // Check for Updates (plan 1b Task 4): the app starts it
};

class OnlineTab {
 public:
  // `save_then_set(name, value, quote)`: the menu's SaveThenSet (saves to the toml first, then sets the cvar; false =
  // failed, the menu's status line says why). `open_logs`: closes the menu and opens <user data>/netplay/sessions.
  // `open_release_notes`: the "Read release notes" button's action (the menu closes itself and hands the releases page
  // to the OS); empty = the button is drawn disabled (as it is in a session, view.release_notes_enabled), so the row
  // WidestRow measures stays the one drawn.
  // `restart`: restarts the game, once an update waits for that; `restart_warning`: shown beside the button, or nullptr.
  void Draw(const OnlineHost& host, const online_view::In& in, const online_view::View& view,
            const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set,
            const std::function<void()>& open_logs, const std::function<void()>& open_release_notes,
            const std::function<void()>& restart, const char* restart_warning);
  // Draws Check for Updates, optional inline installed version / Restart game / Read release notes, live updater
  // message, and optional start-up update notice checkbox. Shared by the Online tab and the top of the Game tab.
  static void DrawUpdateControls(const OnlineHost& host, const online_view::In& in, const online_view::View& view,
                                 const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set,
                                 const std::function<void()>& open_release_notes,
                                 const std::function<void()>& restart, const char* restart_warning,
                                 bool show_release_notes, bool show_notice_checkbox = true,
                                 bool show_inline_version = false);
  // Draws the "Tell me about new versions at start-up" checkbox (shared by Online tab and Game -> Start-up).
  static void DrawUpdateNoticeCheckbox(const online_view::In& in, const online_view::View& view,
                                       const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set);
  // The widest row Draw draws without wrapping for this state (Task 12 fix round 2; the menu's minimum width), measured
  // with the font in use.
  static float WidestRow(const online_view::In& in, const online_view::View& view, const char* restart_warning);

 private:
  char join_[64] = {};
  char reach_[64] = {};
  bool join_seeded_ = false;  // the join field starts from the last code once
  // Real online Task 17 (R171, R172): the `Gamertag` field (15 characters + NUL), seeded once from PendingName() the
  // first time it is shown; the last Save's result text, shown for rpo::live::kNoticeMs, and which result it was.
  char name_[16] = {};
  bool name_seeded_ = false;
  rpo::live::TimedText name_result_;
  rpo::live::NameSet name_result_kind_ = rpo::live::NameSet::kSaved;
};

}  // namespace doa4
