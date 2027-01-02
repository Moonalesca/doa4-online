// The first-run setup screen (ImGui, in the game window): shown before the
// game starts when no game files are configured, and from the Esc menu's Game
// tab to choose another location. Draws a doa4::setup::Flow; owns its worker
// thread.
//
// Test switch DOA4_SETUP_TEST (no file dialogs are opened):
//   folder=<path>               choose that extracted folder
//   iso=<path>|target=<path>    choose that image, extract it to <path>
// and, beside either form or alone, the DOAX2 swimsuit part:
//   doax2=<path>                that folder (a directory) or image (anything else) is the swimsuit source;
//                               in the start-up offer the import starts at once
//   doax2=skip                  no swimsuits: the first-run section is left alone, the offer's
//                               "Start without swimsuits" is pressed
//   doa2u=again|skip            the DOA2U start-up offer: "Import the DOA2U costumes and stages again" (with a saved source)
//                               or "Start without importing" is pressed; without it the offer waits (logged)
//   doa3=again|skip             the DOA3 start-up offer: "Import the DOA3 costumes again" (with a saved source) or
//                               "Start without DOA3 costumes" is pressed; without it the offer waits (logged)
// A scripted import's result screen is left with "Start the game". Each step is logged with [doa4][SETUP].

#pragma once

#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <thread>

#include "doa4_doa2u_import_flow.h"
#include "doa4_doa2u_stage_choice.h"
#include "doa4_doa3_import_flow.h"
#include "doa4_jukebox_import.h"
#include "doa4_sdk.h"
#include "doa4_setup_flow.h"
#include "doa4_suits_import_flow.h"

namespace doa4 {

namespace suits_import {
struct DrawHooks;
}

struct SetupHost {
  // kSuitsOffer: the game files are known; draws only the DOAX2 swimsuit section (start-up offer after an unfinished import).
  // kDoa2uOffer: the same for an unfinished DOA2U import (one-pick spec 4.6), after the X2 offer (OP6).
  // kDoa3Offer: the same for an unfinished DOA3 import (omitted from kFirstRun per Q1=A; after DOA2U if both pending).
  enum class Mode { kFirstRun, kChange, kSuitsOffer, kDoa2uOffer, kDoa3Offer };
  Mode mode = Mode::kFirstRun;
  // The swimsuit import's flow, owned by the app (never deleted here; the app destroys it, then joins its worker, when the
  // start-up section ends). Null: no swimsuit section (kChange).
  suits_import::Flow* suits = nullptr;
  std::filesystem::path user_data;  // where the import writes (Flow::Start)
  // "Start the game" / an automatic start after the import: end the section and resume the start. UI thread, deferred.
  std::function<void()> suits_finish;
  // "Start without swimsuits": clear the pending flag, then as suits_finish. UI thread, deferred.
  std::function<void()> suits_skip;
  // The DOA2U import's one flow, owned by the app and shared with the Esc menu (never deleted here, and closing this screen
  // does nothing to it: one-pick spec 11c). kFirstRun draws its section under the DOAX2 one; the app starts it once the
  // DOA4 files are saved, and it never holds the start (N12). Null: no DOA2U section (kChange, kSuitsOffer).
  doa2u_import::Flow* doa2u = nullptr;
  // The choice of the stages' textures, in kFirstRun and in kDoa2uOffer.
  doa2u_upscale::ChoiceHooks stage_textures;
  // kDoa2uOffer's two buttons, UI thread, deferred: "Import the DOA2U costumes and stages again" (Start from the saved source,
  // then resume the start) and "Start without importing" (clear the pending flag, then resume the start).
  std::function<void()> doa2u_again, doa2u_skip;
  // The DOA3 import's one flow, owned by the app and shared with the Esc menu (never deleted here, and closing this screen
  // does nothing to it). Used in kDoa3Offer only (omitted from kFirstRun per user decision Q1=A).
  doa3_import::Flow* doa3 = nullptr;
  // kDoa3Offer's two buttons, UI thread, deferred: "Import the DOA3 costumes again" and "Start without DOA3 costumes".
  std::function<void()> doa3_again, doa3_skip;
  // Optional jukebox music importer hooks (Task 6): borrowed from the app (never deleted here; closing the dialog
  // never cancels a running music import). Used in kFirstRun (DOAX2 & DOA2U) and kSuitsOffer (DOAX2).
  jukebox_import::Runner* suits_music = nullptr;
  bool* suits_want_costumes = nullptr;
  bool* suits_want_music = nullptr;
  bool suits_costumes_enabled = true;
  std::string suits_costumes_disabled_text;
  std::function<void(bool do_costumes, bool do_music, const std::filesystem::path& source)> suits_start;
  jukebox_import::Runner* doa2u_music = nullptr;
  bool* doa2u_want_costumes = nullptr;
  bool* doa2u_want_stages = nullptr;
  bool* doa2u_want_music = nullptr;
  bool doa2u_costumes_enabled = true;
  std::string doa2u_costumes_disabled_text;
  void* hwnd = nullptr;   // owner of the file dialogs
  std::string reason;     // UTF-8; shown above the buttons when not empty
  std::filesystem::path current;  // kChange: the folder in use now
  // When non-empty, overrides the default <iso_dir>/DOA4 extraction target.
  std::filesystem::path default_extract_dir;
  // Runs `fn` on the UI thread after the current frame (file dialogs and
  // closing must not happen while the dialog is drawing).
  std::function<void(std::function<void()> fn)> defer;
  // Runs `fn` on the UI thread; callable from any thread.
  std::function<void(std::function<void()> fn)> post;
  // The chosen folder (checked or just extracted and verified). UI thread.
  // Returns "" or why it could not be saved (shown in kChange).
  std::function<std::string(const std::filesystem::path& folder)> done;
  // Quit (kFirstRun) or close the dialog (kChange). UI thread, deferred.
  std::function<void()> close;
  std::function<void(const std::string& line)> log;
};

class SetupDialog : public doa4::ui::ImGuiDialog {
 public:
  SetupDialog(rex::ui::IUISystem* ui, SetupHost host);
  // The scripted steps and logs that do not need a painted frame (OnDraw calls it every frame; the app's test timer calls it
  // while DOA4_SETUP_TEST is set, since a minimized window never paints). UI thread; safe to call twice in a frame.
  void TestTick();
  ~SetupDialog() override;  // cancels a running copy and joins the worker (held as SetupDialog)

  bool WantsExclusiveInput() const override { return true; }

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  setup::Effects MakeEffects();
  void RunTestScript();
  void LogStage();
  void DrawSuitsScreen(bool offer_title);  // kSuitsOffer, and kFirstRun after the DOA4 part when the section comes back
  void PopulateSuitsMusicHooks(suits_import::DrawHooks& hooks);
  std::function<void(std::function<void()>)> GuardedDefer();  // host_.defer that skips a call queued before ~SetupDialog
  void StartImport();                     // Flow::Start over the known game folder
  void FinishSuits(bool skip);             // once: end the section and resume the start
  void DrawDoa2uSection();                 // kFirstRun: the DOA2U section under the DOAX2 one (no Import button of its own)
  void DrawDoa2uOffer();                   // kDoa2uOffer
  void FinishDoa2uOffer(bool skip);        // once: one of the offer's two buttons
  void DrawDoa3Offer();                    // kDoa3Offer
  void FinishDoa3Offer(bool skip);         // once: one of the offer's two buttons

  SetupHost host_;
  // Guards posts: the destructor resets alive_ on the UI thread while the
  // worker may be posting, so the worker only ever copies alive_weak_, which
  // is written once here and never again.
  std::shared_ptr<bool> alive_ = std::make_shared<bool>(true);
  const std::weak_ptr<bool> alive_weak_ = alive_;
  setup::Flow flow_;
  std::thread worker_;
  setup::TestScript test_;
  bool test_started_ = false, test_extract_started_ = false;
  bool test_doax2_chosen_ = false, test_doax2_done_ = false;
  bool test_doa2u_done_ = false;  // the DOA2U offer's doa2u= step was taken (or its absence logged), once
  bool test_doa3_done_ = false;   // the DOA3 offer's doa3= step was taken (or its absence logged), once
  std::filesystem::path game_folder_;  // the folder the DOA4 part ended with (kFirstRun), or host_.current (kSuitsOffer)
  bool suits_seen_ = false;            // the import has left kChoose after the DOA4 part: the section stays on screen (not "Starting...")
  bool suits_result_logged_ = false, finish_requested_ = false;
  std::string save_error_;  // what `done` returned
  setup::Stage logged_stage_ = setup::Stage::kChoose;
  std::string logged_message_;
};

}  // namespace doa4
