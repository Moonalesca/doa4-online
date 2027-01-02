// Pure, SDK-free per-checkbox gating logic for DOA2U, DOA3, and DOAX2 importers.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <string>
#include <string_view>

#include "doa4_jukebox_catalog.h"

namespace doa4::jukebox_import {

using doa4::jukebox::Game;

struct CheckGate {
  bool costumes_enabled = true;
  std::string costumes_why;
  bool stages_enabled = false;
  std::string stages_why;
  bool music_enabled = true;
  std::string music_why;
  bool start_enabled = false;
  std::string start_why;
  std::string button_label;
};

inline CheckGate EvaluateGate(Game game, bool has_source, bool want_costumes, bool want_music,
                              std::string_view costume_disabled_why, bool session_locked,
                              bool music_busy, bool has_stages = false, bool want_stages = false) {
  CheckGate gate;
  const bool eff_want_stages = has_stages && want_stages;

  // Per-checkbox enablement: costume/stage gates (vanilla mode, online lobby connected,
  // costume mutual exclusion, missing Python engine) disable Costumes and Stages, leaving Music enabled.
  if (session_locked) {
    gate.costumes_enabled = false;
    gate.costumes_why = costume_disabled_why.empty() ? "off: online match in progress"
                                                     : std::string(costume_disabled_why);
    if (has_stages) {
      gate.stages_enabled = false;
      gate.stages_why = gate.costumes_why;
    }
    gate.music_enabled = false;
    gate.music_why = "off: online match in progress";
  } else {
    if (!costume_disabled_why.empty()) {
      gate.costumes_enabled = false;
      gate.costumes_why = std::string(costume_disabled_why);
    }
    if (has_stages) {
      gate.stages_enabled = gate.costumes_enabled;
      gate.stages_why = gate.costumes_why;
    }
    if (music_busy) {
      gate.music_enabled = false;
      gate.music_why = "importing music...";
    }
  }

  const bool do_costumes = want_costumes && gate.costumes_enabled;
  const bool do_stages = eff_want_stages && gate.stages_enabled;
  const bool do_music = want_music && gate.music_enabled;

  const char* game_name = doa4::jukebox::GameDisplayName(game);
  if (!game_name || game_name[0] == '\0') game_name = "game";
  const char* costume_word = (game == Game::kDoaX2) ? "swimsuits" : "costumes";

  auto make_label = [&](bool inc_costumes, bool inc_stages, bool inc_music) -> std::string {
    std::string label = "Import ";
    label += game_name;
    const char* parts[3];
    int count = 0;
    if (inc_costumes) parts[count++] = costume_word;
    if (inc_stages) parts[count++] = "stages";
    if (inc_music) parts[count++] = "music";
    if (count == 1) {
      label += ' ';
      label += parts[0];
    } else if (count == 2) {
      label += ' ';
      label += parts[0];
      label += " & ";
      label += parts[1];
    } else if (count == 3) {
      label += ' ';
      label += parts[0];
      label += ", ";
      label += parts[1];
      label += " & ";
      label += parts[2];
    }
    label += "...";
    return label;
  };

  if (do_costumes || do_stages || do_music) {
    gate.button_label = make_label(do_costumes, do_stages, do_music);
  } else {
    gate.button_label = make_label(want_costumes, eff_want_stages, want_music);
  }

  if (session_locked) {
    gate.start_enabled = false;
    gate.start_why = gate.music_why;
  } else if (music_busy) {
    gate.start_enabled = false;
    gate.start_why = gate.music_why;
  } else if (!want_costumes && !eff_want_stages && !want_music) {
    gate.start_enabled = false;
    gate.start_why = has_stages ? "Select costumes, stages, or music to import"
                                : "Select costumes or music to import";
  } else if (!do_costumes && !do_stages && !do_music) {
    gate.start_enabled = false;
    gate.start_why = (want_costumes || eff_want_stages) ? gate.costumes_why : gate.music_why;
  } else if (!has_source) {
    gate.start_enabled = false;
    gate.start_why = "Choose a disc image or folder first";
  } else {
    gate.start_enabled = true;
    gate.start_why.clear();
  }

  return gate;
}

}  // namespace doa4::jukebox_import
