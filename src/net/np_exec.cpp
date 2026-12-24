#include "np_exec.h"

#include <algorithm>
#include <cstring>
#include <utility>

namespace doa4::np::exec {

static_assert(sizeof(SaveToken) == 8, "the token fills the 8 state bytes GekkoNet is configured with");

void EncodePlayerInput(const Pad& pad, uint8_t out[kPlayerInputBytes]) {
  PadToGuest(pad, out);
  std::memset(out + 12, 0, kPlayerInputBytes - 12);
}

bool DecodePlayerInput(const uint8_t in[kPlayerInputBytes], Pad* out) {
  for (unsigned i = 12; i < kPlayerInputBytes; ++i)
    if (in[i] != 0) return false;
  *out = PadFromGuest(in);
  return true;
}

Executor::Executor(int num_players, ConfirmedTap tap, bool allow_rollback)
    : num_players_(num_players < 1 ? 1 : (num_players > kUsers ? kUsers : num_players)),
      tap_(std::move(tap)),
      allow_rollback_(allow_rollback) {}

void Executor::DropPending() { pending_saves_.clear(); }
uint32_t Executor::saves_filled() const { return filled_; }
int32_t Executor::next_frame() const { return next_; }

namespace {
// The state GekkoNet keeps for a frame: the token, little-endian in both fields (8 bytes).
void EncodeToken(const SaveToken& t, uint8_t out[8]) {
  for (int i = 0; i < 4; ++i) {
    out[i] = uint8_t(uint32_t(t.frame) >> (8 * i));
    out[4 + i] = uint8_t(t.checksum >> (8 * i));
  }
}
}  // namespace

bool Executor::FillPendingSave(int32_t frame, uint32_t checksum) {
  for (auto it = pending_saves_.begin(); it != pending_saves_.end(); ++it) {
    if (!it->valid || it->frame != frame) continue;
    if (it->checksum) *it->checksum = checksum;
    if (it->state_len) *it->state_len = sizeof(SaveToken);
    if (it->state) EncodeToken(SaveToken{it->frame, checksum}, it->state);
    pending_saves_.erase(it);
    ++filled_;
    return true;
  }
  return false;
}

void Executor::FlushConfirmed(int32_t up_to_frame) {
  if (!allow_rollback_) return;
  if (up_to_frame <= last_confirmed_) return;
  std::sort(unconfirmed_.begin(), unconfirmed_.end(),
            [](const auto& a, const auto& b) { return a.first < b.first; });
  size_t keep = 0;
  for (size_t i = 0; i < unconfirmed_.size(); ++i) {
    const int32_t f = unconfirmed_[i].first;
    if (f <= last_confirmed_) {
      continue;  // already flushed
    }
    if (f <= up_to_frame) {
      if (tap_) tap_(f, unconfirmed_[i].second);
      last_confirmed_ = f;
    } else {
      if (keep != i) unconfirmed_[keep] = unconfirmed_[i];
      ++keep;
    }
  }
  unconfirmed_.resize(keep);
}

Step Executor::Run(std::span<const Event> events, uint32_t checksum_entering) {
  if (ended_.end != End::kNone) return ended_;
  // The deferred save: the slots of the Save handed out by an earlier call are written first, before any event of
  // this call is looked at (GekkoNet reads the checksum at the start of its next update).
  if (next_ > 0) {
    FillPendingSave(next_ - 1, checksum_entering);
  }

  auto fail = [&](const char* why) {
    Step refused;
    refused.end = End::kInternal;
    refused.why = why;
    ended_ = refused;
    return refused;
  };

  if (!allow_rollback_) {
    // Look at the whole list before staging any of it: a refused list stages and taps nothing.
    const Event* advance = nullptr;
    const Event* save = nullptr;
    bool start_save = false;
    FrameInput record;
    for (size_t i = 0; i < events.size(); ++i) {
      const Event& e = events[i];
      switch (e.kind) {
        case Event::kLoad:
          return fail("load in lockstep");
        case Event::kAdvance: {
          if (advance) return fail("two advances in one update");
          if (e.frame != next_) return fail("advance out of order");
          if (e.inputs.size() != size_t(num_players_) * kPlayerInputBytes) return fail("advance input length");
          for (int p = 0; p < num_players_; ++p) {
            if (!DecodePlayerInput(e.inputs.data() + size_t(p) * kPlayerInputBytes, &record.pad[size_t(p)]))
              return fail("reserved input byte not zero");
            record.connected |= uint8_t(1u << p);  // R3: every slot of the session is connected, whatever it sent
          }
          advance = &e;
          break;
        }
        case Event::kSave: {
          if (i == 0 && e.frame == -1 && !start_save_seen_ && next_ == 0) {
            start_save = true;  // the library's start-up save: accepted, ignored, never read
            break;
          }
          if (!advance || e.frame != advance->frame) return fail("save for a frame not just advanced");
          if (save) return fail("two saves for one advance");
          save = &e;
          break;
        }
        default:
          return fail("unknown event kind");
      }
    }

    Step step;
    if (start_save) start_save_seen_ = true;
    if (advance) {
      step.advanced = true;
      step.frame = advance->frame;
      step.input = record;
      step.advances.push_back(AdvanceStep{advance->frame, record, advance->rolling_back});
      ++next_;
      if (tap_) tap_(step.frame, record);
    }
    if (save) {
      pending_saves_.clear();
      pending_saves_.push_back(Pending{true, save->frame, save->checksum, save->state_len, save->state});
    }
    return step;
  }

  // Rollback mode: validate [optional kSave(-1), optional kLoad(sync_frame), 1..N (kAdvance + optional kSave)] whole.
  bool start_save = false;
  bool saw_load = false;
  int32_t load_frame = -1;
  int32_t expected_next = next_;
  std::vector<AdvanceStep> advs;
  std::vector<Pending> saves;
  int32_t last_adv_frame = -2;
  bool last_adv_saved = false;
  for (size_t i = 0; i < events.size(); ++i) {
    const Event& e = events[i];
    switch (e.kind) {
      case Event::kLoad: {
        if (saw_load) return fail("two loads in one update");
        if (!advs.empty()) return fail("load after advance");
        if (e.frame < -1 || e.frame >= next_) return fail("load frame out of range");
        saw_load = true;
        load_frame = e.frame;
        expected_next = e.frame + 1;
        break;
      }
      case Event::kAdvance: {
        if (e.frame != expected_next) return fail("advance out of order");
        if (e.inputs.size() != size_t(num_players_) * kPlayerInputBytes) return fail("advance input length");
        FrameInput record;
        for (int p = 0; p < num_players_; ++p) {
          if (!DecodePlayerInput(e.inputs.data() + size_t(p) * kPlayerInputBytes, &record.pad[size_t(p)]))
            return fail("reserved input byte not zero");
          record.connected |= uint8_t(1u << p);
        }
        advs.push_back(AdvanceStep{e.frame, record, e.rolling_back});
        last_adv_frame = e.frame;
        last_adv_saved = false;
        ++expected_next;
        break;
      }
      case Event::kSave: {
        if (i == 0 && e.frame == -1 && !start_save_seen_ && next_ == 0 && !saw_load && advs.empty()) {
          start_save = true;
          break;
        }
        if (advs.empty() || e.frame != last_adv_frame) return fail("save for a frame not just advanced");
        if (last_adv_saved) return fail("two saves for one advance");
        saves.push_back(Pending{true, e.frame, e.checksum, e.state_len, e.state});
        last_adv_saved = true;
        break;
      }
      default:
        return fail("unknown event kind");
    }
  }
  if (saw_load && advs.empty()) return fail("load without advance");

  Step step;
  if (start_save) start_save_seen_ = true;
  if (saw_load) {
    pending_saves_.erase(std::remove_if(pending_saves_.begin(), pending_saves_.end(),
                                        [load_frame](const Pending& p) { return p.frame > load_frame; }),
                         pending_saves_.end());
    unconfirmed_.erase(std::remove_if(unconfirmed_.begin(), unconfirmed_.end(),
                                      [load_frame](const auto& kv) { return kv.first > load_frame; }),
                       unconfirmed_.end());
    step.loaded = true;
    step.load_frame = load_frame;
  }
  for (const AdvanceStep& a : advs) {
    bool replaced = false;
    for (auto& kv : unconfirmed_) {
      if (kv.first == a.frame) {
        kv.second = a.input;
        replaced = true;
        break;
      }
    }
    if (!replaced && a.frame > last_confirmed_) {
      unconfirmed_.emplace_back(a.frame, a.input);
    }
  }
  for (const Pending& sv : saves) {
    bool replaced = false;
    for (auto& p : pending_saves_) {
      if (p.frame == sv.frame) {
        p = sv;
        replaced = true;
        break;
      }
    }
    if (!replaced) pending_saves_.push_back(sv);
  }
  next_ = expected_next;
  if (!advs.empty()) {
    step.advanced = true;
    step.frame = advs.back().frame;
    step.input = advs.back().input;
    step.advances = std::move(advs);
  }
  return step;
}

uint32_t FoldChecksum(int32_t frame, std::span<const uint64_t> digest_row, std::span<const uint64_t> sweep_row) {
  uint64_t h = 0xcbf29ce484222325ull;
  auto byte = [&](uint8_t b) { h = (h ^ b) * 0x100000001b3ull; };
  const uint32_t f = uint32_t(frame);
  for (int i = 0; i < 4; ++i) byte(uint8_t(f >> (8 * i)));
  for (uint64_t v : digest_row)
    for (int i = 0; i < 8; ++i) byte(uint8_t(v >> (8 * i)));
  for (uint64_t v : sweep_row)
    for (int i = 0; i < 8; ++i) byte(uint8_t(v >> (8 * i)));
  return uint32_t(h ^ (h >> 32));
}

uint32_t WithWorkerMode(uint32_t checksum, int mode) {
  return checksum ^ (uint32_t(mode) * 0x9E3779B9u);
}

}  // namespace doa4::np::exec
