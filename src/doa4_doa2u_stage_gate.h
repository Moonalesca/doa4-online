// Where the DOA2U stages may act. No game or SDK types, so the host test (tests/host/doa2u_stage_gate_host_test.cpp)
// runs the same code as the game.
//
// They run in Tatami's place and change what the game reads for it, so nobody who plays, watches or replays against
// another copy of the game may ever meet them: they are for a player alone at his PC.
#pragma once

#include <cstdint>
#include <string_view>

namespace doa4::doa2u_stages {

struct StageGateInput {
  bool np_online = false;           // a direct-netplay session: doa4::np::Online()
  bool rpo_in_room = false;         // inside a DOA ONLINE room: doa4::rpo::gate::InRoom()
  bool rpo_room_stages_ok = false;  // inside that room, every member shares matching DOA2U stages
  bool vanilla = false;             // the unmodified game was asked for: doa4::vanilla::Running()
  bool lobby_process = false;       // StageProcess below, fixed when the game starts
  uint32_t guest_online_word = 0;   // the game's own word, not 0 while it is in one of its online modes
};

constexpr bool StagesAllowed(const StageGateInput& g) {
  return g.lobby_process && !g.np_online && !g.vanilla &&
         ((!g.rpo_in_room && g.guest_online_word == 0u) || (g.rpo_in_room && g.rpo_room_stages_ok));
}

// Test builds only (CMake option DOA4_STAGES_TEST_NP, never in a release): the variable DOA4_STAGES_TEST_NP=1 lets a
// recording without a session (DOA4_NP=record) use the stages, so that a script can play one. Any DOA4_RP rules it out.
constexpr bool StagesTestProcess(bool test_build, std::string_view test_np, bool session, std::string_view np_mode,
                                 bool rp_set) {
  return test_build && test_np == "1" && !session && np_mode == "record" && !rp_set;
}

// The processes that may list stages at all: the player's own game (`lobby_kind`: no session, DOA4_NP not set).
constexpr bool StageProcess(bool lobby_kind, bool session, bool test_process) {
  return !session && (lobby_kind || test_process);
}

// The answer now, asked again at every use: whether a room is open changes while the game runs.
bool StagesAllowedNow(const uint8_t* base);

}  // namespace doa4::doa2u_stages
