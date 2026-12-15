// Alpha-152's teleport light in her colour costume's colour: the two hooks (what they do and why: doa4_teleport_light.h;
// plan notes/plans/2026-11-24-doa4-alpha-teleport-colour-plan.md, Part C). Glue only: the swap sequence is
// teleport_light::DecideSwap, host-tested.
//
//   sub_82378CB8  the effect-command dispatcher (two direct callers in sub_8234F030, the fighter update): r3 (the team
//                 index 0/1 in a match, ruling TC21) is kept for this thread for the call in a FighterScope (D5).
//   sub_82737418  the effect object maker. Only its calls from sub_82736258 at kCallA / kCallB (the teleport light's two
//                 textures) are looked at, and only while the block is reserved and Alpha's colour rows are installed;
//                 the 14 other callers pass straight through. At such a call: efc0 found (D8), DecideSwap; on a swap the
//                 stack word *(*(r5 + 88)) is our set's descriptor for the call and efc0's again after it (D4).
// D10: each hook calls the game's function exactly once; every exception from our code is caught (logged once, no
// swap, the stack word put back if it was replaced). Log lines "[doa4][COLOURS] teleport light: ..." (D11): each set
// when built, one line per fighter when its (slot, model, result) changes, each degrade once per distinct text, efc0's
// descriptor pair whenever it changes (ruling TC47), the SetIntact timing at the first check and every 256th (TC46).

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <exception>
#include <mutex>
#include <optional>
#include <set>
#include <string>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_alpha_colours.h"
#include "doa4_colour_costumes.h"
#include "doa4_freecam_runtime.h"
#include "doa4_guest.h"
#include "doa4_teleport_light.h"
#include "rollback/rb_announce.h"  // DOA4_RB_ANNOUNCE (rollback levelling, ledger R216): empty in the plain target

extern "C" {
REX_EXTERN(__imp__sub_82378CB8);
REX_EXTERN(__imp__sub_82737418);
}

namespace {
namespace ac = doa4::alpha_colours;
namespace tl = doa4::teleport_light;

// Guest bytes through GuestPtr: the vE view (0xE0000000 and up, where the block and efc0 live) sits 0x1000 further on in
// host memory on Windows (rex::memory::detail::PhysicalHostOffset), so base[address] would be wrong there. write_be32 is
// one big-endian 32-bit store (ruling TC45).
doa4::GuestBytes Guest(uint8_t* base) {
  return doa4::GuestBytes{
      [base](uint32_t a) { return *rex::memory::GuestPtr(base, a); },
      [base](uint32_t a, uint8_t v) { DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, a), 1); *rex::memory::GuestPtr(base, a) = v; },
      [base](uint32_t a, uint32_t v) { rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, a), v); }};
}

// Deterministic per-recipe block indices: in mixed-colour Alpha-152 mirrors under rollback, a speculative teleport on
// one peer must not shift the other colour's light-set descriptor VA stored in guest FxNodeObjects.
tl::SetStore g_store{/*deterministic_per_recipe=*/true};
tl::RefusalLatch g_latch;
ac::HookSite g_light_site;

// Each distinct degrade text once per process.
std::mutex g_said_mutex;
std::set<std::string> g_said;
bool FirstTime(const std::string& text) {
  std::lock_guard<std::mutex> lock(g_said_mutex);
  return g_said.insert(text).second;
}

// The name of recipe index i (the i-th colour_costumes::Slots() row of character 16).
std::string RecipeName(uint32_t index) {
  uint32_t i = 0;
  for (const doa4::colour_costumes::SlotDef& d : doa4::colour_costumes::Slots()) {
    if (d.character != ac::kAlphaCharacter) continue;
    if (i++ == index) return d.name;
  }
  return "?";
}

// Builds place `index` of the block (SetStore runs it under its mutex, once per key) and logs the set line.
bool BuildSet(const doa4::GuestBytes& g, const tl::EfcLight& e, uint32_t recipe, uint32_t index, tl::LightSet* out) {
  const uint32_t va = tl::BlockVa() + index * tl::kSetStride, phys = tl::BlockPhys() + index * tl::kSetStride;
  const std::optional<doa4::colourgen::AlphaRecipe> r = tl::RecipeForIndex(recipe);
  std::string why = "recipe index " + std::to_string(recipe) + " has no recipe";
  const auto t0 = std::chrono::steady_clock::now();
  const bool ok = r && tl::BuildLightSet(g, e, *r, va, phys, out, &why);
  const long long us =
      std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - t0).count();
  if (ok) {
    REXLOG_INFO(
        "[doa4][COLOURS] teleport light: set {} built for recipe {} ({}): source descriptors A {:#010x} B {:#010x}, "
        "data {:#010x} and {:#010x} (physical {:#010x}), descriptors {:#010x} {:#010x}, {} us",
        index, recipe, RecipeName(recipe), e.tex[0].desc, e.tex[1].desc, va, va + tl::kDataOffset[1], phys, out->desc[0],
        out->desc[1], us);
  } else {
    REXLOG_WARN("[doa4][COLOURS] teleport light: set {} for recipe {} ({}) not built: {} (that key keeps the game's light)",
                index, recipe, RecipeName(recipe), why);
  }
  return ok;
}

// TC47: efc0's descriptor pair whenever it differs from the last one seen.
std::atomic<uint64_t> g_last_pair{0};
std::atomic<uint32_t> g_pair_changes{0};
void NotePair(const tl::EfcLight& e) {
  const uint64_t pair = (uint64_t(e.tex[0].desc) << 32) | e.tex[1].desc;
  if (g_last_pair.exchange(pair, std::memory_order_relaxed) == pair) return;
  REXLOG_INFO("[doa4][COLOURS] teleport light: efc0 descriptors A {:#010x} B {:#010x} (data {:#010x} {}x{}, {:#010x} {}x{}), "
              "pair change {} of the process",
              e.tex[0].desc, e.tex[1].desc, e.tex[0].data, e.tex[0].width, e.tex[0].height, e.tex[1].data,
              e.tex[1].width, e.tex[1].height, g_pair_changes.fetch_add(1, std::memory_order_relaxed) + 1);
}

// TC46 / TC54: SetIntact's time. Counted per DecideSwap call that ran it (calls), per SetIntact check (checks: 1 or 2
// per call) and per swap given (swaps); mean and max are per CHECK. The line at the first such call and every 256th.
std::mutex g_time_mutex;
uint64_t g_time_calls = 0, g_time_checks = 0, g_time_swaps = 0, g_time_sum_ns = 0, g_time_max_ns = 0;
void NoteTiming(const tl::SwapDecision& d) {
  if (d.intact_checks == 0) return;
  std::lock_guard<std::mutex> lock(g_time_mutex);
  ++g_time_calls;
  g_time_checks += d.intact_checks;
  if (d.swap) ++g_time_swaps;
  g_time_sum_ns += d.intact_ns;
  if (d.intact_max_ns > g_time_max_ns) g_time_max_ns = d.intact_max_ns;
  if (g_time_calls == 1 || g_time_calls % 256 == 0) {
    REXLOG_INFO("[doa4][COLOURS] teleport light: SetIntact timing: {} calls, {} checks, {} swaps; per check mean {:.1f} "
                "us, max {:.1f} us",
                g_time_calls, g_time_checks, g_time_swaps, double(g_time_sum_ns) / double(g_time_checks) / 1000.0,
                double(g_time_max_ns) / 1000.0);
  }
}

// One line per fighter when its (slot, model, result) changes; result = the set's place, or none.
std::atomic<uint64_t> g_fighter_last[4] = {~0ull, ~0ull, ~0ull, ~0ull};
void NoteFighter(const doa4::GuestBytes& g, int fighter, const ac::Rows& rows, const tl::SwapDecision& d) {
  if (fighter < 0 || fighter > 3) return;
  const uint32_t slot = ac::SlotForPlayer(g, uint32_t(fighter)), model = ac::ModelForPlayer(g, uint32_t(fighter));
  const std::optional<uint32_t> recipe = tl::RecipeIndexFor(g, uint32_t(fighter), rows);
  const uint32_t result = d.swap ? d.swap->set_index : (recipe ? 0xFEu : 0xFFu);
  const uint64_t key = (uint64_t(slot & 0xFF) << 40) | (uint64_t(model & 0xFFFF) << 16) | result;
  if (g_fighter_last[fighter].exchange(key, std::memory_order_relaxed) == key) return;
  std::string what;
  if (d.swap) {
    what = "set " + std::to_string(d.swap->set_index) + " (recipe " + (recipe ? RecipeName(*recipe) : "?") +
           "), descriptor swapped";
  } else if (recipe) {
    what = "recipe " + RecipeName(*recipe) + " but no swap (see the degrade line)";
  } else {
    what = "no recipe: the game's own light";
  }
  REXLOG_INFO("[doa4][COLOURS] teleport light: fighter {}: slot {} model {}: {}", fighter, slot, model, what);
}

std::atomic<uint64_t> g_rewrites{0};
std::atomic<bool> g_full_said{false};
}  // namespace

// D5: the fighter of this thread's effect commands, for the call.
// While Free Camera is paused (fx_UpdateEffectNodeLists skipped), skip spawning
// fighter effects so persistent (bit-31 / 0x8302F048) emitters cannot pile up in
// fx_GetEffectManager()->liveNodes and overflow g_gfx_FrameArena.
REX_HOOK_RAW(sub_82378CB8) {
  if (doa4::freecam::runtime::ShouldFreezeTimers()) return;
  tl::FighterScope scope(ctx.r3.u32 < 4 ? int(ctx.r3.u32) : -1);
  __imp__sub_82378CB8(ctx, base);
}

// D4 / D10: the teleport light's descriptor swapped for a colour Alpha's calls A and B.
REX_HOOK_RAW(sub_82737418) {
  ac::CheckHookThread("teleport light hook", g_light_site);
  const uint32_t lr = uint32_t(ctx.lr);
  if (!tl::BlockInstalled() || !ac::Installed() || (lr != tl::kCallA && lr != tl::kCallB)) {
    __imp__sub_82737418(ctx, base);
    return;
  }
  const doa4::GuestBytes g = Guest(base);
  uint32_t list = 0, orig = 0;
  bool swapped = false;
  try {
    std::string why;
    const std::optional<tl::EfcLight> efc = tl::FindEfcLight(g, &why);
    if (!efc) {
      if (FirstTime("efc0: " + why))
        REXLOG_WARN("[doa4][COLOURS] teleport light: {} (no swap while efc0 has that shape)", why);
    } else {
      NotePair(*efc);
      const uint32_t r5 = ctx.r5.u32;
      const int fighter = tl::FighterScope::Current();
      const ac::Rows& rows = ac::detail::State();  // written once at start-up before guest code (Install)
      const tl::SetBuilder build = [&g](const tl::EfcLight& e, uint32_t recipe, uint32_t index, tl::LightSet* out) {
        return BuildSet(g, e, recipe, index, out);
      };
      const tl::SwapDecision d = tl::DecideSwap(g, lr, r5, fighter, *efc, rows, g_store, build, tl::BlockVa(), g_latch);
      NoteTiming(d);
      if (!d.why.empty() && FirstTime(d.why)) REXLOG_WARN("[doa4][COLOURS] teleport light: {}", d.why);
      if (d.rewrote) {
        const uint64_t n = g_rewrites.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n <= 8 || n % 256 == 0)
          REXLOG_WARN("[doa4][COLOURS] teleport light: set {} was not intact: rewritten from efc0 (rewrite {} of the "
                      "process)",
                      d.swap->set_index, n);
      }
      if (!d.swap && g_store.Full() && !g_full_said.exchange(true))
        REXLOG_WARN("[doa4][COLOURS] teleport light: all {} places in use: a new key keeps the game's light",
                    tl::kMaxLightSets);
      const uint32_t k = lr == tl::kCallA ? 0 : 1;
      list = g.ReadBe32(r5 + tl::kListPtr);
      if (g.ReadBe32(list) == efc->tex[k].desc) NoteFighter(g, fighter, rows, d);
      if (d.swap) {
        orig = g.ReadBe32(list);  // efc0's own descriptor for the call (DecideSwap swaps only then)
        g.write_be32(list, d.swap->desc);
        swapped = true;
      }
    }
  } catch (const std::exception& e) {
    if (swapped) g.write_be32(list, orig);
    swapped = false;
    if (FirstTime(std::string("exception: ") + e.what()))
      REXLOG_ERROR("[doa4][COLOURS] teleport light: exception in the swap hook, no swap: {}", e.what());
  } catch (...) {
    if (swapped) g.write_be32(list, orig);
    swapped = false;
    if (FirstTime("exception: unknown"))
      REXLOG_ERROR("[doa4][COLOURS] teleport light: unknown exception in the swap hook, no swap");
  }
  __imp__sub_82737418(ctx, base);
  if (swapped) g.write_be32(list, orig);
}
