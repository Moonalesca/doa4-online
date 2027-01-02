// Exercise the same handler order as the game. Run as a standalone process
// because SEHInitialize installs a process-wide signal handler.
#include <rex/platform/exception_handler.h>
#include <rex/ppc/seh.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>

using rex::platform::Exception;
struct Watch {
  void* page;
  size_t size;
  volatile unsigned* word;
  volatile sig_atomic_t hits = 0;
};

static bool RecoverWrite(Exception* ex, void* data) {
  auto* watch = static_cast<Watch*>(data);
  if (ex->GetCode() != Exception::Code::kAccessViolation ||
      ex->GetAccessViolationOperation() != Exception::AccessViolationOperation::kWrite ||
      ex->GetFaultAddress() != reinterpret_cast<uintptr_t>(watch->word)) return false;
  if (mprotect(watch->page, watch->size, PROT_READ | PROT_WRITE)) return false;
  watch->hits = watch->hits + 1;
  return true;
}

int main(int argc, char** argv) {
  const size_t size = getpagesize();
  auto* page = static_cast<unsigned char*>(mmap(nullptr, size, PROT_READ | PROT_WRITE,
                                                MAP_PRIVATE | MAP_ANON, -1, 0));
  if (page == MAP_FAILED) return 1;
  Watch watch{page, size, reinterpret_cast<volatile unsigned*>(page + 0x80)};
  rex::platform::ExceptionHandler::Install(RecoverWrite, &watch);
  rex::platform::SEHInitialize();
  const unsigned iterations = argc > 1 ? std::strtoul(argv[1], nullptr, 10) : 4096;
  for (unsigned i = 1; i <= iterations; ++i) {
    if (mprotect(page, size, PROT_READ)) return 2;
    *watch.word = i;
    if (*watch.word != i || watch.hits != static_cast<sig_atomic_t>(i)) return 3;
    if (i == 64) std::fprintf(stderr, "64 writes recovered\n");
  }
  std::printf("%d repeated writes recovered on %zu-byte pages\n", int(watch.hits), size);
  munmap(page, size);
  return 0;
}
