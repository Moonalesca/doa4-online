// Host test of the DOA2U one-pick import's child-process runner (src/doa4_doa2u_import_runner.h, one-pick plan Task 3):
// the "@" line parser, the CommandLineToArgvW quoting, the log tail, and (Windows only) the child job: Kill and the
// destructor end the tree, the exit code, the log holds stdout and stderr, a stale log is never reused, and only the
// log and NUL handles are inherited. Every child is cmd.exe (%ComSpec%) with CREATE_NO_WINDOW; a row that leaks a
// ping leaves it running at most about 30 s, and the test ends any process it saw survive. Files go under
// %TEMP%\doa4_doa2u_import_runner_test\data-<stamp>. Each group prints "group <name>" (flushed) before its checks; a
// failed check prints "FAIL <file>:<line>: <expr>". Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_import_runner.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <memory>
#include <sstream>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>
#pragma comment(lib, "shell32.lib")
#else
#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstdlib>
#include <pthread.h>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

// The runner's own calls come through these two. Once a child is reaped, its number can be another program's.
static std::atomic<int> g_kills_of_nobody{0};   // signals to a child, or to its group, that was reaped already
static std::atomic<int> g_waits_that_block{0};
static std::atomic<int> g_linger_ms{0};         // a thread that has just reaped a child stands still for so long
static std::atomic<int> g_look_error{0};        // the error that a look at a group gets
extern "C" int kill(pid_t pid, int sig) noexcept {
  if (sig == 0 && g_look_error != 0) {
    errno = g_look_error;
    return -1;
  }
  siginfo_t info{};
  if (sig != 0 && ::syscall(SYS_waitid, P_PID, pid < 0 ? -pid : pid, &info, WEXITED | WNOHANG | WNOWAIT, nullptr) != 0) ++g_kills_of_nobody;
  return int(::syscall(SYS_kill, pid, sig));
}
extern "C" pid_t waitpid(pid_t pid, int* status, int options) {
  if (!(options & WNOHANG)) ++g_waits_that_block;
  const pid_t got = pid_t(::syscall(SYS_wait4, pid, status, options, nullptr));
  if (got > 0 && g_linger_ms > 0) std::this_thread::sleep_for(std::chrono::milliseconds(g_linger_ms));
  return got;
}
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

namespace imp = doa4::doa2u_import;
namespace fs = std::filesystem;
using Kind = imp::AtLine::Kind;

namespace {

void Group(const char* name) {
  std::printf("group %s\n", name);
  std::fflush(stdout);
}

// "Ü", "n", "ï" in UTF-8 and as wide code points (built from numbers, so no escape layer can change them).
const std::string kUni = std::string("\xC3\x9C") + "n" + "\xC3\xAF";
const std::wstring kWUni = {wchar_t(0xDC), L'n', wchar_t(0xEF)};

std::wstring Bs(int n) { return std::wstring(size_t(n), L'\\'); }
std::string NBs(int n) { return std::string(size_t(n), '\\'); }

bool Is(const std::optional<imp::AtLine>& p, Kind k, std::string_view a, std::string_view b, int done = 0,
        int total = 0) {
  return p.has_value() && p->kind == k && p->a == a && p->b == b && p->done == done && p->total == total;
}

std::optional<imp::AtLine> P(const std::string& s) { return imp::ParseAtLine(s); }

void TestParse() {
  Group("parse_grammar");
  for (const char* w : {"checking", "templates", "converting", "planning", "writing", "ready"}) {
    CHECK(Is(P(std::string("@phase ") + w), Kind::kPhase, w, ""));
  }
  CHECK(Is(P("@progress 3 10"), Kind::kProgress, "", "", 3, 10));
  CHECK(Is(P("@progress 0 0"), Kind::kProgress, "", "", 0, 0));
  CHECK(Is(P("@progress 123456789 987654321"), Kind::kProgress, "", "", 123456789, 987654321));
  const std::string report = "C:" + NBs(1) + "ud " + kUni + NBs(1) + "costumes_work" + NBs(1) + "report.json";
  CHECK(Is(P("@result ready " + report), Kind::kResult, "ready", report));
  CHECK(Is(P("@result failed -"), Kind::kResult, "failed", "-"));
  CHECK(Is(P("@refused wrong-doa2u This folder or disc is not a DOA2U copy."), Kind::kRefused, "wrong-doa2u",
           "This folder or disc is not a DOA2U copy."));
  CHECK(Is(P("@refused other "), Kind::kRefused, "other", ""));

  Group("parse_non_ascii");
  const std::string src = "Cannot read C:" + NBs(1) + "src " + kUni + NBs(1) + "a.afs";
  CHECK(Is(P("@refused read-error " + src), Kind::kRefused, "read-error", src));
  CHECK(Is(P("@phase " + kUni), Kind::kOther, "phase", kUni));

  Group("parse_torn_and_unknown");
  CHECK(Is(P("@progress 3"), Kind::kOther, "progress", "3"));
  CHECK(Is(P("@resu"), Kind::kOther, "resu", ""));
  CHECK(Is(P("@result rea"), Kind::kOther, "result", "rea"));
  CHECK(Is(P("@result ready"), Kind::kOther, "result", "ready"));
  CHECK(Is(P("@result ready "), Kind::kOther, "result", "ready "));
  CHECK(Is(P("@phase"), Kind::kOther, "phase", ""));
  CHECK(Is(P("@refused other"), Kind::kOther, "refused", "other"));
  CHECK(Is(P("@hello world"), Kind::kOther, "hello", "world"));
  CHECK(Is(P("@"), Kind::kOther, "", ""));
  CHECK(Is(P("@phase Checking"), Kind::kOther, "phase", "Checking"));
  CHECK(Is(P("@progress -1 3"), Kind::kOther, "progress", "-1 3"));
  CHECK(Is(P("@progress +1 3"), Kind::kOther, "progress", "+1 3"));
  CHECK(Is(P("@progress 1234567890 1"), Kind::kOther, "progress", "1234567890 1"));
  CHECK(Is(P("@progress 3 10 x"), Kind::kOther, "progress", "3 10 x"));

  Group("parse_spaces");
  CHECK(Is(P("@phase  checking"), Kind::kOther, "phase", " checking"));
  CHECK(Is(P("@phase checking "), Kind::kOther, "phase", "checking "));
  CHECK(Is(P("@progress 3  10"), Kind::kOther, "progress", "3  10"));
  CHECK(Is(P("@result  ready C:" + NBs(1) + "r.json"), Kind::kOther, "result", " ready C:" + NBs(1) + "r.json"));
  const std::string spaced = "C:" + NBs(1) + "a  b" + NBs(1) + "r.json ";
  CHECK(Is(P("@result ready " + spaced), Kind::kResult, "ready", spaced));
  CHECK(Is(P("@refused other two  spaces "), Kind::kRefused, "other", "two  spaces "));
  // A refusal code is a word (a-z, 0-9, '-'); any other code makes the line kOther.
  CHECK(Is(P("@refused Bad-Code text"), Kind::kOther, "refused", "Bad-Code text"));
  CHECK(!P(" @phase checking").has_value());

  Group("parse_cr");
  CHECK(Is(P("@phase checking\r"), Kind::kPhase, "checking", ""));
  CHECK(Is(P("@progress 3 10\r"), Kind::kProgress, "", "", 3, 10));
  const std::string r = "C:" + NBs(1) + "x" + NBs(1) + "r.json";
  CHECK(Is(P("@result ready " + r + "\r"), Kind::kResult, "ready", r));
  CHECK(Is(P("@refused locked In use\r"), Kind::kRefused, "locked", "In use"));
  CHECK(Is(P("@phase checking\r\r"), Kind::kOther, "phase", "checking\r"));

  Group("parse_plain");
  CHECK(!P("").has_value());
  CHECK(!P("\r").has_value());
  CHECK(!P("Traceback (most recent call last):\r").has_value());
  CHECK(!P("plain text @phase checking").has_value());
}

struct QuoteCase {
  std::wstring arg, quoted;
};

std::vector<QuoteCase> QuoteCases() {
  return {
      {L"a b", L"\"a b\""},
      {L"a\"b", L"\"a" + Bs(1) + L"\"b\""},
      {L"a" + Bs(1), L"a" + Bs(1)},
      {L"a" + Bs(2) + L"\" b", L"\"a" + Bs(5) + L"\" b\""},
      {kWUni + L" &x", L"\"" + kWUni + L" &x\""},
      {L"", L"\"\""},
      {L"a b" + Bs(1), L"\"a b" + Bs(2) + L"\""},
      {L"a\tb", L"\"a\tb\""},
      {L"abc", L"abc"},
      {L"C:" + Bs(1) + L"x" + Bs(1), L"C:" + Bs(1) + L"x" + Bs(1)},
      // Backslash runs before an ordinary letter inside a quoted argument stay as they are (spec 4.2's paths).
      {L"C:" + Bs(1) + L"ud " + kWUni + Bs(1) + L"a.afs", L"\"C:" + Bs(1) + L"ud " + kWUni + Bs(1) + L"a.afs\""},
      {L"C:" + Bs(2) + L"x y" + Bs(2) + L"z", L"\"C:" + Bs(2) + L"x y" + Bs(2) + L"z\""},
  };
}

#if defined(_WIN32)
// CommandLineToArgvW's reading of a whole line.
std::vector<std::wstring> Split(const std::wstring& line) {
  std::vector<std::wstring> out;
  int n = 0;
  LPWSTR* v = CommandLineToArgvW(line.c_str(), &n);
  if (v == nullptr) return out;
  for (int i = 0; i < n; ++i) out.emplace_back(v[i]);
  LocalFree(v);
  return out;
}
#endif

void TestQuote() {
  Group("quote_fixed");
  for (const auto& c : QuoteCases()) CHECK(imp::QuoteArg(c.arg) == c.quoted);
#if defined(_WIN32)
  Group("quote_roundtrip");
  for (const auto& c : QuoteCases()) {
    const auto v = Split(L"prog " + imp::QuoteArg(c.arg));
    CHECK(v.size() == 2 && v[1] == c.arg);
  }
#endif
}

void TestCommandLine() {
  Group("cmdline");
  // argv[0] with a space and a non-ASCII letter (R2), then the same with a trailing backslash: QuoteArg's escaping
  // would double that backslash, and the program-name rule would keep both.
  const std::wstring exe1 = L"C:" + Bs(1) + L"x y" + Bs(1) + kWUni + Bs(1) + L"python.exe";
  const std::wstring exe2 = L"C:" + Bs(1) + L"x y" + Bs(1) + kWUni + Bs(1);
  for (const std::wstring& exe : {exe1, exe2}) {
    std::vector<std::wstring> argv = {exe};
    std::wstring want = L"\"" + exe + L"\"";
    for (const auto& c : QuoteCases()) {
      argv.push_back(c.arg);
      want += L" " + c.quoted;
    }
    const std::wstring line = imp::BuildCommandLine(argv);
    CHECK(line == want);
#if defined(_WIN32)
    CHECK(Split(line) == argv);
#endif
  }
  CHECK(imp::BuildCommandLine({L"prog"}) == L"\"prog\"");
  CHECK(imp::BuildCommandLine({L"C:" + Bs(1) + L"a\"b.exe", L"x"}).empty());
  CHECK(imp::BuildCommandLine({}).empty());
}

fs::path g_dir;

void Append(std::ofstream& f, const std::string& s) {
  f << s;
  f.flush();
}

void TestLogTail() {
  Group("logtail_missing");
  imp::LogTail none(g_dir / "none.log");
  CHECK(none.ReadNewLines().empty());
  CHECK(none.ReadNewLines().empty());

  Group("logtail_partial");
  const fs::path p = g_dir / "tail.log";
  imp::LogTail t(p);
  CHECK(t.ReadNewLines().empty());  // not created yet
  std::ofstream f(p, std::ios::binary);
  CHECK(f.is_open());
  using V = std::vector<std::string>;
  Append(f, "@phase che");
  CHECK(t.ReadNewLines().empty());
  Append(f, "cking\n@progress 1");
  CHECK(t.ReadNewLines() == V{"@phase checking"});
  Append(f, " 2\r\n");
  CHECK(t.ReadNewLines() == V{"@progress 1 2"});
  Append(f, "\n");
  CHECK(t.ReadNewLines() == V{""});
  CHECK(t.ReadNewLines().empty());
  Append(f, "a\nb\nc");
  CHECK(t.ReadNewLines() == (V{"a", "b"}));
  Append(f, "\n");
  CHECK(t.ReadNewLines() == V{"c"});
  Append(f, "x\r\r\n");
  CHECK(t.ReadNewLines() == V{"x\r"});
  Append(f, "y\r");
  CHECK(t.ReadNewLines().empty());
  Append(f, "\n");
  CHECK(t.ReadNewLines() == V{"y"});
  Append(f, kUni + "\n");
  CHECK(t.ReadNewLines() == V{kUni});
  const std::string big(200000, 'z');
  Append(f, big + "\n");
  const V got_big = t.ReadNewLines();
  CHECK(got_big.size() == 1 && got_big[0] == big);

  Group("logtail_from_zero");
  imp::LogTail again(p);
  const V all = again.ReadNewLines();
  CHECK(all.size() == 10 && all[0] == "@phase checking" && all[9] == big);
  CHECK(again.ReadNewLines().empty());
}

#if defined(_WIN32)
struct Proc {
  DWORD pid, parent;
  std::wstring exe;
};

std::vector<Proc> Snapshot() {
  std::vector<Proc> out;
  HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (s == INVALID_HANDLE_VALUE) return out;
  PROCESSENTRY32W e{};
  e.dwSize = sizeof(e);
  for (BOOL ok = Process32FirstW(s, &e); ok; ok = Process32NextW(s, &e)) {
    out.push_back({e.th32ProcessID, e.th32ParentProcessID, e.szExeFile});
  }
  CloseHandle(s);
  return out;
}

bool SameName(const std::wstring& a, const wchar_t* b) { return lstrcmpiW(a.c_str(), b) == 0; }

// PIDs whose parent is `parent` (and, when `exe` is not null, whose image is `exe`).
std::vector<DWORD> ChildrenOf(DWORD parent, const wchar_t* exe) {
  std::vector<DWORD> out;
  for (const auto& p : Snapshot()) {
    if (p.parent == parent && (exe == nullptr || SameName(p.exe, exe))) out.push_back(p.pid);
  }
  return out;
}

bool HasPid(const std::vector<DWORD>& v, DWORD pid) {
  for (DWORD x : v) {
    if (x == pid) return true;
  }
  return false;
}

// Polls `cond` every 20 ms until it holds or `bound_ms` passes.
bool WaitFor(const std::function<bool()>& cond, int bound_ms) {
  const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(bound_ms);
  for (;;) {
    if (cond()) return true;
    if (std::chrono::steady_clock::now() >= end) return false;
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
  }
}

std::wstring ComSpec() {
  wchar_t buf[MAX_PATH];
  const DWORD n = GetEnvironmentVariableW(L"ComSpec", buf, MAX_PATH);
  if (n == 0 || n >= MAX_PATH) return L"C:\\Windows\\System32\\cmd.exe";
  return std::wstring(buf, n);
}

std::vector<HANDLE> g_seen;  // every cmd and ping the test found; ended at the end if still running

HANDLE Hold(DWORD pid) {
  HANDLE h = OpenProcess(SYNCHRONIZE | PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (h != nullptr) g_seen.push_back(h);
  return h;
}

std::unique_ptr<imp::ChildJob> StartCmd(const std::wstring& script, const fs::path& log, std::string* error) {
  return imp::ChildJob::Start(ComSpec(), {L"/d", L"/c", script}, g_dir, log, error);
}

bool Ended(const std::unique_ptr<imp::ChildJob>& j) {
  return WaitFor([&] { return !j->running(); }, 5000);
}

std::string ReadAll(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}

bool HasLine(const std::vector<std::string>& lines, const std::string& want) {
  for (const auto& l : lines) {
    if (l == want) return true;
  }
  return false;
}

// A started ping tree: the new cmd (a child of this process) and its ping.
struct Tree {
  DWORD cmd = 0, ping = 0;
  HANDLE cmd_h = nullptr, ping_h = nullptr;
};

Tree FindTree(const std::vector<DWORD>& cmds_before) {
  Tree t;
  WaitFor(
      [&] {
        for (DWORD pid : ChildrenOf(GetCurrentProcessId(), L"cmd.exe")) {
          if (!HasPid(cmds_before, pid)) {
            t.cmd = pid;
            return true;
          }
        }
        return false;
      },
      5000);
  if (t.cmd == 0) return t;
  WaitFor(
      [&] {
        const auto p = ChildrenOf(t.cmd, L"PING.EXE");
        if (p.empty()) return false;
        t.ping = p[0];
        return true;
      },
      5000);
  t.cmd_h = Hold(t.cmd);
  if (t.ping != 0) t.ping_h = Hold(t.ping);
  return t;
}

// The tree is gone: the cmd and ping handles are signalled and the snapshot holds no process whose parent is the
// cmd. The snapshot is polled under the same 5 s bound, because the console host Windows starts for cmd even with
// CREATE_NO_WINDOW (conhost.exe, a child of cmd) was seen in a snapshot taken a moment after the job emptied.
bool TreeEnded(const Tree& t) {
  const auto gone = [](HANDLE h) { return h != nullptr && WaitForSingleObject(h, 5000) == WAIT_OBJECT_0; };
  const bool cmd_gone = gone(t.cmd_h);
  const bool ping_gone = gone(t.ping_h);
  const bool no_children = WaitFor([&] { return ChildrenOf(t.cmd, nullptr).empty(); }, 5000);
  return cmd_gone && ping_gone && no_children;
}

const std::wstring kPing = L"ping -n 30 127.0.0.1";

void TestChildBasics() {
  Group("child_exit_code");
  std::string err;
  auto j = StartCmd(L"exit /b 7", g_dir / "exit.log", &err);
  CHECK(j != nullptr);
  if (j) {
    CHECK(j->log_path() == g_dir / "exit.log");
    CHECK(Ended(j));
    CHECK(j->exit_code() == 7);
    j->Kill();  // finished: does nothing
    CHECK(j->exit_code() == 7);
  }

  Group("child_stdout_stderr");
  j = StartCmd(L"echo hello-out& 1>&2 echo hello-err", g_dir / "out.log", &err);
  CHECK(j != nullptr);
  if (j) {
    CHECK(Ended(j));
    CHECK(j->exit_code() == 0);
    const auto lines = imp::LogTail(j->log_path()).ReadNewLines();
    CHECK(HasLine(lines, "hello-out"));
    CHECK(HasLine(lines, "hello-err"));
  }

  Group("child_stale_log");
  const std::string old = "@result ready C:" + NBs(1) + "old" + NBs(1) + "report.json\n";
  for (const char* name : {"stale.log", "stale-2.log"}) {
    std::ofstream(g_dir / name, std::ios::binary) << old;
  }
  j = StartCmd(L"echo @phase checking", g_dir / "stale.log", &err);
  CHECK(j != nullptr);
  if (j) {
    CHECK(j->log_path() != g_dir / "stale.log");
    CHECK(j->log_path() == g_dir / "stale-3.log");
    CHECK(Ended(j));
    const auto lines = imp::LogTail(j->log_path()).ReadNewLines();
    CHECK(HasLine(lines, "@phase checking"));
    bool any_result = false;
    for (const auto& l : lines) any_result = any_result || l.find("@result") != std::string::npos;
    CHECK(!any_result);
    CHECK(ReadAll(g_dir / "stale.log") == old);
  }

  Group("child_log_names_used_up");
  std::ofstream(g_dir / "full.log", std::ios::binary) << old;
  for (int i = 2; i <= 99; ++i) std::ofstream(g_dir / ("full-" + std::to_string(i) + ".log"), std::ios::binary) << old;
  err.clear();
  j = StartCmd(L"exit /b 0", g_dir / "full.log", &err);
  CHECK(j == nullptr);
  CHECK(err.find("full-99.log") != std::string::npos);

  Group("child_refusals");
  err.clear();
  j = imp::ChildJob::Start(L"C:\\a\"b.exe", {}, g_dir, g_dir / "quote.log", &err);
  CHECK(j == nullptr);
  CHECK(err.find("quote") != std::string::npos);
  CHECK(!fs::exists(g_dir / "quote.log"));
  err.clear();
  j = imp::ChildJob::Start(g_dir / "no-such.exe", {}, g_dir, g_dir / "missing.log", &err);
  CHECK(j == nullptr);
  CHECK(err.find("cannot start") != std::string::npos);
  err.clear();
  j = StartCmd(L"exit /b 0", g_dir / "no-such-folder" / "x.log", &err);
  CHECK(j == nullptr);
  CHECK(err.find("cannot create the log") != std::string::npos);
}

void TestChildRejectCfg() {
  Group("child_reject_cfg");
  // Windows cmd.exe (%ComSpec%) is compiled with /GUARD:CF, so reject_cfg=true must refuse it while still suspended.
  std::string err;
  const auto before = ChildrenOf(GetCurrentProcessId(), L"cmd.exe");
  const fs::path log = g_dir / "cfg_reject.log";
  auto j = imp::ChildJob::Start(ComSpec(), {L"/d", L"/c", L"echo should_not_run"}, g_dir, log, &err,
                                /*reject_cfg=*/true);
  CHECK(j == nullptr);
  CHECK(err.find("Control Flow Guard (CFG)") != std::string::npos);
  CHECK(err.find("Exploit protection") != std::string::npos);
  CHECK(ReadAll(log).empty());
  CHECK(ChildrenOf(GetCurrentProcessId(), L"cmd.exe") == before);
}

void TestChildKill() {
  Group("child_kill");
  std::string err;
  const auto before = ChildrenOf(GetCurrentProcessId(), L"cmd.exe");
  auto j = StartCmd(kPing, g_dir / "kill.log", &err);
  CHECK(j != nullptr);
  if (!j) return;
  const Tree t = FindTree(before);
  CHECK(t.cmd != 0 && t.ping != 0);
  CHECK(j->running());
  // The started process runs at normal priority, read through the PID the test found.
  CHECK(t.cmd_h != nullptr && GetPriorityClass(t.cmd_h) == NORMAL_PRIORITY_CLASS);
  CHECK(j->exit_code() == -1);
  CHECK(j->active_processes() >= 2);
  j->Kill();
  CHECK(WaitFor([&] { return j->active_processes() == 0; }, 5000));
  CHECK(TreeEnded(t));
  CHECK(!HasPid(ChildrenOf(GetCurrentProcessId(), nullptr), t.cmd));
  CHECK(Ended(j));
  CHECK(unsigned(j->exit_code()) == imp::kKilledExitCode);
  j->Kill();  // already killed: does nothing
  CHECK(unsigned(j->exit_code()) == imp::kKilledExitCode);
}

void TestChildDestructor() {
  Group("child_destructor");
  std::string err;
  const auto before = ChildrenOf(GetCurrentProcessId(), L"cmd.exe");
  auto j = StartCmd(kPing, g_dir / "dtor.log", &err);
  CHECK(j != nullptr);
  if (!j) return;
  const Tree t = FindTree(before);
  CHECK(t.ping_h != nullptr);
  j.reset();
  CHECK(t.ping_h != nullptr && WaitForSingleObject(t.ping_h, 5000) == WAIT_OBJECT_0);
  CHECK(TreeEnded(t));
}

void TestChildHandleList() {
  Group("child_handle_list");
  const fs::path scratch = g_dir / "locked.bin";
  SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
  HANDLE mine = CreateFileW(scratch.c_str(), GENERIC_WRITE, 0, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  CHECK(mine != INVALID_HANDLE_VALUE);
  std::string err;
  const auto before = ChildrenOf(GetCurrentProcessId(), L"cmd.exe");
  auto j = StartCmd(kPing, g_dir / "inherit.log", &err);
  CHECK(j != nullptr);
  if (mine != INVALID_HANDLE_VALUE) CloseHandle(mine);
  if (!j) return;
  const Tree t = FindTree(before);
  CHECK(t.ping != 0);
  HANDLE again = CreateFileW(scratch.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  CHECK(again != INVALID_HANDLE_VALUE);
  if (again != INVALID_HANDLE_VALUE) CloseHandle(again);
  CHECK(j->running());
  j->Kill();
  CHECK(WaitFor([&] { return j->active_processes() == 0; }, 5000));
  CHECK(TreeEnded(t));
}

void EndSurvivors() {
  int ended = 0;
  for (HANDLE h : g_seen) {
    if (WaitForSingleObject(h, 0) == WAIT_TIMEOUT) {
      TerminateProcess(h, 1);
      ++ended;
    }
    CloseHandle(h);
  }
  if (ended != 0) std::printf("note: ended %d leftover process(es)\n", ended);
}
#endif

#if defined(_WIN32)
void TestLowPriority() {
  Group("child_low_priority");
  std::string err;
  const auto before = ChildrenOf(GetCurrentProcessId(), L"cmd.exe");
  auto j = imp::ChildJob::Start(ComSpec(), {L"/d", L"/c", kPing}, g_dir, g_dir / "low.log", &err, false, true);
  CHECK(j != nullptr);
  if (!j) return;
  const Tree t = FindTree(before);
  CHECK(t.cmd_h != nullptr && GetPriorityClass(t.cmd_h) == BELOW_NORMAL_PRIORITY_CLASS);
  CHECK(t.ping_h != nullptr && GetPriorityClass(t.ping_h) == BELOW_NORMAL_PRIORITY_CLASS);  // what it starts too
  j->Kill();
  CHECK(WaitFor([&] { return j->active_processes() == 0; }, 5000));
}
#endif

#if !defined(_WIN32)
template <typename Fn>
bool Within5s(Fn&& fn) {
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
  while (!fn()) {
    if (std::chrono::steady_clock::now() > deadline) return false;
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  return true;
}
char StateOf(pid_t pid) {  // 'S', 'Z', ...; 0: there is no such process
  std::ifstream in("/proc/" + std::to_string(pid) + "/stat");
  std::string line;
  std::getline(in, line);
  const size_t end = line.rfind(')');
  return end == line.npos ? char(0) : line[end + 2];
}

void TestTwoThreads() {
  Group("child_two_threads: one asks whether it runs, the other one kills it, and no signal goes to a number that is free again");
  std::string err;
  const int nobody = g_kills_of_nobody, blocked = g_waits_that_block;
  g_linger_ms = 3;
  int own_end = 0, killed = 0;
  for (int i = 0; i < 60; ++i) {
    // short enough to end by itself in some rounds, and long enough to be killed in others
    auto j = imp::ChildJob::Start("/bin/sh", {L"-c", i % 2 ? L"exit 7" : L"sleep 0.01; exit 7"}, g_dir, g_dir / ("two" + std::to_string(i) + ".log"), &err);
    CHECK(j != nullptr);
    if (!j) continue;
    std::atomic<bool> ended{false};
    std::thread other([&] {
      if (i % 3) std::this_thread::sleep_for(std::chrono::milliseconds(i % 5));
      while (!ended) j->Kill();
    });
    CHECK(Within5s([&] { return !j->running(); }));
    ended = true;
    other.join();
    const int code = j->exit_code();
    CHECK(code == 7 || code == 128 + SIGKILL);
    ++(code == 7 ? own_end : killed);
  }
  g_linger_ms = 0;
  std::printf("  ended by themselves %d, killed %d\n", own_end, killed);
  CHECK(killed > 0);
  CHECK(g_kills_of_nobody == nobody);
  CHECK(g_waits_that_block == blocked);  // whoever holds the lock never waits for a child

  // killed after its end, before anybody has asked
  auto j = imp::ChildJob::Start("/bin/sh", {L"-c", L"exit 7"}, g_dir, g_dir / "late.log", &err);
  CHECK(j != nullptr);
  if (!j) return;
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  j->Kill();
  j->Kill();
  CHECK(!j->running() && j->exit_code() == 7);
  j->Kill();
  CHECK(g_kills_of_nobody == nobody);
}

// A process of the test's own in the group of a child that has ended.
pid_t Join(pid_t group, bool only_a_thread) {
  const pid_t pid = ::fork();
  if (pid != 0) {
    ::setpgid(pid, group);
    return pid;
  }
  ::setpgid(0, group);
  if (only_a_thread) {  // its first thread ends, another one goes on: the system shows it as a zombie though it still has its files
    std::thread([] { std::this_thread::sleep_for(std::chrono::seconds(30)); }).detach();
    ::pthread_exit(nullptr);
  }
  ::sleep(30);
  ::_exit(0);
}

// Whether this process has ended. One that nobody has reaped yet has ended too.
bool Ended(pid_t pid) {
  const char state = StateOf(pid);
  return state == 0 || state == 'Z';
}

// The numbers that a child wrote on one line into its log.
std::vector<pid_t> Numbers(const fs::path& log, size_t count) {
  std::vector<pid_t> out;
  Within5s([&] {
    out.clear();
    std::ifstream in(log);
    std::string line;
    std::getline(in, line);
    if (in.eof()) return false;  // not all of the line yet
    std::istringstream words(line);
    for (pid_t pid = 0; words >> pid;) out.push_back(pid);
    return out.size() == count;
  });
  CHECK(out.size() == count);
  out.resize(count);
  return out;
}

void TestChildEndIgnored() {
  Group("child_end_ignored: whoever started the game had it ignore the ends of children");
  std::string err;
  const int nobody = g_kills_of_nobody;
  struct sigaction before {};
  ::sigaction(SIGCHLD, nullptr, &before);
  for (const bool by_flag : {false, true}) {
    struct sigaction ignore {};
    ignore.sa_handler = by_flag ? SIG_DFL : SIG_IGN;
    ignore.sa_flags = by_flag ? SA_NOCLDWAIT : 0;
    ::sigaction(SIGCHLD, &ignore, nullptr);
    auto j = imp::ChildJob::Start("/bin/sh", {L"-c", L"exit 7"}, g_dir, g_dir / "ignored.log", &err);
    CHECK(j != nullptr);
    if (!j) continue;
    CHECK(Within5s([&] { return !j->running(); }));
    CHECK(j->exit_code() == 7);
  }
  // the child would inherit it, and lose the ends of its own children
  ::signal(SIGCHLD, SIG_IGN);
  auto own = imp::ChildJob::Start("/bin/grep", {L"SigIgn", L"/proc/self/status"}, g_dir, g_dir / "inherited.log", &err);
  CHECK(own != nullptr && Within5s([&] { return !own->running(); }));
  if (own) {
    const auto lines = imp::LogTail(own->log_path()).ReadNewLines();
    CHECK(lines.size() == 1 && !(std::strtoull(lines[0].substr(lines[0].find(':') + 1).c_str(), nullptr, 16) >> (SIGCHLD - 1) & 1));
  }
  // somebody in the game does it later: the system reaps the child, and its number is free. What it left ends all the same
  auto late = imp::ChildJob::Start("/bin/sh", {L"-c", L"sleep 30 & echo $$ $!; sleep 0.2; exit 7"}, g_dir, g_dir / "ignored_late.log", &err);
  ::signal(SIGCHLD, SIG_IGN);
  CHECK(late != nullptr);
  if (late) {
    const std::vector<pid_t> pids = Numbers(late->log_path(), 2);
    CHECK(Within5s([&] { return StateOf(pids[0]) == 0; }));
    CHECK(StateOf(pids[1]) == 'S');
    CHECK(!late->running() && late->exit_code() == -1);
    late->Kill();
    CHECK(Within5s([&] { return Ended(pids[1]); }));
    CHECK(Within5s([&] { return late->active_processes() == 0; }));
  }
  ::sigaction(SIGCHLD, &before, nullptr);
  CHECK(g_kills_of_nobody == nobody);
}

void TestLookThatFails() {
  Group("child_look_that_fails: what cannot be looked at counts as still there");
  std::string err;
  auto j = imp::ChildJob::Start("/bin/sh", {L"-c", L"exit 7"}, g_dir, g_dir / "look.log", &err);
  CHECK(j != nullptr);
  if (!j) return;
  CHECK(Within5s([&] { return !j->running(); }));
  g_look_error = EPERM;
  CHECK(j->active_processes() == 1);
  g_look_error = 0;
  CHECK(Within5s([&] { return j->active_processes() == 0; }));

  // no file number is left for the look at a process
  auto k = imp::ChildJob::Start("/bin/sh", {L"-c", L"echo $$; exec sleep 0.3"}, g_dir, g_dir / "numbers.log", &err);
  CHECK(k != nullptr);
  if (!k) return;
  const pid_t group = Numbers(k->log_path(), 1)[0];
  const pid_t member = Join(group, false);
  CHECK(Within5s([&] { return ::getpgid(member) == group; }));
  CHECK(Within5s([&] { return StateOf(group) == 'Z'; }));
  CHECK(!k->running());  // this ends `member` too. While it is not reaped, another one can join its group
  const pid_t stays = Join(group, false);
  CHECK(Within5s([&] { return ::getpgid(stays) == group; }));
  rlimit limit{};
  ::getrlimit(RLIMIT_NOFILE, &limit);
  const int free_number = ::dup(STDIN_FILENO);
  ::close(free_number);
  rlimit one = limit;
  one.rlim_cur = rlim_t(free_number) + 1;  // for the list of the processes, and none for a process of it
  ::setrlimit(RLIMIT_NOFILE, &one);
  const int seen = k->active_processes();
  ::setrlimit(RLIMIT_NOFILE, &limit);
  CHECK(seen == 1);
  ::syscall(SYS_kill, stays, SIGKILL);
  int status = 0;
  ::waitpid(stays, &status, 0);
  ::waitpid(member, &status, 0);
  CHECK(Within5s([&] { return k->active_processes() == 0; }));
}

// The other half of TestGameDies: a game with an importer, which has started a program of its own.
int RunAsGame(const fs::path& log) {
  std::string err;
  std::unique_ptr<imp::ChildJob> job;
  // the thread that starts it ends at once, as the upscaling's does
  std::thread([&] { job = imp::ChildJob::Start("/bin/sh", {L"-c", L"sleep 30 & echo $$ $!; wait"}, log.parent_path(), log, &err); }).join();
  ::sleep(30);
  return job ? 0 : 1;
}

void TestGameDies() {
  Group("child_game_dies: what the game has started ends with it, however it ends, and not with the thread that started it");
  for (const int signal : {SIGKILL, SIGSEGV, SIGTERM}) {
    const fs::path log = g_dir / ("dies" + std::to_string(signal) + ".log");
    const pid_t game = ::fork();
    if (game == 0) {
      const rlimit none{};
      ::setrlimit(RLIMIT_CORE, &none);
      ::execl("/proc/self/exe", "doa4", "--as-game", log.c_str(), nullptr);
      ::_exit(127);
    }
    const std::vector<pid_t> pids = Numbers(log, 2);
    if (pids[0] == 0) return;
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    CHECK(StateOf(pids[0]) == 'S' && StateOf(pids[1]) == 'S');  // the thread has ended long ago
    ::syscall(SYS_kill, game, signal);
    int status = 0;
    CHECK(::waitpid(game, &status, 0) == game && WIFSIGNALED(status) && WTERMSIG(status) == signal);
    CHECK(Within5s([&] { return Ended(pids[0]) && Ended(pids[1]); }));
    for (const pid_t pid : pids) {
      if (!Ended(pid)) ::syscall(SYS_kill, pid, SIGKILL);
    }
  }
}

void TestWhatItStarted() {
  Group("child_what_it_started: active_processes is 0 when nothing of the group is left that still has anything");
  std::string err;
  CHECK(::prctl(PR_SET_CHILD_SUBREAPER, 1) == 0);  // the test adopts what the child leaves, and reaps it when it wants to
  const int nobody = g_kills_of_nobody;
  auto j = imp::ChildJob::Start("/bin/sh", {L"-c", L"sleep 30 & echo $$; echo $!"}, g_dir, g_dir / "left.log", &err);
  CHECK(j != nullptr);
  if (!j) return;
  CHECK(j->active_processes() > 0);
  imp::LogTail tail(j->log_path());
  std::vector<std::string> lines;
  CHECK(Within5s([&] {
    for (const std::string& line : tail.ReadNewLines()) lines.push_back(line);
    return lines.size() == 2;
  }));
  CHECK(lines.size() == 2);
  if (lines.size() != 2) return;
  const pid_t group = std::atoi(lines[0].c_str()), left = std::atoi(lines[1].c_str());
  CHECK(Within5s([&] { return StateOf(group) == 'Z'; }));
  CHECK(StateOf(left) == 'S' && ::getpgid(left) == group);
  CHECK(!j->running());  // and what it left is ended with this
  CHECK(StateOf(group) == 0);
  CHECK(Within5s([&] { return StateOf(left) == 'Z'; }));
  // `left` waits to be reaped and keeps the group alive. Two in turn join it, as stand-ins for one that takes long to end.
  for (const bool only_a_thread : {false, true}) {
    const pid_t late = Join(group, only_a_thread);
    CHECK(Within5s([&] { return ::getpgid(late) == group && StateOf(late) == (only_a_thread ? 'Z' : 'S'); }));
    CHECK(j->active_processes() > 0);
    CHECK(!j->running() && j->exit_code() == 0);
    ::syscall(SYS_kill, late, SIGKILL);
    int status = 0;
    CHECK(::waitpid(late, &status, 0) == late);
  }
  CHECK(StateOf(left) == 'Z' && j->active_processes() == 0);  // nobody has reaped it yet, but it has nothing any more
  const pid_t stranger = Join(group, false);  // from here on the number may be another program's
  CHECK(Within5s([&] { return ::getpgid(stranger) == group; }));
  CHECK(j->active_processes() == 0);
  j->Kill();
  CHECK(Within5s([&] { return StateOf(stranger) == 'S'; }));
  ::syscall(SYS_kill, stranger, SIGKILL);
  int status = 0;
  CHECK(::waitpid(stranger, &status, 0) == stranger && ::waitpid(left, &status, 0) == left);
  CHECK(j->active_processes() == 0);
  CHECK(g_kills_of_nobody == nobody);
  ::prctl(PR_SET_CHILD_SUBREAPER, 0);
}
#endif

void TestChild() {
#if defined(_WIN32)
  TestChildBasics();
  TestChildRejectCfg();
  TestChildKill();
  TestLowPriority();
  TestChildDestructor();
  TestChildHandleList();
  EndSurvivors();
#else
  Group("child_posix");
  std::string err;
  auto j = imp::ChildJob::Start("/bin/sh", {L"-c", L"echo hello_posix; exit 7"}, g_dir, g_dir / "x.log", &err);
  CHECK(j != nullptr);
  if (j) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (j->running() && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    CHECK(!j->running());
    CHECK(j->exit_code() == 7);
    imp::LogTail tail(j->log_path());
    const auto lines = tail.ReadNewLines();
    CHECK(lines.size() == 1 && lines[0] == "hello_posix");
  }
  for (const bool low : {false, true}) {
    auto nice = imp::ChildJob::Start("/bin/sh", {L"-c", L"nice"}, g_dir, g_dir / "nice.log", &err, false, low);
    CHECK(nice != nullptr);
    if (!nice) continue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (nice->running() && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    const auto lines = imp::LogTail(nice->log_path()).ReadNewLines();
    CHECK(lines.size() == 1 && lines[0] == std::to_string(std::min(19, ::getpriority(PRIO_PROCESS, 0) + (low ? 10 : 0))));
  }
  // Kill stops a long-running child process group cleanly.
  auto sleeper = imp::ChildJob::Start("/bin/sh", {L"-c", L"sleep 30"}, g_dir, g_dir / "x.log", &err);
  CHECK(sleeper != nullptr);
  if (sleeper) {
    CHECK(sleeper->running());
    CHECK(sleeper->log_path().filename() == "x-2.log");
    sleeper->Kill();
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (sleeper->running() && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    CHECK(!sleeper->running());
  }
  TestTwoThreads();
  TestWhatItStarted();
  TestChildEndIgnored();
  TestLookThatFails();
  TestGameDies();
#endif
}

}  // namespace

int main(int argc, char** argv) {
#if !defined(_WIN32)
  if (argc == 3 && std::string(argv[1]) == "--as-game") return RunAsGame(argv[2]);
#endif
  (void)argc, (void)argv;
  const auto stamp = std::chrono::system_clock::now().time_since_epoch().count();
  g_dir = fs::temp_directory_path() / "doa4_doa2u_import_runner_test" / ("data-" + std::to_string(stamp));
  std::error_code ec;
  fs::create_directories(g_dir, ec);
  if (ec) {
    std::printf("FAIL cannot make the data folder\n");
    std::printf("FAILED: %d checks, %d failures\n", g_checks, 1);
    return 1;
  }
  TestParse();
  TestQuote();
  TestCommandLine();
  TestLogTail();
  TestChild();
  fs::remove_all(g_dir, ec);  // only this run's folder
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
