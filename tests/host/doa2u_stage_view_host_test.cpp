// Host test for DrawStageTextures (src/doa4_doa2u_import_view.cpp): what can be pressed in the choice of the DOA2U stages' textures,
// with the mouse and with a gamepad. It draws the real function with ImGui and tries every place, so a button that is not drawn, or
// that two of them share, is missed here. Built and run by run_doa2u_stage_view_test.bat (it needs ImGui of the SDK).
// Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#include <imgui.h>

#include <cstdio>
#include <set>
#include <string>

#include "../../src/doa4_doa2u_import_view.h"

static int g_failures = 0, g_checks = 0;
static std::string g_row;

using namespace doa4::doa2u_upscale;
using State = UpscaleJob::State;
using doa4::doa2u_stages::StageTextures;

static std::string g_pressed;  // of the last frames

static void Frame(const ChoiceView& view) {
  ChoiceHooks hooks;
  hooks.view = [&](bool) { return view; };
  hooks.choose = [](bool upscaled) { g_pressed += upscaled ? "upscaled " : "original "; };
  hooks.stop = [] { g_pressed += "stop "; };
  hooks.try_again = [] { g_pressed += "again "; };
  ImGui::NewFrame();
  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(ImVec2(640, 200));
  ImGui::Begin("test", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings);
  doa4::doa2u_import::DrawStageTextures(hooks, true, [](std::function<void()> fn) { fn(); });
  ImGui::End();
  ImGui::Render();
}

static void Open(const ChoiceView& view, bool pad) {
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();
  io.IniFilename = nullptr;
  io.DeltaTime = 1.0f / 60;
  io.DisplaySize = ImVec2(640, 200);
  if (pad) {
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
  }
  unsigned char* pixels;
  int w, h;
  io.Fonts->GetTexDataAsRGBA32(&pixels, &w, &h);
  io.Fonts->SetTexID(ImTextureID(1));
  g_pressed.clear();
  for (int i = 0; i < 3; ++i) Frame(view);
}

static std::string Names(const std::set<std::string>& names) {
  std::string out;
  for (const std::string& name : names) out += name;
  return out;
}

static std::string ByMouse(const ChoiceView& view) {
  Open(view, false);
  ImGuiIO& io = ImGui::GetIO();
  std::set<std::string> found;
  for (float y = 2; y < 200; y += 4) {
    for (float x = 4; x < 640; x += 8) {
      io.AddMousePosEvent(x, y);
      Frame(view);
      io.AddMouseButtonEvent(0, true);
      Frame(view);
      io.AddMouseButtonEvent(0, false);
      Frame(view);
      if (!g_pressed.empty()) found.insert(g_pressed);  // two at once would be one odd name
      g_pressed.clear();
    }
  }
  ImGui::DestroyContext();
  return Names(found);
}

static void Press(const ChoiceView& view, ImGuiKey key) {
  ImGui::GetIO().AddKeyEvent(key, true);
  for (int i = 0; i < 2; ++i) Frame(view);
  ImGui::GetIO().AddKeyEvent(key, false);
  for (int i = 0; i < 2; ++i) Frame(view);
}

static std::string ByPad(const ChoiceView& view) {
  Open(view, true);
  const auto press = [&](ImGuiKey key) { Press(view, key); };
  std::set<std::string> found;
  for (int row = 0; row < 6; ++row) {
    for (int column = 0; column < 3; ++column) {
      press(ImGuiKey_GamepadFaceDown);
      if (!g_pressed.empty()) found.insert(g_pressed);
      g_pressed.clear();
      press(ImGuiKey_GamepadDpadRight);
    }
    for (int column = 0; column < 3; ++column) press(ImGuiKey_GamepadDpadLeft);
    press(ImGuiKey_GamepadDpadDown);
  }
  ImGui::DestroyContext();
  return Names(found);
}

static void Row(const char* row, const ChoiceInput& in, const std::string& expected) {
  g_row = row;
  const ChoiceView view = DescribeChoice(in);
  for (const auto& [how, actual] : {std::pair(std::string("mouse"), ByMouse(view)), std::pair(std::string("gamepad"), ByPad(view))}) {
    ++g_checks;
    if (actual == expected) continue;
    ++g_failures;
    std::printf("FAIL [%s] %s: [%s], expected [%s]\n", row, how.c_str(), actual.c_str(), expected.c_str());
  }
}

// Presses `button` in `before` by gamepad; the screen then shows `after`, and A is pressed again without a move.
static void Then(const char* row, const ChoiceInput& before, const std::string& button, const ChoiceInput& after, const std::string& expected) {
  const ChoiceView first = DescribeChoice(before), second = DescribeChoice(after);
  Open(first, true);
  bool found = false;
  for (int i = 0; i < 18 && !found; ++i) {  // rows of up to three buttons, from the top
    g_pressed.clear();
    Press(first, ImGuiKey_GamepadFaceDown);
    found = g_pressed == button;
    if (found) break;
    Press(first, i % 3 == 2 ? ImGuiKey_GamepadDpadDown : ImGuiKey_GamepadDpadRight);
    if (i % 3 == 2) {
      for (int back = 0; back < 3; ++back) Press(first, ImGuiKey_GamepadDpadLeft);
    }
  }
  g_pressed.clear();
  for (int i = 0; i < 3; ++i) Frame(second);
  Press(second, ImGuiKey_GamepadFaceDown);
  ++g_checks;
  if (!found || g_pressed != expected) {
    ++g_failures;
    std::printf("FAIL [%s] %s: [%s], expected [%s]\n", row, found ? "then A" : "the first button was not found", g_pressed.c_str(), expected.c_str());
  }
  ImGui::DestroyContext();
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  ChoiceInput in;
  in.extras = in.can_import = true;
  in.setting = "upscaled";
  in.started_with = StageTextures::kUpscaled;
  in.set.readable = in.set.sources = true;
  in.line = "a line";
  in.state = State::kWaiting;
  Row("waiting", in, "original stop ");
  const ChoiceInput waiting = in;
  in.try_again = true;
  Row("waiting_longer", in, "again original stop ");  // the player can wait no more, or not wait any longer
  const ChoiceInput longer = in;
  in.state = State::kOff;
  Row("stopped", in, "again original ");
  const ChoiceInput stopped = in;
  Then("stop_then_a", waiting, "stop ", stopped, "again ");
  Then("again_then_a", stopped, "again ", waiting, "stop ");
  Then("longer_stop_then_a", longer, "stop ", stopped, "again ");
  Then("longer_again_then_a", longer, "again ", waiting, "stop ");  // its own button is gone
  in.try_again = false;
  in.state = State::kDone;
  Row("done", in, "original ");
  in.setting = "original";
  Row("original", in, "upscaled ");
  in.config_locked = true;
  Row("locked", in, "");
  in.config_locked = false;
  in.supported = false;
  Row("not_shown", in, "");
  in = {};
  in.setting = "upscaled";
  Row("first_run", in, "original ");
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
