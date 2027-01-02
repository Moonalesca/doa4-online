// Pure two-row DOA2U Stage Select state machine (Row 0: DOA4 retail, Row 1: DOA2U Random + available DOA2U stages).
// SDK-free so Windows and Linux host tests exercise the exact logic used by the live Stage Select hooks.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "doa4_doa2u_stage_ids.h"

namespace doa4::doa2u_stages::select {

enum class Row : uint8_t { kRetail = 0, kDoa2u = 1 };

struct StageRowEntry {
  uint8_t virtual_id = 0u;
  std::string canonical_name;
};

enum class UpDownActionKind : uint8_t {
  kNone,
  kSwitchToDoa2uRow,
  kSwitchToRetailRow,
  kCycleVariant,
};

struct UpDownAction {
  UpDownActionKind kind = UpDownActionKind::kNone;
  uint8_t next_stage_id = 0xFFu;
};

struct EntryDecision {
  Row row = Row::kRetail;
  uint8_t normalized_stage_id = 0xFFu;
  bool restore_tatami = false;
};

class TwoRowState {
 public:
  // Freezes the available DOA2U base stages once per Stage Select init; ignores external changes until next call.
  void SnapshotForSelect(std::vector<StageRowEntry> available_doa2u);

  // Normalizes re-entry into Stage Select against the snapshotted DOA2U row.
  EntryDecision OnSelectEnter(uint8_t current_stage_id);

  // Handles Up/Down input on Row 0 (0xFF -> Row 1 0x7E) and Row 1 (0x7E -> Row 0 0xFF, 0x40..0x42 -> cycle variant).
  UpDownAction HandleUpDown(uint8_t current_stage_id, int dir);

  // Resolves A/confirm for DOA2U virtual IDs: 0x7E rolls from the frozen row (50/50 Blizzard/Clear for Frozen Peaks,
  // never Lower 0x42 or retail); concrete 0x40..0x7D passes through iff its base is in the frozen snapshot.
  std::optional<uint8_t> ResolveConfirm(uint8_t current_stage_id, uint32_t synced_rng_pick, uint32_t variant_rng) const;

  // Returns [0x7E, base_ids...] when DOA2U stages are available, else empty.
  std::vector<uint8_t> BuildRow1Ids() const;

  Row active_row() const { return active_row_; }
  bool HasDoa2uStages() const { return !entries_.empty(); }
  const std::vector<StageRowEntry>& entries() const { return entries_; }

 private:
  bool HasBaseStage(uint8_t base_id) const;

  Row active_row_ = Row::kRetail;
  std::vector<StageRowEntry> entries_;
};

}  // namespace doa4::doa2u_stages::select
