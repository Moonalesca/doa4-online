// "The window changed" (rollback savestate core, Stage 3, T15g fix 1 F1; ledger R233, brief t15g-fix1-brief.md F1).
// Rollback target only. Header-only: one process-wide flag, no other state.
//
// Why: Load(F) rewinds the page log's watched set to the one at Boundary(F) (savestate.h Load), but the host tables
// that mirror it (ListState's regions_, physical_ and fibers_, rb_list.h; the game heap's g_game_spans, rb_heap.cpp)
// and the kernel's stacks are not rewound. So no load may cross a change to them (review C-I1).
//
// Writers: every route that changes such a table calls NoteWindowChanged() AFTER its change (and after the Watch or
// Unwatch that goes with it), never before (F1 (b2)): a take landing between a Note made first and its change would
// clear the flag and leave the change's frame unmarked; a Note made after lands in the same frame as the change or a
// later one, and a mark on a later frame refuses every older frame (CanLoad's rule). No host row measures this order.
// The routes (rb_list.cpp OnMem, OnThreadCreated, OnFiberCreated, OnFiberDeleted, DrainHeld; rb_heap.cpp PublishGame,
// EvictOther; dead_or_alive_4_app.h SyncCostumeCounts and the DOA4_EXTRAS_TEST watcher's unlock; doa4_menu.cpp's
// unlock, wipe and tweak, T15g fix 2 G2; doa4_language_hooks.cpp OnFrame's live language text after ApplyLiveRequest's
// writes, T15f) call it on any thread.
//
// Reader: the driver only (rb_driver.cpp, through DriverOps take_changed / peek_changed, bound in rb_driver_glue.cpp):
// TakeWindowChanged() at each cut before Boundary(n) (true: the sealed frame is marked kListChanged); PeekWindowChanged()
// in LoadFrame (true: a change in the still-open frame, not marked yet: the load is refused); StartFight takes it to
// discard what came before the fight.

#pragma once

#include <atomic>

namespace doa4::rb {

inline std::atomic<bool> g_window_changed{false};

// A change to a table a load does not rewind: a release store of true.
inline void NoteWindowChanged() { g_window_changed.store(true, std::memory_order_release); }
// The flag, cleared: an exchange to false.
inline bool TakeWindowChanged() { return g_window_changed.exchange(false, std::memory_order_acq_rel); }
// The flag, left as it is: an acquire load.
inline bool PeekWindowChanged() { return g_window_changed.load(std::memory_order_acquire); }

}  // namespace doa4::rb
