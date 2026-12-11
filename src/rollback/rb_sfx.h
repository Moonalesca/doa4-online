// Pure host-side rollback one-shot SFX journal & reconciler (M3.2, Option A).
// Records one-shot SFX (sub_82543A40) played on unconfirmed fight frames along with the guest voice handle returned
// by sub_82543A40, deduplicates already-playing sounds during rollback re-simulation while restoring their original
// voice handle in r3, lets newly discovered sounds play, and reports exact phantom voice handles to cancel at re-sim
// end via sub_8277B888(voice_pool, handle, 1, 3).
// Standard C++20 only (no SDK, no Windows): compiled only into dead_or_alive_4_rb and host-tested by rb_sfx_host_test.
#pragma once

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <vector>

namespace doa4::rb::sfx {

struct SfxStats {
  uint64_t played_live = 0;
  uint64_t deduped = 0;
  uint64_t played_resim = 0;
  uint64_t cancelled = 0;
  bool operator==(const SfxStats&) const = default;
};

class SfxJournal {
 public:
  static constexpr size_t kMaxEntries = 256;

  // Called before __imp__sub_82543A40 during an active online rollback fight.
  // Returns the original voice handle if deduplicated during re-sim (caller skips __imp__ and restores ctx.r3),
  // or std::nullopt if the caller must play the sound and then call RecordPlayed().
  std::optional<int32_t> TryDedup(uint32_t frame, uint32_t sound_id);

  // Called after __imp__sub_82543A40 returns `handle` (ignored when handle < 0, i.e., voice failed to start).
  void RecordPlayed(uint32_t frame, uint32_t sound_id, int32_t handle);

  // Called when a rollback loads target_frame: moves unconfirmed entries >= target_frame into the previous-timeline
  // pool (merging if a nested BeginResim occurs before EndResim) and enters re-sim mode.
  void BeginResim(uint32_t target_frame);

  // Called when rollback re-simulation finishes: returns each remaining phantom voice handle from the previous
  // timeline so CancelPhantomSfx can stop that exact voice instance without affecting any other active voice.
  std::vector<int32_t> EndResim();

  // Drops live entries with frame <= confirmed_frame.
  void PruneConfirmed(int32_t confirmed_frame);

  // Clears live/pending entries and exits re-sim mode while preserving cumulative session stats.
  void ClearEntries();

  // Clears all entries, re-sim state, and stats (called at session start).
  void Reset();

  SfxStats Stats() const;
  size_t LiveCount() const;

 private:
  struct Entry {
    uint32_t frame = 0;
    uint32_t sound_id = 0;
    int32_t handle = -1;
  };
  struct PrevEntry {
    uint32_t sound_id = 0;
    int32_t handle = -1;
  };
  void PushLiveLocked(uint32_t frame, uint32_t sound_id, int32_t handle);

  mutable std::mutex mu_;
  std::vector<Entry> live_entries_;
  bool resim_active_ = false;
  std::vector<PrevEntry> prev_entries_;
  SfxStats stats_;
};

SfxJournal& TheSfx();

}  // namespace doa4::rb::sfx
