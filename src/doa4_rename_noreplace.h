// No-replace rename helper shared by the DOAX2 suit/accessory importers and the updater.
// On Windows this calls MoveFileExW(..., 0). On POSIX it tries renameat2(..., RENAME_NOREPLACE)
// (or renamex_np(..., RENAME_EXCL) on macOS) and falls back to an lstat-checked ::rename() when
// the filesystem or kernel rejects the flag (EINVAL / ENOSYS / ENOTSUP / EOPNOTSUPP — e.g. eCryptfs
// encrypted home directories or FUSE mounts where renameat2(RENAME_NOREPLACE) returns errno 22).
#pragma once

#include <cerrno>
#include <cstdint>
#include <filesystem>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace doa4::rename_noreplace {

constexpr bool IsNoReplaceUnsupported(int err) noexcept {
  return err == EINVAL || err == ENOSYS || err == ENOTSUP || err == EOPNOTSUPP;
}

// Testable POSIX fallback policy (returns 0 on success, POSIX errno on failure).
template <typename AtomicFn, typename ProbeFn, typename PlainFn>
int RenameNoReplaceWith(const std::filesystem::path& from, const std::filesystem::path& to,
                        AtomicFn&& atomic_noreplace, ProbeFn&& target_exists, PlainFn&& plain_rename) {
  const int first = atomic_noreplace(from, to);
  if (first == 0) return 0;
  if (!IsNoReplaceUnsupported(first)) return first;
  int probe_err = 0;
  if (target_exists(to, &probe_err)) return EEXIST;
  if (probe_err != 0) return probe_err;
  return plain_rename(from, to);
}

// Renames `from` to `to` without replacing an existing `to`. On failure sets `*os_err` (if non-null)
// and leaves GetLastError() (Windows) or errno (POSIX) set to the failure code.
inline bool RenameNoReplace(const std::filesystem::path& from, const std::filesystem::path& to,
                            uint32_t* os_err = nullptr) {
#if defined(_WIN32)
  if (MoveFileExW(from.c_str(), to.c_str(), 0) != 0) return true;
  if (os_err) *os_err = static_cast<uint32_t>(GetLastError());
  return false;
#else
  const int err = RenameNoReplaceWith(
      from, to,
      [](const std::filesystem::path& src, const std::filesystem::path& dst) -> int {
#if defined(__APPLE__)
        return ::renamex_np(src.c_str(), dst.c_str(), RENAME_EXCL) == 0 ? 0 : errno;
#elif defined(RENAME_NOREPLACE)
        return ::renameat2(AT_FDCWD, src.c_str(), AT_FDCWD, dst.c_str(), RENAME_NOREPLACE) == 0 ? 0 : errno;
#else
        (void)src;
        (void)dst;
        return ENOSYS;
#endif
      },
      [](const std::filesystem::path& dst, int* probe_err) -> bool {
        struct stat st{};
        if (::lstat(dst.c_str(), &st) == 0) {
          *probe_err = 0;
          return true;
        }
        *probe_err = (errno == ENOENT) ? 0 : errno;
        return false;
      },
      [](const std::filesystem::path& src, const std::filesystem::path& dst) -> int {
        return ::rename(src.c_str(), dst.c_str()) == 0 ? 0 : errno;
      });
  if (err == 0) return true;
  errno = err;
  if (os_err) *os_err = static_cast<uint32_t>(err);
  return false;
#endif
}

}  // namespace doa4::rename_noreplace
