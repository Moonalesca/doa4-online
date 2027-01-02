// The Online tab. See doa4_online_tab.h.

#include "doa4_online_tab.h"

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "doa4_display.h"
#include "doa4_hotkeys.h"
#include "doa4_online_chat.h"
#include "doa4_sdk.h"
#include "doa4_updater.h"  // Message() only (the app starts checks)
#include "net/np_rules.h"
#include "retail/rpo_delay.h"
#include "retail/rpo_ready.h"
#include "retail/rpo_ready_notify.h"

namespace doa4 {

namespace {
constexpr ImVec4 kNoteColor(1.0f, 0.85f, 0.4f, 1.0f);
constexpr ImVec4 kErrorColor(1.0f, 0.45f, 0.4f, 1.0f);
constexpr ImVec4 kDoneColor(0.45f, 0.9f, 0.5f, 1.0f);
// Texts drawn without wrapping, named so WidestRow measures what Draw draws.
constexpr const char* kNotAvailable = "Online play is not available in this build.";
constexpr float kCodeFieldWidth = 220.0f;  // the join and reach-out code fields and the delay slider
// The match box's checkbox (match-box plan Task 2), with the net stats hotkey's current key, F9 by default (Hotkeys K4:
// no bracket when it is (none)).
std::string StatsLabel() {
  return hotkeys::WithKey("Show ping and input delay during matches",
                          rex::cvar::Query<std::string>(hotkeys::kHotkeys[hotkeys::kNetStats].cvar));
}
constexpr const char* kNoticeLabel = "Tell me about new versions at start-up";
constexpr const char* kReleaseNotesLabel = "Read release notes";
constexpr const char* kRollbackEnableLabel = "Enable rollback netcode";
constexpr const char* kRollbackWindowLabel = "Max rollback";
constexpr const char* kReadyTurnPingLabel = "Ping when it's your turn to ready up";
constexpr const char* kReadyTurnPingVolumeLabel = "Ping volume";
constexpr const char* kReadyTurnPingNote =
    "Plays a chime and flashes the taskbar when it's your turn as a challenger in DOA ONLINE.";
constexpr const char* kChatDisplayLabel = "Chat display";
constexpr const char* kChatPositionLabel = "Chat position";
// Real online Task 17 (R171): the player name field's texts.
constexpr const char* kNameLabel = "Gamertag";
// Two lines, so neither becomes the tab's widest row (ruling T4-R9); both are measured in WidestRow.
constexpr const char* kNameRule = "1-15 letters, numbers and spaces, starting with a letter.";
constexpr const char* kNameNextStart = "A new gamertag is used from the next start.";
// One slider sets the Manual delay of both online modes (Task 5c), so their two ranges are one.
static_assert(rpo::delay::kMinFrames == np::rules::kManualDelayMin && rpo::delay::kMaxFrames == np::rules::kManualDelayMax,
              "the DOA ONLINE Manual range and DOA4 Online's must be the same 2-8");

// Steady-clock milliseconds, as doa4_net_overlay.cpp NowMs (the name field's result text, R172).
uint64_t NowMs() {
  return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now().time_since_epoch())
                      .count());
}

// The code fields drop whitespace as it is typed or pasted with Ctrl+V (ImGui runs each pasted character through the
// filter too); the user, 2026-11-11: a copied code often carries spaces or a line break.
int DropCodeSpace(ImGuiInputTextCallbackData* data) { return online_view::IsCodeSpace(data->EventChar) ? 1 : 0; }

// "Paste": the clipboard text without whitespace replaces the field (a pad player's route in, and a mouse one).
void PasteButton(const char* label, char* field, size_t capacity) {
  if (!ImGui::Button(label)) return;
  const char* clip = ImGui::GetClipboardText();
  const std::string code = online_view::PastedCode(clip ? clip : "", capacity);
  std::snprintf(field, capacity, "%s", code.c_str());
}
}  // namespace

void OnlineTab::Draw(const OnlineHost& host, const online_view::In& in, const online_view::View& view,
                     const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set,
                     const std::function<void()>& open_logs, const std::function<void()>& open_release_notes,
                     const std::function<void()>& restart, const char* restart_warning) {
  if (!host.state) {
    ImGui::TextDisabled("%s", kNotAvailable);
    return;
  }
  if (!join_seeded_) {
    join_seeded_ = true;
    const std::string last = rex::cvar::Query<std::string>("netplay_last_join");
    std::snprintf(join_, sizeof join_, "%s", last.c_str());
  }

  ImGui::SeparatorText("Online play");
  // release plan Task 3 (DV3): DOA ONLINE's line on its own line, above the lobby-code mode's status line
  if (!view.rpo_line.empty()) ImGui::TextWrapped("%s", view.rpo_line.c_str());
  // server limits Task 12 (design 5.4b): an offline start whose client got a room-now WELCOME: the Esc menu's restart
  // (MenuDialog::Restart, with its refusals during a session or a DOA2U import), and its unsaved-unlocks warning unless
  // the update row below already draws it
  if (rpo::live::RestartOffer() && restart) {
    if (ImGui::Button(rpo::live::kRestartNowLabel)) restart();
    if (restart_warning && !view.show_restart) ImGui::TextColored(kErrorColor, "%s", restart_warning);
  }
  ImGui::TextWrapped("%s", view.status_line.c_str());
  // router advice: the host's Router line, wrapped (TextColored does not wrap), in the note colour when it asks for a change
  if (!view.router_line.empty()) {
    if (view.router_warn) {
      ImGui::PushStyleColor(ImGuiCol_Text, kNoteColor);
      ImGui::TextWrapped("%s", view.router_line.c_str());
      ImGui::PopStyleColor();
    } else {
      ImGui::TextWrapped("%s", view.router_line.c_str());
    }
  }
  // Real online Task 17 (R171, R172), the kOnline branch: NameFieldShown is true only after an online or offline start
  // of the DOA ONLINE mode (Started() has no value under kOff, kLog and kOn), so no other mode draws or runs this.
  if (rpo::live::NameFieldShown(rpo::live::Started())) {
    if (!name_seeded_) {
      name_seeded_ = true;
      const std::string pending = rpo::live::PendingName();
      std::snprintf(name_, sizeof name_, "%s", pending.c_str());
    }
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(kNameLabel);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
    ImGui::InputText("##player_name", name_, sizeof name_, 0);
    ImGui::SameLine();
    if (ImGui::Button("Save##player_name")) {
      name_result_kind_ = rpo::live::SetPendingName(name_);
      name_result_.Show(rpo::live::NameSetText(name_result_kind_), NowMs(), rpo::live::kNoticeMs);
    }
    ImGui::TextDisabled("%s", kNameRule);
    ImGui::TextDisabled("%s", kNameNextStart);
    if (const std::string& said = name_result_.Text(NowMs()); !said.empty()) {
      const bool saved = name_result_kind_ == rpo::live::NameSet::kSaved;
      ImGui::TextColored(saved ? kDoneColor : kErrorColor, "%s", said.c_str());
    }
  }
  if (!view.suits_line.empty()) ImGui::TextWrapped("%s", view.suits_line.c_str());
  if (!view.event_line.empty()) {
    const bool refusal = in.lobby.refusal != "none" || in.lobby.session_refused;
    ImGui::PushStyleColor(ImGuiCol_Text, refusal ? kErrorColor : kNoteColor);
    ImGui::TextWrapped("%s", view.event_line.c_str());
    ImGui::PopStyleColor();
  }
  if (!view.diagnostics_line.empty()) ImGui::TextDisabled("%s", view.diagnostics_line.c_str());
  if (!view.display_note.empty()) ImGui::TextColored(kNoteColor, "%s", view.display_note.c_str());
  if (!view.session_note.empty()) ImGui::TextColored(kNoteColor, "%s", view.session_note.c_str());

  if (view.show_code) {
    ImGui::SeparatorText("Your code");
    ImGui::TextUnformatted(in.lobby.my_code.c_str());
    ImGui::SameLine();
    if (ImGui::Button("Copy")) ImGui::SetClipboardText(in.lobby.my_code.c_str());
    if (!view.code_note.empty()) ImGui::TextDisabled("%s", view.code_note.c_str());
  }

  if (view.show_join || view.show_host) {
    ImGui::SeparatorText("Private Match 1v1 Netplay");
    ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
    ImGui::InputText("##join_code", join_, sizeof join_, ImGuiInputTextFlags_CallbackCharFilter, DropCodeSpace);
    ImGui::SameLine();
    PasteButton("Paste##join", join_, sizeof join_);
    ImGui::SameLine();
    np::rules::Endpoint ep;
    const bool code_ok = join_[0] != '\0' && np::rules::ParseJoinCode(join_, &ep);
    // fix round I-1: Join and Host wait for an update check, and for the restart after a swap (the view decides)
    ImGui::BeginDisabled(!code_ok || !host.join || !view.join_host_enabled);
    if (ImGui::Button("Join") && host.join) {
      const std::string code = join_;
      save_then_set("netplay_last_join", code, true);
      host.join(code);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(!host.host || !view.join_host_enabled);
    if (ImGui::Button("Host") && host.host) host.host();
    ImGui::EndDisabled();
    if (!view.join_host_note.empty()) {
      if (view.join_host_note_wraps) {  // release Task 3 fix round 1 (T3-R3): the room's note wraps, as router_line
        ImGui::PushStyleColor(ImGuiCol_Text, kNoteColor);
        ImGui::TextWrapped("%s", view.join_host_note.c_str());
        ImGui::PopStyleColor();
      } else {
        ImGui::TextColored(kNoteColor, "%s", view.join_host_note.c_str());
      }
    }
    const std::string last = rex::cvar::Query<std::string>("netplay_last_join");
    if (!last.empty()) {
      if (ImGui::SmallButton("Last code")) std::snprintf(join_, sizeof join_, "%s", last.c_str());
    }
    if (join_[0] != '\0' && !code_ok) ImGui::TextColored(kErrorColor, "%s", np::rules::kBadCodeText);
  }

  if (view.show_reach_out) {
    ImGui::SeparatorText("Strict router?");
    ImGui::TextWrapped("If the other player cannot connect, type the code they show and press Reach out.");
    ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
    ImGui::InputText("##reach_code", reach_, sizeof reach_, ImGuiInputTextFlags_CallbackCharFilter, DropCodeSpace);
    ImGui::SameLine();
    PasteButton("Paste##reach", reach_, sizeof reach_);
    ImGui::SameLine();
    np::rules::Endpoint ep;
    const bool reach_ok = reach_[0] != '\0' && np::rules::ParseJoinCode(reach_, &ep);
    ImGui::BeginDisabled(!reach_ok || !host.reach_out);
    if (ImGui::Button("Reach out") && host.reach_out) host.reach_out(reach_);
    ImGui::EndDisabled();
  }

  if (view.show_start || view.show_leave || view.show_disconnect) {
    ImGui::Spacing();
    if (view.show_start) {
      ImGui::BeginDisabled(!view.start_enabled || !host.start_session);
      if (ImGui::Button("Start online session") && host.start_session) host.start_session();
      ImGui::EndDisabled();
      ImGui::SameLine();
    }
    if (view.show_leave) {
      if (ImGui::Button("Leave online session") && host.leave_session) host.leave_session();
      ImGui::SameLine();
    }
    if (view.show_disconnect) {
      if (ImGui::Button("Disconnect") && host.disconnect) host.disconnect();
    }
    ImGui::NewLine();
  }
  if (!view.hint.empty()) ImGui::TextWrapped("%s", view.hint.c_str());

  // Release plan 3, item 6 (the user, 2026-12-02: its own section): this copy's ping to each other member of its DOA ONLINE
  // room (the view decides); wrapped, so the menu is as wide as without them (UnwrappedNotes and WidestRow do not measure
  // them). No section with no lines (no room, or nobody else in it).
  if (!view.room_ping_lines.empty()) {
    ImGui::SeparatorText("Current Connections");
    for (const std::string& line : view.room_ping_lines) ImGui::TextWrapped("%s", line.c_str());
  }

  ImGui::SeparatorText("Input delay");
  ImGui::BeginDisabled(!view.delay_enabled);
  const bool automatic = rex::cvar::Query<bool>("netplay_delay_auto");
  int frames = rex::cvar::Query<int32_t>("netplay_delay");
  bool changed = false;
  if (ImGui::RadioButton("Auto", automatic) && !automatic) {
    if (save_then_set("netplay_delay_auto", "true", false)) changed = true;
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("Manual", !automatic) && automatic) {
    if (save_then_set("netplay_delay_auto", "false", false)) changed = true;
  }
  ImGui::BeginDisabled(automatic);
  ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
  // Task 5c (the user's word 2026-11-30: Manual is 2-8 in both modes): a value outside 2-8 (the command line or the
  // environment can still set one) shows as its clamp and is saved only when the slider changes it; AlwaysClamp keeps a
  // Ctrl+Click typed value inside 2-8 too.
  frames = std::clamp(frames, np::rules::kManualDelayMin, np::rules::kManualDelayMax);
  if (ImGui::SliderInt("frames", &frames, np::rules::kManualDelayMin, np::rules::kManualDelayMax, "%d",
                       ImGuiSliderFlags_AlwaysClamp)) {
    if (save_then_set("netplay_delay", std::to_string(frames), false)) changed = true;
  }
  ImGui::EndDisabled();
  ImGui::EndDisabled();
  if (changed && host.set_delay) {
    host.set_delay(rex::cvar::Query<bool>("netplay_delay_auto"), rex::cvar::Query<int32_t>("netplay_delay"));
  }
  if (!view.delay_pick_line.empty()) ImGui::TextUnformatted(view.delay_pick_line.c_str());
  // F1 (plan Task 3): the DOA ONLINE lines behind the name field's gate (plan V9: also true on an offline start of that
  // mode, where the watch note is harmless and LastMatchDelay has no value). The note is wrapped in the disabled colour
  // (it follows the window, so WidestRow leaves it out); the delay line is not. The high-ping note ("try 3 frames") was
  // removed on the user's word 2026-11-30: at 150 ms Manual 3 slowed DOA ONLINE the most (np_runs/ro/sweden).
  if (rpo::live::NameFieldShown(rpo::live::Started())) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", rpo::delay::kNoteWatch);
    ImGui::PopStyleColor();
    if (const std::optional<uint32_t> value = rpo::delay::LastMatchDelay(); value) {
      ImGui::TextDisabled("%s", rpo::delay::LastMatchText(*value).c_str());
    }
  }

  if (view.show_rollback) {
    const bool rpo_mode = rpo::live::NameFieldShown(rpo::live::Started());
    ImGui::SeparatorText(rpo_mode ? "Rollback netcode (Private matches)" : "Rollback netcode");
    ImGui::BeginDisabled(!view.rollback_enabled);
    bool rb_on = rex::cvar::Query<bool>("netplay_rollback");
    if (ImGui::Checkbox(kRollbackEnableLabel, &rb_on)) {
      save_then_set("netplay_rollback", rb_on ? "true" : "false", false);
    }
    int rb_win = std::clamp(rex::cvar::Query<int32_t>("netplay_rollback_window"), 1,
                            int(np::handoff::kMaxRollbackWindow));
    ImGui::BeginDisabled(!rb_on);
    ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
    if (ImGui::SliderInt(kRollbackWindowLabel, &rb_win, 1, int(np::handoff::kMaxRollbackWindow),
                         rb_win == 1 ? "%d frame" : "%d frames", ImGuiSliderFlags_AlwaysClamp)) {
      save_then_set("netplay_rollback_window", std::to_string(rb_win), false);
    }
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    if (in.in_session) {
      if (in.rollback_window > 0) {
        ImGui::TextWrapped("Menus stay lockstep; this session rolls back up to %u %s.", unsigned(in.rollback_window),
                           in.rollback_window == 1 ? "frame" : "frames");
      } else {
        ImGui::TextWrapped("Rollback is off for this session (lockstep).");
      }
    } else if (!rb_on) {
      ImGui::TextWrapped(rpo_mode ? "Private matches only: rollback is off; fights run in lockstep. DOA ONLINE lobbies always use rollback."
                                  : "Rollback is off; fights run in lockstep.");
    } else {
      ImGui::TextWrapped(rpo_mode ? "Private matches only: menus stay lockstep; fights roll back up to %d %s. DOA ONLINE lobbies always use rollback."
                                  : "Menus stay lockstep; fights roll back up to %d %s.",
                         rb_win, rb_win == 1 ? "frame" : "frames");
    }
    ImGui::PopStyleColor();
  }

  bool show = rex::cvar::Query<bool>("netplay_match_box");
  if (ImGui::Checkbox((StatsLabel() + "###net_stats").c_str(), &show)) {
    // In a session nothing is written to the config (it is restored at the session's end): the setting only changes in
    // memory, as F9 does. shown_changed refreshes the match box, so it goes or comes at once.
    const char* value = show ? "true" : "false";
    const bool ok = in.in_session ? rex::cvar::SetFlagByName("netplay_match_box", value)
                                  : save_then_set("netplay_match_box", value, false);
    if (ok && host.shown_changed) host.shown_changed();
  }

  ImGui::SeparatorText("Ready-up");
  bool turn_ping = rex::cvar::Query<bool>("doa4_ready_turn_ping");
  if (ImGui::Checkbox(kReadyTurnPingLabel, &turn_ping)) {
    const char* value = turn_ping ? "true" : "false";
    if (in.in_session) {
      rex::cvar::SetFlagByName("doa4_ready_turn_ping", value);
    } else {
      save_then_set("doa4_ready_turn_ping", value, false);
    }
  }
  {
    ImGui::BeginDisabled(!turn_ping);
    int ping_vol = rpo::ready::ClampTurnChimeVolumePercent(rex::cvar::Query<int32_t>("doa4_ready_turn_ping_volume"));
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(kReadyTurnPingVolumeLabel);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()));
    if (ImGui::SliderInt("##ready_turn_ping_volume", &ping_vol, rpo::ready::kTurnChimeVolumeMin,
                         rpo::ready::kTurnChimeVolumeMax, "%d %%", ImGuiSliderFlags_AlwaysClamp)) {
      rex::cvar::SetFlagByName("doa4_ready_turn_ping_volume", std::to_string(ping_vol));
    }
    if (ImGui::IsItemDeactivatedAfterEdit()) {
      const int final_vol =
          rpo::ready::ClampTurnChimeVolumePercent(rex::cvar::Query<int32_t>("doa4_ready_turn_ping_volume"));
      if (!in.in_session) {
        save_then_set("doa4_ready_turn_ping_volume", std::to_string(final_vol), false);
      }
      rpo::ready::PlayTurnChimeAudio(final_vol);
    }
    ImGui::SameLine();
    if (ImGui::Button("Test##ready_turn_ping_volume")) {
      rpo::ready::PlayTurnChimeAudio(ping_vol);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset##ready_turn_ping_volume")) {
      const std::string def = std::to_string(rpo::ready::kTurnChimeVolumeDefault);
      if (in.in_session) {
        rex::cvar::SetFlagByName("doa4_ready_turn_ping_volume", def);
      } else {
        save_then_set("doa4_ready_turn_ping_volume", def, false);
      }
      rpo::ready::PlayTurnChimeAudio(rpo::ready::kTurnChimeVolumeDefault);
    }
    ImGui::EndDisabled();
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", kReadyTurnPingNote);
  ImGui::PopStyleColor();

  ImGui::SeparatorText("Online chat");
  const bool always_hide = rex::cvar::Query<bool>("doa4_chat_always_hide");
  const bool always_show = !always_hide && rex::cvar::Query<bool>("doa4_chat_always_show");
  const int chat_mode = always_hide ? 2 : (always_show ? 1 : 0);
  auto set_chat_mode = [&](bool show_val, bool hide_val) {
    const char* sv = show_val ? "true" : "false";
    const char* hv = hide_val ? "true" : "false";
    if (in.in_session) {
      rex::cvar::SetFlagByName("doa4_chat_always_show", sv);
      rex::cvar::SetFlagByName("doa4_chat_always_hide", hv);
    } else {
      save_then_set("doa4_chat_always_show", sv, false);
      save_then_set("doa4_chat_always_hide", hv, false);
    }
  };
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted(kChatDisplayLabel);
  ImGui::SameLine();
  if (ImGui::RadioButton("Auto##chat_mode", chat_mode == 0) && chat_mode != 0) {
    set_chat_mode(false, false);
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("Always show##chat_mode", chat_mode == 1) && chat_mode != 1) {
    set_chat_mode(true, false);
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("Always hide##chat_mode", chat_mode == 2) && chat_mode != 2) {
    set_chat_mode(false, true);
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped(
      "Auto shows brief opponent pop-ups during matches and fades while spectating. Press Back to toggle chat.");
  ImGui::PopStyleColor();
  const online_chat::ChatPosition pos =
      online_chat::ParseChatPosition(rex::cvar::Query<std::string>("doa4_chat_position"));
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted(kChatPositionLabel);
  ImGui::SameLine();
  if (ImGui::RadioButton("Left##chat_pos", pos == online_chat::ChatPosition::kLeft) &&
      pos != online_chat::ChatPosition::kLeft) {
    if (in.in_session) {
      rex::cvar::SetFlagByName("doa4_chat_position", "left");
    } else {
      save_then_set("doa4_chat_position", "left", true);
    }
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("Right##chat_pos", pos == online_chat::ChatPosition::kRight) &&
      pos != online_chat::ChatPosition::kRight) {
    if (in.in_session) {
      rex::cvar::SetFlagByName("doa4_chat_position", "right");
    } else {
      save_then_set("doa4_chat_position", "right", true);
    }
  }

  ImGui::SeparatorText("About");
  ImGui::TextWrapped("%s", view.version_line.c_str());
  DrawUpdateControls(host, in, view, save_then_set, open_release_notes, restart, restart_warning,
                     /*show_release_notes=*/true, /*show_notice_checkbox=*/true, /*show_inline_version=*/false);
  if (open_logs && ImGui::Button("Open session logs")) open_logs();
}

void OnlineTab::DrawUpdateNoticeCheckbox(
    const online_view::In& in, const online_view::View& view,
    const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set) {
  // The start-up update notice (Task 15, doa4_update_notice.h): read at the next start. Its own ID scope. In a session
  // only in memory, as the match box above.
  // Not drawn under RecompLauncher (issue #27): no notice is ever shown there, so the toggle would do nothing.
  if (!view.show_notice_toggle) return;
  ImGui::PushID("update_notice");
  bool notice = rex::cvar::Query<bool>("doa4_update_notice");
  if (ImGui::Checkbox(kNoticeLabel, &notice)) {
    const char* value = notice ? "true" : "false";
    if (in.in_session) {
      rex::cvar::SetFlagByName("doa4_update_notice", value);
    } else {
      save_then_set("doa4_update_notice", value, false);
    }
  }
  ImGui::PopID();
}

void OnlineTab::DrawUpdateControls(const OnlineHost& host, const online_view::In& in, const online_view::View& view,
                                   const std::function<bool(std::string_view, std::string_view, bool)>& save_then_set,
                                   const std::function<void()>& open_release_notes,
                                   const std::function<void()>& restart, const char* restart_warning,
                                   bool show_release_notes, bool show_notice_checkbox, bool show_inline_version) {
  // Check for Updates (plan 1b Task 4; DOA2U DrawUpdateButton, doa2u_ui.cpp 433-454): disabled while online and while a
  // check runs (the view decides); the app starts the check on its own thread and its message shows below.
  // RecompLauncher (issue #27): the launcher's line, unwrapped, in the button's place (the view decides).
  if (view.show_update_button) {
    ImGui::BeginDisabled(!view.update_enabled || !host.check_updates);
    if (ImGui::Button("Check for Updates") && host.check_updates) host.check_updates();
    ImGui::EndDisabled();
  } else {
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(view.update_line.c_str());
  }
  if (view.show_restart && restart) {
    ImGui::SameLine();
    if (ImGui::Button("Restart game")) restart();
  }
  if (show_release_notes) {
    // Read release notes (menu-width and release-notes design): disabled during an online session, as Check for Updates
    // is (the view decides), and drawn disabled without a callback, so the row WidestRow measures is always the one drawn.
    ImGui::SameLine();
    ImGui::BeginDisabled(!view.release_notes_enabled || !open_release_notes);
    if (ImGui::Button(kReleaseNotesLabel) && open_release_notes) open_release_notes();
    ImGui::EndDisabled();
  }
  if (show_inline_version) {
    if (const std::string inline_ver = online_view::InlineInstalledVersion(in.release); !inline_ver.empty()) {
      ImGui::SameLine();
      ImGui::AlignTextToFramePadding();
      ImGui::TextDisabled("%s", inline_ver.c_str());
    }
  }
  if (!view.update_note.empty()) {
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled("%s", view.update_note.c_str());
  }
  // Under RecompLauncher the button's place already shows the launcher line: the updater's line would say it twice.
  if (view.show_update_button) {
    if (const std::string msg = updater::Message(); !msg.empty()) ImGui::TextWrapped("%s", msg.c_str());
  }
  if (view.show_restart && restart_warning) ImGui::TextColored(kErrorColor, "%s", restart_warning);
  if (show_notice_checkbox) {
    DrawUpdateNoticeCheckbox(in, view, save_then_set);
  }
}

float OnlineTab::WidestRow(const online_view::In& in, const online_view::View& view, const char* restart_warning) {
  const ImGuiStyle& st = ImGui::GetStyle();
  const float frame = ImGui::GetFrameHeight();
  const auto text = [](const std::string& t) { return ImGui::CalcTextSize(t.c_str(), nullptr, true).x; };
  const auto toggle = [&](const std::string& t) { return display::ToggleWidth(frame, st.ItemInnerSpacing.x, text(t)); };
  const auto button = [&](const std::string& t) { return text(t) + st.FramePadding.x * 2; };
  const auto row = [&](const std::vector<float>& items) { return display::RowWidth(items, st.ItemSpacing.x); };
  std::vector<float> w = {
      text(kNotAvailable),
      row({text(in.lobby.my_code), button("Copy")}),
      row({display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()), button("Paste##join"), button("Join"), button("Host")}),
      button("Last code"),
      text(np::rules::kBadCodeText),
      row({display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()), button("Paste##reach"), button("Reach out")}),
      row({button("Start online session"), button("Leave online session"), button("Disconnect")}),
      row({toggle("Auto"), toggle("Manual")}),
      display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()) + st.ItemInnerSpacing.x + text("frames"),
      toggle(StatsLabel()),
      toggle(kReadyTurnPingLabel),
      row({text(kReadyTurnPingVolumeLabel), display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()),
           button("Test##ready_turn_ping_volume"), button("Reset##ready_turn_ping_volume")}),
      view.show_update_button ? row({button("Check for Updates"), button("Restart game"), button(kReleaseNotesLabel),
                                     text(view.update_note.empty() ? updater::kOnlineText : view.update_note)})
                              : row({text(view.update_line), button("Restart game"), button(kReleaseNotesLabel)}),
      view.show_notice_toggle ? toggle(kNoticeLabel) : 0.f,
      button("Open session logs"),
  };
  if (const std::string inline_ver = online_view::InlineInstalledVersion(in.release); !inline_ver.empty()) {
    if (view.show_update_button) {
      w.push_back(row({button("Check for Updates"), button("Restart game"), button(kReleaseNotesLabel), text(inline_ver)}));
      w.push_back(row({button("Check for Updates"), button(kReleaseNotesLabel), text(inline_ver),
                       text(view.update_note.empty() ? updater::kOnlineText : view.update_note)}));
    } else {
      w.push_back(row({text(view.update_line), button("Restart game"), button(kReleaseNotesLabel), text(inline_ver)}));
    }
  }
  // release plan Task 3 fix round 1 (ruling T3-R3): rpo_line and the room's join_host_note are drawn wrapped and not
  // measured (UnwrappedNotes leaves the note out while join_host_note_wraps)
  // the notes this state shows unwrapped, each on its own line (online_view::UnwrappedNotes); event_line wraps within
  // the menu's width and is not measured (measured whole, it pushed the menu past the game window's right edge)
  for (const std::string* t : online_view::UnwrappedNotes(view)) w.push_back(text(*t));
  if (restart_warning) w.push_back(text(restart_warning));
  // Real online Task 17: the name field's rows, only while Draw draws them (the menu's width in every other mode is as
  // before); the result line may be any of the three texts
  if (rpo::live::NameFieldShown(rpo::live::Started())) {
    w.push_back(row({text(kNameLabel), display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()), button("Save##player_name")}));
    w.push_back(text(kNameRule));
    w.push_back(text(kNameNextStart));
    for (const rpo::live::NameSet r :
         {rpo::live::NameSet::kSaved, rpo::live::NameSet::kInvalid, rpo::live::NameSet::kCannotSave}) {
      w.push_back(text(rpo::live::NameSetText(r)));
    }
    // F1 (plan Task 3): the LastMatchText line at its widest form (Auto can produce 10); the wrapped notes are not added
    w.push_back(text(rpo::delay::LastMatchText(10)));
  }
  w.push_back(row({text(kChatDisplayLabel), toggle("Auto"), toggle("Always show"), toggle("Always hide")}));
  w.push_back(row({text(kChatPositionLabel), toggle("Left"), toggle("Right")}));
  // server limits Task 12: the "Restart now" button while Draw draws it (kRoomNowText is the wrapped rpo_line)
  if (rpo::live::RestartOffer()) w.push_back(button(rpo::live::kRestartNowLabel));
  if (view.show_rollback) {
    w.push_back(toggle(kRollbackEnableLabel));
    w.push_back(display::MenuPx(kCodeFieldWidth, ImGui::GetFontSize()) + st.ItemInnerSpacing.x +
                text(kRollbackWindowLabel));
  }
  return *std::max_element(w.begin(), w.end());
}

}  // namespace doa4
