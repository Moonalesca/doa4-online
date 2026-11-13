// Host test for the retail online proof's switch (src/retail/rp_switch.h, rp_switch.cpp): Parse over a fake
// environment. Built and run by run_rp_switch_test.bat.
//
// The contract (plan Task 2, Step 1; brief ruling R2):
// - DOA4_RP unset gives kOff, `log` gives kLog, `on` with every required value gives kOn, anything else is refused;
// - with `on`, DOA4_RP_INDEX (1 or 2), DOA4_RP_NAME (A-Z, 0-9, 1 to 15) and DOA4_RP_DIR (an existing, writable
//   folder) are required; DOA4_RP_PING is 1 to 999 (default 10), DOA4_RP_POKE a frame number (default none),
//   DOA4_RP_STATS keep or empty (default keep); those are read only with `on`;
// - DOA4_RP_HASH_SESSION is read whatever DOA4_RP is: exactly `1` is true, unset or empty false, anything else refused;
// - a refused switch is kOff with a `problem` naming the variable, and none of the other values carried over except
//   hash_session, which a valid DOA4_RP_HASH_SESSION=1 keeps (a refused DOA4_RP runs as if it were unset).
// Temp folders live under %TEMP%\doa4_rp_switch_test_<pid>\ and are removed at the end (only what this test made).

#include "../../src/retail/rp_switch.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <system_error>

#ifdef _WIN32
#include <process.h>
#define RP_GETPID _getpid
#else
#include <unistd.h>
#define RP_GETPID getpid
#endif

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

using doa4::rp::Mode;
using doa4::rp::Parse;
using doa4::rp::Switch;
using Env = std::map<std::string, std::string>;

static Switch Run(const Env& env) {
  return Parse([&env](const char* name) -> std::string {
    const auto it = env.find(name);
    return it == env.end() ? std::string() : it->second;
  });
}

static bool Names(const Switch& s, const char* variable) { return s.problem.find(variable) != std::string::npos; }

// A refusal: kOff, a problem naming `variable`, and nothing of the parsed values kept.
static bool Refused(const Switch& s, const char* variable) {
  return s.mode == Mode::kOff && Names(s, variable) && s.index == 0 && s.name.empty() && s.dir.empty() &&
         s.ping_ms == 10 && !s.poke_frame.has_value() && !s.stats_empty && !s.hash_session;
}

int main() {
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / ("doa4_rp_switch_test_" + std::to_string(RP_GETPID()));
  fs::create_directories(root / "meet", ec);
  const std::string meet = (root / "meet").string();
  const std::string missing = (root / "not_there").string();
  const std::string file = (root / "a_file.txt").string();
  { std::ofstream(file) << "x"; }
  CHECK(fs::is_directory(meet) && !fs::exists(missing) && fs::is_regular_file(file));  // the fixture itself

  // A valid `on` copy; each case below changes one value of it.
  const Env on = {{"DOA4_RP", "on"}, {"DOA4_RP_INDEX", "1"}, {"DOA4_RP_NAME", "PLAYER1"}, {"DOA4_RP_DIR", meet}};
  auto with = [&on](const char* key, const std::string& value) {
    Env e = on;
    e[key] = value;
    return e;
  };
  auto without = [&on](const char* key) {
    Env e = on;
    e.erase(key);
    return e;
  };

  {  // unset: the base build; log: the log only
    const Switch off = Run({});
    CHECK(off.mode == Mode::kOff && off.problem.empty() && !off.hash_session);
    const Switch log = Run({{"DOA4_RP", "log"}});
    CHECK(log.mode == Mode::kLog && log.problem.empty());
  }
  {  // on, valid: every value as given, the defaults where unset
    const Switch s = Run(on);
    CHECK(s.mode == Mode::kOn);
    CHECK(s.problem.empty());
    CHECK(s.index == 1);
    CHECK(s.name == "PLAYER1");
    CHECK(s.dir == meet);
    CHECK(s.ping_ms == 10);
    CHECK(!s.poke_frame.has_value());  // "none" is an empty optional
    CHECK(!s.stats_empty);
    CHECK(!s.hash_session);
    const Switch two = Run(with("DOA4_RP_INDEX", "2"));
    CHECK(two.mode == Mode::kOn && two.index == 2);
  }
  {  // the name: A-Z and 0-9 only, 1 to 15 characters
    CHECK(Refused(Run(with("DOA4_RP_NAME", "player1")), "DOA4_RP_NAME"));
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER 1")), "DOA4_RP_NAME"));
    CHECK(Refused(Run(with("DOA4_RP_NAME", "ABCDEFGHIJKLMNOP")), "DOA4_RP_NAME"));  // 16
    CHECK(Refused(Run(with("DOA4_RP_NAME", "")), "DOA4_RP_NAME"));
    CHECK(Refused(Run(without("DOA4_RP_NAME")), "DOA4_RP_NAME"));
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER-1")), "DOA4_RP_NAME"));
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER@")), "DOA4_RP_NAME"));  // '@' sits just below 'A'
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER[")), "DOA4_RP_NAME"));  // '[' just above 'Z'
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER/")), "DOA4_RP_NAME"));  // '/' just below '0'
    CHECK(Refused(Run(with("DOA4_RP_NAME", "PLAYER:")), "DOA4_RP_NAME"));  // ':' just above '9'
    const Switch fifteen = Run(with("DOA4_RP_NAME", "ABCDEFGHIJKLMNO"));
    CHECK(fifteen.mode == Mode::kOn && fifteen.name == "ABCDEFGHIJKLMNO");
    const Switch one = Run(with("DOA4_RP_NAME", "Z"));
    CHECK(one.mode == Mode::kOn && one.name == "Z");
    const Switch digits = Run(with("DOA4_RP_NAME", "AZ09"));
    CHECK(digits.mode == Mode::kOn && digits.name == "AZ09");
  }
  {  // the index: 1 or 2
    CHECK(Refused(Run(with("DOA4_RP_INDEX", "0")), "DOA4_RP_INDEX"));
    CHECK(Refused(Run(with("DOA4_RP_INDEX", "3")), "DOA4_RP_INDEX"));
    CHECK(Refused(Run(with("DOA4_RP_INDEX", "01")), "DOA4_RP_INDEX"));
    CHECK(Refused(Run(without("DOA4_RP_INDEX")), "DOA4_RP_INDEX"));
  }
  {  // the folder: exists, is a folder (not a file), takes a file
    CHECK(Refused(Run(with("DOA4_RP_DIR", missing)), "DOA4_RP_DIR"));
    CHECK(Refused(Run(with("DOA4_RP_DIR", file)), "DOA4_RP_DIR"));
    CHECK(Refused(Run(without("DOA4_RP_DIR")), "DOA4_RP_DIR"));
    // the write probe leaves nothing behind
    size_t left = 0;
    for (auto it = fs::directory_iterator(meet, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) ++left;
    CHECK(left == 0);
  }
  {  // the ping: 1 to 999, default 10
    CHECK(Refused(Run(with("DOA4_RP_PING", "0")), "DOA4_RP_PING"));
    CHECK(Refused(Run(with("DOA4_RP_PING", "1000")), "DOA4_RP_PING"));
    CHECK(Refused(Run(with("DOA4_RP_PING", "5x")), "DOA4_RP_PING"));
    const Switch p150 = Run(with("DOA4_RP_PING", "150"));
    CHECK(p150.mode == Mode::kOn && p150.ping_ms == 150);
    const Switch p1 = Run(with("DOA4_RP_PING", "1"));
    CHECK(p1.mode == Mode::kOn && p1.ping_ms == 1);
    const Switch p999 = Run(with("DOA4_RP_PING", "999"));
    CHECK(p999.mode == Mode::kOn && p999.ping_ms == 999);
  }
  {  // the poke: a frame number, default none
    const Switch p = Run(with("DOA4_RP_POKE", "600"));
    CHECK(p.mode == Mode::kOn && p.poke_frame.has_value() && *p.poke_frame == 600u);
    CHECK(Refused(Run(with("DOA4_RP_POKE", "abc")), "DOA4_RP_POKE"));
    CHECK(Refused(Run(with("DOA4_RP_POKE", "-5")), "DOA4_RP_POKE"));
    CHECK(Refused(Run(with("DOA4_RP_POKE", "12x")), "DOA4_RP_POKE"));
  }
  {  // the stats: keep (default) or empty
    const Switch keep = Run(with("DOA4_RP_STATS", "keep"));
    CHECK(keep.mode == Mode::kOn && !keep.stats_empty);
    const Switch empty = Run(with("DOA4_RP_STATS", "empty"));
    CHECK(empty.mode == Mode::kOn && empty.stats_empty);
    CHECK(Refused(Run(with("DOA4_RP_STATS", "Empty")), "DOA4_RP_STATS"));
    CHECK(Refused(Run(with("DOA4_RP_STATS", "none")), "DOA4_RP_STATS"));
  }
  {  // DOA4_RP itself: anything but log and on is refused
    CHECK(Refused(Run({{"DOA4_RP", "yes"}}), "DOA4_RP"));
    CHECK(Refused(Run(with("DOA4_RP", "ON")), "DOA4_RP"));
    // `on` without the required values: refused, naming each one missing
    const Switch bare = Run({{"DOA4_RP", "on"}});
    CHECK(Refused(bare, "DOA4_RP_INDEX") && Names(bare, "DOA4_RP_NAME") && Names(bare, "DOA4_RP_DIR"));
  }
  {  // log or unset: the `on` values are not read, so bad ones are no problem
    const Env bad = {{"DOA4_RP_INDEX", "7"}, {"DOA4_RP_NAME", "bad name"}, {"DOA4_RP_DIR", missing},
                     {"DOA4_RP_PING", "0"},  {"DOA4_RP_POKE", "abc"},      {"DOA4_RP_STATS", "none"}};
    Env log = bad;
    log["DOA4_RP"] = "log";
    const Switch l = Run(log);
    CHECK(l.mode == Mode::kLog && l.problem.empty() && l.index == 0 && l.name.empty() && l.dir.empty());
    const Switch u = Run(bad);
    CHECK(u.mode == Mode::kOff && u.problem.empty());
  }
  {  // the hash-session control: read whatever DOA4_RP is
    const Switch h = Run({{"DOA4_RP_HASH_SESSION", "1"}});
    CHECK(h.mode == Mode::kOff && h.hash_session && h.problem.empty());
    const Switch hl = Run({{"DOA4_RP", "log"}, {"DOA4_RP_HASH_SESSION", "1"}});
    CHECK(hl.mode == Mode::kLog && hl.hash_session && hl.problem.empty());
    const Switch ho = Run(with("DOA4_RP_HASH_SESSION", "1"));
    CHECK(ho.mode == Mode::kOn && ho.hash_session && ho.problem.empty());
    const Switch he = Run({{"DOA4_RP_HASH_SESSION", ""}});
    CHECK(he.mode == Mode::kOff && !he.hash_session && he.problem.empty());
    CHECK(Refused(Run({{"DOA4_RP_HASH_SESSION", "2"}}), "DOA4_RP_HASH_SESSION"));
    CHECK(Refused(Run({{"DOA4_RP", "log"}, {"DOA4_RP_HASH_SESSION", "yes"}}), "DOA4_RP_HASH_SESSION"));
    CHECK(Refused(Run(with("DOA4_RP_HASH_SESSION", "true")), "DOA4_RP_HASH_SESSION"));
    // a refused DOA4_RP runs as if it were unset, and the control is read whatever DOA4_RP is: it stays on
    const Switch ro = Run({{"DOA4_RP", "on"}, {"DOA4_RP_HASH_SESSION", "1"}});
    CHECK(ro.mode == Mode::kOff && Names(ro, "DOA4_RP_INDEX") && ro.hash_session);
    const Switch ry = Run({{"DOA4_RP", "yes"}, {"DOA4_RP_HASH_SESSION", "1"}});
    CHECK(ry.mode == Mode::kOff && Names(ry, "DOA4_RP=yes") && ry.hash_session);
  }

  fs::remove(file, ec);
  fs::remove(root / "meet", ec);
  fs::remove(root, ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
