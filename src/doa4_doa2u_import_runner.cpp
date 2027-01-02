// The DOA2U one-pick import's child-process runner. See doa4_doa2u_import_runner.h.

#include "doa4_doa2u_import_runner.h"

#include <cstdio>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <fstream>
#include <signal.h>
#include <sstream>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "doa4_utf8.h"
#endif

namespace doa4::doa2u_import {

namespace {

// A word or code of the @ grammar: one or more of a-z, 0-9 and '-'.
bool IsWord(std::string_view s) {
  if (s.empty()) return false;
  for (char c : s) {
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-')) return false;
  }
  return true;
}

// A count of @progress: 1 to 9 decimal digits.
bool ParseCount(std::string_view s, int* out) {
  if (s.empty() || s.size() > 9) return false;
  int v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return false;
    v = v * 10 + (c - '0');
  }
  *out = v;
  return true;
}

}  // namespace

std::optional<AtLine> ParseAtLine(std::string_view line) {
  if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
  if (line.empty() || line.front() != '@') return std::nullopt;
  line.remove_prefix(1);
  const size_t sp = line.find(' ');
  const std::string_view word = line.substr(0, sp);
  const std::string_view rest = sp == std::string_view::npos ? std::string_view() : line.substr(sp + 1);
  AtLine out{AtLine::kOther, std::string(word), std::string(rest)};
  if (sp == std::string_view::npos) return out;  // no field

  if (word == "phase") {
    if (IsWord(rest)) out = AtLine{AtLine::kPhase, std::string(rest), {}};
  } else if (word == "progress") {
    const size_t sp2 = rest.find(' ');
    int done = 0, total = 0;
    if (sp2 != std::string_view::npos && ParseCount(rest.substr(0, sp2), &done) &&
        ParseCount(rest.substr(sp2 + 1), &total)) {
      out = AtLine{AtLine::kProgress, {}, {}, done, total};
    }
  } else if (word == "result" || word == "refused") {
    const size_t sp2 = rest.find(' ');
    if (sp2 != std::string_view::npos) {
      const std::string_view first = rest.substr(0, sp2);
      const std::string_view text = rest.substr(sp2 + 1);
      if (word == "result" && (first == "ready" || first == "failed") && !text.empty()) {
        out = AtLine{AtLine::kResult, std::string(first), std::string(text)};
      } else if (word == "refused" && IsWord(first)) {
        out = AtLine{AtLine::kRefused, std::string(first), std::string(text)};
      }
    }
  }
  return out;
}

std::wstring QuoteArg(std::wstring_view arg) {
  if (!arg.empty() && arg.find_first_of(L" \t\n\v\"") == std::wstring_view::npos) return std::wstring(arg);
  std::wstring out = L"\"";
  size_t backslashes = 0;
  for (wchar_t c : arg) {
    if (c == L'\\') {
      ++backslashes;
      continue;
    }
    if (c == L'"') {
      out.append(backslashes * 2 + 1, L'\\');
    } else {
      out.append(backslashes, L'\\');
    }
    backslashes = 0;
    out.push_back(c);
  }
  out.append(backslashes * 2, L'\\');
  out.push_back(L'"');
  return out;
}

std::wstring BuildCommandLine(const std::vector<std::wstring>& argv) {
  if (argv.empty() || argv[0].find(L'"') != std::wstring::npos) return std::wstring();
  std::wstring out = L"\"" + argv[0] + L"\"";
  for (size_t i = 1; i < argv.size(); ++i) {
    out.push_back(L' ');
    out += QuoteArg(argv[i]);
  }
  return out;
}

LogTail::LogTail(std::filesystem::path path) : path_(std::move(path)) {}

std::vector<std::string> LogTail::ReadNewLines() {
  std::string fresh;
#if defined(_WIN32)
  HANDLE f = CreateFileW(path_.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (f == INVALID_HANDLE_VALUE) return {};
  LARGE_INTEGER at;
  at.QuadPart = static_cast<LONGLONG>(offset_);
  if (SetFilePointerEx(f, at, nullptr, FILE_BEGIN)) {
    char buf[65536];
    DWORD got = 0;
    while (ReadFile(f, buf, sizeof(buf), &got, nullptr) && got != 0) fresh.append(buf, got);
  }
  CloseHandle(f);
#else
  std::ifstream f(path_, std::ios::binary);
  if (!f) return {};
  f.seekg(static_cast<std::streamoff>(offset_));
  if (f) {
    char buf[65536];
    while (f.read(buf, sizeof(buf)) || f.gcount() > 0) fresh.append(buf, static_cast<size_t>(f.gcount()));
  }
#endif
  offset_ += fresh.size();
  partial_ += fresh;
  std::vector<std::string> lines;
  size_t start = 0;
  for (size_t lf = partial_.find('\n'); lf != std::string::npos; lf = partial_.find('\n', start)) {
    size_t end = lf;
    if (end > start && partial_[end - 1] == '\r') --end;
    lines.emplace_back(partial_, start, end - start);
    start = lf + 1;
  }
  partial_.erase(0, start);
  return lines;
}

const std::filesystem::path& ChildJob::log_path() const { return log_path_; }

#if defined(_WIN32)

namespace {

std::string Utf8(const std::filesystem::path& p) {
  const std::u8string s = p.u8string();
  return std::string(s.begin(), s.end());
}

std::string WinError(const char* what, DWORD code) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), " (Windows error %lu)", static_cast<unsigned long>(code));
  return std::string(what) + buf;
}

void Close(HANDLE& h) {
  if (h != nullptr && h != INVALID_HANDLE_VALUE) CloseHandle(h);
  h = nullptr;
}

// Creates the log with CREATE_NEW, taking <stem>-2<ext> ... <stem>-99<ext> on a clash. The handle is inheritable.
HANDLE CreateLog(const std::filesystem::path& log, std::filesystem::path* created, std::string* error) {
  SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
  std::filesystem::path name = log;
  for (int n = 1; n <= 99; ++n) {
    if (n > 1) {
      name = log;
      name.replace_filename(log.stem().wstring() + L"-" + std::to_wstring(n) + log.extension().wstring());
    }
    HANDLE h = CreateFileW(name.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, &sa,
                           CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
      *created = name;
      return h;
    }
    const DWORD code = GetLastError();
    if (code != ERROR_FILE_EXISTS) {
      *error = WinError(("cannot create the log " + Utf8(name)).c_str(), code);
      return INVALID_HANDLE_VALUE;
    }
  }
  *error = "the log names " + Utf8(log) + " to " + Utf8(name) + " all exist";
  return INVALID_HANDLE_VALUE;
}

}  // namespace

std::unique_ptr<ChildJob> ChildJob::Start(const std::filesystem::path& exe, const std::vector<std::wstring>& args,
                                          const std::filesystem::path& cwd, const std::filesystem::path& log,
                                          std::string* error, bool reject_cfg, bool low_priority) {
  std::string scratch;
  std::string& err = error != nullptr ? *error : scratch;
  std::vector<std::wstring> argv;
  argv.reserve(args.size() + 1);
  argv.push_back(exe.wstring());
  argv.insert(argv.end(), args.begin(), args.end());
  std::wstring cmdline = BuildCommandLine(argv);
  if (cmdline.empty()) {
    err = "the program path holds a quote, which a command line cannot carry: " + Utf8(exe);
    return nullptr;
  }

  std::unique_ptr<ChildJob> job(new ChildJob());
  HANDLE log_h = CreateLog(log, &job->log_path_, &err);
  if (log_h == INVALID_HANDLE_VALUE) return nullptr;
  SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
  HANDLE nul_h = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING,
                             FILE_ATTRIBUTE_NORMAL, nullptr);
  if (nul_h == INVALID_HANDLE_VALUE) {
    err = WinError("cannot open the NUL device", GetLastError());
    Close(log_h);
    return nullptr;
  }

  HANDLE job_h = CreateJobObjectW(nullptr, nullptr);
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
  limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
  if (job_h == nullptr ||
      !SetInformationJobObject(job_h, JobObjectExtendedLimitInformation, &limits, sizeof(limits))) {
    err = WinError("cannot create the job object", GetLastError());
    Close(job_h);
    Close(nul_h);
    Close(log_h);
    return nullptr;
  }
  job->job_ = job_h;  // closed by the destructor from here on

  // Only the log and NUL handles are inherited.
  HANDLE inherit[2] = {log_h, nul_h};
  SIZE_T attr_size = 0;
  InitializeProcThreadAttributeList(nullptr, 1, 0, &attr_size);
  std::vector<unsigned char> attr_buf(attr_size);
  auto* attrs = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attr_buf.data());
  if (!InitializeProcThreadAttributeList(attrs, 1, 0, &attr_size)) {
    err = WinError("cannot set up the inherited handles", GetLastError());
    Close(nul_h);
    Close(log_h);
    return nullptr;
  }
  if (!UpdateProcThreadAttribute(attrs, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit, sizeof(inherit), nullptr,
                                 nullptr)) {
    err = WinError("cannot set up the inherited handles", GetLastError());
    DeleteProcThreadAttributeList(attrs);
    Close(nul_h);
    Close(log_h);
    return nullptr;
  }

  STARTUPINFOEXW si{};
  si.StartupInfo.cb = sizeof(si);
  si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
  si.StartupInfo.hStdInput = nul_h;
  si.StartupInfo.hStdOutput = log_h;
  si.StartupInfo.hStdError = log_h;
  si.lpAttributeList = attrs;
  PROCESS_INFORMATION pi{};
  const std::wstring dir = cwd.wstring();
  const BOOL started =
      CreateProcessW(exe.c_str(), cmdline.data(), nullptr, nullptr, TRUE,
                     CREATE_NO_WINDOW | (low_priority ? BELOW_NORMAL_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS) | CREATE_SUSPENDED |
                         EXTENDED_STARTUPINFO_PRESENT,
                     nullptr, dir.empty() ? nullptr : dir.c_str(), &si.StartupInfo, &pi);
  const DWORD start_error = GetLastError();
  DeleteProcThreadAttributeList(attrs);
  Close(nul_h);
  Close(log_h);
  if (!started) {
    err = WinError(("cannot start " + Utf8(exe)).c_str(), start_error);
    return nullptr;
  }
  if (reject_cfg) {
    PROCESS_MITIGATION_CONTROL_FLOW_GUARD_POLICY cfg{};
    if (GetProcessMitigationPolicy(pi.hProcess, ProcessControlFlowGuardPolicy, &cfg, sizeof(cfg)) &&
        cfg.EnableControlFlowGuard) {
      err = "Windows Control Flow Guard (CFG) is enabled for " + Utf8(exe) +
            ", which conflicts with the importer's emulator; turn CFG off for this python.exe in Windows Security "
            "(Exploit protection -> Program settings)";
      TerminateProcess(pi.hProcess, kKilledExitCode);
      CloseHandle(pi.hThread);
      CloseHandle(pi.hProcess);
      return nullptr;
    }
  }
  if (!AssignProcessToJobObject(job_h, pi.hProcess)) {
    err = WinError("cannot put the child in its job object", GetLastError());
    TerminateProcess(pi.hProcess, kKilledExitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return nullptr;
  }
  if (ResumeThread(pi.hThread) == static_cast<DWORD>(-1)) {
    err = WinError("cannot resume the child", GetLastError());
    TerminateJobObject(job_h, kKilledExitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return nullptr;  // the destructor closes the job
  }
  job->process_ = pi.hProcess;
  CloseHandle(pi.hThread);
  return job;
}

ChildJob::~ChildJob() {
  if (process_ != nullptr) CloseHandle(process_);
  if (job_ != nullptr) CloseHandle(job_);  // KILL_ON_JOB_CLOSE: ends the whole tree
}

bool ChildJob::running() const { return process_ != nullptr && WaitForSingleObject(process_, 0) == WAIT_TIMEOUT; }

int ChildJob::exit_code() const {
  DWORD code = 0;
  if (process_ == nullptr || running() || !GetExitCodeProcess(process_, &code)) return -1;
  return static_cast<int>(code);
}

void ChildJob::Kill() {
  if (job_ != nullptr && active_processes() != 0) TerminateJobObject(job_, kKilledExitCode);
}

int ChildJob::active_processes() const {
  JOBOBJECT_BASIC_ACCOUNTING_INFORMATION info{};
  if (job_ == nullptr ||
      !QueryInformationJobObject(job_, JobObjectBasicAccountingInformation, &info, sizeof(info), nullptr)) {
    return -1;
  }
  return static_cast<int>(info.ActiveProcesses);
}

#else  // POSIX (Linux)

namespace {

int CreateLogPosix(const std::filesystem::path& log, std::filesystem::path* created, std::string* error) {
  std::filesystem::path name = log;
  for (int n = 1; n <= 99; ++n) {
    if (n > 1) {
      name = log;
      name.replace_filename(doa4::Utf8(log.stem()) + "-" + std::to_string(n) + doa4::Utf8(log.extension()));
    }
    const std::string p = doa4::Utf8(name);
    const int fd = ::open(p.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0644);
    if (fd >= 0) {
      *created = name;
      return fd;
    }
    if (errno != EEXIST) {
      *error = "cannot create the log " + p + " (" + std::strerror(errno) + ")";
      return -1;
    }
  }
  *error = "the log names " + doa4::Utf8(log) + " to " + doa4::Utf8(name) + " all exist";
  return -1;
}

// Locale-independent UTF-32/UTF-16 std::wstring -> UTF-8 encoder (safe under LC_ALL=C/POSIX).
std::string WideToUtf8(const std::wstring& w) {
  std::string out;
  out.reserve(w.size());
  for (wchar_t ch : w) {
    uint32_t cp = static_cast<uint32_t>(ch);
    if (cp <= 0x7Fu) {
      out.push_back(static_cast<char>(cp));
    } else if (cp <= 0x7FFu) {
      out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
      out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else if (cp <= 0xFFFFu) {
      out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
      out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
      out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else if (cp <= 0x10FFFFu) {
      out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
      out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
      out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
      out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else {
      out.append("\xEF\xBF\xBD");
    }
  }
  return out;
}

// Whether a process of the group still has anything. One that has ended and was not reaped by who adopted it has not, but it can stay
// for ever in a container whose first process reaps nobody. It is a zombie with one thread: with more, only its first one has ended.
// What cannot be looked at counts as still there.
bool GroupLeft(pid_t group) {
  if (::kill(-group, 0) != 0) return errno != ESRCH;
  std::error_code ec;
  std::filesystem::directory_iterator it("/proc", ec);
  if (ec) return true;
  for (const std::filesystem::directory_iterator end; !ec && it != end; it.increment(ec)) {
    const std::string name = it->path().filename().string();
    if (name.find_first_not_of("0123456789") != name.npos) continue;
    std::string text(1024, 0);
    ssize_t got = -1;
    const int in = ::open((it->path() / "stat").c_str(), O_RDONLY | O_CLOEXEC);
    if (in >= 0) got = ::read(in, text.data(), text.size());  // the system writes it in one piece
    const int error = errno;
    if (in >= 0) ::close(in);
    if (got < 0 && (error == ENOENT || error == ESRCH)) continue;  // it has just ended
    text.resize(got < 0 ? 0 : size_t(got));
    // "<pid> (<name>) <state> <parent> <group> ...", the number of threads is the 20th field; the name can hold anything
    const size_t close = text.rfind(')');
    if (close == text.npos) return true;
    std::istringstream fields(text.substr(close + 1));
    std::string state, skipped;
    long parent = 0, of_group = 0, threads = 0;
    fields >> state >> parent >> of_group;
    for (int i = 6; i < 20; ++i) fields >> skipped;
    if (fields >> threads && of_group == group && !((state == "Z" && threads <= 1) || state == "X")) return true;
  }
  return bool(ec);  // the list broke off: not known, so not gone
}

void HearChildrenEnd() {
  struct sigaction now {};
  if (::sigaction(SIGCHLD, nullptr, &now) != 0) return;
  const bool ignored = !(now.sa_flags & SA_SIGINFO) && now.sa_handler == SIG_IGN;
  if (!ignored && !(now.sa_flags & SA_NOCLDWAIT)) return;
  if (ignored) now.sa_handler = SIG_DFL;
  now.sa_flags &= ~SA_NOCLDWAIT;
  (void)::sigaction(SIGCHLD, &now, nullptr);
}

// In the forked child, after it has its group: a process of that group which ends the whole group when `lifeline` does, and so when the
// game is gone. PR_SET_PDEATHSIG would follow the thread that started the child, and would not reach what the child starts. Without
// /bin/sh nothing ends with the game, as before. vfork, since the pages of the game are many; only calls on numbers follow it.
void StartWatcher(int lifeline) {
  static char name[] = "sh", option[] = "-c", script[] = "read x; kill -KILL 0";
  static char* const argv[] = {name, option, script, nullptr};
  if (::vfork() != 0) return;
  const int nul = ::open("/dev/null", O_WRONLY | O_CLOEXEC);
  if (nul >= 0 && ::dup2(lifeline, STDIN_FILENO) >= 0 && ::dup2(nul, STDOUT_FILENO) >= 0 && ::dup2(nul, STDERR_FILENO) >= 0) {
    ::execv("/bin/sh", argv);
  }
  ::_exit(127);
}

}  // namespace

std::unique_ptr<ChildJob> ChildJob::Start(const std::filesystem::path& exe, const std::vector<std::wstring>& args,
                                          const std::filesystem::path& cwd, const std::filesystem::path& log,
                                          std::string* error, bool, bool low_priority) {
  std::string scratch;
  std::string& err = error != nullptr ? *error : scratch;

  std::unique_ptr<ChildJob> job(new ChildJob());
  const int log_fd = CreateLogPosix(log, &job->log_path_, &err);
  if (log_fd < 0) return nullptr;

  const int nul_fd = ::open("/dev/null", O_RDONLY | O_CLOEXEC);
  if (nul_fd < 0) {
    err = std::string("cannot open /dev/null (") + std::strerror(errno) + ")";
    ::close(log_fd);
    return nullptr;
  }

  const std::string exe_utf8 = doa4::Utf8(exe);
  const std::string cwd_utf8 = doa4::Utf8(cwd);
  std::vector<std::string> argv_storage;
  argv_storage.reserve(args.size() + 1);
  argv_storage.push_back(exe_utf8);
  for (const std::wstring& a : args) argv_storage.push_back(WideToUtf8(a));
  std::vector<char*> argv_ptrs;
  argv_ptrs.reserve(argv_storage.size() + 1);
  for (std::string& s : argv_storage) argv_ptrs.push_back(s.data());
  argv_ptrs.push_back(nullptr);

  // Pipe with O_CLOEXEC to detect immediate execv/chdir failures in the child.
  int err_pipe[2] = {-1, -1};
  if (::pipe(err_pipe) != 0) {
    err = std::string("cannot create pipe (") + std::strerror(errno) + ")";
    ::close(nul_fd);
    ::close(log_fd);
    return nullptr;
  }
  ::fcntl(err_pipe[0], F_SETFD, FD_CLOEXEC);
  ::fcntl(err_pipe[1], F_SETFD, FD_CLOEXEC);

  int lifeline[2] = {-1, -1};  // nobody writes to it. The game alone keeps the end for writing, so no exec may take it along
  if (::pipe2(lifeline, O_CLOEXEC) != 0) lifeline[0] = lifeline[1] = -1;
  job->lifeline_ = lifeline[1];
  HearChildrenEnd();

  const pid_t pid = ::fork();
  if (pid < 0) {
    err = "cannot fork for " + exe_utf8 + " (" + std::strerror(errno) + ")";
    if (lifeline[0] >= 0) ::close(lifeline[0]);
    ::close(err_pipe[0]);
    ::close(err_pipe[1]);
    ::close(nul_fd);
    ::close(log_fd);
    return nullptr;
  }
  if (pid == 0) {
    ::close(err_pipe[0]);
    (void)::setpgid(0, 0);
    if (lifeline[0] >= 0) StartWatcher(lifeline[0]);
    // Signal Python worker_pool/probe_client to keep descendants in this process group
    // so Kill() tears down the entire importer + worker + probe tree atomically.
    (void)::setenv("DOA4_CHILD_JOB", "1", 1);
    if (low_priority) (void)::setpriority(PRIO_PROCESS, 0, ::getpriority(PRIO_PROCESS, 0) + 10);
    if (!cwd_utf8.empty() && ::chdir(cwd_utf8.c_str()) != 0) {
      const int e = errno;
      (void)::write(err_pipe[1], &e, sizeof(e));
      ::_exit(127);
    }
    if (nul_fd != STDIN_FILENO) (void)::dup2(nul_fd, STDIN_FILENO);
    if (log_fd != STDOUT_FILENO) (void)::dup2(log_fd, STDOUT_FILENO);
    if (log_fd != STDERR_FILENO) (void)::dup2(log_fd, STDERR_FILENO);
    ::execv(exe_utf8.c_str(), argv_ptrs.data());
    const int e = errno;
    (void)::write(err_pipe[1], &e, sizeof(e));
    ::_exit(127);
  }

  (void)::setpgid(pid, pid);
  if (lifeline[0] >= 0) ::close(lifeline[0]);
  ::close(nul_fd);
  ::close(log_fd);
  ::close(err_pipe[1]);
  int child_errno = 0;
  ssize_t got = 0;
  do {
    got = ::read(err_pipe[0], &child_errno, sizeof(child_errno));
  } while (got < 0 && errno == EINTR);
  ::close(err_pipe[0]);
  if (got == static_cast<ssize_t>(sizeof(child_errno))) {
    int st = 0;
    while (::waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    err = "cannot start " + exe_utf8 + " (" + std::strerror(child_errno) + ")";
    return nullptr;
  }
  job->pid_ = static_cast<int>(pid);
  return job;
}

ChildJob::~ChildJob() {
  if (running()) {
    Kill();
    int status = 0;
    while (::waitpid(static_cast<pid_t>(pid_), &status, 0) < 0 && errno == EINTR) {}
  }
  if (lifeline_ >= 0) ::close(lifeline_);
}

bool ChildJob::running() const {
  std::lock_guard<std::mutex> lock(m_);
  return Look();
}

bool ChildJob::Look() const {
  if (pid_ <= 0 || reaped_) return false;
  siginfo_t info{};
  int r = 0;
  do {
    r = ::waitid(P_PID, static_cast<id_t>(pid_), &info, WEXITED | WNOHANG | WNOWAIT);
  } while (r < 0 && errno == EINTR);
  if (r == 0 && info.si_pid == 0) return true;
  if (r < 0 && errno != ECHILD) return true;
  // It has ended. Until it is reaped the number is its own, so what it left in its group is ended first. None of them can start
  // another process any more once the signal is sent.
  // ECHILD: somebody has SIGCHLD ignored since Start, the system has reaped it, and the number can be another program's. The
  // watcher is in the right group, and ends it.
  if (r == 0) {
    (void)::kill(-static_cast<pid_t>(pid_), SIGKILL);
  } else if (lifeline_ >= 0) {
    ::close(lifeline_);
    lifeline_ = -1;
  }
  int status = 0;
  const pid_t reaped = ::waitpid(static_cast<pid_t>(pid_), &status, WNOHANG);
  reaped_ = true;
  if (reaped > 0) {
    if (WIFEXITED(status)) {
      exit_code_ = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
      exit_code_ = 128 + WTERMSIG(status);
    } else {
      exit_code_ = -1;
    }
  }
  return false;
}

int ChildJob::exit_code() const {
  std::lock_guard<std::mutex> lock(m_);
  return Look() ? -1 : exit_code_;
}

void ChildJob::Kill() {
  std::lock_guard<std::mutex> lock(m_);
  if (!Look()) return;  // the signal was sent to all of them when its end was seen
  (void)::kill(-static_cast<pid_t>(pid_), SIGKILL);
  (void)::kill(static_cast<pid_t>(pid_), SIGKILL);
}

int ChildJob::active_processes() const {
  {
    std::lock_guard<std::mutex> lock(m_);
    if (Look()) return 1;
    if (pid_ <= 0 || empty_) return 0;
  }
  if (GroupLeft(static_cast<pid_t>(pid_))) return 1;  // without the lock: it looks at every process of the PC
  std::lock_guard<std::mutex> lock(m_);
  empty_ = true;  // for good: another program's group can get the number
  return 0;
}

#endif

}  // namespace doa4::doa2u_import
