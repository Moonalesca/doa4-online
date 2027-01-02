#include "doa4_jukebox_runtime.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

#ifdef DOA4_JUKEBOX_HOST_TEST
namespace rex::apu {
class IAudioSystem {
 public:
  virtual ~IAudioSystem() = default;
  virtual void SetHostMixCallback(
      std::function<bool(std::span<float, doa4::jukebox::kPlayerPlanarFrameSamples>)>) = 0;
};
}  // namespace rex::apu
#define REXLOG_INFO(...) ((void)0)
#define REXLOG_WARN(...) ((void)0)
#define REXCVAR_GET(name) (false)
#else
#include <rex/apu/audio_system.h>
#include <rex/logging/log_category.h>

#include "doa4_sdk.h"

REXCVAR_DECLARE(bool, doa4_mute_music);
REXCVAR_DECLARE(bool, doa4_streamer_mode);
#endif
#include "doa4_streamer_mode.h"
#include "doa4_utf8.h"

namespace doa4::jukebox {

namespace fs = std::filesystem;

namespace {

std::mutex g_runtime_mu;
Runtime* g_active_runtime = nullptr;
std::function<void()> g_open_ui_cb;
std::atomic<bool> g_host_track_active{false};
std::atomic<float> g_guest_bgm_vol{0.8f};
std::atomic<bool> g_music_muted{false};

std::mutex g_settings_row_mu;
SettingsRowState g_settings_row{};
std::function<void(bool)> g_settings_row_vis_cb;

constexpr size_t kMenuSfxQueueCap = 4u;
constexpr int64_t kMenuSfxMaxAgeMs = 250;
constexpr int64_t kMenuSfxDedupeMs = 16;

struct QueuedMenuSfx {
  MenuSfx kind = MenuSfx::kNone;
  int64_t queued_ms = 0;
};

std::mutex g_menu_sfx_mu;
std::array<QueuedMenuSfx, kMenuSfxQueueCap> g_menu_sfx_ring{};
size_t g_menu_sfx_head = 0;
size_t g_menu_sfx_size = 0;
MenuSfx g_menu_sfx_last_kind = MenuSfx::kNone;
int64_t g_menu_sfx_last_ms = 0;
std::atomic<uint32_t> g_menu_sfx_pending{0u};

int64_t SettingsNowMs() noexcept {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void OnPlayerActiveChanged(bool active) noexcept {
  g_host_track_active.store(active, std::memory_order_release);
}

float SanitizeVolume(float vol) noexcept {
  if (!std::isfinite(vol) || vol < 0.0f) return 0.0f;
  return std::min(vol, 4.0f);
}

const SlotConfig* EffectiveMenuSlot(const Config& cfg, MenuZone zone) noexcept {
  if (zone == MenuZone::kOnlineLobby) {
    return nullptr;  // Online lobbies always preserve retail audio.
  }
  if (zone == MenuZone::kCharSelect && cfg.char_select_slot.mode != SlotMode::kDefault) {
    return &cfg.char_select_slot;
  }
  if (zone == MenuZone::kOnlineMenu && cfg.online_slot.mode != SlotMode::kDefault) {
    return &cfg.online_slot;
  }
  return &cfg.menu_slot;
}

bool MenuSlotsEquivalent(const SlotConfig* a, const SlotConfig* b) noexcept {
  if (a == b) return true;
  if (!a) return b->mode == SlotMode::kDefault;
  if (!b) return a->mode == SlotMode::kDefault;
  if (a->mode != b->mode) return false;
  if (a->mode == SlotMode::kDefault) return true;
  if (a->mode == SlotMode::kPinned) return a->track_id == b->track_id;
  return false;  // Separate playlist slots intentionally advance on transition.
}

}  // namespace

Runtime::~Runtime() {
  Shutdown();
}

void Runtime::Initialize(const fs::path& game_root, const fs::path& user_data,
                         rex::apu::IAudioSystem* audio) {
  Shutdown();

  {
    std::lock_guard<std::mutex> lk(mu_);
    game_root_ = game_root;
    user_data_ = user_data;
    config_path_ = user_data_.empty() ? fs::path{} : (user_data_ / "jukebox" / "config.json");
    catalog_.Load(game_root_, user_data_);
    config_ = config_path_.empty() ? DefaultConfig() : LoadConfig(config_path_);
    engine_.ResetShuffle();
    preview_active_ = false;
    streamer_mode_ = REXCVAR_GET(doa4_streamer_mode);
    has_last_guest_ctx_ = false;
    last_guest_ctx_ = PlayContext{};
    now_playing_.reset();
    play_seq_ = 0u;
    swapping_games_.fill(false);
    audio_ = audio;
    initialized_ = true;
  }

  g_music_muted.store(REXCVAR_GET(doa4_mute_music), std::memory_order_relaxed);
  player_.SetGuestBgmVolume(g_guest_bgm_vol.load(std::memory_order_relaxed));
  player_.SetMuted(g_music_muted.load(std::memory_order_relaxed));
  player_.SetActiveChangedCallback(&OnPlayerActiveChanged);
  player_.Start();

  if (audio_) {
    audio_->SetHostMixCallback([this](std::span<float, kPlayerPlanarFrameSamples> planar) -> bool {
      player_.SetGuestBgmVolume(g_guest_bgm_vol.load(std::memory_order_relaxed));
      player_.SetMuted(g_music_muted.load(std::memory_order_relaxed));
      return player_.MixIntoPlanar(planar);
    });
  }

  REXLOG_INFO("[doa4][JUKEBOX] runtime initialized (DOA4={} DOA2U={} DOA3={} DOAX2={})",
              catalog_.ImportedCount(Game::kDoa4), catalog_.ImportedCount(Game::kDoa2u),
              catalog_.ImportedCount(Game::kDoa3), catalog_.ImportedCount(Game::kDoaX2));
}

void Runtime::Shutdown() {
  rex::apu::IAudioSystem* audio_to_clear = nullptr;
  {
    std::lock_guard<std::mutex> lk(mu_);
    if (!initialized_ && !audio_) return;
    audio_to_clear = audio_;
    audio_ = nullptr;
    initialized_ = false;
  }

  // Must wait for any in-flight AudioSystem mixing-thread callback BEFORE destroying player state.
  if (audio_to_clear) {
    audio_to_clear->SetHostMixCallback(nullptr);
  }
  player_.Shutdown();
  player_.SetActiveChangedCallback(nullptr);
  g_host_track_active.store(false, std::memory_order_release);

  std::lock_guard<std::mutex> lk(mu_);
  preview_active_ = false;
  has_last_guest_ctx_ = false;
  now_playing_.reset();
}

void Runtime::SetGuestBgmVolume(float vol) noexcept {
  const float clean = SanitizeVolume(vol);
  g_guest_bgm_vol.store(clean, std::memory_order_relaxed);
  player_.SetGuestBgmVolume(clean);
}

void Runtime::SetMusicMuted(bool muted) noexcept {
  g_music_muted.store(muted, std::memory_order_relaxed);
  player_.SetMuted(muted);
}

void Runtime::SetStreamerMode(bool enabled) {
  std::unique_lock<std::mutex> lk(mu_);
  streamer_mode_ = enabled;
  if (!initialized_ || !enabled) return;
  if (!now_playing_ || !doa4::streamer_mode::IsBlockedJukeboxTrackId(now_playing_->track_id)) {
    return;
  }
  preview_active_ = false;
  if (has_last_guest_ctx_) {
    PlayContext ctx = last_guest_ctx_;
    ctx.preview_active = false;
    ctx.streamer_mode = true;
    const Resolution res = engine_.Resolve(ctx, config_, catalog_, ++rng_step_);
    ApplyResolutionLocked(res, false, lk);
    return;
  }
  ++play_seq_;
  now_playing_.reset();
  lk.unlock();
  player_.Stop(false);
}

bool Runtime::IsStreamerMode() const noexcept {
  std::lock_guard<std::mutex> lk(mu_);
  return streamer_mode_;
}

bool Runtime::IsGameSwappingLocked(Game game) const noexcept {
  const size_t idx = static_cast<size_t>(game);
  return idx < swapping_games_.size() && swapping_games_[idx];
}

void Runtime::OnTrackOpenFailed(uint64_t seq) {
  std::lock_guard<std::mutex> lk(mu_);
  if (play_seq_ == seq) {
    now_playing_.reset();
    preview_active_ = false;
  }
}

void Runtime::ApplyResolutionLocked(const Resolution& res, bool is_preview,
                                    std::unique_lock<std::mutex>& lk) {
  if (res.action == Resolution::Action::kIgnorePreview) {
    return;
  }
  if (res.action != Resolution::Action::kPlayHostTrack) {
    ++play_seq_;
    now_playing_.reset();
    lk.unlock();
    player_.Stop(false);
    return;
  }

  const TrackInfo* track = catalog_.FindById(res.track_id);
  if (!track || !track->available || IsGameSwappingLocked(track->game)) {
    ++play_seq_;
    now_playing_.reset();
    lk.unlock();
    player_.Stop(false);
    return;
  }

  TrackInfo copy = *track;
  fs::path root = game_root_;
  const uint64_t seq = ++play_seq_;
  const double dur_sec = (copy.sample_rate > 0u && copy.total_frames > 0u)
                             ? static_cast<double>(copy.total_frames) /
                                   static_cast<double>(copy.sample_rate)
                             : 0.0;
  now_playing_ =
      NowPlayingInfo{copy.id, copy.title, copy.subtitle, copy.game, is_preview, 0.0, dur_sec};
  lk.unlock();

  if (!player_.Play(copy, root, [this, seq] { OnTrackOpenFailed(seq); })) {
    OnTrackOpenFailed(seq);
  }
}

void Runtime::OnGuestPlayBgm(uint32_t cue_id, uint8_t game_mode, uint8_t stage_id,
                             bool rtm_active, MenuZone menu_zone) {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_) return;
  last_guest_ctx_ = PlayContext{cue_id, game_mode, stage_id, rtm_active, false, menu_zone};
  has_last_guest_ctx_ = true;

  PlayContext ctx = last_guest_ctx_;
  ctx.preview_active = preview_active_;
  ctx.streamer_mode = streamer_mode_;
  const Resolution res = engine_.Resolve(ctx, config_, catalog_, ++rng_step_);
  ApplyResolutionLocked(res, false, lk);
}

void Runtime::OnGuestMenuZoneChanged(MenuZone menu_zone) {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_ || preview_active_) return;
  if (!has_last_guest_ctx_) {
    const SlotConfig* next_slot = EffectiveMenuSlot(config_, menu_zone);
    if (!next_slot || next_slot == &config_.menu_slot) return;
    last_guest_ctx_ = PlayContext{kCueMainMenu, 0u, 0u, false, false, menu_zone};
    has_last_guest_ctx_ = true;
  } else {
    if (last_guest_ctx_.cue_id != kCueMainMenu || last_guest_ctx_.menu_zone == menu_zone) {
      return;
    }
    const MenuZone prev_zone = last_guest_ctx_.menu_zone;
    last_guest_ctx_.menu_zone = menu_zone;
    if (MenuSlotsEquivalent(EffectiveMenuSlot(config_, prev_zone),
                            EffectiveMenuSlot(config_, menu_zone))) {
      return;
    }
  }

  PlayContext ctx = last_guest_ctx_;
  ctx.preview_active = false;
  ctx.streamer_mode = streamer_mode_;
  const Resolution res = engine_.Resolve(ctx, config_, catalog_, ++rng_step_);
  ApplyResolutionLocked(res, false, lk);
}

void Runtime::OnGuestStopBgm(bool fade_out) {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_ || preview_active_) return;
  ++play_seq_;
  now_playing_.reset();
  lk.unlock();
  player_.Stop(fade_out);
}

void Runtime::OnGuestMovieStart() {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_) return;
  preview_active_ = false;
  ++play_seq_;
  now_playing_.reset();
  lk.unlock();
  player_.Stop(false);
}

bool Runtime::StartPreview(std::string_view track_id) {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_) return false;
  const TrackInfo* track = catalog_.FindById(track_id);
  if (!track || !track->available || IsGameSwappingLocked(track->game)) return false;
  if (streamer_mode_ && doa4::streamer_mode::IsBlockedJukeboxTrackId(track->id)) return false;

  TrackInfo copy = *track;
  fs::path root = game_root_;
  preview_active_ = true;
  const uint64_t seq = ++play_seq_;
  const double dur_sec = (copy.sample_rate > 0u && copy.total_frames > 0u)
                             ? static_cast<double>(copy.total_frames) /
                                   static_cast<double>(copy.sample_rate)
                             : 0.0;
  now_playing_ = NowPlayingInfo{copy.id, copy.title, copy.subtitle, copy.game, true, 0.0, dur_sec};
  lk.unlock();

  if (!player_.Play(copy, root, [this, seq] { OnTrackOpenFailed(seq); })) {
    OnTrackOpenFailed(seq);
    return false;
  }
  return true;
}

void Runtime::StopPreviewAndRestoreMenu(bool force_restore) {
  std::unique_lock<std::mutex> lk(mu_);
  if (!initialized_) return;
  const bool was_preview = preview_active_;
  const bool restore_menu =
      !was_preview && force_restore && has_last_guest_ctx_ &&
      last_guest_ctx_.cue_id == kCueMainMenu;
  if (!was_preview && !restore_menu) return;
  preview_active_ = false;
  if (has_last_guest_ctx_) {
    PlayContext ctx = last_guest_ctx_;
    ctx.preview_active = false;
    ctx.streamer_mode = streamer_mode_;
    const Resolution res = engine_.Resolve(ctx, config_, catalog_, ++rng_step_);
    ApplyResolutionLocked(res, false, lk);
    return;
  }
  ++play_seq_;
  now_playing_.reset();
  lk.unlock();
  player_.Stop(true);
}

void Runtime::ReleaseFilesForGame(Game game) {
  player_.ReleaseFilesForGame(game);
  std::lock_guard<std::mutex> lk(mu_);
  if (now_playing_ && (game == Game::kCount || now_playing_->game == game)) {
    ++play_seq_;
    now_playing_.reset();
    preview_active_ = false;
  }
}

void Runtime::BeginGameSwap(Game game) {
  {
    std::lock_guard<std::mutex> lk(mu_);
    if (game == Game::kCount) {
      swapping_games_.fill(true);
    } else {
      const size_t idx = static_cast<size_t>(game);
      if (idx < swapping_games_.size()) swapping_games_[idx] = true;
    }
    if (now_playing_ && (game == Game::kCount || now_playing_->game == game)) {
      ++play_seq_;
      now_playing_.reset();
      preview_active_ = false;
    }
  }
  player_.BeginGameSwap(game);
}

void Runtime::EndGameSwap(Game game) {
  player_.EndGameSwap(game);
  std::lock_guard<std::mutex> lk(mu_);
  if (game == Game::kCount) {
    swapping_games_.fill(false);
  } else {
    const size_t idx = static_cast<size_t>(game);
    if (idx < swapping_games_.size()) swapping_games_[idx] = false;
  }
}

void Runtime::ReloadCatalog() {
  std::lock_guard<std::mutex> lk(mu_);
  if (!initialized_) return;
  catalog_.Load(game_root_, user_data_);
  REXLOG_INFO("[doa4][JUKEBOX] catalog reloaded (DOA4={} DOA2U={} DOA3={} DOAX2={})",
              catalog_.ImportedCount(Game::kDoa4), catalog_.ImportedCount(Game::kDoa2u),
              catalog_.ImportedCount(Game::kDoa3), catalog_.ImportedCount(Game::kDoaX2));
}

Config Runtime::GetConfig() const {
  std::lock_guard<std::mutex> lk(mu_);
  return config_;
}

bool Runtime::UpdateConfig(const Config& cfg, bool save_to_disk) {
  fs::path path_copy;
  {
    std::lock_guard<std::mutex> lk(mu_);
    config_ = cfg;
    path_copy = config_path_;
  }
  if (!save_to_disk || path_copy.empty()) return true;
  if (!SaveConfig(path_copy, cfg)) {
    REXLOG_WARN("[doa4][JUKEBOX] failed to save config to {}", doa4::Utf8(path_copy));
    return false;
  }
  return true;
}

std::vector<TrackInfo> Runtime::GetCatalogTracks(Game game) const {
  std::lock_guard<std::mutex> lk(mu_);
  const auto span = catalog_.TracksFor(game);
  return std::vector<TrackInfo>(span.begin(), span.end());
}

std::vector<TrackInfo> Runtime::GetAllCatalogTracks() const {
  std::lock_guard<std::mutex> lk(mu_);
  return catalog_.AllTracks();
}

size_t Runtime::ImportedCount(Game game) const {
  std::lock_guard<std::mutex> lk(mu_);
  return catalog_.ImportedCount(game);
}

std::optional<NowPlayingInfo> Runtime::NowPlaying() const {
  std::optional<NowPlayingInfo> out;
  {
    std::lock_guard<std::mutex> lk(mu_);
    out = now_playing_;
  }
  if (out) {
    const PlaybackTiming timing = player_.GetTiming();
    if (timing.active) {
      out->position_sec = timing.position_sec;
      if (timing.duration_sec > 0.0) {
        out->duration_sec = timing.duration_sec;
      }
    }
  }
  return out;
}

std::filesystem::path Runtime::UserDataDir() const {
  std::lock_guard<std::mutex> lk(mu_);
  return user_data_;
}

void SetActiveRuntime(Runtime* runtime) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  g_active_runtime = runtime;
  if (!runtime) {
    g_host_track_active.store(false, std::memory_order_release);
  }
}

void SetOpenUiCallback(std::function<void()> cb) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  g_open_ui_cb = std::move(cb);
}

void RequestOpenUi() {
  std::function<void()> cb;
  {
    std::lock_guard<std::mutex> lk(g_runtime_mu);
    cb = g_open_ui_cb;
  }
  if (cb) cb();
}

bool IsHostTrackActive() noexcept {
  return g_host_track_active.load(std::memory_order_acquire);
}

void SetGuestBgmVolume(float vol) noexcept {
  g_guest_bgm_vol.store(SanitizeVolume(vol), std::memory_order_relaxed);
}

void SetMusicMuted(bool muted) noexcept {
  g_music_muted.store(muted, std::memory_order_relaxed);
}

void SetStreamerMode(bool enabled) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  if (g_active_runtime) {
    g_active_runtime->SetStreamerMode(enabled);
  }
}

void OnGuestPlayBgm(uint32_t cue_id, uint8_t game_mode, uint8_t stage_id, bool rtm_active,
                    MenuZone menu_zone) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  if (g_active_runtime) {
    g_active_runtime->OnGuestPlayBgm(cue_id, game_mode, stage_id, rtm_active, menu_zone);
  }
}

void OnGuestMenuZoneChanged(MenuZone menu_zone) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  if (g_active_runtime) {
    g_active_runtime->OnGuestMenuZoneChanged(menu_zone);
  }
}

void OnGuestStopBgm(bool fade_out) {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  if (g_active_runtime) {
    g_active_runtime->OnGuestStopBgm(fade_out);
  }
}

void OnGuestMovieStart() {
  std::lock_guard<std::mutex> lk(g_runtime_mu);
  if (g_active_runtime) {
    g_active_runtime->OnGuestMovieStart();
  }
}

void SetSettingsRowVisibilityCallback(std::function<void(bool visible)> cb) {
  std::lock_guard<std::mutex> lk(g_settings_row_mu);
  g_settings_row_vis_cb = std::move(cb);
}

void PublishSettingsRowState(float page_alpha, bool selected, float pulse) noexcept {
  std::function<void(bool)> cb;
  {
    std::lock_guard<std::mutex> lk(g_settings_row_mu);
    const bool was_visible = g_settings_row.visible;
    g_settings_row.visible = true;
    g_settings_row.selected = selected;
    g_settings_row.page_alpha = std::clamp(page_alpha, 0.0f, 1.0f);
    g_settings_row.pulse = pulse;
    g_settings_row.updated_ms = SettingsNowMs();
    if (!was_visible && g_settings_row_vis_cb) {
      cb = g_settings_row_vis_cb;
    }
  }
  if (cb) cb(true);
}

void HideSettingsRow() noexcept {
  std::function<void(bool)> cb;
  {
    std::lock_guard<std::mutex> lk(g_settings_row_mu);
    if (!g_settings_row.visible) return;
    g_settings_row.visible = false;
    g_settings_row.page_alpha = 0.0f;
    if (g_settings_row_vis_cb) {
      cb = g_settings_row_vis_cb;
    }
  }
  if (cb) cb(false);
}

SettingsRowState SnapshotSettingsRowState() noexcept {
  std::lock_guard<std::mutex> lk(g_settings_row_mu);
  return g_settings_row;
}

void QueueMenuSfx(MenuSfx sfx) noexcept {
  if (sfx == MenuSfx::kNone) return;
  const int64_t now_ms = SettingsNowMs();
  std::lock_guard<std::mutex> lk(g_menu_sfx_mu);
  if (sfx == g_menu_sfx_last_kind && (now_ms - g_menu_sfx_last_ms) < kMenuSfxDedupeMs) {
    return;
  }
  g_menu_sfx_last_kind = sfx;
  g_menu_sfx_last_ms = now_ms;
  if (g_menu_sfx_size == kMenuSfxQueueCap) {
    g_menu_sfx_head = (g_menu_sfx_head + 1u) % kMenuSfxQueueCap;
    --g_menu_sfx_size;
  }
  const size_t tail = (g_menu_sfx_head + g_menu_sfx_size) % kMenuSfxQueueCap;
  g_menu_sfx_ring[tail] = QueuedMenuSfx{sfx, now_ms};
  ++g_menu_sfx_size;
  g_menu_sfx_pending.store(static_cast<uint32_t>(g_menu_sfx_size), std::memory_order_release);
}

void ClearPendingMenuSfx() noexcept {
  std::lock_guard<std::mutex> lk(g_menu_sfx_mu);
  g_menu_sfx_head = 0;
  g_menu_sfx_size = 0;
  g_menu_sfx_last_kind = MenuSfx::kNone;
  g_menu_sfx_last_ms = 0;
  g_menu_sfx_pending.store(0u, std::memory_order_release);
}

MenuSfx PopPendingMenuSfx() noexcept {
  if (g_menu_sfx_pending.load(std::memory_order_acquire) == 0u) {
    return MenuSfx::kNone;
  }
  const int64_t now_ms = SettingsNowMs();
  std::lock_guard<std::mutex> lk(g_menu_sfx_mu);
  while (g_menu_sfx_size > 0u) {
    const QueuedMenuSfx entry = g_menu_sfx_ring[g_menu_sfx_head];
    g_menu_sfx_head = (g_menu_sfx_head + 1u) % kMenuSfxQueueCap;
    --g_menu_sfx_size;
    if ((now_ms - entry.queued_ms) <= kMenuSfxMaxAgeMs) {
      g_menu_sfx_pending.store(static_cast<uint32_t>(g_menu_sfx_size), std::memory_order_release);
      return entry.kind;
    }
  }
  g_menu_sfx_pending.store(0u, std::memory_order_release);
  return MenuSfx::kNone;
}

}  // namespace doa4::jukebox
