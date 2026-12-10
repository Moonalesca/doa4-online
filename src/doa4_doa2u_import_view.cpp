// The DOA2U one-pick import's ImGui view. See doa4_doa2u_import_view.h.

#include "doa4_doa2u_import_view.h"

#include <imgui.h>

#include <string>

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

void Notes(const DrawHooks& hooks) {
  for (const std::string& note : hooks.notes) {
    if (!note.empty()) Wrapped(note);
  }
}

void Section(Flow& flow, const DrawHooks& hooks) {
  Wrapped(std::string(kSectionTitle));
  // P11: the download note, right under the title, when a download is due (a release exe without its importer). A copy
  // per frame: DownloadNote() returns a reference into a cache that the next Finish resets (T3-m4).
  const std::string note = flow.DownloadNote();
  if (!note.empty()) Wrapped(note);
  ImGui::BeginDisabled(!hooks.enabled);
  if (ImGui::Button("Choose disc image (.iso)...##doa2u")) hooks.defer([&flow] { flow.ChooseImage(); });
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("or");
  ImGui::SameLine();
  if (ImGui::Button("Choose DOA2U folder...##doa2u")) hooks.defer([&flow] { flow.ChooseFolder(); });
  ImGui::EndDisabled();
  DrawDoa2uChosenLine(flow);
  if (!flow.source().empty() && hooks.enabled) {
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear##doa2u")) flow.Clear();
  }
  Notes(hooks);
}

}  // namespace

void DrawDoa2uChosenLine(const Flow& flow) {
  if (flow.source().empty()) return;
  Wrapped(std::string(kChosenPrefix) + Utf8(flow.source()));
}

void DrawDoa2uImport(Flow& flow, const DrawHooks& hooks) {
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), green(0.55f, 0.9f, 0.55f, 1.0f);
  switch (flow.stage()) {
    case Stage::kChoose:
      Section(flow, hooks);
      if (hooks.start_import) {
        ImGui::BeginDisabled(!hooks.enabled || flow.source().empty());
        const std::string label = (hooks.import_label.empty() ? std::string("Import") : hooks.import_label) + "##doa2u";
        if (ImGui::Button(label.c_str())) hooks.defer(hooks.start_import);
        ImGui::EndDisabled();
      }
      if (!hooks.enabled && !hooks.disabled_text.empty()) Wrapped(hooks.disabled_text);
      break;
    case Stage::kQueued:
    case Stage::kRunning: {
      Wrapped(std::string(kSectionTitle));
      DrawDoa2uChosenLine(flow);
      const Progress& p = flow.progress();
      ImGui::ProgressBar(float(ProgressFraction(p)), ImVec2(-1.0f, 0.0f));
      Wrapped(ProgressText(p));
      if (ImGui::Button("Cancel##doa2u")) flow.Cancel();
      break;
    }
    case Stage::kResult: {
      Wrapped(std::string(kSectionTitle));
      const bool ready = flow.result() && flow.result()->outcome == Outcome::kReady;
      for (const std::string& line : flow.ResultLines()) Wrapped(line, ready ? &green : &red);
      Notes(hooks);
      if (ready && hooks.restart && ImGui::Button("Restart now##doa2u")) hooks.restart();
      if (flow.back_offered() && ImGui::Button("Choose another...##doa2u")) flow.Back();  // X2's gate
      break;
    }
  }
}

}  // namespace doa4::doa2u_import
