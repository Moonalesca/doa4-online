// The judge's host-tested exe parts (plan T16; T16e brief Z31, Z33, Z34 and Z35's helper, with its S5 check BLK-1, m1,
// m5-m7, m9; ledger R296, R297): the three switches (pure) and the Windows-only walk over the save view (VirtualQuery
// and SEH). Defined in rb_judge_walk_win.cpp; rollback target only (dead_or_alive_4_rb) and
// tests/host/rb_judge_walk_host_test.cpp (run_rb_judge_walk_test.bat), which tests every function here over its own
// VirtualAlloc fixture. rb_judge_glue.cpp binds them into JudgeOps. No Windows header here.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "rb_judge_point.h"  // JudgeConfig

namespace doa4::rb::judge {

// Z31: the three switches, read once when the driver is made (amends Z16's "at its first AtCut").
struct JudgeSwitches {
  bool on = false;          // DOA4_RB_JUDGE == "1" exactly
  JudgeConfig config;       // control from DOA4_RB_JUDGE_CONTROL, noload from DOA4_RB_JUDGE_NOLOAD == "1"
  std::string off_line;     // non-empty: one warn line to log (DOA4_RB_JUDGE set to something other than "1")
  std::string refused;      // non-empty: the judge must not start; the glue logs "[rb] judge refused: <refused>"
};
// Each argument is the raw getenv value (null = unset). judge null or "0": off, no line; any other value but "1": off
// and off_line "[rb] judge off (DOA4_RB_JUDGE=<value>)". Only when on: control null or empty -> 0, exactly one
// character 'a'..'f' -> it, else refused "control <value>"; then (control not refused) noload "1" -> true, null or
// "0" -> false, else refused "noload <value>". Every <value> is cut at 32 characters.
JudgeSwitches ParseJudgeSwitches(const char* judge, const char* control, const char* noload);

// Z33 (Z10, Z11). True when p's page is committed and readable: VirtualQuery succeeds, State == MEM_COMMIT,
// Protect != 0 and has neither PAGE_NOACCESS nor PAGE_GUARD (SaveViewCommitted's test, rb_driver_glue.cpp). p null:
// false.
bool PageCommitted(const uint8_t* p);
// T16 fix 2 (X2, ledger R314, R315): PageCommitted for many keys from one VirtualQuery per region. For every i < n:
// out[i] = PageCommitted(page_ptr(keys[i])) ? 1 : 0, for ANY key order, duplicates allowed. Returns the number of
// VirtualQuery calls made (n = 0: 0). Calls page_ptr once per key. One cached host range [lo, hi) and its verdict from
// the last successful query (lo = BaseAddress, hi = BaseAddress + RegionSize): page_ptr null -> 0, the cache kept;
// p inside [lo, hi) -> the cached verdict, no query; else p is queried: failure -> 0 and the cache emptied, success ->
// Readable (PageCommitted's own test) and the cache set. Equal answers: the region VirtualQuery returns for p is a run
// of pages from p's page on that share State, Protect and Type, all that Readable reads, so a key below p is never
// answered from it. Why per page was quadratic (R314): VirtualQuery walks from p's page to the region's end. Window:
// the commit state can change between two queries only by another thread committing or freeing save-view pages while
// the judge holds the cut; the per-page loop had the same window, only longer.
size_t CommittedKeys(uint8_t* (*page_ptr)(uint32_t), const uint32_t* keys, size_t n, uint8_t* out);
// PageCommitted(page_ptr(a)) for every page of [address, address + n), all of them: the same answer as that loop, for the
// driver's per-frame checks. VirtualQuery walks from p's page to its region's end, so on a heap of many MB one call costs
// tens of microseconds, and a cut makes dozens of them. The working set query answers for a page alone: a page valid in
// the working set is committed and readable (a page that is reserved, given back, PAGE_NOACCESS or guarded is never
// valid), so only the pages it does not answer for (never touched through this view, or trimmed) are asked of
// VirtualQuery, one call a region. On Linux, up to 64 unique pages are probed per process_vm_readv syscall (with
// region-cached /proc/self/maps fallback on EPERM/ENOSYS). page_ptr takes the page's guest address. n = 0, a range
// past 4 GB or a null page_ptr: false. *slow (may be null) = the slow fallback region queries made (VirtualQuery on
// Windows, /proc/self/maps on Linux). Elsewhere: the per-page loop.
bool RangeCommitted(uint8_t* (*page_ptr)(uint32_t), uint32_t address, uint32_t n, uint32_t* slow = nullptr);
// Batched equivalent of RangeCommitted across multiple [address, address + size) ranges: shares the batch buffer
// (up to 64 pages per K32QueryWorkingSetEx syscall on Windows or up to 64 unique pages per process_vm_readv syscall
// on Linux) and the slow-path region cache across all ranges.
// Returns true for count == 0; returns false if any range has size == 0, overflows 4 GB, yields a null page_ptr, or
// contains an uncommitted/unreadable page.
struct CommittedRange {
  uint32_t address = 0;
  uint32_t size = 0;
};
bool RangesCommitted(uint8_t* (*page_ptr)(uint32_t), const CommittedRange* ranges, size_t count,
                     uint32_t* slow = nullptr);
// Z21's commit_run over any page_ptr: r >= 1 keys from key, key + r <= end, all with page key's commit state
// (*committed = that state, PageCommitted's test). r ends at the first key whose page_ptr is not page_ptr(key) +
// (i << 12) (the save view is linear inside one run, never assumed across heaps), at the end of VirtualQuery's region
// (RegionSize), or at end. page_ptr(key) null or VirtualQuery failing: r = 1, *committed = false. Calls page_ptr once
// per key it tests (SavePtr takes no lock). Inside one region the commit state is one value; the run stops at a region
// edge even when the next region has the same state (correct, only shorter).
uint32_t CommitRunOver(uint8_t* (*page_ptr)(uint32_t), uint32_t key, uint32_t end, bool* committed);
// Z34 (Z11's backstop). n bytes from src to dst under SEH: true on success; false when the read raised
// EXCEPTION_ACCESS_VIOLATION (dst partly written then). Any other exception is not caught (EXCEPTION_CONTINUE_SEARCH):
// a guard page's STATUS_GUARD_PAGE_VIOLATION goes on to the caller's handlers.
bool GuardedCopy(uint8_t* dst, const uint8_t* src, size_t n);
// Z35's helper (m1): the count of read-only pages among the `pages` pages from p (p page-aligned), by VirtualQuery
// regions. Read-only = State == MEM_COMMIT, Protect != 0, neither PAGE_NOACCESS nor PAGE_GUARD (a no-access or guard
// page is not "read-only": it cannot be read either), and none of the four write bits (PAGE_READWRITE,
// PAGE_WRITECOPY, PAGE_EXECUTE_READWRITE, PAGE_EXECUTE_WRITECOPY). A query that fails ends the count there.
uint32_t ReadOnlyPages(const uint8_t* p, size_t pages);
// T16 fix 2 (X6): the pages Z35's counting wrapper checks for one invalidate_gpu(address, length), as one range per
// guest view (no Windows call). Defined as equal to T16 fix 1's per-page loop: when address >= 0xA0000000, address <
// 0xC0000000 and length != 0, the pages a = address & ~0xFFF while a < min(address + length (64-bit),
// 0xC0000000); for each, pa = a - 0xA0000000 at view A0 = 0xA0000000 + pa, C0 = 0xC0000000 + pa, and (pa >= 0x1000
// only) E0 = 0xE0000000 + pa - 0x1000 + e0_off. Returns that page count (the wrapper's checked); out[v] (0 = A0,
// 1 = C0, 2 = E0) = the one contiguous range of view v those pages give, as an offset from the guest base and a page
// count (pages 0 = none). Guard false: returns 0 and every pages 0.
struct ViewRun {
  uint64_t offset;
  uint32_t pages;
};
uint32_t GuestViewRuns(uint32_t address, uint32_t length, uint32_t e0_off, ViewRun out[3]);

}  // namespace doa4::rb::judge
