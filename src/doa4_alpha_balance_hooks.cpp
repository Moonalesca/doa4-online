// Alpha-152's Dimensions balance: the hook (what it does and why: doa4_alpha_balance.h).
//
// sub_82510EF8 steps the two fighters of a fight. It runs only while a fight is on, when the packs of the slots it
// uses are loaded. The balance stands down where both PCs must hold the same moveset (a netplay
// session, a DOA ONLINE room) and with "Vanilla DoA4 content only"; a pack that has it then gets DOA4's values back.

#include <atomic>
#include <cstdint>
#include <fstream>
#include <vector>

#include <rex/kernel/heap.h>
#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/platform/file.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_alpha_attacks.h"
#include "doa4_alpha_balance.h"
#include "doa4_alpha_command_list.h"
#include "doa4_guest.h"
#include "doa4_phase4_test_hooks.h"
#include "doa4_sdk.h"
#include "doa4_vanilla.h"
#include "net/np_session.h"
#include "retail/rpo_costume_gate.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82510EF8);
}

namespace {

// The command lists, programs, grab rows and scripts of her Dimensions attacks (doa4_alpha_attacks.h). Made in the first
// fight that needs it and kept.
uint32_t AttackBuffers() {
  static const uint32_t address = [] {
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t made = space ? space->SystemHeapAlloc(doa4::alpha_attacks::kBufferSize) : 0u;
    if (made == 0) REXLOG_ERROR("[doa4][ALPHA152] attacks: no guest memory; she keeps her DOA4 attacks");
    return made;
  }();
  return address;
}

// The dive's and the back + P strike's animations, from alpha152_dimensions.bin beside the exe
// (tools/alpha152_dimensions.py makes it). Read in the first fight that needs it and kept; without the file those two attacks stay out.
const doa4::alpha_attacks::Animations& AttackAnimations(const doa4::GuestBytes& guest) {
  namespace aa = doa4::alpha_attacks;
  static const aa::Animations animations = [&guest] {
    aa::Animations found;
    const auto path = rex::platform::GetExecutableFolder() / "alpha152_dimensions.bin";
    std::ifstream in(path, std::ios::binary);
    if (!in) {
      REXLOG_INFO("[doa4][ALPHA152] attacks: no alpha152_dimensions.bin; without the dive and the back + P strike");
      return found;
    }
    std::vector<uint8_t> file(aa::kMaxFileSize + 1);
    in.read(reinterpret_cast<char*>(file.data()), std::streamsize(file.size()));
    file.resize(size_t(in.gcount()));
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t address = space && !file.empty() ? space->SystemHeapAlloc(uint32_t(file.size())) : 0u;
    if (address == 0 || !aa::Relocate(file, address, &found)) {
      REXLOG_WARN("[doa4][ALPHA152] attacks: alpha152_dimensions.bin cannot be used; without the dive and that strike");
      return aa::Animations{};
    }
    for (uint32_t i = 0; i < file.size(); ++i) guest.Write(address + i, file[i]);
    REXLOG_INFO("[doa4][ALPHA152] attacks: animations of the dive and the back + P strike loaded ({} bytes)",
                file.size());
    return found;
  }();
  return animations;
}

// Brings the attacks of the pack in fighter `side`'s slot in line with its balance.
void StepAttacks(const doa4::GuestBytes& guest, uint32_t side) {
  namespace aa = doa4::alpha_attacks;
  namespace ab = doa4::alpha_balance;
  static std::atomic<bool> warned{false};
  const uint32_t fighter = ab::kFighters + side * ab::kFighterStride;
  if (guest.Read(fighter + ab::kFighterActiveOffset) == 0) return;
  const uint32_t slot = guest.Read(fighter + ab::kFighterSlotOffset);
  if (!ab::IsAlphaPack(guest, slot)) return;
  switch (aa::StepSlot(guest, slot, AttackBuffers(), AttackAnimations(guest))) {
    case aa::Result::kNothing:
      break;
    case aa::Result::kAdded:
      REXLOG_INFO("[doa4][ALPHA152] attacks: player {} has her Dimensions attacks", side + 1);
      break;
    case aa::Result::kRemoved:
      REXLOG_INFO("[doa4][ALPHA152] attacks: player {} has her DOA4 attacks", side + 1);
      break;
    case aa::Result::kFailed:
      if (!warned.exchange(true)) {
        REXLOG_WARN("[doa4][ALPHA152] attacks: her moveset file is not the expected one; attacks left as they are");
      }
      break;
  }
}

// The in-game Command List shows the moveset the box gives her (doa4_alpha_command_list.h).
void StepCommandList(const doa4::GuestBytes& guest, bool on) {
  namespace ab = doa4::alpha_balance;
  using List = doa4::alpha_command_list::List;
  bool here = false;
  for (uint32_t side = 0; side < ab::kSides; ++side) {
    const uint32_t fighter = ab::kFighters + side * ab::kFighterStride;
    here = here || (guest.Read(fighter + ab::kFighterActiveOffset) != 0 &&
                    ab::IsAlphaPack(guest, guest.Read(fighter + ab::kFighterSlotOffset)));
  }
  if (!here) return;
  const List list = !on                                ? List::kDoa4
                    : AttackAnimations(guest).Ready() ? List::kDimensions
                                                      : List::kDimensionsNoAnimations;
  if (doa4::alpha_command_list::Step(guest, list)) {
    REXLOG_INFO("[doa4][ALPHA152] command list: {}", on ? "her Dimensions moves" : "DOA4's rows");
  }
}

}  // namespace

REX_HOOK_RAW(sub_82510EF8) {
  namespace ab = doa4::alpha_balance;
  static std::atomic<bool> warned{false};
  const doa4::GuestBytes guest{[base](uint32_t address) { return base[address]; },
                               [base](uint32_t address, uint8_t value) {
                                 DOA4_RB_ANNOUNCE(base + address, 1);
                                 base[address] = value;
                               }};
  const bool on = rex::cvar::Query<bool>("doa4_alpha152_balance") && !doa4::np::Active() &&
                  !doa4::rpo::gate::InRoom() && !doa4::vanilla::Running();
  for (uint32_t side = 0; side < ab::kSides; ++side) {
    switch (ab::StepSide(guest, side, on)) {
      case ab::Result::kNothing:
        break;
      case ab::Result::kToDimensions:
        REXLOG_INFO("[doa4][ALPHA152] balance: player {} has her Dimensions balance (mode {})", side + 1,
                    base[ab::kGameModeAddr]);
        break;
      case ab::Result::kToDoa4:
        REXLOG_INFO("[doa4][ALPHA152] balance: player {} has her DOA4 moveset (mode {})", side + 1,
                    base[ab::kGameModeAddr]);
        break;
      case ab::Result::kUnknownPack:
        if (!warned.exchange(true)) {
          REXLOG_WARN("[doa4][ALPHA152] balance: her moveset file is not the expected one; left as it is");
        }
        break;
    }
    StepAttacks(guest, side);
  }
  StepCommandList(guest, on);
  doa4::phase4_test::BeforeFightStep(ctx, base);  // the game's function takes no arguments
  __imp__sub_82510EF8(ctx, base);
}
