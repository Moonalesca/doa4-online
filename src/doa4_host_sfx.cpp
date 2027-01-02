// The mixer and the devices behind doa4_host_sfx.h.

#include "doa4_host_sfx.h"

#include <algorithm>
#include <chrono>
#include <utility>

// The host test brings its own device and links no sound library.
#if !defined(DOA4_HOST_SFX_TEST)
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#else
#include <SDL3/SDL.h>
#endif
#endif

namespace doa4::host_sfx {

using doa4::doa2u_stages::SfxPause;

// ---- the mixer ----

SfxOut::SfxOut(std::unique_ptr<SfxDevice> device, size_t clips, Log log)
    : device_(std::move(device)), log_(std::move(log)), clips_(clips) {}

void SfxOut::SetClip(size_t clip, std::vector<int16_t> frames) {
  std::lock_guard<std::mutex> lk(mutex_);
  if (clip < clips_.size()) clips_[clip] = std::move(frames);
}

bool SfxOut::Play(size_t clip, float gain, int64_t now_ms) {
  std::lock_guard<std::mutex> lk(mutex_);
  if (clip >= clips_.size() || clips_[clip].empty()) return false;
  size_t slot = kMaxVoices;
  size_t oldest_slot = 0;
  size_t oldest_cursor = 0;
  for (size_t i = 0; i < kMaxVoices; ++i) {
    if (!voices_[i].active) {
      slot = i;
      break;
    }
    if (voices_[i].cursor >= oldest_cursor) {
      oldest_cursor = voices_[i].cursor;
      oldest_slot = i;
    }
  }
  if (slot >= kMaxVoices) slot = oldest_slot;
  voices_[slot] = {clip, 0u, std::clamp(gain, 0.05f, 1.5f), true};
  last_active_ms_ = now_ms;
  return true;
}

bool SfxOut::SetLoop(size_t clip, float gain, int64_t now_ms) {
  std::lock_guard<std::mutex> lk(mutex_);
  if (clip >= clips_.size() || clips_[clip].empty()) return false;
  loop_gain_ = std::clamp(gain, 0.0f, 1.5f);
  loop_asked_ms_ = now_ms;
  loop_clip_ = static_cast<int>(clip);
  last_active_ms_ = now_ms;
  return true;
}

void SfxOut::StopLoop() {
  std::lock_guard<std::mutex> lk(mutex_);
  loop_clip_ = -1;
}

void SfxOut::SetPaused(bool paused, int64_t now_ms) {
  std::lock_guard<std::mutex> lk(mutex_);
  pause_.Set(paused, now_ms);
}

void SfxOut::Leave() {
  std::lock_guard<std::mutex> lk(mutex_);
  pause_.Leave();
}

void SfxOut::CloseDevice() {
  if (open_) device_->Close();
  open_ = false;
  queued_ = 0;
}

// The sounds go on from what was heard last: what waited on the device at its last sign of life would have been played by
// now, and then some.
void SfxOut::Lost(int64_t now_ms, const char* what) {
  behind_ = (now_ms - progress_ms_) * kRate - int64_t(queued_) * 1000;
  CloseDevice();
  if (trouble_) return;  // it never came back: the next try is due 5 s after the last one
  trouble_ = true;
  retry_in_ms_ = kFirstRetryMs;
  log_(true, std::string("Stage sounds stopped: ") + what + "; it is tried again every few seconds");
}

void SfxOut::MixChunk(bool loop_live, float base_gain, std::array<int16_t, kChunkFrames>& out) {
  std::array<float, kChunkFrames> mix{};
  {
    std::lock_guard<std::mutex> lk(mutex_);
    if (loop_live && loop_clip_ >= 0 && !clips_[static_cast<size_t>(loop_clip_)].empty()) {
      const auto& clip = clips_[static_cast<size_t>(loop_clip_)];
      if (loop_playing_ != loop_clip_) {
        loop_playing_ = loop_clip_;
        loop_cursor_ = 0u;
      }
      const float g = loop_gain_ * base_gain;
      const size_t n = clip.size();
      for (float& m : mix) {
        m += static_cast<float>(clip[loop_cursor_]) * g;
        if (++loop_cursor_ >= n) loop_cursor_ = 0u;
      }
    } else {
      loop_playing_ = -1;
    }
    for (auto& v : voices_) {
      if (!v.active) continue;
      const auto& clip = clips_[v.clip];
      if (v.cursor >= clip.size()) {
        v.active = false;
        continue;
      }
      const float g = v.gain * base_gain;
      const size_t avail = std::min(mix.size(), clip.size() - v.cursor);
      for (size_t s = 0; s < avail; ++s) mix[s] += static_cast<float>(clip[v.cursor + s]) * g;
      v.cursor += avail;
      if (v.cursor >= clip.size()) v.active = false;
    }
  }
  for (size_t s = 0; s < mix.size(); ++s) out[s] = static_cast<int16_t>(std::clamp(mix[s], -32767.0f, 32767.0f));
}

void SfxOut::RunOn(bool loop_live) {
  constexpr int64_t kChunk = int64_t(kChunkFrames) * 1000;
  behind_ = std::min(behind_, int64_t(60000) * kRate);  // the PC slept: every sound is long over
  std::array<int16_t, kChunkFrames> unheard;
  for (; behind_ >= kChunk; behind_ -= kChunk) MixChunk(loop_live, 0.0f, unheard);
}

int SfxOut::Tick(int64_t now_ms, const SfxSettings& settings) {
  const int64_t elapsed = now_ms - last_tick_ms_;
  last_tick_ms_ = now_ms;
  if (started_ || elapsed > kLongPassMs) progress_ms_ = now_ms;
  started_ = false;
  if (retry_in_ms_ > 0) next_open_ms_ = now_ms + retry_in_ms_;
  retry_in_ms_ = 0;

  SfxPause::Act act;
  size_t n_held = 0;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    act = pause_.Next(now_ms);
    for (auto& v : voices_) {
      n_held += v.active ? 1u : 0u;
      if (act == SfxPause::Act::kDrop) v.active = false;
    }
  }
  if (act == SfxPause::Act::kHold) {
    if (!held_ && open_) {
      // Pausing the device also silences what is already queued on it, so the sound stops at once.
      device_->Pause(true);
      held_ = true;
      log_(false, "Stage sounds paused (" + std::to_string(n_held) + " playing)");
    }
    progress_ms_ = now_ms;  // nothing is meant to move
    if (open_ && device_->QueuedFrames() < 0) Lost(now_ms, "the sound device is gone");
    return 10;
  }
  if (held_) {
    held_ = false;
    if (open_) {
      if (act == SfxPause::Act::kDrop) {
        device_->Drop();  // the queued rest belongs to the match that was left
        queued_ = 0;
      }
      device_->Pause(false);
      started_ = true;
    }
    log_(false, std::string("Stage sounds ") + (act == SfxPause::Act::kDrop ? "dropped" : "resumed") + " (" +
                    std::to_string(n_held) + " held)");
  }

  bool loop_live;
  bool any_active;
  int64_t idle_ms;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    loop_live = loop_clip_ >= 0 && now_ms - loop_asked_ms_ < kLoopStaleMs;
    any_active = loop_live || std::any_of(voices_.begin(), voices_.end(), [](const Voice& v) { return v.active; });
    if (any_active) last_active_ms_ = now_ms;
    idle_ms = now_ms - last_active_ms_;
  }
  if (!any_active && idle_ms > kIdleCloseMs) {
    CloseDevice();
    return 30;
  }

  if (trouble_ && (!open_ || reopened_)) {
    behind_ += elapsed * kRate;
    RunOn(loop_live);
  }
  reopened_ = false;
  if (!open_) {
    if (!any_active || (trouble_ && now_ms < next_open_ms_)) return 20;
    progress_ms_ = now_ms;
    if (!device_->Open()) {
      if (trouble_) {
        retry_in_ms_ = kRetryMs;
      } else {
        Lost(now_ms, "the sound device does not open");
      }
      return 20;
    }
    open_ = started_ = true;
    if (trouble_) {
      retry_in_ms_ = kRetryMs;  // should this one not last either
      reopened_ = true;
      return 1;
    }
  }

  const int queued = device_->QueuedFrames();
  if (queued < 0) {
    Lost(now_ms, "the sound device is gone");
    return 20;
  }
  if (queued < queued_ && trouble_) {
    trouble_ = false;
    log_(false, "Stage sounds are back");
  }
  if (queued < queued_ || queued == 0) {
    progress_ms_ = now_ms;
  } else if (now_ms - progress_ms_ >= kStallMs) {
    Lost(now_ms, "the sound device stands still");
    return 20;
  }
  queued_ = queued;

  const bool muted = settings.audio_mute || (settings.mute_unfocused && !settings.focused);
  const float se_vol = std::clamp(settings.game_volume, 0.0f, 1.0f);
  const float master = static_cast<float>(std::clamp(settings.audio_volume, 0, 200)) * 0.01f;
  const float base_gain = muted ? 0.0f : std::clamp(se_vol * master * 0.34f, 0.0f, 1.5f);
  bool queued_any = false;
  while (queued_ + kChunkFrames <= kMaxQueuedFrames) {
    std::array<int16_t, kChunkFrames> chunk;
    MixChunk(loop_live, base_gain, chunk);
    queued_ += kChunkFrames;
    if (!device_->Write(chunk)) {
      Lost(now_ms, "the sound device takes no more");
      return 20;
    }
    queued_any = true;
  }
  return queued_any ? 10 : 16;
}

// ---- the thread ----

bool SfxThread::Start(SfxOut& out, std::function<SfxSettings()> settings, std::function<int64_t()> now_ms) {
  std::lock_guard<std::mutex> lk(mutex_);
  if (started_ || stop_.load()) return false;
  started_ = true;
  thread_ = std::thread([this, &out, settings = std::move(settings), now_ms = std::move(now_ms)] {
    while (!stop_.load()) {
      std::this_thread::sleep_for(std::chrono::milliseconds(out.Tick(now_ms(), settings())));
    }
    out.CloseDevice();
  });
  return true;
}

void SfxThread::Stop() {
  std::thread ending;
  {
    std::lock_guard<std::mutex> lk(mutex_);
    stop_.store(true);
    ending = std::move(thread_);
  }
  if (ending.joinable()) ending.join();
}

// ---- the devices ----

#if !defined(DOA4_HOST_SFX_TEST)
#if defined(_WIN32)
namespace {

class WaveOutDevice final : public SfxDevice {
 public:
  ~WaveOutDevice() override { WaveOutDevice::Close(); }

  bool Open() override {
    if (out_) return true;
    WAVEFORMATEX wfx = {};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = kRate;
    wfx.wBitsPerSample = 16;
    wfx.nBlockAlign = 2;
    wfx.nAvgBytesPerSec = kRate * 2;
    if (waveOutOpen(&out_, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
      out_ = nullptr;
      return false;
    }
    for (size_t i = 0; i < kBuffers; ++i) {
      headers_[i] = {};
      headers_[i].lpData = reinterpret_cast<LPSTR>(frames_[i].data());
      headers_[i].dwBufferLength = static_cast<DWORD>(kChunkFrames * sizeof(int16_t));
      if (waveOutPrepareHeader(out_, &headers_[i], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
        Close();
        return false;
      }
      headers_[i].dwFlags |= WHDR_DONE;
    }
    return true;
  }

  void Close() override {
    if (!out_) return;
    waveOutReset(out_);
    for (WAVEHDR& header : headers_) {
      if (header.dwFlags & WHDR_PREPARED) waveOutUnprepareHeader(out_, &header, sizeof(WAVEHDR));
      header = {};
    }
    waveOutClose(out_);
    out_ = nullptr;
  }

  bool Write(std::span<const int16_t> frames) override {
    if (!out_ || frames.size() > size_t(kChunkFrames)) return false;
    for (size_t i = 0; i < kBuffers; ++i) {
      if ((headers_[i].dwFlags & WHDR_DONE) == 0) continue;
      std::copy(frames.begin(), frames.end(), frames_[i].begin());
      headers_[i].dwBufferLength = static_cast<DWORD>(frames.size_bytes());
      headers_[i].dwFlags &= ~WHDR_DONE;
      if (waveOutWrite(out_, &headers_[i], sizeof(WAVEHDR)) == MMSYSERR_NOERROR) return true;
      headers_[i].dwFlags |= WHDR_DONE;  // it never went out
      return false;
    }
    return false;
  }

  int QueuedFrames() override {
    int frames = 0;
    for (const WAVEHDR& header : headers_) {
      if (out_ && (header.dwFlags & WHDR_DONE) == 0) frames += static_cast<int>(header.dwBufferLength / sizeof(int16_t));
    }
    return frames;
  }

  void Pause(bool on) override {
    if (out_) on ? waveOutPause(out_) : waveOutRestart(out_);
  }

  void Drop() override {
    if (out_) waveOutReset(out_);
  }

 private:
  static constexpr size_t kBuffers = kMaxQueuedFrames / kChunkFrames;
  HWAVEOUT out_ = nullptr;
  WAVEHDR headers_[kBuffers] = {};
  std::array<int16_t, kChunkFrames> frames_[kBuffers] = {};
};

}  // namespace

std::unique_ptr<SfxDevice> MakeSfxDevice() { return std::make_unique<WaveOutDevice>(); }
std::string HoldSfxAudio(bool) { return {}; }

#else
namespace {

std::atomic<bool> g_sdl_audio_held{false};

class SdlDevice final : public SfxDevice {
 public:
  ~SdlDevice() override { SdlDevice::Close(); }

  bool Open() override {
    if (stream_) return true;
    if (!g_sdl_audio_held.load()) return false;
    SDL_AudioSpec spec = {};
    spec.format = SDL_AUDIO_S16;
    spec.channels = 1;
    spec.freq = kRate;
    stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (stream_ && !SDL_ResumeAudioStreamDevice(stream_)) Close();  // it opens paused
    return stream_ != nullptr;
  }

  void Close() override {
    if (stream_) SDL_DestroyAudioStream(stream_);  // and the device it was opened with
    stream_ = nullptr;
  }

  bool Write(std::span<const int16_t> frames) override {
    const int queued = QueuedFrames();
    if (!stream_ || queued < 0 || queued + static_cast<int>(frames.size()) > kMaxQueuedFrames) return false;
    return SDL_PutAudioStreamData(stream_, frames.data(), static_cast<int>(frames.size_bytes()));
  }

  int QueuedFrames() override {
    if (!stream_) return 0;
    // SDL has taken the stream off its device. A device that was unplugged does not show here: the stream stays with
    // the dead one, which goes on taking frames, until SDL moves it to the new default device.
    if (SDL_GetAudioStreamDevice(stream_) == 0) return -1;
    const int bytes = SDL_GetAudioStreamQueued(stream_);
    return bytes < 0 ? -1 : bytes / static_cast<int>(sizeof(int16_t));
  }

  void Pause(bool on) override {
    if (stream_) on ? SDL_PauseAudioStreamDevice(stream_) : SDL_ResumeAudioStreamDevice(stream_);
  }

  void Drop() override {
    if (stream_) SDL_ClearAudioStream(stream_);
  }

 private:
  SDL_AudioStream* stream_ = nullptr;
};

}  // namespace

std::unique_ptr<SfxDevice> MakeSfxDevice() { return std::make_unique<SdlDevice>(); }

// SDL counts the starts, so this never takes the game's own sound away.
std::string HoldSfxAudio(bool on) {
  if (on == g_sdl_audio_held.load()) return {};
  if (on) {
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) return SDL_GetError();
    g_sdl_audio_held.store(true);
  } else {
    g_sdl_audio_held.store(false);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
  }
  return {};
}
#endif
#endif  // DOA4_HOST_SFX_TEST

}  // namespace doa4::host_sfx
