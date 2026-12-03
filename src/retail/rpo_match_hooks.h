// Match-wait plan Task 5: the frame-top wait of DOA ONLINE room matches (rpo_match_hooks.cpp; the game build only).
// That file also hooks the scheduler that runs the match step (Task 8a), which calls the game's receive; its writes are
// listed there.
#pragma once

#include <cstdint>

namespace doa4::rpo::match {

// The frame step's thread (rp_live.cpp OnFrame, under its `online`), every frame, after the rooms' frame step and the
// board holds' step, with no lock of the stand-in held. Passes the cvar rpo_match_repeats to the carrier; in a room,
// waits up to rpo_match_wait_ms for the other fighter's input of the next lockstep tick, repeats the lead's end notice
// while a match end waits for its end acks (Task 8b), and writes the role, give-up, match-end and meter lines to
// game.log. OnFrameTop itself only reads guest memory. It also publishes the match box (rpo_match.h PublishBox: the
// match this copy fights in, or none) every frame, which the app's UI thread copies (match-box plan Task 2).
void OnFrameTop(uint8_t* base, uint32_t now_ms);

}  // namespace doa4::rpo::match
