// The rollback exe's load judge, point procedure (plan T16; T16 rulings Z1-Z20, RZ-1 to RZ-7; T16d brief Z21-Z30 and
// its S5 check BLK-1 to BLK-6, m1-m23; ledger R292, R293): PointJudge, the Driver's JudgeHook. At a sampled cut F it
// records F's live state (the watched pages' hashes, the flows, the block's context, fiber records, nv sets and the
// host fiber table, the event counters); at its load cut F + k it copies the present, loads F through
// Driver::LoadFrame, compares what the load left with F (still_differ, stacks_bad, block_bad, the outside pages),
// puts the present back, re-hashes it (putback_bad) and retires the log (Driver::RetireForTest); one point line each.
//
// Every SDK, rb_fiber, rb_list, Windows and game call goes through JudgeOps (plain function pointers): rb_judge_glue.cpp
// binds the real ones (T16e); tests/host/rb_judge_point_host_test.cpp (run_rb_judge_point_test.bat) binds fakes over
// a fake page store and drives the real Driver. No Windows header, no SDK source, no thread_local (observation 0919).
// The controls (JudgeConfig::control, Z25 with its S5 check's BLK-3, m2, m6, m12; ledger R293, R294: T16d2) act inside
// the same procedure: (a) the miss drop, (b) a listed byte poked, (c) a skipped stack, (d) a key not put back, (e) an
// outside byte poked, (f) the driver's nv write-back skipped; each logs one "[rb] judge control <x>:" line.
#pragma once

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include "rb_driver.h"
#include "rb_fiber.h"
#include "rb_judge.h"

namespace doa4::rb::judge {

// T17b (R328, R332): one host-only thread's guest stack, [range.address, range.address + range.bytes) = [stack_end_ptr,
// stack_base_ptr) read from its PCR (+0x74 low, +0x70 high).
// T17c (R347, its S5 check M3/M4): the op returns the RAW entry and the judge decides (ReadHostStacks): range =
// {low, high - low} as read, unchecked; {0, 0} with read_ok false when a word could not be read; {low, 0} with
// inverted true when low > high. pcr = the thread's PCR address (the glue always sets it: a thread with pcr_ptr() 0 is
// not an entry). pcr and read_ok are the LAST members with these defaults, so an aggregate HostStack{id, Range{...}}
// means a read stack with no PCR.
struct HostStack {
  uint32_t thread_id;
  Range range;
  bool inverted = false;
  uint32_t pcr = 0;
  bool read_ok = true;
};
// T17c (R347): one whole 4 KB page that a host-only thread's PCR [pcr, pcr + kPcrBytes) meets.
struct HostPcrPage {
  uint32_t thread_id;
  uint32_t pcr;
  Range page;
};

// Every call PointJudge makes outside itself and the Driver. T16e binds each to the named function; the host test
// binds fakes. A null member is a defect (Create refuses).
struct JudgeOps {
  size_t (*listed_keys)(uint32_t* out, size_t max);                // rex::savestate::ListedKeys
  bool (*listed_mask)(uint32_t key, uint8_t* mask512);              // rex::savestate::ListedMask
  uint8_t* (*page_ptr)(uint32_t key);                               // rex::savestate::SavePtr(key << 12)
  void (*committed_keys)(const uint32_t* keys, size_t n, uint8_t* out);  // CommittedKeys over page_ptr (T16 fix 2):
                                                                    // out[i] = 1 when keys[i]'s page is committed
  uint32_t (*commit_run)(uint32_t key, uint32_t end, bool* committed);  // keys [key, key + r) share one commit state
                                                                    // (r >= 1, key + r <= end); the walk (T16e)
  bool (*guarded_copy)(uint8_t* dst, const uint8_t* src, size_t n); // false = the read faulted (SEH, T16e)
  bool (*copy_nv)(uint32_t id, uint8_t* out);                       // rex::savestate::CopyThreadNv
  bool (*write_nv)(uint32_t id, const uint8_t* in);                 // rex::savestate::WriteThreadNv
  rex::savestate::GpuDrain (*drain_gpu)(uint32_t ms);               // rex::savestate::DrainGpu
  bool (*invalidate_gpu)(uint32_t guest_address, uint32_t length);  // rex::savestate::InvalidateGpu
  size_t (*free_running)(rex::savestate::FreeRunningRange* out, size_t max);  // rex::savestate::FreeRunning
  void (*set_miss_drop)(uint32_t every);                            // rex::savestate::SetMissDropForTest
  uint32_t (*detector_count)(uint32_t frame);                       // DetectorFrameStats(frame).count
  void (*for_each_saved_flow)(void (*fn)(const FlowStack&, void*), void* ctx);   // ForEachSavedFlow
  bool (*copy_flows)(const FiberSnapshot& at_f, std::vector<FlowCopy>* out, FiberRefusal* why);  // CopyFlowsForPutBack
  bool (*put_back_flows)(const std::vector<FlowCopy>& present, FiberRefusal* why);              // PutBackFlows
  void (*set_skip_stack)(uint64_t serial);                          // SetSkipStackForTest
  FiberStats (*fiber_stats)();                                      // GetFiberStats
  void (*fiber_event_sums)(uint64_t* made, uint64_t* freed);        // FiberEventSums (rb_list.h)
  size_t (*host_fiber_table)(HostFiberEntry* out, size_t max);      // HostFiberTable (rb_driver.h)
  // T17b (R330, R332): the host-only threads (rb_judge_glue.cpp's walk of the kernel's object table: every XThread
  // with is_guest_thread() false, one entry per thread_id: the table holds one ref per handle, T17b fix 1 M-4).
  // T17c (R347, S5 M3/M4): one RAW entry per such thread with pcr_ptr() != 0 (its pcr, its stack as read, read_ok);
  // the judge applies the stack checks (ReadHostStacks: read_ok, low < high, inside 0x70000000..0x7F000000) and
  // keeps the PCR page whenever the entry exists. Returns the count of entries (it may pass max; the first max are
  // written); *skipped = this walk's host-only threads with pcr_ptr() == 0 (no entry: neither a PCR nor a stack).
  // The judge sums *skipped, its own skipped stacks and the entries past max over its walks (one per executed
  // point), so a thread left out at every point counts once per point, not once per thread. An ended host-only
  // thread stays in the table until its handle closes (observation 0880), so its stack and PCR stay in the lists:
  // they are still not rewound state.
  size_t (*host_stacks)(HostStack* out, size_t max, uint32_t* skipped);
  uint8_t* (*alloc)(size_t bytes);                                 // committed, zeroed, never freed; null = failure
  uint64_t (*now_us)();
  void (*log)(int level, const char* text);                         // 0 info, 1 warn, 2 error (DriverOps' form)
};

struct JudgeConfig {
  char control = 0;          // 0 = none, else 'a'..'f' (Z16; printed on the on line; Z25)
  bool noload = false;       // Z29
  uint32_t every = 16, kmax = 8;
  // Z11's three ranges as [first key, end key): guest 0x00000-0x7F000, 0x80000-0x90000, physical 0xA0000-0xC0000.
  std::vector<std::pair<uint32_t, uint32_t>> outside = {{0x00000u, 0x7F000u}, {0x80000u, 0x90000u},
                                                        {0xA0000u, 0xC0000u}};
};
inline constexpr uint32_t kVblankCount = 0x831A7AC0u;   // Z12: the vblank count, 4 bytes (np_digest.h:68)
// T17b: the D3D vblank record, located at run time (ledger R329's census; the user's word R330).
inline constexpr uint32_t kD3dDevicePtr = 0x83579C64u;   // R329: BE u32, the D3D device (graphics object 0x83579C28 + 60)
inline constexpr uint32_t kVblankCallbackOffset = 15596; // R329: device + 15596 holds the vblank callback pointer
inline constexpr uint32_t kVblankRecordOffset = 15600;   // R329: device + 15600, the vblank count the ISR bumps
inline constexpr uint32_t kVblankRecordBytes = 16;       // R329: device + 15600..15615, the whole pacing record
inline constexpr uint32_t kVblankCallback = 0x82766400u; // R329: sub_82766400, the D3D vblank callback
inline constexpr size_t kHostStacksMax = 64;             // T17b: the judge's host_stacks buffer (jp2a: 5 threads)
// T17c (R347): a host-only stack is kept only inside [kHostStackFloor, kHostStackCeiling] (moved from the glue, S5 M3).
inline constexpr uint32_t kHostStackFloor = 0x70000000u, kHostStackCeiling = 0x7F000000u;
// sizeof(X_KPCR), xthread.h:209-211; xthread.cpp:392 SystemHeapAlloc(0x2D8)
inline constexpr uint32_t kPcrBytes = 0x2D8;
inline constexpr size_t kPcrByteLinesMax = 64;  // T17c: "[rb] judge host pcr bytes" lines a RUN, then one cap line
inline constexpr size_t kPcrBytesShown = 16;    // T17c: the changed bytes a host pcr bytes line lists
// np_digest.h kSceneMt 0x8357B5C0, the scene Mersenne Twister (624 words + next pointer + draws left), digest region
// mt_8357B5C0+2504, in this page: carried state, so a stale copy cannot heal before the digest reads it; R369 (control
// (d); the fighter page 0x83033 healed within one frame: R367-R369).
inline constexpr uint32_t kSceneMtKey = 0x8357Bu;
inline constexpr uint64_t kSlowPointUs = 400000;        // Z14
inline constexpr size_t kJudgePageBytes = 4096;
inline constexpr size_t kJudgeKeysShown = 16;           // Z13 / Z30: the first 16 keys of a set are printed

// T18c (ledger R408): the judge's hashing helpers, moved out of rb_judge_point.cpp's anonymous namespace (bodies
// unchanged) so rung 2's report (rb_rung2_glue.cpp) hashes what Sample hashes. Hash: XXH3-64 of [p, p + n), 0 for n 0.
// StackHash: Hash of [rsp, top), 0 when rsp is 0 or not below top.
uint64_t Hash(const void* p, size_t n);
uint64_t StackHash(uintptr_t rsp, uintptr_t top);
// ForEachSavedFlow's callback: the live state of every saved flow (fields and the stack hash over [rsp, base) when
// hash_from == 0, else over [hash_from, base) for the flow named in `want`).
struct LiveFlow {
  const FlowStack* flow;
  uint64_t serial;
  uintptr_t rsp;
  uint32_t owner;
  uint8_t user_flag;
  FlowEntry entry;
  void* arg;
  uintptr_t base;
};
// ctx is a std::vector<LiveFlow>*; appends f's live state.
void CollectFlow(const FlowStack& f, void* ctx);
// T18 fix 1 (ledger R414 C-2): PointJudge::HostTableHash's body as a free function (the member calls it), so rung 2's
// report hashes the host fiber table as Sample does: each entry as buf, host_fiber, is_initial, then the count read;
// *count (when not null) = host_fiber_table(nullptr, 0).
uint64_t HostTableHashOf(const JudgeOps& ops, size_t* count);

class PointJudge final : public JudgeHook {
 public:
  // RZ-4 and M9. Null and *why set ("load smoke on" / "ops incomplete" / "free-running list", tested in that order)
  // when: load_smoke; any JudgeOps member null; ops.free_running does not return exactly one range named
  // "KeTimeStampBundle uptime" with bytes == 4. The glue logs "[rb] judge refused: <why>" (T16e). Allowed ranges =
  // that range + {kVblankCount, 4}. Never freed by the glue (the host test deletes its own). T17b: unchanged (the SDK
  // register still holds exactly the one range); the D3D vblank record is located at the first filled sample, held
  // apart from allowed_ in record_ (its own class, kVblankRecord), and Allowed() lists it third once found.
  static PointJudge* Create(const JudgeOps& ops, const JudgeConfig& config, bool load_smoke, std::string* why);
  // T17b: allowed_'s two ranges, then the vblank record {device + 15600, 16} once located.
  std::vector<Range> Allowed() const;
  void AtCut(uint32_t n, uint64_t fight_boundary, Driver& d) override;
  // At run end, on the UI thread after Driver::Close (T16e). Takes the judge's mutex (AtCut holds it for its whole
  // body) for at most 2000 ms; on time-out logs "[rb] judge totals not printed: a point still running" and returns
  // false (nothing else printed: no left poked line either). Else, once only: schedule_.Finish() and every
  // round-ended point recorded (not after a stop: the stopped point is not turned into a round-ended one), then
  // Judge(points, nlo, kmax, the first stop's reason) with nlo = d.Totals().not_loadable[1] + ... + [5]
  // (rb_judge_report.py:12-14) and the TotalsLine with the control and ctl_done_ (W1, W2 of T16 fix 1), then
  // "[rb] judge put-back invalidate_none=<n>"; returns true. A later call returns false (W11: the glue prints its
  // protect line only after a true). Also after the judge stopped (its points so far). Calls no SDK op but
  // set_miss_drop(0) (m7: a waiting (a) point round-ended here) (Close has Disabled the SDK); a control that never
  // acted logs its none line here; a (b) byte still poked by a point round-ended here is logged, not written back
  // (W5: "[rb] judge control b: left poked key= addr= old= new= point=", level 1, once).
  bool Finish(const Driver& d);
  const std::vector<PointResult>& Points() const { return points_; }
  bool Stopped() const { return stopped_; }

 private:
  // F's state of one flow (Z22, BLK-2): the six fields LoadFibers writes and the hash of [rsp, base) at F.
  struct FlowAtF {
    const FlowStack* flow = nullptr;
    uint64_t serial = 0;
    uintptr_t rsp = 0;
    uint32_t owner = 0;
    uint8_t user_flag = 0;
    FlowEntry entry = nullptr;
    void* arg = nullptr;
    uint64_t hash = 0;
  };

  PointJudge(const JudgeOps& ops, const JudgeConfig& config, std::vector<Range> allowed);
  void Log(int level, const char* fmt, ...);
  void Stop(const char* why);
  bool Ending(const Driver& d);  // Closing() or Dead(): stopped "closing", true
  // T18-0 (ledger R398 (1)): the close test after a kOk load. Dead: Ending's stop, true; Closing: *route = true.
  bool LoadedClose(const Driver& d, bool* route);
  void CloseTail(const PointResult& r);  // the close route's stop: closing after load, or put-back bad after close
  void Record(PointResult r, bool timed);
  void TakeRoundEnded();
  void Sample(uint32_t n, uint64_t b, uint32_t index, uint32_t k, Driver& d);
  void LoadPoint(uint32_t n, Driver& d);
  bool Buffers(size_t listed);
  bool ReadKeys(std::vector<uint32_t>* keys, std::vector<uint8_t>* masks, std::vector<uint8_t>* has_mask);
  bool ReadGuest(uint32_t address, uint8_t* out, size_t n);
  // T17b: a big-endian word through page_ptr + guarded_copy, one read per 4 KB page it touches; false = a page_ptr
  // null or a faulted read.
  bool ReadBe32(uint32_t address, uint32_t* out);
  // T17b (R329): the device (BE u32 at kD3dDevicePtr) and its callback word (device + 15596); true when device != 0
  // and the callback is kVblankCallback. *device and *callback hold what was read (0 where nothing was); *read_ok is
  // false when a word could not be read (ReadBe32 false: a null page or a faulted copy), true otherwise (T17b fix 1).
  bool LocateRecord(uint32_t* device, uint32_t* callback, bool* read_ok);
  // T17b: the ERROR line "[rb] judge: no vblank record device=%08X callback=%08X read=<ok|fault>" (T17b fix 1, M-7:
  // read=fault when a word could not be read, so a 00000000 read apart from a fault), then Stop(kNoVblankRecordStop).
  void NoRecord(uint32_t device, uint32_t callback, bool read_ok);
  // T17b: the host stacks for this point (ops.host_stacks), the once line at the first call. T17c: also this
  // point's host PCR pages (host_pcrs_), from the same entries.
  void ReadHostStacks();
  // T17c (R347): the "[rb] judge host pcr bytes" line of one kHostPcr page (the bytes that made it kHostPcr), capped
  // at kPcrByteLinesMax a run, then one cap line.
  void PcrBytes(uint32_t key, const uint8_t* before, const uint8_t* after, const uint8_t* mask512, uint32_t index);
  bool WriteGuest(uint32_t address, const uint8_t* in, size_t n);
  uint64_t HostTableHash(size_t* count);
  const uint8_t* OutsideMask(uint32_t key, const uint8_t* mask512, uint8_t* out512) const;
  void Classify(uint32_t key, const uint8_t* before, const uint8_t* after, const uint8_t* mask512, PointResult* r);
  // The controls (Z25 with BLK-3, m2, m6, m12; T16d2).
  bool OneShot() const { return config_.control >= 'a' && config_.control <= 'e'; }
  bool Eligible(char x) const { return config_.control == x && !ctl_done_; }
  void ControlLine(const char* key, const char* flow, const char* addr, const char* old_v, const char* new_v,
                   uint32_t point, const char* tail = "");
  void ControlNone();
  bool XorByte(uint32_t address, uint8_t* old_v, uint8_t* new_v = nullptr);
  void UndoControls(bool stopping);
  void PokeB(uint32_t n, uint64_t b, Driver& d);

  JudgeOps ops_;
  JudgeConfig config_;
  std::vector<Range> allowed_;  // the register's range first, then the vblank count (guest addresses only)
  // T17b: the D3D vblank record (found at the first filled sample; re-checked at step 8 of every executed point
  // against record_device_) and the current point's host-only guest stacks (read at its step 8).
  Range record_{0, 0};
  bool record_found_ = false;
  uint32_t record_device_ = 0;
  std::vector<Range> host_stacks_;
  // T17c (R347): this point's host PCR pages (read at its step 8 with the stacks) and their ranges for ClassifyPage.
  std::vector<HostPcrPage> host_pcrs_;
  std::vector<Range> host_pcr_ranges_;
  size_t pcr_byte_lines_ = 0;  // T17c: host pcr bytes lines this run (kPcrByteLinesMax, then the cap line once)
  bool pcr_cap_logged_ = false;
  bool stacks_logged_ = false;
  uint64_t host_stack_skipped_ = 0;  // summed over the walks (one per executed point, not per thread); the totals
                                     // line's host_stack_skipped=
  Schedule schedule_;
  std::timed_mutex mu_;
  std::vector<PointResult> points_;
  bool stopped_ = false, finished_ = false, on_logged_ = false;
  std::string stop_reason_;  // the first stop's reason (W1): Judge fails on any but closing and closing after load
  uint32_t slow_ = 0;
  uint64_t putback_invalidate_none_ = 0;
  uint64_t point_invalidate_none_ = 0;  // W7: the point's own count (step 13), added at Record, dropped on a stop
  uint64_t point_t0_ = 0;  // the load cut's step 1 time (us = now minus it, Z23 step 16)
  // Buffers (Z27), allocated at the first sample through ops.alloc, never freed.
  uint8_t* present_ = nullptr;
  size_t present_pages_ = 0;
  uint8_t* outside_ = nullptr;
  size_t outside_pages_ = 0;
  uint8_t* scratch_ = nullptr;
  // The waiting point (sampled, its load not reached): F's state, live reads at F's cut.
  bool active_ = false;
  PointResult cur_{};
  std::vector<uint32_t> keys_f_;
  std::vector<uint8_t> masks_f_;      // 512 bytes a key (zero for a whole key)
  std::vector<uint8_t> has_mask_f_;   // 1 = masked (listed_mask true)
  std::vector<uint8_t> committed_f_;  // committed_keys at F
  std::vector<uint64_t> hash_f_;      // PageHash at F (0 for a key not committed at F: never read)
  std::vector<FlowAtF> flows_f_;
  uint64_t ctx_hash_f_ = 0;
  std::vector<uint32_t> records_f_;
  std::vector<uint64_t> record_hash_f_;
  std::vector<uint32_t> nv_ids_f_;
  std::vector<uint64_t> nv_hash_f_;
  uint64_t host_hash_f_ = 0;
  uint64_t made_f_ = 0, freed_f_ = 0, created_f_ = 0, restarted_f_ = 0;
  size_t host_count_f_ = 0;
  // The key sets of the point being ended (Z30's key lines) and the site 6 keys (Z13).
  std::vector<uint32_t> still_keys_, outside_keys_, free_keys_, putback_keys_, commit_keys_, site6_keys_;
  std::vector<uint32_t> vblank_record_keys_, host_stack_keys_;  // T17b: beside free_keys_, their own key lines
  std::vector<uint32_t> host_pcr_keys_;                          // T17c: beside host_stack_keys_, its own key line
  // The controls' state (Z25, BLK-3). ctl_done_: a-e acted at a point that reached its red (step 12, or step 13 under
  // noload; (d) at step 13), f logged its line; then the control acts no more. acted_: a-e acted at the waiting
  // point. The pending undos: (a)'s miss drop on, (c)'s skip-stack set, (b)'s and (e)'s XORed byte.
  bool ctl_done_ = false, ctl_none_ = false, ctl_ever_ = false, acted_ = false, b_tried_ = false, finishing_ = false;
  bool drop_on_ = false, skip_on_ = false, poke_b_ = false, poke_e_ = false;
  bool loaded_ok_ = false;  // T18-0: step 10 returned kOk at this point (cleared at each LoadPoint's start)
  uint32_t poke_b_addr_ = 0, poke_e_addr_ = 0;
  uint8_t poke_b_old_ = 0, poke_b_new_ = 0;  // W5: the (b) byte before and after its poke, for the left poked line
  uint32_t poke_b_point_ = 0;
};

}  // namespace doa4::rb::judge
