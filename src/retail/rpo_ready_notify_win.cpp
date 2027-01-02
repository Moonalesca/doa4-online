// Windows implementation of DOA ONLINE challenger ready-up turn notification.
#include "rpo_ready_notify.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>

#include <vector>

#include "rpo_ready.h"

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "user32.lib")

namespace doa4::rpo::ready {

void PlayTurnChimeAudio(int volume_percent) {
  const int vol = ClampTurnChimeVolumePercent(volume_percent);
  if (vol <= 0) return;

  // Keep the synthesized WAV buffer alive for the lifetime of the process so SND_MEMORY | SND_ASYNC
  // never reads freed memory while playing asynchronously. Stop any in-flight playback before
  // rebuilding the cached buffer for a new volume level.
  static int s_cached_vol = -1;
  static std::vector<uint8_t> s_chime_wav;
  if (s_cached_vol != vol) {
    PlaySoundW(nullptr, nullptr, 0);
    s_chime_wav = BuildTurnChimeWav(vol);
    s_cached_vol = vol;
  }
  if (s_chime_wav.size() <= 44u ||
      !PlaySoundW(reinterpret_cast<LPCWSTR>(s_chime_wav.data()), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT)) {
    MessageBeep(MB_ICONASTERISK);
  }
}

void NotifyChallengerTurn(void* owner_window, int volume_percent) {
  PlayTurnChimeAudio(volume_percent);

  if (owner_window != nullptr) {
    HWND hwnd = static_cast<HWND>(owner_window);
    if (IsWindow(hwnd) && GetForegroundWindow() != hwnd) {
      FLASHWINFO fi{};
      fi.cbSize = sizeof(fi);
      fi.hwnd = hwnd;
      fi.dwFlags = FLASHW_ALL | FLASHW_TIMERNOFG;
      fi.uCount = 0;
      fi.dwTimeout = 0;
      FlashWindowEx(&fi);
    }
  }
}

}  // namespace doa4::rpo::ready
