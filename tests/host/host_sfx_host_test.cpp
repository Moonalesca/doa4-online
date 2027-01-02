// Host test for src/doa4_host_sfx.h/.cpp: the mixer for the DOA2U stages' own sounds, on a sound device of the test's own
// and the test's own clock. It sounds as it did before it had an interface to the device (host_sfx_script.h), keeps the
// device's queue full but short, obeys the volume, mute and focus settings in the middle of a sound, holds and drops
// sounds with the pause menu, and gets the sound back after the device was lost.
#include "../../src/doa4_host_sfx.h"

#include <cstdio>
#include <cstdlib>
#include <future>
#include <string>

#include "host_sfx_script.h"

using namespace doa4::host_sfx;

namespace {

int checks = 0;
int failures = 0;

#define CHECK(expr)                                               \
  do {                                                            \
    ++checks;                                                     \
    if (!(expr)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
      ++failures;                                                 \
    }                                                             \
  } while (0)

// A sound device that plays 44,100 frames a second by the test's clock. Like the real ones it takes at most three blocks
// and nothing while it is closed; waveOut gives a block's place back once the whole block has been played, SDL counts
// every frame. It can refuse to open, refuse a write, stand still, and (SDL) say that it is gone. Its calls can take time,
// while it plays nothing.
struct FakeDevice final : SfxDevice {
  // what the test sets
  bool counts_frames = false;  // SDL's way
  bool refuse_open = false;
  bool refuse_write = false;
  bool stands_still = false;
  bool gone = false;
  int64_t* now = nullptr;  // the test's clock
  int64_t open_takes = 0, write_takes = 0, play_on_takes = 0;
  // what happened
  bool open = false;
  std::vector<int64_t> opens;  // when it was asked to, whether it did or not
  int closes = 0, drops = 0, misuses = 0;
  std::vector<int16_t> written;
  sfx_script::PlayClock clock;

  void MoveTo(int64_t ms) {
    const bool paused = clock.paused;
    clock.paused = paused || stands_still;
    clock.MoveTo(ms);
    clock.paused = paused;
  }
  void Take(int64_t ms) {
    const bool still = stands_still;
    stands_still = true;
    MoveTo(*now += ms);
    stands_still = still;
  }
  bool Open() override {
    opens.push_back(clock.now_ms);
    Take(open_takes);
    if (open) ++misuses;
    if (refuse_open || gone) return false;
    open = true;
    clock.ends.clear();
    clock.paused = false;
    return true;
  }
  void Close() override {
    if (open) ++closes;
    open = false;
    clock.ends.clear();
    clock.paused = false;
  }
  bool Write(std::span<const int16_t> frames) override {
    if (!open || frames.size() != 1024 || Waiting() + 1024 > 3072) {
      ++misuses;
      return false;
    }
    Take(write_takes);
    if (refuse_write || gone) return false;
    written.insert(written.end(), frames.begin(), frames.end());
    clock.Add(1024);
    return true;
  }
  int Waiting() const {
    if (!open || clock.ends.empty()) return 0;
    return counts_frames ? static_cast<int>(clock.ends.back() - clock.Frame()) : static_cast<int>(clock.ends.size()) * 1024;
  }
  int QueuedFrames() override { return gone ? -1 : Waiting(); }
  void Pause(bool on) override {
    if (!open) ++misuses;
    if (!on) Take(play_on_takes);
    clock.paused = on;
  }
  void Drop() override {
    if (!open) ++misuses;
    ++drops;
    clock.ends.clear();
  }
};

constexpr size_t kClips = 4;
constexpr size_t kLong = 3;  // the long ramp below, where a test sets it

struct Rig {
  FakeDevice* device = new FakeDevice;
  std::vector<std::string> warnings, notes;
  SfxOut out{std::unique_ptr<SfxDevice>(device), kClips, [this](bool warning, const std::string& line) {
               (warning ? warnings : notes).push_back(line);
             }};
  SfxSettings settings;
  int64_t now = 0;

  Rig() {
    device->now = &now;
    out.SetClip(sfx_script::kSaw, sfx_script::Saw());
    out.SetClip(sfx_script::kSquare, sfx_script::Square());
    out.SetClip(sfx_script::kNoise, sfx_script::Noise());
  }
  // The mixer's thread until `end`: a pass, then the wait it asked for. `each` runs before every pass, as the game does.
  template <typename Fn>
  void Run(int64_t end, Fn each) {
    while (now < end) {
      each();
      const int wait = out.Tick(now, settings);
      if (wait < 1 || wait > 30) {
        CHECK(wait >= 1 && wait <= 30);
        return;
      }
      now += wait;
      device->MoveTo(now);
    }
  }
  void Run(int64_t end) {
    Run(end, [] {});
  }
};

// 30 seconds that rise by 1 every 50 frames, so that a frame tells how far into the sound it is.
constexpr int kStep = 50, kRampFrames = 30 * kRate;
std::vector<int16_t> Ramp() {
  std::vector<int16_t> clip(kRampFrames);
  for (int i = 0; i < kRampFrames; ++i) clip[size_t(i)] = static_cast<int16_t>(1 + i / kStep);
  return clip;
}
// The place of a frame of the ramp, played at full volume and gain 1.5: 2 x 0.34 x 1.5 = 1.02. Right to about 100 frames.
int Place(int16_t v) { return v == 0 ? -100000 : static_cast<int>((v / 1.02 - 1.0) * kStep); }
constexpr int kNear = 150;
void UseRamp(Rig& r) {
  r.out.SetClip(kLong, Ramp());
  r.settings.audio_volume = 200;
}
int FramesIn(int64_t ms) { return static_cast<int>(ms * kRate / 1000); }

// ---- the sound itself ----

struct Recorded {
  sfx_script::Script script;
  size_t frames, not_zero;
  uint64_t hash;
};

void SoundsAsItDid() {
  const Recorded recorded[] = {
      {sfx_script::ThreeSounds(), 98619, 92384, 0xC965A88499A49BDDull},
      {sfx_script::LoudAndCrowded(), 71995, 61873, 0x7238A60E78BFD508ull},
      {sfx_script::PausedAndLeft(), 57224, 37766, 0xD5A5017A4C68CB21ull},
  };
  for (const Recorded& want : recorded) {
    using sfx_script::Event;
    Rig r;
    size_t next = 0;
    r.Run(sfx_script::kEndMs, [&] {
      for (; next < want.script.size() && want.script[next].ms <= r.now; ++next) {
        const Event& e = want.script[next];
        switch (e.kind) {
          case Event::kPlay: CHECK(r.out.Play(e.clip, e.value, r.now)); break;
          case Event::kLoop: CHECK(r.out.SetLoop(e.clip, e.value, r.now)); break;
          case Event::kStopLoop: r.out.StopLoop(); break;
          case Event::kPause: r.out.SetPaused(e.value != 0.0f, r.now); break;
          case Event::kLeave: r.out.Leave(); break;
          case Event::kGameVolume: r.settings.game_volume = e.value; break;
          case Event::kAudioVolume: r.settings.audio_volume = static_cast<int>(e.value); break;
          case Event::kMute: r.settings.audio_mute = e.value != 0.0f; break;
        }
      }
    });
    CHECK(next == want.script.size());
    sfx_script::Sound sound{r.device->written};
    sound.CutSilentEnd();
    CHECK(sound.frames.size() == want.frames);
    CHECK(sound.CountNotZero() == want.not_zero);
    CHECK(sound.Hash() == want.hash);
    CHECK(r.device->misuses == 0);
    CHECK(r.warnings.empty());
  }
}

int16_t LevelWith(const SfxSettings& settings) {
  Rig r;
  r.out.SetClip(kLong, std::vector<int16_t>(20000, 1000));
  r.settings = settings;
  r.out.Play(kLong, 1.0f, 0);
  r.Run(100);
  if (r.device->written.empty()) return -1;
  for (int16_t v : r.device->written) {
    if (v != r.device->written[0]) return -2;
  }
  return r.device->written[0];
}

// 1,000 x 0.34 x the volumes.
void ObeysTheVolumes() {
  CHECK(LevelWith({}) == 340);
  CHECK(LevelWith({.audio_volume = 0}) == 0);
  CHECK(LevelWith({.audio_volume = 50}) == 170);
  CHECK(LevelWith({.audio_volume = 200}) == 680);
  CHECK(LevelWith({.audio_volume = 900}) == 680);
  CHECK(LevelWith({.audio_volume = -5}) == 0);
  CHECK(LevelWith({.game_volume = 0.5f}) == 170);
  CHECK(LevelWith({.game_volume = 0.5f, .audio_volume = 200}) == 340);
  CHECK(LevelWith({.game_volume = 0.0f}) == 0);
  CHECK(LevelWith({.audio_volume = 200, .audio_mute = true}) == 0);
  CHECK(LevelWith({.focused = false}) == 340);
  CHECK(LevelWith({.mute_unfocused = true}) == 340);
  CHECK(LevelWith({.focused = false, .mute_unfocused = true}) == 0);
}

// Silent while `silence` holds, in the middle of a sound, and then on as if nothing had been.
template <typename Fn>
void SilentButInTime(Fn silence) {
  Rig r;
  UseRamp(r);
  r.out.Play(kLong, 1.5f, 0);
  r.Run(1000);
  const size_t before = r.device->written.size();
  CHECK(before > 0);
  if (before == 0) return;
  CHECK(std::abs(Place(r.device->written[before - 1]) - static_cast<int>(before)) < kNear);
  const SfxSettings loud = r.settings;
  silence(r.settings);
  r.Run(3000);
  const size_t after = r.device->written.size();
  CHECK(after - before > size_t(FramesIn(1900)) && after - before < size_t(FramesIn(2100)));
  size_t heard = 0;
  for (size_t i = before; i < after; ++i) heard += r.device->written[i] != 0;
  CHECK(heard == 0);
  r.settings = loud;
  r.Run(3200);
  CHECK(r.device->written.size() > after);
  if (r.device->written.size() > after) CHECK(std::abs(Place(r.device->written[after]) - static_cast<int>(after)) < kNear);
  CHECK(r.device->opens.size() == 1);
}

void MutesInTheMiddleOfASound() {
  SilentButInTime([](SfxSettings& s) { s.audio_mute = true; });
  SilentButInTime([](SfxSettings& s) { s.audio_volume = 0; });
  SilentButInTime([](SfxSettings& s) {
    s.mute_unfocused = true;
    s.focused = false;
  });
}

// ---- the device ----

void OpensForASoundAndClosesAfterTwoQuietSeconds() {
  Rig r;
  r.Run(5000);
  CHECK(r.device->opens.empty());
  CHECK(!r.out.Play(kLong, 1.0f, r.now));  // no such sound here
  CHECK(!r.out.SetLoop(kLong, 1.0f, r.now));
  CHECK(!r.out.Play(kClips, 1.0f, r.now));
  CHECK(!r.out.SetLoop(kClips, 1.0f, r.now));
  r.Run(6000);
  CHECK(r.device->opens.empty());

  // A sound longer than the two seconds: they count from its end.
  r.out.SetClip(kLong, std::vector<int16_t>(size_t(3 * kRate), 1000));
  const int64_t start = r.now;
  CHECK(r.out.Play(kLong, 1.0f, start));
  int64_t closed = 0;
  r.Run(start + 8000, [&] {
    if (r.device->closes == 1 && closed == 0) closed = r.now;
  });
  CHECK(r.device->opens.size() == 1);
  if (!r.device->opens.empty()) CHECK(r.device->opens[0] == start);
  CHECK(r.device->closes == 1);
  CHECK(closed > start + 5000 - 70 && closed < start + 5000 + 70);  // the last blocks are mixed up to 70 ms ahead
  CHECK(!r.device->open);
  CHECK(r.warnings.empty() && r.notes.empty());

  CHECK(r.out.Play(sfx_script::kSaw, 1.0f, r.now));  // and once more
  r.Run(r.now + 100);
  CHECK(r.device->opens.size() == 2 && r.device->open);
  r.out.CloseDevice();
  CHECK(!r.device->open);
  CHECK(r.device->misuses == 0);
}

// A minute of waves with a sound now and then: a sound starts at once, and there are no gaps.
void KeepsTheQueueFullButShort(bool counts_frames) {
  Rig r;
  r.device->counts_frames = counts_frames;
  int most = 0, least = 1 << 20;
  int64_t next_sound = 0;
  r.Run(60000, [&] {
    if (r.now > 0) least = std::min(least, r.device->Waiting());
    r.out.SetLoop(sfx_script::kNoise, 0.5f, r.now);
    if (r.now >= next_sound) {
      r.out.Play(sfx_script::kSaw, 1.0f, r.now);
      next_sound += 700;
    }
    most = std::max(most, r.device->Waiting());
  });
  CHECK(most <= 3072);
  CHECK(most > 2048);
  CHECK(least > 0);
  CHECK(r.device->misuses == 0);  // among them: a write over the bound
  const int64_t frames = static_cast<int64_t>(r.device->written.size());
  CHECK(frames >= 60ll * kRate && frames <= 60ll * kRate + 3072 + FramesIn(30));
  CHECK(r.device->opens.size() == 1 && r.warnings.empty());
}

// ---- the pause menu ----

void HoldsASoundWithThePauseMenu() {
  Rig r;
  UseRamp(r);
  r.out.Play(kLong, 1.5f, 0);
  r.Run(1000);
  r.out.SetPaused(true, r.now);
  r.out.Tick(r.now, r.settings);
  CHECK(r.device->clock.paused);  // at once: what waits is silent too
  const size_t before = r.device->written.size();
  const int waiting = r.device->Waiting();
  CHECK(waiting > 0);
  r.Run(6000, [&] { r.out.SetPaused(true, r.now); });  // far longer than a stall or the quiet seconds
  CHECK(r.device->written.size() == before);
  CHECK(r.device->Waiting() == waiting);
  CHECK(r.device->open);
  r.out.SetPaused(false, r.now);
  r.Run(6500);
  CHECK(!r.device->clock.paused);
  CHECK(r.device->written.size() > before);
  if (r.device->written.size() > before) {
    CHECK(std::abs(Place(r.device->written[before]) - static_cast<int>(before)) < kNear);  // the very next frame
  }
  CHECK(r.device->drops == 0 && r.device->opens.size() == 1 && r.device->misuses == 0);
  CHECK(r.warnings.empty());
  CHECK(r.notes.size() == 2);
  if (r.notes.size() == 2) CHECK(r.notes[0] == "Stage sounds paused (1 playing)" && r.notes[1] == "Stage sounds resumed (1 held)");
}

void ForgetsSoundsWhenTheMatchIsLeft() {
  Rig r;
  UseRamp(r);
  r.out.Play(kLong, 1.5f, 0);
  r.Run(500);
  r.Run(700, [&] { r.out.SetPaused(true, r.now); });
  r.out.Leave();
  const size_t before = r.device->written.size();
  CHECK(r.device->Waiting() > 0);
  r.out.Tick(r.now, r.settings);
  CHECK(r.device->drops == 1);
  CHECK(!r.device->clock.paused);
  r.Run(900);
  CHECK(r.device->written.size() > before);
  size_t heard = 0;
  for (size_t i = before; i < r.device->written.size(); ++i) heard += r.device->written[i] != 0;
  CHECK(heard == 0);
  const size_t next = r.device->written.size();
  r.out.Play(sfx_script::kSquare, 1.0f, r.now);
  r.Run(1000);
  CHECK(r.device->written.size() > next && r.device->written[next] == 20400);  // 30,000 x 0.68: the new sound's first frame
  CHECK(r.notes.size() == 2);
  if (r.notes.size() == 2) CHECK(r.notes[1] == "Stage sounds dropped (1 held)");
  CHECK(r.device->misuses == 0 && r.warnings.empty());
}

// ---- losing the device ----

// The tries after a loss at `lost`: the first one a second later, then every five seconds. Each may be one wait late.
void CheckTries(const std::vector<int64_t>& opens, size_t from, int64_t lost) {
  int64_t last = lost;
  for (size_t i = from; i < opens.size(); ++i) {
    const int64_t due = i == from ? 1000 : 5000;
    CHECK(opens[i] - last >= due && opens[i] - last <= due + 40);
    last = opens[i];
  }
}

enum class Break { kWrite, kGone, kStandsStill };

void ComesBackAfterALoss(Break how) {
  Rig r;
  UseRamp(r);
  r.device->counts_frames = how == Break::kGone;
  r.out.Play(kLong, 1.5f, 0);
  r.Run(2000);
  CHECK(r.device->opens.size() == 1 && r.warnings.empty());
  const int64_t broke = r.now;
  if (how == Break::kWrite) r.device->refuse_write = true;
  if (how == Break::kGone) r.device->gone = true;
  if (how == Break::kStandsStill) r.device->stands_still = true;
  r.device->refuse_open = true;
  while (r.device->open && r.now < broke + 5000) r.Run(r.now + 1);
  const int64_t lost = r.now - 20;  // the wait after the pass that found out
  // A refused write or a device that is gone shows within a block, one that stands still after its three seconds.
  const int64_t least = how == Break::kStandsStill ? 2960 : 0;
  CHECK(lost - broke >= least && lost - broke <= least + 90);
  r.Run(lost + 12500);
  CHECK(r.device->closes == 1);
  CHECK(r.device->opens.size() == 4);  // the first one, and those after 1, 6 and 11 s
  CheckTries(r.device->opens, 1, lost);
  CHECK(r.warnings.size() == 1 && r.notes.empty());

  const size_t before = r.device->written.size();
  r.device->refuse_write = r.device->gone = r.device->stands_still = r.device->refuse_open = false;
  r.Run(lost + 16600);
  CHECK(r.device->opens.size() == 5 && r.device->open);
  CheckTries(r.device->opens, 1, lost);
  CHECK(r.warnings.size() == 1 && r.notes.size() == 1);
  if (!r.notes.empty()) CHECK(r.notes[0] == "Stage sounds are back");
  // The sound has gone on by the clock meanwhile: in whole blocks, and what was left of the block that played when the
  // device was lost is not known either.
  CHECK(r.device->written.size() > before);
  if (r.device->written.size() > before && r.device->opens.size() == 5) {
    const int place = Place(r.device->written[before]), by_clock = FramesIn(r.device->opens[4]);
    CHECK(place > by_clock - 2048 - kNear && place < by_clock + kNear);
  }
  CHECK(r.device->misuses == 0);
}

void AFirstOpeningThatFailsIsTriedAgainAsSlowly() {
  Rig r;
  UseRamp(r);
  r.device->refuse_open = true;
  r.Run(100);
  const int64_t start = r.now;
  r.out.Play(kLong, 1.5f, start);
  r.Run(start + 13000);
  CHECK(r.device->opens.size() == 4);
  if (!r.device->opens.empty()) {
    CHECK(r.device->opens[0] == start);
    CheckTries(r.device->opens, 1, start);
  }
  CHECK(r.warnings.size() == 1 && r.notes.empty());
  r.device->refuse_open = false;
  r.Run(start + 17000);
  CHECK(r.device->opens.size() == 5 && r.device->open);
  CHECK(r.warnings.size() == 1 && r.notes.size() == 1);
  CHECK(!r.device->written.empty());
  if (!r.device->written.empty() && r.device->opens.size() == 5) {
    const int place = Place(r.device->written[0]), by_clock = FramesIn(r.device->opens[4] - start);
    CHECK(place > by_clock - 1024 - kNear && place < by_clock + kNear);
  }
}

// It opens every time and never plays: no more tries than one that does not open, and it is not called back.
void ADeviceThatOpensButDoesNotPlayIsNotBack(Break how) {
  Rig r;
  r.device->refuse_write = how == Break::kWrite;
  r.device->stands_still = how == Break::kStandsStill;
  r.Run(30000, [&] { r.out.SetLoop(sfx_script::kNoise, 1.0f, r.now); });
  CHECK(r.device->opens.size() == 7);  // the first one, one a second after the loss, and five more
  for (size_t i = 2; i < r.device->opens.size(); ++i) {
    CHECK(r.device->opens[i] - r.device->opens[i - 1] >= 5000 && r.device->opens[i] - r.device->opens[i - 1] <= 5040);
  }
  CHECK(r.warnings.size() == 1 && r.notes.empty());
  CHECK(r.device->misuses == 0);
}

// A driver may take seconds to open, to play on or to take a block. That is no stall, and a real one is still found.
template <typename Fn>
void SlowCallsAreNoStall(bool counts_frames, int64_t silent_ms, Fn slow) {
  Rig r;
  UseRamp(r);
  r.device->counts_frames = counts_frames;
  int most = 0;
  const auto watch = [&] { most = std::max(most, r.device->Waiting()); };
  r.out.Play(kLong, 1.5f, 0);
  slow(r);
  r.Run(15000, watch);
  CHECK(r.device->opens.size() == 1 && r.device->closes == 0 && r.device->open);
  CHECK(r.warnings.empty());
  CHECK(most > 2048 && most <= 3072);
  CHECK(r.device->misuses == 0);  // among them: a write over the bound
  const std::vector<int16_t>& written = r.device->written;
  const int played = FramesIn(r.now - silent_ms);
  CHECK(static_cast<int>(written.size()) > played - 100 && static_cast<int>(written.size()) <= played + 3072 + 2048);
  CHECK(!written.empty() && std::abs(Place(written.back()) - static_cast<int>(written.size())) < kNear);  // all of it, in order

  r.device->stands_still = true;
  const int64_t broke = r.now;
  while (r.device->open && r.now < broke + 5000) r.Run(r.now + 1, watch);
  CHECK(!r.device->open && r.now - broke >= 2980 && r.now - broke <= 3080);
  CHECK(r.warnings.size() == 1 && most <= 3072);
}

void SlowDevices() {
  for (bool counts_frames : {false, true}) {
    for (int64_t ms : {1000, 2000, 4000}) {
      SlowCallsAreNoStall(counts_frames, ms, [ms](Rig& r) { r.device->open_takes = ms; });
    }
    SlowCallsAreNoStall(counts_frames, 1000 + 4000, [](Rig& r) {  // out of the pause menu
      r.Run(1000);
      r.device->play_on_takes = 4000;
      r.Run(2000, [&] { r.out.SetPaused(true, r.now); });
      r.out.SetPaused(false, r.now);
    });
    SlowCallsAreNoStall(counts_frames, 4000, [](Rig& r) {  // one block
      r.Run(1000);
      const size_t before = r.device->written.size();
      r.device->write_takes = 4000;
      while (r.device->written.size() == before) r.Run(r.now + 1);
      r.device->write_takes = 0;
    });
    SlowCallsAreNoStall(counts_frames, 10000, [](Rig& r) {  // the PC slept
      r.Run(1000);
      r.device->Take(10000);
    });
    SlowCallsAreNoStall(counts_frames, 11000, [](Rig& r) {  // in the pause menu; the game thread woke up first
      r.Run(1000);
      r.Run(2000, [&] { r.out.SetPaused(true, r.now); });
      r.device->Take(10000);
      r.out.SetPaused(false, r.now);
    });
  }
}

// The three seconds of a stall count from the end of the call that made the device play, however short it was.
void AStallCountsFromTheEndOfTheCall() {
  Rig opened;
  opened.device->stands_still = true;
  opened.device->open_takes = 900;
  opened.out.Play(sfx_script::kSquare, 1.0f, 0);
  while (opened.device->closes == 0 && opened.now < 9000) opened.Run(opened.now + 1);
  CHECK(opened.now >= 900 + 3000 && opened.now <= 900 + 3060);

  Rig resumed;
  UseRamp(resumed);
  resumed.out.Play(kLong, 1.5f, 0);
  resumed.Run(1000);
  resumed.Run(2000, [&] { resumed.out.SetPaused(true, resumed.now); });
  resumed.device->stands_still = true;
  resumed.device->play_on_takes = 900;
  resumed.out.SetPaused(false, resumed.now);
  const int64_t start = resumed.now;
  while (resumed.device->closes == 0 && resumed.now < 9000) resumed.Run(resumed.now + 1);
  CHECK(resumed.now - start >= 900 + 3000 && resumed.now - start <= 900 + 3060);
}

// The seconds between two tries count from the end of the first, and the sounds go on while a device opens.
void SlowTries() {
  Rig r;
  UseRamp(r);
  r.device->refuse_open = true;
  r.device->open_takes = 6000;  // longer than the wait between two tries
  r.out.Play(kLong, 1.5f, 0);
  r.Run(15000);
  CHECK(r.device->opens.size() == 2);
  if (r.device->opens.size() == 2) CHECK(r.device->opens[1] >= 7000 && r.device->opens[1] <= 7040);
  r.device->refuse_open = false;
  r.device->open_takes = 2000;
  r.Run(22000);
  CHECK(r.device->opens.size() == 3 && r.device->open);
  if (r.device->opens.size() == 3) CHECK(r.device->opens[2] >= 18000 && r.device->opens[2] <= 18060);  // 7 s, 6 s and 5 s
  CHECK(!r.device->written.empty());
  if (!r.device->written.empty() && r.device->opens.size() == 3) {
    const int place = Place(r.device->written[0]), by_clock = FramesIn(r.device->opens[2] + 2000);
    CHECK(place > by_clock - 1024 - kNear && place < by_clock + kNear);
  }
  CHECK(r.warnings.size() == 1 && r.notes.size() == 1 && r.device->misuses == 0);
}

// Nobody asks for a sound: nothing is tried. The next sound does not have to wait either.
void NoTriesWithoutASound() {
  Rig r;
  r.device->refuse_open = true;
  r.out.Play(sfx_script::kSaw, 1.0f, 0);  // over after a tenth of a second
  r.Run(60000);
  CHECK(r.device->opens.size() == 1);
  r.device->refuse_open = false;
  const int64_t start = r.now;
  r.out.Play(sfx_script::kSaw, 1.0f, start);
  r.Run(start + 100);
  CHECK(r.device->opens.size() == 2 && r.device->opens[1] == start);
  CHECK(r.warnings.size() == 1 && r.notes.size() == 1);
}

void ALossInThePauseMenu() {
  Rig r;
  UseRamp(r);
  r.device->counts_frames = true;
  r.out.Play(kLong, 1.5f, 0);
  r.Run(1000);
  r.Run(1200, [&] { r.out.SetPaused(true, r.now); });
  const size_t before = r.device->written.size();
  r.device->gone = true;
  r.Run(9000, [&] { r.out.SetPaused(true, r.now); });
  CHECK(!r.device->open && r.device->closes == 1);
  CHECK(r.warnings.size() == 1);
  CHECK(r.device->opens.size() == 1);  // nothing to hear, nothing to try
  r.device->gone = false;
  r.out.SetPaused(false, r.now);
  const int64_t resumed = r.now;
  r.Run(9500);
  CHECK(r.device->opens.size() == 2 && r.device->opens[1] == resumed);
  CHECK(r.device->open && !r.device->clock.paused);
  CHECK(r.device->written.size() > before);
  if (r.device->written.size() > before) {
    CHECK(std::abs(Place(r.device->written[before]) - static_cast<int>(before)) < kNear);  // the pause cost it nothing
  }
  CHECK(r.notes.size() == 3);  // paused, resumed, back
  CHECK(r.warnings.size() == 1 && r.device->misuses == 0);
}

// Sounds that start while there is no device: one is over before it is back, one is in its middle.
void SoundsStartedDuringALoss() {
  Rig r;
  UseRamp(r);
  r.out.Play(sfx_script::kSaw, 1.0f, 0);
  r.Run(300);
  r.device->refuse_write = r.device->refuse_open = true;
  r.Run(700);
  CHECK(!r.device->open && r.warnings.size() == 1);
  r.out.Play(sfx_script::kSquare, 1.5f, r.now);  // 0.7 s, loud
  r.Run(3000);
  const size_t before = r.device->written.size();
  const int64_t start = r.now;
  r.out.Play(kLong, 1.5f, start);
  r.device->refuse_write = r.device->refuse_open = false;
  r.Run(8000);
  CHECK(r.device->open && r.notes.size() == 1);
  CHECK(r.device->written.size() > before + 4096);
  if (r.device->written.size() > before + 4096) {
    const int by_clock = FramesIn(r.device->opens.back() - start);
    CHECK(by_clock > 4096);
    for (int at : {0, 4096}) {  // the ramp alone, and it does not catch up
      CHECK(std::abs(Place(r.device->written[before + size_t(at)]) - (by_clock + at)) < 1024 + kNear);
    }
  }
}

// ---- the thread ----

void TheThreadEndsWithTheDeviceClosed() {
  Rig r;
  r.out.Play(sfx_script::kSquare, 1.0f, 0);
  const auto clock = [] { return int64_t(0); };
  std::promise<void> second;
  int passes = 0, others = 0;
  const auto other = [&others] {
    ++others;
    return SfxSettings{};
  };
  SfxThread thread;
  const auto mine = [&] {
    if (++passes == 2) second.set_value();
    return SfxSettings{};
  };
  CHECK(thread.Start(r.out, mine, clock));
  CHECK(!thread.Start(r.out, other, clock));  // there is one already
  second.get_future().wait();
  thread.Stop();
  CHECK(r.device->opens.size() == 1);
  CHECK(r.device->closes == 1 && !r.device->open);
  CHECK(r.device->written.size() == 3072);
  thread.Stop();
  CHECK(!thread.Start(r.out, other, clock));  // a sound that comes too late
  thread.Stop();

  SfxThread never;
  never.Stop();
  CHECK(!never.Start(r.out, other, clock));
  never.Stop();
  CHECK(others == 0);
  CHECK(r.device->opens.size() == 1);
}

}  // namespace

int main() {
  SoundsAsItDid();
  ObeysTheVolumes();
  MutesInTheMiddleOfASound();
  OpensForASoundAndClosesAfterTwoQuietSeconds();
  KeepsTheQueueFullButShort(false);
  KeepsTheQueueFullButShort(true);
  HoldsASoundWithThePauseMenu();
  ForgetsSoundsWhenTheMatchIsLeft();
  for (Break how : {Break::kWrite, Break::kGone, Break::kStandsStill}) ComesBackAfterALoss(how);
  AFirstOpeningThatFailsIsTriedAgainAsSlowly();
  ADeviceThatOpensButDoesNotPlayIsNotBack(Break::kWrite);
  ADeviceThatOpensButDoesNotPlayIsNotBack(Break::kStandsStill);
  SlowDevices();
  AStallCountsFromTheEndOfTheCall();
  SlowTries();
  NoTriesWithoutASound();
  ALossInThePauseMenu();
  SoundsStartedDuringALoss();
  TheThreadEndsWithTheDeviceClosed();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
