// Phase 4's own character slot (doa4_phase4_slot.h): what the rest of the port asks of it.
#pragma once

#include <cstdint>

namespace doa4::phase4_slot {

// Whether this run has her. Set once at start (dead_or_alive_4_app.h, SetUpPhase4Slot), before any guest code.
void SetRunning(bool on);
bool Running();

// The game has filled a player's select grid outside a DOA ONLINE room (the hook on sub_82525E80, doa4_suits_hooks.cpp).
void AfterGrid(uint8_t* base, uint32_t grid, uint32_t cells, uint32_t counts);

}  // namespace doa4::phase4_slot
