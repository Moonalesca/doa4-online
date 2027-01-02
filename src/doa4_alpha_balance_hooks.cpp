// Alpha-152's wholesale Dead or Alive Dimensions moveset: the fight hook (doa4_alpha_balance.h, doa4_alpha_attacks.h).
//
// sub_82510EF8 steps the two fighters of a fight. It runs only while a fight is on, when the packs of the slots it
// uses are loaded. The Dimensions moveset stands down where both PCs must hold the same moveset (a netplay session,
// a DOA ONLINE room) and with "Vanilla DoA4 content only", and when the CPU plays Alpha-152 in Story Mode or Time
// Attack; a slot that had Dimensions gets DOA4's untouched vanilla pack and animations back.

#include <cstdint>
#include <fstream>
#include <vector>

#include <rex/kernel/heap.h>
#include <rex/logging/log_category.h>
#include <rex/platform/file.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_alpha_attacks.h"
#include "doa4_alpha_balance.h"
#include "doa4_alpha_command_list.h"
#include "doa4_guest.h"
#include "doa4_sdk.h"
#include "doa4_vanilla.h"
#include "net/np_session.h"
#include "retail/rpo_costume_gate.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82510EF8);
}

namespace {

// Per-slot save buffer for restoring vanilla DOA4 animation pointers [0..999] when switching back.
uint32_t SlotSaveBuffer() {
  static const uint32_t address = [] {
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t made = space ? space->SystemHeapAlloc(doa4::alpha_attacks::kSlotSaveBufferSize) : 0u;
    if (made == 0) REXLOG_ERROR("[doa4][ALPHA152] no guest memory for animation save buffer; keeping DOA4 moveset");
    return made;
  }();
  return address;
}

// Wholesale Dimensions pack + local animations (< 1000), from alpha152_dimensions.bin beside the exe
// (tools/alpha152_dimensions.py builds it from a decrypted DOAD image). Loaded once on the first fight that needs it.
const doa4::alpha_attacks::Bundle& DimensionsBundle(const doa4::GuestBytes& guest) {
  namespace aa = doa4::alpha_attacks;
  static const aa::Bundle bundle = [&guest] {
    aa::Bundle loaded;
    const auto path = rex::platform::GetExecutableFolder() / "alpha152_dimensions.bin";
    std::ifstream in(path, std::ios::binary);
    if (!in) {
      REXLOG_WARN(
          "[doa4][ALPHA152] no alpha152_dimensions.bin beside the exe; run tools/alpha152_dimensions.py to enable "
          "her Dimensions moveset");
      return loaded;
    }
    std::vector<uint8_t> file(aa::kMaxFileSize + 1);
    in.read(reinterpret_cast<char*>(file.data()), std::streamsize(file.size()));
    file.resize(size_t(in.gcount()));
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t address = space && !file.empty() ? space->SystemHeapAlloc(uint32_t(file.size())) : 0u;
    if (address == 0 || !aa::Relocate(file, address, &loaded)) {
      REXLOG_WARN(
          "[doa4][ALPHA152] alpha152_dimensions.bin is invalid or outdated (expected A152DIM2); regenerate it with "
          "tools/alpha152_dimensions.py");
      return aa::Bundle{};
    }
    for (uint32_t i = 0; i < file.size(); ++i) guest.Write(address + i, file[i]);
    REXLOG_INFO("[doa4][ALPHA152] wholesale Dimensions moveset loaded ({} bytes: pack {}, {} animations)", file.size(),
                loaded.pack_size, loaded.anim_count);
    return loaded;
  }();
  return bundle;
}

// The in-game Command List shows the moveset Alpha-152 actually has (doa4_alpha_command_list.h).
void StepCommandList(const doa4::GuestBytes& guest, bool on, bool ready) {
  namespace ab = doa4::alpha_balance;
  using List = doa4::alpha_command_list::List;
  bool here = false;
  for (uint32_t side = 0; side < ab::kSides; ++side) {
    const uint32_t fighter = ab::kFighters + side * ab::kFighterStride;
    here = here || (guest.Read(fighter + ab::kFighterActiveOffset) != 0 &&
                    ab::IsAlphaPack(guest, guest.Read(fighter + ab::kFighterSlotOffset)));
  }
  if (!here) return;
  const List list = (on && ready) ? List::kDimensions : List::kDoa4;
  if (doa4::alpha_command_list::Step(guest, list)) {
    REXLOG_INFO("[doa4][ALPHA152] command list: {}", (on && ready) ? "her Dimensions moves" : "DOA4's rows");
  }
}

}  // namespace

REX_HOOK_RAW(sub_82510EF8) {
  namespace aa = doa4::alpha_attacks;
  namespace ab = doa4::alpha_balance;
  const doa4::GuestBytes guest{[base](uint32_t address) { return base[address]; },
                               [base](uint32_t address, uint8_t value) {
                                 DOA4_RB_ANNOUNCE(base + address, 1);
                                 base[address] = value;
                               }};
  const bool on = rex::cvar::Query<bool>("doa4_alpha152_balance") && !doa4::np::Active() &&
                  !doa4::rpo::gate::InRoom() && !doa4::vanilla::Running();
  bool alpha_in_fight = false;
  for (uint32_t side = 0; side < ab::kSides; ++side) {
    const uint32_t fighter = ab::kFighters + side * ab::kFighterStride;
    if (guest.Read(fighter + ab::kFighterActiveOffset) != 0 &&
        ab::IsAlphaPack(guest, guest.Read(fighter + ab::kFighterSlotOffset))) {
      alpha_in_fight = true;
      break;
    }
  }
  if (alpha_in_fight) {
    const aa::Bundle& bundle = DimensionsBundle(guest);
    const uint32_t save_buf = bundle.Ready() ? SlotSaveBuffer() : 0u;
    for (uint32_t side = 0; side < ab::kSides; ++side) {
      switch (aa::StepSide(guest, side, on, bundle, save_buf)) {
        case aa::Result::kNothing:
          break;
        case aa::Result::kToDimensions:
          REXLOG_INFO("[doa4][ALPHA152] player {} has her wholesale Dimensions moveset (mode {})", side + 1,
                      base[ab::kGameModeAddr]);
          break;
        case aa::Result::kToDoa4:
          REXLOG_INFO("[doa4][ALPHA152] player {} has her vanilla DOA4 moveset (mode {})", side + 1,
                      base[ab::kGameModeAddr]);
          break;
      }
    }
    StepCommandList(guest, on, bundle.Ready() && save_buf != 0u);
  }
  __imp__sub_82510EF8(ctx, base);
}
