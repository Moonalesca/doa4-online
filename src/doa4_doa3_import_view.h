// The DOA3 one-pick import's ImGui view: draws the app's one doa3_import::Flow inside a window the caller has begun
// (the start-up offer and the Esc menu's Extras tab). No state of its own: the Flow is the state, and closing the
// window that draws it does nothing to a running import. The ImGui code is not host-tested; the live runs prove it.

#pragma once

#include <functional>
#include <string>
#include <vector>

#include "doa4_doa3_import_flow.h"

namespace doa4::doa3_import {

struct DrawHooks {
  // Runs `fn` on the UI thread after the current frame (file dialogs must not open while drawing).
  std::function<void(std::function<void()>)> defer;
  // When set, kChoose shows the Import button (enabled once a source is chosen); the callee calls Flow::Start after
  // the frame.
  std::function<void()> start_import;
  std::string import_label;  // the Import button's text; empty: "Import"
  // When set, kResult after kReady also shows "Restart now" (the Esc menu).
  std::function<void()> restart;
  // false: the choose and Import buttons are drawn disabled, with disabled_text under them (the Extras enable rule:
  // busy elsewhere, vanilla, session, online).
  bool enabled = true;
  std::string disabled_text;
  // Lines shown under the section in kChoose and kResult (the re-import note, a swap problem).
  std::vector<std::string> notes;
};

// kChoose: the title, the two choose buttons, the chosen line (with Clear), the notes and, with hooks.start_import,
// Import. kQueued / kRunning: the chosen line, a progress bar, ProgressText, Cancel. kResult: the result lines (green
// after kReady, red otherwise), the notes, "Restart now" (kReady with hooks.restart), "Choose another..." (Back).
void DrawDoa3Import(Flow& flow, const DrawHooks& hooks);

// Only the "DOA3 costumes from: ..." line, for the stages where nothing can be changed.
void DrawDoa3ChosenLine(const Flow& flow);

}  // namespace doa4::doa3_import
