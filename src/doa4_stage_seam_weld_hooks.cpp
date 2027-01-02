// Stage XPR2 load hook: welds mirrored X=0 HEND3N normal seams on stage packs before
// sub_8277E648 (res_BuildEntryArrayFromLoadedModel -> gfx_LoadXpr2ResourcePack) parses
// and uploads them.
//
// Runs exclusively on the 2 stage model-pack slots (g_stage_SlotHeaps[0..1].modelPackFile,
// paired with the stage slot pointers at 0x830ADCE0 + slot*12 whose dereferenced object matches
// sub_8277E648's r3), on the async loader thread, leaving fighter/costume/UI/avatar XPR2 packs
// and guest simulation memory untouched.

#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_stage_seam_weld.h"
#include "doa4_suits_material_fix.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_8277E648);
}

namespace {

namespace ssw = doa4::stage_seam_weld;

int MatchStageModelPackSlot(uint8_t* base, uint32_t obj_ptr, uint32_t xpr2_ptr) {
  if (obj_ptr == 0u || xpr2_ptr == 0u) return -1;
  for (uint32_t slot = 0u; slot < ssw::kStageSlotCount; ++slot) {
    const uint32_t slot_ptr = rex::memory::load_and_swap<uint32_t>(
        rex::memory::GuestPtr(base, ssw::kStageSlotObjTableAddr + slot * ssw::kStageSlotObjStride));
    const uint32_t expected_xpr2_ptr = rex::memory::load_and_swap<uint32_t>(
        rex::memory::GuestPtr(base, ssw::kStageModelPackTableAddr + slot * ssw::kStageModelPackStride));
    if (slot_ptr != 0u && xpr2_ptr == expected_xpr2_ptr) {
      const uint32_t bound_obj = rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, slot_ptr));
      if (bound_obj == obj_ptr) {
        return static_cast<int>(slot);
      }
    }
  }
  return -1;
}

}  // namespace

REX_HOOK_RAW(sub_8277E648) {
  const uint32_t obj_ptr = ctx.r3.u32;
  const uint32_t xpr2_ptr = ctx.r4.u32;
  const int stage_slot = MatchStageModelPackSlot(base, obj_ptr, xpr2_ptr);
  if (stage_slot >= 0) {
    uint8_t* const xpr2_host = rex::memory::GuestPtr(base, xpr2_ptr);
    const ssw::WeldStats stats = ssw::WeldStageXpr2InPlace(xpr2_host, ssw::kStageModelPackMaxBytes);
    if (stats.vertices_welded > 0u) {
      REXLOG_INFO(
          "[doa4][STAGE] welded {} mirrored X=0 seam vertices ({} groups across {}/{} VBUFs) in stage slot {}",
          stats.vertices_welded, stats.groups_welded, stats.vbufs_welded, stats.vbufs_scanned, stage_slot);
    }
  }
  __imp__sub_8277E648(ctx, base);
  if (stage_slot < 0 && xpr2_ptr != 0u && (ctx.r3.u32 & 0xFFu) != 0u) {
#if defined(DOA4_ROLLBACK)
    const uint32_t patched = doa4::suits_material_fix::FixRelocatedXpr2InPlace(
        base, xpr2_ptr, [base](uint32_t addr, uint32_t sz) {
          DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, addr), sz);
        });
#else
    const uint32_t patched = doa4::suits_material_fix::FixRelocatedXpr2InPlace(base, xpr2_ptr);
#endif
    if (patched > 0u) {
      REXLOG_INFO("[doa4][SUITS] attenuated vay_sk_d panty material on xpr2={:#x} ({} submesh(es))", xpr2_ptr,
                  patched);
    }
  }
}
