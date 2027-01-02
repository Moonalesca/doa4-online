// Host test for where the DOA2U stages may act (src/doa4_doa2u_stage_gate.h).
#include "../../src/doa4_doa2u_stage_gate.h"

#include <cstdio>

using namespace doa4::doa2u_stages;

static int checks = 0, failures = 0;
#define CHECK(c)                                          \
  do {                                                    \
    ++checks;                                             \
    if (!(c)) {                                           \
      ++failures;                                         \
      std::printf("FAILED line %d: %s\n", __LINE__, #c);  \
    }                                                     \
  } while (0)

namespace {

// Every combination: only the player's own game, with nothing else going on, may use the stages.
void OneRowOf32() {
  int allowed = 0;
  for (unsigned row = 0; row < 32u; ++row) {
    const bool np = row & 1u, room = row & 2u, vanilla = row & 4u, online = row & 8u, own = row & 16u;
    const bool got = StagesAllowed({.np_online = np,
                                    .rpo_in_room = room,
                                    .vanilla = vanilla,
                                    .lobby_process = own,
                                    .guest_online_word = online ? 1u : 0u});
    CHECK(got == (row == 16u));
    allowed += got ? 1 : 0;
  }
  CHECK(allowed == 1);
  CHECK(!StagesAllowed({}));
}

// The game's word counts whole, not as a byte or a sign.
void AnyOnlineWordCloses() {
  for (uint32_t word : {1u, 2u, 0x100u, 0x01000000u, 0x80000000u, 0xFFFFFFFFu}) {
    CHECK(!StagesAllowed({.lobby_process = true, .guest_online_word = word}));
  }
}

void TheTestSwitch() {
  // the one way in
  CHECK(StagesTestProcess(true, "1", false, "record", false));
  // not in a player's build, and only for exactly "1"
  CHECK(!StagesTestProcess(false, "1", false, "record", false));
  for (const char* v : {"", "0", "2", "11", "1 ", "true", "ON"}) CHECK(!StagesTestProcess(true, v, false, "record", false));
  // only a recording: a replay runs what a recording made, and every other mode has another player in it
  for (const char* mode : {"", "replay", "online", "host", "join", "Record", "record ", "records"}) {
    CHECK(!StagesTestProcess(true, "1", false, mode, false));
  }
  // never beside a session or DOA ONLINE
  CHECK(!StagesTestProcess(true, "1", true, "record", false));
  CHECK(!StagesTestProcess(true, "1", false, "record", true));
  CHECK(!StagesTestProcess(true, "1", true, "record", true));
}

void WhichProcessListsStages() {
  for (unsigned row = 0; row < 8u; ++row) {
    const bool own = row & 1u, session = row & 2u, test = row & 4u;
    CHECK(StageProcess(own, session, test) == (row == 1u || row == 4u || row == 5u));
  }
}

// The switch stands in for the player's own game and for nothing else.
void TheTestSwitchKeepsTheRest() {
  const bool own = StageProcess(false, false, StagesTestProcess(true, "1", false, "record", false));
  CHECK(own);
  CHECK(StagesAllowed({.lobby_process = own}));
  CHECK(!StagesAllowed({.np_online = true, .lobby_process = own}));
  CHECK(!StagesAllowed({.rpo_in_room = true, .lobby_process = own}));
  CHECK(!StagesAllowed({.vanilla = true, .lobby_process = own}));
  CHECK(!StagesAllowed({.lobby_process = own, .guest_online_word = 1u}));
}

void OnlineRoomWithSharedStages() {
  CHECK(StagesAllowed({.rpo_in_room = true, .rpo_room_stages_ok = true, .lobby_process = true}));
  CHECK(StagesAllowed(
      {.rpo_in_room = true, .rpo_room_stages_ok = true, .lobby_process = true, .guest_online_word = 1u}));
  CHECK(!StagesAllowed({.rpo_in_room = true, .rpo_room_stages_ok = false, .lobby_process = true}));
  CHECK(!StagesAllowed({.np_online = true, .rpo_in_room = true, .rpo_room_stages_ok = true, .lobby_process = true}));
  CHECK(!StagesAllowed({.rpo_in_room = true, .rpo_room_stages_ok = true, .vanilla = true, .lobby_process = true}));
  CHECK(!StagesAllowed({.rpo_in_room = true, .rpo_room_stages_ok = true, .lobby_process = false}));
  CHECK(!StagesAllowed(
      {.rpo_in_room = false, .rpo_room_stages_ok = true, .lobby_process = true, .guest_online_word = 1u}));
}

}  // namespace

int main() {
  OneRowOf32();
  AnyOnlineWordCloses();
  TheTestSwitch();
  WhichProcessListsStages();
  TheTestSwitchKeepsTheRest();
  OnlineRoomWithSharedStages();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
