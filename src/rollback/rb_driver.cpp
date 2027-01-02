// The pure driver (rollback savestate core, Stage 3, T15; rb_driver.h). Every outside call goes through DriverOps;
// no SDK, game, Windows or clock call here. Host-tested by tests/host/run_rb_driver_test.bat.

#include "rb_driver.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>

namespace doa4::rb {

namespace {
bool RowCopiesNv(const SavedRow& row) {
  if (row.kind == 1) return true;
  if (row.kind != 2) return false;
  if (row.start == 0 && row.site == 0 && row.lr == 0) return true;
  return row.start == kLoaderThreadStart && row.site == kLoaderIdleWaitSite && row.lr == kLoaderIdleWaitLr;
}
}  // namespace

const char* RbLoadName(RbLoad r) {
  switch (r) {
    case RbLoad::kOk: return "kOk";
    case RbLoad::kNotLoadable: return "kNotLoadable";
    case RbLoad::kSitesDiffer: return "kSitesDiffer";
    case RbLoad::kGpuBusy: return "kGpuBusy";
    case RbLoad::kFiberRunning: return "kFiberRunning";
    case RbLoad::kNoMemory: return "kNoMemory";
    case RbLoad::kNotAtCut: return "kNotAtCut";
    case RbLoad::kProtectOnRelease: return "kProtectOnRelease";
  }
  return "?";
}

uint64_t HostBlock::StackBytes() const {
  uint64_t n = guest_stack_bytes.size();
  for (const FiberSnapshot::Flow& f : fibers.flows) n += f.stack.size();
  return n;
}

uint64_t HostBlock::NvBytes() const {
  uint64_t n = 0;
  for (const SavedRow& r : rows) n += r.nv_restore ? rex::savestate::kNvSetBytes : 0;
  return n;
}

uint64_t HostBlock::Bytes() const { return ctx.size() + StackBytes() + record_bytes.size() + NvBytes(); }

Driver::Driver(const DriverOps& ops, const DriverConfig& config) : ops_(ops), config_(config) {
  if (config_.window == 0) config_.window = kDriverWindow;
  ring_.reserve(config_.window + 1);
}

void Driver::Log(int level, const char* fmt, ...) {
  char text[2048];  // T15g fix 1: the totals line passes 512 characters
  va_list args;
  va_start(args, fmt);
  std::vsnprintf(text, sizeof text, fmt, args);
  va_end(args);
  ops_.log(level, text);
}

void Driver::Max(std::atomic<uint64_t>& a, uint64_t v) {
  if (v > a.load(std::memory_order_relaxed)) a.store(v, std::memory_order_relaxed);  // one writer: the cut's thread
}

void Driver::LeaveCut() {
  at_cut_ = false;
  cut_filled_ = false;
  cut_ctx_ = nullptr;
  in_cut_.store(false, std::memory_order_seq_cst);
}

void Driver::EndCut() {
  at_cut_ = false;
  cut_filled_ = false;
  ops_.cut_end();
  LeaveCut();
}

const HostBlock* Driver::BlockOf(uint32_t frame) const {
  for (const HostBlock& b : ring_) {
    if (b.frame == frame) return &b;
  }
  return nullptr;
}

std::vector<uint32_t> Driver::RingFrames() const {
  std::vector<uint32_t> out;
  for (const HostBlock& b : ring_) out.push_back(b.frame);
  return out;
}

uint32_t Driver::SaveOfNpFrame(int64_t np_frame) const {
  if (np_frame < 0) return 0;
  for (const HostBlock& b : ring_) {
    if (b.np_frame == np_frame) return b.frame;
  }
  return 0;
}

void Driver::CountLoad(RbLoad r) {
  const uint32_t i = uint32_t(r);
  totals_.loads[i].fetch_add(1, std::memory_order_relaxed);
  ++fight_.loads[i];
}

// The host block of this cut (P4). The rows are this cut's ParkOthers rows (rows_, row_count_). Returns the
// not-loadable reason (0 = none).
uint32_t Driver::BuildBlock(HostBlock* b, void* ctx, size_t ctx_bytes, Park park, int64_t np_frame, uint64_t* nv_us) {
  *nv_us = 0;  // T15f fix 2 (Y5): 0 unless the copy loop below runs
  b->frame = open_ + 1;
  b->np_frame = np_frame;
  b->filled = false;
  const auto* c = static_cast<const uint8_t*>(ctx);
  b->ctx.assign(c, c + ctx_bytes);
  b->fibers.flows.clear();
  b->records.clear();
  b->record_bytes.clear();
  b->guest_stacks.clear();
  b->guest_stack_bytes.clear();
  b->rows.clear();
  const uint32_t caller = ops_.caller_id();
  for (size_t i = 0; i < row_count_; ++i) {
    const rex::savestate::ThreadRow& r = rows_[i];
    if (r.id == caller || (r.kind != 1 && r.kind != 2)) continue;
    b->rows.push_back(SavedRow{r.id, r.site, r.sp, r.lr, r.ctx_hash, r.kind, r.start});
  }
  // R-17 by Q3's mapping, the first that holds: 1 kTimeout, 2 kUnlisted (threads may run: no flow or record is
  // copied), 3 SaveFibers false, 4 a record not read.
  if (park == Park::kTimeout) return kNotParked;
  if (park != Park::kParked) return kUnlistedThread;
  if (!ops_.save_fibers(&b->fibers)) return kFiberPremise;
  if (record_room_.size() < kDriverRecords) record_room_.resize(kDriverRecords);
  size_t n = ops_.fiber_records(record_room_.data(), record_room_.size());
  if (n > record_room_.size()) {
    record_room_.resize(n);
    n = ops_.fiber_records(record_room_.data(), record_room_.size());
    if (n > record_room_.size()) return kSaveFailed;  // grew again between the two reads
  }
  b->record_bytes.resize(n * size_t(kFiberRecordBytes));
  bool all_records_committed = false;
  if (ops_.guest_ranges_committed != nullptr && n > 1) {
    GuestRange stack_ranges[64];
    std::vector<GuestRange> heap_ranges;
    GuestRange* buf = stack_ranges;
    if (n > std::size(stack_ranges)) {
      heap_ranges.resize(n);
      buf = heap_ranges.data();
    }
    for (size_t i = 0; i < n; ++i) buf[i] = GuestRange{record_room_[i], kFiberRecordBytes};
    all_records_committed = ops_.guest_ranges_committed(buf, n);
  }
  for (size_t i = 0; i < n; ++i) {
    const uint32_t rec = record_room_[i];
    if (!all_records_committed && !ops_.guest_committed(rec, kFiberRecordBytes)) {  // R216: a page given back: skipped, counted, never read
      ++fight_.records_skipped;
      totals_.records_skipped.fetch_add(1, std::memory_order_relaxed);
      continue;
    }
    const size_t k = b->records.size();
    b->records.push_back(rec);
    if (!ops_.read_guest(rec, b->record_bytes.data() + k * kFiberRecordBytes, kFiberRecordBytes)) return kSaveFailed;
  }
  b->record_bytes.resize(b->records.size() * size_t(kFiberRecordBytes));
  if (ops_.collect_guest_stacks != nullptr) {
    if (!ops_.collect_guest_stacks(ctx, ctx_bytes, rows_, row_count_, b->records.data(), b->record_bytes.data(),
                                   b->records.size(), &b->guest_stacks)) {
      return kSaveFailed;
    }
    uint64_t total_stack_bytes = 0;
    if (ops_.guest_ranges_committed != nullptr && b->guest_stacks.size() > 1) {
      GuestRange stack_ranges[64];
      std::vector<GuestRange> heap_ranges;
      GuestRange* buf = stack_ranges;
      if (b->guest_stacks.size() > std::size(stack_ranges)) {
        heap_ranges.resize(b->guest_stacks.size());
        buf = heap_ranges.data();
      }
      size_t count = 0;
      for (GuestStackRange& s : b->guest_stacks) {
        if (s.size == 0) continue;
        buf[count++] = GuestRange{s.addr, s.size};
        s.offset = uint32_t(total_stack_bytes);
        total_stack_bytes += s.size;
      }
      if (count > 0 && !ops_.guest_ranges_committed(buf, count)) return kSaveFailed;
    } else {
      for (GuestStackRange& s : b->guest_stacks) {
        if (s.size == 0) continue;
        if (!ops_.guest_committed(s.addr, s.size)) return kSaveFailed;
        s.offset = uint32_t(total_stack_bytes);
        total_stack_bytes += s.size;
      }
    }
    b->guest_stack_bytes.resize(size_t(total_stack_bytes));
    for (const GuestStackRange& s : b->guest_stacks) {
      if (s.size == 0) continue;
      if (!ops_.read_guest(s.addr, b->guest_stack_bytes.data() + s.offset, s.size)) return kSaveFailed;
    }
  }
  // T15f (plan R-21, brief F4): the threads are parked (the verdict above), so each kind-2 row idle outside guest code
  // (site 0, lr 0: no guest frame live, rb_driver.h) gets its whole hashed set copied; a load writes it back instead of
  // comparing its hash. A copy that fails leaves nv_restore false (the hash compare stays), counted.
  // T15f fix 1 (ledger R258, X1; R-21's wording): HOST kind-2 rows only (start 0). R249's evidence for the copy is
  // the Audio Worker and the XMA decoder, both host threads (start 0); no guest kind-2 thread (the loader, the XAPI
  // helper, the sound threads) was shown to need it, so a guest kind-2 row keeps the hash compare. The site test
  // is pinned by host rows (n x1a): a host kind-2 row saved in another wait is never copied.
  // T15f fix 2 (plan R-34, ledger R270-R272, Y1): EVERY saved kind 1 row's set is copied too, at any site, lr and
  // start: the verdict above parked it (depth >= 1). Why: spike S-1 found six pool rows (ids 22, 30, 34-36, 38) whose
  // v14-v31 move while they wait at the same site, sp and lr (lr 82792204, sub_827921C0's
  // NtSignalAndWaitForSingleObjectEx); writing the saved set back at a load keeps the timeline bit exact whatever moves
  // them (F-VMX, not placed), where dropping v14-v31 from the compare would not. A failed copy is R-21's rule carried to
  // kind 1: nv_restore false, the hash compare stays, counted copy_nv_failed. Y7: the thread is held at its outermost
  // wait (the 1-to-0 leave is gated); an inner leave is not, so a row at depth >= 2 is copied like one at depth 1.
  // Y5: the loop is timed (nv_us), only when it runs; Boundary's boundary_us does not include it.
  const uint64_t t_nv = ops_.now_us();
  if (ops_.copy_nv_batch != nullptr) {
    uint32_t ids[kDriverRows];
    uint8_t* outs[kDriverRows];
    bool oks[kDriverRows];
    SavedRow* targets[kDriverRows];
    size_t batch = 0;
    for (SavedRow& row : b->rows) {
      if (!RowCopiesNv(row)) continue;
      if (batch < kDriverRows) {
        ids[batch] = row.id;
        outs[batch] = row.nv.data();
        targets[batch] = &row;
        ++batch;
      } else if (ops_.copy_nv(row.id, row.nv.data())) {
        row.nv_restore = true;
      } else {
        totals_.copy_nv_failed.fetch_add(1, std::memory_order_relaxed);
      }
    }
    if (batch > 0) {
      ops_.copy_nv_batch(ids, outs, oks, batch);
      for (size_t i = 0; i < batch; ++i) {
        if (oks[i]) {
          targets[i]->nv_restore = true;
        } else {
          totals_.copy_nv_failed.fetch_add(1, std::memory_order_relaxed);
        }
      }
    }
  } else {
    for (SavedRow& row : b->rows) {
      if (!RowCopiesNv(row)) continue;
      if (ops_.copy_nv(row.id, row.nv.data())) {
        row.nv_restore = true;
      } else {
        totals_.copy_nv_failed.fetch_add(1, std::memory_order_relaxed);
      }
    }
  }
  *nv_us = ops_.now_us() - t_nv;
  b->filled = true;
  return 0;
}

// The stop path (4), threads parked: the kept frames' counts (before Stop drops them), Stop, the glue's lines.
void Driver::StopFight() {
  fight_.last = open_;
  fight_.kept = uint32_t(ring_.size());
  fight_.kept_first = ring_.empty() ? 0 : ring_.front().frame;
  fight_.kept_last = ring_.empty() ? 0 : ring_.back().frame;
  for (const HostBlock& b : ring_) {
    FrameLog l;
    ops_.frame_log(b.frame, &l);
    fight_.pages_sum += l.pages;
    fight_.pages_max = std::max(fight_.pages_max, l.pages);
    fight_.overflow_sum += l.overflow;
    fight_.overflow_max = std::max(fight_.overflow_max, l.overflow);
  }
  ops_.stop();
  started_ = false;
  open_ = 0;
  stop_pending_ = false;
  stop_skip_ = 0;
  for (HostBlock& b : ring_) spare_.push_back(std::move(b));
  ring_.clear();
  totals_.stops.fetch_add(1, std::memory_order_relaxed);
  ops_.fight_stop(fight_);
}

// (2): the log started for a fight (at a fight cut with the log stopped, or after F1 (b)'s Stop), n starts at 1.
void Driver::StartFight() {
  ops_.start(config_.window);
  // T15g fix 1 F1 (e): a change made before the fight belongs to no frame of it: discarded (rb_changed.h).
  ops_.take_changed();
  started_ = true;
  open_ = 0;
  open_reason_ = 0;
  fight_ = FightTotals{};
  totals_.fights.fetch_add(1, std::memory_order_relaxed);
  ops_.fight_start();
}

void Driver::Fatal(const char* what) {
  Log(2, "[rb] disabled during a load (%s): guest memory is half restored; exit 71", what);
  dead_ = true;
  ops_.terminate(71);
}

const rex::savestate::ThreadRow* Driver::RowNow(uint32_t id) const {
  for (size_t i = 0; i < row_count_; ++i) {
    if (rows_[i].id == id) return &rows_[i];
  }
  return nullptr;
}

// Q3: "now" = this cut's ParkOthers rows, the caller's skipped by id (kind 1 and 2 only, as saved). T15f fix 2 (plan
// R-34's last sentence, Y4): every saved row and every new row is evaluated and each differing one logged (its kind,
// the saved and the now fields), then on a refusal one summary line; the verdict is the same (any row differs).
bool Driver::SitesDiffer(const HostBlock& b) {
  uint32_t differ = 0, added = 0;
  for (const SavedRow& s : b.rows) {
    const rex::savestate::ThreadRow* const now = RowNow(s.id);
    const char* field = nullptr;
    if (now == nullptr) {
      field = "gone";
    } else if (s.nv_restore && s.kind == 2 && s.start == 0 && (now->site != 0 || now->lr != 0)) {
      // T15f (R-21, brief F5): a host kind-2 row whose set a load writes back must be idle outside guest code now too
      // (a callback in flight at this cut would be overwritten); tested before the site compare so its field shows.
      // Host kind 2 only (fix 2, Y2; loader idle wait): guest rows have non-zero lr at their parked wait site.
      field = "not idle now";
    } else if (s.nv_restore && (s.kind == 1 || s.start != 0) && now->depth == 0) {
      // T15f fix 2 (R-34, Y2) and parked guest loader kind-2 row: a guest row whose set a load writes back must be
      // parked now (depth >= 1); tested before the site compare so its field shows. Defensive: a load runs only in a
      // cut that parked (an unparked cut marks its open frame and CanLoad then refuses every older frame), so a real
      // load never sees a parked row at depth 0; the host test reaches it through the fake's forced park verdict only.
      field = "not parked now";
    } else if (now->site != s.site) {
      field = "site";
    } else if (now->sp != s.sp) {
      field = "sp";
    } else if (now->lr != s.lr) {
      field = "lr";
    } else if (!s.nv_restore && now->ctx_hash != s.ctx_hash) {
      field = "ctx_hash";  // T15f: skipped for a row whose set the load writes back (R-21; fix 2, R-34: kind 1 too)
    }
    if (field == nullptr) continue;
    ++differ;
    if (now == nullptr) {
      Log(1, "[rb] load %u refused: sites differ: id=%u %s kind=%u (saved site=%d sp=%08X lr=%08X hash=%016llX; now not "
          "listed)", b.frame, s.id, field, unsigned(s.kind), s.site, s.sp, s.lr, static_cast<unsigned long long>(s.ctx_hash));
    } else {
      Log(1, "[rb] load %u refused: sites differ: id=%u %s kind=%u (saved site=%d sp=%08X lr=%08X hash=%016llX; now site=%d "
          "sp=%08X lr=%08X hash=%016llX depth=%u)", b.frame, s.id, field, unsigned(s.kind), s.site, s.sp, s.lr,
          static_cast<unsigned long long>(s.ctx_hash), now->site, now->sp, now->lr,
          static_cast<unsigned long long>(now->ctx_hash), now->depth);
    }
  }
  // R216: both ways: a kind 1 or 2 thread listed now (not the caller) that frame F did not have.
  const uint32_t caller = ops_.caller_id();
  for (size_t i = 0; i < row_count_; ++i) {
    const rex::savestate::ThreadRow& r = rows_[i];
    if (r.id == caller || (r.kind != 1 && r.kind != 2)) continue;
    const bool saved = std::any_of(b.rows.begin(), b.rows.end(), [&](const SavedRow& s) { return s.id == r.id; });
    if (!saved) {
      Log(1, "[rb] load %u refused: sites differ: id=%u new (listed now, kind %u, not at the save)", b.frame, r.id,
          unsigned(r.kind));
      ++added;
    }
  }
  if (differ == 0 && added == 0) return false;
  Log(1, "[rb] load %u sites differ: rows=%zu differ=%u new=%u", b.frame, b.rows.size(), differ, added);
  return true;
}

// T15g fix 1 F1 (d): LoadFrame's refusal while the window-changed flag is set (counted in loads not_loadable too).
RbLoad Driver::RefuseChanged(uint32_t frame, const char* where) {
  totals_.load_refused_changed.fetch_add(1, std::memory_order_relaxed);
  ++fight_.load_refused_changed;
  Log(1, "[rb] load %u refused: the window changed in the open frame (%s), not marked yet", frame, where);
  CountLoad(RbLoad::kNotLoadable);
  return RbLoad::kNotLoadable;
}

RbLoad Driver::LoadFrame(uint32_t frame) {
  if (dead_ || !at_cut_ || cut_ctx_ == nullptr || ops_.caller_id() != cut_thread_) return RbLoad::kNotAtCut;
  const uint64_t t_entry = ops_.now_us();  // T15f (R-23): total_us from here
  // T15g fix 1 F1 (d): a change in the still-open frame is not marked yet (the next cut's take marks it), and the list
  // and heap tables are at "now": refused, nothing called or written.
  if (ops_.peek_changed()) return RefuseChanged(frame, "at entry");
  RbLoad r = RbLoad::kOk;
  const HostBlock* b = BlockOf(frame);
  if (!ops_.enabled() || !ops_.can_load(frame) || b == nullptr || !b->filled) {
    r = RbLoad::kNotLoadable;
  } else if (SitesDiffer(*b)) {
    r = RbLoad::kSitesDiffer;
  } else {
    FiberRefusal why = FiberRefusal::kNone;
    if (!ops_.can_load_fibers(b->fibers, &why)) r = RbLoad::kFiberRunning;
  }
  if (r != RbLoad::kOk) {
    CountLoad(r);
    return r;
  }
  // T15 fix 1 F4 (ledger R220; the mirror of R216's save-side check): every record the block will write back is on
  // committed pages now. A page committed at F and given back since would fault the write-back with the threads parked
  // and memory half restored; refused here, before DrainGpu, with nothing written.
  bool need_per_range_check = true;
  if (ops_.guest_ranges_committed != nullptr) {
    GuestRange stack_ranges[64];
    std::vector<GuestRange> heap_ranges;
    const size_t total = b->records.size() + b->guest_stacks.size();
    GuestRange* buf = stack_ranges;
    if (total > std::size(stack_ranges)) {
      heap_ranges.resize(total);
      buf = heap_ranges.data();
    }
    size_t count = 0;
    for (const uint32_t rec : b->records) buf[count++] = GuestRange{rec, kFiberRecordBytes};
    for (const GuestStackRange& s : b->guest_stacks) {
      if (s.size == 0) continue;
      buf[count++] = GuestRange{s.addr, s.size};
    }
    if (count == 0 || ops_.guest_ranges_committed(buf, count)) {
      need_per_range_check = false;
    }
  }
  if (need_per_range_check) {
    for (const uint32_t rec : b->records) {
      if (!ops_.guest_committed(rec, kFiberRecordBytes)) {
        totals_.records_uncommitted.fetch_add(1, std::memory_order_relaxed);
        Log(1, "[rb] load %u refused: fiber record %08X's page is not committed now", frame, rec);
        CountLoad(RbLoad::kNotLoadable);
        return RbLoad::kNotLoadable;
      }
    }
    for (const GuestStackRange& s : b->guest_stacks) {
      if (s.size == 0) continue;
      if (!ops_.guest_committed(s.addr, s.size)) {
        Log(1, "[rb] load %u refused: guest stack %08X+%u is not committed now", frame, s.addr, s.size);
        CountLoad(RbLoad::kNotLoadable);
        return RbLoad::kNotLoadable;
      }
    }
  }
  // Safe point: before DrainGpu.
  if (closing_.load(std::memory_order_seq_cst)) return RbLoad::kNotAtCut;
  const uint64_t t_drain = ops_.now_us();
  const rex::savestate::GpuDrain drain = ops_.drain_gpu(kGpuDrainMs);
  const uint64_t drain_us = ops_.now_us() - t_drain;
  if (drain == rex::savestate::GpuDrain::kTimeout) {
    CountLoad(RbLoad::kGpuBusy);
    return RbLoad::kGpuBusy;
  }
  if (drain == rex::savestate::GpuDrain::kNoGpu) {
    if (!ops_.enabled()) {
      CountLoad(RbLoad::kNotLoadable);
      return RbLoad::kNotLoadable;
    }
    totals_.gpu_none.fetch_add(1, std::memory_order_relaxed);
    ++fight_.gpu_none;
  }
  // Safe point: before Load. From here to the end of the write-back the closing flag is not read.
  if (closing_.load(std::memory_order_seq_cst)) return RbLoad::kNotAtCut;
  // F1 (d): peeked again here, after DrainGpu (which waits up to kGpuDrainMs while host threads run), nothing written
  // yet. Accepted (T15g fix 1 brief F1 (d)): the changes whose Note lands after this peek, including a change made
  // earlier whose writer had not yet published (its Note comes after its change, rb_changed.h).
  if (ops_.peek_changed()) return RefuseChanged(frame, "before Load");
  const uint64_t t_load = ops_.now_us();
  const rex::savestate::LoadResult loaded = ops_.load(frame);
  const uint64_t load_us = ops_.now_us() - t_load;
  switch (loaded) {
    case rex::savestate::LoadResult::kOk: break;
    case rex::savestate::LoadResult::kNotStarted: r = RbLoad::kNotLoadable; break;
    case rex::savestate::LoadResult::kProtectOnRelease: r = RbLoad::kProtectOnRelease; break;
    case rex::savestate::LoadResult::kNotLoadable: r = RbLoad::kNotLoadable; break;
    case rex::savestate::LoadResult::kNoMemory: r = RbLoad::kNoMemory; break;
  }
  if (r != RbLoad::kOk) {
    CountLoad(r);
    return r;
  }
  // Load wrote guest memory: from here a failure leaves it half restored (M2, M10).
  if (!ops_.enabled()) {
    Fatal("after Load");
    return RbLoad::kNotLoadable;
  }
  FiberRefusal why = FiberRefusal::kNone;
  const uint64_t t_fibers = ops_.now_us();
  const bool fibers_ok = ops_.load_fibers(b->fibers, &why);
  const uint64_t fibers_us = ops_.now_us() - t_fibers;
  if (!fibers_ok) {
    Log(2, "[rb] LoadFibers refused after Load (refusal %d)", int(why));
    Fatal("LoadFibers refused");
    return RbLoad::kNotLoadable;
  }
  if (!ops_.enabled()) {
    Fatal("after LoadFibers");
    return RbLoad::kNotLoadable;
  }
  for (size_t i = 0; i < b->records.size(); ++i) {
    ops_.write_guest(b->records[i], b->record_bytes.data() + i * kFiberRecordBytes, kFiberRecordBytes);
    if (!ops_.enabled()) {
      Fatal("during the fiber records");
      return RbLoad::kNotLoadable;
    }
  }
  for (const GuestStackRange& s : b->guest_stacks) {
    if (s.size == 0) continue;
    ops_.write_guest(s.addr, b->guest_stack_bytes.data() + s.offset, s.size);
    if (!ops_.enabled()) {
      Fatal("during the guest stacks");
      return RbLoad::kNotLoadable;
    }
  }
  // T15f (plan R-21, brief F5; fix 2, plan R-34): each saved nv_restore row's set written back, kind 1 and host kind 2
  // alike (after Load, LoadFibers and the records; before the caller's context). A refusal here is fatal: memory is
  // already F's (M10). The written thread is held at its outermost wait (the 1-to-0 leave is gated,
  // savestate_glue.cpp WriteThreadNv); an inner leave is not (Y7: a row at depth >= 2 is written like one at depth 1,
  // and its line shows the depth). SitesDiffer showed it idle now (kind 2) or parked now at its saved site, sp and lr
  // (kind 1). Its line: id, kind (the saved row's), depth (this cut's row of that id).
  uint32_t nv_restored = 0;
  const bool log_each_nv = (ops_.verbose_log == nullptr) || ops_.verbose_log();
  if (!skip_nv_) {
    if (ops_.write_nv_batch != nullptr) {
      std::array<uint32_t, kDriverRows> ids{};
      std::array<const uint8_t*, kDriverRows> ins{};
      std::array<const SavedRow*, kDriverRows> saved_ptrs{};
      std::array<bool, kDriverRows> oks{};
      size_t n_batch = 0;
      for (const SavedRow& s : b->rows) {
        if (!s.nv_restore) continue;
        if (n_batch >= kDriverRows) {
          Log(2, "[rb] write_nv_batch overflow (n_batch >= %zu)", kDriverRows);
          Fatal("write_nv_batch overflow");
          return RbLoad::kNotLoadable;
        }
        ids[n_batch] = s.id;
        ins[n_batch] = s.nv.data();
        saved_ptrs[n_batch] = &s;
        ++n_batch;
      }
      if (n_batch > 0) {
        ops_.write_nv_batch(ids.data(), ins.data(), oks.data(), n_batch);
        if (!ops_.enabled()) {
          Fatal("during the nv sets");
          return RbLoad::kNotLoadable;
        }
        for (size_t i = 0; i < n_batch; ++i) {
          if (!oks[i]) {
            Log(2, "[rb] write_nv refused after Load (id=%u)", ids[i]);
            Fatal("write_nv refused");
            return RbLoad::kNotLoadable;
          }
          ++nv_restored;
          if (log_each_nv) {
            const SavedRow& s = *saved_ptrs[i];
            const rex::savestate::ThreadRow* const now = RowNow(s.id);
            Log(0, "[rb] nv restored id=%u kind=%u depth=%d", s.id, unsigned(s.kind),
                now != nullptr ? int(now->depth) : -1);
          }
        }
        totals_.nv_restored.fetch_add(nv_restored, std::memory_order_relaxed);
      }
    } else {
      for (const SavedRow& s : b->rows) {
        if (!s.nv_restore) continue;
        if (!ops_.write_nv(s.id, s.nv.data())) {
          Log(2, "[rb] write_nv refused after Load (id=%u)", s.id);
          Fatal("write_nv refused");
          return RbLoad::kNotLoadable;
        }
        if (!ops_.enabled()) {
          Fatal("during the nv sets");
          return RbLoad::kNotLoadable;
        }
        ++nv_restored;
        totals_.nv_restored.fetch_add(1, std::memory_order_relaxed);
        if (log_each_nv) {
          const rex::savestate::ThreadRow* const now = RowNow(s.id);  // listed: SitesDiffer refused a gone row
          Log(0, "[rb] nv restored id=%u kind=%u depth=%d", s.id, unsigned(s.kind),
              now != nullptr ? int(now->depth) : -1);
        }
      }
    }
  }
  ops_.write_ctx(cut_ctx_, b->ctx.data(), std::min(b->ctx.size(), cut_ctx_bytes_));
  // The log reopened F (savestate.h:200): the next Boundary is F + 1; the ring keeps the log's frames (<= F).
  open_ = frame;
  // F was loadable, so it carries no reason. A defensive reset (R245 Nit 1): with the real log the open frame cannot
  // carry a reason here (a reason marked on it makes CanLoad refuse every older frame, so no kOk load reaches this line
  // with one); host row (g3c) pins it only by overriding CanLoad (force_can_load).
  open_reason_ = 0;
  while (!ring_.empty() && ring_.back().frame > frame) {
    spare_.push_back(std::move(ring_.back()));
    ring_.pop_back();
  }
  CountLoad(RbLoad::kOk);
  // T15f (plan R-23): the load's timing, once per kOk (steady clock, microseconds; none on a refusal).
  Log(0, "[rb] load %u ok: drain_us=%llu load_us=%llu fibers_us=%llu nv_restored=%u total_us=%llu", frame,
      static_cast<unsigned long long>(drain_us), static_cast<unsigned long long>(load_us),
      static_cast<unsigned long long>(fibers_us), nv_restored,
      static_cast<unsigned long long>(ops_.now_us() - t_entry));
  return RbLoad::kOk;
}

RbLoad Driver::LoadCut(void* ctx, size_t ctx_bytes, uint32_t frame, bool (*after_load)(void* user),
                       void* after_user) {
  if (dead_ || !config_.on) return RbLoad::kNotAtCut;
  if (!started_) {
    CountLoad(RbLoad::kNotLoadable);
    return RbLoad::kNotLoadable;
  }
  in_cut_.store(true, std::memory_order_seq_cst);
  ops_.cut_published();
  if (closing_.load(std::memory_order_seq_cst)) {
    LeaveCut();
    return RbLoad::kNotAtCut;
  }
  if (!ops_.cut_begin()) {
    totals_.cuts_refused.fetch_add(1, std::memory_order_relaxed);
    ++fight_.cuts_refused;
    LeaveCut();
    return RbLoad::kNotAtCut;
  }
  cut_thread_ = ops_.caller_id();
  row_count_ = kDriverRows;
  ParkStats stats{};
  Park park = ops_.park_others(rows_, &row_count_, &stats);
  if (park == Park::kTimeout) {
    row_count_ = kDriverRows;
    ParkStats retry_stats{};
    park = ops_.park_others(rows_, &row_count_, &retry_stats);
  }
  if (row_count_ > kDriverRows) row_count_ = kDriverRows;
  if (park != Park::kParked) {
    EndCut();
    CountLoad(RbLoad::kNotLoadable);
    return RbLoad::kNotLoadable;
  }
  at_cut_ = true;
  cut_filled_ = true;
  cut_ctx_ = ctx;
  cut_ctx_bytes_ = ctx_bytes;
  const RbLoad r = LoadFrame(frame);
  if (dead_) return r;
  if (r == RbLoad::kOk && after_load != nullptr) {
    if (!after_load(after_user)) {
      Fatal("post-load restore");
      return RbLoad::kNotLoadable;
    }
  }
  EndCut();
  return r;
}

void Driver::Cut(void* ctx, size_t ctx_bytes, bool fight, int64_t np_frame) {
  if (dead_ || !config_.on) return;
  totals_.cuts.fetch_add(1, std::memory_order_relaxed);
  // Publish "in the cut", then the safe point before CutBegin (Close sets closing, then reads in_cut: either Close sees
  // this cut, or this cut sees the flag; both seq_cst).
  in_cut_.store(true, std::memory_order_seq_cst);
  ops_.cut_published();  // F2 seam (ledger R220): a no-op in the glue; the host test closes from here
  if (closing_.load(std::memory_order_seq_cst)) {
    totals_.cuts_after_close.fetch_add(1, std::memory_order_relaxed);
    LeaveCut();
    return;
  }
  if (!started_ && !fight) {
    LeaveCut();  // outside fights with the log stopped nothing parks
    return;
  }
  // F1 (a) (ledger R220): a deferred Stop is retried at every kStopRetryEvery-th non-fight cut only; the cuts between
  // make no call (no 50 ms park wait on every frame of a round transition). Cost: the Stop can come up to 30 frames late.
  if (!fight && stop_pending_) {
    if (++stop_skip_ < kStopRetryEvery) {
      totals_.stop_retry_skipped.fetch_add(1, std::memory_order_relaxed);
      LeaveCut();
      return;
    }
    stop_skip_ = 0;
  }
  if (fight && !started_) StartFight();  // (2)
  // (3)
  if (!ops_.cut_begin()) {
    totals_.cuts_refused.fetch_add(1, std::memory_order_relaxed);
    ++fight_.cuts_refused;
    LeaveCut();  // no CutEnd after a refused CutBegin (R193)
    return;
  }
  cut_thread_ = ops_.caller_id();
  row_count_ = kDriverRows;
  ParkStats stats{};
  const Park park = ops_.park_others(rows_, &row_count_, &stats);
  if (row_count_ > kDriverRows) row_count_ = kDriverRows;
  if (!fight) {  // (4) started, not a fight
    if (park != Park::kParked) {
      totals_.stop_deferred.fetch_add(1, std::memory_order_relaxed);
      ++fight_.stop_deferred;
      if (!stop_pending_) stop_skip_ = 0;
      stop_pending_ = true;  // F1: retried at the 30th cut from here, or settled by the next fight cut
      EndCut();
      return;
    }
    StopFight();
    EndCut();
    return;
  }
  // F1 (b) (ledger R220): the fight is back while the Stop is deferred (a new round: no load may cross it). Parked: Stop
  // then Start here (history dropped, n = 1). Not parked: the frame goes on as usual, and the frame that was open across
  // the round change is marked kRoundCrossed after the Boundary that seals it (CanLoad then refuses every older frame).
  bool crossed = false;
  if (stop_pending_) {
    if (park == Park::kParked) {
      StopFight();  // clears stop_pending_
      StartFight();
    } else {
      crossed = true;
      stop_pending_ = false;
      stop_skip_ = 0;
    }
  }
  // (5) the host block of frame n, then Boundary(n).
  HostBlock block;
  if (ring_.size() >= config_.window && !ring_.empty()) {  // the oldest falls out with the log at Boundary(n)
    block = std::move(ring_.front());
    ring_.erase(ring_.begin());
  } else if (!spare_.empty()) {
    block = std::move(spare_.back());
    spare_.pop_back();
  }
  uint64_t nv_us = 0;
  const uint64_t t_block = ops_.now_us();
  const uint32_t reason = BuildBlock(&block, ctx, ctx_bytes, park, np_frame, &nv_us);
  const uint64_t block_us = ops_.now_us() - t_block;
  const uint32_t n = block.frame;
  const uint32_t sealed = open_;
  // T15g fix 1 F1 (c): the take BEFORE Boundary(n) (after ParkOthers and the host block): a change that landed before
  // here was made while `sealed` was open (or earlier, between the previous cut's take and Boundary(sealed), charged
  // to it: one frame too cautious, accepted); a change landing
  // after Boundary(n) belongs to frame n and stays in the flag for the next cut (a take after Boundary would charge it
  // to n - 1 and leave n loadable across it).
  const bool changed = ops_.take_changed();
  const uint64_t t0 = ops_.now_us();
  ops_.boundary(n);
  const uint64_t boundary_us = ops_.now_us() - t0;
  open_ = n;
  ++run_boundaries_;
  ++fight_.boundaries;
  totals_.boundaries.fetch_add(1, std::memory_order_relaxed);
  ops_.frame_sealed();
  if (reason != 0) {
    ops_.mark_not_loadable(n, reason);
    totals_.not_loadable[reason].fetch_add(1, std::memory_order_relaxed);
    ++fight_.not_loadable[reason];
  }
  if (crossed) {
    // `sealed` (the frame open across the round change) is kept here: Boundary(n) with n = open + 1 keeps
    // min(kept, window - 1) older frames (savestate_log.cpp Boundary), at least `sealed` for a window of 2 or more.
    if (sealed != 0) {
      ops_.mark_not_loadable(sealed, kRoundCrossed);
      totals_.not_loadable[kRoundCrossed].fetch_add(1, std::memory_order_relaxed);
      ++fight_.not_loadable[kRoundCrossed];
    }
    totals_.round_crossed.fetch_add(1, std::memory_order_relaxed);
    Log(1, "[rb] round crossed with the Stop deferred: frame %u marked not loadable (%u), frame %u's cut not parked", sealed,
        kRoundCrossed, n);
  }
  // F1 (c): the sealed frame (kept by Boundary(n) as above) marked kListChanged, after the round-crossed mark: the log
  // keeps the first reason, so a crossing keeps 5. list_changed counts every such take; not_loadable[6] only a frame
  // that had no reason before (its own cut's, or the crossing's).
  if (changed && sealed != 0) {
    ops_.mark_not_loadable(sealed, kListChanged);
    totals_.list_changed.fetch_add(1, std::memory_order_relaxed);
    ++fight_.list_changed;
    if (!crossed && open_reason_ == 0) {
      totals_.not_loadable[kListChanged].fetch_add(1, std::memory_order_relaxed);
      ++fight_.not_loadable[kListChanged];
    }
  }
  open_reason_ = reason;
  FrameLine line;
  line.n = n;
  line.np_frame = np_frame;
  line.sealed = sealed;
  line.reason = reason;
  line.park_us = stats.waited_us;
  line.boundary_us = boundary_us;
  line.nv_us = nv_us;  // T15f fix 2 (Y5)
  line.block_us = block_us;
  line.ctx_bytes = block.ctx.size();
  line.stack_bytes = block.StackBytes();
  line.record_bytes = block.record_bytes.size();
  line.nv_bytes = block.NvBytes();  // T15f
  line.park = int(park);
  ring_.push_back(std::move(block));
  // Counters (P7).
  if (park == Park::kParked) ++fight_.park_parked;
  if (park == Park::kTimeout) ++fight_.park_timeout;
  if (park == Park::kUnlisted) ++fight_.park_unlisted;
  fight_.park_us_sum += stats.waited_us;
  fight_.park_us_max = std::max(fight_.park_us_max, stats.waited_us);
  if (stats.waited_us > 0) ++fight_.park_waited;
  fight_.boundary_us_sum += boundary_us;
  fight_.boundary_us_max = std::max(fight_.boundary_us_max, boundary_us);
  const uint64_t bytes = line.ctx_bytes + line.stack_bytes + line.record_bytes + line.nv_bytes;
  fight_.bytes_max = std::max(fight_.bytes_max, bytes);
  Max(totals_.park_us_max, stats.waited_us);
  Max(totals_.boundary_us_max, boundary_us);
  Max(totals_.nv_us_max, nv_us);  // T15f fix 2 (Y5)
  Max(totals_.bytes_max, bytes);
  if (sealed != 0) {
    ops_.frame_log(sealed, &line.log);
    fight_.sealed_pages_sum += line.log.pages;
    fight_.sealed_pages_max = std::max(fight_.sealed_pages_max, line.log.pages);
    fight_.det_count += line.log.det_count;
    for (uint32_t s = 0; s < kDetectorSites; ++s) fight_.det_site[s] += line.log.det_site[s];
    fight_.kind3_miss += line.log.kind3_miss;
    // T15f (R-22): the fight's first kDetKeysKept distinct detector page keys, in order of arrival.
    for (uint32_t i = 0; i < line.log.det_kept && i < rex::savestate::kDetectorKept; ++i) {
      if (fight_.det_key_count >= FightTotals::kDetKeysKept) break;
      const uint32_t key = line.log.det_keys[i];
      const uint32_t* const first = fight_.det_keys;
      const uint32_t* const end = first + fight_.det_key_count;
      if (std::find(first, end, key) == end) fight_.det_keys[fight_.det_key_count++] = key;
    }
    totals_.sealed_pages_sum.fetch_add(line.log.pages, std::memory_order_relaxed);
    Max(totals_.sealed_pages_max, line.log.pages);
    totals_.overflow_sum.fetch_add(line.log.overflow, std::memory_order_relaxed);
    totals_.det_count.fetch_add(line.log.det_count, std::memory_order_relaxed);
    totals_.kind3_miss.fetch_add(line.log.kind3_miss, std::memory_order_relaxed);
  }
  // LoadFrame may run from here to CutEnd.
  at_cut_ = true;
  cut_filled_ = reason == 0;  // T16c (R289 BLK-1): BuildBlock sets filled only where it returns 0
  cut_ctx_ = ctx;
  cut_ctx_bytes_ = ctx_bytes;
  ops_.frame_line(line);
  if (dead_) return;
  // T16c (rulings Z1; ledger R288): the judge, at every fight cut that reaches here, filled or not.
  if (judge_ != nullptr) {
    judge_->AtCut(n, fight_.boundaries, *this);
    if (dead_) return;
  }
  // (P8) the load smoke: due at the 300th, 600th and 900th Boundary of the run; made at the first frame from then on
  // that keeps 3 frames since its Start (or its last load).
  if (config_.load_smoke) {
    if (smoke_made_ + smoke_due_ < kSmokeLoads && run_boundaries_ % kSmokeEvery == 0) ++smoke_due_;
    if (smoke_due_ > 0 && ring_.size() >= 3 && !closing_.load(std::memory_order_seq_cst)) {
      --smoke_due_;
      ++smoke_made_;
      const uint32_t target = n - 2;
      const RbLoad r = LoadFrame(target);
      if (dead_) return;
      Log(0, "[rb] smoke load %u -> %s", target, RbLoadName(r));
    }
  }
  EndCut();
}

// T16c (rulings Z3, RZ-5; ledger R288, R289 BLK-1): a retire inside a filled cut (rb_driver.h). cut_filled_, never
// BlockOf(open_): after a kOk load inside the hook open_ is F and block n is in spare_. The ring frames counted are
// the ones dropped here (after a kOk load, the frames <= F; the load already moved F + 1 .. n to spare).
bool Driver::RetireForTest() {
  if (dead_ || !at_cut_ || !started_ || !cut_filled_ || closing_.load(std::memory_order_seq_cst)) return false;
  if (ops_.caller_id() != cut_thread_) return false;
  const uint64_t dropped = ring_.size();
  ops_.stop();
  ops_.start(config_.window);
  open_ = 0;
  open_reason_ = 0;
  for (HostBlock& b : ring_) spare_.push_back(std::move(b));
  ring_.clear();
  totals_.retired_by_test.fetch_add(dropped, std::memory_order_relaxed);
  return true;
}

// T16c (Z7): the reasons of frames from .. to (inclusive) by the log's own counts, plus the window-changed flag.
uint32_t Driver::WindowReasons(uint32_t from, uint32_t to) const {
  if (from > to || dead_ || !at_cut_ || ops_.caller_id() != cut_thread_) return 0;
  uint32_t mask = 0;
  for (uint32_t f = from;; ++f) {
    FrameLog log;
    ops_.frame_log(f, &log);
    if (log.not_loadable >= 1 && log.not_loadable < kReasonCount) mask |= 1u << log.not_loadable;
    if (log.overflow != 0) mask |= 1u;
    if (f == to) break;  // inclusive, and no wrap at to = UINT32_MAX
  }
  if (ops_.peek_changed()) mask |= 1u << 7;
  return mask;
}

const uint8_t* Driver::CutCtx() const { return at_cut_ ? static_cast<const uint8_t*>(cut_ctx_) : nullptr; }
size_t Driver::CutCtxBytes() const { return at_cut_ && cut_ctx_ != nullptr ? cut_ctx_bytes_ : 0; }

// T16c (Z8, Z14; m13: bool): the judge's put-back of the caller's context, through write_ctx as LoadFrame's. T18-0
// (ledger R397 J-F1): no closing test, as the judge's step 13 must finish once begun (a close mid put-back otherwise
// left the pages back and the context at F).
bool Driver::PutBackCtx(const uint8_t* bytes, size_t n) {
  if (dead_ || !at_cut_ || cut_ctx_ == nullptr || bytes == nullptr || n != cut_ctx_bytes_) return false;
  if (ops_.caller_id() != cut_thread_) return false;
  ops_.write_ctx(cut_ctx_, bytes, n);
  return true;
}

bool Driver::PeekChanged() const { return ops_.peek_changed(); }

void Driver::Close() {
  if (close_once_.exchange(true, std::memory_order_seq_cst)) return;
  // (1) the closing flag; (2) the wait for the cut, by the clock.
  closing_.store(true, std::memory_order_seq_cst);
  const uint64_t t0 = ops_.now_us();
  while (in_cut_.load(std::memory_order_seq_cst)) {
    if (ops_.now_us() - t0 >= kCloseWaitUs) {
      Log(2, "[rb] close: driver still in its cut after %llu us", static_cast<unsigned long long>(ops_.now_us() - t0));
      break;
    }
    ops_.sleep_1ms();
  }
  // (3) the totals, from RunTotals only (no SDK stats call from here on).
  const RunTotals& t = totals_;
  auto v = [](const std::atomic<uint64_t>& a) { return static_cast<unsigned long long>(a.load(std::memory_order_relaxed)); };
  Log(0,
      "[rb] totals: cuts=%llu fights=%llu boundaries=%llu stops=%llu cuts_refused=%llu stop_deferred=%llu "
      "after_close=%llu not_loadable 1=%llu 2=%llu 3=%llu 4=%llu 5=%llu 6=%llu park_us_max=%llu boundary_us_max=%llu nv_us_max=%llu bytes_max=%llu "
      "sealed_pages sum=%llu max=%llu overflow=%llu detector=%llu kind3_miss=%llu loads ok=%llu not_loadable=%llu "
      "sites_differ=%llu gpu_busy=%llu fiber_running=%llu no_memory=%llu not_at_cut=%llu protect=%llu gpu_none=%llu records_skipped=%llu "
      "stop_retry_skipped=%llu round_crossed=%llu records_uncommitted=%llu list_changed=%llu load_refused_changed=%llu "
      "csr_changed=%llu nv_restored=%llu copy_nv_failed=%llu retired_by_test=%llu",
      v(t.cuts), v(t.fights), v(t.boundaries), v(t.stops), v(t.cuts_refused), v(t.stop_deferred), v(t.cuts_after_close),
      v(t.not_loadable[1]), v(t.not_loadable[2]), v(t.not_loadable[3]), v(t.not_loadable[4]), v(t.not_loadable[5]),
      v(t.not_loadable[6]),
      v(t.park_us_max), v(t.boundary_us_max), v(t.nv_us_max), v(t.bytes_max), v(t.sealed_pages_sum), v(t.sealed_pages_max), v(t.overflow_sum),
      v(t.det_count), v(t.kind3_miss), v(t.loads[0]), v(t.loads[1]), v(t.loads[2]), v(t.loads[3]), v(t.loads[4]),
      v(t.loads[5]), v(t.loads[6]), v(t.loads[7]), v(t.gpu_none), v(t.records_skipped), v(t.stop_retry_skipped),
      v(t.round_crossed), v(t.records_uncommitted), v(t.list_changed), v(t.load_refused_changed), v(t.csr_changed),
      v(t.nv_restored), v(t.copy_nv_failed), v(t.retired_by_test));
  // (4) the game heap's routing off, (5) Disable.
  ops_.heap_routing_off();
  ops_.disable();
}

}  // namespace doa4::rb
