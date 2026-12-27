// The rollback exe's rung 2 hook, pure part (plan T18, Amendment G4: G4-R3, G4-R5, G4-R7, G4-R8; G4-F B1, B8, M2,
// M4, M5, M6; ledger R401 carries (1)-(3), R404 (3), (5), R406, R408; brief t18c-brief.md section 1 (a)): the switches
// (DOA4_RB_RUNG2, DOA4_RB_RUNG2_CONTROL, DOA4_RB_RUNG2_PAD), the np-keyed schedule of the hook's cuts (the snapshot at
// F, the one-shot load at F + 8, the re-run F + 1 .. F + 8), the refusals before a load, the kOk-to-restore sequence
// over plain function pointers, the whole-list report's compare, the coarse part of a key and the hook's log lines. Standard
// C++ plus rollback/rb_rewind.h (PadSwitch, ParsePadSwitch): no rex header, no Driver, no guest memory, no logging.
// Host-tested by tests/host/rb_rung2_host_test.cpp (run_rb_rung2_test.bat); rb_rung2_glue.cpp (the hook) calls it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "rollback/rb_rewind.h"

namespace doa4::rb::rung2 {

// ---- the switches ----
// at null: off, nothing else read. Else at is F: decimal digits only, 0..0xFFFFFFF7 (F + 8 must not wrap); refusals
// "F not an integer" (empty, a sign, a space, any other character) and "F too large" (every all-digit value above
// 4294967287). control: null or exactly "k" (else "control not k"). pad: null or ParsePadSwitch's form (else "pad: "
// and its refusal). refused = the first refusal in the order at, control, pad (empty = none).
inline constexpr uint32_t kMaxF = 0xFFFFFFF7u;
struct Rung2Config {
  bool on = false;
  std::string refused;
  uint32_t F = 0;
  bool control_k = false;
  bool has_pad = false;
  rewind::PadSwitch pad;
};
Rung2Config ParseRung2(const char* at, const char* control, const char* pad);

// ---- the schedule (G4-R3; R404 (5); R401 carries (1)-(2): its own Kept() flag, no loaded_ok_ / CloseTail) ----
// OnCut is called once per hook call with the cut block's np frame (-1 = np off: always kNone). First pass: kSnapshot
// at np == F (once); kFirst at F + 1 .. F + 7 after a snapshot; kLoad at np == F + 8 after a snapshot, once (the
// one-shot); every other np kNone. After the kLoad, until Loaded() or Refused(), every np is kNone. After Loaded()
// (a kept kOk): kRerun for the next expected np F + 1 .. F + 8 in order (Done after F + 8, then kNone for ever); any
// other np once kLost, then kNone for ever. After Refused(reason): kNone for ever.
enum class Step : uint8_t { kNone, kSnapshot, kFirst, kLoad, kRerun, kLost };

class Schedule {
 public:
  explicit Schedule(uint32_t F) : f_(F) {}
  Step OnCut(int64_t np);
  void Loaded();
  void Refused(const std::string& reason);
  uint32_t F() const { return f_; }
  bool Done() const { return done_; }
  bool Kept() const { return kept_; }
  bool Snapped() const { return snap_; }
  bool LoadIssued() const { return load_issued_; }
  bool IsRefused() const { return refused_; }
  bool Lost() const { return lost_; }
  uint32_t RerunSeen() const { return rerun_seen_; }
  const std::string& RefusedReason() const { return reason_; }
  int64_t Expected() const { return next_; }  // the re-run's next expected np (kLost's line)
  // The totals line's refused= when Finish prints it: the refusal's reason; else, no load issued: "F not seen" (no
  // snapshot: F's cut never came, G4-F M4's "F not a fight boundary") or "F+8 not seen" (a snapshot, no first-pass
  // F + 8 cut); else "" (a load issued and kept: none).
  std::string ReasonAtFinish() const;

 private:
  uint32_t f_;
  bool snap_ = false, load_issued_ = false, kept_ = false, refused_ = false, done_ = false, lost_ = false;
  int64_t next_ = 0;
  uint32_t rerun_seen_ = 0;
  std::string reason_;
};

// ---- the sweep (DOA4_RB_RUNG2_EVERY, DOA4_RB_RUNG2_MASKS): many windows in one replay ----
// every: decimal 1..100000, the frames between one window's F + 8 and the next window's F. masks: a comma list of
// decimal or 0x numbers up to 32 bits; the windows use them in turn (each window's render-skip mask, so mask 0 windows
// stand between the others as the control). Off (null, null): one window, as before. refused: "every not 1..100000",
// "masks not a list", "masks without every"; every is 0 and masks empty then.
struct SweepConfig {
  uint32_t every = 0;
  std::vector<uint32_t> masks;
  std::string refused;
};
SweepConfig ParseSweep(const char* every, const char* masks);
// Asked at every cut before OnCut(np): true = start a new Schedule(*next_f). A done window: F + 8 + every, or np when that
// has passed. A refused one, or one whose F + 8 was skipped (the round ended): np + every. F itself skipped: np. A window
// under way, one whose load has no answer yet, and a lost one (the re-run left its order): false.
bool SweepNext(const Schedule& s, int64_t np, uint32_t every, uint32_t* next_f);

// ---- the refusals before a load (G4-R5, G4-F B8) ----
// The device word's accepted range: [0x40000000, 0x40100000 - 11412], so device + 11408 + 4 <= 0x40100000.
inline constexpr uint32_t kDeclOffset = 11408;
// The D3D per-present counters the load rewinds (ledger A13; R432's census): each written only by the D3D library's
// sub_82765AE0 (+1 per present, main thread). Read at F's cut as raw guest bytes, written back at the load.
inline constexpr uint32_t kD3dPresentCount = 0x831A7AC4u;    // u32: the present count (writer sub_82765AE0, ledger A13)
inline constexpr uint32_t kD3dRing1Index = 0x8357A150u;      // u64: ring 1's write index (writer sub_82765AE0, A13)
inline constexpr uint32_t kD3dRing1Slots = 0x8357A158u;      // 64 start + 64 end u64 CPU timestamps (sub_82765AE0, main thread)
inline constexpr uint32_t kD3dRing1SlotsBytes = 0x400u;      // 1024 bytes immediately following kD3dRing1Index
inline constexpr uint32_t kD3dRing2Index = 0x8357A558u;      // u64: ring 2's write index (writer sub_82765AE0, A13)
bool DeviceInRange(uint32_t device);
struct PreLoad {
  uint32_t F = 0;
  uint32_t replay_frames = 0;
  bool audio_ok = false;
  uint64_t done = 0, budget = 0;
  uint32_t extra_vblanks = 0, limiter_pending = 0;
  uint32_t device = 0;
  std::string clocks;  // "clocks: <name> id=<id> kind=<name>" built by the glue; empty = none
};
// Null (go) or the first refusal: "not a replay", "F+8 beyond the recording", "audio state not readable", "audio
// callback pending", "extra vblanks pending", "limiter pending", "device out of range", then in.clocks (the returned
// pointer is in.clocks' text then).
const char* PreLoadRefusal(const PreLoad& in);

// ---- the kOk-to-restore sequence (S5 m6) ----
// load_frame returns 0 for kOk, else the RbLoad value. restore_clocks: null = ok, else the refusal's text.
struct LoadOps {
  void* ctx = nullptr;
  int (*load_frame)(void* ctx, uint32_t n) = nullptr;
  bool (*rewind)(void* ctx) = nullptr;
  const char* (*restore_clocks)(void* ctx) = nullptr;
  bool (*set_counters)(void* ctx) = nullptr;
  void (*arm_hold)(void* ctx) = nullptr;     // the re-run hold (rb_rewind.h RerunHold; ledger R430 (2)): cannot fail
  bool (*write_decl)(void* ctx) = nullptr;
  bool (*write_d3d)(void* ctx) = nullptr;    // the D3D per-present counters (ledger A13): F's raw bytes back
  void (*arm_pad)(void* ctx) = nullptr;
  void (*log)(void* ctx, int level, const char* text) = nullptr;  // 0 info, 1 warn, 2 error
  void (*terminate)(void* ctx, uint32_t code) = nullptr;
};
struct LoadPlan {
  bool control_k = false;
  bool has_pad = false;
};
enum class LoadKind : uint8_t { kRefused, kKept, kFatal };
struct LoadOutcome {
  LoadKind kind = LoadKind::kRefused;
  int code = 0;      // kRefused: load_frame's value
  std::string step;  // kFatal: the failing step's name ("rewind", "clocks <text>", "counters", "decl", "d3d")
};
inline constexpr uint32_t kRestoreExit = 71;
// load_frame(n_F); not kOk: kRefused with its code, nothing else called. kOk: rewind, restore_clocks, set_counters (or,
// under control k, no call and "[rb] rung2 control k: counters not restored"), arm_hold, write_decl, write_d3d,
// arm_pad (only with has_pad), "[rb] rung2 restore ok", kKept. A failing step: "[rb] rung2 restore failed after load
// (<step>): exit 71" at level 2, terminate(71), kFatal, nothing called after it. (T19 Step 6a, ledger R430 (2), A13:
// the audio units' and the SDK lockstep values' restore gave way to arm_hold; write_d3d is new.)
LoadOutcome RunLoad(const LoadOps& ops, uint32_t n_F, const LoadPlan& plan);

// ---- the report (G4-R8, G4-F M6 (1)) ----
struct StateSet {
  std::vector<uint32_t> keys;          // the listed keys, ascending
  std::vector<uint64_t> page_hash;     // per key (0: not committed)
  std::vector<uint64_t> flow_hash;     // per saved flow, in for_each_saved_flow's order
  uint64_t ctx_hash = 0;
  std::vector<std::pair<uint32_t, uint64_t>> nv;  // (id, hash) per nv_restore row, in block order
  std::vector<uint64_t> record_hash;   // per fiber record of the block (kFiberRecordBytes each), in block order
  uint64_t host_hash = 0;              // the host fiber table (judge::HostTableHashOf)
  bool failed = false;                // capture failed (a null block or page, a failed copy_nv): report only
};
inline constexpr size_t kKeysShown = 16;
struct Report {
  bool list_changed = false;  // the key vectors differ: nothing else compared
  uint32_t pages_differ = 0;
  uint32_t stacks_differ = 0;
  uint32_t block_differ = 0;
  std::vector<uint32_t> keys;   // every differing key, ascending
  std::vector<uint32_t> shown;  // the first `shown` of them
};
// Keys differ: list_changed, nothing else. Else pages_differ = keys whose page hashes differ; stacks_differ = flows
// differing by index plus the flow-count difference; block_differ = the context (1), nv rows by index plus the
// count difference, records by index plus the count difference, and the host fiber table (1) (ledger R414 C-2).
Report Compare(const StateSet& ref, const StateSet& now, size_t shown = kKeysShown);

// ---- the part classes (R404 (3)) ----
using KeyRanges = std::vector<std::pair<uint32_t, uint32_t>>;  // [first key, end key)
inline constexpr uint32_t kPhysicalFirstKey = 0xA0000u;        // rb_judge_point.cpp:40
struct PartTables {
  uint32_t physical_first_key = kPhysicalFirstKey;
  KeyRanges physical, heap, regions, fibers;
};
// A span of guest ADDRESSES [lo, hi) (rb_spans.h Span) as keys: [lo >> 12, (hi + 0xFFF) >> 12).
std::pair<uint32_t, uint32_t> KeysOfSpan(uint32_t lo, uint64_t hi);
// "phys" (key >= physical_first_key or in physical), "heap", "region", "fiber", else "other"; tested in that order.
const char* PartOf(uint32_t key, const PartTables& t);

// ---- the hook's lines (exact; T18a pins them) ----
// "[rb] rung2 on: at np=<F> pad=<j:user:0xMASK|none> control=<k|none>"
std::string OnLine(const Rung2Config& c);
// "[rb] rung2 report np=<k> pages_differ=<p> stacks_differ=<s> block_differ=<b> keys=<0xKKKKK:part,...|->" plus
// " capture=failed" and " first=missing" when set; a list_changed report gives ListChangedLine instead.
std::string ReportLine(int64_t np, const Report& r, const PartTables& t, bool capture_failed, bool first_missing);
// "[rb] rung2 list changed np=<k> ref_keys=<a> now_keys=<b>"
std::string ListChangedLine(int64_t np, size_t ref_keys, size_t now_keys);
// "[rb] rung2 totals: loaded=<0|1> refused=<reason|none> rerun_boundaries=<n> report_pages_differ_max=<m>"
std::string TotalsLine(const Schedule& s, uint32_t pages_differ_max);

}  // namespace doa4::rb::rung2
