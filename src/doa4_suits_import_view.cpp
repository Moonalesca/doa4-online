// The DOAX2 swimsuit import's ImGui view. See doa4_suits_import_view.h.

#include "doa4_suits_import_view.h"

#include <imgui.h>

#include <string>

#include "doa4_jukebox_import_gate.h"
#include "doa4_utf8.h"

namespace doa4::suits_import {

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
    if (hooks.cancel_music && ImGui::Button("Cancel music##suits")) hooks.cancel_music();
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

void Section(Flow& flow, const DrawHooks& hooks, bool choose_enabled) {
  Wrapped(std::string(kSectionTitle));
  ImGui::BeginDisabled(!choose_enabled);
  if (ImGui::Button("Choose disc image (.iso)...##suits")) hooks.defer([&flow] { flow.ChooseImage(); });
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("or");
  ImGui::SameLine();
  if (ImGui::Button("Choose extracted folder...##suits")) hooks.defer([&flow] { flow.ChooseFolder(); });
  ImGui::EndDisabled();
  DrawSuitChosenLine(flow);
  if (!flow.source().empty() && choose_enabled) {
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear##suits")) flow.Clear();
  }
  Wrapped(std::string(kUnlockNote));
  Wrapped("Also imports Head, Eyes, and Feet accessories when itm.afs is present.");
}

}  // namespace

void DrawSuitChosenLine(const Flow& flow) {
  if (flow.source().empty()) return;
  Wrapped(std::string(kChosenPrefix) + Utf8(flow.source()));
}

void DrawSuitImport(Flow& flow, const DrawHooks& hooks) {
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), green(0.55f, 0.9f, 0.55f, 1.0f), amber(1.0f, 0.8f, 0.4f, 1.0f);
  switch (flow.stage()) {
    case Stage::kChoose: {
      const bool has_checks = hooks.want_costumes && hooks.want_music;
      if (!has_checks) {
        Section(flow, hooks, hooks.costumes_enabled);
        if (hooks.start_import) {
          const bool ready_to_import = hooks.costumes_enabled && !flow.source().empty();
          ImGui::BeginDisabled(!ready_to_import);
          if (ready_to_import) PushReadyImportColors();
          const std::string label =
              (hooks.import_label.empty() ? std::string("Import") : hooks.import_label) + "##suits";
          if (ImGui::Button(label.c_str())) hooks.defer(hooks.start_import);
          if (ready_to_import) ImGui::PopStyleColor(4);
          ImGui::EndDisabled();
        }
        if (!hooks.costumes_enabled && !hooks.costumes_disabled_text.empty()) {
          WrappedDisabled(hooks.costumes_disabled_text);
        }
        DrawMusicStatus(hooks, green, amber, red);
        break;
      }

      const bool session_locked = !hooks.music_enabled && !hooks.music_busy;
      const std::string costume_why =
          hooks.costumes_enabled ? std::string()
                                 : (hooks.costumes_disabled_text.empty() ? std::string("unavailable")
                                                                         : hooks.costumes_disabled_text);
      const jukebox_import::CheckGate gate = jukebox_import::EvaluateGate(
          jukebox::Game::kDoaX2, !flow.source().empty(), *hooks.want_costumes, *hooks.want_music,
          costume_why, session_locked, hooks.music_busy);
      const bool choose_enabled = !hooks.music_busy && (gate.costumes_enabled || gate.music_enabled);
      Section(flow, hooks, choose_enabled);

      ImGui::BeginDisabled(hooks.music_busy || !gate.costumes_enabled);
      ImGui::Checkbox("Swimsuits & accessories (~215 MB packed)##suits_costumes", hooks.want_costumes);
      ImGui::EndDisabled();
      if (!gate.costumes_enabled && !gate.costumes_why.empty()) {
        WrappedDisabled(gate.costumes_why);
      }

      ImGui::BeginDisabled(hooks.music_busy || !gate.music_enabled);
      ImGui::Checkbox("Music tracks (21 songs, ~35 MB Opus)##suits_music", hooks.want_music);
      ImGui::EndDisabled();
      if (!gate.music_enabled && !hooks.music_busy) {
        WrappedDisabled(hooks.music_disabled_text.empty() ? gate.music_why : hooks.music_disabled_text);
      }

      {
        const int est_mb = (*hooks.want_costumes && gate.costumes_enabled ? 215 : 0) +
                           (*hooks.want_music && gate.music_enabled ? 35 : 0);
        if (est_mb > 0) {
          WrappedDisabled("Estimated disk space for selection: ~" + std::to_string(est_mb) + " MB");
        }
      }

      if (hooks.start_import) {
        const bool ready_to_import = gate.start_enabled;
        ImGui::BeginDisabled(!ready_to_import);
        if (ready_to_import) PushReadyImportColors();
        const std::string label = gate.button_label + "##suits";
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
    case Stage::kRunning: {
      DrawSuitChosenLine(flow);
      const suitconv::Progress p = flow.progress();
      ImGui::ProgressBar(float(p.fraction), ImVec2(-1.0f, 0.0f));
      ImGui::TextUnformatted(PhaseText(p).c_str());
      if (ImGui::Button("Cancel##suits")) flow.Cancel();
      DrawMusicStatus(hooks, green, amber, red);
      break;
    }
    case Stage::kResult: {
      const bool good = flow.result() && (flow.result()->outcome == suitconv::Outcome::kImported ||
                                          flow.result()->outcome == suitconv::Outcome::kImportedWithSkips ||
                                          flow.result()->outcome == suitconv::Outcome::kSwapPending);
      const auto* acc = (flow.result() && flow.result()->accessories) ? &*flow.result()->accessories : nullptr;
      const bool acc_warn = good && acc &&
                            (acc->status == acc::AccJobStatus::kSkippedNoItm ||
                             acc->status == acc::AccJobStatus::kWrongDisc ||
                             acc->status == acc::AccJobStatus::kReadError ||
                             acc->status == acc::AccJobStatus::kFailed);
      for (const std::string& line : flow.ResultLines()) {
        const ImVec4* col = good ? &green : &red;
        if (acc_warn && (line.rfind("Accessories", 0) == 0 || line.find("Accessories skipped") != std::string::npos)) {
          col = &amber;
        }
        Wrapped(line, col);
      }
      DrawMusicStatus(hooks, green, amber, red);
      if (flow.auto_start()) {
        hooks.start_game();
        ImGui::TextUnformatted("Starting...");
        break;
      }
      if (flow.mode() == Mode::kMenu) {
        if (flow.restart_needed() && hooks.restart && ImGui::Button("Restart now##suits")) hooks.restart();
        if (flow.can_retry() || !flow.restart_needed()) {  // an ending with nothing to retry still lets the player go back
          if (flow.restart_needed() && hooks.restart) ImGui::SameLine();
          if (ImGui::Button("Choose another...##suits")) flow.Back();
        }
        break;
      }
      if (ImGui::Button("Start the game##suits")) hooks.start_game();
      if (flow.can_retry()) {
        ImGui::SameLine();
        if (ImGui::Button("Choose another...##suits")) flow.Back();
      }
      break;
    }
  }
}

}  // namespace doa4::suits_import
