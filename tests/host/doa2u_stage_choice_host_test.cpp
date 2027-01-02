// Host test for src/doa4_doa2u_stage_choice.cpp and src/doa4_gpu_info.h: when the background upscaling may work, the question for the
// stages' lock, and what the screens show of the setting doa4_doa2u_stage_textures. Built and run by run_doa2u_stage_choice_test.bat.
// Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#include "../../src/doa4_doa2u_stage_choice.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <thread>
#include <vector>
#if defined(_WIN32)
#pragma comment(lib, "advapi32.lib")  // RegGetValueW
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/syscall.h>
#include <unistd.h>

// The lock question's own call comes through here. Not 0: a drive that knows no locks answers with this error.
static int g_flock_error = 0;
extern "C" int flock(int file, int what) noexcept {
  if (g_flock_error == 0) return int(::syscall(SYS_flock, file, what));
  errno = g_flock_error;
  return -1;
}
#endif

#include "../../src/doa4_gpu_info.h"

static int g_failures = 0, g_checks = 0;
static std::string g_row;
#define CHECK(cond)                                                           \
  do {                                                                        \
    ++g_checks;                                                               \
    if (!(cond)) {                                                            \
      std::printf("FAIL [%s] line %d: %s\n", g_row.c_str(), __LINE__, #cond); \
      ++g_failures;                                                           \
    }                                                                         \
  } while (0)
static void CheckTextAt(int line, const std::string& actual, const std::string& expected) {
  ++g_checks;
  if (actual == expected) return;
  ++g_failures;
  std::printf("FAIL [%s] line %d:\n  actual   [%s]\n  expected [%s]\n", g_row.c_str(), line, actual.c_str(), expected.c_str());
}
#define CHECK_TEXT(actual, expected) CheckTextAt(__LINE__, (actual), (expected))

using namespace doa4::doa2u_upscale;
using doa4::doa2u_importer::Need;
using doa4::doa2u_stages::StageTextures;
using State = UpscaleJob::State;
namespace fs = std::filesystem;

// ---- The gate ------------------------------------------------------------------------------------------------------------------
static GateInput InTheMenus() {
  GateInput in;
  in.guest_ready = true;
  in.scene = 3;
  return in;
}
static std::string Closed(const GateInput& in) {
  const UpscaleGate g = GateOf(in);
  return std::string(g.fight ? "fight " : "") + (g.online ? "online " : "") + (g.importing ? "importing " : "") + (g.other_copy ? "other" : "");
}
static void TestGate() {
  g_row = "gate";
  CHECK_TEXT(Closed(InTheMenus()), "");
  CHECK_TEXT(Closed({}), "fight ");
  // As recorded through a whole session: the scene and the replay byte.
  const auto at = [](int scene, int replay) {
    GateInput in;
    in.guest_ready = true;
    in.scene = uint8_t(scene);
    in.replay = uint8_t(replay);
    return Closed(in);
  };
  g_row = "gate_title";
  CHECK_TEXT(at(1, 0), "");
  g_row = "gate_demo_fight_and_film";  // they follow the title without end, and nobody plays
  CHECK_TEXT(at(1, 1), "");
  CHECK_TEXT(at(1, 2), "");
  g_row = "gate_main_menu_and_selects";
  CHECK_TEXT(at(3, 0), "");
  g_row = "gate_menus_with_a_replay";
  CHECK_TEXT(at(3, 1), "fight ");
  g_row = "gate_loading_fight_result";
  CHECK_TEXT(at(4, 0), "fight ");
  CHECK_TEXT(at(4, 1), "fight ");  // a saved replay
  g_row = "gate_any_other_scene";
  int open = 0;
  for (int scene = 0; scene < 256; ++scene) {
    for (const int replay : {0, 1, 2, 128, 255}) {
      const bool menus = scene == 1 || (scene == 3 && replay == 0);
      CHECK_TEXT(at(scene, replay), menus ? "" : "fight ");
      open += menus;
    }
  }
  CHECK(open == 6);
  g_row = "gate_not_loaded";  // whatever the bytes seem to be
  for (const int scene : {1, 3}) {
    GateInput in;
    in.scene = uint8_t(scene);
    CHECK_TEXT(Closed(in), "fight ");
  }
  g_row = "gate";
  GateInput in = InTheMenus();
  in.online_word = 1;
  CHECK_TEXT(Closed(in), "online ");
  in.online_word = 0x01000000;
  CHECK_TEXT(Closed(in), "online ");
  in = InTheMenus();
  in.in_room = true;
  CHECK_TEXT(Closed(in), "online ");
  in = InTheMenus();
  in.lobby_past_hosting = true;
  CHECK_TEXT(Closed(in), "online ");
  in = InTheMenus();
  in.doa2u_import = true;
  CHECK_TEXT(Closed(in), "importing ");
  in = InTheMenus();
  in.doa3_import = true;
  CHECK_TEXT(Closed(in), "importing ");

  g_row = "ask_for_the_lock";  // a file: not in a fight, online or beside an import, and only when a start waits for the answer
  CHECK(AskForLock(State::kWaiting, {}));
  for (const State state : {State::kOff, State::kDownloading, State::kRunning, State::kDone, State::kRefused}) CHECK(!AskForLock(state, {}));
  CHECK(!AskForLock(State::kWaiting, {.fight = true}));
  CHECK(!AskForLock(State::kWaiting, {.online = true}));
  CHECK(!AskForLock(State::kWaiting, {.importing = true}));
}

static void TestReadAgain() {
  g_row = "read_again";  // the screen's look at files that could not be read
  using std::chrono::milliseconds;
  CHECK(ReadAgain(milliseconds(1000), true, {}));
  CHECK(ReadAgain(milliseconds(60000), true, {}));
  CHECK(!ReadAgain(milliseconds(999), true, {}));
  CHECK(!ReadAgain(milliseconds(60000), true, {.fight = true}));
  CHECK(!ReadAgain(milliseconds(60000), true, {.online = true}));
  CHECK(ReadAgain(milliseconds(60000), true, {.importing = true}));  // it says itself what it does
  g_row = "read_again_first_run";  // nothing can be played yet, and the gate counts as closed
  CHECK(ReadAgain(milliseconds(1000), false, GateOf({})));
  CHECK(!ReadAgain(milliseconds(999), false, GateOf({})));
}

// ---- Threads ------------------------------------------------------------------------------------------------------------------
static void TestThreads() {
  using std::chrono::milliseconds;
  const auto since = [t = std::chrono::steady_clock::now()] { return std::chrono::steady_clock::now() - t; };
  g_row = "start_after";  // a thread put over one that was not joined ends the program
  {
    std::thread worker;
    std::atomic<int> ended{0};
    int before_second = -1;
    StartAfter(worker, [&] {
      std::this_thread::sleep_for(milliseconds(60));
      ++ended;
    });
    CHECK(worker.joinable());
    StartAfter(worker, [&] { before_second = ended; });
    worker.join();
    CHECK(before_second == 1);
  }
  g_row = "run_there_and_wait";
  {
    std::thread there;
    std::atomic<bool> ended{false};
    std::thread::id ran_on;
    const bool done = RunThereAndWait([&](std::function<void()> fn) { there = std::thread(std::move(fn)); },
                                      [&] {
                                        ran_on = std::this_thread::get_id();
                                        std::this_thread::sleep_for(milliseconds(80));
                                        ended = true;
                                      },
                                      [] { return false; }, milliseconds(20000));
    CHECK(done && ended);  // it does not go on before the work is over
    CHECK(there.joinable() && ran_on == there.get_id());
    if (there.joinable()) there.join();
  }
  g_row = "run_there_bound";  // nobody runs it: the caller goes on at the bound, and work that comes late harms nothing
  {
    std::function<void()> late;
    int runs = 0;
    const auto t0 = since();
    CHECK(!RunThereAndWait([&](std::function<void()> fn) { late = std::move(fn); }, [&] { ++runs; }, [] { return false; }, milliseconds(120)));
    CHECK(since() - t0 >= milliseconds(120) && since() - t0 < milliseconds(5000));
    CHECK(late && runs == 0);
    if (late) late();
    CHECK(runs == 1);
  }
  g_row = "run_there_given_up";  // the game closes
  {
    int asked = 0;
    const auto t0 = since();
    CHECK(!RunThereAndWait([](std::function<void()>) {}, [] {}, [&] { return ++asked > 2; }, milliseconds(20000)));
    CHECK(asked == 3 && since() - t0 < milliseconds(5000));
  }
}

// ---- The lock -----------------------------------------------------------------------------------------------------------------
// As tools/doa2u_importer/importer.py takes it (class _Lock): msvcrt.locking of one byte at 0, or flock. The file stays empty.
struct Holder {
#if defined(_WIN32)
  HANDLE file;
  explicit Holder(const fs::path& path)
      : file(CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0, nullptr)) {}
  bool Take() { return LockFile(file, 0, 0, 1, 0) != 0; }
  ~Holder() { CloseHandle(file); }
#else
  int file;
  explicit Holder(const fs::path& path) : file(::open(path.c_str(), O_RDWR | O_CREAT, 0600)) {}
  bool Take() { return ::flock(file, LOCK_EX | LOCK_NB) == 0; }
  ~Holder() { ::close(file); }
#endif
};
static void TestLock() {
  const fs::path root =
      fs::temp_directory_path() / ("d2u_stage_choice_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  g_row = "lock";
  CHECK(!StagesLockHeld(root));  // no folder at all, and none is made
  CHECK(!fs::exists(root));
  const fs::path lock = root / "stages_work" / "doa2u.lock";
  fs::create_directories(lock.parent_path());
  CHECK(!StagesLockHeld(root) && !fs::exists(lock));
  {
    Holder holder(lock);
    CHECK(!StagesLockHeld(root));  // open is not held
    CHECK(holder.Take());
    CHECK(StagesLockHeld(root) && StagesLockHeld(root));
  }
  CHECK(!StagesLockHeld(root));
  {
    Holder holder(lock);
    CHECK(!StagesLockHeld(root));
    CHECK(holder.Take());  // the question left nothing behind
  }
#if !defined(_WIN32)
  for (const int error : {ENOLCK, EOPNOTSUPP}) {  // else the upscaling would wait for ever
    g_flock_error = error;
    CHECK(!StagesLockHeld(root));
  }
  g_flock_error = 0;
#endif
  CHECK(fs::file_size(lock) == 0);
  std::error_code ec;
  fs::remove_all(root, ec);

  g_row = "lock_watch";
  int asked = 0;
  bool held = true;
  const auto question = [&] {
    ++asked;
    return held;
  };
  LockWatch watch;
  double now = 0.0;
  const auto clock = [&] { return now; };
  const auto at = [&](double t, bool ask) {
    now = t;
    return watch.Held(clock, ask, question);
  };
  CHECK(!at(5.0, false) && asked == 0);  // not asked while nothing waits
  CHECK(at(5.1, true) && asked == 1);    // at once when something does
  held = false;
  CHECK(at(5.2, true) && at(6.0, true) && asked == 1);  // the last answer holds for a second
  CHECK(!at(6.1, true) && asked == 2);
  held = true;
  CHECK(at(7.2, true) && asked == 3);
  CHECK(!at(7.3, false) && asked == 3);
  CHECK(at(7.4, true) && asked == 3);  // a short break does not make it ask more often
  for (int i = 0; i < 1000; ++i) at(8.2 + i * 0.1, true);
  CHECK(asked >= 100 && asked <= 104);
  g_row = "lock_watch_slow_answer";  // a drive that takes three seconds: the second counts from the answer
  asked = 0;
  LockWatch slow;
  now = 100.0;
  const auto slowly = [&] {
    ++asked;
    now += 3.0;
    return true;
  };
  CHECK(slow.Held(clock, true, slowly) && asked == 1);
  now = 103.9;
  CHECK(slow.Held(clock, true, slowly) && asked == 1);
  now = 104.1;
  CHECK(slow.Held(clock, true, slowly) && asked == 2);
}

static ChoiceInput Extras();
static NewestSet Set(bool upscaled, bool sources = true);
static void TestWhatHelps() {  // the button that updates the stages without the disc is there: then the line names it
  const std::string disc = "Upscaling needs the DOA2U stages to be imported from the disc again.";
  const std::string any = "Upscaling needs the DOA2U stages to be updated or imported again.", more = " Stages keep the original ones.";
  for (const bool update : {false, true}) {
    g_row = update ? "needs_update" : "needs_disc";
    ChoiceInput in = Extras();
    in.set = Set(false, false);
    in.update_offered = update;
    in.line.clear();
    CHECK(DescribeChoice(in).line == (update ? any : disc));
    in.set = Set(false, true);
    in.state = UpscaleJob::State::kRefused;
    in.line = disc + more;  // the job's own
    CHECK(DescribeChoice(in).line == (update ? any : disc) + more);
    in.line = "Another line. " + disc;
    CHECK(DescribeChoice(in).line == in.line);
  }
}

static void TestUpdate() {
  g_row = "update_called_off";
  CHECK(!UpdateCalledOff(true, false));  // it still checks, loads or puts files in place
  CHECK(!UpdateCalledOff(false, true));  // the new files are there: only a restart
  CHECK(!UpdateCalledOff(true, true));
  CHECK(UpdateCalledOff(false, false));
}

// ---- The choice ----------------------------------------------------------------------------------------------------------------
static const std::string kNote = "The game uses this choice from the next start.";
static const std::string kNeedsDisc = "Upscaling needs the DOA2U stages to be imported from the disc again.";

static NewestSet Set(bool upscaled, bool sources) {
  NewestSet set;
  set.readable = true;
  set.upscaled = upscaled;
  set.sources = sources;
  set.id = "x";
  return set;
}
static ChoiceInput Setup() {  // the first-run screen, nothing installed, a release that has to download
  ChoiceInput in;
  in.setting = "upscaled";
  in.upscaler = Need::kDownload;
  in.upscaler_bytes = 33202737;
  return in;
}
static ChoiceInput Extras() {  // the three stages are there, nothing to download
  ChoiceInput in;
  in.extras = true;
  in.can_import = true;
  in.setting = "upscaled";
  in.started_with = StageTextures::kUpscaled;
  in.set = Set(false);
  in.state = State::kWaiting;
  in.line = "a line";
  return in;
}

static void TestShown() {
  g_row = "setup";
  ChoiceView v = DescribeChoice(Setup());
  CHECK(v.shown && v.enabled && v.upscaled && !v.stop && !v.try_again);
  CHECK_TEXT(v.title, "Stage textures:");
  CHECK_TEXT(v.upscaled_text, "sharper; made by your graphics chip after the import (33 MB download)");
  CHECK_TEXT(v.original_text, "as on the disc");
  CHECK_TEXT(v.next_start + v.line + v.error, "");

  g_row = "extras";
  v = DescribeChoice(Extras());
  CHECK(v.shown && v.enabled && v.upscaled && v.stop && !v.try_again);
  CHECK_TEXT(v.title, "DOA2U stage textures:");
  CHECK_TEXT(v.upscaled_text, "sharper; made by your graphics chip");
  CHECK_TEXT(v.original_text, "as on the disc");
  CHECK_TEXT(v.line, "a line");
  CHECK_TEXT(v.next_start + v.error, "");

  g_row = "no_import_on_this_system";
  for (ChoiceInput in : {Setup(), Extras()}) {
    in.supported = false;
    CHECK(!DescribeChoice(in).shown);
  }
  g_row = "extras_shown";  // stages (or some that cannot be read right now), an import that runs, or one that can be started
  ChoiceInput in = Extras();
  in.set = {};
  in.can_import = false;
  CHECK(!DescribeChoice(in).shown);
  in.importing = true;
  CHECK(DescribeChoice(in).shown);
  in.importing = false;
  in.can_import = true;
  CHECK(DescribeChoice(in).shown);
  in.can_import = false;
  in.set.unread = true;
  CHECK(DescribeChoice(in).shown);
  in.set = Set(true);
  CHECK(DescribeChoice(in).shown && DescribeChoice(in).enabled);
  g_row = "session";  // its settings file is put back at its end
  in.config_locked = true;
  CHECK(DescribeChoice(in).shown && !DescribeChoice(in).enabled);
}

static void TestSetting() {
  for (const auto& [text, upscaled] : std::vector<std::pair<std::string, bool>>{
           {"upscaled", true}, {"original", false}, {"", true}, {"Original", true}, {"sharp", true}}) {
    g_row = "setting_" + text;  // as at the start of the game: what is neither counts as upscaled
    ChoiceInput in = Extras();
    in.setting = text;
    CHECK(DescribeChoice(in).upscaled == upscaled);
    in.started_with = StageTextures::kUpscaled;
    CHECK_TEXT(DescribeChoice(in).next_start, upscaled ? "" : kNote);
    in.started_with = StageTextures::kOriginal;
    CHECK_TEXT(DescribeChoice(in).next_start, "");  // there are no upscaled ones yet: the job's line says what comes
    in.set = Set(true);
    CHECK_TEXT(DescribeChoice(in).next_start, upscaled ? kNote : "");
    in.set.waits = true;  // made in this start: the job's line asks for the restart
    CHECK_TEXT(DescribeChoice(in).next_start, "");
    in.line.clear();
    CHECK_TEXT(DescribeChoice(in).next_start, upscaled ? kNote : "");
    in = Extras();
    in.setting = text;
    in.started_with.reset();  // this start has no stages: nothing on the screen can differ from it
    CHECK_TEXT(DescribeChoice(in).next_start, "");
  }
}

static void TestTexts() {
  const auto text = [](const ChoiceInput& in) { return DescribeChoice(in).upscaled_text; };
  g_row = "download";
  ChoiceInput in = Extras();
  in.upscaler = Need::kDownload;
  in.upscaler_bytes = 33202737;
  CHECK_TEXT(text(in), "sharper; made by your graphics chip (33 MB download)");
  in.set = {};
  CHECK_TEXT(text(in), "sharper; made by your graphics chip after the import (33 MB download)");
  in.upscaler_bytes = 33500000;
  CHECK_TEXT(text(in), "sharper; made by your graphics chip after the import (34 MB download)");
  in = Setup();
  in.upscaler = Need::kUse;
  CHECK_TEXT(text(in), "sharper; made by your graphics chip after the import");
  g_row = "nothing_left_to_make";  // so nothing is downloaded either
  in = Extras();
  in.set = Set(true);
  for (const Need need : {Need::kUse, Need::kDownload, Need::kMissing}) {
    in.upscaler = need;
    in.upscaler_bytes = need == Need::kDownload ? 33202737 : 0;
    CHECK_TEXT(text(in), "sharper");
  }
  in.vulkan = false;
  CHECK_TEXT(text(in), "sharper");
  g_row = "not_possible";  // no promise, and no download
  for (ChoiceInput no : {Setup(), Extras()}) {
    no.upscaler = Need::kDownload;
    no.upscaler_bytes = 33202737;
    no.vulkan = false;
    CHECK_TEXT(text(no), "sharper, but not possible on this PC: its graphics driver has no Vulkan");
    no.vulkan = true;
    no.upscaler = Need::kMissing;
    CHECK_TEXT(text(no), "sharper, but not possible here: the upscaler is missing from this game folder");
    no.state = State::kRefused;  // the job's line gives the reason, on the one screen that shows it
    no.line = "The upscaler is missing from this game folder.";
    CHECK_TEXT(text(no), no.extras ? "sharper, but not possible here"
                                   : "sharper, but not possible here: the upscaler is missing from this game folder");
    no.line.clear();
    CHECK_TEXT(text(no), "sharper, but not possible here: the upscaler is missing from this game folder");
  }
  g_row = "refused";  // the line says why; a failed download is still due
  in = Extras();
  in.state = State::kRefused;
  CHECK_TEXT(text(in), "sharper");
  in.upscaler = Need::kDownload;
  in.upscaler_bytes = 33202737;
  CHECK_TEXT(text(in), "sharper (33 MB download)");
  g_row = "save_error";
  in = Extras();
  in.save_error = "the file is read-only";
  CHECK_TEXT(DescribeChoice(in).error, "The choice could not be saved: the file is read-only");
}

static void TestSaveError() {
  g_row = "save_error_kept";
  SaveError error;
  CHECK_TEXT(error.For("upscaled"), "");
  error.Set("read-only", "upscaled");  // the change did not happen: the setting is what it was
  CHECK_TEXT(error.For("upscaled"), "read-only");
  CHECK_TEXT(error.For("upscaled"), "read-only");
  g_row = "save_error_goes";  // the game's settings list changed it, and changed it back
  CHECK_TEXT(error.For("original"), "");
  CHECK_TEXT(error.For("upscaled"), "");
  g_row = "save_error_after_a_good_save";
  error.Set("read-only", "original");
  error.Set("", "upscaled");
  CHECK_TEXT(error.For("upscaled"), "");
  CHECK_TEXT(error.For("original"), "");
}

static void TestJob() {
  g_row = "buttons";
  ChoiceInput in = Extras();
  for (const State state : {State::kOff, State::kWaiting, State::kDownloading, State::kRunning, State::kDone, State::kRefused}) {
    in.state = state;
    in.try_again = false;
    ChoiceView v = DescribeChoice(in);
    CHECK(v.stop == (state == State::kWaiting || state == State::kDownloading || state == State::kRunning) && !v.try_again);
    CHECK_TEXT(v.line, "a line");
    in.try_again = true;
    CHECK(DescribeChoice(in).try_again);
  }
  g_row = "no_button_without_a_line";  // after an import that ended in a fight, until the files were looked at
  in.line.clear();
  for (const State state : {State::kWaiting, State::kDownloading, State::kRunning, State::kRefused}) {
    in.state = state;
    CHECK(!DescribeChoice(in).stop && !DescribeChoice(in).try_again);
  }
  g_row = "setup_has_no_job_line";  // the buttons of that screen are about its import
  in = Extras();
  in.extras = false;
  in.try_again = true;
  CHECK_TEXT(DescribeChoice(in).line, "");
  CHECK(!DescribeChoice(in).stop && !DescribeChoice(in).try_again);

  g_row = "needs_the_disc";  // nothing will happen by itself: the kept files are gone
  in = Extras();
  in.state = State::kOff;
  in.line.clear();
  in.set = Set(false, false);
  CHECK_TEXT(DescribeChoice(in).line, kNeedsDisc);
  CHECK(!DescribeChoice(in).stop && !DescribeChoice(in).try_again);
  in.line = "what the job says";
  CHECK_TEXT(DescribeChoice(in).line, "what the job says");
  in.line.clear();
  ChoiceInput other = in;
  other.setting = "original";
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.importing = true;
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.set = Set(true, false);
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.set = Set(false, true);
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.set = {};
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.vulkan = false;  // the disc would not help
  CHECK_TEXT(DescribeChoice(other).line, "");
  other = in;
  other.upscaler = Need::kMissing;
  CHECK_TEXT(DescribeChoice(other).line, "");
}

// ---- The graphics chips -------------------------------------------------------------------------------------------------------
static void TestAdapters() {
  using doa4::gpu_info::AdapterText;
  g_row = "adapters";
  CHECK_TEXT(AdapterText({}), "unknown");
  CHECK_TEXT(AdapterText({{"Chip B", "31.0.2"}, {"Chip A", "30.1"}}), "Chip A 30.1; Chip B 31.0.2");
  CHECK_TEXT(AdapterText({{"Chip A", "30.1"}, {"Chip B", "31.0.2"}}), "Chip A 30.1; Chip B 31.0.2");
  CHECK_TEXT(AdapterText({{"Chip A", ""}, {"", ""}, {"", "2"}}), "Chip A unknown; unknown 2");
  CHECK_TEXT(AdapterText({{"Chip\nA", "1"}}), "Chip A 1");
  const std::string here = AdapterText(doa4::gpu_info::Read());
  std::printf("this PC: %s; Vulkan: %d\n", here.c_str(), int(doa4::gpu_info::HasVulkan()));
  CHECK(here == AdapterText(doa4::gpu_info::Read()) && here.find('\n') == here.npos);
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  TestGate();
  TestReadAgain();
  TestThreads();
  TestLock();
  TestUpdate();
  TestWhatHelps();
  TestShown();
  TestSetting();
  TestTexts();
  TestSaveError();
  TestJob();
  TestAdapters();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
