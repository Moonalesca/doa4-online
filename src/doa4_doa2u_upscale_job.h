// The upscaling of the DOA2U stages' textures in the background: the importer's command `upscale`
// (tools/doa2u_importer/stages/upscale.py) as a hidden child while the player is in the menus. No screens here. Every outside
// effect is handed in, so the host test (tests/host/doa2u_upscale_job_host_test.cpp) drives it with fakes.
//
// Due: Want(true); the newest set of stages (the one that waits for the next start, else the installed one) can be read and has a
// stage without upscaled textures; and the DOA2U files of the last import are still there. Else nothing is started and nothing is
// downloaded. Files are read for that only when something may have changed: at the start, after a child, after an import, and
// after Want and TryAgain.
// Start: once the gate has been open for kOpenSeconds without a break. First the packages that are due (the importer and the upscaler,
// each by its own pin), then the child. A download that a closed gate cut off waits longer the next time: 20 s, then twice as long after
// each further one, kMostOpenSeconds at most. A finished download, TryAgain and a new start of the game end that. What the player
// ended with Stop or the setting does not count. The child needs 10 s, always.
// Stop: a gate that closes ends the child, with everything it started, and a running download in that same Tick. The download has to
// start from its beginning the next time, since GetPackage cannot go on where it was. So be it: the fight comes first. A new start
// comes only when the old child is really gone.
// Never again and again: whatever a child or a download came to is final until TryAgain, a changed set after an import, or the next
// start of the game. Only two things go on by themselves: what this job ended itself (after the gate was open again), and `locked`
// (after kLockedSeconds). A set that cannot be read right now is not an answer either: it is looked at again every kUnreadSeconds,
// while the gate is open.
//
// Threads: every method of UpscaleJob runs on the UI thread. One worker at a time (UpscaleEffects::run_async) makes the downloads,
// starts the child, reads its log and judges it. It holds copies of the effects and a shared block, never the job, so it may outlive
// both the job and the app. Stopper() gives a function for the import's worker: it holds the shared block alone and may be called
// from any thread at any time, also after the job is gone.
// The job is never "busy" for hosting, joining, updating or quitting. It exists only in a lobby process.
#pragma once

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_doa2u_import_flow.h"
#include "doa4_doa2u_importer_get.h"

namespace doa4::doa2u_upscale {

inline constexpr double kOpenSeconds = 10.0;
inline constexpr double kLockedSeconds = 5 * 60.0;
inline constexpr double kUnreadSeconds = 30.0;
inline constexpr double kMostOpenSeconds = 300.0;

struct UpscaleGate {
  // Anywhere but on the title and in the menus: false only while the scene byte 0x830AD1B2 is 1, or is 3 with the replay byte
  // 0x83036A30 at 0 (GateInput has the table). Scene 1 includes the title's film and demo fights, which nobody plays. True while a
  // fight loads, in its result, and in any scene that nobody has seen. Not the byte 0x82FCC952: that is the camera's state, which is 2 in
  // every menu too.
  bool fight = false;
  bool online = false;  // in a DOA ONLINE room, the game's own online word, or a PC netplay lobby past hosting
  // An import is queued or runs, DOA3's too: true from the moment it is queued until its result has been posted. What it brought is
  // looked at when this ends and the two above are false: the look reads files on the UI thread.
  bool importing = false;
  // The lock file of the stages (stages_work/doa2u.lock) is held. Our own child holds it too for as long as it runs, so this only
  // keeps a start back and never ends anything. A second copy of the game that comes later is refused by the lock itself.
  bool other_copy = false;
};

// Also where nothing is started because the kept files are gone (doa4_doa2u_stage_choice.cpp).
inline constexpr std::string_view kNeedsImportText = "Upscaling needs the DOA2U stages to be imported from the disc again.";
// Instead of it where an update without the disc is offered. DescribeChoice decides that, for the job's line too.
inline constexpr std::string_view kNeedsUpdateText = "Upscaling needs the DOA2U stages to be updated or imported again.";

// The newest set of stages, as far as this job needs to know.
struct NewestSet {
  bool unread = false;        // there may be one, and it cannot be read right now: nothing else here counts
  bool readable = false;      // there is one, with at least one stage
  bool waits = false;         // it is put in place at the next start of the game
  bool upscaled = false;      // each of its stages has upscaled textures
  bool sources = false;       // the DOA2U files that an import kept are there
  std::string id;             // of its manifest; another one: the set has changed. "" when not readable
};
NewestSet ReadNewestSet(const std::filesystem::path& user_data);

// doa2u_importer::GetPackage with the package's deps bound (GameDeps(package)).
using GetPackageFn = std::function<doa2u_importer::GetResult(
    const doa2u_importer::Package& package, const std::filesystem::path& exe_folder, const doa2u_importer::Pin& pin,
    const std::function<bool()>& cancelled, const std::function<void(const doa2u_importer::GetProgress&)>& progress)>;

struct UpscaleEffects {
  // The worker calls these two and may outlive the app: they capture nothing of it, nor does the Job.
  doa2u_import::StartJobFn start_job;  // doa2u_import::StartChildJob
  GetPackageFn get_package;
  std::function<void(std::function<void()>)> run_async;  // runs the worker on another thread. The one before has ended by then
  // UI thread. Free bytes on the drive of the folder, nullopt: not known (the check is left out). Empty: filesystem::space.
  std::function<std::optional<uint64_t>(const std::filesystem::path&)> free_bytes;
  std::function<NewestSet()> newest_set;        // UI thread. Empty: ReadNewestSet of the user data
  std::function<std::string()> stamp;           // UI thread. For the log's name. Empty: LocalStamp
  std::function<void(const std::string&)> log;  // UI thread
  int poll_ms = 250;                            // how often the worker looks at the child and its log
  std::chrono::milliseconds stop_bound{10000};  // the most that Stopper()'s function waits
  std::chrono::milliseconds stuck_after{60000};  // so long may a child, or what it started, take to end
};

struct UpscaleSetup {
  std::filesystem::path exe_folder, user_data, game_root;
  // The game's own adapter name and driver version. A saved refusal counts for this text only.
  std::string adapter;
  // Empty in a self-built game, which uses the folders beside it and never downloads (GameReleasePin, UpscalerPin).
  std::optional<doa2u_importer::Pin> importer_pin, upscaler_pin;
};

class UpscaleJob {
 public:
  enum class State {
    kOff,          // not wanted, not due, stopped by the player, or shut down
    kWaiting,      // it goes on by itself
    kDownloading,
    kRunning,
    kDone,
    kRefused       // it does not go on by itself in this session, or an old child cannot be ended
  };
  UpscaleJob(UpscaleSetup setup, UpscaleEffects effects);
  ~UpscaleJob();  // asks the child or download to end and waits for nothing. Call Shutdown first
  UpscaleJob(const UpscaleJob&) = delete;
  UpscaleJob& operator=(const UpscaleJob&) = delete;

  // The setting doa4_doa2u_stage_textures; false until the first call. Between Shutdown and Resume it is kept for the Resume.
  void Want(bool upscaled);
  // Every UI tick. It never waits: it asks for an end and looks for it at later ticks.
  void Tick(double now_s, const UpscaleGate& gate);
  void Stop();      // the player's. It holds until TryAgain or the next start of the game
  void TryAgain();  // forgets a refusal (a saved one too) and a Stop. Nothing when only another import can help
  bool try_again_offered() const;  // also while a download waits longer than the 10 s: TryAgain makes it wait 10 s only

  State state() const { return state_; }
  std::string Line() const;  // for the player, one line; "" when there is nothing to say, and until the look after an import

  // Before the game closes or starts itself anew, and before the updater. Ends the child and any download and waits up to `bound`:
  // true when all is gone. Nothing starts afterwards in this process, whatever is called. On false the worker is still in a call;
  // it touches nothing of the app, which may detach it. Final, but for Resume.
  bool Shutdown(std::chrono::milliseconds bound);
  // Takes a Shutdown back, when the relaunch or the update was called off. Then the gate has to be open for kOpenSeconds anew, and an old
  // child that Shutdown could not end has to be gone. A refusal and a Stop stay, and so does the longer wait of a download, which begins
  // anew as well. Not after a worker's thread was detached.
  void Resume();

  // For doa2u_import::Effects::stop_upscaler. The function ends the child and any download and waits until they are gone (true), for
  // UpscaleEffects::stop_bound at most or until `cancelled` says so (false). Then the gate has to be open for kOpenSeconds anew.
  // It does not wait for the thread of an upscaler download that was asked to end: nothing of an import touches that package's folder or
  // lock, and no child follows. A download of the importer it waits for, as that ends with a new importer folder.
  std::function<bool(const std::function<bool()>& cancelled)> Stopper() const;

 private:
  struct Shared;
  struct Attempt;
  enum class Refusal { kSaved, kNoSpace, kNeedsImport, kFailed, kDownload, kNoProgram };
  struct Refused {
    Refusal why = Refusal::kFailed;
    std::string line;
  };
  void Log(const std::string& line) const;
  void FlushLog();
  void Collect(double now_s);
  void Look(double now_s);
  void Begin(double open);
  void Refuse(Refusal why, std::string line);
  bool Due() const;
  std::string StateText(std::string_view code) const;
  std::filesystem::path StateFile() const;
  void SaveRefusal(std::string_view code);
  void ForgetSaved();
  void Update();
  static bool Ask(Shared& shared);
  static bool OnlyUpscalerDownload(const Shared& shared);
  static bool StopAndWait(Shared& shared, std::chrono::milliseconds bound, const std::function<bool()>& cancelled, bool for_import);
  static void Work(const std::shared_ptr<Shared>& shared, const std::shared_ptr<Attempt>& attempt);

  UpscaleSetup setup_;
  UpscaleEffects fx_;
  std::shared_ptr<Shared> shared_;
  std::shared_ptr<Attempt> attempt_;  // until its worker has ended and Tick has seen it
  State state_ = State::kOff;
  bool wanted_ = false, stopped_ = false, shut_down_ = false;
  bool look_due_ = true;            // something may have changed: the files are read at the next Tick
  bool importing_ = false, import_since_look_ = false;
  NewestSet set_;                   // as it was last read
  std::string known_id_;            // of the last set that could be read
  bool unread_ = false;             // the last look could not read it
  double look_again_ = 0.0;
  std::optional<Refused> refused_;
  bool finished_ = false;       // a child said that there is nothing (more) to do for this set
  bool made_ = false;           // ... and that it made a new one
  int kept_ = 0, pictures_ = 0; // of its report: how many stay original, of how many
  bool saved_read_ = false;
  std::string saved_;           // the text of upscale_state.txt, or what should stand in it
  uint64_t stops_seen_ = 0;
  std::optional<double> open_since_;
  double open_needed_ = kOpenSeconds;  // more when a download has to wait
  int cut_downloads_ = 0;       // in a row, by a closed gate
  bool cut_counts_ = true;      // of the running attempt: false once the player ended it, or asked anew after it was cut off
  double not_before_ = 0.0;     // `locked`
  // of the running attempt
  std::optional<doa2u_import::EtaSample> first_, last_;
  int total_ = 0, percent_ = 0;
  bool downloading_ = false, unpacking_ = false, for_importer_ = false, stuck_ = false, building_set_ = false;
};

// Effects::stop_upscaler of an import flow, which can be made before the job is and may run on after it. Copies share one place, and
// any thread may call one; without a Stopper there is nothing to stop.
class StopperSlot {
 public:
  using Fn = std::function<bool(const std::function<bool()>& cancelled)>;
  StopperSlot();
  void Set(Fn stopper);
  bool operator()(const std::function<bool()>& cancelled) const;

 private:
  struct Place;
  std::shared_ptr<Place> place_;
};

// `get` for the DOA3 import, which has no stopper of its own and may need the importer that the job is just downloading: it asks the
// slot first. When that gave up, the result is kCancelled, or it throws kStillUpscaling, which the flow shows. Holds a copy of the
// slot and `get`, so it may outlive the app if `get` may.
doa2u_import::GetImporterFn StopUpscalingFirst(StopperSlot slot, doa2u_import::GetImporterFn get);

// The child's command line.
doa2u_import::JobRequest BuildUpscaleRequest(const UpscaleSetup& setup, const std::filesystem::path& log);

}  // namespace doa4::doa2u_upscale
