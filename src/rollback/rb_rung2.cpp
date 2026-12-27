// The rollback exe's rung 2 hook, pure part: see rb_rung2.h (plan T18, Amendment G4; ledger R404, R408; brief
// t18c-brief.md section 1 (a)).
#include "rollback/rb_rung2.h"

#include <algorithm>
#include <charconv>
#include <cstdio>
#include <string_view>

namespace doa4::rb::rung2 {

namespace {

// Decimal digits only (no sign, space or other character); saturates above 2^32 so no value wraps.
bool ParseF(const char* text, uint64_t* out) {
  if (text == nullptr || *text == 0) return false;
  uint64_t v = 0;
  for (const char* p = text; *p != 0; ++p) {
    if (*p < '0' || *p > '9') return false;
    v = std::min<uint64_t>(v * 10 + uint64_t(*p - '0'), 0x100000000ull);
  }
  *out = v;
  return true;
}

}  // namespace

Rung2Config ParseRung2(const char* at, const char* control, const char* pad) {
  Rung2Config c;
  if (at == nullptr) return c;
  c.on = true;
  uint64_t f = 0;
  if (!ParseF(at, &f)) {
    c.refused = "F not an integer";
  } else if (f > kMaxF) {
    c.refused = "F too large";
  } else {
    c.F = uint32_t(f);
  }
  if (control != nullptr) {
    if (std::string_view(control) == "k") {
      c.control_k = true;
    } else if (c.refused.empty()) {
      c.refused = "control not k";
    }
  }
  if (pad != nullptr) {
    const rewind::PadParse p = rewind::ParsePadSwitch(pad);
    if (p.ok) {
      c.has_pad = true;
      c.pad = p.pad;
    } else if (c.refused.empty()) {
      c.refused = "pad: " + p.why;
    }
  }
  return c;
}

Step Schedule::OnCut(int64_t np) {
  if (np < 0 || refused_ || done_ || lost_) return Step::kNone;
  const int64_t f = int64_t(f_);
  if (kept_) {  // the re-run pass: the next expected np only
    if (np != next_) {
      lost_ = true;
      return Step::kLost;
    }
    ++rerun_seen_;
    if (next_ == f + 8) done_ = true;
    ++next_;
    return Step::kRerun;
  }
  if (load_issued_) return Step::kNone;  // the one-shot: waiting for Loaded() or Refused()
  if (!snap_) {
    if (np != f) return Step::kNone;
    snap_ = true;
    return Step::kSnapshot;
  }
  if (np > f && np < f + 8) return Step::kFirst;
  if (np == f + 8) {
    load_issued_ = true;
    return Step::kLoad;
  }
  return Step::kNone;
}

void Schedule::Loaded() {
  if (!load_issued_ || kept_ || refused_) return;
  kept_ = true;
  next_ = int64_t(f_) + 1;
}

void Schedule::Refused(const std::string& reason) {
  if (refused_) return;
  refused_ = true;
  reason_ = reason;
}

std::string Schedule::ReasonAtFinish() const {
  if (refused_) return reason_;
  if (!snap_) return "F not seen";
  if (!load_issued_) return "F+8 not seen";
  return std::string();
}

SweepConfig ParseSweep(const char* every, const char* masks) {
  SweepConfig c;
  if (every == nullptr) {
    if (masks != nullptr) c.refused = "masks without every";
    return c;
  }
  uint64_t n = 0;
  if (!ParseF(every, &n) || n < 1 || n > 100000) {
    c.refused = "every not 1..100000";
    return c;
  }
  if (masks != nullptr) {
    std::string_view rest(masks);
    for (;;) {
      const size_t comma = rest.find(',');
      std::string_view item = rest.substr(0, comma);
      const bool hex = item.size() > 2 && item[0] == '0' && (item[1] == 'x' || item[1] == 'X');
      if (hex) item.remove_prefix(2);
      uint32_t v = 0;
      const char* const end = item.data() + item.size();
      const auto r = std::from_chars(item.data(), end, v, hex ? 16 : 10);
      if (item.empty() || r.ec != std::errc() || r.ptr != end) {
        c.refused = "masks not a list";
        c.masks.clear();
        return c;
      }
      c.masks.push_back(v);
      if (comma == std::string_view::npos) break;
      rest.remove_prefix(comma + 1);
    }
  }
  c.every = uint32_t(n);
  return c;
}

bool SweepNext(const Schedule& s, int64_t np, uint32_t every, uint32_t* next_f) {
  if (every == 0 || np < 0 || s.Lost()) return false;
  const int64_t f = int64_t(s.F());
  int64_t next = -1;
  if (s.Done()) {
    next = std::max(f + 8 + int64_t(every), np);
  } else if (s.IsRefused()) {
    next = np + int64_t(every);
  } else if (s.LoadIssued()) {
    return false;
  } else if (s.Snapped()) {
    if (np > f + 8) next = np + int64_t(every);
  } else if (np > f) {
    next = np;
  }
  if (next < 0 || next > int64_t(kMaxF)) return false;
  *next_f = uint32_t(next);
  return true;
}

bool DeviceInRange(uint32_t device) {
  return device >= 0x40000000u && uint64_t(device) + kDeclOffset + 4 <= 0x40100000ull;
}

const char* PreLoadRefusal(const PreLoad& in) {
  if (in.replay_frames == 0) return "not a replay";
  if (uint64_t(in.F) + 8 >= in.replay_frames) return "F+8 beyond the recording";
  if (!in.audio_ok) return "audio state not readable";
  if (in.done != in.budget) return "audio callback pending";
  if (in.extra_vblanks != 0) return "extra vblanks pending";
  if (in.limiter_pending != 0) return "limiter pending";
  if (!DeviceInRange(in.device)) return "device out of range";
  if (!in.clocks.empty()) return in.clocks.c_str();
  return nullptr;
}

LoadOutcome RunLoad(const LoadOps& ops, uint32_t n_F, const LoadPlan& plan) {
  LoadOutcome out;
  const int r = ops.load_frame(ops.ctx, n_F);
  if (r != 0) {
    out.kind = LoadKind::kRefused;
    out.code = r;
    return out;
  }
  // From here memory is F's: a failing step is fatal (G4-R5, the M10 rule), and nothing is called after it.
  auto fatal = [&](const std::string& step) {
    const std::string line = "[rb] rung2 restore failed after load (" + step + "): exit 71";
    ops.log(ops.ctx, 2, line.c_str());
    ops.terminate(ops.ctx, kRestoreExit);
    out.kind = LoadKind::kFatal;
    out.step = step;
    return out;
  };
  if (!ops.rewind(ops.ctx)) return fatal("rewind");
  if (const char* why = ops.restore_clocks(ops.ctx); why != nullptr) return fatal(std::string("clocks ") + why);
  if (plan.control_k) {
    ops.log(ops.ctx, 0, "[rb] rung2 control k: counters not restored");
  } else if (!ops.set_counters(ops.ctx)) {
    return fatal("counters");
  }
  ops.arm_hold(ops.ctx);  // ledger R430 (2): in place of the audio units' and the SDK lockstep values' restore
  if (!ops.write_decl(ops.ctx)) return fatal("decl");
  if (!ops.write_d3d(ops.ctx)) return fatal("d3d");  // ledger A13
  if (plan.has_pad) ops.arm_pad(ops.ctx);
  ops.log(ops.ctx, 0, "[rb] rung2 restore ok");
  out.kind = LoadKind::kKept;
  return out;
}

Report Compare(const StateSet& ref, const StateSet& now, size_t shown) {
  Report r;
  if (ref.keys != now.keys) {
    r.list_changed = true;
    return r;
  }
  for (size_t i = 0; i < ref.keys.size(); ++i) {
    const uint64_t a = i < ref.page_hash.size() ? ref.page_hash[i] : 0;
    const uint64_t b = i < now.page_hash.size() ? now.page_hash[i] : 0;
    if (a != b) r.keys.push_back(ref.keys[i]);
  }
  r.pages_differ = uint32_t(r.keys.size());
  r.shown.assign(r.keys.begin(), r.keys.begin() + std::min(shown, r.keys.size()));
  const size_t flows = std::min(ref.flow_hash.size(), now.flow_hash.size());
  for (size_t i = 0; i < flows; ++i) r.stacks_differ += ref.flow_hash[i] != now.flow_hash[i] ? 1 : 0;
  r.stacks_differ += uint32_t(std::max(ref.flow_hash.size(), now.flow_hash.size()) - flows);
  r.block_differ = ref.ctx_hash != now.ctx_hash ? 1 : 0;
  const size_t nv = std::min(ref.nv.size(), now.nv.size());
  for (size_t i = 0; i < nv; ++i) r.block_differ += ref.nv[i] != now.nv[i] ? 1 : 0;
  r.block_differ += uint32_t(std::max(ref.nv.size(), now.nv.size()) - nv);
  const size_t recs = std::min(ref.record_hash.size(), now.record_hash.size());
  for (size_t i = 0; i < recs; ++i) r.block_differ += ref.record_hash[i] != now.record_hash[i] ? 1 : 0;
  r.block_differ += uint32_t(std::max(ref.record_hash.size(), now.record_hash.size()) - recs);
  r.block_differ += ref.host_hash != now.host_hash ? 1 : 0;
  return r;
}

std::pair<uint32_t, uint32_t> KeysOfSpan(uint32_t lo, uint64_t hi) {
  return {lo >> 12, uint32_t((hi + 0xFFFu) >> 12)};
}

namespace {
bool In(uint32_t key, const KeyRanges& ranges) {
  for (const auto& r : ranges) {
    if (key >= r.first && key < r.second) return true;
  }
  return false;
}
}  // namespace

const char* PartOf(uint32_t key, const PartTables& t) {
  if (key >= t.physical_first_key || In(key, t.physical)) return "phys";
  if (In(key, t.heap)) return "heap";
  if (In(key, t.regions)) return "region";
  if (In(key, t.fibers)) return "fiber";
  return "other";
}

std::string OnLine(const Rung2Config& c) {
  char pad[48] = "none";
  if (c.has_pad) std::snprintf(pad, sizeof pad, "%u:%u:0x%X", c.pad.j, c.pad.user, unsigned(c.pad.mask));
  char line[160];
  std::snprintf(line, sizeof line, "[rb] rung2 on: at np=%u pad=%s control=%s", c.F, pad, c.control_k ? "k" : "none");
  return line;
}

std::string ReportLine(int64_t np, const Report& r, const PartTables& t, bool capture_failed, bool first_missing) {
  char head[160];
  std::snprintf(head, sizeof head, "[rb] rung2 report np=%lld pages_differ=%u stacks_differ=%u block_differ=%u keys=",
                static_cast<long long>(np), r.pages_differ, r.stacks_differ, r.block_differ);
  std::string s = head;
  if (r.shown.empty()) s += "-";
  char k[32];
  for (size_t i = 0; i < r.shown.size(); ++i) {
    std::snprintf(k, sizeof k, "%s0x%05X:%s", i > 0 ? "," : "", r.shown[i], PartOf(r.shown[i], t));
    s += k;
  }
  if (capture_failed) s += " capture=failed";
  if (first_missing) s += " first=missing";
  return s;
}

std::string ListChangedLine(int64_t np, size_t ref_keys, size_t now_keys) {
  char line[128];
  std::snprintf(line, sizeof line, "[rb] rung2 list changed np=%lld ref_keys=%zu now_keys=%zu",
                static_cast<long long>(np), ref_keys, now_keys);
  return line;
}

std::string TotalsLine(const Schedule& s, uint32_t pages_differ_max) {
  const std::string why = s.ReasonAtFinish();
  char tail[96];
  std::snprintf(tail, sizeof tail, " rerun_boundaries=%u report_pages_differ_max=%u", s.RerunSeen(), pages_differ_max);
  return std::string("[rb] rung2 totals: loaded=") + (s.Kept() ? "1" : "0") + " refused=" +
         (why.empty() ? std::string("none") : why) + tail;
}

}  // namespace doa4::rb::rung2
