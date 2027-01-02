// See doa4_doa2u_stage_choice.h.

#include "doa4_doa2u_stage_choice.h"

#include <future>
#include <memory>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace doa4::doa2u_upscale {

using doa2u_importer::Need;
using doa2u_stages::StageTextures;

UpscaleGate GateOf(const GateInput& in) {
  UpscaleGate gate;
  gate.fight = !in.guest_ready || !(in.scene == 1 || (in.scene == 3 && in.replay == 0));
  gate.online = in.in_room || in.online_word != 0 || in.lobby_past_hosting;
  gate.importing = in.doa2u_import || in.doa3_import;
  return gate;
}

bool StagesLockHeld(const std::filesystem::path& user_data) {
  const std::filesystem::path lock = user_data / "stages_work" / "doa2u.lock";
#if defined(_WIN32)
  const HANDLE file = CreateFileW(lock.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return false;
  char byte = 0;
  DWORD read = 0;
  const bool held = !ReadFile(file, &byte, 1, &read, nullptr) && GetLastError() == ERROR_LOCK_VIOLATION;
  CloseHandle(file);
  return held;
#else
  const int file = ::open(lock.c_str(), O_RDONLY | O_CLOEXEC);
  if (file < 0) return false;
  const bool held = ::flock(file, LOCK_SH | LOCK_NB) != 0 && errno == EWOULDBLOCK;  // any other error: not held, and the importer refuses with `no-lock`
  ::close(file);  // lets go of it
  return held;
#endif
}

bool AskForLock(UpscaleJob::State state, const UpscaleGate& gate) {
  return state == UpscaleJob::State::kWaiting && !gate.fight && !gate.online && !gate.importing;
}

bool LockWatch::Held(const std::function<double()>& clock, bool ask, const std::function<bool()>& held) {
  if (!ask) return false;
  if (!answered_ || clock() - *answered_ >= 1.0) {
    held_ = held();
    answered_ = clock();
  }
  return held_;
}

bool ReadAgain(std::chrono::steady_clock::duration since, bool guest_ready, const UpscaleGate& gate) {
  return since >= std::chrono::seconds(1) && (!guest_ready || (!gate.fight && !gate.online));
}

void StartAfter(std::thread& worker, std::function<void()> work) {
  if (worker.joinable()) worker.join();
  worker = std::thread(std::move(work));
}

bool RunThereAndWait(const std::function<void(std::function<void()>)>& post, std::function<void()> work, const std::function<bool()>& give_up,
                     std::chrono::milliseconds bound) {
  const auto done = std::make_shared<std::promise<void>>();
  const std::future<void> ended = done->get_future();
  post([done, work = std::move(work)] {
    work();
    done->set_value();
  });
  const auto until = std::chrono::steady_clock::now() + bound;
  while (ended.wait_for(std::chrono::milliseconds(20)) != std::future_status::ready) {
    if (give_up() || std::chrono::steady_clock::now() >= until) return false;
  }
  return true;
}

ChoiceView DescribeChoice(const ChoiceInput& in) {
  ChoiceView v;
  const bool stages = in.set.readable || in.set.unread;
  v.shown = in.supported && (!in.extras || stages || in.importing || in.can_import);
  if (!v.shown) return v;
  v.enabled = !in.config_locked;
  v.title = in.extras ? kTexturesTitleExtras : kTexturesTitle;
  const StageTextures chosen = doa2u_stages::StageTexturesOf(in.setting);
  v.upscaled = chosen == StageTextures::kUpscaled;

  const bool made = in.set.readable && in.set.upscaled;
  const bool possible = in.vulkan && in.upscaler != Need::kMissing;
  v.original_text = "as on the disc";
  v.upscaled_text = "sharper";
  if (!made && !in.vulkan) {
    v.upscaled_text += ", but not possible on this PC: its graphics driver has no Vulkan";
  } else if (!made && !possible) {
    v.upscaled_text += ", but not possible here";
    if (!in.extras || in.state != UpscaleJob::State::kRefused || in.line.empty()) {  // else the line says what is missing
      v.upscaled_text += ": the upscaler is missing from this game folder";
    }
  } else if (!made) {
    if (in.state != UpscaleJob::State::kRefused) {  // else the line says why not
      v.upscaled_text += "; made by your graphics chip";
      if (!stages) v.upscaled_text += " after the import";
    }
    if (in.upscaler == Need::kDownload) {
      v.upscaled_text += " (" + std::to_string((in.upscaler_bytes + 500000) / 1000000) + " MB download)";
    }
  }
  if (in.extras) {
    v.line = in.line;
    if (v.line.empty() && v.upscaled && possible && !made && in.set.readable && !in.set.sources && !in.importing) {
      v.line = kNeedsImportText;
    }
    if (in.update_offered && v.line.starts_with(kNeedsImportText)) v.line.replace(0, kNeedsImportText.size(), kNeedsUpdateText);
    // The job has no line between an import and its next look at the files: then no button either.
    v.stop = !in.line.empty() && (in.state == UpscaleJob::State::kWaiting || in.state == UpscaleJob::State::kDownloading ||
                                  in.state == UpscaleJob::State::kRunning);
    v.try_again = !in.line.empty() && in.try_again;
  }
  // Of upscaled textures that are not there yet, or not in their place, the line says what comes.
  const bool line_says = v.upscaled && (!made || (in.set.waits && !v.line.empty()));
  if (in.started_with && *in.started_with != chosen && !line_says) v.next_start = kFromNextStart;
  if (!in.save_error.empty()) v.error = "The choice could not be saved: " + in.save_error;
  return v;
}

void SaveError::Set(std::string error, std::string setting) {
  error_ = std::move(error);
  setting_ = std::move(setting);
}
const std::string& SaveError::For(std::string_view setting) {
  if (setting != setting_) error_.clear();
  return error_;
}

}  // namespace doa4::doa2u_upscale
