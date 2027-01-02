// POSIX / SDL3 implementation of DOA ONLINE challenger ready-up turn notification.
#include "rpo_ready_notify.h"

#include <SDL3/SDL.h>

#include <cstddef>
#include <cstdint>
#include <vector>

#include "rpo_ready.h"

namespace doa4::rpo::ready {

void PlayTurnChimeAudio(int volume_percent) {
  const int vol = ClampTurnChimeVolumePercent(volume_percent);
  if (vol <= 0 || !SDL_WasInit(SDL_INIT_AUDIO)) return;

  static int s_cached_vol = -1;
  static std::vector<uint8_t> s_chime_wav;
  if (s_cached_vol != vol) {
    s_chime_wav = BuildTurnChimeWav(vol);
    s_cached_vol = vol;
  }
  if (s_chime_wav.size() <= 44u) return;

  static SDL_AudioStream* s_stream = []() -> SDL_AudioStream* {
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_S16;
    spec.channels = 1;
    spec.freq = static_cast<int>(kTurnChimeSampleRate);
    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (stream != nullptr) {
      SDL_ResumeAudioStreamDevice(stream);
    }
    return stream;
  }();
  if (s_stream == nullptr) return;

  SDL_ClearAudioStream(s_stream);
  SDL_PutAudioStreamData(s_stream, s_chime_wav.data() + 44u, static_cast<int>(s_chime_wav.size() - 44u));
}

void NotifyChallengerTurn(void* owner_window, int volume_percent) {
  if (owner_window != nullptr) {
    auto* win = static_cast<SDL_Window*>(owner_window);
    if ((SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS) == 0) {
      SDL_FlashWindow(win, SDL_FLASH_UNTIL_FOCUSED);
    }
  }
  PlayTurnChimeAudio(volume_percent);
}

}  // namespace doa4::rpo::ready
