#include "doa4_jukebox_rules.h"

#include <algorithm>
#include <cstddef>
#include <unordered_set>

#include "doa4_streamer_mode.h"

namespace doa4::jukebox {

namespace {

uint64_t SplitMix64(uint64_t& state) {
  state += 0x9E3779B97F4A7C15ULL;
  uint64_t z = state;
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}

bool IsSparringContext(const PlayContext& ctx) {
  return ctx.game_mode == 9u || ctx.game_mode == 10u || ctx.game_mode == 0x1Bu ||
         ctx.cue_id == kCueSparring;
}

Resolution ResolveTrackResult(const TrackInfo* track, const PlayContext& ctx) {
  if (!track || !track->available) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  if (ctx.streamer_mode && doa4::streamer_mode::IsBlockedJukeboxTrackId(track->id)) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  if (MatchesDoa4Cue(*track, ctx.cue_id)) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  return {Resolution::Action::kPlayHostTrack, track->id};
}

}  // namespace

void PlaylistEngine::ResetShuffle() {
  shuffle_bag_.clear();
  shuffle_pool_snapshot_.clear();
  last_played_id_.clear();
}

Resolution PlaylistEngine::Resolve(const PlayContext& ctx, const Config& cfg,
                                   const Catalog& catalog, uint64_t rng_seed_step) {
  // 1. Jukebox live preview active: ignore stray retail BGM requests.
  if (ctx.preview_active) {
    return {Resolution::Action::kIgnorePreview, {}};
  }

  // 2. Story cutscenes / RTM scripts always preserve retail audio.
  if (ctx.rtm_active) {
    return {Resolution::Action::kKeepRetail, {}};
  }

  // 3. Main Menu / Settings / Character Select / DOA Online menus (lobbies always keep retail).
  if (ctx.cue_id == kCueMainMenu) {
    if (ctx.menu_zone == MenuZone::kOnlineLobby) {
      return {Resolution::Action::kKeepRetail, {}};
    }
    if (ctx.menu_zone == MenuZone::kCharSelect &&
        cfg.char_select_slot.mode != SlotMode::kDefault) {
      return ResolveSlot(cfg.char_select_slot, ctx, cfg, catalog, rng_seed_step);
    }
    if (ctx.menu_zone == MenuZone::kOnlineMenu && cfg.online_slot.mode != SlotMode::kDefault) {
      return ResolveSlot(cfg.online_slot, ctx, cfg, catalog, rng_seed_step);
    }
    return ResolveSlot(cfg.menu_slot, ctx, cfg, catalog, rng_seed_step);
  }

  // 4. Zack's Shop always keeps retail audio (even if a stale sparring game_mode is set).
  if (ctx.cue_id == kCueShop) {
    return {Resolution::Action::kKeepRetail, {}};
  }

  // 5. Sparring / Training (with Nassau Station / Halo exception on stage 0x13 mode 0x0A).
  if (IsSparringContext(ctx)) {
    if (ctx.stage_id == kStageHaloNassau && ctx.game_mode == 0x0Au && cfg.keep_halo_stage) {
      return {Resolution::Action::kKeepRetail, {}};
    }
    return ResolveSlot(cfg.sparring_slot, ctx, cfg, catalog, rng_seed_step);
  }

  // 6. Story / Time Attack.
  if (ctx.game_mode == kModeStory || ctx.game_mode == kModeTimeAttack) {
    if (cfg.story_time_attack_mode == StoryMode::kRetail) {
      return {Resolution::Action::kKeepRetail, {}};
    }
    if (ctx.stage_id == kStageCrashClub && cfg.keep_crash_club) {
      return {Resolution::Action::kKeepRetail, {}};
    }
    if (ctx.stage_id == kStageHaloNassau && cfg.keep_halo_stage) {
      return {Resolution::Action::kKeepRetail, {}};
    }
    return DrawFromPlaylist(ctx, cfg, catalog, rng_seed_step);
  }

  // 7. Versus / DOA Online / Survival / Team Battle / Watch / Replays.
  if (ctx.stage_id == kStageCrashClub && cfg.keep_crash_club) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  if (ctx.stage_id == kStageHaloNassau && cfg.keep_halo_stage) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  if (cfg.versus_mode == VersusMode::kRetail) {
    return {Resolution::Action::kKeepRetail, {}};
  }
  return DrawFromPlaylist(ctx, cfg, catalog, rng_seed_step);
}

Resolution PlaylistEngine::ResolveSlot(const SlotConfig& slot, const PlayContext& ctx,
                                       const Config& cfg, const Catalog& catalog,
                                       uint64_t rng_seed_step) {
  switch (slot.mode) {
    case SlotMode::kDefault:
      return {Resolution::Action::kKeepRetail, {}};
    case SlotMode::kPlaylist:
      return DrawFromPlaylist(ctx, cfg, catalog, rng_seed_step);
    case SlotMode::kPinned: {
      if (slot.track_id.empty()) return {Resolution::Action::kKeepRetail, {}};
      return ResolveTrackResult(catalog.FindById(slot.track_id), ctx);
    }
  }
  return {Resolution::Action::kKeepRetail, {}};
}

Resolution PlaylistEngine::DrawFromPlaylist(const PlayContext& ctx, const Config& cfg,
                                            const Catalog& catalog, uint64_t rng_seed_step) {
  std::vector<const TrackInfo*> pool;
  for (const TrackInfo& t : catalog.AllTracks()) {
    if (ctx.streamer_mode && doa4::streamer_mode::IsBlockedJukeboxTrackId(t.id)) {
      continue;
    }
    if (t.available && IsTrackEnabled(cfg, t)) {
      pool.push_back(&t);
    }
  }
  if (pool.empty()) {
    shuffle_bag_.clear();
    shuffle_pool_snapshot_.clear();
    return {Resolution::Action::kKeepRetail, {}};
  }

  const TrackInfo* chosen = (cfg.play_order == PlayOrder::kShuffle)
                                ? DrawShuffle(pool, rng_seed_step)
                                : DrawInOrder(pool);
  return ResolveTrackResult(chosen, ctx);
}

const TrackInfo* PlaylistEngine::DrawInOrder(const std::vector<const TrackInfo*>& pool) {
  const size_t idx = order_cursor_ % pool.size();
  order_cursor_ = (idx + 1) % pool.size();
  const TrackInfo* chosen = pool[idx];
  last_played_id_ = chosen->id;
  return chosen;
}

const TrackInfo* PlaylistEngine::DrawShuffle(const std::vector<const TrackInfo*>& pool,
                                             uint64_t rng_seed_step) {
  std::vector<std::string> sorted_ids;
  sorted_ids.reserve(pool.size());
  for (const TrackInfo* t : pool) sorted_ids.push_back(t->id);
  std::sort(sorted_ids.begin(), sorted_ids.end());

  uint64_t rng_state = rng_seed_step ^ ((++shuffle_counter_) * 0xD1B54A32D192ED03ULL);

  if (sorted_ids != shuffle_pool_snapshot_) {
    std::unordered_set<std::string> active_set(sorted_ids.begin(), sorted_ids.end());
    std::unordered_set<std::string> prev_set(shuffle_pool_snapshot_.begin(),
                                             shuffle_pool_snapshot_.end());

    // Keep unplayed tracks that are still active (and deduplicate defensively).
    std::vector<std::string> kept;
    kept.reserve(shuffle_bag_.size());
    std::unordered_set<std::string> in_bag;
    for (const std::string& id : shuffle_bag_) {
      if (active_set.contains(id) && in_bag.insert(id).second) {
        kept.push_back(id);
      }
    }

    // Insert newly added tracks at random positions without re-adding already-played tracks.
    for (const std::string& id : sorted_ids) {
      if (!prev_set.contains(id) && !in_bag.contains(id)) {
        const size_t pos = static_cast<size_t>(SplitMix64(rng_state) % (kept.size() + 1));
        kept.insert(kept.begin() + static_cast<ptrdiff_t>(pos), id);
        in_bag.insert(id);
      }
    }

    shuffle_bag_ = std::move(kept);
    shuffle_pool_snapshot_ = std::move(sorted_ids);
  }

  if (shuffle_bag_.empty()) {
    shuffle_bag_.reserve(pool.size());
    for (const TrackInfo* t : pool) shuffle_bag_.push_back(t->id);

    for (size_t i = shuffle_bag_.size() - 1; i > 0; --i) {
      const size_t j = static_cast<size_t>(SplitMix64(rng_state) % (i + 1));
      std::swap(shuffle_bag_[i], shuffle_bag_[j]);
    }

    // Pop is from back(): ensure the first track of the new bag does not repeat last_played_id_.
    if (shuffle_bag_.size() >= 2 && shuffle_bag_.back() == last_played_id_) {
      const size_t swap_idx =
          static_cast<size_t>(SplitMix64(rng_state) % (shuffle_bag_.size() - 1));
      std::swap(shuffle_bag_.back(), shuffle_bag_[swap_idx]);
    }
  }

  const std::string chosen_id = std::move(shuffle_bag_.back());
  shuffle_bag_.pop_back();
  last_played_id_ = chosen_id;

  for (const TrackInfo* t : pool) {
    if (t->id == chosen_id) return t;
  }
  return nullptr;
}

}  // namespace doa4::jukebox
