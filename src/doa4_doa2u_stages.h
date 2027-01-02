// Custom DOA2U stage AFS overlay loader, dedicated Stage Select slots,
// D2UC sloped/wall collision hook, and outdoor sky/lighting env override.
//
// The stages of the set that the player imported (doa4_doa2u_stage_library.h) are mounted
// into unused `stg.afs` placeholder slots and appended to Stage Select so
// vanilla Tatami stays untouched and all DOA2U stages can be switched in-game.
// Each stage has a `motion.bin`, its number tables (doa4_doa2u_stage_tables.h);
// a stage without a good one is not listed. DOA4's own music plays on these stages.
//
// For a self-built game: when `<exe_dir>/custom_stages/slots/<name>/` with
// `stage.tp` + `stage_dat.bin` (or `stage_AQU.tp` + `sAQU_dat.bin`) and `motion.bin` gives
// any stage, those folders are used instead of the set.
// Stage files directly in `custom_stages/` are not used.

#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <vector>

#include <rex/filesystem/file_system.h>
#include <rex/ppc/context.h>

#include "doa4_doa2u_stage_ids.h"
#include "doa4_doa2u_stage_library.h"
#include "doa4_doa2u_stage_rollback.h"

namespace doa4::doa2u_stages {

// Offline only: doa4_doa2u_stage_gate.h has the rule, and every function and hook here asks it. The app says once, before
// Install, whether this process may list stages at all (StageProcess); without it Install lists none and opens no file.
// `scripted`: StagesTestProcess, a recording that must come out the same every time.
void SetStageProcess(bool stage_process, bool scripted);
// installed_set reads the player's set (LoadStageSet). It is asked only when the set is needed. The answer is what was listed.
ListedStages Install(rex::filesystem::IFileSystem& vfs, const std::filesystem::path& game_root, uint8_t* guest_base,
                     const std::function<StageSet()>& installed_set);

// Returns sorted (name, stages_version, fingerprint) digests for stages mounted by Install.
std::vector<StageDigest> LocalStageDigests();

// Puts everything back that the stages changed in the game's memory, so that Tatami is Tatami again. Writes nothing when
// nothing of ours is there. Main thread only.
void RestoreTatami(uint8_t* base);

// Startup-only registration of extended Sheet 8 thumbnail & retail-font title sprite IDs.
void SetStageThumbSprites(const std::vector<std::pair<uint8_t, uint32_t>>& sprites);
void SetStageTitleSprites(const std::vector<std::pair<uint8_t, uint32_t>>& sprites);

// Called from the game's other hooks for Stage Select, online room setup, the fight's start, and the cameras.
void OnStageListInit(PPCContext& ctx, uint8_t* base);
void OnStagePageOpen(PPCContext& ctx, uint8_t* base);
bool HandleStageSelectUpDown(PPCContext& ctx, uint8_t* base, int dir);
std::optional<uint8_t> ResolveStageSelectConfirm(PPCContext& ctx, uint8_t* base, uint8_t raw_stage);
bool OnStagePreview(PPCContext& ctx, uint8_t* base);
const char16_t* StageSelectTitleText(const uint8_t* base, uint8_t raw_stage);
const char16_t* StageSelectPillLabel(const uint8_t* base, uint8_t raw_stage, bool has_banner);
bool StageSelectShowArrows(const uint8_t* base, uint8_t raw_stage);
uint8_t StageSelectBannerProxy(uint8_t raw_stage);
uint8_t OnOnlineRoomSelectionBegin(uint8_t* base);
void OnOnlineRoomSelectionEnd(uint8_t* base, uint8_t saved_raw_stage);
void OnFightStageLoad(uint8_t* base);
bool ComputeCustomPreviewCamera(const uint8_t* base, uint32_t tick, float eye[3], float target[3], float& fov_rad);
void ApplyCustomFightCamera(uint8_t* base, uint32_t view_ptr);
void PackOnlineSpectatorTrailer(uint8_t* base, uint32_t record_addr);
void OnSparringReset(PPCContext& ctx, uint8_t* base);
bool IsCustomStageActive(const uint8_t* base);
bool IsDoa2uMatchStage(const uint8_t* base);
// The game's own effects volume (0 to 1), which the stages' sounds follow.
void SetHostSeVolume(float vol);
// Ends the stages' sounds for good, before the program ends its own audio. Main thread only; a second call does nothing.
void StopSounds();

// Rollback snapshot/restore interface (called by rb_driver_glue.cpp and rb_rung2_glue.cpp).
RollbackSnap SnapshotRollbackState();
uint8_t ActiveTierForRollback();
void RestoreRollbackHostState(const RollbackSnap& snap);
void SyncRestoredGuestStage(PPCContext& ctx, uint8_t* base, uint8_t pre_load_tier, const RollbackSnap& snap);

}  // namespace doa4::doa2u_stages
