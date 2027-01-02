#include "net/np_posix.h"
#include "rollback/rb_judge_walk_win.h"
#include <sys/mman.h>
#include <cassert>
#include <cstdio>
#include <thread>

int main() {
  using namespace doa4::np::posix;
  const int fd = CreateEvent();
  assert(fd >= 0 && (fcntl(fd, F_GETFD) & FD_CLOEXEC));
  pollfd p{fd, POLLIN, 0};
  const timespec timeout{1, 0};
  std::thread sender([fd] { Signal(fd); Signal(fd); });
  assert(Poll(&p, 1, &timeout) == 1 && (p.revents & POLLIN));
  sender.join();
  Consume(fd);
  assert(poll(&p, 1, 0) == 0);
  close(fd);

  using namespace doa4::rb::judge;
  const size_t n = getpagesize();
  auto* page = static_cast<uint8_t*>(mmap(nullptr, n * 2, PROT_READ | PROT_WRITE,
                                           MAP_PRIVATE | MAP_ANON, -1, 0));
  assert(page != MAP_FAILED);
  page[n - 1] = 42;
  assert(mprotect(page, n, PROT_READ) == 0);
  assert(mprotect(page + n, n, PROT_NONE) == 0);
  assert(PageCommitted(page) && !PageCommitted(page + n));
  assert(ReadOnlyPages(page, 2 * n / 4096) == n / 4096);
  uint8_t bytes[2]{};
  assert(GuardedCopy(bytes, page + n - 1, 1) && bytes[0] == 42);
  assert(!GuardedCopy(bytes, page + n - 1, 2));
  assert(munmap(page, 2 * n) == 0);
  std::puts("Darwin event wakeup, guest page checks and guarded reads passed");
}
