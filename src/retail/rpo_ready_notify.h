// Platform attention notification (audio ping + taskbar flash when unfocused) for the
// DOA ONLINE challenger ready-up prompt.
#pragma once

namespace doa4::rpo::ready {

// Plays only the synthesized challenger ready-up ping chime at `volume_percent` (0-200; <= 0 plays nothing).
// Must be called on the UI thread.
void PlayTurnChimeAudio(int volume_percent);

// Plays a short in-memory chime (when `volume_percent > 0`) and flashes the game window in the taskbar when unfocused.
// `owner_window` is the native HWND on Windows or SDL_Window* on POSIX (may be null).
// Must be called on the UI thread.
void NotifyChallengerTurn(void* owner_window, int volume_percent = 100);

}  // namespace doa4::rpo::ready
