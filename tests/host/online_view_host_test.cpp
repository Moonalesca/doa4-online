// Host test for src/doa4_online_view (Task 14): what the Online tab shows and enables, the banner words, the match box
// and the four session locks. Built and run by run_online_view_test.bat. No files, no sockets.

#include <cmath>
#include <cstdio>
#include <limits>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "../../src/doa4_doa2u_import_flow.h"
#include "../../src/doa4_doa3_import_flow.h"
#include "../../src/doa4_online_view.h"
#include "../../src/net/np_rules.h"

using namespace doa4::online_view;
using doa4::np::online::State;
using doa4::np::online::Status;
using doa4::np::rules::RouterMethod;
using doa4::np::rules::RouterOutcome;

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                                    \
  do {                                                                 \
    ++g_checks;                                                        \
    if (!(cond)) {                                                     \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
      std::fflush(stdout);                                             \
      ++g_failures;                                                    \
    }                                                                  \
  } while (0)
#define CHECK_EQ(a, b)                                                                                      \
  do {                                                                                                      \
    ++g_checks;                                                                                             \
    const std::string va_ = (a), vb_ = (b);                                                                 \
    if (va_ != vb_) {                                                                                       \
      std::printf("FAIL %s:%d: %s\n   got:  [%s]\n   want: [%s]\n", __FILE__, __LINE__, #a, va_.c_str(),   \
                  vb_.c_str());                                                                             \
      std::fflush(stdout);                                                                                  \
      ++g_failures;                                                                                         \
    }                                                                                                       \
  } while (0)

static In Open(State state, bool host) {
  In in;
  in.lobby_open = true;
  in.lobby.state = state;
  in.lobby.is_host = host;
  in.release = "netplay-v1.2.3";
  in.build = 0x0123456789abcdefull;
  return in;
}

static bool Has(const std::string& hay, const std::string& needle) { return hay.find(needle) != std::string::npos; }

static void TestOffline() {
  In in;  // the lobby is not open: nothing exists yet
  const View v = Describe(in);
  CHECK(v.show_join && v.show_host);
  CHECK(!v.show_leave && !v.show_disconnect && !v.show_start && !v.show_code && !v.show_reach_out);
  CHECK(!v.start_enabled);
  CHECK(v.delay_enabled);
  CHECK_EQ(v.status_line, "Not connected");
  CHECK_EQ(v.diagnostics_line, "");
  CHECK_EQ(v.display_note, "");
  // an open lobby that is Offline looks the same
  View o = Describe(Open(State::kOffline, false));
  CHECK(o.show_join && o.show_host && !o.show_disconnect && o.diagnostics_line.empty());
  // Offline: no dropped counter even when the lobby counted some
  In s = Open(State::kOffline, false);
  s.lobby.dropped = 9;
  CHECK_EQ(Describe(s).diagnostics_line, "");
}

static void TestHosting() {
  In in = Open(State::kHosting, true);
  in.lobby.my_code = "AbCdEfG";
  in.lobby.code_note = "Public address found";
  const View v = Describe(in);
  CHECK(v.show_code && v.show_reach_out && v.show_disconnect);
  CHECK(!v.show_join && !v.show_host && !v.show_start && !v.show_leave);
  CHECK_EQ(v.code_note, "Public address found");
  CHECK_EQ(v.status_line, "Waiting for the other player to join");
  CHECK_EQ(v.diagnostics_line, "Dropped packets: 0");
  CHECK(v.delay_enabled);
  // a hosting lobby with no code yet (the STUN answer is pending) shows no code
  In nocode = in;
  nocode.lobby.my_code.clear();
  CHECK(!Describe(nocode).show_code);
}

static void TestConnectedHost() {
  In in = Open(State::kConnected, true);
  in.lobby.my_code = "AbCdEfG";
  in.lobby.ping_ms = 42;
  in.lobby.delay = 2;
  in.lobby.ping_samples = 3;
  in.lobby.can_start = false;  // the lobby's R14: >= 4 ping samples
  View v = Describe(in);
  CHECK(v.show_start && !v.start_enabled);  // 3 samples: shown, disabled
  CHECK(v.show_disconnect && !v.show_leave && !v.show_join && !v.show_host);
  CHECK(!v.show_reach_out);
  CHECK(v.delay_enabled);
  CHECK(Has(v.status_line, "42 ms"));
  // final review R2-I3: the Connected line names the peer's address (so the host can tell its friend from a stranger)
  in.lobby.peer_address = "198.51.100.7:7200";
  CHECK_EQ(Describe(in).status_line, "Connected to the other player at 198.51.100.7:7200 (ping 42 ms)");
  in.lobby.peer_address.clear();
  CHECK_EQ(Describe(in).status_line, "Connected to the other player (ping 42 ms)");  // no address known: as before
  // Task 5: the swimsuit line comes from the lobby and is shown once there is another player
  CHECK_EQ(Describe(in).suits_line, "");
  in.lobby.suits_text = "Swimsuits: only you";
  CHECK_EQ(Describe(in).suits_line, "Swimsuits: only you");
  CHECK_EQ(Describe(in).status_line, "Connected to the other player (ping 42 ms)");  // its own line, not this one
  for (const State s : {State::kStarting, State::kRestarting}) {
    In other = in;
    other.lobby.state = s;
    CHECK_EQ(Describe(other).suits_line, "Swimsuits: only you");
  }
  for (const State s : {State::kOffline, State::kHosting, State::kConnecting}) {
    In other = in;
    other.lobby.state = s;
    CHECK_EQ(Describe(other).suits_line, "");  // nobody to compare with
  }
  {
    In session = in;
    session.in_session = true;
    session.lobby.suits_text = "Swimsuits: both";
    session.lobby.state = State::kConnecting;  // a session process before the peer's first Hello
    CHECK_EQ(Describe(session).suits_line, "Swimsuits: both");
  }
  in.lobby.suits_text.clear();
  in.lobby.ping_samples = 4;
  in.lobby.can_start = true;
  v = Describe(in);
  CHECK(v.show_start && v.start_enabled);  // 4 samples: enabled
  // the hint comes from the lobby when it is the host's
  in.lobby.hint = "Press Start online session (both games restart).";
  CHECK_EQ(Describe(in).hint, "Press Start online session (both games restart).");
  // Connected with no ping sample yet
  In none = Open(State::kConnected, true);
  CHECK(Has(Describe(none).status_line, "measuring"));
}

static void TestConnectedJoiner() {
  In in = Open(State::kConnected, false);
  in.lobby.ping_ms = 42;
  in.lobby.ping_samples = 9;
  in.lobby.can_start = false;
  in.lobby.hint = "something else the lobby said";
  const View v = Describe(in);
  CHECK(!v.show_start);
  CHECK(!v.show_code);  // a joiner has no code to hand out, even when its lobby holds one
  In coded = in;
  coded.lobby.my_code = "AbCdEfG";
  CHECK(!Describe(coded).show_code);
  CHECK(v.show_disconnect && !v.show_leave);
  CHECK_EQ(v.hint, "The host starts the online session; both games then restart.");
  CHECK_EQ(v.display_note, "The host's display settings are used during the session");
  // a joiner that is still Connecting has no hint of ours
  CHECK(Describe(Open(State::kConnecting, false)).hint !=
        "The host starts the online session; both games then restart.");
  CHECK_EQ(Describe(Open(State::kConnecting, false)).status_line, "Connecting...");
  CHECK(Describe(Open(State::kConnecting, false)).show_disconnect);
}

static void TestStartingAndRestarting() {
  const View st = Describe(Open(State::kStarting, true));
  CHECK_EQ(st.status_line, "Starting the online session...");
  CHECK(!st.delay_enabled);  // locked while starting
  CHECK(st.show_disconnect && !st.show_start);
  const View re = Describe(Open(State::kRestarting, false));
  CHECK_EQ(re.status_line, "Restarting into the online session...");
  CHECK(!re.delay_enabled && !re.show_disconnect && !re.show_leave);
}

static void TestInSession() {
  In in = Open(State::kInSession, true);
  in.in_session = true;
  in.frame = 1200;
  in.delay = 3;
  in.ping_ms = 42.4f;
  in.lobby.dropped = 3;
  View v = Describe(in);
  CHECK(v.show_leave && !v.show_disconnect && !v.show_join && !v.show_host && !v.show_start);
  CHECK(!v.delay_enabled);
  CHECK(Has(v.status_line, "host") && !Has(v.status_line, "joiner"));
  CHECK(Has(v.status_line, "3 frames") && Has(v.status_line, "42 ms"));
  CHECK_EQ(v.diagnostics_line, "Dropped packets: 3");
  CHECK_EQ(v.display_note, "The host's display settings are used during the session");
  // the process-level flag wins over a lobby that has not reached kInSession yet (the peer's first Hello is pending)
  In early = in;
  early.lobby.state = State::kConnecting;
  early.lobby.is_host = false;
  const View e = Describe(early);
  CHECK(e.show_leave && !e.show_disconnect && !e.delay_enabled);
  CHECK(Has(e.status_line, "joiner"));
  // the session's ping and delay come from the session, not from the lobby's own fields
  in.lobby.ping_ms = 99;
  in.lobby.delay = 7;
  v = Describe(in);
  CHECK(Has(v.status_line, "3 frames") && Has(v.status_line, "42 ms") && !Has(v.status_line, "99"));
  // Fix round 1: the status line's exact delay and ping texts (PingText / DelayText; the texts the removed F9 rows
  // pinned): the frame count with its ms at 60 fps, "1 frame" singular, and the ping rounded to the nearest
  const std::string head = "In an online session as the host - delay ";
  in.ping_ms = 42.4f;
  in.delay = 1;
  CHECK_EQ(Describe(in).status_line, head + "1 frame (17 ms), ping 42 ms");  // status_delay_1
  in.delay = 3;
  CHECK_EQ(Describe(in).status_line, head + "3 frames (50 ms), ping 42 ms");  // status_delay_3
  in.delay = 8;
  CHECK_EQ(Describe(in).status_line, head + "8 frames (133 ms), ping 42 ms");  // status_delay_8
  in.delay = 3;
  in.ping_ms = 41.6f;
  CHECK_EQ(Describe(in).status_line, head + "3 frames (50 ms), ping 42 ms");  // status_ping_41_6
  in.ping_ms = 41.4f;
  CHECK_EQ(Describe(in).status_line, head + "3 frames (50 ms), ping 41 ms");  // status_ping_41_4
}

// ---- the match box (match-box plan Task 2) ----

static void TestSessionPing() {
  std::printf("-- TestSessionPing\n");
  CHECK(!SessionPing(0.0f).has_value());   // sp_zero_none: no measurement yet
  CHECK(!SessionPing(-1.0f).has_value());  // sp_negative_none
  CHECK(!SessionPing(std::nanf("")).has_value());  // sp_nan_none
  CHECK(!SessionPing(std::numeric_limits<float>::infinity()).has_value());  // sp_inf_none
  CHECK(SessionPing(0.3f) == std::optional<uint32_t>(0));    // sp_0_3_is_0: measured, rounds to 0
  CHECK(SessionPing(0.5f) == std::optional<uint32_t>(1));    // sp_0_5_is_1: lround, halves away from zero
  CHECK(SessionPing(42.4f) == std::optional<uint32_t>(42));  // sp_42_4_is_42
  CHECK(SessionPing(41.6f) == std::optional<uint32_t>(42));  // sp_41_6_is_42
}

static MatchBoxIn Mb(bool session, bool room, uint8_t state, int delay, std::optional<uint32_t> ping) {
  MatchBoxIn in;
  in.on = true;
  in.in_session = session;
  in.room_match = room;
  in.fight_state = state;
  in.delay = delay;
  in.ping_ms = ping;
  return in;
}

static void TestDescribeMatchBox() {
  std::printf("-- TestDescribeMatchBox\n");
  const std::string full = "Ping 42 ms   Delay 4 frames";
  MatchBox b = DescribeMatchBox(Mb(true, false, 2, 4, 42));
  CHECK(b.overlay);                 // mb_session_overlay
  CHECK_EQ(b.text, full);           // mb_session_text
  b = DescribeMatchBox(Mb(false, true, 2, 4, 42));
  CHECK(b.overlay);                 // mb_room_overlay
  CHECK_EQ(b.text, full);           // mb_room_text
  b = DescribeMatchBox(Mb(true, true, 2, 4, 42));  // both (cannot co-occur): the session wins, same numbers
  CHECK(b.overlay);                 // mb_both_overlay
  CHECK_EQ(b.text, full);           // mb_both_text
  CHECK_EQ(DescribeMatchBox(Mb(true, false, 2, 4, std::nullopt)).text, "Delay 4 frames");  // mb_no_ping
  CHECK_EQ(DescribeMatchBox(Mb(false, true, 2, 4, std::nullopt)).text, "Delay 4 frames");  // mb_room_no_ping
  CHECK_EQ(DescribeMatchBox(Mb(true, false, 2, 4, 0)).text, "Ping 0 ms   Delay 4 frames");  // mb_ping_0
  CHECK_EQ(DescribeMatchBox(Mb(true, false, 2, 1, 42)).text, "Ping 42 ms   Delay 1 frame");  // mb_delay_1
  CHECK_EQ(DescribeMatchBox(Mb(true, false, 2, 11, 42)).text, "Ping 42 ms   Delay 11 frames");  // mb_delay_11
  b = DescribeMatchBox(Mb(true, false, 3, 4, 42));
  CHECK(b.overlay);                 // mb_state3_overlay
  CHECK_EQ(b.text, full);           // mb_state3_text
  for (const uint8_t s : {uint8_t(1), uint8_t(4), uint8_t(5)}) {
    b = DescribeMatchBox(Mb(true, false, s, 4, 42));
    if (!b.overlay || !b.text.empty()) std::printf("   state %d: overlay %d text [%s]\n", s, b.overlay, b.text.c_str());
    CHECK(b.overlay);               // mb_state145_overlay
    CHECK(b.text.empty());          // mb_state145_no_text
  }
  for (const uint8_t s : {uint8_t(0), uint8_t(6)}) {
    b = DescribeMatchBox(Mb(true, false, s, 4, 42));
    if (b.overlay || !b.text.empty()) std::printf("   state %d: overlay %d text [%s]\n", s, b.overlay, b.text.c_str());
    CHECK(!b.overlay);              // mb_state06_no_overlay
    CHECK(b.text.empty());          // mb_state06_no_text
  }
  MatchBoxIn off = Mb(true, false, 2, 4, 42);
  off.on = false;
  CHECK(DescribeMatchBox(off) == MatchBox{});  // mb_off_neither
  CHECK(DescribeMatchBox(Mb(false, false, 2, 4, 42)) == MatchBox{});  // mb_no_match_neither
  b = DescribeMatchBox(Mb(true, false, 2, 0, 42));
  CHECK(b.overlay && b.text.empty());  // mb_delay0_overlay_no_text
  b = DescribeMatchBox(Mb(true, false, 2, -1, 42));
  CHECK(b.overlay && b.text.empty());  // mb_delay_neg1_overlay_no_text
}

static void TestMatchBoxDrawn() {
  std::printf("-- TestMatchBoxDrawn\n");
  const std::string t = "Ping 42 ms   Delay 4 frames";
  CHECK_EQ(MatchBoxDrawn(t, false, false), t);   // drawn_plain
  CHECK_EQ(MatchBoxDrawn(t, true, false), "");   // drawn_banner
  CHECK_EQ(MatchBoxDrawn(t, false, true), "");   // drawn_timed
  CHECK_EQ(MatchBoxDrawn(t, true, true), "");    // drawn_both
}

static void TestMatchBoxLogLine() {
  std::printf("-- TestMatchBoxLogLine\n");
  MatchBoxLog last;
  const auto step = [&](const MatchBoxIn& in) { return MatchBoxLogLine(in, DescribeMatchBox(in), &last); };
  CHECK_EQ(step(Mb(true, false, 1, 4, 42)), "");  // log_start_hidden: no line at start
  CHECK_EQ(step(Mb(true, false, 2, 4, 42)), "[doa4][NET] match box: shown delay=4 ping=42");  // log_first_shown
  CHECK_EQ(step(Mb(true, false, 2, 4, 43)), "");  // log_ping_value_not_a_change
  CHECK_EQ(step(Mb(true, false, 2, 4, std::nullopt)), "[doa4][NET] match box: shown delay=4 ping=none");  // log_ping_lost
  CHECK_EQ(step(Mb(true, false, 2, 4, 42)), "[doa4][NET] match box: shown delay=4 ping=42");  // log_ping_known_again
  CHECK_EQ(step(Mb(true, false, 2, 5, 42)), "[doa4][NET] match box: shown delay=5 ping=42");  // log_delay_change
  // a banner comes up: the box (not the drawn text) is what the log takes, so nothing changed
  const MatchBoxIn up = Mb(true, false, 2, 5, 42);
  const MatchBox box = DescribeMatchBox(up);
  CHECK_EQ(MatchBoxDrawn(box.text, true, false), "");  // log_banner_precondition: the drawn text is gone
  CHECK_EQ(MatchBoxLogLine(up, box, &last), "");       // log_banner_not_a_change
  CHECK_EQ(step(Mb(true, false, 4, 5, 42)), "[doa4][NET] match box: hidden");  // log_hidden
  CHECK_EQ(step(Mb(true, false, 1, 5, 42)), "");  // log_hidden_again
  // A1: while hidden only the shown flag counts (a hidden box with another delay and a ping: no line), and the hidden
  // state holds delay 0 and no ping
  CHECK_EQ(step(Mb(true, false, 1, 4, 42)), "");  // log_hidden_delay_ignored
  CHECK(!last.shown && last.delay == 0 && !last.has_ping);  // log_hidden_state_reset
  CHECK_EQ(step(Mb(true, false, 2, 4, 42)), "[doa4][NET] match box: shown delay=4 ping=42");  // log_shown_again
}

static void TestDiagnostics() {
  In in = Open(State::kConnected, true);
  in.lobby.dropped = 3;
  CHECK_EQ(Describe(in).diagnostics_line, "Dropped packets: 3");
  in.lobby.dropped = 0;
  CHECK_EQ(Describe(in).diagnostics_line, "Dropped packets: 0");
  CHECK_EQ(Describe(Open(State::kOffline, false)).diagnostics_line, "");
}

static void TestVersionLine() {
  In in = Open(State::kOffline, false);
  View v = Describe(in);
  CHECK_EQ(v.version_line, "netplay-v1.2.3 (build 0123456789abcdef)");
  in.release = "dev";
  v = Describe(in);
  CHECK(Has(v.version_line, "dev, self-built"));
  CHECK(Has(v.version_line, "only the same build can join"));
  CHECK(Has(v.version_line, "0123456789abcdef"));
  // P3D-2: a release whose last number is 0 (alpha 0.3.0) is a release, shown as one; only an unparsable tag is self-built
  in.release = "netplay-v1.2.0";
  CHECK(!Has(Describe(in).version_line, "self-built"));
  CHECK(Has(Describe(in).version_line, "netplay-v1.2.0 (build "));
  in.release = "alpha-v0.3.0";
  CHECK_EQ(Describe(in).version_line, "alpha-v0.3.0 (build 0123456789abcdef)");
  in.release = "dev";
  CHECK(Has(Describe(in).version_line, "self-built"));
  // an unreadable build id
  in.release = "netplay-v1.2.3";
  in.build = 0;
  CHECK(Has(Describe(in).version_line, "build unreadable"));
  CHECK(!Has(Describe(in).version_line, "0000000000000000"));
}

static void TestEventLine() {
  In in = Open(State::kOffline, false);
  in.lobby.event = "Your game and the host's are not the same build.";
  in.lobby.refusal = "build";
  CHECK_EQ(Describe(in).event_line, "Your game and the host's are not the same build.");
  // the session process: the lobby set the flag; the flag alone still shows the text
  In r = Open(State::kOffline, false);
  r.in_session = true;
  r.lobby.session_refused = true;
  CHECK_EQ(Describe(r).event_line, "The other player's game did not start the session.");
  r.lobby.event = "The other player's game did not start the session.";
  CHECK_EQ(Describe(r).event_line, "The other player's game did not start the session.");
  // no event, no flag: nothing
  CHECK_EQ(Describe(Open(State::kOffline, false)).event_line, "");
}

static void TestLocks() {
  const Control all[] = {Control::kExtras,   Control::kVideoRestart, Control::kAudioRestart,
                         Control::kLanguage, Control::kGameChange,   Control::kUpdateRestart,
                         Control::kGpuUploads};
  for (const Control c : all) {
    CHECK(LockedInSession(c, true));
    CHECK(!LockedInSession(c, false));
    // the refusal reads the same answer as the disabled state
    for (const bool s : {false, true}) {
      std::string status = "unchanged";
      std::vector<std::string> log;
      const bool refused = Refuse(c, s, "tweak x", &status, [&](const std::string& l) { log.push_back(l); });
      CHECK(refused == LockedInSession(c, s));
      if (s) {
        CHECK_EQ(status, "Not during an online session");
        CHECK(log.size() == 1);
        if (log.size() == 1) CHECK_EQ(log[0], "[doa4][NET] menu: refused tweak x in session");
      } else {
        CHECK_EQ(status, "unchanged");  // nothing written when not refused
        CHECK(log.empty());
      }
    }
  }
  CHECK(Refuse(Control::kExtras, true, "a", nullptr, {}));  // null status and empty log are allowed
  CHECK_EQ(LockedLine(true),
           "[doa4][NET] menu: locked in session: extras=1 video_restart=1 audio_restart=1 language=1 game_change=1 "
           "gpu_uploads=1");
  CHECK_EQ(LockedLine(false), "");
}

// Fix round M2: one notion of "locked" - in a session, or the lobby is Starting / Restarting - and the input delay, the
// seven controls and the tab's session note all follow it.
static void TestSessionLocks() {
  const State all[] = {State::kOffline,    State::kHosting,    State::kConnecting, State::kConnected,
                       State::kStarting,   State::kRestarting, State::kInSession};
  int locked_states = 0;
  for (const State st : all) {
    for (const bool open : {false, true}) {
      for (const bool session : {false, true}) {
        In in = Open(st, true);
        in.lobby_open = open;
        in.in_session = session;
        const bool want = session || (open && (st == State::kStarting || st == State::kRestarting || st == State::kInSession));
        CHECK(SessionLocks(in) == want);
        // the input delay and the controls read the same answer
        CHECK(Describe(in).delay_enabled == !SessionLocks(in));
        for (const Control c : {Control::kExtras, Control::kVideoRestart, Control::kAudioRestart, Control::kLanguage,
                                Control::kGameChange, Control::kUpdateRestart, Control::kGpuUploads}) {
          CHECK(LockedInSession(c, SessionLocks(in)) == want);
        }
        // the language dropdown is locked exactly when the video "Restart now" is, in every row of this table
        CHECK(LockedInSession(Control::kLanguage, SessionLocks(in)) ==
              LockedInSession(Control::kVideoRestart, SessionLocks(in)));
        locked_states += want;
      }
    }
  }
  // 7 states x (lobby open or not) x (session flag): locked = flag, or open and Starting / Restarting / InSession
  CHECK(locked_states == 7 * 2 + 3);
  // the named cases
  CHECK(!SessionLocks(In{}));
  CHECK(!SessionLocks(Open(State::kConnected, true)));
  CHECK(SessionLocks(Open(State::kStarting, true)));
  CHECK(SessionLocks(Open(State::kRestarting, false)));
  In s;
  s.in_session = true;
  CHECK(SessionLocks(s));
  // a Starting lobby locks the seven controls
  CHECK(LockedInSession(Control::kExtras, SessionLocks(Open(State::kStarting, true))));
  CHECK(!LockedInSession(Control::kExtras, SessionLocks(Open(State::kHosting, true))));
}

// Fix round I2: the build id is wanted only when the tab draws or a lobby / session exists.
static void TestNeedsBuildId() {
  CHECK(!NeedsBuildId(false, false, false));
  CHECK(NeedsBuildId(true, false, false));
  CHECK(NeedsBuildId(false, true, false));
  CHECK(NeedsBuildId(false, false, true));
  CHECK(NeedsBuildId(true, true, true));
}

// Fix round M3: the session note.
static void TestSessionNote() {
  In in = Open(State::kInSession, true);
  in.in_session = true;
  CHECK_EQ(Describe(in).session_note, "Settings changed during a session are restored when it ends.");
  CHECK_EQ(Describe(Open(State::kConnected, true)).session_note, "");
  CHECK_EQ(Describe(In{}).session_note, "");
  CHECK_EQ(Describe(Open(State::kStarting, true)).session_note, "");
}

static void TestBanner() {
  CHECK_EQ(BannerText(false, Ending::kNone), "");
  CHECK_EQ(BannerText(true, Ending::kNone), "Waiting for the other player...");
  CHECK_EQ(BannerText(false, Ending::kDesync), "The games went out of sync. The session ended; both games restart.");
  CHECK_EQ(BannerText(false, Ending::kLost),
           "The other player stopped responding. The session ended; both games restart.");
  CHECK_EQ(BannerText(false, Ending::kPeerLeft), "The other player left the session.");  // review I2: by reason
  CHECK_EQ(BannerText(false, Ending::kPeerQuit), "The other player quit the session.");
  CHECK_EQ(BannerText(false, Ending::kPeerNotStarted), "The other player's game did not start the session.");
  // the reason -> ending map (wire::LeaveReason numbers: 0 left, 1 desync, 2 timeout, 3 internal; frame -1 = a Bye)
  CHECK(PeerLeftEnding(0, 4642, false) == Ending::kPeerQuit);       // the quit Leave (Shutdown, menu Leave)
  CHECK(PeerLeftEnding(0, -1, false) == Ending::kPeerLeft);         // a Bye
  CHECK(PeerLeftEnding(2, 100, false) == Ending::kPeerLeft);        // kTimeout
  CHECK(PeerLeftEnding(3, 100, false) == Ending::kPeerLeft);        // kInternal
  CHECK(PeerLeftEnding(7, 100, false) == Ending::kPeerLeft);        // anything else
  CHECK(PeerLeftEnding(3, 0, true) == Ending::kPeerNotStarted);     // the refused-session path
  CHECK(PeerLeftEnding(0, 5, true) == Ending::kPeerNotStarted);
  CHECK_EQ(BannerText(false, Ending::kFrame0Timeout), "The other player's game did not come back.");
  CHECK_EQ(BannerText(false, Ending::kLeft), "You left the session.");
  CHECK_EQ(BannerText(false, Ending::kInternal), "The session ended unexpectedly; both games restart.");
  // an ending wins over a hold that was still showing
  CHECK_EQ(BannerText(true, Ending::kLost), BannerText(false, Ending::kLost));
  CHECK(BannerText(true, Ending::kLeft) != "Waiting for the other player...");
  // lockstep port B3 (design section 6, final texts): this PC could not keep worker mode 4's order, or the other PC could not
  CHECK_EQ(BannerText(false, Ending::kWorkerOrder),
           "This PC could not keep the session's timing. The session ended; both games restart.");
  CHECK_EQ(BannerText(false, Ending::kPeerWorkerOrder),
           "The other player's PC could not keep the session's timing. The session ended; both games restart.");
  CHECK(BannerText(false, Ending::kWorkerOrder) != BannerText(false, Ending::kPeerWorkerOrder));
  CHECK_EQ(BannerText(true, Ending::kWorkerOrder), BannerText(false, Ending::kWorkerOrder));  // wins over a hold
  CHECK(PeerLeftEnding(4, -1, false) == Ending::kPeerWorkerOrder);   // wire::LeaveReason::kWorkerOrder, every frame
  CHECK(PeerLeftEnding(4, 0, false) == Ending::kPeerWorkerOrder);
  CHECK(PeerLeftEnding(4, 100, false) == Ending::kPeerWorkerOrder);
  CHECK(PeerLeftEnding(4, 0, true) == Ending::kPeerNotStarted);      // refused still wins
  CHECK(PeerLeftEnding(5, 100, false) == Ending::kPeerLeft);         // the next number is still "anything else"
}

// The reason of an internal end on THIS PC (the session was ended here, np::Abort: this PC cannot build the costume
// tables, or its port did not open) is shown in this PC's banner. Every other ending keeps its text whatever reason is
// handed in: the other PC's banner never has one. Each call is a statement of its own; each row names what it excludes.
static void TestBannerReason() {
  std::printf("-- TestBannerReason\n");
  const std::string reason = "colour costumes: this PC cannot build the 0.3.8 costume tables: a cause; check the game "
                             "files (chrthree.afs) and restart";
  // The internal end with a reason. Excludes: the reason dropped (the text without one).
  {
    const std::string got = BannerText(false, Ending::kInternal, "could not open UDP port 7200");
    CHECK_EQ(got, "The session ended: could not open UDP port 7200. Both games restart.");
  }
  {
    const std::string got = BannerText(false, Ending::kInternal, reason);
    CHECK_EQ(got, "The session ended: " + reason + ". Both games restart.");
  }
  // The internal end with an empty reason, and with none given, is the text it always was. Excludes: an empty
  // reason printed ("The session ended: . Both games restart.").
  {
    const std::string got = BannerText(false, Ending::kInternal, "");
    CHECK_EQ(got, "The session ended unexpectedly; both games restart.");
  }
  {
    const std::string got = BannerText(false, Ending::kInternal);
    CHECK_EQ(got, "The session ended unexpectedly; both games restart.");
  }
  // Other endings with a reason handed in keep their text. Excludes: the reason shown for every ending.
  {
    const std::string got = BannerText(false, Ending::kLost, reason);
    CHECK_EQ(got, "The other player stopped responding. The session ended; both games restart.");
  }
  {
    const std::string got = BannerText(false, Ending::kPeerLeft, reason);  // what the other PC shows
    CHECK_EQ(got, "The other player left the session.");
  }
  {
    const std::string got = BannerText(false, Ending::kDesync, reason);
    CHECK_EQ(got, "The games went out of sync. The session ended; both games restart.");
  }
  // No ending: a reason alone shows nothing, and a hold stays a hold. Excludes: the reason shown without an end.
  {
    const std::string none = BannerText(false, Ending::kNone, reason);
    const std::string hold = BannerText(true, Ending::kNone, reason);
    CHECK_EQ(none, "");
    CHECK_EQ(hold, "Waiting for the other player...");
  }
  // The ending wins over a hold with a reason as without one.
  {
    const std::string held = BannerText(true, Ending::kInternal, reason);
    CHECK_EQ(held, "The session ended: " + reason + ". Both games restart.");
  }
}

static void TestTabLogLine() {
  In in = Open(State::kConnected, true);
  in.lobby.can_start = true;
  CHECK_EQ(TabLogLine(in, Describe(in)), "[doa4][NET] tab: connected start=1 leave=0 join_host=1");
  in.lobby.can_start = false;
  CHECK_EQ(TabLogLine(in, Describe(in)), "[doa4][NET] tab: connected start=0 leave=0 join_host=1");
  In s = Open(State::kInSession, true);
  s.in_session = true;
  CHECK_EQ(TabLogLine(s, Describe(s)), "[doa4][NET] tab: in_session start=0 leave=1 join_host=1");
  In h = Open(State::kHosting, true);
  // router advice (Task 3): a host hosting has a Router line (Status::router defaults to kOff), so the line names the
  // outcome by its word (re-pinned: before Task 3 this row ended at join_host=1)
  CHECK_EQ(TabLogLine(h, Describe(h)), "[doa4][NET] tab: hosting start=0 leave=0 join_host=1 router=off");
  h.lobby.router = RouterOutcome::kBehindRouter;
  h.lobby.port = 7203;
  CHECK_EQ(TabLogLine(h, Describe(h)), "[doa4][NET] tab: hosting start=0 leave=0 join_host=1 router=behind_router");
  // with a Host/Join note, note= comes after router=
  In hn = h;
  hn.update_busy = true;
  CHECK_EQ(TabLogLine(hn, Describe(hn)),
           "[doa4][NET] tab: hosting start=0 leave=0 join_host=0 router=behind_router note=An update is downloading.");
  // a joiner's line has no router= (no Router line), whatever its lobby's router says
  In j = Open(State::kConnecting, false);
  j.lobby.router = RouterOutcome::kBehindRouter;
  CHECK_EQ(TabLogLine(j, Describe(j)), "[doa4][NET] tab: connecting start=0 leave=0 join_host=1");
  In jh = Open(State::kHosting, false);  // a lobby state the joiner never has, but is_host false: no Router line
  jh.lobby.router = RouterOutcome::kBehindRouter;
  CHECK(!Has(TabLogLine(jh, Describe(jh)), " router="));
  CHECK_EQ(TabLogLine(In{}, Describe(In{})), "[doa4][NET] tab: offline start=0 leave=0 join_host=1");
  // an in_session process whose lobby still says connecting reports the session (the process-level flag wins)
  In e = Open(State::kConnecting, false);
  e.in_session = true;
  CHECK_EQ(TabLogLine(e, Describe(e)), "[doa4][NET] tab: in_session start=0 leave=1 join_host=1");
  // Task 6: the Host/Join state and its reason are on the line, so a minimized run can be checked from the log
  In n;
  n.suits_restart_pending = true;
  CHECK_EQ(TabLogLine(n, Describe(n)),
           std::string("[doa4][NET] tab: offline start=0 leave=0 join_host=0 note=") + kSuitsRestartText);
  In u;
  u.update_busy = true;
  CHECK_EQ(TabLogLine(u, Describe(u)),
           "[doa4][NET] tab: offline start=0 leave=0 join_host=0 note=An update is downloading.");
}

// router advice (Task 3): router_line_only_host_hosting. The Router line (rules::RouterLine of Status::router and the
// lobby's port) is shown only to the host while hosting, outside a session; router_warn for the three outcomes that tell
// the host to change something (kBehindRouter, kOtherAddress, kNotOpened).
static void TestRouterLineOnlyHostHosting() {
  struct Row {
    RouterOutcome o;
    bool warn;
  };
  const Row rows[] = {{RouterOutcome::kBehindRouter, true}, {RouterOutcome::kNotOpened, true},
                      {RouterOutcome::kOtherAddress, true}, {RouterOutcome::kOpened, false},
                      {RouterOutcome::kWorking, false},     {RouterOutcome::kOff, false}};
  for (const Row& r : rows) {
    In in = Open(State::kHosting, true);
    in.lobby.router = r.o;
    in.lobby.port = 7203;
    in.lobby.router_method = RouterMethod::kPcp;  // PCP / NAT-PMP plan Task 4: the view passes the method and Q through
    in.lobby.router_outside_port = 7301;
    const View v = Describe(in);
    CHECK_EQ(v.router_line, doa4::np::rules::RouterLine(r.o, 7203, RouterMethod::kPcp, 7301));
    CHECK(!v.router_line.empty());
    CHECK(v.router_warn == r.warn);
  }
  // the line names the port the lobby reports, never an address
  In p = Open(State::kHosting, true);
  p.lobby.router = RouterOutcome::kNotOpened;
  p.lobby.port = 7210;
  CHECK_EQ(Describe(p).router_line, "Router: did not open UDP 7210");
  // PCP / NAT-PMP plan Task 4: the method and the outside port the lobby reports reach the line, exactly
  In q = Open(State::kHosting, true);
  q.lobby.router = RouterOutcome::kOpened;
  q.lobby.port = 7210;
  q.lobby.router_method = RouterMethod::kNatPmp;
  q.lobby.router_outside_port = 7301;
  CHECK_EQ(Describe(q).router_line, "Router: opened UDP 7210 as outside port 7301 (NAT-PMP)");
  q.lobby.router_outside_port = 0;
  CHECK_EQ(Describe(q).router_line, "Router: opened UDP 7210 (NAT-PMP)");
  q.lobby.router_method = RouterMethod::kUpnp;
  CHECK_EQ(Describe(q).router_line, "Router: opened UDP 7210 (UPnP)");
  q.lobby.router_method = RouterMethod::kPcp;
  q.lobby.router_outside_port = 7302;
  CHECK_EQ(Describe(q).router_line, "Router: opened UDP 7210 as outside port 7302 (PCP)");
  // nobody else sees it: a joiner connecting, a connected host, a session process whose lobby says hosting, and a lobby
  // that is not open (its Status says hosting)
  In a = Open(State::kConnecting, false);
  In b = Open(State::kConnected, true);
  In c = Open(State::kHosting, true);
  c.in_session = true;
  In d = Open(State::kHosting, true);
  d.lobby_open = false;
  for (In* x : {&a, &b, &c, &d}) {
    x->lobby.router = RouterOutcome::kBehindRouter;
    x->lobby.port = 7203;
    const View v = Describe(*x);
    CHECK_EQ(v.router_line, "");
    CHECK(!v.router_warn);
  }
}

// Auto delay pick (plan 2026-11-25 Task 1): the host, Connected outside a session with at least one ping sample, sees
// "For this ping (<PingText>), Auto picks N frame(s)." where N is Status::delay_auto_pick (never Status::delay, which
// holds the Manual value when Manual is selected, and never recomputed from the ping). Everyone else sees "".
static std::string Between(const std::string& s, const std::string& open, const std::string& close) {
  const size_t a = s.find(open);
  if (a == std::string::npos) return "<no '" + open + "'>";
  const size_t b = s.find(close, a + open.size());
  if (b == std::string::npos) return "<no '" + close + "'>";
  return s.substr(a + open.size(), b - a - open.size());
}

static In PickHost(float ping_ms, int pick) {
  In in = Open(State::kConnected, true);
  in.lobby.ping_samples = 1;
  in.lobby.ping_ms = ping_ms;
  in.lobby.delay_auto_pick = pick;
  in.lobby.delay = 5;  // what Start would use differs from the pick: the line must not read it
  in.lobby.delay_auto = true;
  return in;
}

static void TestDelayPickLine() {
  // Auto, delay 5 beside pick 3: the line reads the pick (NOT "5 frames")
  In a = PickHost(42.4f, 3);
  CHECK_EQ(Describe(a).delay_pick_line, "For this ping (42 ms), Auto picks 3 frames.");
  // pick 7 at 42 ms: no recomputation from the ping (DelayFromRtt(42) is 3, NOT 7)
  CHECK_EQ(Describe(PickHost(42.4f, 7)).delay_pick_line, "For this ping (42 ms), Auto picks 7 frames.");
  // singular
  CHECK_EQ(Describe(PickHost(42.4f, 1)).delay_pick_line, "For this ping (42 ms), Auto picks 1 frame.");
  // Manual 6 selected: the host still sees Auto's pick (NOT 6)
  In m = PickHost(42.4f, 3);
  m.lobby.delay_auto = false;
  m.lobby.delay = 6;
  CHECK_EQ(Describe(m).delay_pick_line, "For this ping (42 ms), Auto picks 3 frames.");
  // the ping on the line is the status line's ping (both PingText): 42.4 -> 42 and 42.5 -> 43 on both lines
  for (const float ping : {42.4f, 42.5f}) {
    const View v = Describe(PickHost(ping, 3));
    const std::string want = ping < 42.45f ? "42 ms" : "43 ms";
    CHECK(Has(v.delay_pick_line, want) && Has(v.status_line, want));
    CHECK_EQ(Between(v.delay_pick_line, "For this ping (", ")"), Between(v.status_line, "(ping ", ")"));
    CHECK_EQ(Between(v.delay_pick_line, "For this ping (", ")"), want);
  }
  // before the first Pong: DelayFromRtt(-1) gives 8, and no line is shown
  In none = PickHost(0.0f, 8);
  none.lobby.ping_samples = 0;
  CHECK_EQ(Describe(none).delay_pick_line, "");
  // the joiner, Connected with samples
  In j = PickHost(42.4f, 3);
  j.lobby.is_host = false;
  j.lobby.ping_samples = 5;
  CHECK_EQ(Describe(j).delay_pick_line, "");
  // the host in every other lobby state, with samples
  for (const State s : {State::kHosting, State::kConnecting, State::kStarting, State::kRestarting, State::kInSession,
                        State::kOffline}) {
    In o = PickHost(42.4f, 3);
    o.lobby.state = s;
    o.lobby.ping_samples = 5;
    CHECK_EQ(Describe(o).delay_pick_line, "");
  }
  // the host in a session process whose lobby says connected, and a lobby that is not open
  In sess = PickHost(42.4f, 3);
  sess.in_session = true;
  CHECK_EQ(Describe(sess).delay_pick_line, "");
  In closed = PickHost(42.4f, 3);
  closed.lobby_open = false;
  CHECK_EQ(Describe(closed).delay_pick_line, "");
  // the positive row again after the negative rows (the same In shape, so a negative row's pass is not a blank view)
  CHECK(!Describe(a).delay_pick_line.empty());
}

// Plan 1b Task 4: Check for Updates is enabled only when the lobby is Offline (or was never opened) and no session runs
// (spec 3.1 "disabled while online"); the note beside the disabled button is the updater's kOnlineText.
// The Restart button beside Check for Updates: only once a check has swapped a release in, and never while the game is
// in a session or about to start one (the swap is refused then, so only a bug could reach this).
static void TestRestartButton() {
  CHECK(!Describe(In{}).show_restart);
  In swapped;
  swapped.restart_pending = true;
  CHECK(Describe(swapped).show_restart);
  In busy;
  busy.update_busy = true;  // a check still downloading has swapped nothing yet
  CHECK(!Describe(busy).show_restart);
  CHECK(Describe(busy).join_host_note == "An update is downloading.");
  // A lobby that went back Offline does not hide it; one starting a session does.
  In offline = Open(State::kOffline, false);
  offline.restart_pending = true;
  CHECK(Describe(offline).show_restart);
  In starting = Open(State::kStarting, true);
  starting.restart_pending = true;
  CHECK(SessionLocks(starting));
  CHECK(!Describe(starting).show_restart);
  In session;
  session.in_session = true;
  session.restart_pending = true;
  CHECK(!Describe(session).show_restart);
}

static void TestUpdateButton() {
  TestRestartButton();
  const View none = Describe(In{});  // no lobby yet
  CHECK(none.update_enabled);
  CHECK_EQ(none.update_note, "");
  const View off = Describe(Open(State::kOffline, false));  // a lobby that is Offline again (after Disconnect)
  CHECK(off.update_enabled);
  CHECK_EQ(off.update_note, "");
  int disabled = 0;
  for (State s : {State::kHosting, State::kConnecting, State::kConnected, State::kStarting, State::kRestarting,
                  State::kInSession}) {
    for (bool host : {false, true}) {
      const View v = Describe(Open(s, host));
      CHECK(!v.update_enabled);
      CHECK_EQ(v.update_note, "Disconnect from online play first.");
      disabled += v.update_enabled ? 0 : 1;
    }
  }
  CHECK(disabled == 12);
  // a session process: disabled whatever its lobby says (no lobby, an Offline one, one still connecting)
  In a;
  a.in_session = true;
  CHECK(!Describe(a).update_enabled);
  In b = Open(State::kOffline, false);
  b.in_session = true;
  CHECK(!Describe(b).update_enabled);
  CHECK_EQ(Describe(b).update_note, "Disconnect from online play first.");
  In c = Open(State::kConnecting, true);
  c.in_session = true;
  CHECK(!Describe(c).update_enabled);
}

// RecompLauncher (issue #27 Task 2): a game the launcher started shows the launcher line in the button's place and no
// start-up notice toggle; the button is never enabled. Without the launcher, every output is today's (both drawn).
static void TestLauncherLine() {
  int launcher_cases = 0;
  for (bool session : {false, true}) {
    for (State s : {State::kOffline, State::kHosting, State::kConnected, State::kInSession}) {
      for (bool busy : {false, true}) {
        In in = Open(s, false);
        in.in_session = session;
        in.update_busy = busy;
        In plain = in;
        in.launcher = true;
        const View v = Describe(in), p = Describe(plain);
        CHECK(!v.show_update_button);
        CHECK(!v.show_notice_toggle);
        CHECK(!v.update_enabled);
        CHECK_EQ(v.update_line, "Updates come through RecompLauncher.");
        CHECK_EQ(v.update_note, "");  // the note speaks of the button, which is not drawn
        CHECK(v.release_notes_enabled == p.release_notes_enabled);  // "Read release notes" stays as it is
        CHECK(v.join_host_enabled == p.join_host_enabled && v.join_host_note == p.join_host_note);
        CHECK(p.show_update_button);
        CHECK(p.show_notice_toggle);
        CHECK_EQ(p.update_line, "");
        ++launcher_cases;
      }
    }
  }
  CHECK(launcher_cases == 16);
  const View none = Describe(In{});  // the default In: no launcher
  CHECK(none.show_update_button && none.show_notice_toggle && none.update_enabled && none.update_line.empty());
}

// Review fix round I-1: while a check downloads, and after it swapped files in this process, Host and Join are disabled
// with the reason beside them; a download also disables the button itself (one check at a time).
static void TestUpdateLocksJoinHost() {
  const View none = Describe(In{});
  CHECK(none.join_host_enabled);
  CHECK_EQ(none.join_host_note, "");
  In busy;
  busy.update_busy = true;
  const View b = Describe(busy);
  CHECK(!b.join_host_enabled);
  CHECK_EQ(b.join_host_note, "An update is downloading.");
  CHECK(!b.update_enabled);
  CHECK(b.show_join && b.show_host);  // still shown, disabled
  In pending;
  pending.restart_pending = true;
  const View p = Describe(pending);
  CHECK(!p.join_host_enabled);
  CHECK_EQ(p.join_host_note, "Restart the game to finish the update.");
  CHECK(p.update_enabled);  // pressing again only says to restart
  In both = busy;
  both.restart_pending = true;
  CHECK(!Describe(both).join_host_enabled);
  CHECK_EQ(Describe(both).join_host_note, "Restart the game to finish the update.");
  // an Offline lobby (after Disconnect) is gated the same way
  In off = Open(State::kOffline, false);
  off.update_busy = true;
  CHECK(!Describe(off).join_host_enabled);
}

// Review fix round G-R: a joiner that is still connecting shows its own code, so that the host can use "Reach out"
// (strict routers); only when the lobby has one, and never in a session process.
static void TestJoinerCodeWhileConnecting() {
  In in = Open(State::kConnecting, false);
  in.lobby.my_code = "AbCdEfG";
  in.lobby.code_note = "Public address found";
  const View v = Describe(in);
  CHECK(v.show_code);
  CHECK_EQ(v.code_note, "Taking long? Send this code to the host; they type it under Strict router? and press Reach out.");
  In none = Open(State::kConnecting, false);  // no STUN answer and no LAN address: nothing to show
  CHECK(!Describe(none).show_code);
  In session = in;  // a session process reconnecting is not a joiner looking for a host
  session.in_session = true;
  CHECK(!Describe(session).show_code);
  // the host's code and note while hosting are as before
  In host = Open(State::kHosting, true);
  host.lobby.my_code = "AbCdEfG";
  host.lobby.code_note = "Public address found";
  CHECK(Describe(host).show_code);
  CHECK_EQ(Describe(host).code_note, "Public address found");
}

// ---- Task 6: the Esc menu's swimsuit import -----------------------------------------------------------------------------
// The note order is the updater's restart text, the swimsuits' restart text, the updater's busy text, the swimsuits' busy text.
static void TestSuitsBusyDisablesJoinHost() {
  In in;
  in.suits_import_busy = true;
  const View v = Describe(in);
  CHECK(!v.join_host_enabled);
  CHECK_EQ(v.join_host_note, "The swimsuits are being imported.");
  CHECK(v.show_join && v.show_host);  // still shown, disabled
  CHECK(!v.show_restart);             // the update's Restart button is not the swimsuits'
  // an Offline lobby that was opened is gated the same way
  In off = Open(State::kOffline, false);
  off.suits_import_busy = true;
  CHECK(!Describe(off).join_host_enabled);
  // an update download wins the note (kBusyText before kSuitsBusyText); the control is off either way
  In both = in;
  both.update_busy = true;
  CHECK(!Describe(both).join_host_enabled);
  CHECK_EQ(Describe(both).join_host_note, "An update is downloading.");
}

static void TestSuitsRestartDisablesJoinHost() {
  In in;
  in.suits_restart_pending = true;
  const View v = Describe(in);
  CHECK(!v.join_host_enabled);
  CHECK_EQ(v.join_host_note, "Restart the game to use the new swimsuits online.");
  // the latch outlasts the import: busy is off, Host and Join stay disabled
  CHECK(!in.suits_import_busy);
  CHECK(v.suits_import_enabled);  // importing again stays possible (the Flow decides about a second run)
  // the swimsuits' restart text wins over both busy texts
  In all = in;
  all.update_busy = true;
  all.suits_import_busy = true;
  CHECK(!Describe(all).join_host_enabled);
  CHECK_EQ(Describe(all).join_host_note, "Restart the game to use the new swimsuits online.");
}

static void TestUpdaterRestartTextWins() {
  In in;
  in.restart_pending = true;
  in.suits_restart_pending = true;
  in.suits_import_busy = true;
  in.update_busy = true;
  const View v = Describe(in);
  CHECK(!v.join_host_enabled);
  CHECK_EQ(v.join_host_note, "Restart the game to finish the update.");
  In r;
  r.restart_pending = true;
  r.suits_import_busy = true;
  CHECK_EQ(Describe(r).join_host_note, "Restart the game to finish the update.");
  // the swimsuits' restart text is earlier than the update's busy text
  In sr_ub;
  sr_ub.suits_restart_pending = true;
  sr_ub.update_busy = true;
  CHECK_EQ(Describe(sr_ub).join_host_note, "Restart the game to use the new swimsuits online.");
  // the update's busy text is earlier than the swimsuits' busy text
  In ub_sb;
  ub_sb.update_busy = true;
  ub_sb.suits_import_busy = true;
  CHECK_EQ(Describe(ub_sb).join_host_note, "An update is downloading.");
}

static void TestSuitsImportEnabledOnlyOffline() {
  CHECK(Describe(In{}).suits_import_enabled);  // no lobby yet
  CHECK(Describe(Open(State::kOffline, false)).suits_import_enabled);
  CHECK(Describe(Open(State::kOffline, true)).suits_import_enabled);
  int disabled = 0;
  for (State s : {State::kHosting, State::kConnecting, State::kConnected, State::kStarting, State::kRestarting,
                  State::kInSession}) {
    for (bool host : {false, true}) {
      CHECK(!Describe(Open(s, host)).suits_import_enabled);
      ++disabled;
    }
  }
  CHECK(disabled == 12);
  // a session process: disabled whatever its lobby says
  In a;
  a.in_session = true;
  CHECK(!Describe(a).suits_import_enabled);
  In b = Open(State::kOffline, false);
  b.in_session = true;
  CHECK(!Describe(b).suits_import_enabled);
  In c = Open(State::kStarting, true);
  c.in_session = true;
  CHECK(!Describe(c).suits_import_enabled);
  // unlike update_enabled, neither an update flag nor the import's own flags disable it (the menu adds !busy() itself)
  In ub = Open(State::kOffline, false);
  ub.update_busy = true;
  ub.restart_pending = true;
  ub.suits_import_busy = true;
  ub.suits_restart_pending = true;
  CHECK(Describe(ub).suits_import_enabled);
  // with no update flag set it follows update_enabled in every lobby state
  for (State s : {State::kOffline, State::kHosting, State::kConnecting, State::kConnected, State::kStarting,
                  State::kRestarting, State::kInSession}) {
    const In in = Open(s, false);
    CHECK(Describe(in).suits_import_enabled == Describe(in).update_enabled);
  }
}

// ---- DOA2U one-pick import (plan Task 5b; plan-check S6, S9, N11) ------------------------------------------------------
// Literal texts from constraints.md "Exact player texts" (not read back from the code).
static const char* const kD2uBusy = "Wait for the DOA2U import to finish first.";
static const char* const kD2uUnsupported = "The DOA2U import runs on Windows only for now.";

// S6, and the locked route "the relaunch into a session" (restart_into_session, reached only through Host and Join): busy
// (kQueued or kRunning) turns Join and Host off with kBusyText, placed after kSuitsBusyText; the restart and update notes win.
static void TestDoa2uBusyDisablesJoinHost() {
  In in;
  in.doa2u_import_busy = true;
  const View v = Describe(in);
  CHECK(!v.join_host_enabled);
  CHECK_EQ(v.join_host_note, kD2uBusy);
  CHECK(v.show_join && v.show_host);  // still shown, disabled
  CHECK(!v.show_restart);
  CHECK(v.update_enabled);         // Check for Updates swaps files but relaunches nothing; its Restart is locked instead
  CHECK(v.suits_import_enabled);   // the X2 button follows its own rule
  CHECK_EQ(TabLogLine(in, Describe(in)), std::string("[doa4][NET] tab: offline start=0 leave=0 join_host=0 note=") + kD2uBusy);
  // an opened lobby that is Offline again, and every lobby state, is gated the same way
  for (State s : {State::kOffline, State::kHosting, State::kConnecting, State::kConnected}) {
    for (bool host : {false, true}) {
      In o = Open(s, host);
      o.doa2u_import_busy = true;
      CHECK(!Describe(o).join_host_enabled);
      CHECK_EQ(Describe(o).join_host_note, kD2uBusy);
    }
  }
  // the note order: kRestartText, kSuitsRestartText, kBusyText, kSuitsBusyText, then DOA2U's kBusyText
  In sb = in;
  sb.suits_import_busy = true;
  CHECK_EQ(Describe(sb).join_host_note, "The swimsuits are being imported.");
  In ub = in;
  ub.update_busy = true;
  CHECK_EQ(Describe(ub).join_host_note, "An update is downloading.");
  In sr = in;
  sr.suits_restart_pending = true;
  CHECK_EQ(Describe(sr).join_host_note, "Restart the game to use the new swimsuits online.");
  In rp = in;
  rp.restart_pending = true;
  CHECK_EQ(Describe(rp).join_host_note, "Restart the game to finish the update.");
  for (const View& w : {Describe(sb), Describe(ub), Describe(sr), Describe(rp)}) CHECK(!w.join_host_enabled);
  // not busy: the field changes nothing (the control and the note as without it)
  In idle;
  idle.doa2u_import_busy = false;
  CHECK(Describe(idle).join_host_enabled);
  CHECK_EQ(Describe(idle).join_host_note, "");
}

// S9, the locked route MenuDialog::Restart (doa4_menu.cpp; the "Restart now" buttons, the update's Restart, the test action):
// refused while busy, with kBusyText and one log line; not refused otherwise, and then nothing is written.
static void TestDoa2uRelaunchLockMenuRestart() {
  std::string status = "unchanged";
  std::vector<std::string> log;
  auto sink = [&](const std::string& l) { log.push_back(l); };
  CHECK(RefuseRelaunch(true, "restart", &status, sink));
  CHECK_EQ(status, kD2uBusy);
  CHECK(log.size() == 1);
  if (log.size() == 1) CHECK_EQ(log[0], "[doa4][DOA2U-IMPORT] refused restart: the import is busy");
  status = "unchanged";
  log.clear();
  CHECK(!RefuseRelaunch(false, "restart", &status, sink));
  CHECK_EQ(status, "unchanged");
  CHECK(log.empty());
  CHECK(RefuseRelaunch(true, "restart", nullptr, {}));  // null status and empty log are allowed
  CHECK(!RefuseRelaunch(false, "restart", nullptr, {}));
}

// N11: the Esc menu's DOA2U enable rule. One row per rule, then the order where two hold.
static void TestDoa2uExtrasGate() {
  Doa2uImportGate ok;
  ok.flow = true;
  ok.windows = true;
  ok.lobby = true;
  CHECK_EQ(Doa2uImportDisabledWhy(ok), "");
  // 5b fix 1 (M6): only in a lobby process; the default fails closed; a session's own text comes first
  Doa2uImportGate match = ok;
  match.lobby = false;
  CHECK_EQ(Doa2uImportDisabledWhy(match), "Not in a record or replay run");
  CHECK_EQ(Doa2uImportDisabledWhy(Doa2uImportGate{}), "no import in this build");
  Doa2uImportGate dflt;
  dflt.flow = true;
  CHECK_EQ(Doa2uImportDisabledWhy(dflt), "Not in a record or replay run");
  Doa2uImportGate in_session = match;
  in_session.session_locked = true;
  CHECK_EQ(Doa2uImportDisabledWhy(in_session), "Not during an online session");
  const In offline;  // no lobby: online play off
  Doa2uImportGate with_online = ok;
  with_online.online = &offline;
  CHECK_EQ(Doa2uImportDisabledWhy(with_online), "");
  Doa2uImportGate none = ok;
  none.flow = false;
  CHECK_EQ(Doa2uImportDisabledWhy(none), "no import in this build");
  Doa2uImportGate linux_ = ok;
  linux_.windows = false;
  CHECK_EQ(Doa2uImportDisabledWhy(linux_), kD2uUnsupported);
  Doa2uImportGate busy = ok;
  busy.busy = true;
  CHECK_EQ(Doa2uImportDisabledWhy(busy), kD2uBusy);
  Doa2uImportGate vanilla = ok;
  vanilla.vanilla = true;
  CHECK_EQ(Doa2uImportDisabledWhy(vanilla), "off: vanilla mode");
  Doa2uImportGate session = ok;
  session.session_locked = true;
  CHECK_EQ(Doa2uImportDisabledWhy(session), "Not during an online session");
  int online_off = 0;
  for (State s : {State::kHosting, State::kConnecting, State::kConnected, State::kStarting, State::kRestarting,
                  State::kInSession}) {
    for (bool host : {false, true}) {
      const In in = Open(s, host);
      Doa2uImportGate g = ok;
      g.online = &in;
      CHECK_EQ(Doa2uImportDisabledWhy(g), "online play is on: disconnect first");
      ++online_off;
    }
  }
  CHECK(online_off == 12);
  const In reopened = Open(State::kOffline, true);  // a lobby that is Offline again
  Doa2uImportGate r = ok;
  r.online = &reopened;
  CHECK_EQ(Doa2uImportDisabledWhy(r), "");
  // the order: no flow, not Windows, busy, vanilla, session, online
  Doa2uImportGate a = ok;
  a.flow = false;
  a.windows = false;
  CHECK_EQ(Doa2uImportDisabledWhy(a), "no import in this build");
  Doa2uImportGate b = linux_;
  b.busy = true;
  b.vanilla = true;
  CHECK_EQ(Doa2uImportDisabledWhy(b), kD2uUnsupported);
  Doa2uImportGate c = busy;
  c.vanilla = true;
  CHECK_EQ(Doa2uImportDisabledWhy(c), kD2uBusy);
  Doa2uImportGate d = vanilla;
  d.session_locked = true;
  CHECK_EQ(Doa2uImportDisabledWhy(d), "off: vanilla mode");
  const In hosting = Open(State::kHosting, true);
  Doa2uImportGate e = session;
  e.online = &hosting;
  CHECK_EQ(Doa2uImportDisabledWhy(e), "Not during an online session");
}

// The new flags false give today's View for every existing case, enumerated by data against the pre-Task-6 rules
// (restated here as the reference, not read back from Describe).
static void TestDefaultsUnchanged() {
  const State states[] = {State::kOffline,  State::kHosting,    State::kConnecting, State::kConnected,
                          State::kStarting, State::kRestarting, State::kInSession};
  int cases = 0;
  for (const bool lobby_open : {false, true}) {
    for (const State s : states) {
      for (const bool host : {false, true}) {
        for (const bool in_session : {false, true}) {
          for (const bool update_busy : {false, true}) {
            for (const bool restart_pending : {false, true}) {
              In in = Open(s, host);
              in.lobby_open = lobby_open;
              in.in_session = in_session;
              in.update_busy = update_busy;
              in.restart_pending = restart_pending;
              in.suits_import_busy = false;
              in.suits_restart_pending = false;
              in.doa2u_import_busy = false;
              const View v = Describe(in);
              const State eff = !lobby_open && !in_session ? State::kOffline : s;
              const bool open = eff != State::kOffline || in_session;
              const bool locks =
                  in_session || (lobby_open && (s == State::kStarting || s == State::kRestarting || s == State::kInSession));
              CHECK(v.update_enabled == (!open && !update_busy));
              CHECK(v.join_host_enabled == (!update_busy && !restart_pending));
              CHECK_EQ(v.join_host_note, restart_pending ? "Restart the game to finish the update."
                                         : update_busy   ? "An update is downloading."
                                                         : "");
              CHECK(v.show_restart == (restart_pending && !locks));
              CHECK(v.delay_enabled == !locks);
              CHECK_EQ(v.update_note, open ? "Disconnect from online play first." : "");
              CHECK(v.release_notes_enabled == !open);  // the release notes button: offline only (covers lobby_open
                                                         // false with a non-Offline lobby state, which Open() never builds)
              ++cases;
            }
          }
        }
      }
    }
  }
  CHECK(cases == 2 * 7 * 2 * 2 * 2 * 2);
}

// "Read release notes" (menu-width and release-notes design): disabled during an online session, as Check for Updates is,
// so a match never loses focus to a browser; enabled whenever the lobby is Offline (or was never opened) and no session
// runs. Unlike Check for Updates, a running check does not disable it (the flag is not a copy of update_enabled).
static void TestReleaseNotesButton() {
  CHECK(Describe(In{}).release_notes_enabled);                          // no lobby yet
  CHECK(Describe(Open(State::kOffline, false)).release_notes_enabled);  // a lobby that is Offline again
  int disabled = 0;
  for (State s : {State::kHosting, State::kConnecting, State::kConnected, State::kStarting, State::kRestarting,
                  State::kInSession}) {
    for (bool host : {false, true}) {
      const View v = Describe(Open(s, host));
      CHECK(!v.release_notes_enabled);
      disabled += v.release_notes_enabled ? 0 : 1;
    }
  }
  CHECK(disabled == 12);
  In a;  // a session process with no lobby
  a.in_session = true;
  CHECK(!Describe(a).release_notes_enabled);
  In u;  // a check is downloading: Check for Updates is disabled, the release notes are not
  u.update_busy = true;
  const View vu = Describe(u);
  CHECK(vu.release_notes_enabled);
  CHECK(!vu.update_enabled);
}

// The notes Draw shows unwrapped, each on its own line: the rows the menu's width must fit. event_line wraps within the
// menu's width and is left out (the design's failure: the wrapped event sentence counted toward the width and pushed the
// menu past the game window's right edge).
static void TestUnwrappedNotes() {
  View v;
  v.status_line = "status";
  v.suits_line = "suits";
  v.event_line = "event";
  v.router_line = "router";
  v.delay_pick_line = "delay pick";
  v.code_note = "code note";
  v.hint = "hint";
  v.version_line = "version";
  v.diagnostics_line = "diagnostics";
  v.display_note = "display note";
  v.session_note = "session note";
  v.update_note = "update note";
  v.join_host_note = "join host note";
  v.rpo_line = "rpo line";  // release Task 3 fix round 1 (T3-R3): drawn wrapped, never measured
  const std::vector<const std::string*> got = UnwrappedNotes(v);
  const std::vector<const std::string*> want = {&v.diagnostics_line, &v.display_note,   &v.session_note,
                                                &v.code_note,        &v.join_host_note, &v.delay_pick_line};
  CHECK(got == want);  // the addresses, in this order
  // the wrapped texts are never measured (R1.2: named one by one so the output says which one came back)
  for (const std::string* wrapped : {&v.event_line, &v.status_line, &v.router_line, &v.suits_line, &v.hint,
                                     &v.version_line, &v.rpo_line}) {
    bool found = false;
    for (const std::string* t : got) found = found || t == wrapped;
    if (found) std::printf("   wrapped text measured: [%s]\n", wrapped->c_str());
    CHECK(!found);
  }
}

// Release plan Task 3 fix round 1 (ruling T3-R3, RetailRoomNoteWraps): inside a DOA ONLINE room the note
// (kRetailRoomText) is drawn wrapped and left out of the measured notes, so the menu is as wide in a room as outside one;
// the other five stay measured, in their order. Control: outside a room the updater's note is measured as before.
static void TestRetailRoomNoteWraps() {
  const auto measured = [](const std::vector<const std::string*>& got, const std::string* t) {
    for (const std::string* g : got)
      if (g == t) return true;
    return false;
  };
  In room;
  room.retail_room = true;
  room.update_busy = true;  // a note that is measured outside a room
  const View v = Describe(room);
  CHECK_EQ(v.join_host_note, kRetailRoomText);
  CHECK(v.join_host_note_wraps);
  const std::vector<const std::string*> got = UnwrappedNotes(v);
  CHECK(!measured(got, &v.join_host_note));
  const std::vector<const std::string*> rest = {&v.diagnostics_line, &v.display_note, &v.session_note, &v.code_note,
                                                &v.delay_pick_line};
  CHECK(got == rest);
  In out;
  out.update_busy = true;
  const View vu = Describe(out);
  CHECK_EQ(vu.join_host_note, "An update is downloading.");
  CHECK(!vu.join_host_note_wraps);
  CHECK(measured(UnwrappedNotes(vu), &vu.join_host_note));
}

// The release notes page: only an owner/name repo with [A-Za-z0-9._-] on both sides of its one '/' becomes a URL; anything
// else gives "" (the button is then disabled), so nothing but a fixed https://github.com/<repo>/releases reaches the OS.
static void TestReleasesPageUrl() {
  CHECK_EQ(ReleasesPageUrl("dwreckgg/doa4-online"), "https://github.com/dwreckgg/doa4-online/releases");
  CHECK_EQ(ReleasesPageUrl("a.b/c_d-1"), "https://github.com/a.b/c_d-1/releases");
  // every edge of the accepted ranges (A, Z, a, z, 0, 9) and . _ -, upper case included (fix round 1)
  CHECK_EQ(ReleasesPageUrl("AZaz09/Zz9.0_-"), "https://github.com/AZaz09/Zz9.0_-/releases");
  for (const char* bad : {"", "dwreckgg", "/doa4", "dwreckgg/", "a/b/c", "a b/c", "a/b&calc", "a/b\"c", "https://x/y"}) {
    CHECK_EQ(ReleasesPageUrl(bad), "");
  }
}

static void TestRepoPageUrl() {
  CHECK_EQ(RepoPageUrl("dwreckgg/doa4-online"), "https://github.com/dwreckgg/doa4-online");
  CHECK_EQ(RepoPageUrl("owner.1/repo_2-x"), "https://github.com/owner.1/repo_2-x");
  for (const char* bad : {"", "noslash", "/repo", "owner/", "a/b/c", "a/b?x=1", "a/b&calc", "a/b c"}) {
    CHECK_EQ(RepoPageUrl(bad), "");
  }
}

static void TestDiscordInviteUrl() {
  CHECK_EQ(DiscordInviteUrl(kDiscordInviteCode), "https://discord.gg/3VtKVreXww");
  CHECK_EQ(DiscordInviteUrl("AZaz09-Zz9"), "https://discord.gg/AZaz09-Zz9");
  for (const char* bad : {"", "abc/def", "abc?x=1", "abc&calc", "abc def", "abc\"def", "abc.def", "abc_def",
                          "https://discord.gg/3VtKVreXww"}) {
    CHECK_EQ(DiscordInviteUrl(bad), "");
  }
}

static void TestInlineInstalledVersion() {
  CHECK_EQ(InlineInstalledVersion(""), "");
  CHECK_EQ(InlineInstalledVersion("alpha-v0.4.49"), "Installed: 0.4.49");
  CHECK_EQ(InlineInstalledVersion("v0.4.49"), "Installed: 0.4.49");
  CHECK_EQ(InlineInstalledVersion("V1.2.3"), "Installed: 1.2.3");
  CHECK_EQ(InlineInstalledVersion("0.4.49"), "Installed: 0.4.49");
  CHECK_EQ(InlineInstalledVersion("dev"), "Installed: dev");
  CHECK_EQ(InlineInstalledVersion("alpha-v"), "");
  CHECK_EQ(InlineInstalledVersion("v"), "");
}

// A code that arrives by the Paste buttons or Ctrl+V loses its whitespace (the user, 2026-11-11): spaces, tabs, line
// breaks, other control characters, no-break space U+00A0, zero-width space U+200B, BOM U+FEFF; nothing else.
static void TestCodeSpaces() {
  for (uint32_t c : {0x20u, 0x09u, 0x0Au, 0x0Du, 0x0Bu, 0x0Cu, 0x00A0u, 0x200Bu, 0xFEFFu, 0x01u, 0x7Fu}) CHECK(IsCodeSpace(c));
  for (uint32_t c : {uint32_t('A'), uint32_t('z'), uint32_t('7'), uint32_t('.'), uint32_t(':'), uint32_t('-'), 0x00E9u, 0x3042u})
    CHECK(!IsCodeSpace(c));
  CHECK_EQ(StripCodeSpaces(" ABC DEF\t7\r\n"), "ABCDEF7");
  CHECK_EQ(StripCodeSpaces("\xC2\xA0" "AB\xE2\x80\x8B" "CD\xEF\xBB\xBF"), "ABCD");   // no-break, zero-width, BOM
  CHECK_EQ(StripCodeSpaces("1.2.3.4 : 7201"), "1.2.3.4:7201");
  CHECK_EQ(StripCodeSpaces("caf\xC3\xA9"), "caf\xC3\xA9");                        // other UTF-8 kept whole
  CHECK_EQ(StripCodeSpaces(""), "");
  CHECK_EQ(PastedCode(" AB CD ", 64), "ABCD");
  CHECK_EQ(PastedCode("ABCDEFGH", 5), "ABCD");                                    // 4 bytes + the terminating 0
  CHECK_EQ(PastedCode("AB\xC3\xA9", 4), "AB");                                    // never cut inside a character
  CHECK_EQ(PastedCode("ABC", 0), "");
  CHECK_EQ(PastedCode("  AB", 3), "AB");                                          // stripped before the cut (not "")
}

// The Quit Game confirm's extra lines (quit-confirm plan, HK100-HK103): the online line when the session is locked,
// then the DOA2U import line, then the DOAX2 swimsuit import line, each only when its input holds. All 8 combinations,
// each with its expected lines written out (not computed), so a swapped order, a dropped line or a crossed input shows.
static void TestQuitConfirmLines() {
  std::printf("-- TestQuitConfirmLines\n");
  CHECK_EQ(std::string(kQuitSessionLine), "You will leave the online session.");  // the Task 4 text, unchanged
  CHECK_EQ(std::string(kQuitDoa2uImportLine),
           "The DOA2U costume import will stop; it is offered again at the next start.");
  CHECK_EQ(std::string(kQuitSuitsImportLine),
           "The DOAX2 swimsuit import will stop; it is offered again at the next start.");
  const std::string s = "You will leave the online session.";
  const std::string d = "The DOA2U costume import will stop; it is offered again at the next start.";
  const std::string x = "The DOAX2 swimsuit import will stop; it is offered again at the next start.";
  struct Row {
    bool session_locked, doa2u_busy, suits_busy;
    std::vector<std::string> want;
  };
  const Row rows[] = {
      {false, false, false, {}},
      {true, false, false, {s}},
      {false, true, false, {d}},
      {false, false, true, {x}},
      {true, true, false, {s, d}},
      {true, false, true, {s, x}},
      {false, true, true, {d, x}},
      {true, true, true, {s, d, x}},
  };
  for (const Row& r : rows) {
    const std::vector<const char*> got = QuitConfirmLines(r.session_locked, r.doa2u_busy, r.suits_busy);
    std::printf("   case session=%d doa2u=%d suits=%d: %zu line(s)\n", r.session_locked, r.doa2u_busy, r.suits_busy,
                got.size());
    CHECK_EQ(std::to_string(got.size()), std::to_string(r.want.size()));
    for (size_t i = 0; i < r.want.size(); ++i) {
      CHECK_EQ(i < got.size() && got[i] ? std::string(got[i]) : std::string("<missing>"), r.want[i]);
    }
  }
}

// Real online Task 12 (R87 M4, carried to Task 17), changed by release plan Task 3 (DV3, RpoLineKeepsLobbyControls): a
// non-empty rpo_line is View::rpo_line, its own line; the status line stays the lobby's, and Join, Host, the code, Reach
// out, Start and Disconnect show (and Start and Join/Host are enabled) as they are without the line. Each fixture is
// first shown to set the flags it covers without the line, so every kept flag is seen true with the line.
static void TestRpoLineKeepsLobbyControls() {
  const std::string line = "DOA ONLINE: signed in as KASUMI";  // a fixture passed through (TabLineFor's form)
  In offline;  // Join and Host
  In hosting = Open(State::kHosting, true);  // the code, Reach out and Disconnect
  hosting.lobby.my_code = "AbCdEfG";
  In connected = Open(State::kConnected, true);  // Start and Disconnect
  connected.lobby.ping_samples = 4;
  connected.lobby.can_start = true;
  const View vo = Describe(offline), vh = Describe(hosting), vc = Describe(connected);
  CHECK(vo.show_join && vo.show_host && vo.join_host_enabled);
  CHECK(vh.show_code && vh.show_reach_out && vh.show_disconnect);
  CHECK(vc.show_start && vc.start_enabled && vc.show_disconnect);
  CHECK_EQ(vo.rpo_line, "");  // no line in, none out
  for (In in : {offline, hosting, connected}) {
    const View without = Describe(in);
    in.rpo_line = line;
    const View v = Describe(in);
    CHECK_EQ(v.rpo_line, line);
    CHECK(!without.status_line.empty() && without.status_line != line);
    CHECK_EQ(v.status_line, without.status_line);
    CHECK(v.show_join == without.show_join && v.show_host == without.show_host && v.show_code == without.show_code &&
          v.show_reach_out == without.show_reach_out && v.show_start == without.show_start &&
          v.show_disconnect == without.show_disconnect);
    CHECK(v.start_enabled == without.start_enabled && v.join_host_enabled == without.join_host_enabled);
  }
}

// Release plan Task 3 (D3): the user's note, byte for byte, is the lobby's own text (one string for both runners).
static void TestRetailRoomText() {
  CHECK_EQ(std::string(kRetailRoomText),
           "Please exit the Online Lobby match if you'd like to Host or Join a Private match via Lobby Code");
  CHECK_EQ(std::string(doa4::np::online::kRetailRoomText), std::string(kRetailRoomText));
}

// Release plan Task 3 (D3, RetailRoomDisablesJoinHost): inside a DOA ONLINE room, with nothing else holding, Join and Host
// are disabled with the user's note, and a connected host's Start is shown but disabled. Each fixture is first shown
// enabled without the room.
static void TestRetailRoomDisablesJoinHost() {
  In idle;
  const View vi = Describe(idle);
  CHECK(vi.join_host_enabled && vi.join_host_note.empty());
  idle.retail_room = true;
  const View v = Describe(idle);
  CHECK(!v.join_host_enabled);
  CHECK_EQ(v.join_host_note, kRetailRoomText);
  CHECK(v.show_join && v.show_host);  // drawn, disabled, with the note under them
  In connected = Open(State::kConnected, true);
  connected.lobby.ping_samples = 4;
  connected.lobby.can_start = true;
  const View vc0 = Describe(connected);
  CHECK(vc0.show_start && vc0.start_enabled);
  connected.retail_room = true;
  const View vc = Describe(connected);
  CHECK(vc.show_start && !vc.start_enabled);
  CHECK(!vc.join_host_enabled);
  CHECK_EQ(vc.join_host_note, kRetailRoomText);
  CHECK(vc.show_disconnect);  // leaving the lobby stays possible
}

// Release plan Task 3 (D3, RetailRoomNoteFirst): the room's note wins over the updater's and the imports' notes, each
// shown to set its own note without the room.
static void TestRetailRoomNoteFirst() {
  struct Cause {
    const char* name;
    bool In::*flag;
    std::string own;
  };
  const Cause causes[] = {
      {"restart_pending", &In::restart_pending, "Restart the game to finish the update."},
      {"suits_restart_pending", &In::suits_restart_pending, "Restart the game to use the new swimsuits online."},
      {"update_busy", &In::update_busy, "An update is downloading."},
      {"suits_import_busy", &In::suits_import_busy, "The swimsuits are being imported."},
      {"doa2u_import_busy", &In::doa2u_import_busy, kD2uBusy},
  };
  In all;
  all.retail_room = true;
  for (const Cause& c : causes) {
    In in;
    in.*c.flag = true;
    all.*c.flag = true;
    std::printf("   note order: retail_room + %s\n", c.name);
    CHECK_EQ(Describe(in).join_host_note, c.own);
    in.retail_room = true;
    const View v = Describe(in);
    CHECK(!v.join_host_enabled);
    CHECK_EQ(v.join_host_note, kRetailRoomText);
  }
  CHECK_EQ(Describe(all).join_host_note, kRetailRoomText);
}

// Release plan Task 3 (DV4, ClosesLobbyForRoom): every row of retail_room x lobby state x in_session, each expected value
// written out. True only inside a room, outside a session, for a lobby that waits or is about to start.
static void TestClosesLobbyForRoom() {
  struct Row {
    bool retail_room;
    State state;
    bool in_session;
    bool want;
  };
  const Row rows[] = {
      {false, State::kOffline, false, false},    {false, State::kOffline, true, false},
      {false, State::kHosting, false, false},    {false, State::kHosting, true, false},
      {false, State::kConnecting, false, false}, {false, State::kConnecting, true, false},
      {false, State::kConnected, false, false},  {false, State::kConnected, true, false},
      {false, State::kStarting, false, false},   {false, State::kStarting, true, false},
      {false, State::kRestarting, false, false}, {false, State::kRestarting, true, false},
      {false, State::kInSession, false, false},  {false, State::kInSession, true, false},
      {true, State::kOffline, false, false},     {true, State::kOffline, true, false},
      {true, State::kHosting, false, true},      {true, State::kHosting, true, false},
      {true, State::kConnecting, false, true},   {true, State::kConnecting, true, false},
      {true, State::kConnected, false, true},    {true, State::kConnected, true, false},
      {true, State::kStarting, false, true},     {true, State::kStarting, true, false},
      {true, State::kRestarting, false, false},  {true, State::kRestarting, true, false},
      {true, State::kInSession, false, false},   {true, State::kInSession, true, false},
  };
  int n = 0, closes = 0;
  for (const Row& r : rows) {
    const bool got = ClosesLobbyForRoom(r.retail_room, r.state, r.in_session);
    if (got != r.want) {
      std::printf("   row retail_room=%d state=%d in_session=%d: got %d, want %d\n", r.retail_room, int(r.state),
                  r.in_session, got, r.want);
    }
    CHECK(got == r.want);
    ++n;
    closes += r.want;
  }
  CHECK(n == 28 && closes == 4);
}

// The background upscaling of the DOA2U stages ends for a lobby with another player in it, and goes on while one is only open.
static void TestLobbyPastHosting() {
  CHECK(!LobbyPastHosting(State::kOffline));
  CHECK(!LobbyPastHosting(State::kHosting));
  for (const State s : {State::kConnecting, State::kConnected, State::kStarting, State::kRestarting, State::kInSession}) {
    CHECK(LobbyPastHosting(s));
  }
}

// Release plan 3, item 6 (RoomPingLines): one line per other member of the DOA ONLINE room. The delays come from calling
// np::rules::RoomAutoDelay (the room delay rule's Auto number), plus the literals the rule gives for 92, 33 and 34 ms.
// While kRoomAutoOffset is 0, RoomAutoDelay equals DelayFromRtt for every input, so the RoomAutoDelay checks pin the
// numbers, not which function the view calls (that is read in the code). 233 and 234 ms sit at the old display limit:
// both give 8 (the game's own table would give 9 at 234).
static void TestRoomPingLines() {
  In in;
  in.retail_room = true;
  in.room_pings = {{"AKIRA", 92u}, {"KASUMI", 33u}, {"LEON", 25u}};
  const std::vector<std::string> want = {"AKIRA: ping 92 ms, auto input delay = 3 frames",
                                         "KASUMI: ping 33 ms, auto input delay = 2 frames",
                                         "LEON: ping 25 ms, auto input delay = 1 frames"};
  CHECK(Describe(in).room_ping_lines == want);  // (a)
  CHECK(doa4::np::rules::DelayFromRtt(92) == 3 && doa4::np::rules::DelayFromRtt(33) == 2 &&
        doa4::np::rules::DelayFromRtt(25) == 1);
  CHECK(doa4::np::rules::RoomAutoDelay(92) == 3 && doa4::np::rules::RoomAutoDelay(33) == 2 &&
        doa4::np::rules::RoomAutoDelay(25) == 1);
  const std::vector<std::pair<uint32_t, int>> rows = {{0, 1},   {1, 1},   {25, 1},   {33, 2},   {116, 4},
                                                      {233, 7}, {246, 8}, {280, 8},  {281, 9},  {315, 9},
                                                      {316, 10}, {347, 10}, {1000, 10}, {65535, 10}};
  for (const auto& [ms, frames] : rows) {
    CHECK(doa4::np::rules::DelayFromRtt(int(ms)) == std::min(8, frames));
    CHECK(doa4::np::rules::RoomAutoDelay(int(ms)) == frames);
    In one;
    one.retail_room = true;
    one.room_pings = {{"NINA", ms}};
    const std::vector<std::string> got = Describe(one).room_ping_lines;
    CHECK(got.size() == 1);
    CHECK_EQ(got.empty() ? std::string() : got[0],
             "NINA: ping " + std::to_string(ms) + " ms, auto input delay = " + std::to_string(frames) + " frames");  // (c)
  }
  // Jitter-aware preview: ping shows median ms, auto input delay uses delay_ms (falling back to ms when nullopt)
  {
    In jitter;
    jitter.retail_room = true;
    jitter.room_pings = {{"WIFI", 221u, 260u}, {"WIRED", 221u, 223u}, {"FALLBACK", 221u, std::nullopt}};
    const std::vector<std::string> want_j = {
        "WIFI: ping 221 ms, auto input delay = 8 frames",
        "WIRED: ping 221 ms, auto input delay = 7 frames",
        "FALLBACK: ping 221 ms, auto input delay = 7 frames",
    };
    CHECK(Describe(jitter).room_ping_lines == want_j);
  }
  // (b) no value: no number and no delay, beside a member with 0 ms, whose 0 is a value
  in.room_pings = {{"NINA", std::nullopt}, {"ZERO", 0u}};
  const std::vector<std::string> want_b = {"NINA: measuring", "ZERO: ping 0 ms, auto input delay = 1 frames"};
  CHECK(Describe(in).room_ping_lines == want_b);
  // (d) outside a DOA ONLINE room: none, whatever the entries
  in.retail_room = false;
  CHECK(Describe(in).room_ping_lines.empty());
  CHECK(Describe(In{}).room_ping_lines.empty());
  // (d) the room alone gates it: lines in every lobby state and in a session
  for (const State s : {State::kOffline, State::kHosting, State::kConnected}) {
    In open = Open(s, true);
    open.retail_room = true;
    open.room_pings = {{"NINA", 33u}};
    open.in_session = true;
    CHECK(Describe(open).room_ping_lines.size() == 1);
  }
  // (e) never measured: UnwrappedNotes returns the five texts it measures in a room (join_host_note wraps there), and no
  // ping line is one of them
  In full;
  full.retail_room = true;
  for (int i = 0; i < 16; ++i) full.room_pings.push_back({"ABCDEFGHIJKLMNO", uint32_t(1000 + i)});
  const View v = Describe(full);
  CHECK(v.room_ping_lines.size() == 16);
  const std::vector<const std::string*> notes = UnwrappedNotes(v);
  const std::vector<const std::string*> measured = {&v.diagnostics_line, &v.display_note, &v.session_note, &v.code_note,
                                                    &v.delay_pick_line};
  CHECK(notes == measured);
  for (const std::string& line : v.room_ping_lines) {
    bool found = false;
    for (const std::string* t : notes) found = found || t == &line;
    CHECK(!found);
  }
}

// Task 9 (Review Focus #4): DOA2U <-> DOA3 mutual exclusion across Extras gates, Describe, QuitConfirmLines, and
// RefuseRelaunch.
static void TestDoa2uAndDoa3MutuallyExclusive() {
  std::printf("-- TestDoa2uAndDoa3MutuallyExclusive\n");
  static const char* const kD3Busy = "Wait for the DOA3 import to finish first.";
  static const char* const kD3Unsupported = "The DOA3 import runs on Windows only for now.";
  static const char* const kQuitD3 = "The DOA3 costume import will stop; it is offered again at the next start.";

  // 1. Doa2uImportDisabledWhy disables DOA2U when DOA3 is busy.
  {
    Doa2uImportGate g;
    g.flow = true;
    g.windows = true;
    g.lobby = true;
    CHECK_EQ(Doa2uImportDisabledWhy(g), "");
    g.doa3_import_busy = true;
    CHECK_EQ(Doa2uImportDisabledWhy(g), kD3Busy);
    g.vanilla = true;  // busy precedence stays ahead of vanilla / session / online / !lobby
    CHECK_EQ(Doa2uImportDisabledWhy(g), kD3Busy);
    g.busy = true;     // own busy stays ahead of other busy
    CHECK_EQ(Doa2uImportDisabledWhy(g), kD2uBusy);
  }

  // 2. Doa3ImportDisabledWhy disables DOA3 when DOA2U is busy, plus all standard gates and precedence.
  {
    Doa3ImportGate ok;
    ok.flow = true;
    ok.windows = true;
    ok.lobby = true;
    CHECK_EQ(Doa3ImportDisabledWhy(ok), "");

    Doa3ImportGate match = ok;
    match.lobby = false;
    CHECK_EQ(Doa3ImportDisabledWhy(match), "Not in a record or replay run");
    CHECK_EQ(Doa3ImportDisabledWhy(Doa3ImportGate{}), "no import in this build");
    Doa3ImportGate dflt;
    dflt.flow = true;
    CHECK_EQ(Doa3ImportDisabledWhy(dflt), "Not in a record or replay run");

    Doa3ImportGate none = ok;
    none.flow = false;
    CHECK_EQ(Doa3ImportDisabledWhy(none), "no import in this build");
    Doa3ImportGate linux_ = ok;
    linux_.windows = false;
    CHECK_EQ(Doa3ImportDisabledWhy(linux_), kD3Unsupported);
    Doa3ImportGate busy = ok;
    busy.busy = true;
    CHECK_EQ(Doa3ImportDisabledWhy(busy), kD3Busy);
    Doa3ImportGate other_busy = ok;
    other_busy.doa2u_import_busy = true;
    CHECK_EQ(Doa3ImportDisabledWhy(other_busy), kD2uBusy);
    Doa3ImportGate vanilla = ok;
    vanilla.vanilla = true;
    CHECK_EQ(Doa3ImportDisabledWhy(vanilla), "off: vanilla mode");
    Doa3ImportGate session = ok;
    session.session_locked = true;
    CHECK_EQ(Doa3ImportDisabledWhy(session), "Not during an online session");

    int online_off = 0;
    for (State s : {State::kHosting, State::kConnecting, State::kConnected, State::kStarting, State::kRestarting,
                    State::kInSession}) {
      for (bool host : {false, true}) {
        const In in = Open(s, host);
        Doa3ImportGate g = ok;
        g.online = &in;
        CHECK_EQ(Doa3ImportDisabledWhy(g), "online play is on: disconnect first");
        ++online_off;
      }
    }
    CHECK(online_off == 12);
    const In reopened = Open(State::kOffline, true);
    Doa3ImportGate r = ok;
    r.online = &reopened;
    CHECK_EQ(Doa3ImportDisabledWhy(r), "");

    // Precedence: !flow -> !windows -> busy -> doa2u_import_busy -> vanilla -> session_locked -> online -> !lobby
    Doa3ImportGate p1 = linux_;
    p1.busy = true;
    p1.doa2u_import_busy = true;
    CHECK_EQ(Doa3ImportDisabledWhy(p1), kD3Unsupported);
    Doa3ImportGate p2 = busy;
    p2.doa2u_import_busy = true;
    CHECK_EQ(Doa3ImportDisabledWhy(p2), kD3Busy);
    Doa3ImportGate p3 = other_busy;
    p3.vanilla = true;
    CHECK_EQ(Doa3ImportDisabledWhy(p3), kD2uBusy);
    Doa3ImportGate p4 = vanilla;
    p4.session_locked = true;
    CHECK_EQ(Doa3ImportDisabledWhy(p4), "off: vanilla mode");
    const In hosting = Open(State::kHosting, true);
    Doa3ImportGate p5 = session;
    p5.online = &hosting;
    CHECK_EQ(Doa3ImportDisabledWhy(p5), "Not during an online session");
  }

  // 3. Describe(in): doa3_import_busy disables join_host_enabled with doa3_import::kBusyText, after doa2u_import_busy.
  {
    In in;
    in.doa3_import_busy = true;
    const View v = Describe(in);
    CHECK(!v.join_host_enabled);
    CHECK_EQ(v.join_host_note, kD3Busy);
    CHECK(v.show_join && v.show_host && !v.show_restart);
    CHECK(v.update_enabled);
    CHECK(v.suits_import_enabled);
    CHECK_EQ(TabLogLine(in, v), std::string("[doa4][NET] tab: offline start=0 leave=0 join_host=0 note=") + kD3Busy);

    In d2 = in;
    d2.doa2u_import_busy = true;
    CHECK(!Describe(d2).join_host_enabled);
    CHECK_EQ(Describe(d2).join_host_note, kD2uBusy);
    In sb = in;
    sb.suits_import_busy = true;
    CHECK_EQ(Describe(sb).join_host_note, "The swimsuits are being imported.");
    In ub = in;
    ub.update_busy = true;
    CHECK_EQ(Describe(ub).join_host_note, "An update is downloading.");
    In sr = in;
    sr.suits_restart_pending = true;
    CHECK_EQ(Describe(sr).join_host_note, "Restart the game to use the new swimsuits online.");
    In rp = in;
    rp.restart_pending = true;
    CHECK_EQ(Describe(rp).join_host_note, "Restart the game to finish the update.");
    In rm = in;
    rm.retail_room = true;
    CHECK_EQ(Describe(rm).join_host_note, kRetailRoomText);
  }

  // 4. QuitConfirmLines: exact order session -> doa2u -> doa3 -> suits across all 16 combinations.
  {
    CHECK_EQ(std::string(kQuitDoa3ImportLine), kQuitD3);
    const std::string s = "You will leave the online session.";
    const std::string d2 = "The DOA2U costume import will stop; it is offered again at the next start.";
    const std::string d3 = kQuitD3;
    const std::string x = "The DOAX2 swimsuit import will stop; it is offered again at the next start.";
    for (bool session_locked : {false, true}) {
      for (bool doa2u_busy : {false, true}) {
        for (bool doa3_busy : {false, true}) {
          for (bool suits_busy : {false, true}) {
            std::vector<std::string> want;
            if (session_locked) want.push_back(s);
            if (doa2u_busy) want.push_back(d2);
            if (doa3_busy) want.push_back(d3);
            if (suits_busy) want.push_back(x);
            const std::vector<const char*> got =
                QuitConfirmLines(session_locked, doa2u_busy, suits_busy, doa3_busy);
            CHECK_EQ(std::to_string(got.size()), std::to_string(want.size()));
            for (size_t i = 0; i < want.size(); ++i) {
              CHECK_EQ(i < got.size() && got[i] ? std::string(got[i]) : std::string("<missing>"), want[i]);
            }
          }
        }
      }
    }
  }

  // 5. RefuseRelaunch: refuses when DOA3 is busy, and keeps DOA2U precedence when both are busy.
  {
    std::string status = "unchanged";
    std::vector<std::string> log;
    auto sink = [&](const std::string& l) { log.push_back(l); };

    CHECK(RefuseRelaunch(false, "restart", &status, sink, true));
    CHECK_EQ(status, kD3Busy);
    CHECK(log.size() == 1);
    if (log.size() == 1) CHECK_EQ(log[0], "[doa4][DOA3-IMPORT] refused restart: the import is busy");

    status = "unchanged";
    log.clear();
    CHECK(RefuseRelaunch(true, "restart", &status, sink, true));
    CHECK_EQ(status, kD2uBusy);
    CHECK(log.size() == 1);
    if (log.size() == 1) CHECK_EQ(log[0], "[doa4][DOA2U-IMPORT] refused restart: the import is busy");

    status = "unchanged";
    log.clear();
    CHECK(!RefuseRelaunch(false, "restart", &status, sink, false));
    CHECK_EQ(status, "unchanged");
    CHECK(log.empty());

    CHECK(RefuseRelaunch(false, "restart", nullptr, {}, true));
  }
}

// Task 9 (Review Focus #4): Dual-pending startup offer order — DOA2U runs first if both are due; first_run_shown or
// !lobby suppresses both.
static void TestDualPendingOffersDoa2uFirst() {
  std::printf("-- TestDualPendingOffersDoa2uFirst\n");
  CHECK(PickStartupImportOffer(true, true) == StartupOffer::kDoa2u);
  CHECK(PickStartupImportOffer(false, true) == StartupOffer::kDoa3);
  CHECK(PickStartupImportOffer(true, false) == StartupOffer::kDoa2u);
  CHECK(PickStartupImportOffer(false, false) == StartupOffer::kNone);

  for (const bool lobby : {false, true}) {
    for (const bool d2u_pending : {false, true}) {
      for (const bool d3_pending : {false, true}) {
        for (const bool first_run_shown : {false, true}) {
          const bool d2u_due = doa4::doa2u_import::DecideStartup(lobby, d2u_pending, first_run_shown).offer;
          const bool d3_due = doa4::doa3_import::DecideStartup(lobby, d3_pending, first_run_shown).offer;
          const StartupOffer got = PickStartupImportOffer(d2u_due, d3_due);
          const StartupOffer want = (!lobby || first_run_shown) ? StartupOffer::kNone
                                    : d2u_pending               ? StartupOffer::kDoa2u
                                    : d3_pending                ? StartupOffer::kDoa3
                                                                : StartupOffer::kNone;
          CHECK(got == want);
        }
      }
    }
  }
}

// M3: rollback UI visibility/locking, in-session status line, and MatchBox rollback telemetry & log deduplication.
static void TestRollbackViewAndMatchBox() {
  std::printf("-- TestRollbackViewAndMatchBox\n");
  // Plain build: rollback_supported=false -> hidden and disabled everywhere
  {
    const View plain = Describe(In{});
    CHECK(!plain.show_rollback);
    CHECK(!plain.rollback_enabled);
  }
  // Rollback build: shown always; enabled offline/hosting/connecting/connected, locked in starting/restarting/session
  for (State s : {State::kOffline, State::kHosting, State::kConnecting, State::kConnected}) {
    In in = Open(s, true);
    in.rollback_supported = true;
    const View v = Describe(in);
    CHECK(v.show_rollback);
    CHECK(v.rollback_enabled);
  }
  for (State s : {State::kStarting, State::kRestarting, State::kInSession}) {
    In in = Open(s, true);
    in.rollback_supported = true;
    const View v = Describe(in);
    CHECK(v.show_rollback);
    CHECK(!v.rollback_enabled);
  }
  {
    In in;
    in.rollback_supported = true;
    in.in_session = true;
    in.lobby.is_host = true;
    in.delay = 1;
    in.ping_ms = 60.0f;
    in.rollback_window = 8;
    const View v = Describe(in);
    CHECK(v.show_rollback);
    CHECK(!v.rollback_enabled);
    CHECK_EQ(v.status_line, "In an online session as the host - delay 1 frame (17 ms), ping 60 ms, rollback 8f");
    in.rollback_window = 0;
    CHECK_EQ(Describe(in).status_line, "In an online session as the host - delay 1 frame (17 ms), ping 60 ms");
  }
  // DescribeMatchBox: rollback_window=0 unchanged; > 0 appends "   Rollback D/Wf"
  {
    MatchBoxIn m;
    m.on = true;
    m.in_session = true;
    m.fight_state = 2;
    m.delay = 1;
    m.ping_ms = 100u;
    m.rollback_window = 0;
    m.rollback_depth = 3;
    CHECK_EQ(DescribeMatchBox(m).text, "Ping 100 ms   Delay 1 frame");
    m.rollback_window = 8;
    CHECK_EQ(DescribeMatchBox(m).text, "Ping 100 ms   Delay 1 frame   Rollback 3/8f");
    m.ping_ms = std::nullopt;
    m.rollback_depth = 0;
    CHECK_EQ(DescribeMatchBox(m).text, "Delay 1 frame   Rollback 0/8f");
  }
  // MatchBoxLogLine: logs rb=8 once, ignores rollback_depth jitter, keeps legacy format when rollback_window==0
  {
    MatchBoxLog log;
    MatchBoxIn m;
    m.on = true;
    m.in_session = true;
    m.fight_state = 2;
    m.delay = 1;
    m.ping_ms = 100u;
    m.rollback_window = 8;
    m.rollback_depth = 0;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "[doa4][NET] match box: shown delay=1 ping=100 rb=8");
    m.rollback_depth = 3;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "");
    m.rollback_depth = 8;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "");
    m.rollback_depth = 0;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "");
    m.rollback_window = 0;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "[doa4][NET] match box: shown delay=1 ping=100");
    m.fight_state = 1;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "[doa4][NET] match box: hidden");
    m.fight_state = 2;
    m.rollback_window = 6;
    m.ping_ms = std::nullopt;
    CHECK_EQ(MatchBoxLogLine(m, DescribeMatchBox(m), &log), "[doa4][NET] match box: shown delay=1 ping=none rb=6");
  }
}

int main() {
  TestRpoLineKeepsLobbyControls();
  TestRoomPingLines();
  TestRetailRoomText();
  TestRetailRoomDisablesJoinHost();
  TestRetailRoomNoteFirst();
  TestClosesLobbyForRoom();
  TestLobbyPastHosting();
  TestRetailRoomNoteWraps();
  TestCodeSpaces();
  TestOffline();
  TestHosting();
  TestConnectedHost();
  TestConnectedJoiner();
  TestStartingAndRestarting();
  TestInSession();
  TestSessionPing();
  TestDescribeMatchBox();
  TestMatchBoxDrawn();
  TestMatchBoxLogLine();
  TestDiagnostics();
  TestVersionLine();
  TestEventLine();
  TestLocks();
  TestSessionLocks();
  TestNeedsBuildId();
  TestSessionNote();
  TestBanner();
  TestBannerReason();
  TestTabLogLine();
  TestRouterLineOnlyHostHosting();
  TestDelayPickLine();
  TestUpdateButton();
  TestLauncherLine();
  TestUpdateLocksJoinHost();
  TestJoinerCodeWhileConnecting();
  TestSuitsBusyDisablesJoinHost();
  TestSuitsRestartDisablesJoinHost();
  TestUpdaterRestartTextWins();
  TestSuitsImportEnabledOnlyOffline();
  TestDoa2uBusyDisablesJoinHost();
  TestDoa2uRelaunchLockMenuRestart();
  TestDoa2uExtrasGate();
  TestDefaultsUnchanged();
  TestReleaseNotesButton();
  TestUnwrappedNotes();
  TestReleasesPageUrl();
  TestRepoPageUrl();
  TestDiscordInviteUrl();
  TestInlineInstalledVersion();
  TestQuitConfirmLines();
  TestDoa2uAndDoa3MutuallyExclusive();
  TestDualPendingOffersDoa2uFirst();
  TestRollbackViewAndMatchBox();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
