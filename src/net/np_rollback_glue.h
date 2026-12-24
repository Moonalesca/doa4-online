// The np side of the rollback exe's rung 2 restore (plan T18, Amendment G4: G4-R3, G4-R4, G4-R5, G4-R11, G4-R12;
// ledger R404): reads and writes of np's host state that a kept load of frame F puts back, defined in the np file that
// owns each value. Rollback exe only: the whole body is inside #if defined(DOA4_ROLLBACK), so the plain exe sees an
// empty header. The pure parts (the rewind arithmetic, the re-run pad, the re-run hold, the clock registry) are in
// rollback/rb_rewind.h; the rung 2 hook (rollback/rb_rung2_glue.cpp, T18c) calls these. Since T19 Step 6a (ledger
// R429, R430 (2)) the audio units and the SDK's lockstep values are read at F's cut (the snapshot line, the G4-R5
// refusals) and NOT put back: the re-run's boundaries grant nothing instead (RerunHold, np_det_middleware.cpp).
#pragma once

#if defined(DOA4_ROLLBACK)

#include <cstdint>
#include <utility>
#include <vector>

#include "doa4_pause_reset.h"
#include "rollback/rb_rewind.h"

namespace doa4::np {

// np_session.cpp. False (nothing written) unless np's mode is replay and the recording has frame F; else np's frame
// counter = F + 1, the staged input = the recording's frame F, and the det frame = F (det::SetFrameForLoad).
bool RewindForLoad(uint32_t F);
// Online rollback load: sets np's frame counter = F + 1, staged input = first_input, det frame = F.
// False (nothing written) unless np's mode is online.
bool RewindOnlineForLoad(uint32_t F, const FrameInput& first_input);
// True while an online P2P session with rollback_window > 0 is active (gates on-demand savestate cuts).
bool OnlineRollbackActive();
// The recording's frame count while np's mode is replay, else 0 (G4-R1's pre-check).
uint32_t ReplayFrames();
// Pause-reset pad filter state (DelayStartWithBack in np_session.cpp).
doa4::pause_reset::Pads PauseResetGet();
void PauseResetSet(const doa4::pause_reset::Pads& pads);

}  // namespace doa4::np

namespace doa4::np::det {

// np_det.cpp.
inline constexpr int kGlueCounterCount = 19;  // np_det_internal.h kCounterCount (static_assert in np_det.cpp)
using GlueCounters = doa4::rb::rewind::CountersSnap<kGlueCounterCount>;
void SetFrameForLoad(uint32_t F);  // g_frame = F
bool CountersGet(uint32_t* out, int n);       // false unless n == kCounterCount
bool CountersSet(const uint32_t* in, int n);  // false unless n == kCounterCount
std::vector<std::pair<uint32_t, uint32_t>> SeedsGet();
void SeedsSet(const std::vector<std::pair<uint32_t, uint32_t>>& snap);
doa4::np::ThreadClock SaveCurrentThreadClock();
void RestoreCurrentThreadClock(const doa4::np::ThreadClock& saved);

// np_det_middleware.cpp.
doa4::rb::rewind::UnitsSnap UnitsGet();  // g_audio_units, g_audio_units_init (read only: the snapshot line)
uint32_t ExtraVblanks();    // g_extra_vblanks (0 at every cut: G4-R5 refuses otherwise)
uint32_t LimiterPending();  // g_limiter_pending (likewise)
// The SDK's g_audio_done, g_audio_budget, g_audio_lock_base through rex_audio_lockstep_get (audio_system.cpp): false
// when the lockstep or the savestate switch is off. Read only (the snapshot line, the G4-R5 refusals); the SDK's
// rex_audio_lockstep_set stays exported and unused (ledger R430 (2)).
bool AudioGet(doa4::rb::rewind::AudioSnap* out);

}  // namespace doa4::np::det

#endif  // defined(DOA4_ROLLBACK)
