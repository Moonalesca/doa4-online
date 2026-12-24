// The rollback exe's rung 2 rewind, pure part (rb_rewind.h; plan T18, ledger R404).
#include "rb_rewind.h"

#include <algorithm>

namespace doa4::rb::rewind {

RewindResult RewindForLoad(uint32_t F, const std::vector<FrameInput>& frames, uint32_t* frame, FrameInput* staged) {
  if (F >= frames.size()) return {RewindStatus::kNoFrame, 0};
  *frame = F + 1;  // frames begun so far: the frame being staged is F (np_session.cpp State::frame)
  *staged = frames[F];
  return {RewindStatus::kOk, F};
}

namespace {

// A field of decimal digits (or, when hex_ok, 0x then hex digits), saturated above 0xFFFFFFFF to 0x100000000 so a
// value past 32 bits is out of every range instead of wrapping into one. False on an empty field or a stray character.
bool ParseField(std::string_view s, bool hex_ok, uint64_t* out) {
  uint64_t base = 10;
  if (hex_ok && s.size() >= 2 && s[0] == '0' && s[1] == 'x') {
    base = 16;
    s.remove_prefix(2);
  }
  if (s.empty()) return false;
  uint64_t v = 0;
  for (char ch : s) {
    uint64_t d;
    if (ch >= '0' && ch <= '9') {
      d = uint64_t(ch - '0');
    } else if (base == 16 && ch >= 'a' && ch <= 'f') {
      d = uint64_t(ch - 'a' + 10);
    } else if (base == 16 && ch >= 'A' && ch <= 'F') {
      d = uint64_t(ch - 'A' + 10);
    } else {
      return false;
    }
    v = std::min<uint64_t>(v * base + d, 0x100000000ull);
  }
  *out = v;
  return true;
}

}  // namespace

PadParse ParsePadSwitch(std::string_view text) {
  PadParse r;
  std::string_view field[3];
  int n = 0;
  size_t start = 0;
  for (;;) {
    const size_t colon = text.find(':', start);
    if (n == 3) return PadParse{false, {}, "malformed"};
    field[n++] = text.substr(start, colon == std::string_view::npos ? std::string_view::npos : colon - start);
    if (colon == std::string_view::npos) break;
    start = colon + 1;
  }
  uint64_t j = 0, user = 0, mask = 0;
  if (n != 3 || !ParseField(field[0], false, &j) || !ParseField(field[1], false, &user) ||
      !ParseField(field[2], true, &mask)) {
    return PadParse{false, {}, "malformed"};
  }
  if (j < 1 || j > 7) return PadParse{false, {}, "j out of range"};
  if (user > 3) return PadParse{false, {}, "user out of range"};
  if (mask != np::kA && mask != np::kB && mask != np::kX && mask != np::kY) {
    return PadParse{false, {}, "mask not one face button"};
  }
  r.ok = true;
  r.pad = PadSwitch{uint32_t(j), uint32_t(user), uint16_t(mask)};
  return r;
}

void RerunPad::Arm(uint32_t F, const PadSwitch& pad) {
  std::lock_guard lock(mu_);
  armed_ = true;
  f_ = F;
  pad_ = pad;
}

void RerunPad::Disarm() {
  std::lock_guard lock(mu_);
  armed_ = false;
}

bool RerunPad::Armed() const {
  std::lock_guard lock(mu_);
  return armed_;
}

bool RerunPad::Apply(uint32_t staged_frame, FrameInput* in, uint16_t* old_buttons, uint16_t* new_buttons,
                     uint32_t* user) {
  std::lock_guard lock(mu_);
  if (!armed_) return false;
  if (uint64_t(staged_frame) >= uint64_t(f_) + 8) {  // the re-run's window F..F+7 is over
    armed_ = false;
    return false;
  }
  if (uint64_t(staged_frame) != uint64_t(f_) + pad_.j) return false;
  uint16_t& b = in->pad[pad_.user].buttons;
  *old_buttons = b;
  b ^= pad_.mask;
  *new_buttons = b;
  if (user != nullptr) *user = pad_.user;
  return true;
}

RerunPad& ThePad() {
  static RerunPad* const pad = new RerunPad;  // never destroyed: a thread may still call it during process exit
  return *pad;
}

void RerunHold::Arm(uint32_t F, uint32_t until_frame) {
  std::lock_guard lock(mu_);
  if (until_frame <= F) {
    armed_ = false;
    f_ = F;
    until_ = until_frame;
    counts_ = HoldCounts{};
    return;
  }
  const bool was_armed = armed_;
  armed_ = true;
  f_ = F;
  until_ = was_armed ? std::max(until_, until_frame) : until_frame;
  if (!was_armed) {
    counts_ = HoldCounts{};
  }
}

void RerunHold::Arm(uint32_t F) {
  Arm(F, uint32_t(std::min<uint64_t>(uint64_t(F) + 8, 0xFFFFFFFFull)));
}

void RerunHold::Disarm() {
  std::lock_guard lock(mu_);
  armed_ = false;
}

bool RerunHold::Armed() const {
  std::lock_guard lock(mu_);
  return armed_;
}

uint32_t RerunHold::Until() const {
  std::lock_guard lock(mu_);
  return until_;
}

HoldStep RerunHold::Boundary(uint32_t frame) {
  std::lock_guard lock(mu_);
  if (!armed_ || frame <= f_) return HoldStep{};  // the first pass; or the re-run has not reached F + 1
  if (frame > until_) return HoldStep{false, true};  // the re-run left its window
  ++counts_.boundaries;
  return HoldStep{true, frame == until_};
}

void RerunHold::NoteCri() {
  std::lock_guard lock(mu_);
  if (armed_) ++counts_.cri;
}

void RerunHold::NoteAudio() {
  std::lock_guard lock(mu_);
  if (armed_) ++counts_.audio;
}

void RerunHold::NoteLimiter() {
  std::lock_guard lock(mu_);
  if (armed_) ++counts_.limiter;
}

HoldCounts RerunHold::Finish() {
  std::lock_guard lock(mu_);
  armed_ = false;
  return counts_;
}

RerunHold& TheHold() {
  static RerunHold* const hold = new RerunHold;  // never destroyed (ThePad's form)
  return *hold;
}

const char* ClockStatusName(ClockStatus s) {
  switch (s) {
    case ClockStatus::kOk:
      return "ok";
    case ClockStatus::kUnparkedClock:
      return "unparked clock";
    case ClockStatus::kClockAfterSnapshot:
      return "clock after snapshot";
    case ClockStatus::kClockGone:
      return "clock gone";
  }
  return "?";
}

void ClockRegistry::Register(ThreadClock* c, uint32_t thread_id, uint8_t kind, const char* kind_name) {
  std::lock_guard lock(mu_);
  for (Row& row : rows_) {
    if (row.clock == c && row.thread_id == thread_id) {  // the same key again: one row, the newest kind
      row.kind = kind;
      row.kind_name = kind_name;
      return;
    }
  }
  rows_.push_back(Row{c, thread_id, kind, kind_name});
}

void ClockRegistry::Unregister(ThreadClock* c, uint32_t thread_id) {
  std::lock_guard lock(mu_);
  for (size_t i = 0; i < rows_.size(); ++i) {
    if (rows_[i].clock == c && rows_[i].thread_id == thread_id) {
      rows_.erase(rows_.begin() + std::ptrdiff_t(i));
      return;
    }
  }
}

ClockSnapshot ClockRegistry::Snapshot() const {
  ClockSnapshot snap;
  std::lock_guard lock(mu_);
  snap.copied.reserve(rows_.size());
  snap.registered.reserve(rows_.size());
  for (const Row& row : rows_) {
    if (row.kind == 0) {
      snap.result = ClockResult{ClockStatus::kUnparkedClock, row.thread_id, row.kind,
                                row.kind_name ? row.kind_name : ""};
      snap.copied.clear();
      return snap;
    }
    snap.registered.push_back(ClockKey{row.clock, row.thread_id});
    ++snap.n;
    if (row.kind == 1 || row.kind == 2) {
      (row.kind == 1 ? snap.k1 : snap.k2)++;
      snap.copied.push_back(ClockCopy{row.clock, row.thread_id, row.kind, *row.clock, row.kind_name});
    } else {
      ++snap.k3;  // kind 3 (and any kind above): runs free at the cut; counted, never copied (G4-F B1)
    }
  }
  return snap;
}

ClockResult ClockRegistry::CheckLocked(const ClockSnapshot& snap) const {
  if (snap.result.status != ClockStatus::kOk) return snap.result;
  for (const Row& row : rows_) {
    const ClockKey key{row.clock, row.thread_id};
    if (std::find(snap.registered.begin(), snap.registered.end(), key) == snap.registered.end()) {
      return ClockResult{ClockStatus::kClockAfterSnapshot, row.thread_id, row.kind, row.kind_name ? row.kind_name : ""};
    }
  }
  for (const ClockCopy& copy : snap.copied) {
    const bool there = std::any_of(rows_.begin(), rows_.end(), [&](const Row& row) {
      return row.clock == copy.clock && row.thread_id == copy.thread_id;
    });
    if (!there) {
      return ClockResult{ClockStatus::kClockGone, copy.thread_id, copy.kind, copy.kind_name ? copy.kind_name : ""};
    }
  }
  return ClockResult{};
}

ClockResult ClockRegistry::Check(const ClockSnapshot& snap) const {
  std::lock_guard lock(mu_);
  return CheckLocked(snap);
}

ClockResult ClockRegistry::Restore(const ClockSnapshot& snap) {
  std::lock_guard lock(mu_);
  const ClockResult r = CheckLocked(snap);
  if (r.status != ClockStatus::kOk) return r;
  for (const ClockCopy& copy : snap.copied) *copy.clock = copy.value;  // the whole struct (G4-F B2)
  return r;
}

size_t ClockRegistry::Size() const {
  std::lock_guard lock(mu_);
  return rows_.size();
}

ClockRegistry& TheClocks() {
  // Never destroyed: a thread's guard (np_det.cpp) unregisters at its end, which can come after static destruction.
  static ClockRegistry* const clocks = new ClockRegistry;
  return *clocks;
}

}  // namespace doa4::rb::rewind
