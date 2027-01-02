// The first-run setup screen's logic, without ImGui: choose a disc image or
// an extracted folder, check it, pick where to extract, extract with progress
// and cancel. Every outside effect (file dialogs, the worker thread, the
// checks, the copy) is injected, so the host test drives it synchronously.
//
// Threading: every Flow method and every `post`ed callback runs on the UI
// thread; `run_async` work runs on a worker and touches only its arguments,
// the cancel flag and the progress snapshot (locked). The owner (the setup
// dialog) joins the worker and drops pending posts before destroying a Flow.

#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <optional>
#include <string>

#include "doa4_gamefiles.h"

namespace doa4::setup {

// Space asked for beyond the image's file bytes (file-system overhead and the
// one .part file being written).
inline constexpr uint64_t kSpaceSlack = 64ull << 20;

enum class Stage {
  kChoose,      // the two buttons (and a message, if any)
  kChecking,    // reading an image or folder
  kTarget,      // an image was accepted: where to extract it
  kExtracting,  // copying, with progress and Cancel
  kFinished,    // a folder was chosen (done was called)
};

struct Effects {
  // File dialogs (UI thread); nullopt = the user cancelled.
  std::function<std::optional<std::filesystem::path>(const std::filesystem::path& start)> pick_iso;
  std::function<std::optional<std::filesystem::path>(const std::filesystem::path& start)>
      pick_folder;
  std::function<void(std::function<void()> work)> run_async;  // on the worker
  std::function<void(std::function<void()> fn)> post;         // back to the UI thread
  std::function<gamefiles::ImageCheck(const std::filesystem::path& iso)> check_image;
  std::function<gamefiles::Verdict(const std::filesystem::path& dir)> check_folder;
  std::function<gamefiles::TargetState(const std::filesystem::path& target)> inspect_target;
  std::function<std::optional<uint64_t>(const std::filesystem::path& target)> free_bytes;
  std::function<gamefiles::ExtractResult(
      const std::filesystem::path& iso, const xdvdfs::Volume& volume,
      const std::filesystem::path& target, const std::atomic<bool>& cancel,
      const std::function<void(const gamefiles::Progress&)>& progress)>
      extract;
  // The game files are in this folder (checked, or just extracted and
  // verified). Called once, on the UI thread.
  std::function<void(const std::filesystem::path& folder)> done;
  // When non-empty, overrides the default <iso_dir>/DOA4 extraction target.
  std::filesystem::path default_extract_dir;
};

class Flow {
 public:
  explicit Flow(Effects effects) : fx_(std::move(effects)) {}

  void ChooseImage();   // file dialog, then check (async)
  void ChooseFolder();  // folder dialog, then check (async)
  // Folder dialog for the extraction target: an empty folder is used as it
  // is; any other gets a new DOA4 folder inside it.
  void ChangeTarget();
  void Extract();       // only when CanExtract()
  void Cancel();        // while extracting
  void Back();          // from the target stage to the start

  Stage stage() const { return stage_; }
  // The last refusal or failure (UTF-8; empty when none). Cleared when the
  // user starts another choice.
  const std::string& message() const { return message_; }
  const std::filesystem::path& image() const { return image_; }
  const std::filesystem::path& target() const { return target_; }
  uint64_t need_bytes() const { return volume_.file_bytes + kSpaceSlack; }
  std::optional<uint64_t> free_bytes() const { return free_; }
  // Why the target cannot be used (empty when it can).
  const std::string& target_note() const { return target_note_; }
  bool CanExtract() const { return stage_ == Stage::kTarget && target_note_.empty(); }
  gamefiles::Progress progress() const;

 private:
  void OnImageChecked(const std::filesystem::path& iso, gamefiles::ImageCheck check);
  void OnFolderChecked(const std::filesystem::path& dir, gamefiles::Verdict verdict);
  void OnExtracted(gamefiles::ExtractResult result);
  void InspectTarget();

  Effects fx_;
  Stage stage_ = Stage::kChoose;
  std::string message_;
  std::filesystem::path image_, target_, last_dir_;
  xdvdfs::Volume volume_;
  std::optional<uint64_t> free_;
  std::string target_note_;
  std::atomic<bool> cancel_{false};
  mutable std::mutex progress_mutex_;
  gamefiles::Progress progress_;
};

// The DOA4_SETUP_TEST switch (see doa4_setup_dialog.h): "folder=<path>" or
// "iso=<path>|target=<path>" (ASCII paths), each optionally with "doax2=<path>" (the
// swimsuit source: a folder or an image) or "doax2=skip" (no swimsuits). Unset or
// malformed: nothing set. active() means the DOA4 part is scripted; doax2_active() the
// DOAX2 part, so "doax2=skip" alone is a valid script for the start-up offer.
// "doa2u=again" or "doa2u=skip" (one-pick Task 5b fix 1) presses one of the DOA2U start-up offer's two buttons; any other
// doa2u= value is malformed.
// "doa3=again" or "doa3=skip" presses one of the DOA3 start-up offer's two buttons; any other doa3= value is malformed.
struct TestScript {
  std::optional<std::filesystem::path> folder, iso, target;
  std::optional<std::filesystem::path> doax2;  // "doax2=<path>"
  bool doax2_skip = false;                     // "doax2=skip"
  enum class Doa2u : uint8_t { kNone, kAgain, kSkip } doa2u = Doa2u::kNone;  // "doa2u=again|skip"
  enum class Doa3 : uint8_t { kNone, kAgain, kSkip } doa3 = Doa3::kNone;     // "doa3=again|skip"
  bool active() const { return folder.has_value() || (iso.has_value() && target.has_value()); }
  bool doax2_active() const { return doax2.has_value() || doax2_skip; }
  bool doa2u_active() const { return doa2u != Doa2u::kNone; }
  bool doa3_active() const { return doa3 != Doa3::kNone; }
};
TestScript ParseTestScript(const char* value);
// The DOA2U offer's scripted press, as SetupDialog::FinishDoa2uOffer(skip) takes it: nullopt = no doa2u= step (the offer
// waits); false = "Import the DOA2U costumes and stages again"; true = "Start without importing".
std::optional<bool> Doa2uOfferPress(const TestScript& script);
// The DOA3 offer's scripted press, as SetupDialog::FinishDoa3Offer(skip) takes it: nullopt = no doa3= step (the offer
// waits); false = "Import the DOA3 costumes again"; true = "Start without DOA3 costumes".
std::optional<bool> Doa3OfferPress(const TestScript& script);

// "7.5 GB" (GiB, one decimal).
std::string FormatGB(uint64_t bytes);

// What the screen says for a refused image (`image` true) or folder.
std::string VerdictMessage(gamefiles::Verdict verdict, bool image);

}  // namespace doa4::setup
