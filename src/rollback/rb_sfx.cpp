// Pure host-side rollback one-shot SFX journal & reconciler (see rb_sfx.h).
#include "rb_sfx.h"

#include <algorithm>

namespace doa4::rb::sfx {

void SfxJournal::PushLiveLocked(uint32_t frame, uint32_t sound_id, int32_t handle) {
  if (live_entries_.size() >= kMaxEntries) {
    live_entries_.erase(live_entries_.begin());
  }
  live_entries_.push_back(Entry{frame, sound_id, handle});
}

std::optional<int32_t> SfxJournal::TryDedup(uint32_t frame, uint32_t sound_id) {
  std::lock_guard<std::mutex> lk(mu_);
  if (!resim_active_) return std::nullopt;
  const auto it = std::find_if(prev_entries_.begin(), prev_entries_.end(),
                               [sound_id](const PrevEntry& e) { return e.sound_id == sound_id; });
  if (it == prev_entries_.end()) return std::nullopt;
  const int32_t handle = it->handle;
  prev_entries_.erase(it);
  PushLiveLocked(frame, sound_id, handle);
  ++stats_.deduped;
  return handle;
}

void SfxJournal::RecordPlayed(uint32_t frame, uint32_t sound_id, int32_t handle) {
  if (handle < 0) return;
  std::lock_guard<std::mutex> lk(mu_);
  PushLiveLocked(frame, sound_id, handle);
  if (resim_active_) {
    ++stats_.played_resim;
  } else {
    ++stats_.played_live;
  }
}

void SfxJournal::BeginResim(uint32_t target_frame) {
  std::lock_guard<std::mutex> lk(mu_);
  auto write = live_entries_.begin();
  for (auto it = live_entries_.begin(); it != live_entries_.end(); ++it) {
    if (it->frame >= target_frame) {
      prev_entries_.push_back(PrevEntry{it->sound_id, it->handle});
    } else {
      if (write != it) *write = *it;
      ++write;
    }
  }
  live_entries_.erase(write, live_entries_.end());
  resim_active_ = true;
}

std::vector<int32_t> SfxJournal::EndResim() {
  std::lock_guard<std::mutex> lk(mu_);
  std::vector<int32_t> to_cancel;
  if (resim_active_) {
    for (const PrevEntry& e : prev_entries_) {
      if (e.handle < 0) continue;
      if (std::find(to_cancel.begin(), to_cancel.end(), e.handle) == to_cancel.end()) {
        to_cancel.push_back(e.handle);
        ++stats_.cancelled;
      }
    }
  }
  prev_entries_.clear();
  resim_active_ = false;
  return to_cancel;
}

void SfxJournal::PruneConfirmed(int32_t confirmed_frame) {
  if (confirmed_frame < 0) return;
  std::lock_guard<std::mutex> lk(mu_);
  const uint32_t cut = uint32_t(confirmed_frame);
  live_entries_.erase(
      std::remove_if(live_entries_.begin(), live_entries_.end(), [cut](const Entry& e) { return e.frame <= cut; }),
      live_entries_.end());
}

void SfxJournal::ClearEntries() {
  std::lock_guard<std::mutex> lk(mu_);
  live_entries_.clear();
  prev_entries_.clear();
  resim_active_ = false;
}

void SfxJournal::Reset() {
  std::lock_guard<std::mutex> lk(mu_);
  live_entries_.clear();
  prev_entries_.clear();
  resim_active_ = false;
  stats_ = SfxStats{};
}

SfxStats SfxJournal::Stats() const {
  std::lock_guard<std::mutex> lk(mu_);
  return stats_;
}

size_t SfxJournal::LiveCount() const {
  std::lock_guard<std::mutex> lk(mu_);
  return live_entries_.size();
}

SfxJournal& TheSfx() {
  static SfxJournal instance;
  return instance;
}

}  // namespace doa4::rb::sfx
