// The guest-swap hook that feeds the snapshot watcher (doa4_photo_hook.cpp).

#pragma once

namespace rex::graphics {
class CommandProcessor;
}

namespace doa4::photo {

class SnapshotWatcher;

// The watcher the hook calls after each guest swap; nullptr to stop. The
// watcher must outlive any swap in progress (the app keeps it until exit).
void InstallSnapshotWatcher(SnapshotWatcher* watcher);

// On-demand readback_resolve toggling: when enabled, the guest-swap hook posts
// readback_resolve="some" onto the GPU command thread only while the game's
// snapshot capture state (0x831013D8) is non-zero, and restores "none" when it
// returns to 0. Pass nullptr / false at shutdown before the runtime tears down.
void InstallReadbackCommandProcessor(rex::graphics::CommandProcessor* cp, bool enabled);

}  // namespace doa4::photo
