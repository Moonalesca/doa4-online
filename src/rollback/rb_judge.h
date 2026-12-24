// The rollback exe's load judge, pure part (plan T16, G3-I; T16 rulings Z2, Z12, Z17; ledger R279-R283): the page
// hash, the sampling schedule, the verdict, the outside-page classifier and the judge's log lines. No SDK call, no
// Windows header, no driver header: host-tested by tests/host/rb_judge_host_test.cpp (run_rb_judge_test.bat), and
// tools/rb_judge_report.py re-computes the verdict from the lines this file prints.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace doa4::rb::judge {

// XXH3-64 (rex/hash.h, seed 0) over the 4096 bytes of a page, every byte whose mask bit is 0 hashed as 0; mask null =
// the whole page. Bit order as the SDK's MaskedCopy (savestate_log.cpp): byte i is covered by bit (i & 7) of
// mask512[i >> 3], least significant bit first.
uint64_t PageHash(const uint8_t* page4096, const uint8_t* mask512);

enum class Act : uint8_t { kNone, kSample, kLoad };

// Z2 / B1: a point at every cut whose fight boundary count b is a non-zero multiple of `every`; point i (counted over
// every sampled point of the run: executed, skipped, round-ended and dropped alike) has k = 1 + (i mod kmax), which
// carries on across fights; its load is due at the cut with b == b_F + k. While a point waits no new point starts.
// A cut whose b is not above the previous cut's b is a new fight: a waiting point is round-ended. So is a waiting
// point whose b_F + k a cut has passed (b grows by one a cut, so only a fight change does that; ruled round-ended).
// PointJudge (rb_judge_point.cpp) calls TakeRoundEnded after every OnCut and in its Finish.
class Schedule {
 public:
  explicit Schedule(uint32_t every = 16, uint32_t kmax = 8);
  Act OnCut(uint64_t b, uint32_t* index_out, uint32_t* k_out);  // b = the fight's boundary count of this cut
  bool TakeRoundEnded(uint32_t* index_out, uint32_t* k_out);    // a point whose fight ended -> true once each, oldest
                                                                // first; the point is dropped
  void Drop();    // the waiting point is given up (PointJudge's Sample: its sample cut was not filled, recorded as
                  // kNotLoadable; or the m4 path, recorded as kSitesDiffer); it keeps its index, the next point takes
                  // the next one
  void Finish();  // end of run: a waiting point becomes round-ended

 private:
  uint32_t every_, kmax_;
  uint32_t next_index_ = 0;
  uint64_t last_b_ = 0;
  bool waiting_ = false;
  uint32_t wait_index_ = 0, wait_k_ = 0;
  uint64_t wait_b_ = 0;
  std::vector<std::pair<uint32_t, uint32_t>> ended_;  // (index, k), oldest first
};

enum class Skip : uint8_t { kNone, kFiberEvent, kRoundEnded, kWindowChanged, kGpuBusy,          // allowed
                            kNotLoadable, kSitesDiffer, kFiberRunning, kNoMemory, kProtect,      // failing
                            kListUnannounced };                                                  // failing (Z6)
constexpr size_t kSkipCount = 11;
bool Allowed(Skip);      // kNone and the four allowed skips
const char* SkipName(Skip);  // "none", "fiber_event", "round_ended", "window_changed", "gpu_busy", "not_loadable",
                             // "sites_differ", "fiber_running", "no_memory", "protect", "list_unannounced"

// T17b (ledger R330, R333): vblank_record and host_stack are pages (the D3D vblank record's, the host-only threads'
// guest stacks'), each counted apart; they are the struct's last members (positional initializers stay valid) and
// PointLine prints them right after free_running. T17c (ledger R347): host_pcr, the host-only threads' PCR pages,
// counted apart too: the struct's LAST member (positional initializers stay valid), printed right after host_stack.
struct PointResult { uint32_t index, n_f, b_f, np_f, k; Skip skip; uint32_t reasons;
                     uint32_t present_differ, still_differ, stacks_bad, block_bad, outside_changed, putback_bad,
                              commit_changed, listed_uncommitted, free_running, outside_fault, det;
                     uint32_t us;
                     uint32_t vblank_record, host_stack;
                     uint32_t host_pcr; };
struct Verdict { bool pass; std::string why; };

// Z17 with the S5 check's b2 and b6, integers only. Fails on, `why` tokens in this order joined by '+' ("-" on a pass):
//   executed_below_90   10 * executed < 9 * points (points = every result, executed = skip == kNone)
//   k<n>_below_20       for each k in 1..kmax with fewer than 20 executed points
//   <skip name>         each failing skip (kNotLoadable .. kListUnannounced) held by any point, in enum order
//   still_differ stacks_bad block_bad outside_changed putback_bad commit_changed outside_fault   any point > 0
//   not_loadable_other  not_loadable_other > 0 (frames not loadable for a reason other than 6, the driver's totals)
//   tested_nothing      20 * (executed points with present_differ == 0) > executed
//   no_vblank_record    stop == kNoVblankRecordStop (T17b, R332: the D3D vblank record not found at the first sample
//                       or changed at a later point's step 8); always followed by stopped
//   stopped             stop (the judge's first "[rb] judge stopped:" reason, empty = none) is set and is neither
//                       "closing" nor kClosingAfterLoadStop (T16 fix 1 W1, ledger R302: "dead", "retire refused",
//                       "fiber event inside a load", "put-back bad after close" and every other stop fail the run; a
//                       closing stop is the run's own end; T18-0, R397 J-F2, R398: so is a closing stop after a kOk
//                       load whose put-back finished clean, labelled by its own reason)
// free_running, vblank_record, host_stack (T17b, R330: each counted apart), host_pcr (T17c, R347: counted apart),
// listed_uncommitted, det, us and slow never fail by themselves.
inline constexpr const char* kNoVblankRecordStop = "no vblank record";  // T17b: PointJudge's stop reason
inline constexpr const char* kClosingAfterLoadStop = "closing after load";  // T18-0: PointJudge's CloseTail, PASS
Verdict Judge(const std::vector<PointResult>&, uint32_t not_loadable_other, uint32_t kmax = 8,
              const std::string& stop = std::string());

struct Range { uint32_t address, bytes; };
enum class Change : uint8_t { kSame, kFreeRunning, kChanged, kVblankRecord, kHostStack, kHostPcr };
// Z12: compares the page's bytes (only those whose compare-mask bit is 1, MaskedCopy's order; null = every byte).
// kSame: none changed; kFreeRunning: every changed byte lies inside an allowed range; kChanged: any other.
// T17b (R332, R333): `record` (the D3D vblank record) and `stacks` (the host-only threads' guest stacks, each
// [address, address + bytes)) are allowed too, each its own class: when every changed byte lies in an allowed range,
// the record or a stack, the page is kHostStack if any changed byte lies in a stack, else kVblankRecord if any lies in
// the record, else kFreeRunning. One changed byte in none of them = kChanged.
// T17c (R347): `pcrs` (the host-only threads' PCR pages, each a whole 4 KB page) are allowed too, their own class,
// second in the order: a byte is the first class that holds it of host stack, host PCR page, the record, an allowed
// word; the page is kHostStack if any changed byte is a stack's, else kHostPcr if any is a PCR page's, else
// kVblankRecord if any is the record's, else kFreeRunning. One changed byte in none of them = kChanged.
Change ClassifyPage(uint32_t page_address, const uint8_t* before4096, const uint8_t* after4096,
                    const uint8_t* compare_mask512, const Range* allowed, size_t n_allowed,
                    const Range* record = nullptr, size_t n_record = 0, const Range* stacks = nullptr,
                    size_t n_stacks = 0, const Range* pcrs = nullptr, size_t n_pcrs = 0);

// "[rb] judge point i= n_F= b_F= np_F= k= skip=<name> reasons=0x<lower-case hex> present_differ= still_differ=
// stacks_bad= block_bad= outside_changed= putback_bad= commit_changed= listed_uncommitted= free_running=
// vblank_record= host_stack= host_pcr= outside_fault= det= us=" (one line, decimal unless named; T17b added the two
// after free_running, T17c host_pcr after host_stack).
std::string PointLine(const PointResult&);
// "[rb] judge totals: points= executed= skipped_<name>=<n> (each skip with n > 0, enum order) per_k=<e1>,...,<ekmax>
// slow= verdict=<PASS|FAIL> why=<the verdict's why> [host_stack_skipped=<n>] control=<a..f|-> acted=<0|1>"; per_k
// counts executed points. host_stack_skipped (T17b): printed when the argument is >= 0 (PointJudge::Finish always
// passes it): the host-only threads whose STACK was left out, summed over the run's thread-walks (one per executed
// point), not per thread: the op's pcr_ptr 0 threads (no entry), the judge's stack checks (read fault, inverted, empty,
// outside 0x70000000..0x7F000000; T17c R347: such a thread's PCR page still counts) and the entries past the judge's
// buffer (stack and PCR both lost, counted once); a thread left out at every point counts once per point (T17b fix 1,
// M-3).
// control: the run's control (0 = none, printed "-"); acted: the control reached its red at some point (PointJudge's
// ctl_done_: a-e at a point that reached its red, f at a load with an nv row). The two are the LAST fields (T16 fix 1
// W2 and the S5 check's B3, ledger R302-R303; amends Z30); tools/rb_judge_report.py exits 2 "CONTROL NOT ACTED" on
// control != - with acted=0.
std::string TotalsLine(const std::vector<PointResult>&, const Verdict&, uint32_t slow, uint32_t kmax = 8,
                       char control = 0, bool acted = false, int64_t host_stack_skipped = -1);

}  // namespace doa4::rb::judge
