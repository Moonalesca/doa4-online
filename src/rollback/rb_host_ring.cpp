// W-frame host-state snapshot ring for online rollback (rb_host_ring.h).
#include "rb_host_ring.h"

#include <algorithm>

namespace doa4::rb {

HostRing::HostRing(size_t capacity) : capacity_(capacity ? capacity : 10) {
  entries_.reserve(capacity_ + 1);
}

void HostRing::Push(HostSnap snap) {
  if (snap.np_frame >= 0) {
    for (auto it = entries_.begin(); it != entries_.end(); ++it) {
      if (it->np_frame == snap.np_frame) {
        entries_.erase(it);
        break;
      }
    }
  }
  if (entries_.size() >= capacity_) {
    entries_.erase(entries_.begin(), entries_.begin() + std::ptrdiff_t(entries_.size() - capacity_ + 1));
  }
  entries_.push_back(std::move(snap));
}

const HostSnap* HostRing::FindByNp(int64_t np_frame) const {
  if (np_frame < 0) return nullptr;
  for (auto it = entries_.rbegin(); it != entries_.rend(); ++it) {
    if (it->np_frame == np_frame) return &(*it);
  }
  return nullptr;
}

void HostRing::PruneAfter(int64_t np_frame) {
  entries_.erase(std::remove_if(entries_.begin(), entries_.end(),
                                [np_frame](const HostSnap& s) { return s.np_frame > np_frame; }),
                 entries_.end());
}

void HostRing::Clear() { entries_.clear(); }

}  // namespace doa4::rb
