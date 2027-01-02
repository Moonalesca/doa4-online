// What the Online tab, the waiting/ended banner and the match box show and enable (netplay phase 1, Task 14; the match
// box: match-box plan Task 2, in the place of the F9 box). Pure: no
// ImGui, no SDK, no Windows; the ImGui code (doa4_online_tab, doa4_net_overlay, doa4_menu) only draws what Describe
// and the helpers below decide, so the decisions are host-tested (tests/host/online_view_host_test.cpp).
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "net/np_online.h"

namespace doa4::online_view {

// Release plan 3, item 6: another member of this copy's DOA ONLINE room and this copy's ping to it. `ms` has no value until
// the carrier measured it (live::RoomPing::ms, copied as it is).
struct RoomPing {
  std::string name;
  std::optional<uint32_t> ms;
  std::optional<uint32_t> delay_ms;  // jitter-aware p90 RTT for RoomAutoDelay; falls back to ms when nullopt
};

struct In {
  np::online::Status lobby;     // the lobby's Status snapshot (default Offline when lobby_open is false)
  bool lobby_open = false;  // the Online tab has created the lobby (spec 4: nothing exists before)
  bool in_session = false;  // this process runs an online session
  int32_t frame = -1;       // the session frame (-1 outside a session)
  int delay = 2;            // the session's input delay in frames
  float ping_ms = 0, frames_ahead = 0;
  std::string release;      // DOA4_RELEASE_TAG
  uint64_t build = 0;       // np::BuildIdValue() (0 = unreadable)
  bool update_busy = false;      // updater::Busy(): a check runs
  bool restart_pending = false;  // updater::RestartPending(): this process swapped a release in
  bool suits_import_busy = false;       // the Esc menu's swimsuit import runs
  bool suits_restart_pending = false;   // an Esc import changed the swimsuit folder: latched until the next start
  bool doa2u_import_busy = false;       // the app's DOA2U import runs or waits for the swap (doa2u_import::Flow::busy)
  bool doa3_import_busy = false;        // the app's DOA3 import runs or waits for the swap (doa3_import::Flow::busy)
  bool launcher = false;  // RecompLauncher started the game (issue #27; the app's launcher_)
  // Real online Task 12: DOA4_RP=online's one line (rpo_live.h TabLine), or "" (the tab as before). Release plan Task 3
  // (DV3): it is View::rpo_line, drawn as its own line; the status line stays the lobby's and Host, Join, the code, Reach
  // out, Start and Disconnect show as without it (the lobby-code mode runs beside DOA ONLINE).
  std::string rpo_line;
  // Release plan Task 3 (D3): this game is inside a DOA ONLINE room (the app: rpo::live::CurrentSid() != 0). Join, Host
  // and Start are disabled, and join_host_note is kRetailRoomText ahead of every other note.
  bool retail_room = false;
  // Release plan 3, item 6: the other room members' pings (live::RoomPings), filled by the app only while the Online tab
  // draws. Read when retail_room.
  std::vector<RoomPing> room_pings;
  // M3: rollback netcode UI & status (true on DOA4_ROLLBACK builds; rollback_window > 0 in an active rollback session).
  bool rollback_supported = false;
  uint8_t rollback_window = 0;
};

struct View {
  std::string status_line;
  std::string rpo_line;  // In::rpo_line, drawn as its own line above the status line; "" = not drawn
  // Release plan 3, item 6: one line per entry of In::room_pings, in its order, only with In::retail_room (whatever the
  // lobby state or in_session say): "<name>: ping N ms, auto input delay = M frames" with N = ms (median) and
  // M = np::rules::RoomAutoDelay(delay_ms.value_or(N)) (the room delay rule's Auto pick, 1-10), or
  // "<name>: measuring" while the ping has no value. Drawn in the tab's own "Current Connections" section (only with
  // lines), wrapped, never measured (UnwrappedNotes leaves it out).
  std::vector<std::string> room_ping_lines;
  std::string suits_line;                              // which swimsuit case the two players are in, or empty (Status::suits_text)
  std::string event_line;   // Status::event; the session_refused text when the lobby set only the flag
  // Router advice: rules::RouterLine(Status::router, Status::port, Status::router_method, Status::router_outside_port),
  // only for the host while hosting (outside a session),
  // else empty; router_warn for kBehindRouter, kOtherAddress and kNotOpened (drawn in the note colour)
  std::string router_line;
  bool router_warn = false;
  bool show_join = false, show_host = false, show_code = false, show_reach_out = false, show_start = false,
       show_leave = false, show_disconnect = false;
  bool start_enabled = false, delay_enabled = false;  // delay locked while starting / in a session
  bool show_rollback = false, rollback_enabled = false;  // M3: rollback controls (rollback build only; locked in session)
  // Auto delay pick: "For this ping (<ping>), Auto picks N frame(s)." with N = Status::delay_auto_pick (never
  // Status::delay) and the ping as the status line writes it. Read by the host's Online tab under the input delay; set
  // only for the host, lobby Connected, outside a session, once ping_samples > 0; else empty.
  std::string delay_pick_line;
  std::string code_note, hint, version_line;           // version_line: "<tag> (build <16 hex>)" or "<tag>, self-built ..."
  std::string diagnostics_line;                        // "Dropped packets: N" (spec 7); empty when Offline
  std::string display_note;                            // "The host's display settings are used during the session" or empty
  std::string session_note;                            // "Settings changed during a session are restored when it ends." in a session
  // Check for Updates (plan 1b Task 4; spec 3.1 "disabled while online"): enabled only when the lobby is Offline (or
  // was never opened), no session runs and no check is running; update_note is updater::kOnlineText when online.
  bool update_enabled = false;
  std::string update_note;
  // RecompLauncher (issue #27): with In::launcher the button and the start-up notice toggle are not drawn, update_line
  // (launcher::kUpdatesText) is drawn in the button's place, update_enabled is false and update_note is empty. Without
  // it: both drawn, update_line empty.
  bool show_update_button = true;
  bool show_notice_toggle = true;
  std::string update_line;
  // "Read release notes" (menu-width and release-notes design): disabled during an online session, as Check for Updates
  // is, so a match never loses focus to a browser; the same lobby-and-session condition, without update_busy.
  bool release_notes_enabled = false;
  // The Restart button beside it: a check swapped files in this process and no session is near.
  bool show_restart = false;
  // Join and Host (review fix round I-1): disabled while a check downloads (updater::kBusyText) and once a check swapped
  // files in this process (updater::kRestartText, which wins); join_host_note says which, else "". Release plan Task 3:
  // and inside a DOA ONLINE room (In::retail_room), whose kRetailRoomText wins over every other note.
  bool join_host_enabled = false;
  std::string join_host_note;
  // Release plan Task 3 fix round 1 (ruling T3-R3): true while join_host_note is kRetailRoomText. The tab then draws the
  // note wrapped (as router_line) and UnwrappedNotes leaves it out, so the menu is as wide in a room as outside one.
  bool join_host_note_wraps = false;
  // The Esc menu's swimsuit import button: the same lobby-and-session condition as update_enabled, without update_busy.
  bool suits_import_enabled = false;
};

// Release plan Task 3 (D3): the join_host_note inside a DOA ONLINE room, first in the note order; the lobby's own
// refusal text (np_online.h), so the view and the lobby show one string.
inline constexpr const char* kRetailRoomText = np::online::kRetailRoomText;

// Release plan Task 3 (DV4): whether a lobby in `state` is closed (Lobby::Disconnect) when this game's DOA ONLINE room
// starts: true when retail_room && !in_session and the state is kHosting, kConnecting, kConnected or kStarting; false
// for kOffline, kRestarting and kInSession (a relaunch already under way is refused by the app's relaunch provider, not
// by a disconnect).
bool ClosesLobbyForRoom(bool retail_room, np::online::State state, bool in_session);
// A direct-connection lobby that is with another player or on its way to one; not one that only waits for somebody. The upscaling of
// the DOA2U stages ends for it (doa4_doa2u_stage_choice.h).
bool LobbyPastHosting(np::online::State state);

// join_host_note texts for the swimsuit import (the note order is kRetailRoomText, kRestartText, kSuitsRestartText,
// kBusyText, kSuitsBusyText, doa2u_import::kBusyText, then doa3_import::kBusyText).
inline constexpr const char* kSuitsRestartText = "Restart the game to use the new swimsuits online.";
inline constexpr const char* kSuitsBusyText = "The swimsuits are being imported.";

// The Quit Game confirm's extra lines (quit-confirm plan, HK100-HK103), drawn under "Quit the game? ...", in this
// order.
inline constexpr const char* kQuitSessionLine = "You will leave the online session.";
inline constexpr const char* kQuitDoa2uImportLine =
    "The DOA2U costume import will stop; it is offered again at the next start.";
inline constexpr const char* kQuitDoa3ImportLine =
    "The DOA3 costume import will stop; it is offered again at the next start.";
inline constexpr const char* kQuitSuitsImportLine =
    "The DOAX2 swimsuit import will stop; it is offered again at the next start.";

// The lines to draw under the confirm's question: kQuitSessionLine when session_locked, kQuitDoa2uImportLine when the
// DOA2U import is busy (doa2u_import::Flow::busy, kQueued counts), kQuitDoa3ImportLine when the DOA3 import is busy,
// kQuitSuitsImportLine when the Esc menu's swimsuit import is busy (suits_import::Flow::busy); in that order, each at
// most once; empty when none holds.
std::vector<const char*> QuitConfirmLines(bool session_locked, bool doa2u_import_busy, bool suits_import_busy,
                                          bool doa3_import_busy = false);

View Describe(const In& in);

// The relaunch lock (one-pick spec 11.1, plan-check S9 and N11): a route that ends this lobby process to start its
// replacement is refused while the DOA2U or DOA3 import is busy, so a relaunch never kills it. MenuDialog::Restart
// (every "Restart now" button, the update's Restart, the test action "restart") reads it; the relaunch into a session
// is locked by join_host_enabled (Describe). True = refused: *status (may be null) gets doa2u_import::kBusyText (DOA2U
// takes precedence if both are true) or doa3_import::kBusyText, and `log` (may be empty) gets
// "[doa4][DOA2U-IMPORT] refused <action>: the import is busy" or "[doa4][DOA3-IMPORT] refused <action>: the import is busy".
bool RefuseRelaunch(bool doa2u_import_busy, std::string_view action, std::string* status,
                    const std::function<void(const std::string&)>& log, bool doa3_import_busy = false);

// The Esc menu's DOA2U section (plan-check N11, spec 4.6): MenuDialog::SuitsImportEnabled's rules, plus non-Windows
// and mutual exclusion with DOA3 (shares <exe>/doa2u/ download & lock).
struct Doa2uImportGate {
  bool flow = false;            // the app's DOA2U Flow exists (MenuHost::doa2u_import)
  bool windows = true;          // doa2u_import::kWindows
  bool busy = false;            // that Flow is busy
  bool doa3_import_busy = false;  // the DOA3 Flow is busy (mutually exclusive)
  bool vanilla = false;         // vanilla::Running()
  bool session_locked = false;  // LockedInSession(Control::kExtras, SessionLocked())
  const In* online = nullptr;   // the Online tab's In (MenuHost::online.state); null: no online state
  bool lobby = false;           // a lobby process (doa2u_import::StartAllowed; 5b fix 1, M6); false fails closed
};
inline constexpr const char* kDoa2uNotLobbyText = "Not in a record or replay run";
// vanilla::kOffText, which doa4_menu.cpp static_asserts equal (doa4_vanilla.h is not for this pure file).
inline constexpr const char* kDoa2uVanillaText = "off: vanilla mode";
// "" = enabled; else the text under the disabled buttons. The first that holds, in this order: no flow ("no import in this
// build"), not Windows (doa2u_import::kUnsupportedLine), busy (doa2u_import::kBusyText), doa3_import_busy
// (doa3_import::kBusyText), vanilla (kDoa2uVanillaText), session_locked (kLockedText), online play on
// (!Describe(*online).suits_import_enabled: "online play is on: disconnect first"), then not a lobby process
// (kDoa2uNotLobbyText: a record or replay run; a session already gave kLockedText).
std::string Doa2uImportDisabledWhy(const Doa2uImportGate& gate);

// The Esc menu's DOA3 section: exact same rules as Doa2uImportGate, mutually exclusive with DOA2U.
struct Doa3ImportGate {
  bool flow = false;            // the app's DOA3 Flow exists (MenuHost::doa3_import)
  bool windows = true;          // doa3_import::kWindows
  bool busy = false;            // that Flow is busy
  bool doa2u_import_busy = false;  // the DOA2U Flow is busy (mutually exclusive)
  bool vanilla = false;         // vanilla::Running()
  bool session_locked = false;  // LockedInSession(Control::kExtras, SessionLocked())
  const In* online = nullptr;   // the Online tab's In (MenuHost::online.state); null: no online state
  bool lobby = false;           // a lobby process (doa3_import::StartAllowed); false fails closed
};
std::string Doa3ImportDisabledWhy(const Doa3ImportGate& gate);

// Pure dual-pending startup offer selector: when both DOA2U and DOA3 offers are due on startup (outside first-run),
// DOA2U runs first (kDoa2u) and DOA3 stays pending for the next launch or Extras.
enum class StartupOffer : uint8_t { kNone, kDoa2u, kDoa3 };
StartupOffer PickStartupImportOffer(bool doa2u_due, bool doa3_due);

// The notes Draw shows unwrapped, each on its own line (rows the menu's window must fit, so the menu measures them):
// diagnostics_line, display_note, session_note, code_note, join_host_note, delay_pick_line, in that order. event_line
// wraps within the menu's width and is left out: measured whole, the event sentence pushed the menu past the game
// window's right edge (the menu-width design's failure). Release Task 3 fix round 1 (T3-R3): join_host_note is left
// out while join_host_note_wraps (drawn wrapped inside a DOA ONLINE room), and rpo_line (always wrapped) never measured.
std::vector<const std::string*> UnwrappedNotes(const View& v);
// The repository page ("https://github.com/" + repo) and releases page (".../releases") when repo is "owner/name"
// (exactly one '/', both sides non-empty, every other character in [A-Za-z0-9._-]); else "" (the button is then
// hidden/disabled). The string goes to the OS (ShellExecuteW on Windows, SDL_OpenURL on Linux), so the character check
// is a guard: nothing but a fixed GitHub URL, with no spaces, quotes, '&' or a scheme of its own, can reach it.
std::string RepoPageUrl(std::string_view repo);
std::string ReleasesPageUrl(std::string_view repo);
// The official DOA4 Online Discord server invite code and validated invite URL ("https://discord.gg/" + code) when
// code is non-empty and every character is in [A-Za-z0-9-]; else "" (same OS-launch guard as RepoPageUrl).
inline constexpr const char* kDiscordInviteCode = "3VtKVreXww";
std::string DiscordInviteUrl(std::string_view code);
// Compact inline installed version label ("Installed: <ver>") shown beside the update controls in the Game tab,
// stripping any "alpha-v", "v", or "V" prefix; returns "" when empty or nothing remains after stripping.
std::string InlineInstalledVersion(std::string_view release);

// The one notion of "locked": this process is in a session, or its lobby is Starting / Restarting into one (the
// host pressed Start, the joiner accepted: the games are about to restart). The seven controls below and the input delay
// all read it (fix round M2).
bool SessionLocks(const In& in);
// Whether the build id (a hash of the exe and rexruntime.dll, seconds of disk reads) is needed: the Online tab draws,
// or a lobby / a session exists. An offline game that never opened the tab never computes it (spec 4, fix round I2).
bool NeedsBuildId(bool tab_shown, bool lobby_open, bool in_session);

// The game-state controls a session locks (spec 6): every one of them reads its disabled state from here, and the
// refusal behind them (Refuse) reads the same answer, so the UI and the refusal cannot disagree.
// kGpuUploads: the Game tab's "Batch GPU uploads" checkbox (gpu_upload_prefetch, carried from the host by the hand-off);
// drawn disabled with kLockedText beneath it, so Refuse is never called for it.
enum class Control : uint8_t { kExtras, kVideoRestart, kAudioRestart, kLanguage, kGameChange, kUpdateRestart, kGpuUploads };
bool LockedInSession(Control control, bool in_session);
inline constexpr const char* kLockedText = "Not during an online session";
// True = refused: *status (may be null) gets kLockedText and `log` (may be empty) gets
// "[doa4][NET] menu: refused <action> in session". Refuse(c, x, ...) == LockedInSession(c, x).
bool Refuse(Control control, bool in_session, std::string_view action, std::string* status,
            const std::function<void(const std::string&)>& log);
// The one line the menu logs when in_session turns true:
// "[doa4][NET] menu: locked in session: extras=1 video_restart=1 audio_restart=1 language=1 game_change=1 gpu_uploads=1".
std::string LockedLine(bool in_session);

// The banner (spec 7): how a session ended, as the overlay's own enum (the overlay maps live::End onto it).
// kWorkerOrder: this PC ended the session because it could not keep worker mode 4's order (live::End::kWorkerOrder);
// kPeerWorkerOrder: the other PC did (its Leave with reason 4, wire::LeaveReason::kWorkerOrder). Lockstep port B3.
enum class Ending : uint8_t { kNone, kLeft, kPeerLeft, kPeerQuit, kPeerNotStarted, kLost, kDesync, kFrame0Timeout, kInternal,
                              kWorkerOrder, kPeerWorkerOrder };
// Review I2: the ending of a peer-left end by its reason (wire::LeaveReason as a number: 0 left, 1 desync, 2 timeout,
// 3 internal, 4 worker order), its frame (-1: a Bye) and whether the other game answered as a lobby (the refused-session path):
// refused -> kPeerNotStarted; reason 4 -> kPeerWorkerOrder (every frame); a kLeft Leave with a frame -> kPeerQuit; anything
// else -> kPeerLeft.
Ending PeerLeftEnding(int reason, int32_t frame, bool refused);
// "" = no banner. An ending wins over a hold; a hold (waiting) is "Waiting for the other player...".
// `reason`: why THIS PC ended the session itself, when np::Abort ended it (np::AbortReason; the app passes nothing for
// any other internal end, whose text is written for the log). Read for Ending::kInternal only, where a non-empty
// reason gives "The session ended: <reason>. Both games restart."; every other ending, and kInternal with an empty
// reason, has its fixed text. The other PC never gets the reason (nothing carries it), so its banner is one of the
// kPeer... texts.
std::string BannerText(bool waiting, Ending ending, std::string_view reason = {});

// ---- the match box (match-box plan Task 2): the ping and input delay of an online match, at the top of the picture ----
// A lobby-code session's ping for the box: none when ping_ms <= 0 or not finite (no measurement yet); else rounded to the
// nearest with std::lround, halves away from zero (0.3 -> 0, 0.5 -> 1, 42.4 -> 42, 41.6 -> 42; PingText rounds alike).
std::optional<uint32_t> SessionPing(float ping_ms);
struct MatchBoxIn {
  bool on = false;                  // netplay_match_box
  bool in_session = false;          // a lobby-code session (InOnlineSession); wins over room_match (they cannot co-occur)
  bool room_match = false;          // PublishedBox() has a value and CurrentSid() != 0
  uint8_t fight_state = 0;          // np::LastFightState
  int delay = 0;                    // session: LastTiming().delay; room: BoxMatch::delay
  std::optional<uint32_t> ping_ms;  // session: SessionPing(LastTiming().ping_ms); room: BoxPing
  uint8_t rollback_window = 0;      // M3: 0 = lockstep (unchanged), 1..8 = active rollback window
  uint8_t rollback_depth = 0;       // M3: recent max rollback depth (frames)
};
struct MatchBox {
  bool overlay = false;  // the overlay must exist
  std::string text;      // "" = nothing to draw
  bool operator==(const MatchBox&) const = default;
};
// overlay = on && (in_session || room_match) && fight_state 1..5. text only when overlay, fight_state 2 or 3 and
// delay >= 1: "Ping N ms   Delay M frames" (three spaces; "1 frame") or "Delay M frames" without a ping.
MatchBox DescribeMatchBox(const MatchBoxIn& in);
// What is drawn now: `text`, or "" while a banner or a timed text is up (DV7).
std::string MatchBoxDrawn(const std::string& text, bool banner_up, bool timed_up);
// The log line for a change of (text shown, delay, ping known), "" when none of the three changed. `last` is updated.
// "[doa4][NET] match box: shown delay=4 ping=42" ("ping=none"), "[doa4][NET] match box: hidden". A banner is not a change.
// delay and has_ping are compared only while the box's text is shown; while hidden only the shown flag is compared, and
// a hidden call stores delay 0 and has_ping false in `last` (amendment A1). A change of the ping's value alone
// (42 -> 43) is not a change. The first call with the box hidden gives "" (no line at start).
struct MatchBoxLog { bool shown = false, has_ping = false; int delay = 0; uint8_t rollback_window = 0; };
std::string MatchBoxLogLine(const MatchBoxIn& in, const MatchBox& box, MatchBoxLog* last);
// "Last line the tab logs once per change": "[doa4][NET] tab: <state> start=<0|1> leave=<0|1> join_host=<0|1>", then,
// when the view has a Router line, " router=<rules::RouterName of the lobby's router>" (a word, never an address), and,
// when the Host/Join note is not empty, " note=<join_host_note>".
std::string TabLogLine(const In& in, const View& view);

// Codes in the join and Reach out fields (the user, 2026-11-11): whitespace never belongs in one, so a code that arrives
// by the Paste buttons or Ctrl+V loses it. IsCodeSpace: ASCII whitespace and control characters (< 0x20, 0x7F), no-break
// space U+00A0, zero-width space U+200B, BOM U+FEFF (the field's character filter drops them as they are typed or pasted).
bool IsCodeSpace(uint32_t c);
// `text` (UTF-8) without those characters; everything else kept byte for byte.
std::string StripCodeSpaces(std::string_view text);
// The Paste buttons: the clipboard text stripped, then cut to fit a field buffer of `capacity` bytes (its terminating 0
// included), never inside a UTF-8 character.
std::string PastedCode(std::string_view clipboard, size_t capacity);

}  // namespace doa4::online_view
