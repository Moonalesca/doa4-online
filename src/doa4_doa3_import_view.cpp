// The DOA3 one-pick import's ImGui view. See doa4_doa3_import_view.h.

#include "doa4_doa3_import_view.h"

#include <imgui.h>

#include <string>

#include "doa4_jukebox_import_gate.h"
#include "doa4_utf8.h"

namespace doa4::doa3_import {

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
    if (hooks.cancel_music && ImGui::Button("Cancel music##doa3")) hooks.cancel_music();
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

void Section(Flow& flow, const DrawHooks& hooks, bool choose_enabled) {
  Wrapped(std::string(kSectionTitle));
  // Copy per frame: DownloadNote() returns a reference into a cache that the next Finish resets.
  const std::string note = flow.DownloadNote();
  if (!note.empty()) Wrapped(note);
  ImGui::BeginDisabled(!choose_enabled);
  if (ImGui::Button("Choose disc image (.iso)...##doa3")) hooks.defer([&flow] { flow.ChooseImage(); });
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("or");
  ImGui::SameLine();
  if (ImGui::Button("Choose DOA3 folder...##doa3")) hooks.defer([&flow] { flow.ChooseFolder(); });
  ImGui::EndDisabled();
  DrawDoa3ChosenLine(flow);
  if (!flow.source().empty() && choose_enabled) {
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear##doa3")) flow.Clear();
  }
  Notes(hooks);
}

}  // namespace

void DrawDoa3ChosenLine(const Flow& flow) {
  if (flow.source().empty()) return;
  Wrapped(std::string(kChosenPrefix) + Utf8(flow.source()));
}

void DrawDoa3Import(Flow& flow, const DrawHooks& hooks) {
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), green(0.55f, 0.9f, 0.55f, 1.0f), amber(1.0f, 0.8f, 0.4f, 1.0f);
  // Distinct ID scope so DOA2U and DOA3 sections on the same Esc -> Extras tab never collide on button labels.
  ImGui::PushID("doa3_import");
  switch (flow.stage()) {
    case Stage::kChoose: {
      const bool has_checks = hooks.want_costumes && hooks.want_music;
      if (!has_checks) {
        const bool legacy_enabled = hooks.enabled && hooks.costumes_enabled;
        Section(flow, hooks, legacy_enabled);
        if (hooks.start_import) {
          const bool ready_to_import = legacy_enabled && !flow.source().empty();
          ImGui::BeginDisabled(!ready_to_import);
          if (ready_to_import) PushReadyImportColors();
          const std::string label =
              (hooks.import_label.empty() ? std::string("Import") : hooks.import_label) + "##doa3";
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
      const jukebox_import::CheckGate gate = jukebox_import::EvaluateGate(
          jukebox::Game::kDoa3, !flow.source().empty(), *hooks.want_costumes, *hooks.want_music,
          costume_why, session_locked, hooks.music_busy);
      const bool choose_enabled = !hooks.music_busy && (gate.costumes_enabled || gate.music_enabled);
      Section(flow, hooks, choose_enabled);

      ImGui::BeginDisabled(hooks.music_busy || !gate.costumes_enabled);
      ImGui::Checkbox("Costumes (92 outfits, ~50 MB packed)##doa3_costumes", hooks.want_costumes);
      ImGui::EndDisabled();
      if (!gate.costumes_enabled && !gate.costumes_why.empty()) {
        WrappedDisabled(gate.costumes_why);
      }

      ImGui::BeginDisabled(hooks.music_busy || !gate.music_enabled);
      ImGui::Checkbox("Music tracks (26 songs, ~40 MB Opus)##doa3_music", hooks.want_music);
      ImGui::EndDisabled();
      if (!gate.music_enabled && !hooks.music_busy) {
        WrappedDisabled(hooks.music_disabled_text.empty() ? gate.music_why : hooks.music_disabled_text);
      }

      {
        const int est_mb = (*hooks.want_costumes && gate.costumes_enabled ? 50 : 0) +
                           (*hooks.want_music && gate.music_enabled ? 40 : 0);
        if (est_mb > 0) {
          WrappedDisabled("Estimated disk space for selection: ~" + std::to_string(est_mb) + " MB");
        }
      }

      if (hooks.start_import) {
        const bool ready_to_import = gate.start_enabled;
        ImGui::BeginDisabled(!ready_to_import);
        if (ready_to_import) PushReadyImportColors();
        const std::string label = gate.button_label + "##doa3";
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
      DrawDoa3ChosenLine(flow);
      const Progress& p = flow.progress();
      ImGui::ProgressBar(float(ProgressFraction(p)), ImVec2(-1.0f, 0.0f));
      Wrapped(ProgressText(p));
      if (ImGui::Button("Cancel##doa3")) flow.Cancel();
      DrawMusicStatus(hooks, green, amber, red);
      break;
    }
    case Stage::kResult: {
      Wrapped(std::string(kSectionTitle));
      const bool ready = flow.result() && flow.result()->outcome == Outcome::kReady;
      for (const std::string& line : flow.ResultLines()) Wrapped(line, ready ? &green : &red);
      DrawMusicStatus(hooks, green, amber, red);
      Notes(hooks);
      if (ready && hooks.restart && ImGui::Button("Restart now##doa3")) hooks.restart();
      if (flow.back_offered() && ImGui::Button("Choose another...##doa3")) flow.Back();
      break;
    }
  }
  ImGui::PopID();
}

}  // namespace doa4::doa3_import
