// The DOA2U one-pick import's ImGui view: draws the app's one doa2u_import::Flow inside a window the caller has begun
// (the first-run setup screen, the start-up offer and the Esc menu's Extras tab). No state of its own: the Flow is the
// state, and closing the window that draws it does nothing to a running import (spec 11c). The ImGui code is not
// host-tested; the live runs prove it.

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "doa4_doa2u_import_flow.h"
#include "doa4_doa2u_stage_choice.h"
#include "doa4_jukebox_import.h"

namespace doa4::doa2u_import {

struct DrawHooks {
  // Runs `fn` on the UI thread after the current frame (file dialogs must not open while drawing).
  std::function<void(std::function<void()>)> defer;
  // When set, kChoose shows the Import button (enabled once a source is chosen); the callee calls Flow::Start after
  // the frame. The first-run screen leaves it empty: its own start button starts the import (it never holds the start).
  std::function<void()> start_import;
  std::string import_label;  // the Import button's text; empty: "Import"
  // When set, kChoose shows kUpdateStagesButton (UpdateOffered); the callee calls Flow::StartStageUpdate after the frame.
  std::function<void()> update_stages;
  // When set, kResult also shows "Restart now" while something waits for the next start (Result::restart_needed; the Esc menu).
  std::function<void()> restart;
  // false: the choose and Import buttons are drawn disabled, with disabled_text under them (the Extras enable rule,
  // 5b's seam: busy elsewhere, vanilla, session, online).
  bool enabled = true;
  std::string disabled_text;
  // Lines shown under the section in kChoose and kResult (SectionNotes).
  std::vector<std::string> notes;
  // The choice of the stages' textures, shown at every stage. It does not go by `enabled`.
  doa2u_upscale::ChoiceHooks textures;
  // Optional jukebox music & selective stages checkbox state & runner status (defaulted so legacy callers compile unchanged).
  bool* want_costumes = nullptr;
  bool* want_stages = nullptr;
  bool* want_music = nullptr;
  bool costumes_enabled = true;
  std::string costumes_disabled_text;
  bool music_enabled = true;
  std::string music_disabled_text;
  bool music_busy = false;
  std::optional<jukebox_import::MusicProgress> music_progress;
  std::optional<jukebox_import::MusicResult> music_result;
  std::function<void()> cancel_music;
};

// kChoose: the title, the two choose buttons, the chosen line (with Clear), the notes, the update button and, with
// hooks.start_import, Import. kQueued / kRunning: the chosen line (a stage update: kUpdatingLine), a progress bar, ProgressText,
// Cancel. kResult: the result lines, each green or red by itself (ResultScreen), the notes, "Restart now", "Choose another..."
// (after a stage update "Back"; both are Flow::Back).
void DrawDoa2uImport(Flow& flow, const DrawHooks& hooks);

// The choice of the stages' textures (doa2u_upscale::DescribeChoice) with what the upscaling does: the one piece of code for the
// first-run screen, the start-up offer and Extras.
void DrawStageTextures(const doa2u_upscale::ChoiceHooks& hooks, bool can_import, const std::function<void(std::function<void()>)>& defer);

// Only the "Your DOA2U copy: ..." line, for the stages where nothing can be changed.
void DrawDoa2uChosenLine(const Flow& flow);

}  // namespace doa4::doa2u_import
