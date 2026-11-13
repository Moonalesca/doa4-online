// The Live-call log's repeat fold (rp_fold.h). Standard library only: the host test builds this file alone.
#include "rp_fold.h"

namespace doa4::rp {

FoldLine Fold::Summary(Streak& s, uint32_t frame) {
  const std::string note = " (repeated: " + std::to_string(s.pending) + " more, f=" + std::to_string(s.first_pending) +
                           ".." + std::to_string(s.last_pending) + "; " + std::to_string(s.total) + " in all)";
  const size_t arrow = s.text.rfind(" -> ");
  FoldLine line{frame, arrow == std::string::npos ? s.text + note
                                                  : s.text.substr(0, arrow) + note + s.text.substr(arrow)};
  s.pending = 0;
  s.last_write = frame;
  return line;
}

void Fold::Scan(uint32_t frame, std::vector<FoldLine>& out) {
  scanned_ = true;
  scan_frame_ = frame;
  for (auto it = streaks_.begin(); it != streaks_.end();) {
    if (!Ended(*it, frame)) {
      ++it;
      continue;
    }
    if (it->pending > 0) out.push_back(Summary(*it, frame));
    it = streaks_.erase(it);
  }
}

std::vector<FoldLine> Fold::Report(std::string_view text, uint32_t frame) {
  std::vector<FoldLine> out;
  if (!scanned_ || frame != scan_frame_) Scan(frame, out);

  Streak* s = nullptr;
  for (Streak& candidate : streaks_) {
    if (candidate.text == text) {
      s = &candidate;
      break;
    }
  }
  if (!s) {
    Streak fresh;
    fresh.text = std::string(text);
    fresh.last = frame;
    fresh.last_write = frame;
    fresh.total = 1;
    streaks_.push_back(std::move(fresh));
    out.push_back({frame, std::string(text)});
    return out;
  }
  s->last = frame;
  ++s->total;
  if (s->total <= kSingles) {
    s->last_write = frame;
    out.push_back({frame, std::string(text)});
    return out;
  }
  if (s->pending == 0) s->first_pending = frame;
  ++s->pending;
  s->last_pending = frame;
  if (frame >= s->last_write && frame - s->last_write >= kPeriod) out.push_back(Summary(*s, frame));
  return out;
}

std::vector<FoldLine> Fold::Flush(uint32_t frame) {
  std::vector<FoldLine> out;
  scanned_ = true;
  scan_frame_ = frame;
  for (auto it = streaks_.begin(); it != streaks_.end();) {
    if (it->pending > 0) out.push_back(Summary(*it, frame));
    if (Ended(*it, frame)) {
      it = streaks_.erase(it);
    } else {
      ++it;
    }
  }
  return out;
}

}  // namespace doa4::rp
