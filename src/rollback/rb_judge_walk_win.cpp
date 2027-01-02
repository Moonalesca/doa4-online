// The judge's host-tested exe parts (rb_judge_walk_win.h; plan T16; T16e brief Z31, Z33, Z34, Z35's helper; ledger
// R296, R297). Rollback target only (dead_or_alive_4_rb) and tests/host/rb_judge_walk_host_test.cpp.
//
// GuardedCopy and the exe's exception chain (Z34 as BLK-1 words it; read at sdk-rbk 1fb3953c, wt-rbk e21dd7c). An
// access violation in the save view reaches, in order: the game's DoaFpVeh (doa4_debug_hooks.cpp, the first VEH:
// EXCEPTION_CONTINUE_SEARCH for every code but the FP and integer ones); the SDK's VEH (exception_handler_win.cpp
// ExceptionHandlerCallback), which calls its installed handlers in order and returns EXCEPTION_CONTINUE_SEARCH when
// none returns true: the game's DoaAvHandler (static init, both exes: false for a fault inside [membase, membase +
// 0x200000000), else one "[doa4][AV]" error block per (pc, fault) site, then false) and MMIOHandler::ExceptionCallback
// (false for a fault outside [virtual_membase, physical_membase + 0x1FFFFFFF]). The save view is its own mapping of
// the whole 0x11FFFFFFF-byte file, placed where the OS chooses (savestate_view.cpp PlaceSaveView), so it cannot lie
// inside the guest views, which fill that span (memory_map_table.h). So SEH sees the fault and the walk goes on; a
// faulting site may log one [doa4][AV] block (accepted, R297: the point already fails as outside_fault, and T17
// compares the [doa4][AV] sites with outside_fault=).

#include "rollback/rb_judge_walk_win.h"

#include <algorithm>
#include <cstring>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <psapi.h>  // QueryWorkingSetEx (K32: from kernel32)
#else
#include <cerrno>
#include <cstdio>
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#else
#include <sys/uio.h>
#endif
#include <unistd.h>
#endif

namespace doa4::rb::judge {

namespace {

constexpr uintptr_t kPageBytes = 0x1000u;
constexpr size_t kValueCut = 32;

std::string Cut(const char* v) {
  std::string s(v);
  if (s.size() > kValueCut) s.resize(kValueCut);
  return s;
}

#if defined(_WIN32)
bool Readable(const MEMORY_BASIC_INFORMATION& info) {
  return info.State == MEM_COMMIT && info.Protect != 0 && (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) == 0;
}

constexpr DWORD kWriteBits = PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

// The copy GuardedCopy's __try calls: a callee, so a fault in it is seen by the caller's handler under clang-cl (it
// catches a fault only in a call, not in the __try body's own instructions). A byte loop (the compiler may make it a
// memcpy call: still a callee).
__declspec(noinline) void CopyBytes(uint8_t* dst, const uint8_t* src, size_t n) {
  for (size_t i = 0; i < n; ++i) dst[i] = src[i];
}

int CopyFilter(DWORD code) {
  return code == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH;
}
#else
struct PosixRegion {
  uintptr_t start = 0;
  uintptr_t end = 0;
  bool readable = false;
  bool writable = false;
};

bool QueryRegion(uintptr_t addr, PosixRegion* out) {
#if defined(__APPLE__)
  mach_vm_address_t start = addr;
  mach_vm_size_t size = 0;
  vm_region_basic_info_data_64_t info{};
  mach_msg_type_number_t count = VM_REGION_BASIC_INFO_COUNT_64;
  mach_port_t object = MACH_PORT_NULL;
  const auto task = mach_task_self();
  const auto result = mach_vm_region(task, &start, &size, VM_REGION_BASIC_INFO_64,
                                     reinterpret_cast<vm_region_info_t>(&info), &count, &object);
  if (object != MACH_PORT_NULL) mach_port_deallocate(task, object);
  if (result != KERN_SUCCESS || start > addr || addr - start >= size) return false;
  *out = {start, start + size, bool(info.protection & VM_PROT_READ),
          bool(info.protection & VM_PROT_WRITE)};
  return true;
#else
  FILE* f = std::fopen("/proc/self/maps", "r");
  if (f == nullptr) return false;
  char line[512];
  bool found = false;
  while (std::fgets(line, sizeof line, f) != nullptr) {
    unsigned long long lo = 0, hi = 0;
    char perms[8] = {};
    if (std::sscanf(line, "%llx-%llx %7s", &lo, &hi, perms) != 3) continue;
    if (addr < static_cast<uintptr_t>(lo)) break;  // /proc/self/maps is sorted ascending
    if (addr < static_cast<uintptr_t>(hi)) {
      out->start = static_cast<uintptr_t>(lo);
      out->end = static_cast<uintptr_t>(hi);
      out->readable = perms[0] == 'r';
      out->writable = perms[1] == 'w';
      found = true;
      break;
    }
  }
  std::fclose(f);
  return found;
#endif
}
#endif

}  // namespace

JudgeSwitches ParseJudgeSwitches(const char* judge, const char* control, const char* noload) {
  JudgeSwitches s;
  if (judge == nullptr || std::strcmp(judge, "0") == 0) return s;
  if (std::strcmp(judge, "1") != 0) {
    s.off_line = "[rb] judge off (DOA4_RB_JUDGE=" + Cut(judge) + ")";
    return s;
  }
  s.on = true;
  if (control != nullptr && control[0] != 0) {
    if (control[1] == 0 && control[0] >= 'a' && control[0] <= 'f') {
      s.config.control = control[0];
    } else {
      s.refused = "control " + Cut(control);
      return s;
    }
  }
  if (noload != nullptr) {
    if (std::strcmp(noload, "1") == 0) {
      s.config.noload = true;
    } else if (std::strcmp(noload, "0") != 0) {
      s.refused = "noload " + Cut(noload);
    }
  }
  return s;
}

bool PageCommitted(const uint8_t* p) {
  if (p == nullptr) return false;
#if defined(_WIN32)
  MEMORY_BASIC_INFORMATION info{};
  if (VirtualQuery(p, &info, sizeof info) == 0) return false;
  return Readable(info);
#elif defined(__APPLE__)
  PosixRegion region{};
  return QueryRegion(reinterpret_cast<uintptr_t>(p), &region) && region.readable;
#else
  uint8_t byte = 0;
  struct iovec local{&byte, 1};
  struct iovec remote{const_cast<uint8_t*>(p), 1};
  ssize_t got = 0;
  do {
    got = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
  } while (got < 0 && errno == EINTR);
  if (got == 1) return true;
  if (got < 0 && (errno == EPERM || errno == ENOSYS)) {
    PosixRegion r{};
    return QueryRegion(reinterpret_cast<uintptr_t>(p), &r) && r.readable;
  }
  return false;
#endif
}

size_t CommittedKeys(uint8_t* (*page_ptr)(uint32_t), const uint32_t* keys, size_t n, uint8_t* out) {
  // The contract and its window: rb_judge_walk_win.h. [lo, hi) empty (lo == hi) until the first successful query.
  uintptr_t lo = 0, hi = 0;
  uint8_t verdict = 0;
  size_t queries = 0;
  for (size_t i = 0; i < n; ++i) {
    const uint8_t* const p = page_ptr(keys[i]);
    if (p == nullptr) {
      out[i] = 0;  // PageCommitted(nullptr); the cache kept
      continue;
    }
    const uintptr_t at = reinterpret_cast<uintptr_t>(p);
    if (at >= lo && at < hi) {
      out[i] = verdict;
      continue;
    }
    ++queries;
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION info{};
    if (VirtualQuery(p, &info, sizeof info) == 0) {
      out[i] = 0;
      lo = hi = 0;
      continue;
    }
    verdict = Readable(info) ? 1 : 0;
    lo = reinterpret_cast<uintptr_t>(info.BaseAddress);
    hi = lo + info.RegionSize;
#else
    PosixRegion r{};
    if (!QueryRegion(at, &r)) {
      out[i] = 0;
      lo = hi = 0;
      continue;
    }
    verdict = r.readable ? 1 : 0;
    lo = r.start;
    hi = r.end;
#endif
    out[i] = verdict;
  }
  return queries;
}

bool RangesCommitted(uint8_t* (*page_ptr)(uint32_t), const CommittedRange* ranges, size_t count, uint32_t* slow) {
  uint32_t queries = 0;
  if (slow != nullptr) *slow = 0;
  if (count == 0) return true;
  if (ranges == nullptr) return false;
#if defined(_WIN32)
  constexpr size_t kBatch = 64;
  PSAPI_WORKING_SET_EX_INFORMATION pages[kBatch];
  size_t batch = 0;
  uintptr_t lo = 0, hi = 0;  // the last region VirtualQuery answered readable
  const HANDLE proc = GetCurrentProcess();
  auto flush = [&]() -> bool {
    if (batch == 0) return true;
    const bool answered = K32QueryWorkingSetEx(proc, pages, DWORD(batch * sizeof pages[0])) != 0;
    for (size_t i = 0; i < batch; ++i) {
      if (answered && pages[i].VirtualAttributes.Valid) continue;
      const uintptr_t p = reinterpret_cast<uintptr_t>(pages[i].VirtualAddress);
      if (p >= lo && p < hi) continue;
      MEMORY_BASIC_INFORMATION info{};
      ++queries;
      if (slow != nullptr) *slow = queries;
      if (VirtualQuery(pages[i].VirtualAddress, &info, sizeof info) == 0 || !Readable(info)) return false;
      lo = reinterpret_cast<uintptr_t>(info.BaseAddress);
      hi = lo + info.RegionSize;
    }
    batch = 0;
    return true;
  };
  for (size_t r = 0; r < count; ++r) {
    const uint64_t end = uint64_t(ranges[r].address) + ranges[r].size;
    if (ranges[r].size == 0 || end > 0x100000000ull) return false;
    for (uint64_t at = ranges[r].address & ~uint64_t(kPageBytes - 1); at < end; at += kPageBytes) {
      uint8_t* const p = page_ptr(uint32_t(at));
      if (p == nullptr) return false;
      pages[batch].VirtualAddress = p;
      pages[batch].VirtualAttributes.Flags = 0;
      if (++batch == kBatch && !flush()) return false;
    }
  }
  return flush();
#elif defined(__linux__)
  constexpr size_t kBatch = 64;
  uint8_t sink[kBatch];
  struct iovec remote[kBatch];
  size_t batch = 0;
  const pid_t pid = getpid();
  bool use_maps = false;
  uintptr_t lo = 0, hi = 0;  // the last /proc/self/maps region answered readable
  auto flush = [&]() -> bool {
    if (batch == 0) return true;
    if (!use_maps) {
      struct iovec local{sink, batch};
      ssize_t got = 0;
      do {
        got = process_vm_readv(pid, &local, 1, remote, batch, 0);
      } while (got < 0 && errno == EINTR);
      if (got == static_cast<ssize_t>(batch)) {
        batch = 0;
        return true;
      }
      if (got >= 0 || (errno != EPERM && errno != ENOSYS)) {
        return false;
      }
      use_maps = true;
    }
    for (size_t i = 0; i < batch; ++i) {
      const uintptr_t p = reinterpret_cast<uintptr_t>(remote[i].iov_base);
      if (p >= lo && p < hi) continue;
      PosixRegion reg{};
      ++queries;
      if (slow != nullptr) *slow = queries;
      if (!QueryRegion(p, &reg) || !reg.readable) return false;
      lo = reg.start;
      hi = reg.end;
    }
    batch = 0;
    return true;
  };
  for (size_t r = 0; r < count; ++r) {
    const uint64_t end = uint64_t(ranges[r].address) + ranges[r].size;
    if (ranges[r].size == 0 || end > 0x100000000ull) return false;
    for (uint64_t at = ranges[r].address & ~uint64_t(kPageBytes - 1); at < end; at += kPageBytes) {
      uint8_t* const p = page_ptr(uint32_t(at));
      if (p == nullptr) return false;
      bool dup = false;
      for (size_t i = batch; i-- > 0;) {
        if (remote[i].iov_base == p) {
          dup = true;
          break;
        }
      }
      if (dup) continue;
      remote[batch].iov_base = p;
      remote[batch].iov_len = 1;
      if (++batch == kBatch && !flush()) return false;
    }
  }
  return flush();
#else
  (void)queries;
  for (size_t r = 0; r < count; ++r) {
    const uint64_t end = uint64_t(ranges[r].address) + ranges[r].size;
    if (ranges[r].size == 0 || end > 0x100000000ull) return false;
    for (uint64_t at = ranges[r].address & ~uint64_t(kPageBytes - 1); at < end; at += kPageBytes) {
      if (!PageCommitted(page_ptr(uint32_t(at)))) return false;
    }
  }
  return true;
#endif
}

bool RangeCommitted(uint8_t* (*page_ptr)(uint32_t), uint32_t address, uint32_t n, uint32_t* slow) {
  const CommittedRange r{address, n};
  return RangesCommitted(page_ptr, &r, 1, slow);
}

uint32_t CommitRunOver(uint8_t* (*page_ptr)(uint32_t), uint32_t key, uint32_t end, bool* committed) {
  *committed = false;
  uint8_t* const p0 = page_ptr(key);
  if (p0 == nullptr) return 1;
#if defined(_WIN32)
  MEMORY_BASIC_INFORMATION info{};
  if (VirtualQuery(p0, &info, sizeof info) == 0) return 1;
  *committed = Readable(info);
  const uintptr_t region_end = reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
#else
  PosixRegion r{};
  if (!QueryRegion(reinterpret_cast<uintptr_t>(p0), &r)) return 1;
  *committed = r.readable;
  const uintptr_t region_end = r.end;
#endif
  uint32_t r_len = 1;
  while (key + r_len < end) {
    const uint8_t* const p = page_ptr(key + r_len);
    if (p != p0 + (uintptr_t(r_len) * kPageBytes)) break;      // not linear: another mapping or heap
    if (reinterpret_cast<uintptr_t>(p) >= region_end) break;   // past region end
    ++r_len;
  }
  return r_len;
}

bool GuardedCopy(uint8_t* dst, const uint8_t* src, size_t n) {
#if defined(_WIN32)
  __try {
    CopyBytes(dst, src, n);
  } __except (CopyFilter(GetExceptionCode())) {
    return false;
  }
  return true;
#elif defined(__APPLE__)
  if (!n) return true;
  mach_vm_size_t copied = 0;
  return mach_vm_read_overwrite(mach_task_self(), reinterpret_cast<mach_vm_address_t>(src),
                                n, reinterpret_cast<mach_vm_address_t>(dst), &copied) == KERN_SUCCESS &&
         copied == n;
#else
  if (n == 0) return true;
  struct iovec local{dst, n};
  struct iovec remote{const_cast<uint8_t*>(src), n};
  const ssize_t got = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
  if (got == static_cast<ssize_t>(n)) return true;
  if (got < 0 && errno == EPERM) {
    const uintptr_t start = reinterpret_cast<uintptr_t>(src);
    const uintptr_t end = start + n;
    for (uintptr_t at = start & ~(kPageBytes - 1); at < end; at += kPageBytes) {
      if (!PageCommitted(reinterpret_cast<const uint8_t*>(at))) return false;
    }
    std::memcpy(dst, src, n);
    return true;
  }
  return false;
#endif
}

uint32_t ReadOnlyPages(const uint8_t* p, size_t pages) {
  const uintptr_t end = reinterpret_cast<uintptr_t>(p) + pages * kPageBytes;
  uintptr_t at = reinterpret_cast<uintptr_t>(p);
  uint32_t n = 0;
  while (at < end) {
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION info{};
    if (VirtualQuery(reinterpret_cast<const void*>(at), &info, sizeof info) == 0) break;
    uintptr_t next = reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
    if (next <= at) break;  // never: a region holds the address queried
    if (next > end) next = end;
    if (Readable(info) && (info.Protect & kWriteBits) == 0) n += uint32_t((next - at) / kPageBytes);
#else
    PosixRegion r{};
    if (!QueryRegion(at, &r)) break;
    uintptr_t next = r.end;
    if (next <= at) break;
    if (next > end) next = end;
    if (r.readable && !r.writable) n += uint32_t((next - at) / kPageBytes);
#endif
    at = next;
  }
  return n;
}

uint32_t GuestViewRuns(uint32_t address, uint32_t length, uint32_t e0_off, ViewRun out[3]) {
  constexpr uint64_t kA0 = 0xA0000000u, kC0 = 0xC0000000u, kE0 = 0xE0000000u;
  for (int v = 0; v < 3; ++v) out[v] = ViewRun{0, 0};
  if (address < kA0 || address >= kC0 || length == 0) return 0;
  const uint64_t first = uint64_t(address) & ~uint64_t(kPageBytes - 1);
  const uint64_t last = std::min<uint64_t>(uint64_t(address) + length, kC0);  // 64-bit: no wrap
  if (first >= last) return 0;  // a second guard: unreachable while the guards above stand (first <= address < last)
  const uint32_t pages = uint32_t((last - first + kPageBytes - 1) / kPageBytes);
  const uint64_t pa = first - kA0;
  out[0] = ViewRun{kA0 + pa, pages};
  out[1] = ViewRun{kC0 + pa, pages};
  if (pa >= kPageBytes) {
    out[2] = ViewRun{kE0 + pa - kPageBytes + e0_off, pages};
  } else if (pages > 1) {
    out[2] = ViewRun{kE0 + e0_off, pages - 1};  // pa = 0 has no E0 page; E0 starts at pa = 0x1000
  }
  return pages;
}

}  // namespace doa4::rb::judge
