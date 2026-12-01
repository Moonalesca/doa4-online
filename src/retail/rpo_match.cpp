// Repeated inputs in DOA ONLINE room matches: the bundle codec (see rpo_match.h for the layouts and the rules).

#include "rpo_match.h"

namespace doa4::rpo::match {

namespace {

uint64_t ReadBE(std::span<const uint8_t> d, size_t at, int width) {
  uint64_t v = 0;
  for (int i = 0; i < width; ++i) v = (v << 8) | d[at + i];
  return v;
}

void PutBE16(Bytes& b, size_t v) {
  b.push_back(static_cast<uint8_t>(v >> 8));
  b.push_back(static_cast<uint8_t>(v));
}

}  // namespace

std::optional<InputInfo> ParseInput(std::span<const uint8_t> d) {
  if (d.size() < 53) return std::nullopt;
  if (d[2] != 9) return std::nullopt;
  if (ReadBE(d, 11, 2) != 0) return std::nullopt;
  const uint64_t len = ReadBE(d, 0, 2);
  if (len < 23 || (len - 23) % 28 != 0) return std::nullopt;
  const uint64_t count = (len - 23) / 28;
  // `count < 1` (and `len < 23` above) are redundant: count 0 means +0 = 23 and exactly 25 bytes, which the 53-byte
  // floor at the top already refuses. Kept as the stated rule; ParseInputRefusesCount0 documents it.
  if (count < 1 || count > 4) return std::nullopt;
  if (d.size() != len + 2) return std::nullopt;
  InputInfo info;
  info.match_id = ReadBE(d, 3, 8);
  info.sender = ReadBE(d, 13, 8);
  info.frame = static_cast<uint32_t>(ReadBE(d, 21, 4));
  if (info.frame & 0x80000000u) return std::nullopt;
  return info;
}

bool IsBundle(std::span<const uint8_t> d) { return d.size() >= 2 && ReadBE(d, 0, 2) == kBundleMagic; }

Bytes PackBundle(std::span<const uint8_t> primary, std::span<const Bytes> repeats_oldest_first) {
  if (repeats_oldest_first.empty()) return Bytes(primary.begin(), primary.end());
  Bytes b;
  PutBE16(b, kBundleMagic);
  b.push_back(kBundleVersion);
  b.push_back(static_cast<uint8_t>(1 + repeats_oldest_first.size()));
  PutBE16(b, primary.size());
  b.insert(b.end(), primary.begin(), primary.end());
  for (const Bytes& r : repeats_oldest_first) {
    PutBE16(b, r.size());
    b.insert(b.end(), r.begin(), r.end());
  }
  return b;
}

std::optional<Unpacked> UnpackBundle(std::span<const uint8_t> d) {
  if (d.size() < 4) return std::nullopt;
  if (ReadBE(d, 0, 2) != kBundleMagic) return std::nullopt;
  if (d[2] != kBundleVersion) return std::nullopt;
  const size_t n = d[3];
  if (n == 0) return std::nullopt;
  if (n > kMaxRepeats + 1) return std::nullopt;
  std::vector<std::span<const uint8_t>> pieces;
  size_t pos = 4;
  // The two overrun guards below (like the size checks above and in ParseInput and IsBundle) are memory-safety guards:
  // the host test pins them only through the hardened build (/D_MSVC_STL_HARDENING=1 in run_rpo_match_test.bat), which
  // traps on the out-of-range read a removed guard allows. Without that flag, removing one changes no test result (the
  // leftover-bytes check refuses the same fixtures), so dropping the flag silently unpins them.
  for (size_t i = 0; i < n; ++i) {
    if (d.size() - pos < 2) return std::nullopt;
    const size_t len = static_cast<size_t>(ReadBE(d, pos, 2));
    pos += 2;
    if (d.size() - pos < len) return std::nullopt;
    pieces.push_back(d.subspan(pos, len));
    pos += len;
  }
  if (pos != d.size()) return std::nullopt;
  const std::optional<InputInfo> primary = ParseInput(pieces[0]);
  if (!primary) return std::nullopt;
  Unpacked out;
  out.primary.assign(pieces[0].begin(), pieces[0].end());
  for (size_t i = 1; i < n; ++i) {
    const std::optional<InputInfo> rep = ParseInput(pieces[i]);
    if (!rep) return std::nullopt;
    if (rep->sender != primary->sender) return std::nullopt;
    if (rep->match_id != primary->match_id) return std::nullopt;
    out.repeats.emplace_back(pieces[i].begin(), pieces[i].end());
  }
  return out;
}

// ---- Task 3 (see rpo_match.h for the rules) ----

bool ArrivalTable::Note(uint32_t from_member, const InputInfo& in) {
  Row* row = nullptr;
  for (size_t i = 0; i < n_rows_; ++i) {
    if (rows_[i].from_member == from_member) row = &rows_[i];
  }
  if (row == nullptr) {
    if (n_rows_ < kArrivalRows) {
      row = &rows_[n_rows_++];
    } else {
      // Full: take over the row whose last accepted note is oldest. Every row has one (a row is made only by a Note
      // that is accepted), so last_seq orders them.
      row = &rows_[0];
      for (size_t i = 1; i < n_rows_; ++i) {
        if (rows_[i].last_seq < row->last_seq) row = &rows_[i];
      }
    }
    *row = Row{};
    row->from_member = from_member;
    row->sender = in.sender;
    row->match_id = in.match_id;
  }
  if (row->has_replaced && in.match_id == row->replaced_id) return false;
  if (in.match_id != row->match_id) {
    row->replaced_id = row->match_id;
    row->has_replaced = true;
    row->has_frames = false;
    row->match_id = in.match_id;
  }
  if (in.sender != row->sender) {
    row->sender = in.sender;
    row->has_frames = false;
  }
  if (!row->has_frames) {
    row->has_frames = true;
    row->highest = in.frame;
    row->seen = 1;
  } else if (in.frame > row->highest) {
    const uint32_t ahead = in.frame - row->highest;
    row->seen = ahead >= kArrivalWindow ? 0 : row->seen << ahead;
    row->seen |= 1;
    row->highest = in.frame;
  } else {
    const uint32_t behind = row->highest - in.frame;
    if (behind >= kArrivalWindow) return false;  // so the shift below is by 0..63 (kArrivalWindow <= 64)
    const uint64_t bit = uint64_t{1} << behind;
    if (row->seen & bit) return false;
    row->seen |= bit;
  }
  row->last_seq = ++seq_;
  return true;
}

bool ArrivalTable::Has(uint64_t match_id, uint64_t sender, uint32_t frame) const {
  for (size_t i = 0; i < n_rows_; ++i) {
    const Row& r = rows_[i];
    if (r.match_id != match_id) continue;
    if (r.sender != sender) continue;
    if (!r.has_frames || frame > r.highest) continue;
    const uint32_t behind = r.highest - frame;
    if (behind >= kArrivalWindow) continue;
    if (r.seen & (uint64_t{1} << behind)) return true;
  }
  return false;
}

uint32_t ArrivalTable::LastNoteSeq(uint64_t sender) const {
  uint32_t best = 0;
  for (size_t i = 0; i < n_rows_; ++i) {
    if (rows_[i].sender == sender && rows_[i].last_seq > best) best = rows_[i].last_seq;
  }
  return best;
}

void ArrivalTable::Clear() { n_rows_ = 0; }

bool ShouldWait(const WaitInputs& w) {
  return w.online_room && w.in_scope && w.state == 3 && w.members == 2 && w.end_armed == 0 && w.local_is_member &&
         !w.others_ready && w.cap_ms > 0;
}

bool GiveUp::Armed(uint32_t last_note_seq) {
  if (!given_up_) return true;
  if (last_note_seq > seq_at_give_up_) {
    given_up_ = false;
    return true;
  }
  return false;
}

void GiveUp::OnWaitEnd(bool hit_cap, uint32_t last_note_seq) {
  if (!hit_cap) {
    count_ = 0;
    return;
  }
  if (++count_ >= kGiveUpAfter) {
    given_up_ = true;
    seq_at_give_up_ = last_note_seq;
    count_ = 0;
    pending_ = true;
  }
}

void GiveUp::OnFrameWithoutWait(bool others_ready) {
  if (others_ready) count_ = 0;
}

void GiveUp::Reset() {
  count_ = 0;
  given_up_ = false;
  pending_ = false;
}

bool GiveUp::JustGaveUp() {
  const bool was = pending_;
  pending_ = false;
  return was;
}

std::string MeterLine(const MeterSecond& m, int delay, Scope scope) {
  std::string s = "match-meter scope=";
  s += scope == Scope::kFight ? "fight" : "select";
  s += " delay=" + std::to_string(delay);
  s += " ticks=" + std::to_string(m.ticks);
  s += " frames=" + std::to_string(m.frames);
  s += " stalls=" + std::to_string(m.stalls);
  s += " waits=" + std::to_string(m.waits);
  s += " wait_us=" + std::to_string(m.wait_us_total);
  s += " wait_max_us=" + std::to_string(m.wait_us_max);
  s += " capped=" + std::to_string(m.capped);
  s += " late=" + std::to_string(m.late);
  s += " rep_used=" + std::to_string(m.rep_used);
  s += " bundles_bad=" + std::to_string(m.bundles_bad);
  s += " gave_up=" + std::to_string(m.gave_up);
  return s;
}

}  // namespace doa4::rpo::match
