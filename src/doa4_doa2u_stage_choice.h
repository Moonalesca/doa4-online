// What stands between the game and the background upscaling of the DOA2U stages (doa4_doa2u_upscale_job.h): when it may work, and
// what the first-run screen, the start-up offer and Esc -> Extras show of the setting doa4_doa2u_stage_textures. No ImGui and no
// SDK, so tests/host/doa2u_stage_choice_host_test.cpp runs the same code. The drawing is DrawStageTextures
// (doa4_doa2u_import_view.h), the wiring is in dead_or_alive_4_app.h.
#pragma once

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

#include "doa4_doa2u_importer_get.h"
#include "doa4_doa2u_stage_library.h"
#include "doa4_doa2u_upscale_job.h"

namespace doa4::doa2u_upscale {

// ---- When it may work ---------------------------------------------------------------------------------------------------------
struct GateInput {
  bool guest_ready = false;         // the game has loaded far enough that its memory can be read; false: closed
  // `fight` is false only in scene 1, and in scene 3 with replay 0, so that a scene nobody has seen counts as a fight. As recorded:
  //   title                                    scene 1, replay 0   open
  //   the title's film and demo fights         scene 1, replay 1   open: nobody plays, and they follow each other without end
  //   main menu, character and Stage Select    scene 3, replay 0   open
  //   NOW LOADING, a fight, its result         scene 4, replay 0   closed
  // Not the byte 0x82FCC952: that is the camera's state, 2 on the title and in every menu as well as in a fight, 0 while one loads.
  uint8_t scene = 0;                // the byte 0x830AD1B2
  uint8_t replay = 0;               // the byte 0x83036A30
  uint32_t online_word = 0;         // the game's own word 0x8310B784, not 0 in its online modes
  bool in_room = false;             // rpo::gate::InRoom()
  bool lobby_past_hosting = false;  // online_view::LobbyPastHosting
  bool doa2u_import = false, doa3_import = false;  // Flow::busy: from queueing until the result was posted
};
UpscaleGate GateOf(const GateInput& in);  // without other_copy, which is asked for last (AskForLock)

// Whether another program holds the lock of the stages (<user data>/stages_work/doa2u.lock). No file: no. On Windows it reads the
// byte that the importer locks and takes nothing. Elsewhere it is a flock, which only taking one shows (F_GETLK does not see it): it
// takes a shared one and lets go at once, and an importer that another copy of the game starts in that moment finds the lock taken
// and gives up.
bool StagesLockHeld(const std::filesystem::path& user_data);

// Whether to ask it now: only when a start waits for nothing else. So no file is touched in a fight or online, and no child of ours can
// ever find the lock taken by the question.
bool AskForLock(UpscaleJob::State state, const UpscaleGate& gate);

// Asks while `ask` is true, and again a second after the last answer came: a drive that is slow to answer is not asked without a break.
class LockWatch {
 public:
  bool Held(const std::function<double()>& clock, bool ask, const std::function<bool()>& held);

 private:
  std::optional<double> answered_;
  bool held_ = false;
};

// Whether a screen reads the files anew that it could not read `since` ago: once a second, but not in a fight or online, where a slow
// drive would hold the game up. Before the game has loaded there is neither, though the gate is closed.
bool ReadAgain(std::chrono::steady_clock::duration since, bool guest_ready, const UpscaleGate& gate);

// After an update took a Shutdown: true once the update has ended without new files in place. With new files nothing is upscaled until
// the game was restarted.
constexpr bool UpdateCalledOff(bool update_busy, bool restart_pending) { return !update_busy && !restart_pending; }

// UpscaleEffects::run_async: `worker` has ended or is about to, and is joined before the new one takes its place.
void StartAfter(std::thread& worker, std::function<void()> work);

// Has `post` run `work` on another thread and waits for its end: until `give_up` says so, and `bound` at most. False: it has not ended
// yet, and may still run later. Then it must need nothing of the caller's.
bool RunThereAndWait(const std::function<void(std::function<void()>)>& post, std::function<void()> work, const std::function<bool()>& give_up,
                     std::chrono::milliseconds bound);

// ---- The choice ----------------------------------------------------------------------------------------------------------------
inline constexpr std::string_view kTexturesTitle = "Stage textures:";              // under a title that names the DOA2U stages
inline constexpr std::string_view kTexturesTitleExtras = "DOA2U stage textures:";
inline constexpr std::string_view kUpscaledLabel = "Upscaled", kOriginalLabel = "Original";
inline constexpr std::string_view kFromNextStart = "The game uses this choice from the next start.";

struct ChoiceInput {
  bool extras = false;             // Esc -> Extras; false: the first-run screen and the offer
  bool supported = true;           // this system has the import
  bool vulkan = true;              // gpu_info::HasVulkan
  bool config_locked = false;      // a session process, which saves no setting of this kind
  bool can_import = false;         // Extras: its import button works now
  bool importing = false;          // the DOA2U import is queued or runs
  bool update_offered = false;     // the button that updates the stages without the disc is there (doa2u_import::UpdateOffered)
  std::string setting;             // doa4_doa2u_stage_textures as it stands, whatever was written there
  std::optional<doa2u_stages::StageTextures> started_with;  // the setting that this start read its stages with; none: it has no stages
  NewestSet set;                   // ReadNewestSet
  doa2u_importer::Need upscaler = doa2u_importer::Need::kUse;  // Decide(kUpscalerPackage)
  uint64_t upscaler_bytes = 0;     // of its download
  // the job; without one kOff
  UpscaleJob::State state = UpscaleJob::State::kOff;
  std::string line;
  bool try_again = false;
  std::string save_error;          // "" after a save that worked
};
struct ChoiceView {
  bool shown = false;
  bool enabled = true;             // the two radio buttons
  bool upscaled = true;            // which one is on
  std::string title, upscaled_text, original_text;
  std::string next_start;          // kFromNextStart, or ""; not for upscaled textures that are still to be made or put in place
  std::string line;                // about the upscaling, or ""
  bool stop = false, try_again = false;  // the buttons beside it
  std::string error;
};
// Shown: where the import exists; in Extras when there are stages, an import runs or one can be started.
// The buttons work also where the import's own ones do not (vanilla, a DOA ONLINE room, a running import): the setting is only read at
// the next start. Not in a session process, whose settings file is put back at its end.
ChoiceView DescribeChoice(const ChoiceInput& in);

// Why the last choice could not be saved. It goes when the setting changes all the same, in the game's settings list for one.
class SaveError {
 public:
  void Set(std::string error, std::string setting);  // "" after a save that worked; the setting as it stands after it
  const std::string& For(std::string_view setting);

 private:
  std::string error_, setting_;
};

// What a screen needs of the app, for doa2u_import::DrawStageTextures. Empty: the choice is not drawn. UI thread.
struct ChoiceHooks {
  std::function<ChoiceView(bool can_import)> view;  // each frame
  std::function<void(bool upscaled)> choose;        // saves it. This one and the next two run after the frame
  std::function<void()> stop, try_again;            // the job's
};

}  // namespace doa4::doa2u_upscale
