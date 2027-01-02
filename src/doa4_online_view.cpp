#include "doa4_online_view.h"

#include <cmath>
#include <cstdio>

#include "doa4_doa2u_import_flow.h"  // kBusyText and kUnsupportedLine only (the view links no flow code)
#include "doa4_doa3_import_flow.h"  // kBusyText and kUnsupportedLine only (the view links no flow code)
#include "doa4_launcher.h"  // kUpdatesText (header only)
#include "doa4_updater.h"  // kOnlineText only (the view links no updater code)
#include "net/np_rules.h"

namespace doa4::online_view {

namespace {

using np::online::State;

constexpr const char* kSessionRefusedText = "The other player's game did not start the session.";
constexpr const char* kDisplayNote = "The host's display settings are used during the session";
constexpr const char* kSessionNote = "Settings changed during a session are restored when it ends.";
constexpr const char* kJoinerHint = "The host starts the online session; both games then restart.";
constexpr const char* kJoinerCodeNote =
    "Taking long? Send this code to the host; they type it under Strict router? and press Reach out.";

// The names status.txt uses (np_online StateName); the pure view cannot link the lobby.
const char* StateText(State s) {
  switch (s) {
    case State::kOffline: return "offline";
    case State::kHosting: return "hosting";
    case State::kConnecting: return "connecting";
    case State::kConnected: return "connected";
    case State::kStarting: return "starting";
    case State::kRestarting: return "restarting";
    case State::kInSession: return "in_session";
  }
  return "offline";
}

std::string PingText(float ping_ms) {
  char buf[64];
  std::snprintf(buf, sizeof buf, "%lld ms", std::llround(ping_ms));
  return buf;
}

std::string DelayText(int frames) {
  char buf[96];
  std::snprintf(buf, sizeof buf, "%d frame%s (%lld ms)", frames, frames == 1 ? "" : "s",
                std::llround(frames * 1000.0 / 60.0));
  return buf;
}

}  // namespace

std::optional<uint32_t> SessionPing(float ping_ms) {
  if (!std::isfinite(ping_ms) || ping_ms <= 0) return std::nullopt;  // no measurement yet
  return uint32_t(std::lround(ping_ms));
}

MatchBox DescribeMatchBox(const MatchBoxIn& in) {
  MatchBox box;
  box.overlay = in.on && (in.in_session || in.room_match) && in.fight_state >= 1 && in.fight_state <= 5;
  if (!box.overlay || (in.fight_state != 2 && in.fight_state != 3) || in.delay < 1) return box;
  const std::string delay = "Delay " + std::to_string(in.delay) + (in.delay == 1 ? " frame" : " frames");
  box.text = in.ping_ms ? "Ping " + std::to_string(*in.ping_ms) + " ms   " + delay : delay;
  if (in.rollback_window > 0) {
    box.text += "   Rollback " + std::to_string(in.rollback_depth) + "/" + std::to_string(in.rollback_window) + "f";
  }
  return box;
}

std::string MatchBoxDrawn(const std::string& text, bool banner_up, bool timed_up) {
  return banner_up || timed_up ? std::string() : text;
}

std::string MatchBoxLogLine(const MatchBoxIn& in, const MatchBox& box, MatchBoxLog* last) {
  // Amendment A1: delay and ping are compared only while the text is shown; a hidden box keeps delay 0, no ping.
  MatchBoxLog now;
  now.shown = !box.text.empty();
  if (now.shown) {
    now.has_ping = in.ping_ms.has_value();
    now.delay = in.delay;
    now.rollback_window = in.rollback_window;
  }
  const bool changed = now.shown
                           ? (!last->shown || last->delay != now.delay || last->has_ping != now.has_ping ||
                              last->rollback_window != now.rollback_window)
                           : last->shown;
  *last = now;
  if (!changed) return {};
  if (!now.shown) return "[doa4][NET] match box: hidden";
  return "[doa4][NET] match box: shown delay=" + std::to_string(now.delay) +
         " ping=" + (in.ping_ms ? std::to_string(*in.ping_ms) : std::string("none")) +
         (now.rollback_window > 0 ? " rb=" + std::to_string(now.rollback_window) : std::string());
}

View Describe(const In& in) {
  View v;
  const np::online::Status& st = in.lobby;
  // A session process is "in session" whatever its lobby says yet (before the peer's first Hello the lobby is
  // kConnecting); a lobby that was never opened is Offline.
  const State state = !in.lobby_open && !in.in_session ? State::kOffline : st.state;
  const bool session = in.in_session;
  const bool open = state != State::kOffline || session;

  if (session) {
    v.status_line = std::string("In an online session as the ") + (st.is_host ? "host" : "joiner") + " - delay " +
                    DelayText(in.delay) + ", ping " + PingText(in.ping_ms) +
                    (in.rollback_window > 0 ? ", rollback " + std::to_string(in.rollback_window) + "f" : std::string());
    v.suits_line = st.suits_text;
    v.show_leave = true;
    v.display_note = kDisplayNote;
    v.session_note = kSessionNote;
  } else {
    switch (state) {
      case State::kOffline:
        v.status_line = "Not connected";
        v.show_join = v.show_host = true;
        break;
      case State::kHosting:
        v.status_line = "Waiting for the other player to join";
        v.show_disconnect = true;
        v.show_reach_out = true;
        break;
      case State::kConnecting:
        v.status_line = "Connecting...";
        v.show_disconnect = true;
        break;
      case State::kConnected:
        // final review R2-I3: the peer's address, so a player can tell the friend from a stranger holding the slot
        v.status_line = "Connected to the other player" +
                        (st.peer_address.empty() ? std::string() : " at " + st.peer_address) + " (" +
                        (st.ping_samples > 0 ? "ping " + PingText(st.ping_ms) : std::string("measuring the ping...")) +
                        ")";
        v.show_disconnect = true;
        v.show_start = st.is_host;
        v.start_enabled = st.is_host && st.can_start && !in.retail_room;  // release Task 3 (D3): not in a DOA ONLINE room
        // Auto delay pick: the host compares Auto's pick with its own choice; the pick, never st.delay (the Manual
        // value when Manual is selected), and no line before the first Pong (the pick is then DelayFromRtt(-1) = 8)
        if (st.is_host && st.ping_samples > 0) {
          const int n = st.delay_auto_pick;
          v.delay_pick_line = "For this ping (" + PingText(st.ping_ms) + "), Auto picks " + std::to_string(n) +
                              (n == 1 ? " frame." : " frames.");
        }
        break;
      case State::kStarting:
        v.status_line = "Starting the online session...";
        v.show_disconnect = true;
        break;
      case State::kRestarting:
        v.status_line = "Restarting into the online session...";
        break;
      case State::kInSession:  // a lobby that says so without the process flag: treat as a session too
        v.status_line = std::string("In an online session as the ") + (st.is_host ? "host" : "joiner");
        v.show_leave = true;
        break;
    }
    if (state == State::kConnected || state == State::kStarting || state == State::kRestarting) {
      if (!st.is_host) v.display_note = kDisplayNote;
      v.suits_line = st.suits_text;
    }
  }

  v.delay_enabled = !SessionLocks(in);  // locked while starting and in a session (one notion, fix round M2)
  v.show_rollback = in.rollback_supported;
  v.rollback_enabled = in.rollback_supported && !SessionLocks(in);

  // Check for Updates (plan 1b Task 4): only offline. The swap renames this exe, and a restart into a session relaunches
  // that path (DOA2U's reason, doa2u_ui.cpp 435-437); `open` is true in every lobby state but Offline and in a session.
  v.update_enabled = !open && !in.update_busy;
  if (open) v.update_note = updater::kOnlineText;
  // RecompLauncher (issue #27): the launcher keeps the files up to date, so no button, no note about it and no start-up
  // notice toggle; its line takes the button's place.
  if (in.launcher) {
    v.update_enabled = false;
    v.update_note.clear();
    v.show_update_button = false;
    v.show_notice_toggle = false;
    v.update_line = launcher::kUpdatesText;
  }
  // Read release notes: a browser must never take the focus from a match, so offline only; a running check does not
  // matter to it (it opens a page and changes nothing in this process).
  v.release_notes_enabled = !open;
  v.show_restart = in.restart_pending && !SessionLocks(in);
  // Review fix round I-1: no online play while a check downloads or once it swapped files in this process (the
  // relaunch into a session would start the new exe, whose hand-off build check refuses the session).
  // Task 6: and while an Esc swimsuit import runs, and after one changed the swimsuit folder until the next start (the lobby's
  // swimsuit checksum is fixed at start). Note order: kRestartText, kSuitsRestartText, kBusyText, kSuitsBusyText.
  // One-pick Task 5b (spec 11.1, plan-check S6): and while the DOA2U import is busy (the relaunch into a session would end
  // it), with its kBusyText last in the order. No latch after it ends (spec 11.1: the lobby's library is unchanged).
  // Release plan Task 3 (D3): and inside a DOA ONLINE room, whose note (the user's wording) is first in the order.
  v.suits_import_enabled = !open;
  v.join_host_enabled = !in.update_busy && !in.restart_pending && !in.suits_import_busy && !in.suits_restart_pending &&
                        !in.doa2u_import_busy && !in.doa3_import_busy && !in.retail_room;
  v.join_host_note = in.retail_room                ? kRetailRoomText
                     : in.restart_pending          ? updater::kRestartText
                     : in.suits_restart_pending    ? kSuitsRestartText
                     : in.update_busy              ? updater::kBusyText
                     : in.suits_import_busy        ? kSuitsBusyText
                     : in.doa2u_import_busy        ? doa2u_import::kBusyText.data()
                     : in.doa3_import_busy         ? doa3_import::kBusyText.data()
                                                   : "";
  v.join_host_note_wraps = in.retail_room;  // fix round 1 (T3-R3): the room's note is drawn wrapped, not measured

  // the code: shown while hosting or connected as the host, when the lobby has one; and (review fix round G-R) to a
  // joiner still connecting, so that the host can "Reach out" to it through a strict router
  const bool joiner_waiting = !session && state == State::kConnecting;
  if (!session && (state == State::kHosting || (state == State::kConnected && st.is_host) || joiner_waiting) &&
      !st.my_code.empty()) {
    v.show_code = true;
  }
  // router advice: what the router did for the host's port, only while the host waits for a joiner
  if (!session && state == State::kHosting && st.is_host) {
    v.router_line = np::rules::RouterLine(st.router, st.port, st.router_method, st.router_outside_port);
    v.router_warn = st.router == np::rules::RouterOutcome::kBehindRouter ||
                    st.router == np::rules::RouterOutcome::kOtherAddress ||
                    st.router == np::rules::RouterOutcome::kNotOpened;
  }
  v.code_note = joiner_waiting ? kJoinerCodeNote : st.code_note;
  v.hint = (state == State::kConnected && !st.is_host && !session) ? kJoinerHint : st.hint;

  v.event_line = !st.event.empty() ? st.event : (st.session_refused ? kSessionRefusedText : "");
  if (open) v.diagnostics_line = "Dropped packets: " + std::to_string(st.dropped);

  if (np::rules::IsDevBuild(in.release)) {
    v.version_line = in.release + ", self-built - only the same build can join";
  } else {
    v.version_line = in.release;
  }
  if (in.build == 0) {
    v.version_line += " (build unreadable)";
  } else {
    char buf[40];
    std::snprintf(buf, sizeof buf, " (build %016llx)", static_cast<unsigned long long>(in.build));
    v.version_line += buf;
  }
  // real online Task 12, release plan Task 3 (DV3): the mode's line is its own line; the lobby's controls stay
  v.rpo_line = in.rpo_line;
  // Release plan 3, item 6: the room's other members, one line each; only retail_room gates it
  if (in.retail_room) {
    for (const RoomPing& p : in.room_pings) {
      if (!p.ms) {
        v.room_ping_lines.push_back(p.name + ": measuring");
        continue;
      }
      v.room_ping_lines.push_back(p.name + ": ping " + PingText(float(*p.ms)) + ", auto input delay = " +
                                  std::to_string(np::rules::RoomAutoDelay(int(p.delay_ms.value_or(*p.ms)))) +
                                  " frames");
    }
  }
  return v;
}

bool SessionLocks(const In& in) {
  if (in.in_session) return true;
  if (!in.lobby_open) return false;
  const State s = in.lobby.state;
  return s == State::kStarting || s == State::kRestarting || s == State::kInSession;
}

bool ClosesLobbyForRoom(bool retail_room, np::online::State state, bool in_session) {
  if (!retail_room || in_session) return false;
  return state == State::kHosting || state == State::kConnecting || state == State::kConnected ||
         state == State::kStarting;
}

bool LobbyPastHosting(np::online::State state) { return state != State::kOffline && state != State::kHosting; }

bool NeedsBuildId(bool tab_shown, bool lobby_open, bool in_session) { return tab_shown || lobby_open || in_session; }

bool RefuseRelaunch(bool doa2u_import_busy, std::string_view action, std::string* status,
                    const std::function<void(const std::string&)>& log, bool doa3_import_busy) {
  if (doa2u_import_busy) {
    if (status) *status = std::string(doa2u_import::kBusyText);
    if (log) log("[doa4][DOA2U-IMPORT] refused " + std::string(action) + ": the import is busy");
    return true;
  }
  if (doa3_import_busy) {
    if (status) *status = std::string(doa3_import::kBusyText);
    if (log) log("[doa4][DOA3-IMPORT] refused " + std::string(action) + ": the import is busy");
    return true;
  }
  return false;
}

std::vector<const char*> QuitConfirmLines(bool session_locked, bool doa2u_import_busy, bool suits_import_busy,
                                          bool doa3_import_busy) {
  std::vector<const char*> lines;
  if (session_locked) lines.push_back(kQuitSessionLine);
  if (doa2u_import_busy) lines.push_back(kQuitDoa2uImportLine);
  if (doa3_import_busy) lines.push_back(kQuitDoa3ImportLine);
  if (suits_import_busy) lines.push_back(kQuitSuitsImportLine);
  return lines;
}

std::string Doa2uImportDisabledWhy(const Doa2uImportGate& g) {
  if (!g.flow) return "no import in this build";
  if (!g.windows) return std::string(doa2u_import::kUnsupportedLine);
  if (g.busy) return std::string(doa2u_import::kBusyText);
  if (g.doa3_import_busy) return std::string(doa3_import::kBusyText);
  if (g.vanilla) return kDoa2uVanillaText;
  if (g.session_locked) return kLockedText;
  if (g.online && !Describe(*g.online).suits_import_enabled) return "online play is on: disconnect first";
  if (!g.lobby) return kDoa2uNotLobbyText;  // StartAllowed's rule (the view links no flow code)
  return {};
}

std::string Doa3ImportDisabledWhy(const Doa3ImportGate& g) {
  if (!g.flow) return "no import in this build";
  if (!g.windows) return std::string(doa3_import::kUnsupportedLine);
  if (g.busy) return std::string(doa3_import::kBusyText);
  if (g.doa2u_import_busy) return std::string(doa2u_import::kBusyText);
  if (g.vanilla) return kDoa2uVanillaText;
  if (g.session_locked) return kLockedText;
  if (g.online && !Describe(*g.online).suits_import_enabled) return "online play is on: disconnect first";
  if (!g.lobby) return kDoa2uNotLobbyText;  // StartAllowed's rule (the view links no flow code)
  return {};
}

StartupOffer PickStartupImportOffer(bool doa2u_due, bool doa3_due) {
  if (doa2u_due) return StartupOffer::kDoa2u;
  if (doa3_due) return StartupOffer::kDoa3;
  return StartupOffer::kNone;
}

bool LockedInSession(Control, bool in_session) { return in_session; }

bool Refuse(Control control, bool in_session, std::string_view action, std::string* status,
            const std::function<void(const std::string&)>& log) {
  if (!LockedInSession(control, in_session)) return false;
  if (status) *status = kLockedText;
  if (log) log("[doa4][NET] menu: refused " + std::string(action) + " in session");
  return true;
}

std::string LockedLine(bool in_session) {
  if (!in_session) return {};
  auto flag = [&](Control c) { return LockedInSession(c, in_session) ? "1" : "0"; };
  return std::string("[doa4][NET] menu: locked in session: extras=") + flag(Control::kExtras) +
         " video_restart=" + flag(Control::kVideoRestart) + " audio_restart=" + flag(Control::kAudioRestart) +
         " language=" + flag(Control::kLanguage) + " game_change=" + flag(Control::kGameChange) +
         " gpu_uploads=" + flag(Control::kGpuUploads);
}

Ending PeerLeftEnding(int reason, int32_t frame, bool refused) {
  if (refused) return Ending::kPeerNotStarted;
  if (reason == 4) return Ending::kPeerWorkerOrder;  // wire::LeaveReason::kWorkerOrder (lockstep port B3), at every frame
  if (reason == 0 && frame >= 0) return Ending::kPeerQuit;  // wire::LeaveReason::kLeft with a frame: the other player quit
  return Ending::kPeerLeft;  // a Bye (frame -1), kTimeout, kInternal, anything else
}

std::string BannerText(bool waiting, Ending ending, std::string_view reason) {
  switch (ending) {
    case Ending::kDesync: return "The games went out of sync. The session ended; both games restart.";
    case Ending::kLost: return "The other player stopped responding. The session ended; both games restart.";
    case Ending::kPeerLeft: return "The other player left the session.";
    case Ending::kPeerQuit: return "The other player quit the session.";
    case Ending::kPeerNotStarted: return "The other player's game did not start the session.";
    case Ending::kFrame0Timeout: return "The other player's game did not come back.";
    case Ending::kLeft: return "You left the session.";
    case Ending::kInternal: {
      // This PC ended the session itself and holds the reason: the banner names it. No other ending reads `reason`.
      if (reason.empty()) return "The session ended unexpectedly; both games restart.";
      std::string text = "The session ended: ";
      text += reason;
      text += ". Both games restart.";
      return text;
    }
    case Ending::kWorkerOrder: return "This PC could not keep the session's timing. The session ended; both games restart.";
    case Ending::kPeerWorkerOrder:
      return "The other player's PC could not keep the session's timing. The session ended; both games restart.";
    case Ending::kNone: break;
  }
  return waiting ? "Waiting for the other player..." : "";
}

std::string TabLogLine(const In& in, const View& view) {
  const State state = in.in_session ? State::kInSession : (in.lobby_open ? in.lobby.state : State::kOffline);
  return std::string("[doa4][NET] tab: ") + StateText(state) + " start=" + (view.start_enabled ? "1" : "0") +
         " leave=" + (view.show_leave ? "1" : "0") +
         " join_host=" + (view.join_host_enabled ? "1" : "0") +
         (view.router_line.empty() ? std::string() : std::string(" router=") + np::rules::RouterName(in.lobby.router)) +
         (view.join_host_note.empty() ? std::string() : " note=" + view.join_host_note);
}

bool IsCodeSpace(uint32_t c) {
  return c <= 0x20 || c == 0x7F || c == 0x00A0 || c == 0x200B || c == 0xFEFF;
}

std::string StripCodeSpaces(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  size_t i = 0;
  while (i < text.size()) {
    const uint8_t lead = uint8_t(text[i]);
    size_t len = 1;
    uint32_t cp = lead;
    if (lead >= 0xF0 && lead <= 0xF4) {
      len = 4;
      cp = lead & 0x07;
    } else if (lead >= 0xE0) {
      len = 3;
      cp = lead & 0x0F;
    } else if (lead >= 0xC2 && lead <= 0xDF) {
      len = 2;
      cp = lead & 0x1F;
    }
    bool whole = i + len <= text.size();
    for (size_t k = 1; whole && k < len; ++k) {
      const uint8_t b = uint8_t(text[i + k]);
      whole = (b & 0xC0) == 0x80;
      cp = (cp << 6) | (b & 0x3F);
    }
    if (!whole) {  // not a whole UTF-8 character: keep the byte as it is
      len = 1;
      cp = 0x80;
    }
    if (!IsCodeSpace(cp)) out.append(text.substr(i, len));
    i += len;
  }
  return out;
}

std::string PastedCode(std::string_view clipboard, size_t capacity) {
  const std::string s = StripCodeSpaces(clipboard);
  if (capacity == 0) return {};
  if (s.size() <= capacity - 1) return s;
  size_t cut = capacity - 1;
  while (cut > 0 && (uint8_t(s[cut]) & 0xC0) == 0x80) --cut;
  return s.substr(0, cut);
}

std::vector<const std::string*> UnwrappedNotes(const View& v) {
  // event_line is not here: it wraps within the menu's normal width (measured whole, it widened the menu past the game
  // window's right edge). Every text Draw shows unwrapped stays measured. Release Task 3 fix round 1 (T3-R3): left out
  // too are join_host_note while it wraps (kRetailRoomText, join_host_note_wraps) and rpo_line, always drawn wrapped.
  std::vector<const std::string*> notes = {&v.diagnostics_line, &v.display_note, &v.session_note, &v.code_note};
  if (!v.join_host_note_wraps) notes.push_back(&v.join_host_note);
  notes.push_back(&v.delay_pick_line);
  return notes;
}

std::string RepoPageUrl(std::string_view repo) {
  // The ShellExecuteW guard: only owner/name with [A-Za-z0-9._-] on both sides of one '/' reaches the OS.
  size_t slashes = 0;
  for (const char c : repo) {
    if (c == '/') {
      ++slashes;
      continue;
    }
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '_' ||
                    c == '-';
    if (!ok) return "";
  }
  const size_t slash = repo.find('/');
  if (slashes != 1 || slash == 0 || slash + 1 == repo.size()) return "";
  // string + string_view is C++26 only (the product builds at C++23): append.
  std::string s = "https://github.com/";
  s.append(repo);
  return s;
}

std::string ReleasesPageUrl(std::string_view repo) {
  std::string s = RepoPageUrl(repo);
  if (s.empty()) return "";
  s.append("/releases");
  return s;
}

std::string DiscordInviteUrl(std::string_view code) {
  if (code.empty()) return "";
  for (const char c : code) {
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-';
    if (!ok) return "";
  }
  std::string s = "https://discord.gg/";
  s.append(code);
  return s;
}

std::string InlineInstalledVersion(std::string_view release) {
  if (release.rfind("alpha-v", 0) == 0) {
    release.remove_prefix(7);
  } else if (!release.empty() && (release.front() == 'v' || release.front() == 'V')) {
    release.remove_prefix(1);
  }
  if (release.empty()) return "";
  std::string s = "Installed: ";
  s.append(release);
  return s;
}

}  // namespace doa4::online_view
