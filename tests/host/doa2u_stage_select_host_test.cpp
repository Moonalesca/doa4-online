// Host test for the pure two-row DOA2U Stage Select state machine (src/doa4_doa2u_stage_select.h/.cpp).
#include "../../src/doa4_doa2u_stage_select.h"

#include <cstdio>
#include <set>
#include <vector>

using namespace doa4::doa2u_stages;
using namespace doa4::doa2u_stages::select;

static int checks = 0, failures = 0;
#define CHECK(c)                                         \
  do {                                                   \
    ++checks;                                            \
    if (!(c)) {                                          \
      ++failures;                                        \
      std::printf("FAILED line %d: %s\n", __LINE__, #c); \
    }                                                    \
  } while (0)

namespace {

std::vector<StageRowEntry> AllThree() {
  return {
      {kVirtualFrozenPeaksUpper, "frozen_peaks"},
      {kVirtualNewZackIsland, "new_zack_island"},
      {kVirtualAquarium, "aquarium"},
  };
}

void UpDownNavigation() {
  TwoRowState s;
  s.SnapshotForSelect(AllThree());
  CHECK(s.HasDoa2uStages());
  CHECK(s.entries().size() == 3u);
  CHECK((s.BuildRow1Ids() == std::vector<uint8_t>{0x7Eu, 0x40u, 0x43u, 0x44u}));
  CHECK(s.active_row() == Row::kRetail);

  // Row 0 non-Random stage -> kNone.
  auto a = s.HandleUpDown(0x14u, 1);
  CHECK(a.kind == UpDownActionKind::kNone && s.active_row() == Row::kRetail);
  a = s.HandleUpDown(0x14u, -1);
  CHECK(a.kind == UpDownActionKind::kNone && s.active_row() == Row::kRetail);

  // Row 0 Random (0xFF) + Down -> Row 1 (0x7E).
  a = s.HandleUpDown(0xFFu, 1);
  CHECK(a.kind == UpDownActionKind::kSwitchToDoa2uRow && a.next_stage_id == 0x7Eu && s.active_row() == Row::kDoa2u);

  // Row 1 DOA2U Random (0x7E) + Up -> Row 0 (0xFF).
  a = s.HandleUpDown(0x7Eu, -1);
  CHECK(a.kind == UpDownActionKind::kSwitchToRetailRow && a.next_stage_id == 0xFFu && s.active_row() == Row::kRetail);

  // Row 0 Random (0xFF) + Up -> Row 1 (0x7E).
  a = s.HandleUpDown(0xFFu, -1);
  CHECK(a.kind == UpDownActionKind::kSwitchToDoa2uRow && a.next_stage_id == 0x7Eu && s.active_row() == Row::kDoa2u);

  // Row 1 Frozen Peaks cycles 0x40 -> 0x41 -> 0x42 -> 0x40 and reverse.
  a = s.HandleUpDown(0x40u, 1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x41u && s.active_row() == Row::kDoa2u);
  a = s.HandleUpDown(0x41u, 1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x42u);
  a = s.HandleUpDown(0x42u, 1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x40u);
  a = s.HandleUpDown(0x40u, -1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x42u);
  a = s.HandleUpDown(0x42u, -1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x41u);
  a = s.HandleUpDown(0x41u, -1);
  CHECK(a.kind == UpDownActionKind::kCycleVariant && a.next_stage_id == 0x40u);

  // Row 1 single-variant stages return kNone.
  CHECK(s.HandleUpDown(0x43u, 1).kind == UpDownActionKind::kNone);
  CHECK(s.HandleUpDown(0x44u, -1).kind == UpDownActionKind::kNone);

  // dir == 0 does nothing.
  CHECK(s.HandleUpDown(0x7Eu, 0).kind == UpDownActionKind::kNone && s.active_row() == Row::kDoa2u);

  // Empty snapshot refuses switch from 0xFF.
  s.SnapshotForSelect({});
  CHECK(!s.HasDoa2uStages());
  CHECK(s.BuildRow1Ids().empty());
  CHECK(s.HandleUpDown(0xFFu, 1).kind == UpDownActionKind::kNone && s.active_row() == Row::kRetail);
}

void RandomConfirm() {
  TwoRowState s;
  s.SnapshotForSelect(AllThree());

  std::set<uint8_t> seen;
  int fp_upper = 0, fp_clear = 0;
  for (uint32_t pick = 0; pick < 60u; ++pick) {
    for (uint32_t var = 0; var < 2u; ++var) {
      const auto got = s.ResolveConfirm(0x7Eu, pick, var);
      CHECK(got.has_value());
      if (!got) continue;
      CHECK(*got >= 0x40u && *got < 0x7Eu);
      CHECK(*got != 0x42u);  // Lower Blue Cave is manual only.
      seen.insert(*got);
      if (*got == 0x40u) ++fp_upper;
      if (*got == 0x41u) ++fp_clear;
    }
  }
  CHECK((seen == std::set<uint8_t>{0x40u, 0x41u, 0x43u, 0x44u}));
  CHECK(fp_upper == fp_clear && fp_upper == 20);

  // Concrete stage confirms pass through verbatim when base is in snapshot.
  CHECK(s.ResolveConfirm(0x40u, 0u, 0u) == 0x40u);
  CHECK(s.ResolveConfirm(0x41u, 0u, 0u) == 0x41u);
  CHECK(s.ResolveConfirm(0x42u, 0u, 0u) == 0x42u);
  CHECK(s.ResolveConfirm(0x43u, 0u, 0u) == 0x43u);
  CHECK(s.ResolveConfirm(0x44u, 0u, 0u) == 0x44u);
  CHECK(!s.ResolveConfirm(0x45u, 0u, 0u).has_value());
  CHECK(!s.ResolveConfirm(0x17u, 0u, 0u).has_value());

  // Empty snapshot rejects 0x7E and concrete IDs.
  s.SnapshotForSelect({});
  CHECK(!s.ResolveConfirm(0x7Eu, 0u, 0u).has_value());
  CHECK(!s.ResolveConfirm(0x40u, 0u, 0u).has_value());
}

// Review Focus #3: snapshot is frozen across navigation and confirm until the next SnapshotForSelect.
void FrozenSnapshotDuringSelect() {
  TwoRowState s;
  std::vector<StageRowEntry> source = AllThree();
  s.SnapshotForSelect(source);
  source.clear();  // external mutation must have zero effect

  CHECK(s.entries().size() == 3u);
  CHECK((s.BuildRow1Ids() == std::vector<uint8_t>{0x7Eu, 0x40u, 0x43u, 0x44u}));
  CHECK(s.HandleUpDown(0xFFu, 1).kind == UpDownActionKind::kSwitchToDoa2uRow);
  CHECK(s.HandleUpDown(0x40u, 1).next_stage_id == 0x41u);
  CHECK(s.ResolveConfirm(0x7Eu, 2u, 0u) == 0x44u);
  CHECK(s.ResolveConfirm(0x44u, 0u, 0u) == 0x44u);
  CHECK(s.entries().size() == 3u);

  // Only the next SnapshotForSelect replaces the frozen row.
  s.SnapshotForSelect({{kVirtualNewZackIsland, "new_zack_island"}});
  CHECK(s.entries().size() == 1u);
  CHECK((s.BuildRow1Ids() == std::vector<uint8_t>{0x7Eu, 0x43u}));
  CHECK(!s.ResolveConfirm(0x44u, 0u, 0u).has_value());
}

// Review Focus #5: re-entry normalization and Tatami restore when a base stage is absent from the new snapshot.
void SelectReentryNormalization() {
  TwoRowState s;
  s.SnapshotForSelect(AllThree());

  auto d = s.OnSelectEnter(0x42u);
  CHECK(d.row == Row::kDoa2u && d.normalized_stage_id == 0x40u && !d.restore_tatami && s.active_row() == Row::kDoa2u);

  d = s.OnSelectEnter(0x41u);
  CHECK(d.row == Row::kDoa2u && d.normalized_stage_id == 0x40u && !d.restore_tatami && s.active_row() == Row::kDoa2u);

  d = s.OnSelectEnter(0x44u);
  CHECK(d.row == Row::kDoa2u && d.normalized_stage_id == 0x44u && !d.restore_tatami && s.active_row() == Row::kDoa2u);

  d = s.OnSelectEnter(0x7Eu);
  CHECK(d.row == Row::kDoa2u && d.normalized_stage_id == 0x7Eu && !d.restore_tatami && s.active_row() == Row::kDoa2u);

  d = s.OnSelectEnter(0x14u);
  CHECK(d.row == Row::kRetail && d.normalized_stage_id == 0x14u && !d.restore_tatami && s.active_row() == Row::kRetail);

  // Partial snapshot missing aquarium.
  s.SnapshotForSelect({{kVirtualFrozenPeaksUpper, "frozen_peaks"}});
  d = s.OnSelectEnter(0x44u);
  CHECK(d.row == Row::kRetail && d.normalized_stage_id == 0xFFu && d.restore_tatami && s.active_row() == Row::kRetail);

  // Empty snapshot (non-importer joined between bouts).
  s.SnapshotForSelect({});
  for (uint8_t prev : {uint8_t(0x42u), uint8_t(0x44u), uint8_t(0x7Eu)}) {
    d = s.OnSelectEnter(prev);
    CHECK(d.row == Row::kRetail && d.normalized_stage_id == 0xFFu && d.restore_tatami &&
          s.active_row() == Row::kRetail);
  }
}

}  // namespace

int main() {
  UpDownNavigation();
  RandomConfirm();
  FrozenSnapshotDuringSelect();
  SelectReentryNormalization();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
