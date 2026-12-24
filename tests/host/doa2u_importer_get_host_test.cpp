// Host test for the download step of src/doa4_doa2u_importer_get.cpp (Decide, DownloadNote, DownloadUrl, SameDrive,
// RemoveTreeNoLinks, RemoveWorkFolder, SwapIn, CleanUpAtStart, FolderLock, GetImporter): DOA2U importer download
// plan, Task 2. Built and run by run_doa2u_importer_get_test.bat (one clang-cl line, no miniz: the unpack, the GET and
// the SHA-256 are fakes passed through GetDeps). Every fixture lives under a private folder in %TEMP%; nothing is
// written elsewhere. Each row prints "ROW <name>" first (flushed), so a crash can be placed. Every FAIL line names its
// row. Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".
//
// The fakes (one sentence each, checked against the real collaborator):
// - FakeGet behaves as WinHttpGet (src/doa4_updater.cpp:146-227): a connection error or a non-200 answer ("HTTP <n>")
//   fails before the sink sees a byte; the body goes to the sink in 64 KiB chunks; a sink answering false stops the
//   transfer with "stopped"; a Content-Length, when sent, must equal the bytes received, else "the transfer ended
//   early (<got> of <want> bytes)".
// - FakeSha reads the file it is given and answers kSha when the bytes are the expected zip, another hash otherwise
//   (a real SHA-256 depends on the bytes, never on the path).
// - FakeUnpack writes its tree under the target it is given (as UnpackImporter writes target/doa2u/...), reports one
//   progress call per entry, and answers kOk, a given result (after writing part of the tree, which the real one
//   would have removed: the step's own clean-up is then what removes it), or throws.

#define _CRT_SECURE_NO_WARNINGS  // std::system without the MSVC deprecation note

#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "../../src/doa4_doa2u_importer_get.h"
#include "../../src/doa4_utf8.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#pragma comment(lib, "user32.lib")  // CharLowerBuffW (the test's own case folding)
#endif

static int g_failures = 0;
static int g_checks = 0;
static const char* g_row = "";
#define CHECK(cond)                                                            \
  do {                                                                         \
    ++g_checks;                                                                \
    if (!(cond)) {                                                             \
      std::printf("FAIL [%s] %s:%d: %s\n", g_row, __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                                     \
      ++g_failures;                                                            \
    }                                                                          \
  } while (0)
// A check with the observed text printed on failure.
#define CHECK_EQ_STR(actual, expected)                                                                         \
  do {                                                                                                         \
    ++g_checks;                                                                                                \
    const std::string a_ = (actual), e_ = (expected);                                                          \
    if (a_ != e_) {                                                                                            \
      std::printf("FAIL [%s] %s:%d: %s == \"%s\" (got \"%s\")\n", g_row, __FILE__, __LINE__, #actual, e_.c_str(), \
                  a_.c_str());                                                                                 \
      std::fflush(stdout);                                                                                     \
      ++g_failures;                                                                                            \
    }                                                                                                          \
  } while (0)

static void Row(const char* name) {
  g_row = name;
  std::printf("ROW %s\n", name);
  std::fflush(stdout);
}

namespace fs = std::filesystem;
using namespace doa4::doa2u_importer;
using Outcome = GetResult::Outcome;

static const std::string kOldId(64, 'a');
static const std::string kPinId = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
static const std::string kSha(64, '5');
static const std::string kOtherSha(64, '6');
static constexpr uint64_t kZipBytes = 2621447;  // 2.5 MiB + 7: two whole MiB passed, 41 chunks of 64 KiB (the last short)

// "D<o-umlaut>a4 <U+65E5><U+672C>" (Review Focus 1), built from its UTF-8 bytes so no escape passes through an
// editor and this file stays ASCII.
static std::u8string WideName() {
  const unsigned char b[] = {0x44, 0xC3, 0xB6, 0x61, 0x34, 0x20, 0xE6, 0x97, 0xA5, 0xE6, 0x9C, 0xAC};
  std::u8string s;
  for (unsigned char c : b) s.push_back(char8_t(c));
  return s;
}

// ---- Folders ------------------------------------------------------------------------------------------------------
static fs::path TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() /
      ("d2u_t2_get_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  return root;
}
static int g_folder = 0;
static fs::path Fresh(const std::string& what) {
  const fs::path p = TempRoot() / (std::to_string(++g_folder) + "_" + what);
  std::error_code ec;
  fs::create_directories(p, ec);
  return p;
}
static bool WriteFile(const fs::path& p, const std::string& bytes) {
  // Never a relative or empty path (it would land in the current folder); nothing throws.
  if (p.empty() || p.is_relative()) return false;
  std::error_code ec;
  fs::create_directories(p.parent_path(), ec);
  std::ofstream f(p, std::ios::binary);
  f.write(bytes.data(), std::streamsize(bytes.size()));
  return bool(f);
}
static std::string ReadFile(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  if (!f) return "<unreadable>";
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}
static bool Exists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}
static bool Mkdirs(const fs::path& p) {
  std::error_code ec;
  fs::create_directories(p, ec);
  return !ec;
}
// Every entry under `root`: its '/' path relative to root (UTF-8) -> its bytes ("<path>/" -> "" for a folder). A
// missing root gives an empty map. Comparing two listings compares every name, size and byte.
using Tree = std::map<std::string, std::string>;
static Tree Listing(const fs::path& root) {
  Tree out;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    const fs::path rel = it->path().lexically_relative(root);
    std::error_code sec;
    if (it->is_directory(sec)) {
      out[doa4::Utf8Generic(rel) + "/"] = "";
    } else {
      out[doa4::Utf8Generic(rel)] = ReadFile(it->path());
    }
  }
  return out;
}
static bool WriteTree(const fs::path& root, const Tree& tree) {
  bool ok = true;
  for (const auto& [name, bytes] : tree) {
    if (!name.empty() && name.back() == '/') {
      ok = Mkdirs(root / doa4::PathFromUtf8(name)) && ok;
    } else {
      ok = WriteFile(root / doa4::PathFromUtf8(name), bytes) && ok;
    }
  }
  return ok;
}
static bool Contains(const std::string& text, const std::string& needle) { return text.find(needle) != std::string::npos; }

static std::string MarkerText(const std::string& id) {
  return "{\"content_id\": \"" + id + "\", \"library_version\": 3}\n";
}
// The importer already beside the exe (another content_id than the pin's), as a listing of <exe>/doa2u.
static Tree OldTree() {
  return {{"engine/", ""},
          {"engine/_internal/", ""},
          {"engine/_internal/python/", ""},
#if !defined(_WIN32)
          {"engine/_internal/python/bin/", ""},
#endif
          {kPythonRel, "old python"},
          {"importer.json", MarkerText(kOldId)},
          {"sentinel.txt", "the old importer, kept"}};
}
// What the fake unpack writes under the target (relative to it), and so what <exe>/doa2u holds after a swap.
static Tree NewTreeUnderTarget() {
  return {{"doa2u/importer.json", MarkerText(kPinId)},
          {std::string("doa2u/") + kPythonRel, "new python"},
          {"doa2u/new.txt", "the new importer"}};
}
static Tree NewTree() {
  return {{"engine/", ""},
          {"engine/_internal/", ""},
          {"engine/_internal/python/", ""},
#if !defined(_WIN32)
          {"engine/_internal/python/bin/", ""},
#endif
          {kPythonRel, "new python"},
          {"importer.json", MarkerText(kPinId)},
          {"new.txt", "the new importer"}};
}
// A fresh exe folder; with_old: <exe>/doa2u holds OldTree().
static fs::path NewExe(const std::string& what, bool with_old = true) {
  const fs::path exe = Fresh(what) / "game";
  Mkdirs(exe);
  if (with_old) WriteTree(exe / kFolder, OldTree());
  return exe;
}

// 2.5 MiB + 7 bytes of an LCG: the "zip" the fake GET serves.
static const std::string& ZipBytes() {
  static const std::string bytes = [] {
    std::string s(kZipBytes, '\0');
    uint32_t x = 777;
    for (char& c : s) {
      x = x * 1103515245u + 12345u;
      c = char((x >> 16) & 0xFF);
    }
    return s;
  }();
  return bytes;
}
static Pin TestPin() {
  Pin p;
  p.name = "DOA2U-importer-0123456789ab.zip";
  p.sha256 = kSha;
  p.zip_bytes = kZipBytes;
  p.unpacked_bytes = 452984832;
  p.files = 3;
  p.content_id = kPinId;
  p.library_version = 3;
  return p;
}
static const char* kRepo = "Dwreckgg/doa4-online";
static const char* kTag = "alpha-v0.3.9";
static const std::string kUrl =
    "https://github.com/Dwreckgg/doa4-online/releases/download/alpha-v0.3.9/DOA2U-importer-0123456789ab.zip";

// ---- Fakes ---------------------------------------------------------------------------------------------------------
struct FakeGet {
  // behaviour
  std::string body = ZipBytes();
  int status = 200;
  std::string connect_error;          // non-empty: fails with this text before any byte
  std::optional<uint64_t> length;     // the Content-Length sent (nullopt: none sent)
  bool endless = false;               // 64 KiB chunks until the sink refuses (a cap of 4096 chunks ends it)
  int throw_after_chunk = 0;          // > 0: throws after the sink accepted that chunk
  bool fail_without_text = false;     // fails before any byte and leaves *error empty
  // records
  int calls = 0;
  std::string url;
  bool api = true;
  int offered = 0;        // chunks handed to the sink
  int accepted_chunks = 0;
  uint64_t accepted = 0;  // bytes in chunks the sink accepted
  int stop_chunk = 0;     // the 1-based chunk the sink refused (0: none)

  HttpGetFn Fn() {
    return [this](const std::string& u, bool a, const doa4::updater::Sink& sink, std::string* error) {
      ++calls;
      url = u;
      api = a;
      if (fail_without_text) return false;
      if (!connect_error.empty()) {
        *error = connect_error;
        return false;
      }
      if (status != 200) {
        *error = "HTTP " + std::to_string(status);
        return false;
      }
      uint64_t got = 0;
      for (size_t i = 0;; ++i) {
        std::string chunk;
        if (endless) {
          if (i >= 4096) {
            *error = "fake: the endless stream's cap";
            return false;
          }
          chunk.assign(65536, char('e'));
        } else {
          if (i * 65536 >= body.size()) break;
          chunk = body.substr(i * 65536, 65536);
        }
        ++offered;
        got += chunk.size();
        if (!sink(chunk.data(), chunk.size())) {
          stop_chunk = offered;
          *error = "stopped";
          return false;
        }
        ++accepted_chunks;
        accepted += chunk.size();
        if (throw_after_chunk > 0 && accepted_chunks == throw_after_chunk) throw std::runtime_error("fake GET throws");
      }
      const uint64_t want = length ? *length : got;
      if (got != want) {
        *error = "the transfer ended early (" + std::to_string(got) + " of " + std::to_string(want) + " bytes)";
        return false;
      }
      return true;
    };
  }
};

struct FakeSha {
  std::string fail_error;  // non-empty: "" with this error
  int calls = 0;
  fs::path file;
  Sha256Fn Fn() {
    return [this](const fs::path& f, std::string* error) -> std::string {
      ++calls;
      file = f;
      if (!fail_error.empty()) {
        *error = fail_error;
        return "";
      }
      return ReadFile(f) == ZipBytes() ? kSha : kOtherSha;
    };
  }
};

struct FakeUnpack {
  enum class Mode { kOk, kResult, kThrow, kThrowOther } mode = Mode::kOk;  // kThrowOther: throws an int
  UnpackResult result;  // kResult: answered after writing the first file of the tree
  bool cancel_after = false;  // sets *cancel_flag once done (a Cancel pressed during the unpack)
  bool* cancel_flag = nullptr;
  // records
  int calls = 0;
  fs::path zip, target;
  bool zip_was_whole = false;  // the zip it was given held exactly ZipBytes()
  std::string pin_name;
  bool cancelled_given = false, cancelled_value = true;

  UnpackFn Fn() {
    return [this](const fs::path& z, const fs::path& t, const Pin& pin, const std::function<bool()>& cancelled,
                  const std::function<void(uint32_t, uint32_t)>& progress) -> UnpackResult {
      ++calls;
      zip = z;
      target = t;
      zip_was_whole = ReadFile(z) == ZipBytes();
      pin_name = pin.name;
      cancelled_given = bool(cancelled);
      cancelled_value = cancelled_given ? cancelled() : true;
      const Tree tree = NewTreeUnderTarget();
      uint32_t done = 0;
      for (const auto& [name, bytes] : tree) {
        WriteFile(t / doa4::PathFromUtf8(name), bytes);
        ++done;
        if (progress) progress(done, uint32_t(tree.size()));
        if (mode == Mode::kThrow) throw std::runtime_error("fake unpack throws");
        if (mode == Mode::kThrowOther) throw 7;
        if (mode == Mode::kResult) return result;
      }
      if (cancel_after && cancel_flag) *cancel_flag = true;
      return UnpackResult{UnpackResult::Outcome::kOk, "", ""};
    };
  }
};

struct Fakes {
  FakeGet get;
  FakeSha sha;
  FakeUnpack unpack;
  GetDeps Deps() { return GetDeps{get.Fn(), sha.Fn(), unpack.Fn(), kRepo, kTag}; }
};
struct GetRun {
  GetResult r;
  std::vector<GetProgress> progress;
};
static GetRun RunGet(const fs::path& exe, Fakes& f, const std::function<bool()>& cancelled = [] { return false; },
                     int swap_fail_at = -1) {
  GetRun run;
  run.r = GetImporter(exe, TestPin(), f.Deps(), cancelled,
                      [&run](const GetProgress& p) { run.progress.push_back(p); }, swap_fail_at);
  return run;
}
static const char* OutcomeName(Outcome o) {
  switch (o) {
    case Outcome::kOk: return "kOk";
    case Outcome::kDownloadFailed: return "kDownloadFailed";
    case Outcome::kUnpackFailed: return "kUnpackFailed";
    case Outcome::kCancelled: return "kCancelled";
  }
  return "?";
}
static const char* CauseName(FailCause c) {
  switch (c) {
    case FailCause::kNone: return "kNone";
    case FailCause::kNetwork: return "kNetwork";
    case FailCause::kNoFileYet: return "kNoFileYet";
    case FailCause::kNotWritten: return "kNotWritten";
    case FailCause::kOtherCopy: return "kOtherCopy";
    case FailCause::kUnexpected: return "kUnexpected";
    case FailCause::kPathTooLong: return "kPathTooLong";
  }
  return "?";
}
static fs::path PartFile(const fs::path& exe) { return exe / kDownloadFolder / (TestPin().name + ".part"); }

// ---- Rows ----------------------------------------------------------------------------------------------------------
static void TestDecideTable() {
  Row("decide_table");
  const std::optional<Pin> pin = TestPin();
  const std::optional<Pin> none;
  const fs::path python_rel = doa4::PathFromUtf8(kPythonRel);
  struct State {
    const char* name;
    Tree doa2u;  // <exe>/doa2u ("" = absent)
    bool absent;
    Need with_pin, without_pin;
  };
  const std::string marker_pin = MarkerText(kPinId);
  std::string upper_id = kPinId;
  for (char& c : upper_id) c = (c >= 'a' && c <= 'f') ? char(c - 'a' + 'A') : c;
  const std::vector<State> states = {
      // spec 4.3's table, row 1: marker == pin, python.exe present
      {"marker == pin, python", {{"importer.json", marker_pin}, {kPythonRel, "py"}}, false, Need::kUse, Need::kUse},
      // row 2: missing, or marker absent / another content_id
      {"missing", {}, true, Need::kDownload, Need::kMissing},
      {"marker absent, python", {{kPythonRel, "py"}}, false, Need::kDownload, Need::kUse},
      {"other content_id, python", {{"importer.json", MarkerText(kOldId)}, {kPythonRel, "py"}}, false, Need::kDownload,
       Need::kUse},
      {"other content_id, no python", {{"importer.json", MarkerText(kOldId)}}, false, Need::kDownload, Need::kMissing},
      // more
      {"marker == pin, no python", {{"importer.json", marker_pin}}, false, Need::kDownload, Need::kMissing},
      {"marker == pin, python is a folder", {{"importer.json", marker_pin}, {std::string(kPythonRel) + "/", ""}}, false,
       Need::kDownload, Need::kMissing},
      {"nested manual unzip (Review Focus 2)",
       {{"DOA2U-importer-0123456789ab/doa2u/importer.json", marker_pin},
        {"DOA2U-importer-0123456789ab/doa2u/" + std::string(kPythonRel), "py"}},
       false, Need::kDownload, Need::kMissing},
      {"marker upper-case hex, python", {{"importer.json", MarkerText(upper_id)}, {kPythonRel, "py"}}, false,
       Need::kDownload, Need::kUse},
  };
  for (const State& s : states) {
    const fs::path exe = NewExe("decide", false);
    if (!s.absent) {
      CHECK(Mkdirs(exe / kFolder));
      CHECK(WriteTree(exe / kFolder, s.doa2u));
    }
    const Need a = Decide(exe, pin), b = Decide(exe, none);
    if (a != s.with_pin || b != s.without_pin) std::printf("  state \"%s\": with pin %d, without %d\n", s.name, int(a), int(b));
    CHECK(a == s.with_pin);
    CHECK(b == s.without_pin);
  }
}

static void TestPythonPathAgrees() {
  Row("python_path_agrees");
  // flow.cpp's PythonExe is exe / "doa2u" / "engine" / "_internal" / "python" / "python.exe" (Task 3 makes it use
  // kPythonRel and asserts the two agree); Decide's python is exe / "doa2u" / kPythonRel.
#if defined(_WIN32)
  CHECK_EQ_STR(kPythonRel, "engine/_internal/python/python.exe");
#else
  CHECK_EQ_STR(kPythonRel, "engine/_internal/python/bin/python3");
#endif
  const fs::path exe = NewExe("pypath", false);
#if defined(_WIN32)
  const fs::path flow_shaped = exe / "doa2u" / "engine" / "_internal" / "python" / "python.exe";
#else
  const fs::path flow_shaped = exe / "doa2u" / "engine" / "_internal" / "python" / "bin" / "python3";
#endif
  CHECK((exe / kFolder / doa4::PathFromUtf8(kPythonRel)).lexically_normal() == flow_shaped.lexically_normal());
  CHECK(WriteFile(flow_shaped, "py"));
  CHECK(Decide(exe, std::nullopt) == Need::kUse);
  std::error_code ec;
  fs::remove(flow_shaped, ec);
  CHECK(WriteFile(exe / "doa2u" / "engine" / "python" / "python.exe", "py"));  // a neighbour path is not it
  CHECK(WriteFile(exe / "python.exe", "py"));
  CHECK(Decide(exe, std::nullopt) == Need::kMissing);
#ifdef _WIN32
  // T3-m1: the python path's native string holds no '/'. Seen through Decide with a "\\?\" exe folder: under that
  // prefix Windows takes '/' as part of a name, so a path keeping kPythonRel's '/' names no file (path == above cannot
  // see it, it ignores separator spelling).
  Row("python_path_native_long_prefix");
  const fs::path plain = NewExe("pypath_long", false);
  CHECK(plain.is_absolute() && plain.native().find(L'/') == std::wstring::npos);  // the fixture itself has no '/'
  const fs::path prefixed(L"\\\\?\\" + plain.native());
  CHECK(Decide(prefixed, std::nullopt) == Need::kMissing);  // nothing there yet
  CHECK(WriteFile(plain / "doa2u" / "engine" / "_internal" / "python" / "python.exe", "py"));
  CHECK(Decide(prefixed, std::nullopt) == Need::kUse);
  CHECK(Decide(plain, std::nullopt) == Need::kUse);
#endif
}

static void TestDownloadNote() {
  Row("download_note");
  Pin pin = TestPin();
  pin.zip_bytes = 190840832;        // 182 x 2^20
  pin.unpacked_bytes = 452984832;   // 432 x 2^20
  const fs::path missing = NewExe("note_missing", false);
  CHECK_EQ_STR(DownloadNote(missing, pin),
               "The first import downloads the DOA2U importer from GitHub (about 182 MB, about 432 MB on disk).");
  // one byte past a whole MiB rounds up (R-PF8): 190,840,833 -> 183, not 182 (floor or nearest)
  pin.zip_bytes = 190840833;
  CHECK_EQ_STR(DownloadNote(missing, pin),
               "The first import downloads the DOA2U importer from GitHub (about 183 MB, about 432 MB on disk).");
  // kUse: no note
  const fs::path ready = NewExe("note_ready", false);
  CHECK(WriteFile(ready / kFolder / kMarkerName, MarkerText(kPinId)));
  CHECK(WriteFile(ready / kFolder / doa4::PathFromUtf8(kPythonRel), "py"));
  CHECK(Decide(ready, pin) == Need::kUse);
  CHECK_EQ_STR(DownloadNote(ready, pin), "");
  // a self-built exe never downloads: no note, with or without an importer
  CHECK_EQ_STR(DownloadNote(missing, std::nullopt), "");
  CHECK_EQ_STR(DownloadNote(ready, std::nullopt), "");
}

static void TestUrl() {
  Row("url");
  CHECK_EQ_STR(DownloadUrl("Dwreckgg/doa4-online", "alpha-v0.3.9", TestPin()), kUrl);
  Pin other = TestPin();
  other.name = "x.zip";
  CHECK_EQ_STR(DownloadUrl("a/b", "dltest-v0.3.9", other), "https://github.com/a/b/releases/download/dltest-v0.3.9/x.zip");
}

static void TestSameDrive() {
  Row("same_drive");
#ifdef _WIN32
  CHECK(SameDrive("C:/a", "c:/b"));
  CHECK(SameDrive("D:/x/y", "D:/"));
#else
  CHECK(!SameDrive("C:/a", "c:/b"));  // no root names outside Windows
#endif
  CHECK(!SameDrive("C:/a", "D:/a"));
  CHECK(!SameDrive("", "C:/"));
  CHECK(!SameDrive("C:/", ""));
  CHECK(!SameDrive("", ""));
  CHECK(!SameDrive("a/b", "a/c"));  // relative: no root name
}

static void TestRemoveTreeNoLinks() {
  Row("remove_tree_no_links");
  // The link target sits inside this test's own temp root (a mutant that enters links deletes through it), and its
  // path is ASCII (mklink's argument goes through the console code page).
  const fs::path root = Fresh("rtnl");
  CHECK(WriteFile(root / "outside" / "keep.txt", "keep"));
  CHECK(WriteFile(root / "outside" / "deep" / "keep2.txt", "keep2"));
  CHECK(WriteFile(root / "tree" / "a.txt", "a"));
  CHECK(WriteFile(root / "tree" / "sub" / "b.txt", "b"));
#ifdef _WIN32
  const auto junction = [&](const fs::path& link, const fs::path& target) {
    const std::string cmd =
        "mklink /J \"" + doa4::Utf8(link) + "\" \"" + doa4::Utf8(target) + "\" >nul 2>&1";
    return std::system(cmd.c_str()) == 0;
  };
  CHECK(junction(root / "tree" / "sub" / "j", root / "outside"));  // mklink failing FAILS the row; it never skips
  CHECK(junction(root / "top_link", root / "outside"));
#else
  std::error_code lec;
  fs::create_directory_symlink(root / "outside", root / "tree" / "sub" / "j", lec);
  CHECK(!lec);
  fs::create_directory_symlink(root / "outside", root / "top_link", lec);
  CHECK(!lec);
#endif
  CHECK(ReadFile(root / "tree" / "sub" / "j" / "keep.txt") == "keep");  // the link reaches the outside folder
  std::string err;
  CHECK(RemoveTreeNoLinks(root / "tree", &err));
  CHECK(!Exists(root / "tree"));
  CHECK(ReadFile(root / "outside" / "keep.txt") == "keep");
  CHECK(ReadFile(root / "outside" / "deep" / "keep2.txt") == "keep2");
  // the folder given is itself a link: the link goes, never what it points at
  CHECK(RemoveTreeNoLinks(root / "top_link", &err));
  CHECK(!Exists(root / "top_link"));
  CHECK(ReadFile(root / "outside" / "keep.txt") == "keep");
  CHECK(ReadFile(root / "outside" / "deep" / "keep2.txt") == "keep2");
  CHECK(RemoveTreeNoLinks(root / "nothing_here", &err));  // missing: true
}

static void TestRemoveWorkFolderEdges() {
  Row("remove_work_folder_edges");
  const fs::path exe = NewExe("rwf");
  CHECK(WriteFile(exe / "top_sentinel.txt", "top"));
  const Tree before = Listing(exe / kFolder);
  const auto survives = [&] {
    return Listing(exe / kFolder) == before && ReadFile(exe / "top_sentinel.txt") == "top" && Exists(exe);
  };
  std::string err;
  const std::vector<std::string> bad = {"doa2u", "", "..", ".", "DOA2U_NEW", "doa2u_new/..", "doa2u.old/../doa2u",
                                        "doa2u_download/", "/doa2u_new"};
  for (const std::string& name : bad) {
    err.clear();
    const bool r = RemoveWorkFolder(exe, name, &err);
    if (r) std::printf("  accepted name \"%s\"\n", name.c_str());
    CHECK(!r);
    CHECK(!err.empty());
    CHECK(survives());
  }
  err.clear();
  CHECK(!RemoveWorkFolder(fs::path(), kNewFolder, &err));  // an empty exe folder (it would be the current folder)
  CHECK(!err.empty());
  err.clear();
  CHECK(!RemoveWorkFolder(fs::path("rel_game"), kNewFolder, &err));  // a relative one
  CHECK(!err.empty());
  CHECK(survives());
  // a missing work folder: true; a present one goes, nothing else
  CHECK(RemoveWorkFolder(exe, kNewFolder, &err));
  CHECK(WriteFile(exe / kOldFolder / "x" / "y.txt", "y"));
  CHECK(WriteFile(exe / kDownloadFolder / "z.part", "z"));
  CHECK(RemoveWorkFolder(exe, kOldFolder, &err));
  CHECK(!Exists(exe / kOldFolder));
  CHECK(Exists(exe / kDownloadFolder / "z.part"));
  CHECK(RemoveWorkFolder(exe, kDownloadFolder, &err));
  CHECK(!Exists(exe / kDownloadFolder));
  CHECK(survives());
}

// <exe>/doa2u = OldTree(), <exe>/doa2u_new/doa2u = NewTree().
static fs::path SwapExe(const std::string& what, bool with_old = true) {
  const fs::path exe = NewExe(what, with_old);
  WriteTree(exe / kNewFolder, NewTreeUnderTarget());
  return exe;
}

static void TestSwapEachStep() {
  Row("swap_each_step");
  for (int fail_at : {0, 1, 2}) {
    const fs::path exe = SwapExe("swap_fail" + std::to_string(fail_at));
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log, fail_at), "the importer folder is in use");
    CHECK(!log.empty());
    CHECK(Listing(exe / kFolder) == OldTree());   // byte-identical, every name and size
    CHECK(!Exists(exe / kOldFolder));             // step 1 had not run, or was renamed back
    CHECK(Listing(exe / kNewFolder / kFolder) == NewTree());  // the unpacked folder is still there (GetImporter's to remove)
    CHECK(!Contains(log, kPutBackNote));
  }
  {
    // fail_at 0 with a leftover doa2u.old: step 0 is what failed, so the leftover stays and nothing else moved
    const fs::path exe = SwapExe("swap_fail0_left");
    CHECK(WriteFile(exe / kOldFolder / "left.txt", "left"));
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log, 0), kInUseText);
    CHECK(Listing(exe / kFolder) == OldTree());
    CHECK(ReadFile(exe / kOldFolder / "left.txt") == "left");
  }
  Row("swap_ok");
  {
    const fs::path exe = SwapExe("swap_ok");
    CHECK(WriteFile(exe / kOldFolder / "left.txt", "a leftover from an earlier run"));  // step 0 removes it first
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log), "");
    CHECK(Listing(exe / kFolder) == NewTree());
    CHECK(Listing(exe / kOldFolder) == OldTree());  // SwapIn does not clean up (GetImporter does)
    CHECK(Exists(exe / kNewFolder) && !Exists(exe / kNewFolder / kFolder));
  }
  Row("swap_first_download");
  {
    const fs::path exe = SwapExe("swap_first", false);
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log), "");
    CHECK(Listing(exe / kFolder) == NewTree());
    CHECK(!Exists(exe / kOldFolder));
    CHECK_EQ_STR(SwapIn(exe, nullptr, 2), kInUseText);  // a null log is allowed
  }
}

#ifdef _WIN32
static HANDLE HoldNoShare(const fs::path& file) {
  return CreateFileW(file.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
}
#endif

static void TestSwapFileHeld() {
#ifdef _WIN32
  Row("swap_file_held");  // Review Focus 3: a file in doa2u held with no sharing (an editor, a scanner)
  {
    const fs::path exe = SwapExe("swap_held");
    const HANDLE h = HoldNoShare(exe / kFolder / "sentinel.txt");
    CHECK(h != INVALID_HANDLE_VALUE);
    std::string log;
    const auto t0 = std::chrono::steady_clock::now();
    CHECK_EQ_STR(SwapIn(exe, &log), kInUseText);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    std::printf("  swap_file_held: SwapIn took %lld ms (10 retries x 200 ms)\n", (long long)ms);
    CHECK(ms >= 1900);  // D10: the failed rename was retried 10 times, 200 ms apart, before giving up
    CHECK(!log.empty());
    CHECK(Exists(exe / kFolder / "sentinel.txt") && !Exists(exe / kOldFolder));
    CloseHandle(h);
    CHECK(Listing(exe / kFolder) == OldTree());
    CHECK(Listing(exe / kNewFolder / kFolder) == NewTree());
    std::printf("  swap_file_held: ran (Windows)\n");
  }
  Row("swap_transient_hold");  // D10: a hold that ends within the retries does not fail the swap
  {
    const fs::path exe = SwapExe("swap_transient");
    const HANDLE h = HoldNoShare(exe / kFolder / "sentinel.txt");
    CHECK(h != INVALID_HANDLE_VALUE);
    std::thread release([h] {
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
      CloseHandle(h);
    });
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log), "");
    release.join();
    CHECK(Listing(exe / kFolder) == NewTree());
    CHECK(Listing(exe / kOldFolder) == OldTree());
  }
#endif
}

static void TestSwapRenameBackFails() {
  Row("swap_rename_back_fails");  // D5 (fail_at 3: step 2 fails AND the rename back fails)
  const fs::path exe = SwapExe("swap_back");
  std::string log;
  CHECK_EQ_STR(SwapIn(exe, &log, 3), kInUseText);
  CHECK(Contains(log, kPutBackNote));
  CHECK(!Exists(exe / kFolder));
  CHECK(Listing(exe / kOldFolder) == OldTree());
  const std::vector<std::string> notes = CleanUpAtStart(exe);
  for (const std::string& n : notes) std::printf("  note: %s\n", n.c_str());
  CHECK(Listing(exe / kFolder) == OldTree());  // the sentinel is back at doa2u/
  CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  CHECK(notes.size() == 2);  // the rename back, doa2u_new removed
}

static void TestCleanUpEachState() {
  Row("cleanup_each_state");  // Review Focus 4: the leftovers a crash at each step can leave
  struct State {
    const char* name;
    bool cur, old, fresh_new, download;
    size_t notes;
  };
  const std::vector<State> states = {
      {"nothing", false, false, false, false, 0},
      {"doa2u only", true, false, false, false, 0},
      {"doa2u.old alone (crash between the renames)", false, true, false, false, 1},
      {"doa2u + doa2u.old (crash before the clean-up)", true, true, false, false, 1},
      {"doa2u_new alone (crash during the unpack, first download)", false, false, true, false, 1},
      {"doa2u_download alone (crash during the GET)", false, false, false, true, 1},
      {"doa2u.old + doa2u_new/doa2u (crash between the renames, unpack done)", false, true, true, false, 2},
      {"doa2u + doa2u_new + doa2u_download (crash before the swap)", true, false, true, true, 2},
      {"all four", true, true, true, true, 3},
  };
  for (const State& s : states) {
    const fs::path exe = NewExe("cleanup", false);
    // doa2u, when both are planted, holds another tree than doa2u.old, so "which one survived" is visible
    if (s.old) WriteTree(exe / kOldFolder, OldTree());
    Tree cur_tree = NewTree();
    if (s.cur) WriteTree(exe / kFolder, cur_tree);
    if (s.fresh_new) WriteTree(exe / kNewFolder, NewTreeUnderTarget());
    if (s.download) WriteFile(PartFile(exe), "partial");
    const std::vector<std::string> notes = CleanUpAtStart(exe);
    if (notes.size() != s.notes) {
      std::printf("  state \"%s\": %zu notes\n", s.name, notes.size());
      for (const std::string& n : notes) std::printf("    %s\n", n.c_str());
    }
    CHECK(notes.size() == s.notes);
    if (s.cur) {
      CHECK(Listing(exe / kFolder) == cur_tree);
    } else if (s.old) {
      CHECK(Listing(exe / kFolder) == OldTree());
    } else {
      CHECK(!Exists(exe / kFolder));
    }
    CHECK(!Exists(exe / kOldFolder));
    CHECK(!Exists(exe / kNewFolder));
    CHECK(!Exists(exe / kDownloadFolder));
  }
  {
    // the notes' text for the rename back (P13: logged at OnPostSetup)
    const fs::path exe = NewExe("cleanup_text", false);
    WriteTree(exe / kOldFolder, OldTree());
    const std::vector<std::string> notes = CleanUpAtStart(exe);
    CHECK(notes.size() == 1 && notes[0] == "renamed doa2u.old back to doa2u (a download had stopped between its renames)");
  }
  {
    // an empty or relative folder touches nothing
    const std::vector<std::string> a = CleanUpAtStart(fs::path()), b = CleanUpAtStart(fs::path("rel_game"));
    CHECK(a.size() == 1 && b.size() == 1);
  }
}

#ifdef _WIN32
// The mutex name D4 specifies, worked out here independently: FNV-1a 64 (offset 14695981039346656037, prime
// 1099511628211) over the exe folder's UTF-8, ASCII-lower-cased, as 16 lower hex.
static uint64_t Fnv1a64(const std::string& bytes) {
  uint64_t h = 14695981039346656037ull;
  for (const unsigned char c : bytes) {
    h ^= c;
    h *= 1099511628211ull;
  }
  return h;
}
// The folder's identity as D4 (amended, T2-I1) defines it, worked out here with other calls than the code's: the final
// path of a handle to the folder, lower-cased by CharLowerBuffW (the code uses LCMapStringEx), no trailing separator.
static std::string CanonicalIdentity(const fs::path& folder) {
  const HANDLE h = CreateFileW(folder.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                               OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
  if (h == INVALID_HANDLE_VALUE) return "<the folder did not open>";
  std::vector<wchar_t> buf(32768);
  const DWORD n = GetFinalPathNameByHandleW(h, buf.data(), DWORD(buf.size()), FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
  CloseHandle(h);
  if (n == 0 || n >= buf.size()) return "<no final path>";
  std::wstring w(buf.data(), n);
  CharLowerBuffW(w.data(), DWORD(w.size()));
  while (w.size() > 1 && (w.back() == wchar_t(92) || w.back() == L'/')) w.pop_back();
  return doa4::Utf8(fs::path(w));
}
static std::wstring ExpectedLockName(const fs::path& exe) {
  const std::string text = CanonicalIdentity(exe);
  char hex[17];
  std::snprintf(hex, sizeof hex, "%016llx", (unsigned long long)Fnv1a64(text));
  std::wstring name = L"Local";
  name += wchar_t(92);
  name += L"doa4-doa2u-importer-";
  for (const char* p = hex; *p; ++p) name += wchar_t(*p);
  return name;
}
static fs::path UpperAscii(const fs::path& p) {
  std::string text = doa4::Utf8(p);
  for (char& c : text) c = (c >= 'a' && c <= 'z') ? char(c - 'a' + 'A') : c;
  return doa4::PathFromUtf8(text);
}
#endif

static void TestFolderLock() {
  Row("folder_lock");
#ifdef _WIN32
  // the test's FNV is the published one: FNV-1a 64 of "" and of "a"
  CHECK(Fnv1a64("") == 0xcbf29ce484222325ull);
  CHECK(Fnv1a64("a") == 0xaf63dc4c8601ec8cull);
  const fs::path exe = NewExe("lock", false);
  // the leftovers a running download in another copy has: doa2u.old alone (between its renames), the .part, doa2u_new
  WriteTree(exe / kOldFolder, OldTree());
  CHECK(WriteFile(PartFile(exe), "the other copy's download"));
  CHECK(WriteFile(exe / kNewFolder / "x", "the other copy's unpack"));
  const Tree planted = Listing(exe);

  std::mutex m;
  std::condition_variable cv;
  bool acquired = false, release = false, holder_held = false;
  std::thread holder([&] {
    FolderLock lock(exe);  // created and released on this thread
    {
      std::lock_guard<std::mutex> g(m);
      acquired = true;
      holder_held = lock.held();
    }
    cv.notify_all();
    std::unique_lock<std::mutex> u(m);
    cv.wait(u, [&] { return release; });
  });
  {
    std::unique_lock<std::mutex> u(m);
    cv.wait(u, [&] { return acquired; });
  }
  CHECK(holder_held);
  {
    FolderLock mine(exe);
    CHECK(!mine.held());
  }
  {
    FolderLock upper(UpperAscii(exe));  // the same folder spelt in upper case: the same lock
    CHECK(UpperAscii(exe) != exe);
    CHECK(!upper.held());
  }
  {
    const HANDLE h = OpenMutexW(SYNCHRONIZE, FALSE, ExpectedLockName(exe).c_str());  // the name D4 gives
    CHECK(h != nullptr);
    if (h) CloseHandle(h);
    FolderLock other(exe.parent_path() / "another_game");  // another folder: another lock
    CHECK(other.held());
  }
  const std::vector<std::string> notes = CleanUpAtStart(exe);
  CHECK(notes == std::vector<std::string>{"another copy of the game holds the importer lock: nothing cleaned"});
  CHECK(Listing(exe) == planted);  // every leftover still there, doa2u.old not renamed back
  Fakes f;
  const GetRun run = RunGet(exe, f);
  CHECK(run.r.outcome == Outcome::kDownloadFailed);
  CHECK_EQ_STR(run.r.detail, "another copy of the game is downloading the importer");
  CHECK_EQ_STR(run.r.log, "the importer lock is held: nothing touched");  // final Minor 5: not the "not created" log
  CHECK_EQ_STR(CauseName(run.r.cause), "kOtherCopy");
  CHECK(f.get.calls == 0 && f.sha.calls == 0 && f.unpack.calls == 0);
  CHECK(Listing(exe) == planted);  // R-PF4: the refused step touches nothing (the .part and doa2u_new/x survive)
  CHECK(ReadFile(PartFile(exe)) == "the other copy's download");
  CHECK(ReadFile(exe / kNewFolder / "x") == "the other copy's unpack");
  {
    std::lock_guard<std::mutex> g(m);
    release = true;
  }
  cv.notify_all();
  holder.join();
  {
    FolderLock again(exe);
    CHECK(again.held());
  }
  const std::vector<std::string> notes2 = CleanUpAtStart(exe);
  CHECK(notes2.size() == 3);  // renamed back, doa2u_new and doa2u_download removed
  CHECK(Listing(exe / kFolder) == OldTree());
  CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  Fakes f2;
  const GetRun run2 = RunGet(exe, f2);
  CHECK(run2.r.outcome == Outcome::kOk);
  CHECK(Listing(exe / kFolder) == NewTree());
#else
  FolderLock lock(NewExe("lock", false));
  CHECK(lock.held());  // other platforms: always held
#endif
}

#ifdef _WIN32
// Runs `body` while another thread holds FolderLock(held) (created and released on that thread).
static void WhileHeldElsewhere(const fs::path& held, const std::function<void(bool)>& body) {
  std::mutex m;
  std::condition_variable cv;
  bool acquired = false, release = false, holder_held = false;
  std::thread holder([&] {
    FolderLock lock(held);
    {
      std::lock_guard<std::mutex> g(m);
      acquired = true;
      holder_held = lock.held();
    }
    cv.notify_all();
    std::unique_lock<std::mutex> u(m);
    cv.wait(u, [&] { return release; });
  });
  {
    std::unique_lock<std::mutex> u(m);
    cv.wait(u, [&] { return acquired; });
  }
  body(holder_held);
  {
    std::lock_guard<std::mutex> g(m);
    release = true;
  }
  cv.notify_all();
  holder.join();
}
static bool LockFree(const fs::path& folder) { return FolderLock(folder).held(); }
#endif

static void TestFolderLockIdentity() {
#ifdef _WIN32
  // ruling T2-I1: every spelling the system resolves to one final path shares one lock; the open-failure fallback and
  // SMB server-name aliases can still differ
  Row("folder_lock_identity");
  const fs::path base = Fresh("lockid");
  const std::string upper_o{char(0xC3), char(0x96)}, lower_o{char(0xC3), char(0xB6)};  // U+00D6, U+00F6
  const fs::path game = base / doa4::PathFromUtf8("G" + upper_o + "ame");
  const fs::path game_lower = base / doa4::PathFromUtf8("g" + lower_o + "ame");  // the same folder on NTFS
  const fs::path plain = base / "plain";
  const fs::path junction = base / "jplain";  // ASCII paths for mklink
  CHECK(Mkdirs(game) && Mkdirs(plain));
  std::error_code ec;
  CHECK(fs::equivalent(game, game_lower, ec));  // precondition: NTFS folds the non-ASCII case
  const std::string cmd = "mklink /J \"" + doa4::Utf8(junction) + "\" \"" + doa4::Utf8(plain) + "\" >nul 2>&1";
  CHECK(std::system(cmd.c_str()) == 0);  // mklink failing FAILS the row
  CHECK(fs::equivalent(junction, plain, ec));
  CHECK(CanonicalIdentity(game) == CanonicalIdentity(game_lower));
  CHECK(CanonicalIdentity(junction) == CanonicalIdentity(plain));
  WhileHeldElsewhere(game, [&](bool holder_held) {
    CHECK(holder_held);
    CHECK(!LockFree(game));
    CHECK(!LockFree(game_lower));         // another case, outside ASCII
    CHECK(!LockFree(UpperAscii(game)));   // another case, ASCII
    CHECK(!LockFree(game / ""));          // a trailing separator
    CHECK(!LockFree(base / "." / game.filename()));  // a "." in the path
    CHECK(LockFree(plain));               // another folder: another lock
    const HANDLE h = OpenMutexW(SYNCHRONIZE, FALSE, ExpectedLockName(game_lower).c_str());  // the name D4 gives
    CHECK(h != nullptr);
    if (h) CloseHandle(h);
  });
  WhileHeldElsewhere(plain, [&](bool holder_held) {
    CHECK(holder_held);
    CHECK(!LockFree(junction));           // through a junction to it
    CHECK(!LockFree(junction / ""));
    CHECK(LockFree(game));
  });
  WhileHeldElsewhere(junction, [&](bool holder_held) {
    CHECK(holder_held);
    CHECK(!LockFree(plain));              // and the other way round
  });
  // an 8.3 short name, where the volume makes one
  wchar_t short_name[MAX_PATH] = {};
  const fs::path long_folder = base / "a_rather_long_folder_name";
  CHECK(Mkdirs(long_folder));
  const DWORD n = GetShortPathNameW(long_folder.c_str(), short_name, MAX_PATH);
  if (n > 0 && n < MAX_PATH && fs::path(short_name).filename() != long_folder.filename()) {
    WhileHeldElsewhere(long_folder, [&](bool holder_held) {
      CHECK(holder_held);
      CHECK(!LockFree(fs::path(short_name)));
    });
    std::printf("  folder_lock_identity: 8.3 row ran (%s)\n", doa4::Utf8(fs::path(short_name).filename()).c_str());
  } else {
    std::printf("  folder_lock_identity: 8.3 row not run (the volume makes no short names)\n");
  }
  // the open-failure fallback (review M-b): a folder that does not exist cannot be opened, so the path as given is
  // folded (full Unicode) and its trailing separator stripped; two spellings of it still share the lock
  Row("folder_lock_identity_fallback");
  const fs::path missing_upper = base / doa4::PathFromUtf8(upper_o + "missing");
  CHECK(!Exists(missing_upper));  // precondition: the fallback route, not the final path
  WhileHeldElsewhere(missing_upper, [&](bool holder_held) {
    CHECK(holder_held);
    CHECK(!LockFree(base / doa4::PathFromUtf8(lower_o + "missing")));  // another case, outside ASCII
    CHECK(!LockFree(base / doa4::PathFromUtf8(upper_o + "missing/")));  // a trailing separator
    CHECK(LockFree(base / "missing"));                                  // another name: another lock
  });
  CHECK(!Exists(missing_upper));  // taking the lock made nothing
  Row("folder_lock_identity");
  std::string err;
  CHECK(RemoveTreeNoLinks(junction, &err));
  CHECK(Exists(plain));
#endif
}

static void GetOkAt(const fs::path& exe) {
  Fakes f;
  const GetRun run = RunGet(exe, f);
  if (run.r.outcome != Outcome::kOk) {
    std::printf("  outcome %s, detail \"%s\", log \"%s\"\n", OutcomeName(run.r.outcome), run.r.detail.c_str(),
                run.r.log.c_str());
  }
  CHECK(run.r.outcome == Outcome::kOk);
  CHECK_EQ_STR(run.r.detail, "");
  CHECK(run.r.downloaded);  // text fix N1a: this call downloaded
  CHECK_EQ_STR(CauseName(run.r.cause), "kNone");
  CHECK(f.get.calls == 1);
  CHECK_EQ_STR(f.get.url, kUrl);
  CHECK(!f.get.api);
  CHECK(f.get.stop_chunk == 0 && f.get.accepted == kZipBytes && f.get.offered == 41);
  CHECK(f.sha.calls == 1);
  CHECK(f.sha.file == PartFile(exe));
  CHECK(f.unpack.calls == 1);
  CHECK(f.unpack.target == exe / kNewFolder);  // R-PF13: exactly <exe>/doa2u_new
  CHECK(f.unpack.zip == PartFile(exe));
  CHECK(f.unpack.zip_was_whole);
  CHECK_EQ_STR(f.unpack.pin_name, TestPin().name);
  CHECK(f.unpack.cancelled_given && !f.unpack.cancelled_value);
  CHECK(Listing(exe / kFolder) == NewTree());
  CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  // progress: kDownload once per whole MiB passed and at the end (done == total == zip_bytes last), then kUnpack per
  // entry
  using Step = GetProgress::Step;
  std::vector<std::pair<int, std::pair<uint64_t, uint64_t>>> seen;
  for (const GetProgress& p : run.progress) seen.push_back({int(p.step), {p.done, p.total}});
  const std::vector<std::pair<int, std::pair<uint64_t, uint64_t>>> want = {
      {int(Step::kDownload), {1048576, kZipBytes}}, {int(Step::kDownload), {2097152, kZipBytes}},
      {int(Step::kDownload), {kZipBytes, kZipBytes}}, {int(Step::kUnpack), {1, 3}},
      {int(Step::kUnpack), {2, 3}},                 {int(Step::kUnpack), {3, 3}}};
  if (seen != want) {
    for (const auto& s : seen) std::printf("  progress %d %llu/%llu\n", s.first, (unsigned long long)s.second.first,
                                           (unsigned long long)s.second.second);
  }
  CHECK(seen == want);
}

static void TestGetOk() {
  Row("get_ok");
  GetOkAt(NewExe("get_ok"));
  Row("get_ok_first_download");
  GetOkAt(NewExe("get_first", false));
}

static void TestGetWidePath() {
  Row("get_wide_path");  // Review Focus 1
  const fs::path exe = Fresh("wide") / fs::path(WideName());
  CHECK(Mkdirs(exe));
  CHECK(doa4::Utf8(exe.filename()).size() == 12);  // the 12 UTF-8 bytes arrived as the folder's name
  WriteTree(exe / kFolder, OldTree());
  GetOkAt(exe);
  // and the start-up clean-up there, from a crash between the renames
  WriteTree(exe / kNewFolder, NewTreeUnderTarget());
  std::error_code ec;
  fs::rename(exe / kFolder, exe / kOldFolder, ec);
  CHECK(!ec);
  const std::vector<std::string> notes = CleanUpAtStart(exe);
  CHECK(notes.size() == 2);
  CHECK(Listing(exe / kFolder) == NewTree());
  CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder));
}

static void TestGetEachFailure() {
  struct Case {
    const char* row;
    std::function<void(Fakes&)> setup;
    Outcome outcome;
    FailCause cause;       // text fix T1: the class each Failed site sets (kUnpackFailed: the unpack's own cause)
    std::string detail;
    std::string log_has;   // "" = not checked
    int swap_fail_at = -1;
    bool cancel_after_unpack = false;
  };
  using C = FailCause;
  const std::vector<Case> cases = {
      {"fail 404", [](Fakes& f) { f.get.status = 404; }, Outcome::kDownloadFailed, C::kNoFileYet,
       "this release has no importer file yet"},
      {"fail HTTP 500", [](Fakes& f) { f.get.status = 500; }, Outcome::kDownloadFailed, C::kNetwork, "HTTP 500"},
      {"fail no answer", [](Fakes& f) { f.get.connect_error = "no answer (12007)"; }, Outcome::kDownloadFailed,
       C::kNetwork, "no answer (12007)"},
      {"fail GET error with no text", [](Fakes& f) { f.get.fail_without_text = true; }, Outcome::kDownloadFailed,
       C::kUnexpected, "an unexpected error", "the GET failed without an error text: https://"},  // review M6
      {"fail short body", [](Fakes& f) { f.get.body = ZipBytes().substr(0, kZipBytes - 10); },
       Outcome::kDownloadFailed, C::kNetwork, "the download was damaged"},
      {"fail ended early",
       [](Fakes& f) {
         f.get.body = ZipBytes().substr(0, kZipBytes - 10);
         f.get.length = kZipBytes;
       },
       Outcome::kDownloadFailed, C::kNetwork, "the transfer ended early (2621437 of 2621447 bytes)"},
      {"fail one byte too long", [](Fakes& f) { f.get.body = ZipBytes() + "Z"; }, Outcome::kDownloadFailed,
       C::kNetwork, "the download was damaged"},
      {"fail wrong sha",
       [](Fakes& f) {
         f.get.body = ZipBytes();
         f.get.body[100] = char(f.get.body[100] ^ 1);
       },
       Outcome::kDownloadFailed, C::kNetwork, "the download was damaged"},
      {"fail sha unreadable", [](Fakes& f) { f.sha.fail_error = "cannot open the .part"; }, Outcome::kDownloadFailed,
       C::kNetwork, "the download was damaged", "cannot open the .part"},
      {"fail unpack refused",
       [](Fakes& f) {
         f.unpack.mode = FakeUnpack::Mode::kResult;
         f.unpack.result = UnpackResult{UnpackResult::Outcome::kRefused, "doa2u/x.bin: damaged", "miniz: CRC-32 check failed"};
       },
       Outcome::kUnpackFailed, C::kNone, "doa2u/x.bin: damaged", "miniz: CRC-32 check failed"},
      {"fail unpack path too long",  // T2: the unpack's cause reaches GetResult
       [](Fakes& f) {
         f.unpack.mode = FakeUnpack::Mode::kResult;
         f.unpack.result = UnpackResult{UnpackResult::Outcome::kRefused, "the game folder's path is too long",
                                        "cannot create x; the path is 260 characters", FailCause::kPathTooLong};
       },
       Outcome::kUnpackFailed, C::kPathTooLong, "the game folder's path is too long", "the path is 260 characters"},
      {"fail unpack cancelled",
       [](Fakes& f) {
         f.unpack.mode = FakeUnpack::Mode::kResult;
         f.unpack.result = UnpackResult{UnpackResult::Outcome::kCancelled, "", ""};
       },
       Outcome::kCancelled, C::kNone, ""},
      {"fail unpack throws", [](Fakes& f) { f.unpack.mode = FakeUnpack::Mode::kThrow; }, Outcome::kDownloadFailed,
       C::kUnexpected, "an unexpected error", "fake unpack throws"},
      {"fail unpack throws a non-exception", [](Fakes& f) { f.unpack.mode = FakeUnpack::Mode::kThrowOther; },
       Outcome::kDownloadFailed, C::kUnexpected, "an unexpected error", "unknown exception"},
      {"fail GET throws mid-stream", [](Fakes& f) { f.get.throw_after_chunk = 5; }, Outcome::kDownloadFailed,
       C::kUnexpected, "an unexpected error", "fake GET throws"},
      {"fail swap step 1", [](Fakes&) {}, Outcome::kUnpackFailed, C::kNone, "the importer folder is in use", "", 1},
      {"fail swap step 2", [](Fakes&) {}, Outcome::kUnpackFailed, C::kNone, "the importer folder is in use", "", 2},
      {"fail swap step 0", [](Fakes&) {}, Outcome::kUnpackFailed, C::kNone, "the importer folder is in use", "", 0},
      {"cancel after the unpack (read before the swap)", [](Fakes&) {}, Outcome::kCancelled, C::kNone, "", "", -1,
       true},
  };
  for (const Case& c : cases) {
    Row(c.row);
    const fs::path exe = NewExe("fail");
    Fakes f;
    c.setup(f);
    bool cancel = false;
    f.unpack.cancel_after = c.cancel_after_unpack;
    f.unpack.cancel_flag = &cancel;
    GetRun run;
    run.r = GetImporter(exe, TestPin(), f.Deps(), [&cancel] { return cancel; },
                        [&run](const GetProgress& p) { run.progress.push_back(p); }, c.swap_fail_at);
    if (run.r.outcome != c.outcome || run.r.detail != c.detail) {
      std::printf("  outcome %s, detail \"%s\", log \"%s\"\n", OutcomeName(run.r.outcome), run.r.detail.c_str(),
                  run.r.log.c_str());
    }
    CHECK(run.r.outcome == c.outcome);
    CHECK_EQ_STR(run.r.detail, c.detail);
    CHECK_EQ_STR(CauseName(run.r.cause), CauseName(c.cause));
    CHECK(!run.r.downloaded);
    if (!c.log_has.empty()) CHECK(Contains(run.r.log, c.log_has));
    CHECK(Listing(exe / kFolder) == OldTree());  // the old importer, byte for byte
    CHECK(!Exists(PartFile(exe)));
    CHECK(!Exists(exe / kDownloadFolder));
    CHECK(!Exists(exe / kNewFolder));
    CHECK(!Exists(exe / kOldFolder));
  }
  Row("fail one byte too long: the sink");  // the chunk that passes zip_bytes is refused, never written
  {
    const fs::path exe = NewExe("toolong");
    Fakes f;
    f.get.body = ZipBytes() + "Z";
    const GetRun run = RunGet(exe, f);
    CHECK(f.get.stop_chunk == 41);  // the last chunk carries the extra byte
    CHECK(f.get.accepted <= kZipBytes);
    CHECK(f.get.accepted == 40 * 65536);
    CHECK(f.sha.calls == 0 && f.unpack.calls == 0);
    CHECK(run.r.outcome == Outcome::kDownloadFailed);
  }
  Row("exact size accepted");  // a body of exactly zip_bytes
  {
    const fs::path exe = NewExe("exact");
    Fakes f;
    f.get.length = kZipBytes;
    const GetRun run = RunGet(exe, f);
    CHECK(run.r.outcome == Outcome::kOk);
    CHECK(f.get.stop_chunk == 0 && f.get.accepted == kZipBytes);
  }
  Row("fail: no work for a refused GET");
  {
    const fs::path exe = NewExe("nowork");
    Fakes f;
    f.get.status = 404;
    RunGet(exe, f);
    CHECK(f.sha.calls == 0 && f.unpack.calls == 0);
  }
}

static void TestGetCancelMidStream() {
  Row("get_cancel_mid_stream");  // Review Focus 5: an endless stream, Cancel after chunk 3
  const fs::path exe = NewExe("cancel");
  Fakes f;
  f.get.endless = true;
  FakeGet* get = &f.get;
  const GetRun run = RunGet(exe, f, [get] { return get->accepted_chunks >= 3; });
  CHECK(run.r.outcome == Outcome::kCancelled);
  CHECK_EQ_STR(run.r.detail, "");
  CHECK(f.get.stop_chunk == 4);  // the sink answered false at the next chunk
  CHECK(f.get.accepted_chunks == 3);
  CHECK(f.sha.calls == 0 && f.unpack.calls == 0);
  CHECK(Listing(exe / kFolder) == OldTree());
  CHECK(!Exists(exe / kDownloadFolder) && !Exists(exe / kNewFolder));
}

static void TestSwapAfterRenameBackFailure() {
  Row("swap_after_rename_back_failure");  // R-PF5: a D5 state is repaired before anything else, under the lock
  {
    // D5 left doa2u missing and the old importer in doa2u.old; the next download's swap fails at step 2
    const fs::path exe = SwapExe("d5_then_fail");
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log, 3), kInUseText);
    CHECK(!Exists(exe / kFolder));
    Fakes f;
    const GetRun run = RunGet(exe, f, [] { return false; }, 2);
    CHECK(run.r.outcome == Outcome::kUnpackFailed);
    CHECK_EQ_STR(run.r.detail, kInUseText);
    CHECK(Listing(exe / kFolder) == OldTree());  // the old importer survived both failures
    CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  }
  {
    const fs::path exe = SwapExe("d5_then_ok");
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log, 3), kInUseText);
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK(run.r.outcome == Outcome::kOk);
    CHECK(Listing(exe / kFolder) == NewTree());
    CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  }
#ifdef _WIN32
  {
    // the repair itself fails (a file in doa2u.old held): "in use", nothing deleted, nothing downloaded
    const fs::path exe = SwapExe("d5_repair_fails");
    std::string log;
    CHECK_EQ_STR(SwapIn(exe, &log, 3), kInUseText);
    CHECK(WriteFile(PartFile(exe), "an earlier part"));
    const Tree before = Listing(exe);
    const HANDLE h = HoldNoShare(exe / kOldFolder / "sentinel.txt");
    CHECK(h != INVALID_HANDLE_VALUE);
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CloseHandle(h);
    CHECK(run.r.outcome == Outcome::kUnpackFailed);
    CHECK_EQ_STR(run.r.detail, kInUseText);
    CHECK(f.get.calls == 0);
    CHECK(Listing(exe) == before);
  }
#endif
}

static void TestSwapStep0KeepsOnlyImporter() {
  Row("swap_step0_d5_state");  // ruling T2-I2: SwapIn called on a D5 state never deletes the only importer
  const fs::path exe = SwapExe("step0_d5");
  std::error_code ec;
  fs::rename(exe / kFolder, exe / kOldFolder, ec);  // doa2u missing, doa2u.old = the old importer
  CHECK(!ec);
  std::string log;
  CHECK_EQ_STR(SwapIn(exe, &log), kInUseText);
  CHECK(Contains(log, "doa2u.old holds the old importer"));
  CHECK(Listing(exe / kOldFolder) == OldTree());
  CHECK(!Exists(exe / kFolder));
  CHECK(Listing(exe / kNewFolder / kFolder) == NewTree());  // nothing else moved either
}

static void TestD5ThroughGetImporter() {
  Row("d5_through_get_importer");  // review minor 1: the failure clean-up never removes doa2u.old
  const fs::path exe = NewExe("d5_get");
  Fakes f;
  const GetRun run = RunGet(exe, f, [] { return false; }, 3);
  CHECK(run.r.outcome == Outcome::kUnpackFailed);
  CHECK_EQ_STR(run.r.detail, kInUseText);
  CHECK(Contains(run.r.log, kPutBackNote));
  CHECK(!Exists(exe / kFolder));
  CHECK(Listing(exe / kOldFolder) == OldTree());  // the only copy of the old importer survives the failure clean-up
  CHECK(!Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  CleanUpAtStart(exe);
  CHECK(Listing(exe / kFolder) == OldTree());
}

static void TestUnreachedRefusals() {
  // review minor 3: the refusal branches of GetImporter's steps that no other row reaches
  const auto common = [](const fs::path& exe, const Fakes& f, const GetRun& run) {
    CHECK(Listing(exe / kFolder) == OldTree());
    CHECK(!Exists(exe / kDownloadFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kOldFolder));
    if (run.r.outcome == Outcome::kOk) std::printf("  unexpected kOk, log \"%s\"\n", run.r.log.c_str());
    CHECK(f.unpack.calls == 0);
  };
  Row("refuse download folder not creatable");  // a FILE named doa2u_download
  {
    const fs::path exe = NewExe("dlfile");
    CHECK(WriteFile(exe / kDownloadFolder, "a file where the folder goes"));
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK(run.r.outcome == Outcome::kDownloadFailed);
    CHECK_EQ_STR(run.r.detail, "an unexpected error");
    CHECK_EQ_STR(CauseName(run.r.cause), "kUnexpected");
    CHECK(Contains(run.r.log, kDownloadFolder));
    CHECK(f.get.calls == 0);
    common(exe, f, run);
  }
  Row("refuse relative game folder");  // text fix T1: the relative-folder refusal is class unexpected
  {
    const fs::path rel("doa2u_get_test_relative_game");
    CHECK(!Exists(fs::current_path() / rel));  // precondition: nothing there to begin with
    Fakes f;
    const GetRun run = RunGet(rel, f);
    CHECK(run.r.outcome == Outcome::kDownloadFailed);
    CHECK_EQ_STR(run.r.detail, "an unexpected error");
    CHECK_EQ_STR(CauseName(run.r.cause), "kUnexpected");
    CHECK(Contains(run.r.log, "not an absolute path"));
    CHECK(f.get.calls == 0 && f.unpack.calls == 0);
    CHECK(!Exists(fs::current_path() / rel));  // nothing made in the current folder
  }
#ifdef _WIN32
  // Review M1: the outer catch is reachable. A lone UTF-16 surrogate in the game folder's name makes FolderLock's
  // LockName throw (Utf8 of the folder's identity), before the steps: class unexpected, nothing requested. Windows
  // only (re-review N1): elsewhere FolderLock is a no-op with no LockName, and the U+D800 path would throw outside
  // GetImporter.
  Row("refuse outer catch lone surrogate");
  {
    const fs::path bad = fs::temp_directory_path() / (std::wstring(L"d2dl_get_lone_surrogate_") + wchar_t(0xD800));
    Fakes f;
    const GetRun run = RunGet(bad, f);
    if (run.r.outcome != Outcome::kDownloadFailed || run.r.cause != FailCause::kUnexpected) {
      std::printf("  outcome %s, cause %s, detail \"%s\", log \"%s\"\n", OutcomeName(run.r.outcome),
                  CauseName(run.r.cause), run.r.detail.c_str(), run.r.log.c_str());
    }
    CHECK(run.r.outcome == Outcome::kDownloadFailed);
    CHECK_EQ_STR(run.r.detail, "an unexpected error");
    CHECK_EQ_STR(CauseName(run.r.cause), "kUnexpected");
    // an exception's log; the inner catch writes the same prefix, so which catch it was is shown by the mutant of the
    // outer catch's class (fix round 1, M1), not by this check
    CHECK(run.r.log.rfind("exception: ", 0) == 0);
    CHECK(f.get.calls == 0 && f.unpack.calls == 0);
    CHECK(!Exists(bad));  // nothing made
  }
#endif
  Row("refuse part not creatable");  // a FOLDER named <name>.part
  {
    const fs::path exe = NewExe("partdir");
    CHECK(Mkdirs(PartFile(exe)));
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK(run.r.outcome == Outcome::kDownloadFailed);
    CHECK_EQ_STR(run.r.detail, "the download could not be written");
    CHECK_EQ_STR(CauseName(run.r.cause), "kNotWritten");
    CHECK(f.get.calls == 0);
    common(exe, f, run);
  }
  Row("cancel before the unpack");  // Cancel once the last byte arrived: read before the unpack starts
  {
    const fs::path exe = NewExe("cancel_unpack");
    Fakes f;
    FakeGet* get = &f.get;
    const GetRun run = RunGet(exe, f, [get] { return get->accepted == kZipBytes; });
    CHECK(run.r.outcome == Outcome::kCancelled);
    CHECK_EQ_STR(run.r.detail, "");
    CHECK(f.get.calls == 1 && f.get.stop_chunk == 0 && f.get.accepted == kZipBytes);  // the GET itself finished
    common(exe, f, run);
  }
}

static void TestGetOkOldFileHeld() {
#ifdef _WIN32
  Row("get_ok_old_file_held");  // R-PF17
  // A file opened with any share mode blocks the folder rename itself (step 1); what holds a file in doa2u.old after
  // the swap is a mapped image (a running exe or a loaded DLL of the old importer): the folder can be renamed, the
  // file cannot be deleted. Probe ou_runs/d2dl/t2/probe_hold3.log.
  const fs::path exe = NewExe("oldheld");
  wchar_t self[MAX_PATH] = {};
  CHECK(GetModuleFileNameW(nullptr, self, MAX_PATH) > 0);
  std::error_code ec;
  fs::copy_file(self, exe / kFolder / "engine" / "held.exe", ec);
  CHECK(!ec);
  const HANDLE file = CreateFileW((exe / kFolder / "engine" / "held.exe").c_str(), GENERIC_READ,
                                  FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
  CHECK(file != INVALID_HANDLE_VALUE);
  const HANDLE section = CreateFileMappingW(file, nullptr, PAGE_READONLY | SEC_IMAGE, 0, 0, nullptr);
  void* view = section ? MapViewOfFile(section, FILE_MAP_READ, 0, 0, 0) : nullptr;
  CHECK(view != nullptr);
  if (section) CloseHandle(section);
  CloseHandle(file);
  Fakes f;
  const GetRun run = RunGet(exe, f);
  CHECK(run.r.outcome == Outcome::kOk);
  CHECK(Listing(exe / kFolder) == NewTree());
  CHECK(Exists(exe / kOldFolder / "engine" / "held.exe"));  // left for the start-up clean-up
  CHECK(Contains(run.r.log, kOldFolder));                   // and logged
  CHECK(!Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  if (view) UnmapViewOfFile(view);
  const std::vector<std::string> notes = CleanUpAtStart(exe);
  CHECK(notes.size() == 1);
  CHECK(!Exists(exe / kOldFolder));
  CHECK(Listing(exe / kFolder) == NewTree());
#endif
}

// Final review Minor 2: Start decided kDownload, then another copy from the same folder put the pin's importer in place
// before this copy took the lock. Under the lock (after the R-PF5 repair) Decide answers kUse: kOk at once, with no
// request and nothing touched but an EMPTY doa2u_download (Start's, text fix N4); the log says why (text fix N1b: also
// after this copy's own R-PF5 repair, so it names no other copy) and GetResult says nothing was downloaded (N1a).
static constexpr const char* kAlreadyCurrentLog = "the current importer is already in place: nothing downloaded";
static void TestGetAlreadyCurrent() {
  Row("get_already_current");  // N4: a doa2u_download that is not empty is kept (and the failed remove logged)
  {
    const fs::path exe = NewExe("current", false);
    CHECK(WriteTree(exe / kFolder, NewTree()));
    CHECK(WriteFile(PartFile(exe), "an earlier part"));  // a leftover the next start removes: not this step's to touch
    CHECK(Decide(exe, TestPin()) == Need::kUse);           // precondition: the pin's marker and python.exe are there
    const Tree before = Listing(exe);
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK_EQ_STR(OutcomeName(run.r.outcome), "kOk");
    CHECK(!run.r.downloaded);
    CHECK(f.get.calls == 0 && f.sha.calls == 0 && f.unpack.calls == 0);
    CHECK(run.progress.empty());
    CHECK_EQ_STR(run.r.detail, "");
    const std::string kept = std::string(kAlreadyCurrentLog) + "; left doa2u_download for the next start: ";
    if (run.r.log.rfind(kept, 0) != 0) std::printf("  log \"%s\"\n", run.r.log.c_str());
    CHECK(run.r.log.rfind(kept, 0) == 0 && run.r.log.size() > kept.size());  // the system's reason follows
    CHECK(Listing(exe) == before);
    CHECK(ReadFile(PartFile(exe)) == "an earlier part");
  }
  Row("get_already_current_empty_download_folder");  // N4: Start's empty doa2u_download is removed under the lock
  {
    const fs::path exe = NewExe("current_empty_dl", false);
    CHECK(WriteTree(exe / kFolder, NewTree()));
    CHECK(Mkdirs(exe / kDownloadFolder));
    CHECK(fs::is_directory(exe / kDownloadFolder) && fs::is_empty(exe / kDownloadFolder));  // precondition
    CHECK(Decide(exe, TestPin()) == Need::kUse);
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK_EQ_STR(OutcomeName(run.r.outcome), "kOk");
    CHECK(!run.r.downloaded);
    CHECK(f.get.calls == 0);
    CHECK_EQ_STR(run.r.log, kAlreadyCurrentLog);
    CHECK(!Exists(exe / kDownloadFolder));
    CHECK(Listing(exe / kFolder) == NewTree());
  }
  Row("get_already_current_after_d5_repair");  // the repaired doa2u.old is the pin's importer: no request either
  {
    const fs::path exe = NewExe("current_d5", false);
    CHECK(WriteTree(exe / kOldFolder, NewTree()));
    CHECK(!Exists(exe / kFolder));
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK_EQ_STR(OutcomeName(run.r.outcome), "kOk");
    CHECK(!run.r.downloaded);
    CHECK(f.get.calls == 0);
    CHECK_EQ_STR(run.r.log, kAlreadyCurrentLog);
    CHECK(Listing(exe / kFolder) == NewTree());
    CHECK(!Exists(exe / kOldFolder) && !Exists(exe / kNewFolder) && !Exists(exe / kDownloadFolder));
  }
  Row("get_marker_current_python_missing");  // the other side: the pin's marker without python.exe still downloads
  {
    const fs::path exe = NewExe("current_nopy", false);
    CHECK(WriteFile(exe / kFolder / kMarkerName, MarkerText(kPinId)));
    CHECK(Decide(exe, TestPin()) == Need::kDownload);
    Fakes f;
    const GetRun run = RunGet(exe, f);
    CHECK_EQ_STR(OutcomeName(run.r.outcome), "kOk");
    CHECK(run.r.downloaded);
    CHECK(f.get.calls == 1);
    CHECK(Listing(exe / kFolder) == NewTree());
  }
}

// Final review Minor 5: CreateMutexW returns NULL (forced here: an event already holds the lock's name, so the call
// fails with ERROR_INVALID_HANDLE). The refusal touches nothing, and its log names the system error instead of reading
// as "held"; for the player it is "an unexpected error", class unexpected (text fix review M3), not "another copy".
static void TestFolderLockNotCreated() {
#ifdef _WIN32
  Row("folder_lock_not_created");
  const fs::path exe = NewExe("lock_null");
  CHECK(WriteFile(exe / kNewFolder / "x", "a leftover"));
  const Tree before = Listing(exe);
  const HANDLE squatter = CreateEventW(nullptr, TRUE, FALSE, ExpectedLockName(exe).c_str());
  const DWORD made = GetLastError();
  CHECK(squatter != nullptr && made != ERROR_ALREADY_EXISTS);
  {
    FolderLock lock(exe);
    CHECK(!lock.held());
    CHECK(lock.create_error() == ERROR_INVALID_HANDLE);
  }
  Fakes f;
  const GetRun run = RunGet(exe, f);
  CHECK(run.r.outcome == Outcome::kDownloadFailed);
  // review M3: no other copy holds the lock, so the player is not told to wait for one: class unexpected (its advice
  // offers the manual route), the error number stays in the log
  CHECK_EQ_STR(run.r.detail, "an unexpected error");
  CHECK_EQ_STR(run.r.log,
               "the importer lock could not be created (error " + std::to_string(ERROR_INVALID_HANDLE) + ")");
  CHECK_EQ_STR(CauseName(run.r.cause), "kUnexpected");
  CHECK(f.get.calls == 0 && f.sha.calls == 0 && f.unpack.calls == 0);
  CHECK(Listing(exe) == before);
  // text fix FF-C4: the start-up clean-up names the same cause instead of "another copy holds the importer lock"
  Row("cleanup_lock_not_created");
  const std::vector<std::string> notes = CleanUpAtStart(exe);
  const std::vector<std::string> want_notes = {"the importer lock could not be created (error " +
                                               std::to_string(ERROR_INVALID_HANDLE) + "): nothing cleaned"};
  if (notes != want_notes && notes.size() == 1) std::printf("  clean-up note: %s\n", notes[0].c_str());
  CHECK(notes == want_notes);
  CHECK(Listing(exe) == before);  // doa2u_new/x is still there: nothing cleaned
  if (squatter) CloseHandle(squatter);
  {
    FolderLock lock(exe);  // the name is free again: created and held, no error kept
    CHECK(lock.held());
    CHECK(lock.create_error() == 0);
  }
#endif
}

int main() {
  TestDecideTable();
  TestPythonPathAgrees();
  TestDownloadNote();
  TestUrl();
  TestSameDrive();
  TestRemoveTreeNoLinks();
  TestRemoveWorkFolderEdges();
  TestSwapEachStep();
  TestSwapFileHeld();
  TestSwapRenameBackFails();
  TestCleanUpEachState();
  TestFolderLock();
  TestGetOk();
  TestGetWidePath();
  TestGetEachFailure();
  TestGetCancelMidStream();
  TestSwapAfterRenameBackFailure();
  TestGetOkOldFileHeld();
  TestFolderLockIdentity();
  TestSwapStep0KeepsOnlyImporter();
  TestD5ThroughGetImporter();
  TestUnreachedRefusals();
  TestGetAlreadyCurrent();
  TestFolderLockNotCreated();

  // Links first (never followed), then the rest of the temp root.
  std::string err;
  RemoveTreeNoLinks(TempRoot(), &err);
  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
