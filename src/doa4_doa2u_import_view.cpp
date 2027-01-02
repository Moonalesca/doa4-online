// The DOA2U one-pick import's ImGui view. See doa4_doa2u_import_view.h.

#include "doa4_doa2u_import_view.h"

#include <imgui.h>

#include <string>

#include "doa4_jukebox_import_gate.h"
#include "doa4_utf8.h"

namespace doa4::doa2u_import {

namespace {

void Wrapped(const std::string& text, const ImVec4* color = nullptr) {
  ImGui::PushTextWrapPos(0.0f);
  if (color) {
    ImGui::TextColored(*color, "%s", text.c_str());
  } else {
    ImGui::TextUnformatted(text.c_str());
  }
  ImGui::PopTextWrapPos();
}

void WrappedDisabled(const std::string& text) {
  if (text.empty()) return;
  const ImVec4 muted = ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
  Wrapped(text, &muted);
}

// Highlighted emerald CTA button colors shown once a source is selected and ready to import.
void PushReadyImportColors() {
  ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.13f, 0.52f, 0.23f, 1.00f));
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.18f, 0.64f, 0.30f, 1.00f));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.10f, 0.41f, 0.18f, 1.00f));
  ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.00f, 1.00f, 1.00f, 1.00f));
}

void DrawMusicStatus(const DrawHooks& hooks, const ImVec4& green, const ImVec4& amber, const ImVec4& red) {
  if (hooks.music_busy) {
    if (hooks.music_progress) {
      const auto& p = *hooks.music_progress;
      ImGui::ProgressBar(p.fraction, ImVec2(-1.0f, 0.0f));
      std::string text = p.phase.empty() ? std::string("Importing music") : p.phase;
      if (p.total > 0) {
        text += ": " + std::to_string(p.done) + " / " + std::to_string(p.total);
      }
      Wrapped(text);
    } else {
      ImGui::ProgressBar(0.0f, ImVec2(-1.0f, 0.0f));
      Wrapped("Importing music...");
    }
    if (hooks.cancel_music && ImGui::Button("Cancel music##doa2u")) hooks.cancel_music();
    return;
  }
  if (!hooks.music_result) return;
  const auto& r = *hooks.music_result;
  if (r.outcome == jukebox_import::MusicOutcome::kReady) {
    const std::string noun = (r.tracks_imported == 1) ? "track" : "tracks";
    Wrapped("Music ready (" + std::to_string(r.tracks_imported) + " " + noun +
                "). Ready now in Settings -> Jukebox (no restart needed).",
            &green);
  } else if (r.outcome == jukebox_import::MusicOutcome::kCancelled) {
    Wrapped("Music import cancelled.", &amber);
  } else {
    Wrapped(r.detail.empty() ? std::string("Music import failed.") : ("Music import failed: " + r.detail), &red);
  }
}

void Notes(const DrawHooks& hooks) {
  for (const std::string& note : hooks.notes) {
    if (!note.empty()) Wrapped(note);
  }
}

void Choice(Flow& flow, const DrawHooks& hooks, bool choose_enabled) {
  Wrapped(std::string(kSectionTitle));
  // P11: the download note, right under the title, when a download is due (a release exe without its importer). A copy
  // per frame: DownloadNote() returns a reference into a cache that the next Finish resets (T3-m4).
  const std::string note = flow.DownloadNote();
  if (!note.empty()) Wrapped(note);
  ImGui::BeginDisabled(!choose_enabled);
  if (ImGui::Button("Choose disc image (.iso)...##doa2u")) hooks.defer([&flow] { flow.ChooseImage(); });
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("or");
  ImGui::SameLine();
  if (ImGui::Button("Choose DOA2U folder...##doa2u")) hooks.defer([&flow] { flow.ChooseFolder(); });
  ImGui::EndDisabled();
  DrawDoa2uChosenLine(flow);
  if (!flow.source().empty() && choose_enabled) {
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear##doa2u")) flow.Clear();
  }
  DrawStageTextures(hooks.textures, hooks.enabled, hooks.defer);
  Notes(hooks);
}

}  // namespace

void DrawDoa2uChosenLine(const Flow& flow) {
  if (flow.source().empty()) return;
  Wrapped(std::string(kChosenPrefix) + Utf8(flow.source()));
}

void DrawStageTextures(const doa2u_upscale::ChoiceHooks& hooks, bool can_import, const std::function<void(std::function<void()>)>& defer) {
  if (!hooks.view) return;
  const doa2u_upscale::ChoiceView v = hooks.view(can_import);
  if (!v.shown) return;
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), yellow(1.0f, 0.85f, 0.4f, 1.0f);
  ImGui::PushID("stage_textures");
  Wrapped(v.title);
  ImGui::BeginDisabled(!v.enabled);
  const auto option = [&](std::string_view label, bool upscaled, const std::string& text) {
    if (ImGui::RadioButton(std::string(label).c_str(), v.upscaled == upscaled) && v.upscaled != upscaled) {
      defer([choose = hooks.choose, upscaled] { choose(upscaled); });
    }
    ImGui::SameLine();
    Wrapped("- " + text);
  };
  option(doa2u_upscale::kUpscaledLabel, true, v.upscaled_text);
  option(doa2u_upscale::kOriginalLabel, false, v.original_text);
  ImGui::EndDisabled();
  if (!v.error.empty()) Wrapped(v.error, &red);
  if (!v.next_start.empty()) Wrapped(v.next_start, &yellow);
  // In front of the line, whose length changes all the time, so that they stay where they are. One takes the other's place, with the
  // same id, so that a gamepad's highlight stays there. While a download waits longer there are both. A press of `Try again` ends that,
  // so the two then change their ids, and the highlight is on `Stop`.
  static int id = 0;
  const auto label = [](const char* text, int n) { return std::string(text) + "###upscaling" + std::to_string(n); };
  if (v.stop && ImGui::Button(label("Stop", id).c_str())) defer(hooks.stop);
  if (v.stop && v.try_again) ImGui::SameLine();
  if (v.try_again && ImGui::Button(label("Try again", v.stop ? 1 - id : id).c_str())) {
    if (v.stop) id = 1 - id;
    defer(hooks.try_again);
  }
  if (!v.line.empty()) {
    if (v.stop || v.try_again) {
      ImGui::SameLine();
      ImGui::AlignTextToFramePadding();
    }
    Wrapped(v.line);
  }
  ImGui::PopID();
}

void DrawDoa2uImport(Flow& flow, const DrawHooks& hooks) {
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), green(0.55f, 0.9f, 0.55f, 1.0f), amber(1.0f, 0.8f, 0.4f, 1.0f);
  switch (flow.stage()) {
    case Stage::kChoose: {
      const bool has_checks = hooks.want_costumes && hooks.want_music;
      if (!has_checks) {
        const bool legacy_enabled = hooks.enabled && hooks.costumes_enabled;
        Choice(flow, hooks, legacy_enabled);
        if (hooks.update_stages) {
          ImGui::BeginDisabled(!legacy_enabled);
          if (ImGui::Button((std::string(kUpdateStagesButton) + "##doa2u").c_str())) hooks.defer(hooks.update_stages);
          ImGui::EndDisabled();
        }
        if (hooks.start_import) {
          const bool ready_to_import = legacy_enabled && !flow.source().empty();
          ImGui::BeginDisabled(!ready_to_import);
          if (ready_to_import) PushReadyImportColors();
          const std::string label =
              (hooks.import_label.empty() ? std::string("Import") : hooks.import_label) + "##doa2u";
          if (ImGui::Button(label.c_str())) hooks.defer(hooks.start_import);
          if (ready_to_import) ImGui::PopStyleColor(4);
          ImGui::EndDisabled();
        }
        if (!legacy_enabled) {
          const std::string& why = hooks.disabled_text.empty() ? hooks.costumes_disabled_text : hooks.disabled_text;
          if (!why.empty()) Wrapped(why);
        }
        DrawMusicStatus(hooks, green, amber, red);
        break;
      }

      const bool session_locked = !hooks.music_enabled && !hooks.music_busy;
      std::string costume_why;
      if (!hooks.costumes_enabled) {
        costume_why = hooks.costumes_disabled_text.empty() ? hooks.disabled_text : hooks.costumes_disabled_text;
        if (costume_why.empty()) costume_why = "unavailable";
      } else if (!hooks.enabled) {
        costume_why = hooks.disabled_text.empty() ? std::string("unavailable") : hooks.disabled_text;
      }
      const bool has_stages = hooks.want_stages != nullptr;
      const bool want_stages = has_stages && *hooks.want_stages;
      const jukebox_import::CheckGate gate = jukebox_import::EvaluateGate(
          jukebox::Game::kDoa2u, !flow.source().empty(), *hooks.want_costumes, *hooks.want_music,
          costume_why, session_locked, hooks.music_busy, has_stages, want_stages);
      const bool choose_enabled = !hooks.music_busy && (gate.costumes_enabled || gate.stages_enabled || gate.music_enabled);
      Choice(flow, hooks, choose_enabled);

      ImGui::BeginDisabled(hooks.music_busy || !gate.costumes_enabled);
      ImGui::Checkbox("Costumes (190 outfits, ~125 MB packed)##doa2u_costumes", hooks.want_costumes);
      ImGui::EndDisabled();
      if (!gate.costumes_enabled && !gate.costumes_why.empty()) {
        WrappedDisabled(gate.costumes_why);
      }

      const bool stages_hd = !hooks.textures.view || hooks.textures.view(hooks.enabled).upscaled;
      const int stage_mb = stages_hd ? 50 : 13;
      if (has_stages) {
        ImGui::BeginDisabled(hooks.music_busy || !gate.stages_enabled);
        const char* stage_label = stages_hd ? "Stages (3 stages, ~50 MB upscaled)##doa2u_stages"
                                            : "Stages (3 stages, ~13 MB original)##doa2u_stages";
        ImGui::Checkbox(stage_label, hooks.want_stages);
        ImGui::EndDisabled();
        if (!gate.stages_enabled && !gate.stages_why.empty() && gate.stages_why != gate.costumes_why) {
          WrappedDisabled(gate.stages_why);
        }
      }

      ImGui::BeginDisabled(hooks.music_busy || !gate.music_enabled);
      ImGui::Checkbox("Music tracks (50 songs, ~105 MB Opus)##doa2u_music", hooks.want_music);
      ImGui::EndDisabled();
      if (!gate.music_enabled && !hooks.music_busy) {
        WrappedDisabled(hooks.music_disabled_text.empty() ? gate.music_why : hooks.music_disabled_text);
      }

      {
        const int est_mb = (*hooks.want_costumes && gate.costumes_enabled ? 125 : 0) +
                           (want_stages && gate.stages_enabled ? stage_mb : 0) +
                           (*hooks.want_music && gate.music_enabled ? 105 : 0);
        if (est_mb > 0) {
          WrappedDisabled("Estimated disk space for selection: ~" + std::to_string(est_mb) + " MB");
        }
      }

      if (hooks.update_stages) {
        ImGui::BeginDisabled(hooks.music_busy || !(has_stages ? gate.stages_enabled : gate.costumes_enabled));
        if (ImGui::Button((std::string(kUpdateStagesButton) + "##doa2u").c_str())) hooks.defer(hooks.update_stages);
        ImGui::EndDisabled();
      }

      if (hooks.start_import) {
        const bool ready_to_import = gate.start_enabled;
        ImGui::BeginDisabled(!ready_to_import);
        if (ready_to_import) PushReadyImportColors();
        const std::string label = gate.button_label + "##doa2u";
        if (ImGui::Button(label.c_str())) hooks.defer(hooks.start_import);
        if (ready_to_import) ImGui::PopStyleColor(4);
        ImGui::EndDisabled();
        if (!gate.start_enabled && !gate.start_why.empty()) {
          const std::string start_why =
              (session_locked && !hooks.music_disabled_text.empty()) ? hooks.music_disabled_text : gate.start_why;
          WrappedDisabled(start_why);
        }
      }
      DrawMusicStatus(hooks, green, amber, red);
      break;
    }
    case Stage::kQueued:
    case Stage::kRunning: {
      Wrapped(std::string(kSectionTitle));
      if (flow.update()) {
        Wrapped(std::string(kUpdatingLine));
      } else {
        DrawDoa2uChosenLine(flow);
      }
      const Progress& p = flow.progress();
      ImGui::ProgressBar(float(ProgressFraction(p)), ImVec2(-1.0f, 0.0f));
      Wrapped(ProgressText(p));
      if (ImGui::Button("Cancel##doa2u")) flow.Cancel();
      DrawMusicStatus(hooks, green, amber, red);
      DrawStageTextures(hooks.textures, hooks.enabled, hooks.defer);
      break;
    }
    case Stage::kResult: {
      Wrapped(std::string(kSectionTitle));
      for (const ResultLine& line : flow.ResultScreen()) Wrapped(line.text, line.good ? &green : &red);
      DrawMusicStatus(hooks, green, amber, red);
      Notes(hooks);
      const bool restart = flow.result() && flow.result()->restart_needed;
      if (restart && hooks.restart && ImGui::Button("Restart now##doa2u")) hooks.restart();
      if (flow.back_offered() && ImGui::Button(flow.update() ? "Back##doa2u" : "Choose another...##doa2u")) flow.Back();  // X2's gate
      DrawStageTextures(hooks.textures, hooks.enabled, hooks.defer);
      break;
    }
  }
}

}  // namespace doa4::doa2u_import
