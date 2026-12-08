// Host test for src/doa4_portable.{h,cpp}: pure portable path helpers and
// ResolveUserData. Built and run by run_portable_test.bat (Windows) and
// tools/run_host_tests_posix.py (Linux).

#include "../../src/doa4_portable.h"
#include "../../src/doa4_utf8.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

namespace fs = std::filesystem;
using namespace doa4::portable;
using doa4::gamefiles::UserDataSource;

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

struct TempDirGuard {
  fs::path dir;
  ~TempDirGuard() {
    if (!dir.empty()) {
      std::error_code ec;
      fs::remove_all(dir, ec);
    }
  }
};

static void TestIsInsideOrEqual() {
  // Equal paths (with and without trailing slash / dot).
  CHECK(IsInsideOrEqual(fs::path("base/DOA4"), fs::path("base/DOA4")));
  CHECK(IsInsideOrEqual(fs::path("base/DOA4/"), fs::path("base/DOA4")));
  CHECK(IsInsideOrEqual(fs::path("base/DOA4"), fs::path("base/DOA4/")));
  CHECK(IsInsideOrEqual(fs::path("base/DOA4/."), fs::path("base/DOA4")));

  // Child paths and nested "..".
  CHECK(IsInsideOrEqual(fs::path("base/DOA4/user"), fs::path("base/DOA4")));
  CHECK(IsInsideOrEqual(fs::path("base/DOA4/a/b/c"), fs::path("base/DOA4")));
  CHECK(IsInsideOrEqual(fs::path("base/DOA4/a/../user"), fs::path("base/DOA4")));

  // Sibling prefix traps and escapes.
  CHECK(!IsInsideOrEqual(fs::path("base/DOA4_old"), fs::path("base/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("base/DOA4_old/user"), fs::path("base/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("base/DOA4/a/../../DOA4_old"), fs::path("base/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("base/DOA4/.."), fs::path("base/DOA4")));

  // Parent is NOT inside child.
  CHECK(!IsInsideOrEqual(fs::path("base"), fs::path("base/DOA4")));

  // Empty paths.
  CHECK(!IsInsideOrEqual(fs::path{}, fs::path("base/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("base/DOA4"), fs::path{}));
  CHECK(!IsInsideOrEqual(fs::path{}, fs::path{}));

  // Relative dot and ".." escape.
  CHECK(IsInsideOrEqual(fs::path("."), fs::path(".")));
  CHECK(IsInsideOrEqual(fs::path("sub/file"), fs::path(".")));
  CHECK(!IsInsideOrEqual(fs::path("../escape"), fs::path(".")));

#ifdef _WIN32
  CHECK(IsInsideOrEqual(fs::path("c:/Games/DOA4/user"), fs::path("C:\\Games\\DOA4")));
  CHECK(IsInsideOrEqual(fs::path("c:/games/doa4/user/"), fs::path("C:\\Games\\DOA4")));
  CHECK(IsInsideOrEqual(fs::path("c:\\games\\doa4"), fs::path("C:\\Games\\DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("C:\\Games\\DOA4_old"), fs::path("C:\\Games\\DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("c:/games/doa4_old/user"), fs::path("C:\\Games\\DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("D:\\Games\\DOA4\\user"), fs::path("C:\\Games\\DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("Games/DOA4"), fs::path("C:\\Games\\DOA4")));
#else
  CHECK(IsInsideOrEqual(fs::path("/Games/DOA4/user"), fs::path("/Games/DOA4")));
  CHECK(IsInsideOrEqual(fs::path("/Games/DOA4/user/"), fs::path("/Games/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("/Games/DOA4_old"), fs::path("/Games/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("/games/doa4/user"), fs::path("/Games/DOA4")));
  CHECK(!IsInsideOrEqual(fs::path("Games/DOA4"), fs::path("/Games/DOA4")));
#endif
}

static void TestResolveAndFormatSavedPath() {
#ifdef _WIN32
  const fs::path exe_dir("C:\\Games\\DOA4");
  const fs::path moved_exe_dir("D:\\Portable\\DOA4");
  const fs::path outside_dir("E:\\Discs\\DOA4_files");
  const fs::path sibling_dir("C:\\Games\\DOA4_old");
#else
  const fs::path exe_dir("/opt/Games/DOA4");
  const fs::path moved_exe_dir("/home/user/Portable/DOA4");
  const fs::path outside_dir("/mnt/discs/DOA4_files");
  const fs::path sibling_dir("/opt/Games/DOA4_old");
#endif

  // ResolveSavedPath: relative, empty, absolute outside, moved exe_dir.
  CHECK(ResolveSavedPath(exe_dir, fs::path{}).empty());
  CHECK(ResolveSavedPath(exe_dir, fs::path("game")) == (exe_dir / "game").lexically_normal());
  CHECK(ResolveSavedPath(exe_dir, fs::path("sub/game")) ==
        (exe_dir / "sub" / "game").lexically_normal());
  CHECK(ResolveSavedPath(exe_dir, outside_dir) == outside_dir.lexically_normal());
  CHECK(ResolveSavedPath(moved_exe_dir, fs::path("game")) ==
        (moved_exe_dir / "game").lexically_normal());
  CHECK(ResolveSavedPath(fs::path{}, fs::path("game")) == fs::path("game").lexically_normal());

  // FormatSavedPath: empty, inside, nested, equal, outside, sibling trap.
  CHECK(FormatSavedPath(exe_dir, fs::path{}).empty());
  CHECK(FormatSavedPath(exe_dir, exe_dir / "game") == "game");
  CHECK(FormatSavedPath(exe_dir, exe_dir / "sub" / "game") == "sub/game");
  CHECK(FormatSavedPath(exe_dir, exe_dir) == ".");
  CHECK(FormatSavedPath(exe_dir, outside_dir) == doa4::Utf8Generic(outside_dir.lexically_normal()));
  CHECK(FormatSavedPath(exe_dir, sibling_dir) == doa4::Utf8Generic(sibling_dir.lexically_normal()));

  // Round-trip portability after moving exe_dir.
  const std::string saved_game = FormatSavedPath(exe_dir, exe_dir / "game");
  CHECK(saved_game == "game");
  CHECK(ResolveSavedPath(moved_exe_dir, doa4::PathFromUtf8(saved_game)) ==
        (moved_exe_dir / "game").lexically_normal());

#ifdef _WIN32
  CHECK(FormatSavedPath(exe_dir, fs::path("c:/games/doa4/game")) == "game");
  CHECK(FormatSavedPath(exe_dir, fs::path("c:/games/doa4/sub/game/")) == "sub/game");
  CHECK(FormatSavedPath(exe_dir, fs::path("c:/games/doa4")) == ".");
#endif
}

static void TestFilesystemHelpers() {
  const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
  TempDirGuard guard{fs::temp_directory_path() /
                     ("doa4_portable_host_test_" + std::to_string(stamp))};
  std::error_code ec;
  fs::remove_all(guard.dir, ec);
  CHECK(fs::create_directories(guard.dir, ec) && !ec);

  // DirHasContent: non-existent, empty, file, empty subdir, regular file path.
  const fs::path missing = guard.dir / "does_not_exist";
  CHECK(!DirHasContent(missing));

  const fs::path empty_dir = guard.dir / "empty";
  CHECK(fs::create_directory(empty_dir, ec) && !ec);
  CHECK(!DirHasContent(empty_dir));

  const fs::path with_subdir = guard.dir / "with_subdir";
  CHECK(fs::create_directories(with_subdir / "child", ec) && !ec);
  CHECK(DirHasContent(with_subdir));

  const fs::path with_file = guard.dir / "with_file";
  CHECK(fs::create_directory(with_file, ec) && !ec);
  {
    std::ofstream f(with_file / "save.bin", std::ios::binary);
    f << "ok";
  }
  CHECK(DirHasContent(with_file));
  CHECK(!DirHasContent(with_file / "save.bin"));

  // IsDirWritable: writable temp dir leaves no probe file; missing/file -> false.
  const fs::path writable_dir = guard.dir / "writable";
  CHECK(fs::create_directory(writable_dir, ec) && !ec);
  CHECK(IsDirWritable(writable_dir));
  CHECK(!DirHasContent(writable_dir));
  CHECK(!IsDirWritable(missing));
  CHECK(!IsDirWritable(with_file / "save.bin"));
  CHECK(!IsDirWritable(fs::path{}));

  // IsSameVolume: existing and non-existent children under temp dir.
  CHECK(IsSameVolume(empty_dir, with_file));
  CHECK(IsSameVolume(empty_dir, guard.dir / "future" / "nested"));
  CHECK(IsSameVolume(guard.dir / "future_a" / "x", guard.dir / "future_b" / "y"));
  CHECK(!IsSameVolume(fs::path{}, empty_dir));
  CHECK(!IsSameVolume(empty_dir, fs::path{}));
}

static void TestResolveUserData() {
#ifdef _WIN32
  const fs::path exe_dir("C:\\Games\\DOA4");
  const fs::path legacy_dir("C:\\Users\\player\\AppData\\Roaming\\DOA4");
  const fs::path cli_dir("D:\\CustomUser");
#else
  const fs::path exe_dir("/opt/Games/DOA4");
  const fs::path legacy_dir("/home/player/.local/share/DOA4");
  const fs::path cli_dir("/mnt/custom_user");
#endif
  const fs::path expected_portable = (exe_dir / "user").lexically_normal();

  // 1. CLI --user_data_root wins over everything.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.cli_dir = cli_dir;
    in.saved_dir = fs::path("user");
    in.exe_writable = true;
    in.portable_has_content = true;
    in.legacy_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == cli_dir);
    CHECK(d.source == UserDataSource::kCommandLine);
    CHECK(!d.used_legacy_fallback);
  }

  // 2. Saved doa4_user_data relative "user" resolves to exe_dir / "user".
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.saved_dir = fs::path("user");
    in.exe_writable = true;
    in.legacy_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == expected_portable);
    CHECK(d.source == UserDataSource::kSaved);
    CHECK(!d.used_legacy_fallback);
  }

  // 3. Saved doa4_user_data absolute legacy path returns that path.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.saved_dir = legacy_dir;
    in.exe_writable = true;
    in.portable_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == legacy_dir.lexically_normal());
    CHECK(d.source == UserDataSource::kSaved);
    CHECK(!d.used_legacy_fallback);
  }

  // 4. Fresh install: writable exe_dir, neither portable nor legacy has content.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.exe_writable = true;
    in.portable_has_content = false;
    in.legacy_has_content = false;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == expected_portable);
    CHECK(d.source == UserDataSource::kDefault);
    CHECK(!d.used_legacy_fallback);
  }

  // 5. Upgrading player: writable exe_dir, no portable content, legacy has content.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.exe_writable = true;
    in.portable_has_content = false;
    in.legacy_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == legacy_dir);
    CHECK(d.source == UserDataSource::kDefault);
    CHECK(d.used_legacy_fallback);
  }

  // 6. Already portable: portable has content even when legacy also has content.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.exe_writable = true;
    in.portable_has_content = true;
    in.legacy_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == expected_portable);
    CHECK(d.source == UserDataSource::kDefault);
    CHECK(!d.used_legacy_fallback);
  }

  // 7. Read-only exe dir: falls back to legacy_dir, used_legacy_fallback == false.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.exe_writable = false;
    in.portable_has_content = false;
    in.legacy_has_content = false;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == legacy_dir);
    CHECK(d.source == UserDataSource::kDefault);
    CHECK(!d.used_legacy_fallback);
  }

  // Extra: read-only exe dir with legacy content -> still legacy_dir, used_legacy_fallback == false.
  {
    UserDataInputs in;
    in.exe_dir = exe_dir;
    in.legacy_dir = legacy_dir;
    in.exe_writable = false;
    in.portable_has_content = false;
    in.legacy_has_content = true;
    const UserDataDecision d = ResolveUserData(in);
    CHECK(d.path == legacy_dir);
    CHECK(d.source == UserDataSource::kDefault);
    CHECK(!d.used_legacy_fallback);
  }
}

int main() {
  TestIsInsideOrEqual();
  TestResolveAndFormatSavedPath();
  TestFilesystemHelpers();
  TestResolveUserData();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
