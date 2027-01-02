// Host test for src/doa4_rename_noreplace.h (POSIX renameat2(RENAME_NOREPLACE) unsupported-fs fallback
// and OS RenameNoReplace behavior). Built and run by run_rename_noreplace_test.bat and the Linux POSIX runner.

#include "../../src/doa4_rename_noreplace.h"

#include <cerrno>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#if !defined(_WIN32)
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;
namespace rn = doa4::rename_noreplace;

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

static fs::path MakeTempRoot() {
  const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
  const fs::path root = fs::temp_directory_path() / ("doa4_rename_noreplace_test_" + std::to_string(stamp));
  std::error_code ec;
  fs::create_directories(root, ec);
  return root;
}

static void WriteText(const fs::path& p, const std::string& s) {
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(s.data(), static_cast<std::streamsize>(s.size()));
}

static std::string ReadText(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}

// Reproduces the exact eCryptfs/FUSE failure from the Linux report:
// renameat2(..., RENAME_NOREPLACE) returns EINVAL (errno 22) for a valid sibling directory rename.
static void TestFallbackOnUnsupportedErrors(const fs::path& root) {
  const int unsupported[] = {EINVAL, ENOSYS, ENOTSUP, EOPNOTSUPP};
  for (int i = 0; i < 4; ++i) {
    const int code = unsupported[i];
    const fs::path dir = root / ("fb_" + std::to_string(i));
    fs::create_directories(dir / "doax2_suits.new");
    WriteText(dir / "doax2_suits.new" / "manifest.txt", "suits_v1");
    const fs::path from = dir / "doax2_suits.new";
    const fs::path to = dir / "doax2_suits";

    int atomic_calls = 0;
    int probe_calls = 0;
    int plain_calls = 0;
    const int rc = rn::RenameNoReplaceWith(
        from, to,
        [&](const fs::path&, const fs::path&) {
          ++atomic_calls;
          return code;
        },
        [&](const fs::path& dst, int* probe_err) {
          ++probe_calls;
          std::error_code ec;
          const fs::file_status st = fs::symlink_status(dst, ec);
          if (st.type() != fs::file_type::not_found) {
            *probe_err = 0;
            return true;
          }
          *probe_err = 0;
          return false;
        },
        [&](const fs::path& src, const fs::path& dst) {
          ++plain_calls;
          std::error_code ec;
          fs::rename(src, dst, ec);
          return ec ? EIO : 0;
        });

    CHECK(rc == 0);
    CHECK(atomic_calls == 1);
    CHECK(probe_calls == 1);
    CHECK(plain_calls == 1);
    CHECK(!fs::exists(from));
    CHECK(fs::is_directory(to));
    CHECK(ReadText(to / "manifest.txt") == "suits_v1");
  }
}

// When fallback runs and `to` already exists, it MUST return EEXIST without calling plain_rename.
static void TestFallbackRefusesExistingTarget(const fs::path& root) {
  const fs::path dir = root / "fb_exists";
  fs::create_directories(dir / "src_dir");
  fs::create_directories(dir / "dst_dir");
  WriteText(dir / "src_dir" / "a.txt", "new");
  WriteText(dir / "dst_dir" / "a.txt", "old");

  int plain_calls = 0;
  const int rc = rn::RenameNoReplaceWith(
      dir / "src_dir", dir / "dst_dir",
      [](const fs::path&, const fs::path&) { return EINVAL; },
      [](const fs::path& dst, int* probe_err) {
        *probe_err = 0;
        return fs::exists(dst);
      },
      [&](const fs::path&, const fs::path&) {
        ++plain_calls;
        return 0;
      });

  CHECK(rc == EEXIST);
  CHECK(plain_calls == 0);
  CHECK(ReadText(dir / "src_dir" / "a.txt") == "new");
  CHECK(ReadText(dir / "dst_dir" / "a.txt") == "old");
}

// Real errors from atomic_noreplace (EEXIST, EBUSY, EACCES, EXDEV, ENOENT) must NOT trigger fallback.
static void TestRealErrorsDoNotFallback() {
  const int real_errors[] = {EEXIST, EBUSY, EACCES, EXDEV, ENOENT};
  for (int code : real_errors) {
    int probe_calls = 0;
    int plain_calls = 0;
    const int rc = rn::RenameNoReplaceWith(
        "a", "b",
        [code](const fs::path&, const fs::path&) { return code; },
        [&](const fs::path&, int* probe_err) {
          ++probe_calls;
          *probe_err = 0;
          return false;
        },
        [&](const fs::path&, const fs::path&) {
          ++plain_calls;
          return 0;
        });
    CHECK(rc == code);
    CHECK(probe_calls == 0);
    CHECK(plain_calls == 0);
  }
}

// If probing `to` fails with a non-ENOENT error (e.g. EACCES or ENOTDIR), return that error and do not rename.
static void TestProbeErrorAbortsFallback() {
  int plain_calls = 0;
  const int rc = rn::RenameNoReplaceWith(
      "a", "b",
      [](const fs::path&, const fs::path&) { return EINVAL; },
      [](const fs::path&, int* probe_err) {
        *probe_err = EACCES;
        return false;
      },
      [&](const fs::path&, const fs::path&) {
        ++plain_calls;
        return 0;
      });
  CHECK(rc == EACCES);
  CHECK(plain_calls == 0);
}

// If atomic succeeds, neither probe nor plain_rename is called.
static void TestAtomicSuccessSkipsFallback() {
  int probe_calls = 0;
  int plain_calls = 0;
  const int rc = rn::RenameNoReplaceWith(
      "a", "b",
      [](const fs::path&, const fs::path&) { return 0; },
      [&](const fs::path&, int* probe_err) {
        ++probe_calls;
        *probe_err = 0;
        return false;
      },
      [&](const fs::path&, const fs::path&) {
        ++plain_calls;
        return 0;
      });
  CHECK(rc == 0);
  CHECK(probe_calls == 0);
  CHECK(plain_calls == 0);
}

// When atomic returns EINVAL on a genuine invalid rename (e.g. missing source or subdir), plain_rename error is preserved.
static void TestPlainRenameErrorPreserved() {
  const int rc = rn::RenameNoReplaceWith(
      "missing", "target",
      [](const fs::path&, const fs::path&) { return EINVAL; },
      [](const fs::path&, int* probe_err) {
        *probe_err = 0;
        return false;
      },
      [](const fs::path&, const fs::path&) { return ENOENT; });
  CHECK(rc == ENOENT);
}

// Live OS RenameNoReplace checks (Windows MoveFileExW and Linux/macOS atomic/fallback).
static void TestLiveOsRenameNoReplace(const fs::path& root) {
  const fs::path dir = root / "live";
  fs::create_directories(dir / "dir_new");
  WriteText(dir / "dir_new" / "f.txt", "hello");
  uint32_t err = 999;
  CHECK(rn::RenameNoReplace(dir / "dir_new", dir / "dir_cur", &err));
  CHECK(!fs::exists(dir / "dir_new"));
  CHECK(ReadText(dir / "dir_cur" / "f.txt") == "hello");

  // Refuses to overwrite an existing destination directory.
  fs::create_directories(dir / "dir_other");
  WriteText(dir / "dir_other" / "f.txt", "other");
  err = 0;
  CHECK(!rn::RenameNoReplace(dir / "dir_other", dir / "dir_cur", &err));
  CHECK(err != 0);
  CHECK(ReadText(dir / "dir_cur" / "f.txt") == "hello");
  CHECK(ReadText(dir / "dir_other" / "f.txt") == "other");

  // Refuses to overwrite an existing destination file.
  WriteText(dir / "a.bin", "aaa");
  WriteText(dir / "b.bin", "bbb");
  err = 0;
  CHECK(!rn::RenameNoReplace(dir / "a.bin", dir / "b.bin", &err));
  CHECK(err != 0);
  CHECK(ReadText(dir / "a.bin") == "aaa");
  CHECK(ReadText(dir / "b.bin") == "bbb");

#if !defined(_WIN32)
  // On POSIX, a dangling symlink at `to` counts as existing (lstat == 0) and must not be overwritten.
  WriteText(dir / "sym_src.bin", "src");
  const fs::path dangling = dir / "dangling_dst";
  CHECK(::symlink((dir / "does_not_exist").c_str(), dangling.c_str()) == 0);
  err = 0;
  CHECK(!rn::RenameNoReplace(dir / "sym_src.bin", dangling, &err));
  CHECK(err == EEXIST);
  CHECK(errno == EEXIST);
  CHECK(ReadText(dir / "sym_src.bin") == "src");

  // Also test the POSIX lstat probe directly against a dangling symlink via RenameNoReplaceWith.
  const int rc = rn::RenameNoReplaceWith(
      dir / "sym_src.bin", dangling,
      [](const fs::path&, const fs::path&) { return EINVAL; },
      [](const fs::path& dst, int* probe_err) {
        struct stat st{};
        if (::lstat(dst.c_str(), &st) == 0) {
          *probe_err = 0;
          return true;
        }
        *probe_err = (errno == ENOENT) ? 0 : errno;
        return false;
      },
      [](const fs::path&, const fs::path&) { return 0; });
  CHECK(rc == EEXIST);
#endif
}

int main() {
  const fs::path root = MakeTempRoot();
  TestFallbackOnUnsupportedErrors(root);
  TestFallbackRefusesExistingTarget(root);
  TestRealErrorsDoNotFallback();
  TestProbeErrorAbortsFallback();
  TestAtomicSuccessSkipsFallback();
  TestPlainRenameErrorPreserved();
  TestLiveOsRenameNoReplace(root);

  std::error_code ec;
  fs::remove_all(root, ec);

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
