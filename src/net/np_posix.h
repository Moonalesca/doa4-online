// src/net/np_posix.h - the Winsock and thread-id spellings the netplay code uses, for POSIX builds only.
// The socket names follow miniupnpc's miniupnpc_socketdef.h (third_party/miniupnpc/src, BSD 3-Clause, Thomas Bernard):
// SOCKET is an int and INVALID_SOCKET is -1 outside Windows.
#pragma once

#if defined(_WIN32)
#error "np_posix.h is for POSIX builds; Windows uses winsock2.h and windows.h"
#endif

#if defined(__APPLE__)
#include <fcntl.h>
#include <pthread.h>
#include <sys/event.h>
#include <climits>
#else
#include <sys/eventfd.h>
#endif
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>

using SOCKET = int;
using DWORD = uint32_t;
constexpr SOCKET INVALID_SOCKET = -1;
constexpr int SOCKET_ERROR = -1;

inline int closesocket(SOCKET s) { return close(s); }
inline int WSAGetLastError() { return errno; }
#if defined(__APPLE__)
inline DWORD GetCurrentThreadId() {
  uint64_t id = 0;
  pthread_threadid_np(nullptr, &id);
  return static_cast<DWORD>(id);
}
#else
inline DWORD GetCurrentThreadId() { return DWORD(gettid()); }
#endif
inline DWORD GetCurrentProcessId() { return DWORD(getpid()); }

namespace doa4::np::posix {

#if defined(__APPLE__)
// A kqueue user event implements the same pollable, coalescing, auto-reset event
// as Linux eventfd. The descriptor is closed by existing callers.
inline int CreateEvent() {
  const int fd = kqueue();
  if (fd < 0) return -1;
  struct kevent ev;
  EV_SET(&ev, 1, EVFILT_USER, EV_ADD | EV_CLEAR, 0, 0, nullptr);
  if (fcntl(fd, F_SETFD, FD_CLOEXEC) == -1 ||
      kevent(fd, &ev, 1, nullptr, 0, nullptr) == -1) {
    const int error = errno;
    close(fd);
    errno = error;
    return -1;
  }
  return fd;
}
inline void Signal(int event) {
  struct kevent ev;
  EV_SET(&ev, 1, EVFILT_USER, 0, NOTE_TRIGGER, 0, nullptr);
  while (kevent(event, &ev, 1, nullptr, 0, nullptr) == -1 && errno == EINTR) {}
}
inline void Consume(int event) {
  struct kevent ev;
  const timespec immediate{};
  while (kevent(event, nullptr, 0, &ev, 1, &immediate) == -1 && errno == EINTR) {}
}
// Darwin lacks ppoll; online is experimental on this platform. Round up
// to milliseconds so the timeout never expires earlier than requested.
inline int Poll(pollfd* fds, nfds_t count, const timespec* timeout) {
  if (!timeout) return poll(fds, count, -1);
  const uint64_t ms = uint64_t(timeout->tv_sec) * 1000 +
                      (uint64_t(timeout->tv_nsec) + 999999) / 1000000;
  return poll(fds, count, ms > INT_MAX ? INT_MAX : static_cast<int>(ms));
}
#else
// An auto-reset event as an eventfd: Signal makes it readable, Consume reads it back to unset (a Win32 auto-reset
// event resets when a wait returns; a waiter here polls the fd for POLLIN, then calls Consume).
inline int CreateEvent() { return eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC); }
inline void Signal(int event) {
  const uint64_t one = 1;
  [[maybe_unused]] const ssize_t n = write(event, &one, sizeof one);  // EAGAIN: the counter is already set
}
inline void Consume(int event) {
  uint64_t count;
  [[maybe_unused]] const ssize_t n = read(event, &count, sizeof count);  // EAGAIN: it was not set
}
inline int Poll(pollfd* fds, nfds_t count, const timespec* timeout) {
  return ppoll(fds, count, timeout, nullptr);
}
#endif

}  // namespace doa4::np::posix
