// Made-up sounds and scripts for the stages' effects mixer (src/doa4_host_sfx.cpp). host_sfx_host_test.cpp plays them on
// the mixer and compares the sound with `recorded`. Those numbers come from the mixer as it was before it moved to that
// file (doa4_doa2u_stages.cpp of commit 3bac4c7a): a small program included its text and this header, gave it a waveOut
// that plays by PlayClock, and moved the clock by the time the mixer slept. Nothing here comes from a game file.
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace sfx_script {

// ---- the sounds ----

// A saw, a loud square wave and noise. No length is a multiple of the 1,024 frames the mixer works in.
inline std::vector<int16_t> Saw() {
  std::vector<int16_t> clip(5000);
  for (int i = 0; i < 5000; ++i) clip[size_t(i)] = static_cast<int16_t>(((i * 37) % 4001 - 2000) * 8);
  return clip;
}
inline std::vector<int16_t> Square() {
  std::vector<int16_t> clip(30011);
  for (int i = 0; i < 30011; ++i) clip[size_t(i)] = (i / 97) % 2 ? int16_t(-30000) : int16_t(30000);
  return clip;
}
inline std::vector<int16_t> Noise() {
  std::vector<int16_t> clip(2500);
  uint32_t x = 12345u;
  for (int16_t& v : clip) {
    x = x * 1103515245u + 12345u;
    v = static_cast<int16_t>(static_cast<int>((x >> 16) % 24001u) - 12000);
  }
  return clip;
}
constexpr size_t kSaw = 0, kSquare = 1, kNoise = 2;

// ---- the scripts ----

struct Event {
  enum Kind { kPlay, kLoop, kStopLoop, kPause, kLeave, kGameVolume, kAudioVolume, kMute } kind;
  int64_t ms;
  size_t clip = 0;
  float value = 0.0f;
};
using Script = std::vector<Event>;

// Sorted by time; events of one time stay in the order they were added.
inline Script Sorted(Script s) {
  std::stable_sort(s.begin(), s.end(), [](const Event& a, const Event& b) { return a.ms < b.ms; });
  return s;
}

// The old mixer took the volume and the mute setting only when a sound started, so here they change just before one.
inline Script ThreeSounds() {
  Script s = {{Event::kPlay, 0, kSaw, 0.9f},
              {Event::kPlay, 35, kSquare, 0.5f},
              {Event::kPlay, 400, kSaw, 1.2f},
              {Event::kGameVolume, 600, 0, 0.55f},
              {Event::kPlay, 1500, kSquare, 0.01f},  // raised to the lowest gain
              {Event::kPlay, 1510, kSaw, 0.7f}};
  for (int64_t t = 100; t < 900; t += 16) s.push_back({Event::kLoop, t, kNoise, 0.3f + 0.0005f * float(t)});
  for (int64_t t = 1400; t < 1700; t += 16) s.push_back({Event::kLoop, t, kNoise, 0.4f});  // the first one ran out unasked
  s.push_back({Event::kStopLoop, 1700});
  return Sorted(s);
}
inline Script LoudAndCrowded() {
  Script s = {{Event::kAudioVolume, 0, 0, 200.0f}};
  // A square lasts 680 ms: from the ninth on, each new one takes the place of another.
  for (int i = 0; i < 14; ++i) s.push_back({Event::kPlay, i * 45, i == 3 ? kSaw : kSquare, 0.15f * float(i + 1)});
  s.push_back({Event::kAudioVolume, 900, 0, 40.0f});
  s.push_back({Event::kPlay, 900, kSquare, 1.0f});
  s.push_back({Event::kMute, 1100, 0, 1.0f});
  s.push_back({Event::kPlay, 1100, kSaw, 1.0f});
  s.push_back({Event::kMute, 1300, 0, 0.0f});
  s.push_back({Event::kPlay, 1300, kSaw, 1.0f});
  return Sorted(s);
}
inline Script PausedAndLeft() {
  Script s = {{Event::kPlay, 0, kSquare, 0.8f}, {Event::kPlay, 1200, kSquare, 0.6f}, {Event::kPlay, 1900, kSaw, 1.0f}};
  for (int64_t t = 0; t < 180; t += 16) s.push_back({Event::kLoop, t, kNoise, 0.5f});
  for (int64_t t = 200; t < 800; t += 16) s.push_back({Event::kPause, t, 0, 1.0f});
  s.push_back({Event::kPause, 800, 0, 0.0f});
  for (int64_t t = 1300; t < 1500; t += 16) s.push_back({Event::kPause, t, 0, 1.0f});
  s.push_back({Event::kLeave, 1500});
  return Sorted(s);
}

// ---- the device's clock ----

// Plays 44,100 frames a second out of a queue, and gives a place back once the whole block has been played.
struct PlayClock {
  int64_t now_ms = 0;
  int64_t lost_ms = 0;  // time it did not play
  bool paused = false;
  std::vector<int64_t> ends;  // the frame each waiting block ends at

  int64_t Frame() const { return (now_ms - lost_ms) * 44100 / 1000; }
  void MoveTo(int64_t ms) {
    if (paused) lost_ms += ms - now_ms;
    now_ms = ms;
    std::erase_if(ends, [this](int64_t end) { return end <= Frame(); });
  }
  void Add(int64_t frames) { ends.push_back(std::max(ends.empty() ? 0 : ends.back(), Frame()) + frames); }
};

// ---- the sound ----

struct Sound {
  std::vector<int16_t> frames;  // everything that was written, the silent end left out

  void CutSilentEnd() {
    while (!frames.empty() && frames.back() == 0) frames.pop_back();
  }
  // FNV-1a over the low and high bytes.
  uint64_t Hash() const {
    uint64_t h = 14695981039346656037ull;
    for (int16_t v : frames) {
      for (int shift : {0, 8}) h = (h ^ ((static_cast<uint16_t>(v) >> shift) & 0xFFu)) * 1099511628211ull;
    }
    return h;
  }
  size_t CountNotZero() const { return size_t(std::count_if(frames.begin(), frames.end(), [](int16_t v) { return v != 0; })); }
};

constexpr int64_t kEndMs = 3000;  // every script is over by then

}  // namespace sfx_script
