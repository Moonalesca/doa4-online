// Host test for src/doa4_doa2u_importer_unpack.cpp (UnpackImporter) and the parts of src/doa4_doa2u_importer_get.cpp
// it uses (EntryProblem, ReadMarker, RemoveTreeNoLinks): DOA2U importer download plan, Task 1. Built and run by
// run_doa2u_importer_unpack_test.bat (miniz built with its zip writer, which makes the fixture zips in memory; the
// reader code is the game's). Every fixture lives under a private folder in %TEMP%; nothing is written elsewhere.
// Each row prints "ROW <name>" first (flushed), so a crash can be placed. Every FAIL line names its row.
// Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#define _CRT_SECURE_NO_WARNINGS  // std::system without the MSVC deprecation note

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "../../src/doa4_doa2u_importer_get.h"
#include "../../src/doa4_doa2u_importer_unpack.h"
#include "../../src/doa4_utf8.h"
#include "miniz.h"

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
using Outcome = UnpackResult::Outcome;

static const std::string kId(64, 'a');
static const std::string kOtherId = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
static const std::string kMarkerEntry = "doa2u/importer.json";
static const std::string kPythonEntry = std::string("doa2u/") + kPythonRel;

// "D<o-umlaut>a4 <U+65E5><U+672C>" (Review Focus 1), built from its UTF-8 bytes so no escape passes through an
// editor and this file stays ASCII.
static std::u8string WideName() {
  const unsigned char b[] = {0x44, 0xC3, 0xB6, 0x61, 0x34, 0x20, 0xE6, 0x97, 0xA5, 0xE6, 0x9C, 0xAC};
  std::u8string s;
  for (unsigned char c : b) s.push_back(char8_t(c));
  return s;
}
// "<o-umlaut>" (U+00F6) as UTF-8 bytes in a std::string (an entry name outside ASCII).
static std::string OUmlaut() { return std::string{char(0xC3), char(0xB6)}; }

// ---- Folders ------------------------------------------------------------------------------------------------------
static fs::path TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() /
      ("d2u_t1_unpack_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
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
static bool Contains(const std::string& text, const std::string& needle) { return text.find(needle) != std::string::npos; }
static bool Exists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}
// Every regular file under `root`: its '/' path relative to root (UTF-8) -> its bytes. Folders are listed as
// "<path>/" -> "" so an extra empty folder shows.
static std::map<std::string, std::string> Listing(const fs::path& root) {
  std::map<std::string, std::string> out;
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

// ---- Fixture zips ---------------------------------------------------------------------------------------------------
struct Entry {
  std::string name;
  std::string data;
  bool stored = false;  // MZ_NO_COMPRESSION instead of deflate
};
// The zip miniz's writer makes of `entries`, in order; "" when the writer refuses one (the row's precondition check
// then fails).
static std::string BuildZip(const std::vector<Entry>& entries) {
  mz_zip_archive z;
  std::memset(&z, 0, sizeof(z));
  if (!mz_zip_writer_init_heap(&z, 0, 0)) return "";
  for (const Entry& e : entries) {
    if (!mz_zip_writer_add_mem(&z, e.name.c_str(), e.data.data(), e.data.size(),
                               e.stored ? MZ_NO_COMPRESSION : MZ_DEFAULT_LEVEL)) {
      mz_zip_writer_end(&z);
      return "";
    }
  }
  void* buf = nullptr;
  size_t size = 0;
  if (!mz_zip_writer_finalize_heap_archive(&z, &buf, &size)) {
    mz_zip_writer_end(&z);
    return "";
  }
  std::string out(static_cast<const char*>(buf), size);
  mz_free(buf);
  mz_zip_writer_end(&z);
  return out;
}
// Replaces every occurrence of `from` with `to` (same length) in the zip's bytes; returns the count (2 = the local and
// the central header of one entry).
static int PatchName(std::string* bytes, const std::string& from, const std::string& to) {
  if (from.size() != to.size() || from.empty()) return -1;
  int n = 0;
  for (size_t i = bytes->find(from); i != std::string::npos; i = bytes->find(from, i + to.size())) {
    bytes->replace(i, from.size(), to);
    ++n;
  }
  return n;
}
static uint16_t Le16(const std::string& b, size_t i) { return uint16_t(uint8_t(b[i]) | (uint8_t(b[i + 1]) << 8)); }
static void Put16(std::string* b, size_t i, uint16_t v) {
  (*b)[i] = char(v & 0xFF);
  (*b)[i + 1] = char(v >> 8);
}
static void Put32(std::string* b, size_t i, uint32_t v) {
  for (int k = 0; k < 4; ++k) (*b)[i + k] = char((v >> (8 * k)) & 0xFF);
}
// Offset of the central (central=true: "PK\1\2", name at +46) or local ("PK\3\4", name at +30) header of `name`;
// npos when absent.
static size_t HeaderOf(const std::string& b, const std::string& name, bool central) {
  const char sig[4] = {'P', 'K', char(central ? 1 : 3), char(central ? 2 : 4)};
  const size_t name_at = central ? 46 : 30, len_at = central ? 28 : 26;
  for (size_t i = b.find(std::string(sig, 4)); i != std::string::npos; i = b.find(std::string(sig, 4), i + 1)) {
    if (i + name_at > b.size()) break;
    const size_t len = Le16(b, i + len_at);
    if (len == name.size() && i + name_at + len <= b.size() && b.compare(i + name_at, len, name) == 0) return i;
  }
  return std::string::npos;
}
static bool SetExternalAttr(std::string* b, const std::string& name, uint32_t attr) {
  const size_t c = HeaderOf(*b, name, true);
  if (c == std::string::npos) return false;
  Put32(b, c + 38, attr);
  return true;
}
// General-purpose flag bit 0 (encrypted) in both headers.
static bool SetEncrypted(std::string* b, const std::string& name) {
  const size_t c = HeaderOf(*b, name, true), l = HeaderOf(*b, name, false);
  if (c == std::string::npos || l == std::string::npos) return false;
  Put16(b, c + 8, uint16_t(Le16(*b, c + 8) | 1));
  Put16(b, l + 6, uint16_t(Le16(*b, l + 6) | 1));
  return true;
}
// Compression method 12 (bzip2, which miniz does not read) in both headers.
static bool SetMethod12(std::string* b, const std::string& name) {
  const size_t c = HeaderOf(*b, name, true), l = HeaderOf(*b, name, false);
  if (c == std::string::npos || l == std::string::npos) return false;
  Put16(b, c + 10, 12);
  Put16(b, l + 8, 12);
  return true;
}

static std::string MarkerText(const std::string& id) {
  return "{\"content_id\": \"" + id + "\", \"library_version\": 3}\n";
}
// 100,000 bytes of an LCG (every byte value, NULs included): a deflated entry several write callbacks long.
static std::string BigData() {
  std::string s(100000, '\0');
  uint32_t x = 12345;
  for (char& c : s) {
    x = x * 1103515245u + 12345u;
    c = char((x >> 16) & 0xFF);
  }
  return s;
}
// The valid fixture: four files (one empty, one stored with a name outside ASCII), python.exe, the marker last.
static std::vector<Entry> ValidEntries(const std::string& marker_id = kId) {
  return {{"doa2u/a.txt", "alpha\n"},
          {"doa2u/sub/b.bin", BigData()},
          {"doa2u/sub/empty.txt", ""},
          {"doa2u/sub/" + OUmlaut() + ".txt", "umlaut stored data 0123456789", true},
          {kPythonEntry, "MZ fake python"},
          {kMarkerEntry, MarkerText(marker_id)}};
}
static Pin PinFor(const std::vector<Entry>& entries) {
  Pin p;
  p.name = "DOA2U-importer-aaaaaaaaaaaa.zip";
  p.sha256 = std::string(64, '0');
  p.content_id = kId;
  p.library_version = 3;
  p.files = uint32_t(entries.size());
  for (const Entry& e : entries) p.unpacked_bytes += e.data.size();
  return p;
}
static std::map<std::string, std::string> Expected(const std::vector<Entry>& entries) {
  std::map<std::string, std::string> m;
  for (const Entry& e : entries) {
    m[e.name] = e.data;
    for (size_t i = e.name.find('/'); i != std::string::npos; i = e.name.find('/', i + 1))
      m[e.name.substr(0, i) + "/"] = "";
  }
  return m;
}

struct Run {
  UnpackResult r;
  std::vector<std::pair<uint32_t, uint32_t>> progress;
};
static Run Unpack(const fs::path& zip, const fs::path& target, const Pin& pin,
                  std::function<bool()> cancelled = [] { return false; }) {
  Run run;
  run.r = UnpackImporter(zip, target, pin, cancelled,
                         [&run](uint32_t done, uint32_t total) { run.progress.push_back({done, total}); });
  return run;
}
static std::vector<std::pair<uint32_t, uint32_t>> ProgressUpTo(uint32_t n, uint32_t total) {
  std::vector<std::pair<uint32_t, uint32_t>> v;
  for (uint32_t i = 1; i <= n; ++i) v.push_back({i, total});
  return v;
}

// ---- Rows -----------------------------------------------------------------------------------------------------------
static void UnpackOkAt(const fs::path& folder) {
  const auto entries = ValidEntries();
  const std::string bytes = BuildZip(entries);
  CHECK(!bytes.empty());
  const fs::path zip = folder / "in.zip", target = folder / "doa2u_new";
  CHECK(WriteFile(zip, bytes));
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kOk);
  CHECK_EQ_STR(run.r.detail, "");
  CHECK(Listing(target) == Expected(entries));
  // make_preferred: under a "\\?\" folder (unpack_ok_long_prefix) a '/' in the test's own path would name no file
  CHECK(ReadFile((target / doa4::PathFromUtf8("doa2u/sub/" + OUmlaut() + ".txt")).make_preferred()) ==
        "umlaut stored data 0123456789");
  CHECK(ReadFile(target / "doa2u" / "sub" / "b.bin") == BigData());
  CHECK(fs::is_regular_file(target / "doa2u" / "sub" / "empty.txt"));
  CHECK(run.progress == ProgressUpTo(6, 6));
}

static void TestUnpackOk() {
  Row("unpack_ok");
  UnpackOkAt(Fresh("ok"));
}

static void TestUnpackOkWidePath() {
  Row("unpack_ok_wide_path");
  const fs::path folder = Fresh("wide") / fs::path(WideName());
  std::error_code ec;
  fs::create_directories(folder, ec);
  CHECK(!ec && fs::is_directory(folder));
  CHECK(doa4::Utf8(folder.filename()).size() == 12);  // the 12 UTF-8 bytes arrived as the folder's name
  UnpackOkAt(folder);
}

// Final review Minor 1 (T3-m1's rule in the unpack; the get test's python_path_native_long_prefix row for Decide): a
// "\\?\" target. Under that prefix Windows takes '/' as part of a name, so an entry path that keeps the zip name's '/'
// cannot be created ("could not be written"), and a python check that keeps kPythonRel's '/' finds no file ("python.exe
// is missing"). The unpack is accepted and its files are where the plain path sees them.
static void TestUnpackOkLongPrefix() {
#ifdef _WIN32
  Row("unpack_ok_long_prefix");
  const fs::path plain = Fresh("long_prefix");
  CHECK(plain.is_absolute() && plain.native().find(L'/') == std::wstring::npos);  // the fixture itself has no '/'
  const std::wstring prefix{wchar_t(92), wchar_t(92), L'?', wchar_t(92)};
  const fs::path prefixed(prefix + plain.native());
  UnpackOkAt(prefixed);
  CHECK(Listing(plain / "doa2u_new") == Expected(ValidEntries()));  // the same files, seen without the prefix
#endif
}

// Final review Minor 3: the game declares no long-path support, so Windows refuses a file path of 260 UTF-16 units or
// more (MAX_PATH with its terminating NUL) and a folder path of 248 or more (MAX_PATH - 12). A deep game folder then
// fails the unpack; the detail names that cause instead of the bare "could not be written". Each fixture's target is
// padded to an exact length, and one entry's file (or folder) sits exactly at, or one below, the limit.
static fs::path TargetOfLength(const std::string& what, size_t length) {
  const fs::path base = Fresh(what);
  const size_t have = base.native().size() + 1;  // + the separator before the pad
  if (length <= have + 1) return {};
  const fs::path target = base / std::wstring(length - have, L'p');
  std::error_code ec;
  fs::create_directories(target, ec);
  return ec ? fs::path() : target;
}
struct LongCase {
  const char* row;
  std::string entry;     // the entry whose path is at the edge
  size_t file_length;    // its full path's UTF-16 length (asserted)
  size_t folder_length;  // its folder's (asserted)
  bool accepted;
};
static void TestPathTooLong() {
#ifdef _WIN32
  constexpr size_t kTarget = 202;  // target 202; target\doa2u 208; target\doa2u\<n>.txt 213 + n
  const std::vector<LongCase> cases = {
      {"path_259_accepted", "doa2u/" + std::string(46, 'n') + ".txt", 259, 208, true},
      {"path_260_too_long", "doa2u/" + std::string(47, 'n') + ".txt", 260, 208, false},
      {"folder_247_accepted", "doa2u/" + std::string(38, 'f') + "/x.txt", 253, 247, true},
      {"folder_248_too_long", "doa2u/" + std::string(39, 'f') + "/x.txt", 254, 248, false},
  };
  for (const LongCase& c : cases) {
    Row(c.row);
    const fs::path target = TargetOfLength(c.row, kTarget);
    CHECK(target.native().size() == kTarget);
    const fs::path edge = (target / doa4::PathFromUtf8(c.entry)).make_preferred();
    CHECK(edge.native().size() == c.file_length);
    CHECK(edge.parent_path().native().size() == c.folder_length);
    std::vector<Entry> entries = ValidEntries();
    entries.insert(entries.begin() + 1, Entry{c.entry, "deep"});  // after doa2u/a.txt, which is written first
    const fs::path zip = target.parent_path() / "in.zip";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    if (c.accepted) {
      CHECK(run.r.outcome == Outcome::kOk);
      CHECK_EQ_STR(run.r.detail, "");
      CHECK(run.r.cause == FailCause::kNone);
      CHECK(ReadFile(edge) == "deep");
    } else {
      // text fix T2: the player detail carries no number; the cause is typed and the number N (with the path) is in
      // the log, which GetImporter hands on as GetResult.log and the flow writes as "importer download: <log>"
      CHECK(run.r.outcome == Outcome::kRefused);
      CHECK_EQ_STR(run.r.detail, "the game folder's path is too long");
      CHECK(run.r.cause == FailCause::kPathTooLong);
      // review M4: the length the log names is the one that decided: the file's when it is 260 or more, else the
      // folder's (the folder rule)
      const bool file_rule = c.file_length >= 260;
      const std::string n_text = file_rule ? "; the path is " + std::to_string(c.file_length) + " characters, too long"
                                           : "; its folder is " + std::to_string(c.folder_length) + " characters, too long";
      const std::string other = file_rule ? "its folder is " : "the path is ";
      if (!Contains(run.r.log, n_text)) std::printf("  log \"%s\"\n", run.r.log.c_str());
      CHECK(Contains(run.r.log, n_text));
      CHECK(!Contains(run.r.log, other));
      CHECK(Contains(run.r.log, doa4::Utf8(edge)));  // the path itself
      CHECK(!Exists(target));  // the failed unpack removes what it wrote (doa2u/a.txt)
    }
  }
  // A "\\?\" path is not bound by MAX_PATH: a 260-unit path that fails there fails for another cause (here its folder
  // is a file written by an earlier entry), and the detail stays "could not be written".
  Row("prefixed_long_path_other_cause");
  const fs::path plain = TargetOfLength("prefixed_other", kTarget);
  const fs::path target(std::wstring{wchar_t(92), wchar_t(92), L'?', wchar_t(92)} + plain.native());
  const std::string deep = "doa2u/q/" + std::string(41, 'n') + ".txt";
  CHECK((target / doa4::PathFromUtf8(deep)).make_preferred().native().size() == 260);
  std::vector<Entry> entries = ValidEntries();
  entries.insert(entries.begin() + 1, Entry{"doa2u/q", "a file where a folder is needed"});
  entries.insert(entries.begin() + 2, Entry{deep, "deep"});
  const fs::path zip = plain.parent_path() / "in.zip";
  CHECK(WriteFile(zip, BuildZip(entries)));
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run.r.detail, deep + ": could not be written");
  CHECK(run.r.cause == FailCause::kNone);  // not the long-path cause
  CHECK(!Exists(plain));
#endif
}

// One fixture per refused name shape: the bad entry sits after doa2u/a.txt (already written when it is refused).
struct Shape {
  const char* row;
  std::string name;    // the name in the zip
  std::string write;   // the name given to miniz's writer ("" = name); patched to `name` afterwards
  std::string why;     // the detail's reason
  std::string data = "x";
  uint32_t attr = 0;   // external attributes set in the central header (0: left as written)
  int flag = 0;        // 1: encrypted, 2: method 12
  bool second = false; // the bad entry is the third entry (after doa2u/A), not the second
};
static void TestRefuseEachNameShape() {
  const std::string bs(1, char(92));
  std::vector<Shape> shapes = {
      {"shape ../x", "../x", "", "outside doa2u/"},
      {"shape doa2u/../x", "doa2u/../x", "", "a .. part"},
      {"shape backslash", "doa2u" + bs + "x", "doa2u_x", "a backslash"},
      {"shape C:/x", "C:/x", "Cq/x", "a colon"},
      {"shape doa2u/a:b", "doa2u/a:b", "", "a colon"},
      {"shape /doa2u/x", "/doa2u/x", "Xdoa2u/x", "an absolute path"},
      {"shape doa2u//x", "doa2u//x", "", "an empty part"},
      {"shape doa2u/./x", "doa2u/./x", "", "a . part"},
      {"shape doa2u/x.", "doa2u/x.", "", "a part ending in a dot or space"},
      {"shape doa2u/x space", "doa2u/x ", "", "a part ending in a dot or space"},
      {"shape doa2u/nul.txt", "doa2u/nul.txt", "", "a reserved name"},
      {"shape doa2u/sub/LpT9", "doa2u/sub/LpT9", "", "a reserved name"},
      {"shape other/x", "other/x", "", "outside doa2u/"},
      {"shape doa2u/", "doa2u/", "", "an empty name", ""},
      {"shape doa2u/dir/", "doa2u/dir/", "", "a folder entry", ""},
      {"shape control byte", "doa2u/x" + std::string(1, char(1)), "doa2u/xQ", "a control character"},
      {"shape duplicate", "doa2u/a", "", "a duplicate name", "x", 0, 0, true},
      {"shape symlink attr", "doa2u/link", "", "a link", "target", 0xA1FF0000u},
      {"shape reparse attr", "doa2u/rp", "", "a link", "x", 0x400u},
      {"shape encrypted", "doa2u/enc", "", "an encrypted entry", "secret", 0, 1},
      {"shape method 12", "doa2u/bz", "", "an unsupported compression", "zz", 0, 2},
  };
  for (const Shape& s : shapes) {
    Row(s.row);
    std::vector<Entry> entries = ValidEntries();
    const std::string written = s.write.empty() ? s.name : s.write;
    if (s.second) entries.insert(entries.begin() + 1, Entry{"doa2u/A", "upper"});
    entries.insert(entries.begin() + (s.second ? 2 : 1), Entry{written, s.data});
    std::string bytes = BuildZip(entries);
    CHECK(!bytes.empty());
    if (!s.write.empty()) CHECK(PatchName(&bytes, s.write, s.name) == 2);
    if (s.attr) CHECK(SetExternalAttr(&bytes, s.name, s.attr));
    if (s.flag == 1) CHECK(SetEncrypted(&bytes, s.name));
    if (s.flag == 2) CHECK(SetMethod12(&bytes, s.name));
    const fs::path folder = Fresh("shape"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, s.name + ": " + s.why);
    CHECK(run.r.cause == FailCause::kNone);  // text fix review M2: an entry refusal keeps the plain line
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(s.second ? 2 : 1, uint32_t(entries.size())));
  }
}

// EntryProblem called directly: the accepted near misses beside the refused shapes (an edge has two sides).
static void TestEntryProblemDirect() {
  Row("entry_problem_direct");
  const auto ok = [](const std::string& name) { return EntryProblem(name, 0, false, true, false, nullptr); };
  CHECK_EQ_STR(ok("doa2u/a"), "");
  CHECK_EQ_STR(ok("doa2u/sub/x.txt"), "");
  CHECK_EQ_STR(ok("doa2u/COM10"), "");
  CHECK_EQ_STR(ok("doa2u/console.txt"), "");
  CHECK_EQ_STR(ok("doa2u/nullx"), "");
  CHECK_EQ_STR(ok("doa2u/.hidden"), "");
  CHECK_EQ_STR(ok("doa2u/a..b"), "");
  CHECK_EQ_STR(ok("doa2u/" + OUmlaut() + ".txt"), "");  // bytes >= 0x80 are not control bytes
  CHECK_EQ_STR(ok(std::string("doa2u/x") + char(0x1F)), "a control character");
  CHECK_EQ_STR(ok(std::string("doa2u/x") + char(0x20) + "y"), "");  // a space inside a part
  CHECK_EQ_STR(ok("doa2u/COM1"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/com9.dll"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/LPT1"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/Aux.json"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/prn"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/CON/x"), "a reserved name");
  // review minor M2: COM0/LPT0, the superscript-digit forms, and trailing spaces before the extension
  const std::string sup1{char(0xC2), char(0xB9)}, sup2{char(0xC2), char(0xB2)}, sup3{char(0xC2), char(0xB3)};
  const std::string sup4{char(0xE2), char(0x81), char(0xB4)};  // U+2074, not a device digit
  CHECK_EQ_STR(ok("doa2u/COM0"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/lpt0.txt"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/COM" + sup1), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/com" + sup2 + ".dll"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/LPT" + sup3), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/lpt" + sup1 + ".x"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/COM" + sup4), "");
  CHECK_EQ_STR(ok("doa2u/LPT" + sup2 + sup3), "");
  CHECK_EQ_STR(ok("doa2u/COM" + std::string{char(0xC2), char(0xB4)}), "");  // U+00B4, an accent, not a digit
  CHECK_EQ_STR(ok("doa2u/CON .txt"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/aux  .json"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/COM1 .dll"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/lpt" + sup3 + " .txt"), "a reserved name");
  CHECK_EQ_STR(ok("doa2u/CON x.txt"), "");  // a space inside the name, not trailing
  CHECK_EQ_STR(ok("doa2u/COMA"), "");
  CHECK_EQ_STR(ok("doa2u"), "outside doa2u/");
  CHECK_EQ_STR(ok("doa2ux/a"), "outside doa2u/");
  CHECK_EQ_STR(ok("DOA2U/a"), "outside doa2u/");
  CHECK_EQ_STR(EntryProblem("doa2u/d", 0x10, true, true, false, nullptr), "a folder entry");
  CHECK_EQ_STR(EntryProblem("doa2u/x", 0, false, false, false, nullptr), "an unsupported compression");
  CHECK_EQ_STR(EntryProblem("doa2u/x", 0, false, true, true, nullptr), "an encrypted entry");
  CHECK_EQ_STR(EntryProblem("doa2u/x", 0x81A40000u, false, true, false, nullptr), "");  // a Unix regular file, 0644
  CHECK_EQ_STR(EntryProblem("doa2u/x", 0xA0000000u, false, true, false, nullptr), "a link");
  CHECK_EQ_STR(EntryProblem("doa2u/x", 0x20u, false, true, false, nullptr), "");  // FILE_ATTRIBUTE_ARCHIVE
  // seen_folded: the call inserts the accepted name, folded; the next spelling of it is a duplicate
  std::set<std::string> seen;
  CHECK_EQ_STR(EntryProblem("doa2u/Sub/X.txt", 0, false, true, false, &seen), "");
  CHECK(seen.count("doa2u/sub/x.txt") == 1 && seen.size() == 1);
  CHECK_EQ_STR(EntryProblem("doa2u/sub/x.TXT", 0, false, true, false, &seen), "a duplicate name");
  CHECK_EQ_STR(EntryProblem("doa2u/sub/x.txt2", 0, false, true, false, &seen), "");
  CHECK(seen.size() == 2);
}

static void TestRefuseCrc() {
  Row("refuse_crc");
  const auto entries = ValidEntries();
  std::string bytes = BuildZip(entries);
  const std::string stored = "umlaut stored data 0123456789";
  const size_t at = bytes.find(stored);
  CHECK(at != std::string::npos && bytes.find(stored, at + 1) == std::string::npos);
  if (at != std::string::npos) bytes[at + 7] = char(bytes[at + 7] ^ 0x01);
  const fs::path folder = Fresh("crc"), zip = folder / "in.zip", target = folder / "doa2u_new";
  CHECK(WriteFile(zip, bytes));
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run.r.detail, "doa2u/sub/" + OUmlaut() + ".txt: damaged");
  CHECK(run.r.cause == FailCause::kNone);  // review M2
  CHECK(!Exists(target));
  CHECK(run.progress == ProgressUpTo(3, 6));

  // Review M2: UnpackImporter's two catches (a throw from inside the unpack, here from the progress callback after
  // the first entry) refuse with "an unexpected error" and no cause, so the flow keeps the plain unpack line.
  struct ThrowCase {
    const char* row;
    bool std_exception;
    std::string log_has;
  };
  for (const ThrowCase& t : {ThrowCase{"refuse_progress_throws", true, "progress throws"},
                             ThrowCase{"refuse_progress_throws_other", false, "unknown exception"}}) {
    Row(t.row);
    const fs::path f2 = Fresh("throw"), zip2 = f2 / "in.zip", target2 = f2 / "doa2u_new";
    CHECK(WriteFile(zip2, BuildZip(entries)));
    const bool std_exception = t.std_exception;
    const UnpackResult r = UnpackImporter(zip2, target2, PinFor(entries), [] { return false; },
                                          [std_exception](uint32_t, uint32_t) {
                                            if (std_exception) throw std::runtime_error("progress throws");
                                            throw 7;
                                          });
    CHECK(r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(r.detail, "an unexpected error");
    CHECK(r.cause == FailCause::kNone);
    CHECK(Contains(r.log, t.log_has));
    CHECK(!Exists(target2));
  }
}

static void TestRefuseCountAndTotal() {
  const auto entries = ValidEntries();
  const std::string bytes = BuildZip(entries);
  const Pin good = PinFor(entries);
  CHECK(good.files == 6 && good.unpacked_bytes > 100000);

  Row("refuse_count");  // pin.files one more than the zip's entries; the total is right
  {
    const fs::path folder = Fresh("count"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    Pin pin = good;
    pin.files = good.files + 1;
    const Run run = Unpack(zip, target, pin);
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the file count is wrong");
    CHECK(!Exists(target));
    CHECK(run.progress.empty());
  }
  Row("refuse_count_zip_has_one_more");  // the zip holds pin.files + 1 entries
  {
    const fs::path folder = Fresh("count2"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    Pin pin = good;
    pin.files = good.files - 1;
    const Run run = Unpack(zip, target, pin);
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the file count is wrong");
    CHECK(!Exists(target));
  }
  Row("refuse_total");  // pin.unpacked_bytes one less: the last entry (the marker) crosses it, during the run
  {
    const fs::path folder = Fresh("total"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    Pin pin = good;
    pin.unpacked_bytes = good.unpacked_bytes - 1;
    const Run run = Unpack(zip, target, pin);
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, kMarkerEntry + ": more data than expected");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(5, 6));
  }
  Row("refuse_total_mid_run");  // the limit is entry 1's size + 1: entry 2 (b.bin) crosses it, entries 3-6 never run
  {
    const fs::path folder = Fresh("total_mid"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    Pin pin = good;
    pin.unpacked_bytes = entries[0].data.size() + 1;
    const Run run = Unpack(zip, target, pin);
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "doa2u/sub/b.bin: more data than expected");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(1, 6));
  }
  Row("refuse_total_one_more");  // pin.unpacked_bytes one more: every running check passes, the end check refuses
  {
    const fs::path folder = Fresh("total_more"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    Pin pin = good;
    pin.unpacked_bytes = good.unpacked_bytes + 1;
    const Run run = Unpack(zip, target, pin);
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the unpacked size is wrong");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(6, 6));
  }
  Row("limits_exact");  // pin.files == entries and pin.unpacked_bytes == total: accepted (the other side of both edges)
  {
    const fs::path folder = Fresh("exact"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    const Run run = Unpack(zip, target, good);
    CHECK(run.r.outcome == Outcome::kOk);
    CHECK(Listing(target) == Expected(entries));
  }
}

static void TestRefuseMarkerAndPython() {
  Row("refuse_marker_mismatch");
  {
    const auto entries = ValidEntries(kOtherId);
    const fs::path folder = Fresh("marker"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));  // pin content_id kId, marker kOtherId
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the importer.json marker does not match");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(6, 6));
  }
  Row("refuse_marker_absent");
  {
    auto entries = ValidEntries();
    entries.pop_back();
    const fs::path folder = Fresh("marker_absent"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the importer.json marker does not match");
    CHECK(!Exists(target));
  }
  Row("refuse_no_python");
  {
    auto entries = ValidEntries();
    entries.erase(entries.begin() + 4);
    CHECK(entries.size() == 5 && entries.back().name == kMarkerEntry);
    const fs::path folder = Fresh("nopy"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "python.exe is missing");
    CHECK(!Exists(target));
  }
  Row("refuse_python_is_a_folder");  // python.exe exists, as a folder: not a regular file
  {
    auto entries = ValidEntries();
    entries[4].name = kPythonEntry + "/inner";
    const fs::path folder = Fresh("pydir"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "python.exe is missing");
    CHECK(!Exists(target));
  }
}

static void TestCancel() {
  const auto entries = ValidEntries();
  const std::string bytes = BuildZip(entries);
  Row("cancel_mid_entry");  // cancelled() turns true inside the 2nd entry's write
  {
    const fs::path folder = Fresh("cancel"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    bool armed = false;
    int calls_after_arming = 0;
    Run run;
    run.r = UnpackImporter(
        zip, target, PinFor(entries),
        [&] {
          if (!armed) return false;
          // the 1st call after entry 1 is the check before entry 2; the 2nd is inside entry 2's write
          return ++calls_after_arming >= 2;
        },
        [&](uint32_t done, uint32_t total) {
          run.progress.push_back({done, total});
          if (done == 1) armed = true;
        });
    CHECK(run.r.outcome == Outcome::kCancelled);
    CHECK_EQ_STR(run.r.detail, "");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(1, 6));  // entry 2 never finished
    CHECK(calls_after_arming == 2);
  }
  Row("cancel_before_first_entry");
  {
    const fs::path folder = Fresh("cancel0"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, bytes));
    const Run run = Unpack(zip, target, PinFor(entries), [] { return true; });
    CHECK(run.r.outcome == Outcome::kCancelled);
    CHECK(!Exists(target));
    CHECK(run.progress.empty());
  }
}

static void TestLeftoverTargetReplaced() {
  Row("leftover_target_replaced");
  const auto entries = ValidEntries();
  const fs::path folder = Fresh("leftover"), zip = folder / "in.zip", target = folder / "doa2u_new";
  CHECK(WriteFile(zip, BuildZip(entries)));
  CHECK(WriteFile(target / "doa2u" / "junk", "stale"));
  CHECK(WriteFile(target / "doa2u" / "a.txt", "an older a.txt, longer than the new one"));
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kOk);
  CHECK(!Exists(target / "doa2u" / "junk"));
  CHECK(Listing(target) == Expected(entries));
}

static void TestWriteError() {
  Row("write_error");  // target_dir's parent is a regular file: nothing can be created under it
  const auto entries = ValidEntries();
  const fs::path folder = Fresh("writeerr"), zip = folder / "in.zip", blocker = folder / "blocker";
  const fs::path target = blocker / "doa2u_new";
  CHECK(WriteFile(zip, BuildZip(entries)));
  CHECK(WriteFile(blocker, "a file, not a folder"));
  const auto before = Listing(folder);
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run.r.detail, "doa2u/a.txt: could not be written");
  CHECK(Listing(folder) == before);
  CHECK(ReadFile(blocker) == "a file, not a folder");
  CHECK(run.progress.empty());
}

static void TestFileAndFolderSameName() {
  Row("file_then_folder_same_name");  // doa2u/a.txt is a file, then doa2u/a.txt/x needs it as a folder
  auto entries = ValidEntries();
  entries.insert(entries.begin() + 1, Entry{"doa2u/a.txt/x", "under a file"});
  const fs::path folder = Fresh("filefolder"), zip = folder / "in.zip", target = folder / "doa2u_new";
  CHECK(WriteFile(zip, BuildZip(entries)));
  const Run run = Unpack(zip, target, PinFor(entries));
  CHECK(run.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run.r.detail, "doa2u/a.txt/x: could not be written");
  CHECK(!Exists(target));
}

static void TestMarkerNotLast() {
  Row("marker_not_last_ok");  // order is not a rule of the reader
  auto entries = ValidEntries();
  std::rotate(entries.begin(), entries.end() - 1, entries.end());
  CHECK(entries.front().name == kMarkerEntry);
  {
    const fs::path folder = Fresh("marker_first"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kOk);
    CHECK(Listing(target) == Expected(entries));
  }
  Row("marker_not_last_refused_later");  // #0876: no marker outlives a failed unpack
  {
    auto bad = entries;
    bad.insert(bad.begin() + 3, Entry{"doa2u/../x", "x"});
    const fs::path folder = Fresh("marker_first_bad"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(bad)));
    const Run run = Unpack(zip, target, PinFor(bad));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "doa2u/../x: a .. part");
    CHECK(run.progress == ProgressUpTo(3, uint32_t(bad.size())));  // the marker was written before the refusal
    CHECK(!Exists(target / "doa2u" / "importer.json"));
    CHECK(!Exists(target));
  }
}

static void TestNotAZip() {
  Row("not_a_zip");
  const fs::path folder = Fresh("notzip"), zip = folder / "in.zip", target = folder / "doa2u_new";
  CHECK(WriteFile(zip, "this is not a zip file"));
  const Run run = Unpack(zip, target, PinFor(ValidEntries()));
  CHECK(run.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run.r.detail, "the file is not a readable zip");
  CHECK(!run.r.log.empty());
  CHECK(!Exists(target));
  Row("zip_missing");
  const Run run2 = Unpack(folder / "absent.zip", target, PinFor(ValidEntries()));
  CHECK(run2.r.outcome == Outcome::kRefused);
  CHECK_EQ_STR(run2.r.detail, "the file is not a readable zip");
  CHECK(!Exists(target));
}

static void TestMoreRefusals() {
  Row("empty_zip_file");
  {
    const fs::path folder = Fresh("emptyzip"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, ""));
    const Run run = Unpack(zip, target, PinFor(ValidEntries()));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the file is not a readable zip");
    CHECK(!Exists(target));
  }
  Row("name_not_utf8");  // a byte 0xFF in a name: no path can be made of it; refused, nothing left
  {
    auto entries = ValidEntries();
    const std::string bad = std::string("doa2u/x") + char(0xFF);
    entries.insert(entries.begin() + 1, Entry{bad, "x"});
    const fs::path folder = Fresh("notutf8"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, bad + ": could not be written");
    CHECK(!Exists(target));
  }
#ifdef _WIN32
  Row("duplicate_outside_ascii");  // O-umlaut and o-umlaut: ASCII folding keeps them apart, NTFS folds them together
  {
    auto entries = ValidEntries();
    const std::string upper = std::string("doa2u/") + char(0xC3) + char(0x96);  // U+00D6
    const std::string lower = std::string("doa2u/") + char(0xC3) + char(0xB6);  // U+00F6
    CHECK_EQ_STR(EntryProblem(lower, 0, false, true, false, nullptr), "");
    entries.insert(entries.begin() + 1, Entry{upper, "first"});
    entries.insert(entries.begin() + 2, Entry{lower, "second"});
    const fs::path folder = Fresh("dupwide"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, lower + ": a duplicate name");
    CHECK(!Exists(target));
    CHECK(run.progress == ProgressUpTo(2, uint32_t(entries.size())));
  }
  Row("leftover_target_held");  // the leftover target cannot be removed (a file held open): refused before any entry
  {
    const auto entries = ValidEntries();
    const fs::path folder = Fresh("held"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    CHECK(WriteFile(target / "doa2u" / "held.txt", "held"));
    std::ofstream hold(target / "doa2u" / "held.txt", std::ios::binary | std::ios::app);
    CHECK(bool(hold));
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(run.r.detail, "the old unpack folder could not be removed");
    CHECK(!run.r.log.empty());
    CHECK(run.progress.empty());
    CHECK(!Exists(target / "doa2u" / "a.txt"));
    hold.close();
    std::string err;
    CHECK(RemoveTreeNoLinks(target, &err));
  }
#endif
}

static void TestReadMarker() {
  Row("read_marker");
  const fs::path d = Fresh("rm");
  const auto with = [&](const std::string& text) {
    WriteFile(d / kMarkerName, text);
    return ReadMarker(d);
  };
  const std::string hex = kOtherId;
  auto m = with("{\"content_id\": \"" + hex + "\", \"library_version\": 7}");
  CHECK(m && m->content_id == hex && m->library_version == 7);
  m = with("{\"library_version\":12,\"content_id\"  :   \"" + hex + "\"}");
  CHECK(m && m->content_id == hex && m->library_version == 12);
  m = with("{\"content_id\":\"" + hex + "\"}");
  CHECK(m && m->content_id == hex && !m->library_version);
  std::string upper = hex;
  upper[10] = 'A';
  CHECK(!with("{\"content_id\": \"" + upper + "\"}"));
  CHECK(!with("{\"content_id\": \"" + hex.substr(1) + "\"}"));       // 63 hex
  CHECK(!with("{\"content_id\": \"" + hex + "0\"}"));                // 65 hex
  CHECK(!with("{\"content_id\": " + hex + "}"));                     // not quoted
  CHECK(!with("{\"content_id\" \"" + hex + "\"}"));                  // no colon
  CHECK(!with("{\"contentid\": \"" + hex + "\"}"));
  CHECK(!with(""));
  // the 4096-byte window, both sides of its edge: the closing quote is byte 4096 (read) or 4097 (not read)
  const std::string tail = "\"content_id\": \"" + hex + "\"";
  CHECK(tail.size() == 80);
  m = with(std::string(4096 - 80, ' ') + tail);
  CHECK(m && m->content_id == hex);
  CHECK(!with(std::string(4097 - 80, ' ') + tail));
  std::error_code ec;
  fs::remove(d / kMarkerName, ec);
  CHECK(!ReadMarker(d));  // absent
  CHECK(!ReadMarker(d / "nowhere"));
}

static void TestRemoveTree() {
  Row("remove_tree");
  const fs::path root = Fresh("rt");
  std::string err = "unset";
  CHECK(RemoveTreeNoLinks(root / "missing", &err));
  CHECK(WriteFile(root / "t" / "a" / "b" / "c.txt", "c"));
  CHECK(WriteFile(root / "t" / "d.txt", "d"));
  fs::create_directories(root / "t" / "empty");
  CHECK(RemoveTreeNoLinks(root / "t", &err));
  CHECK(!Exists(root / "t"));
#ifdef _WIN32
  Row("remove_tree_junction_not_entered");
  {
    // a junction inside the tree points at a folder outside it; the link goes, the folder it points at stays
    CHECK(WriteFile(root / "outside" / "keep.txt", "keep"));
    CHECK(WriteFile(root / "t2" / "x.txt", "x"));
    const std::string cmd = "mklink /J \"" + doa4::Utf8(root / "t2" / "j") + "\" \"" + doa4::Utf8(root / "outside") +
                            "\" >nul 2>&1";
    CHECK(std::system(cmd.c_str()) == 0);
    std::error_code ec;
    CHECK(fs::symlink_status(root / "t2" / "j", ec).type() != fs::file_type::directory);  // a link, not a folder
    CHECK(ReadFile(root / "t2" / "j" / "keep.txt") == "keep");                            // reached through it
    CHECK(RemoveTreeNoLinks(root / "t2", &err));
    CHECK(!Exists(root / "t2"));
    CHECK(ReadFile(root / "outside" / "keep.txt") == "keep");
  }
  Row("leftover_target_with_junction");  // UnpackImporter's own first removal goes through RemoveTreeNoLinks
  {
    const auto entries = ValidEntries();
    const fs::path folder = Fresh("leftover_j"), zip = folder / "in.zip", target = folder / "doa2u_new";
    CHECK(WriteFile(zip, BuildZip(entries)));
    CHECK(WriteFile(folder / "outside" / "keep.txt", "keep"));
    fs::create_directories(target / "doa2u");
    const std::string cmd = "mklink /J \"" + doa4::Utf8(target / "doa2u" / "j") + "\" \"" +
                            doa4::Utf8(folder / "outside") + "\" >nul 2>&1";
    CHECK(std::system(cmd.c_str()) == 0);
    const Run run = Unpack(zip, target, PinFor(entries));
    CHECK(run.r.outcome == Outcome::kOk);
    CHECK(Listing(target) == Expected(entries));
    CHECK(ReadFile(folder / "outside" / "keep.txt") == "keep");
  }
  Row("remove_tree_held_file");  // a file held open without delete sharing: false, with an error; the rest stays
  {
    CHECK(WriteFile(root / "t3" / "held.txt", "held"));
    std::ofstream hold(root / "t3" / "held.txt", std::ios::binary | std::ios::app);
    CHECK(bool(hold));
    err.clear();
    CHECK(!RemoveTreeNoLinks(root / "t3", &err));
    CHECK(!err.empty());
    CHECK(Exists(root / "t3" / "held.txt"));
    hold.close();
    CHECK(RemoveTreeNoLinks(root / "t3", &err));
    CHECK(!Exists(root / "t3"));
  }
#endif
}

// The production reader's round trip of tools/doa2u_asset.py's zip (Task 5 commits the fixture and its pin; until then
// the row reads them only when present; DOA2U_ASSET_FIXTURE_REQUIRED, from Task 5 on, makes an absent fixture FAIL).
static std::map<std::string, std::string> ReadPinFile(const fs::path& p) {
  std::map<std::string, std::string> kv;
  std::ifstream f(p, std::ios::binary);
  std::string line;
  while (std::getline(f, line)) {
    if (!line.empty() && line.back() == char(13)) line.pop_back();
    const size_t eq = line.find('=');
    if (eq != std::string::npos) kv[line.substr(0, eq)] = line.substr(eq + 1);
  }
  return kv;
}
static void TestUnpackAssetToolZip() {
#if !defined(_WIN32)
  return;  // fixtures/doa2u_asset_small.zip is a Windows fixture containing python.exe
#endif
  Row("unpack_asset_tool_zip");
  fs::path here = fs::path(__FILE__);
  if (here.is_relative()) here = fs::current_path() / here;
  const fs::path zip = here.parent_path() / "fixtures" / "doa2u_asset_small.zip";
  const fs::path pin_file = here.parent_path() / "fixtures" / "doa2u_asset_small.pin";
  const bool present = Exists(zip) && Exists(pin_file);
#ifdef DOA2U_ASSET_FIXTURE_REQUIRED
  CHECK(present);
#endif
  if (!present) {
    std::printf("unpack_asset_tool_zip: fixture absent, row not run\n");
    return;
  }
  const auto kv = ReadPinFile(pin_file);
  const auto get = [&](const char* k) {
    const auto it = kv.find(k);
    return it == kv.end() ? std::string() : it->second;
  };
  Pin pin;
  pin.name = get("name");
  pin.sha256 = get("sha256");
  pin.content_id = get("content_id");
  pin.zip_bytes = std::strtoull(get("zip_bytes").c_str(), nullptr, 10);
  pin.unpacked_bytes = std::strtoull(get("unpacked_bytes").c_str(), nullptr, 10);
  pin.files = uint32_t(std::strtoul(get("files").c_str(), nullptr, 10));
  pin.library_version = std::atoi(get("library_version").c_str());
  CHECK(pin.content_id.size() == 64 && pin.files > 0 && pin.unpacked_bytes > 0);
  const fs::path target = Fresh("asset") / "doa2u_new";
  const Run run = Unpack(zip, target, pin);
  CHECK(run.r.outcome == Outcome::kOk);
  CHECK_EQ_STR(run.r.detail, "");
  const auto marker = ReadMarker(target / "doa2u");
  CHECK(marker && marker->content_id == pin.content_id && marker->library_version == pin.library_version);
}

// tests/host/fixtures/doa2u_entry_names.txt: the table tools/doa2u_asset.py's copy of the name rules is held to too
// (test_release_tools.py test_asset_entry_names_table). A line: <verdict>\t<name>[\t<name>...], \xNN escapes in names;
// the names share one seen set, all but the last must be accepted, the last gets <verdict> ("ok" = accepted).
static std::string UnescapeHex(const std::string& s) {
  std::string out;
  for (size_t i = 0; i < s.size(); ++i) {
    if (s[i] == char(92) && i + 3 < s.size() &&s[i + 1] == 'x') {
      out.push_back(char(std::strtoul(s.substr(i + 2, 2).c_str(), nullptr, 16)));
      i += 3;
    } else {
      out.push_back(s[i]);
    }
  }
  return out;
}
static void TestEntryNamesTable() {
  Row("entry_names_table");
  fs::path here = fs::path(__FILE__);
  if (here.is_relative()) here = fs::current_path() / here;
  std::ifstream f(here.parent_path() / "fixtures" / "doa2u_entry_names.txt", std::ios::binary);
  CHECK(f.good());
  std::string line;
  int lineno = 0, rows = 0;
  std::set<std::string> verdicts;
  while (std::getline(f, line)) {
    ++lineno;
    if (line.empty() || line[0] == '#') continue;
    std::vector<std::string> fields;
    for (size_t start = 0;;) {
      const size_t tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos ? std::string::npos : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    const std::string want = fields[0] == "ok" ? "" : fields[0];
    verdicts.insert(want);
    std::set<std::string> seen;
    std::string got = "(no name)";
    for (size_t i = 1; i < fields.size(); ++i) {
      const std::string why = EntryProblem(UnescapeHex(fields[i]), 0, false, true, false, &seen);
      got = why;
      if (i + 1 < fields.size() && !why.empty()) {
        got = "an earlier name refused: " + why;
        break;
      }
    }
    CHECK_EQ_STR("line " + std::to_string(lineno) + ": " + got, "line " + std::to_string(lineno) + ": " + want);
    ++rows;
  }
  // the table is not vacuous: every name rule has a line, and so has an accepted name
  CHECK(rows >= 60);
  const std::set<std::string> every{"",
                                    "a control character",
                                    "a backslash",
                                    "a colon",
                                    "an absolute path",
                                    "outside doa2u/",
                                    "an empty name",
                                    "a folder entry",
                                    "an empty part",
                                    "a . part",
                                    "a .. part",
                                    "a part ending in a dot or space",
                                    "a reserved name",
                                    "a duplicate name"};
  CHECK(verdicts == every);
}

int main() {
  TestEntryProblemDirect();
  TestEntryNamesTable();
  TestUnpackOk();
  TestUnpackOkWidePath();
  TestUnpackOkLongPrefix();
  TestPathTooLong();
  TestRefuseEachNameShape();
  TestRefuseCrc();
  TestRefuseCountAndTotal();
  TestRefuseMarkerAndPython();
  TestCancel();
  TestLeftoverTargetReplaced();
  TestWriteError();
  TestFileAndFolderSameName();
  TestMarkerNotLast();
  TestNotAZip();
  TestMoreRefusals();
  TestReadMarker();
  TestRemoveTree();
  TestUnpackAssetToolZip();

  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
