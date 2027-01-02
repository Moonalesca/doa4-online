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

// Custom costumes Task 7: called from sub_82334C60's hook right after the fight-site (kFightSite = 0x82403F4C) re-seed
// of kMainMt (0x833F7600). In a DOA ONLINE room with MatchCustomSync() == true, deterministically resyncs kSceneMt
// (0x8357B5C0) from kMainMt and netmatch_frame and updates per-match counters; in retail-only rooms writes nothing.
void OnFightMainMtReseeded(uint8_t* base);

// Consumes a pending spectator stream discontinuity (armed by sub_824395E0 on retail +4/+5 cursor jumps before the
// next frame's sub_824F4498). Used by unlocked 120/240 FPS so spectators never extrapolate across a chunk jump.
bool TakeSpectatorDiscontinuity();

}  // namespace doa4::rpo::match
