// Shared entry points called by doa4_jukebox_hooks.cpp so JUKEBOX (row 6) and PC SETTINGS (row 7)
// coexist inside DOA4's retail OPTIONS screen without duplicate hooks on sub_8251EBC0 / sub_823A1DE0.
#pragma once

#include <cstdint>

struct PPCContext;

namespace doa4::pc_settings::hooks {

// Runs PC SETTINGS page 7's input loop when page 7 is open below depth 0. Returns true if handled.
bool HandleOptionsUpdate(PPCContext& __restrict ctx, uint8_t* base);

// Handles the help banner (sub_823A1DE0) for PC SETTINGS page 7 and for the PC SETTINGS category row.
// Returns true if handled.
bool HandleOptionsHelpBanner(PPCContext& __restrict ctx, uint8_t* base, int16_t pc_row);

}  // namespace doa4::pc_settings::hooks
