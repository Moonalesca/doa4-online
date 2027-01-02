// Plays the DOA2U stages' own sounds beside the game's: a small mixer (8 sounds and one loop), the sound device it writes
// to (waveOut on Windows, SDL3 elsewhere) and the thread it runs on. No game or SDK types, so the host test
// (tests/host/host_sfx_host_test.cpp) runs the same mixer on a device of its own.
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <thread>
#include <vector>

#include "doa4_doa2u_sfx_pause.h"

namespace doa4::host_sfx {

inline constexpr int kRate = 44100;           // frames a second, 16 bit, one channel
inline constexpr int kChunkFrames = 1024;     // the mixer writes this many at a time
inline constexpr int kMaxQueuedFrames = 3 * kChunkFrames;  // never more waiting, or a sound starts too long after its hit

// Only the mixer thread uses it.
class SfxDevice {
 public:
  virtual ~SfxDevice() = default;
  virtual bool Open() = 0;   // empty and playing
  virtual void Close() = 0;  // drops what waits; fine when it is not open
  // At most kChunkFrames, and only while they still fit below kMaxQueuedFrames. False: the device is lost.
  virtual bool Write(std::span<const int16_t> frames) = 0;
  virtual int QueuedFrames() = 0;  // written and not played yet; below 0: the device is lost
  virtual void Pause(bool on) = 0;  // silent at once; what waits stays
  virtual void Drop() = 0;          // drops what waits
};
std::unique_ptr<SfxDevice> MakeSfxDevice();

// SDL's audio has to be up while MakeSfxDevice()'s device is in use, and SDL allows starting and stopping it on the main
// thread only. Hold(true) before the first sound, Hold(false) once the mixer has stopped; each may be called again.
// Windows needs neither. Answers why SDL's audio did not start, or nothing.
std::string HoldSfxAudio(bool on);

// Read anew on every pass.
struct SfxSettings {
  bool focused = true;
  bool mute_unfocused = false;
  float game_volume = 1.0f;  // the game's own effects volume, 0 to 1
  int audio_volume = 100;    // percent, 0 to 200
  bool audio_mute = false;
};

class SfxOut {
 public:
  static constexpr size_t kMaxVoices = 8;
  static constexpr int64_t kLoopStaleMs = 350;    // a loop nobody has asked for again has ended
  static constexpr int64_t kIdleCloseMs = 2000;   // without a sound
  static constexpr int64_t kStallMs = 3000;       // the device has stopped taking frames
  static constexpr int64_t kLongPassMs = 1000;    // so long after the last pass its times say nothing
  static constexpr int64_t kFirstRetryMs = 1000;  // after a loss, and after a first opening that failed
  static constexpr int64_t kRetryMs = 5000;       // from then on

  using Log = std::function<void(bool warning, const std::string& line)>;

  SfxOut(std::unique_ptr<SfxDevice> device, size_t clips, Log log);

  // Any thread. Play and SetLoop answer false when the clip has no sound.
  void SetClip(size_t clip, std::vector<int16_t> frames);
  bool Play(size_t clip, float gain, int64_t now_ms);
  bool SetLoop(size_t clip, float gain, int64_t now_ms);  // again every frame for as long as it shall play
  void StopLoop();
  void SetPaused(bool paused, int64_t now_ms);
  void Leave();

  // One pass of the mixer: fills the device up. Returns the milliseconds to wait before the next one.
  int Tick(int64_t now_ms, const SfxSettings& settings);
  // The mixer thread, after its last pass.
  void CloseDevice();

 private:
  struct Voice {
    size_t clip = 0;
    size_t cursor = 0;
    float gain = 1.0f;
    bool active = false;
  };

  void Lost(int64_t now_ms, const char* what);
  void RunOn(bool loop_live);
  void MixChunk(bool loop_live, float base_gain, std::array<int16_t, kChunkFrames>& out);

  const std::unique_ptr<SfxDevice> device_;
  const Log log_;

  std::mutex mutex_;  // everything down to the empty line; never held while the device is called
  std::vector<std::vector<int16_t>> clips_;
  std::array<Voice, kMaxVoices> voices_{};
  doa4::doa2u_stages::SfxPause pause_;
  int64_t last_active_ms_ = 0;
  int loop_clip_ = -1;
  float loop_gain_ = 0.0f;
  int64_t loop_asked_ms_ = 0;
  int loop_playing_ = -1;
  size_t loop_cursor_ = 0;

  // The mixer thread only.
  bool open_ = false;
  bool held_ = false;           // the pause menu is up
  int queued_ = 0;              // as the last pass left it
  int64_t progress_ms_ = 0;     // when the queue was last seen moving, or could begin to
  // A device call can take seconds, and a pass knows only when it began. What counts from the end of such a call waits
  // for the next pass:
  bool started_ = false;        // the device was opened or let go on: progress_ms_ starts there
  int64_t retry_in_ms_ = 0;     // next_open_ms_ is this long after it
  bool reopened_ = false;       // the sounds ran on while it opened
  bool trouble_ = false;        // no working device; over once one has played something
  int64_t next_open_ms_ = 0;    // while trouble_
  int64_t behind_ = 0;          // while there is no device: thousandths of a frame the sounds still have to run on
  int64_t last_tick_ms_ = 0;
};

// Runs a mixer. Stop is for good: a sound that starts later starts no thread again.
class SfxThread {
 public:
  // The first call only; true when this one started it.
  bool Start(SfxOut& out, std::function<SfxSettings()> settings, std::function<int64_t()> now_ms);
  void Stop();  // returns once the device is closed and the thread has ended

 private:
  std::mutex mutex_;
  std::thread thread_;
  bool started_ = false;
  std::atomic<bool> stop_{false};
};

}  // namespace doa4::host_sfx
