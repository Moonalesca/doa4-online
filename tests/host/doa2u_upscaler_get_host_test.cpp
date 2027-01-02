// Host test for the download step of src/doa4_doa2u_importer_get.cpp with the second package, the upscaling program
// (kUpscalerPackage): its names, its texts, its own lock, and that neither package touches the other's folders. The step
// itself is tested in doa2u_importer_get_host_test.cpp. Built and run by run_doa2u_upscaler_get_test.bat. The GET, the
// SHA-256 and the unpack are fakes passed through GetDeps, with the contracts written in doa2u_importer_get_host_test.cpp.
// Every fixture lives under a private folder in %TEMP%. Last line: "PASSED: N checks, 0 failures" or "FAILED: ...".

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <thread>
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
#define CHECK_EQ_STR(actual, expected)                                                                         \
  do {                                                                                                         \
    ++g_checks;                                                                                                \
    const std::string a_{actual}, e_{expected};                                                                \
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
using Tree = std::map<std::string, std::string>;

// The names as they are on the player's disk, written out here: nothing below takes one from the package.
#if defined(_WIN32)
static const std::string kProgram = "realesrgan-ncnn-vulkan.exe";
#else
static const std::string kProgram = "realesrgan-ncnn-vulkan";
#endif
static const std::string kPinId = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
static const std::string kOldId(64, 'a');
static const std::string kSha(64, '5');

// ---- Folders ------------------------------------------------------------------------------------------------------
static fs::path TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() / ("d2u_upscaler_get_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  return root;
}
static bool WriteFile(const fs::path& p, const std::string& bytes) {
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
// Every file under `root`: its '/' path -> its bytes; a folder: "<path>/" -> "".
static Tree Listing(const fs::path& root) {
  Tree out;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    const std::string rel = doa4::Utf8Generic(it->path().lexically_relative(root));
    std::error_code sec;
    if (it->is_directory(sec)) {
      out[rel + "/"] = "";
    } else {
      out[rel] = ReadFile(it->path());
    }
  }
  return out;
}
static bool WriteTree(const fs::path& root, const Tree& tree) {
  bool ok = true;
  for (const auto& [name, bytes] : tree) {
    if (name.back() != '/') ok = WriteFile(root / doa4::PathFromUtf8(name), bytes) && ok;
  }
  return ok;
}
static fs::path NewExe(const std::string& what) {
  static int n = 0;
  const fs::path exe = TempRoot() / (std::to_string(++n) + "_" + what) / "game";
  std::error_code ec;
  fs::create_directories(exe, ec);
  return exe;
}
static std::string MarkerText(const std::string& id) { return "{\"content_id\": \"" + id + "\", \"library_version\": 1}\n"; }
static Tree OldTree() {
  return {{kProgram, "old program"}, {"models/", ""}, {"models/m.bin", "old model"}, {"upscaler.json", MarkerText(kOldId)}};
}
static Tree NewTree() {
  return {{kProgram, "new program"}, {"models/", ""}, {"models/m.bin", "new model"}, {"upscaler.json", MarkerText(kPinId)}};
}
// The importer beside it, with everything one of its downloads can leave: the upscaler's step must not touch any of it.
static Tree ImporterFolders() {
  return {{"doa2u/", ""},          {"doa2u/importer.json", MarkerText(kOldId)}, {"doa2u.old/", ""},
          {"doa2u.old/a", "old"},  {"doa2u_new/", ""},                          {"doa2u_new/b", "new"},
          {"doa2u_download/", ""}, {"doa2u_download/c.part", "part"}};
}
static Tree UpscalerFolders() {
  return {{"upscaler/", ""},         {"upscaler/" + kProgram, "program"}, {"upscaler.old/", ""},
          {"upscaler.old/a", "old"}, {"upscaler_new/", ""},               {"upscaler_new/b", "new"},
          {"upscaler_download/", ""}, {"upscaler_download/c.part", "part"}};
}
// The entries of <exe> whose first part starts with `prefix`.
static Tree Under(const fs::path& exe, const std::string& prefix) {
  Tree out;
  for (const auto& [name, bytes] : Listing(exe)) {
    if (name.rfind(prefix, 0) == 0) out[name] = bytes;
  }
  return out;
}

// ---- Fakes --------------------------------------------------------------------------------------------------------
static const std::string& ZipBytes() {
  static const std::string bytes(1500000, 'z');
  return bytes;
}
static Pin TestPin() {
  Pin p;
  p.name = "DOA2U-upscaler-0123456789ab.zip";
  p.sha256 = kSha;
  p.zip_bytes = ZipBytes().size();
  p.unpacked_bytes = 40000000;
  p.files = 3;
  p.content_id = kPinId;
  p.library_version = 1;
  return p;
}
struct Fakes {
  std::string error;  // non-empty: the GET fails with it before any byte
  std::string body = ZipBytes();
  UnpackResult unpack_result{UnpackResult::Outcome::kOk, "", ""};
  int gets = 0, unpacks = 0;
  std::string url;
  fs::path zip, target;

  GetDeps Deps() {
    GetDeps d;
    d.get = [this](const std::string& u, bool, const doa4::updater::Sink& sink, std::string* e) {
      ++gets;
      url = u;
      if (!error.empty()) {
        *e = error;
        return false;
      }
      for (size_t i = 0; i < body.size(); i += 65536) {
        const std::string chunk = body.substr(i, 65536);
        if (!sink(chunk.data(), chunk.size())) {
          *e = "stopped";
          return false;
        }
      }
      return true;
    };
    d.sha256 = [](const fs::path& f, std::string*) { return ReadFile(f) == ZipBytes() ? kSha : std::string(64, '6'); };
    d.unpack = [this](const fs::path& z, const fs::path& t, const Pin&, const std::function<bool()>&,
                      const std::function<void(uint32_t, uint32_t)>&) {
      ++unpacks;
      zip = z;
      target = t;
      Tree tree;
      for (const auto& [name, bytes] : NewTree()) tree["upscaler/" + name] = bytes;
      WriteTree(t, tree);
      return unpack_result;
    };
    d.repo = "owner/repo";
    d.tag = "alpha-v1.2.3";
    return d;
  }
};
static GetResult Run(const fs::path& exe, Fakes& f, int swap_fail_at = -1, bool cancelled = false) {
  return GetPackage(kUpscalerPackage, exe, TestPin(), f.Deps(), [cancelled] { return cancelled; }, {}, swap_fail_at);
}

// ---- Rows ---------------------------------------------------------------------------------------------------------
static void TestNames() {
  Row("names");
  // what the importer has always been called on disk and in the system: written out, so that no edit moves it unseen
  CHECK_EQ_STR(kImporterPackage.folder, "doa2u");
  CHECK_EQ_STR(kImporterPackage.marker, "importer.json");
  CHECK_EQ_STR(kImporterPackage.required_file, kPythonRel);
  CHECK_EQ_STR(kImporterPackage.required_name, "python.exe");
  CHECK_EQ_STR(kImporterPackage.lock_name, "doa4-doa2u-importer-");
  CHECK_EQ_STR(OldFolder(kImporterPackage), "doa2u.old");
  CHECK_EQ_STR(NewFolder(kImporterPackage), "doa2u_new");
  CHECK_EQ_STR(DownloadFolder(kImporterPackage), "doa2u_download");
  CHECK_EQ_STR(InUseText(kImporterPackage), kInUseText);
  // the flows make and remove the importer's work folders by these constants
  CHECK_EQ_STR(OldFolder(kImporterPackage), kOldFolder);
  CHECK_EQ_STR(NewFolder(kImporterPackage), kNewFolder);
  CHECK_EQ_STR(DownloadFolder(kImporterPackage), kDownloadFolder);

  CHECK_EQ_STR(OldFolder(kUpscalerPackage), "upscaler.old");
  CHECK_EQ_STR(NewFolder(kUpscalerPackage), "upscaler_new");
  CHECK_EQ_STR(DownloadFolder(kUpscalerPackage), "upscaler_download");
  CHECK_EQ_STR(InUseText(kUpscalerPackage), "the upscaler folder is in use");
  const fs::path exe = NewExe("names");
  CHECK(RequiredFile(kUpscalerPackage, exe) == exe / "upscaler" / kProgram);
}

static void TestDecide() {
  Row("decide");
  const std::string pin_marker = MarkerText(kPinId);
  struct State {
    const char* name;
    Tree files;  // under <exe>
    Need with_pin, without_pin;
  };
  const std::vector<State> states = {
      {"nothing", {}, Need::kDownload, Need::kMissing},
      {"the pin's", {{"upscaler/upscaler.json", pin_marker}, {"upscaler/" + kProgram, "p"}}, Need::kUse, Need::kUse},
      {"put there by hand", {{"upscaler/" + kProgram, "p"}}, Need::kDownload, Need::kUse},
      {"an older one", {{"upscaler/upscaler.json", MarkerText(kOldId)}, {"upscaler/" + kProgram, "p"}}, Need::kDownload, Need::kUse},
      {"the program gone", {{"upscaler/upscaler.json", pin_marker}}, Need::kDownload, Need::kMissing},
      {"a folder of the program's name", {{"upscaler/upscaler.json", pin_marker}, {"upscaler/" + kProgram + "/x", "p"}},
       Need::kDownload, Need::kMissing},
      {"the importer's marker name", {{"upscaler/importer.json", pin_marker}, {"upscaler/" + kProgram, "p"}}, Need::kDownload, Need::kUse},
      {"in the importer's folder", {{"doa2u/upscaler.json", pin_marker}, {"doa2u/" + kProgram, "p"}}, Need::kDownload, Need::kMissing},
      {"only the importer", {{"doa2u/importer.json", pin_marker}, {std::string("doa2u/") + kPythonRel, "py"}}, Need::kDownload, Need::kMissing},
  };
  for (const State& s : states) {
    const fs::path exe = NewExe("decide");
    CHECK(WriteTree(exe, s.files));
    const Need a = Decide(kUpscalerPackage, exe, TestPin()), b = Decide(kUpscalerPackage, exe, std::nullopt);
    if (a != s.with_pin || b != s.without_pin) std::printf("  state \"%s\": with pin %d, without %d\n", s.name, int(a), int(b));
    CHECK(a == s.with_pin);
    CHECK(b == s.without_pin);
  }
}

static void TestGetOk() {
  for (const bool with_old : {true, false}) {
    Row(with_old ? "get_ok" : "get_ok_first");
    const fs::path exe = NewExe("ok");
    CHECK(WriteTree(exe, ImporterFolders()));
    if (with_old) CHECK(WriteTree(exe / "upscaler", OldTree()));
    Fakes f;
    const GetResult r = Run(exe, f);
    CHECK(r.outcome == Outcome::kOk);
    CHECK(r.downloaded);
    CHECK_EQ_STR(r.log, "");
    CHECK(f.gets == 1 && f.unpacks == 1);
    CHECK_EQ_STR(f.url, "https://github.com/owner/repo/releases/download/alpha-v1.2.3/DOA2U-upscaler-0123456789ab.zip");
    CHECK(f.zip == exe / "upscaler_download" / "DOA2U-upscaler-0123456789ab.zip.part");
    CHECK(f.target == exe / "upscaler_new");
    CHECK(Listing(exe / "upscaler") == NewTree());
    CHECK(Under(exe, "upscaler.").empty() && Under(exe, "upscaler_").empty());
    CHECK(Under(exe, "doa2u") == ImporterFolders());
    CHECK(Decide(kUpscalerPackage, exe, TestPin()) == Need::kUse);
    // and nothing more is requested
    const GetResult again = Run(exe, f);
    CHECK(again.outcome == Outcome::kOk && !again.downloaded && f.gets == 1);
    CHECK_EQ_STR(again.log, "the current upscaler is already in place: nothing downloaded");
  }
}

static void TestGetFails() {
  using C = FailCause;
  struct Case {
    const char* row;
    std::function<void(Fakes&)> setup;
    Outcome outcome;
    C cause;
    std::string detail;
    int swap_fail_at = -1;
  };
  const std::vector<Case> cases = {
      // the pinned file is not on the release (it is uploaded by hand, before the game's release)
      {"fail 404", [](Fakes& f) { f.error = "HTTP 404"; }, Outcome::kDownloadFailed, C::kNoFileYet, "this release has no upscaler file yet"},
      {"fail no answer", [](Fakes& f) { f.error = "no answer (12007)"; }, Outcome::kDownloadFailed, C::kNetwork, "no answer (12007)"},
      {"fail other bytes", [](Fakes& f) { f.body[70000] = 'y'; }, Outcome::kDownloadFailed, C::kNetwork, "the download was damaged"},
      {"fail unpack",
       [](Fakes& f) { f.unpack_result = {UnpackResult::Outcome::kRefused, "upscaler/x: damaged", ""}; }, Outcome::kUnpackFailed, C::kNone,
       "upscaler/x: damaged"},
      {"fail swap step 1", [](Fakes&) {}, Outcome::kUnpackFailed, C::kNone, "the upscaler folder is in use", 1},
      {"fail swap step 2", [](Fakes&) {}, Outcome::kUnpackFailed, C::kNone, "the upscaler folder is in use", 2},
  };
  for (const Case& c : cases) {
    Row(c.row);
    const fs::path exe = NewExe("fail");
    CHECK(WriteTree(exe, ImporterFolders()));
    CHECK(WriteTree(exe / "upscaler", OldTree()));
    Fakes f;
    c.setup(f);
    const GetResult r = Run(exe, f, c.swap_fail_at);
    CHECK(r.outcome == c.outcome);
    CHECK(r.cause == c.cause);
    CHECK_EQ_STR(r.detail, c.detail);
    CHECK(!r.downloaded);
    CHECK(f.gets == 1);  // one request, whatever came of it
    CHECK(Listing(exe / "upscaler") == OldTree());
    CHECK(Under(exe, "upscaler.").empty() && Under(exe, "upscaler_").empty());
    CHECK(Under(exe, "doa2u") == ImporterFolders());
  }
  Row("fail cancelled");
  {
    const fs::path exe = NewExe("cancel");
    Fakes f;
    const GetResult r = Run(exe, f, -1, true);
    CHECK(r.outcome == Outcome::kCancelled);
    CHECK(Listing(exe).empty());
  }
  Row("fail rename back");  // the old one stays in upscaler.old and the next start puts it back
  {
    const fs::path exe = NewExe("back");
    CHECK(WriteTree(exe / "upscaler", OldTree()));
    Fakes f;
    const GetResult r = Run(exe, f, 3);
    CHECK_EQ_STR(r.detail, "the upscaler folder is in use");
    CHECK(r.log.find("the next start puts the old upscaler back") != std::string::npos);
    CHECK(!Exists(exe / "upscaler") && Listing(exe / "upscaler.old") == OldTree());
    CHECK(CleanUpAtStart(kUpscalerPackage, exe) ==
          std::vector<std::string>{"renamed upscaler.old back to upscaler (a download had stopped between its renames)"});
    CHECK(Listing(exe / "upscaler") == OldTree() && !Exists(exe / "upscaler.old"));
  }
}

// Holds the package's lock on another thread (a mutex can be taken again by the thread that has it) while body runs.
static void WhileLocked(const Package& package, const fs::path& exe, const std::function<void()>& body) {
  bool held = false;
  std::thread([&] {
    const FolderLock lock(package, exe);
    held = lock.held();
    std::thread(body).join();
  }).join();
  CHECK(held);
}

static void TestLock() {
  Row("lock");
  const fs::path exe = NewExe("lock");
  Tree all = ImporterFolders();
  all.merge(UpscalerFolders());
  CHECK(WriteTree(exe, all));
  CHECK(Listing(exe) == all);
  WhileLocked(kUpscalerPackage, exe, [&] {
    Fakes f;
    const GetResult r = Run(exe, f);
    CHECK(r.outcome == Outcome::kDownloadFailed && r.cause == FailCause::kOtherCopy);
    CHECK_EQ_STR(r.detail, "another copy of the game is downloading the upscaler");
    CHECK_EQ_STR(r.log, "the upscaler lock is held: nothing touched");
    CHECK(f.gets == 0);
    CHECK(CleanUpAtStart(kUpscalerPackage, exe) ==
          std::vector<std::string>{"another copy of the game holds the upscaler lock: nothing cleaned"});
    CHECK(Listing(exe) == all);  // in use: nothing was deleted
    CHECK(FolderLock(exe).held());  // the importer's lock is another one, by both ways to ask for it
    CHECK(FolderLock(kImporterPackage, exe).held());
  });
  WhileLocked(kImporterPackage, exe, [&] {
    CHECK(!FolderLock(exe).held());
    CHECK(FolderLock(kUpscalerPackage, exe).held());
  });
  CHECK(FolderLock(kUpscalerPackage, exe).held());
}

static void TestCleanUp() {
  Row("cleanup");
  Tree all = ImporterFolders();
  all.merge(UpscalerFolders());
  {
    const fs::path exe = NewExe("cleanup");
    CHECK(WriteTree(exe, all));
    CHECK(CleanUpAtStart(kUpscalerPackage, exe) ==
          (std::vector<std::string>{"removed upscaler.old", "removed upscaler_new", "removed upscaler_download"}));
    CHECK(Under(exe, "doa2u") == ImporterFolders());
    CHECK(Under(exe, "upscaler") == (Tree{{"upscaler/", ""}, {"upscaler/" + kProgram, "program"}}));
    CHECK(CleanUpAtStart(kUpscalerPackage, exe).empty());
  }
  {
    const fs::path exe = NewExe("cleanup_importer");
    CHECK(WriteTree(exe, all));
    CHECK(CleanUpAtStart(exe) == (std::vector<std::string>{"removed doa2u.old", "removed doa2u_new", "removed doa2u_download"}));
    CHECK(Under(exe, "upscaler") == UpscalerFolders());
  }
}

static void TestRemoveWorkFolder() {
  Row("remove_work_folder");
  const fs::path exe = NewExe("remove");
  Tree all = ImporterFolders();
  all.merge(UpscalerFolders());
  CHECK(WriteTree(exe, all));
  std::string error;
  for (const char* name : {"doa2u.old", "doa2u_new", "doa2u_download", "upscaler", "doa2u", "", "models"}) {
    error.clear();
    CHECK(!RemoveWorkFolder(kUpscalerPackage, exe, name, &error));
    CHECK_EQ_STR(error, "not a work folder: \"" + std::string(name) + "\"");
  }
  for (const char* name : {"upscaler.old", "upscaler_new", "upscaler_download"}) CHECK(!RemoveWorkFolder(exe, name, &error));
  CHECK(Listing(exe) == all);
  CHECK(RemoveWorkFolder(kUpscalerPackage, exe, "upscaler_new", &error));
  CHECK(!Exists(exe / "upscaler_new") && Exists(exe / "upscaler.old"));
}

// The program runs while a newer package is put in place. The program here is a copy of this test, which waits. Windows
// lets a folder be renamed while a program in it runs, but not while it is some process's current folder.
static void TestProgramRunning(const char* self) {
#ifdef _WIN32
  for (const bool in_folder : {false, true}) {
    Row(in_folder ? "program_running_in_its_folder" : "program_running");
    const fs::path exe = NewExe("running");
    Tree tree = OldTree();
    tree[kProgram] = ReadFile(fs::path(self));
    CHECK(tree[kProgram].size() > 10000);
    CHECK(WriteTree(exe / "upscaler", tree));
    std::wstring line = L"\"" + (exe / "upscaler" / kProgram).wstring() + L"\" --wait";
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    const bool started = CreateProcessW(nullptr, line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
                                        (in_folder ? exe / "upscaler" : exe).c_str(), &si, &pi) != 0;
    CHECK(started);
    if (!started) return;
    CHECK(WaitForSingleObject(pi.hProcess, 200) == WAIT_TIMEOUT);
    Fakes f;
    const GetResult r = Run(exe, f);
    CHECK(WaitForSingleObject(pi.hProcess, 0) == WAIT_TIMEOUT);  // it still ran when the step ended
    if (in_folder) {
      CHECK(r.outcome == Outcome::kUnpackFailed);
      CHECK_EQ_STR(r.detail, "the upscaler folder is in use");
      CHECK(Listing(exe / "upscaler") == tree);
      CHECK(Under(exe, "upscaler.").empty() && Under(exe, "upscaler_").empty());
    } else {
      CHECK(r.outcome == Outcome::kOk && r.downloaded);
      CHECK(r.log.find("left upscaler.old for the next start: ") == 0);
      CHECK(Listing(exe / "upscaler") == NewTree());
      CHECK(ReadFile(exe / "upscaler.old" / kProgram) == tree[kProgram]);  // the running one, whole
    }
    TerminateProcess(pi.hProcess, 0);
    WaitForSingleObject(pi.hProcess, 5000);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (!in_folder) CHECK(CleanUpAtStart(kUpscalerPackage, exe) == std::vector<std::string>{"removed upscaler.old"});
    Fakes f2;
    CHECK(Run(exe, f2).outcome == Outcome::kOk);
    CHECK(Listing(exe / "upscaler") == NewTree());
    CHECK(Under(exe, "upscaler.").empty() && Under(exe, "upscaler_").empty());
  }
#else
  (void)self;
#endif
}

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--wait") {
    std::this_thread::sleep_for(std::chrono::seconds(30));
    return 0;
  }
  TestNames();
  TestDecide();
  TestGetOk();
  TestGetFails();
  TestLock();
  TestCleanUp();
  TestRemoveWorkFolder();
  TestProgramRunning(argv[0]);

  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
