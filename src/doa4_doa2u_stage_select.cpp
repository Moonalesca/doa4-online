#include "doa4_doa2u_stage_select.h"

#include <algorithm>

namespace doa4::doa2u_stages::select {

void TwoRowState::SnapshotForSelect(std::vector<StageRowEntry> available_doa2u) {
  active_row_ = Row::kRetail;
  entries_.clear();
  entries_.reserve(available_doa2u.size());
  for (auto& entry : available_doa2u) {
    if (!IsDoa2uMatchStageId(entry.virtual_id)) continue;
    entry.virtual_id = BaseDoa2uStageId(entry.virtual_id);
    if (HasBaseStage(entry.virtual_id)) continue;
    entries_.push_back(std::move(entry));
  }
}

EntryDecision TwoRowState::OnSelectEnter(uint8_t current_stage_id) {
  if (IsDoa2uRandomStageId(current_stage_id)) {
    if (!entries_.empty()) {
      active_row_ = Row::kDoa2u;
      return {Row::kDoa2u, kVirtualStageDoa2uRandom, false};
    }
    active_row_ = Row::kRetail;
    return {Row::kRetail, 0xFFu, true};
  }
  if (IsDoa2uMatchStageId(current_stage_id)) {
    const uint8_t base_id = BaseDoa2uStageId(current_stage_id);
    if (HasBaseStage(base_id)) {
      active_row_ = Row::kDoa2u;
      return {Row::kDoa2u, base_id, false};
    }
    active_row_ = Row::kRetail;
    return {Row::kRetail, 0xFFu, true};
  }
  active_row_ = Row::kRetail;
  return {Row::kRetail, current_stage_id, false};
}

UpDownAction TwoRowState::HandleUpDown(uint8_t current_stage_id, int dir) {
  if (dir == 0) return {UpDownActionKind::kNone, current_stage_id};
  if (active_row_ == Row::kRetail) {
    if (current_stage_id == 0xFFu && !entries_.empty()) {
      active_row_ = Row::kDoa2u;
      return {UpDownActionKind::kSwitchToDoa2uRow, kVirtualStageDoa2uRandom};
    }
    return {UpDownActionKind::kNone, current_stage_id};
  }
  if (IsDoa2uRandomStageId(current_stage_id)) {
    active_row_ = Row::kRetail;
    return {UpDownActionKind::kSwitchToRetailRow, 0xFFu};
  }
  if (const auto next = CycleDoa2uStageVariant(current_stage_id, dir);
      next && HasBaseStage(BaseDoa2uStageId(current_stage_id))) {
    return {UpDownActionKind::kCycleVariant, *next};
  }
  return {UpDownActionKind::kNone, current_stage_id};
}

std::optional<uint8_t> TwoRowState::ResolveConfirm(uint8_t current_stage_id, uint32_t synced_rng_pick,
                                                   uint32_t variant_rng) const {
  if (IsDoa2uRandomStageId(current_stage_id)) {
    if (entries_.empty()) return std::nullopt;
    const size_t idx = static_cast<size_t>(synced_rng_pick) % entries_.size();
    const uint8_t base_id = BaseDoa2uStageId(entries_[idx].virtual_id);
    if (base_id == kVirtualFrozenPeaksUpper) {
      return (variant_rng & 1u) ? kVirtualFrozenPeaksClear : kVirtualFrozenPeaksUpper;
    }
    return base_id;
  }
  if (IsDoa2uMatchStageId(current_stage_id)) {
    if (HasBaseStage(BaseDoa2uStageId(current_stage_id))) return current_stage_id;
    return std::nullopt;
  }
  return std::nullopt;
}

std::vector<uint8_t> TwoRowState::BuildRow1Ids() const {
  if (entries_.empty()) return {};
  std::vector<uint8_t> ids;
  ids.reserve(entries_.size() + 1u);
  ids.push_back(kVirtualStageDoa2uRandom);
  for (const auto& entry : entries_) {
    ids.push_back(entry.virtual_id);
  }
  return ids;
}

bool TwoRowState::HasBaseStage(uint8_t base_id) const {
  return std::any_of(entries_.begin(), entries_.end(),
                     [base_id](const StageRowEntry& entry) { return entry.virtual_id == base_id; });
}

}  // namespace doa4::doa2u_stages::select
