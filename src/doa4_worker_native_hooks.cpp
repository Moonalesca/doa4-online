// Native worker morph-target vertex blending (0.4.28): the hook for sub_82375330.
// The bit-exact core is in doa4_worker_native.h.
//
// Environment, read once at start:
//   DOA4_NATIVE_WORKER         unset or 1: on; 0: off (the recompiled function)
//   DOA4_NATIVE_WORKER_VERIFY  1: a test run. Each call runs the native function, snapshots the frame, vscr.sat, and every
//                              written vertex byte, restores the stack and vscr.sat, runs the recompiled function, and
//                              compares all of them. A difference is an error line; the recompiled result stays.

#include <simde/x86/sse4.1.h>

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>
#include <vector>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#if defined(DOA4_ROLLBACK)
#include <rex/savestate.h>
#endif

#include "doa4_worker_native.h"

REX_EXTERN(__imp__sub_82375330);
REX_EXTERN(__imp__sub_823769C0);
REX_EXTERN(__imp__sub_82375A50);
REX_EXTERN(sub_82377B18);
REX_EXTERN(sub_82377F30);
REX_EXTERN(sub_82377EE0);

namespace {
namespace wn = doa4::worker_native;

bool ReadEnabled() {
  const char* text = std::getenv("DOA4_NATIVE_WORKER");
  if (!text || !*text) return true;
  return std::string_view(text) != "0";
}
bool ReadVerify() {
  const char* text = std::getenv("DOA4_NATIVE_WORKER_VERIFY");
  return text && std::string_view(text) == "1";
}
const bool g_enabled = ReadEnabled();
const bool g_verify = ReadVerify();

struct CallGuest {
  PPCContext& ctx;
  uint8_t* base;

  [[gnu::noinline]] uint32_t lock_vbs(uint32_t table_addr, uint32_t arg_r3, uint32_t mesh_idx, uint32_t tag, uint32_t flag) {
    ctx.r3.u64 = table_addr;
    ctx.r4.u64 = arg_r3;
    ctx.r5.u64 = mesh_idx;
    ctx.r6.u64 = tag;
    ctx.r7.u64 = flag;
    ctx.lr = 0x823753A4u;
    sub_82377B18(ctx, base);
    return ctx.r3.u32;
  }

  [[gnu::noinline]] void post_normals(uint32_t arg_r3, uint32_t mesh_idx) {
    ctx.r3.u64 = arg_r3;
    ctx.r4.u64 = mesh_idx;
    ctx.lr = 0x82375A34u;
    sub_82377F30(ctx, base);
  }

  [[gnu::noinline]] void unlock_vbs(uint32_t table_addr, uint32_t handle) {
    ctx.r3.u64 = table_addr;
    ctx.r4.u64 = handle;
    ctx.lr = 0x82375A40u;
    sub_82377EE0(ctx, base);
  }

  [[gnu::noinline]] void set_flush_mode(bool on) { ctx.fpscr.SetFlushMode(on); }
  bool nj() const { return ctx.vscr.nj != 0; }
#if defined(DOA4_ROLLBACK)
  __attribute__((always_inline)) void announce(uint32_t addr, uint32_t len) const {
    const uint8_t* map = base - 0x100000;
    if (__builtin_expect((map[addr >> 12] | map[(addr + len - 1u) >> 12]) != 0, 0)) {
      rex_savestate_miss(addr, len);
    }
  }
#endif
};

[[gnu::noinline]] int NativeBlend(PPCContext& ctx, uint8_t* base) {
  wn::SavedRegisters saved;
  const PPCRegister* const kept[12] = {&ctx.r20, &ctx.r21, &ctx.r22, &ctx.r23, &ctx.r24, &ctx.r25,
                                       &ctx.r26, &ctx.r27, &ctx.r28, &ctx.r29, &ctx.r30, &ctx.r31};
  for (int i = 0; i < 12; ++i) saved.r20_r31[i] = kept[i]->u64;
  saved.f30 = ctx.f30.u64;
  saved.f31 = ctx.f31.u64;
  saved.lr = static_cast<uint32_t>(ctx.lr);

  const uint32_t r1 = ctx.r1.u32;
  const uint32_t arg_r3 = ctx.r3.u32;
  const uint32_t desc = ctx.r4.u32;
  const int32_t idx0 = ctx.r5.s32;
  const int32_t idx1 = ctx.r7.s32;
  const int32_t flag_r10 = ctx.r10.s32;
  const double f1 = ctx.f1.f64;
  const double f2 = ctx.f2.f64;

  ctx.r1.u32 = r1 - wn::kFrameSize;
  const int rc = wn::BlendMorphVertices(base, r1, arg_r3, desc, idx0, idx1, flag_r10, f1, f2, saved, ctx.vscr.sat,
                                        CallGuest{ctx, base});
  ctx.r1.u32 = r1;
  ctx.lr = saved.lr;
  if (rc == wn::kRunOriginal) {
    ctx.r3.u64 = arg_r3;
    ctx.r4.u64 = desc;
    ctx.r5.s64 = idx0;
    ctx.r7.s64 = idx1;
    ctx.r10.s64 = flag_r10;
    ctx.f1.f64 = f1;
    ctx.f2.f64 = f2;
  }
  return rc;
}

std::atomic<uint64_t> g_calls{0}, g_original{0}, g_different{0};

struct WrittenSlice {
  uint32_t addr;
  uint32_t len;
  uint32_t data_offset;
};

void SnapshotWrittenVertices(uint8_t* base, uint32_t frame, uint32_t desc, std::vector<WrittenSlice>& slices,
                             std::vector<uint8_t>& bytes) {
  slices.clear();
  bytes.clear();
  const uint32_t mode = wn::LoadU32(base, desc + 16u);
  if (mode >= 3u) return;
  uint32_t cmd_ptr = wn::LoadU32(base, desc + 24u);
  for (;;) {
    const uint32_t entry = wn::LoadU32(base, cmd_ptr);
    if (entry == 0xFFFFFFFFu) break;
    const uint32_t submesh = (entry >> 24) & 0x7Fu;
    const uint32_t offset = entry & 0x00FFFFFFu;
    const uint32_t dst = wn::LoadU32(base, frame + 148u + submesh * 20u) + offset;
    const uint32_t is_packed = wn::LoadU32(base, frame + 160u + submesh * 20u);
    auto record = [&](uint32_t addr, uint32_t len) {
      const uint32_t off = static_cast<uint32_t>(bytes.size());
      slices.push_back({addr, len, off});
      const uint8_t* p = wn::At(base, addr);
      bytes.insert(bytes.end(), p, p + len);
    };
    if (mode == 2u) {
      record(dst, 12u);
      if (is_packed != 0u)
        record((dst + 12u) & ~3u, 4u);
      else
        record(dst + 12u, 12u);
    } else if (mode == 1u) {
      if (is_packed != 0u)
        record((dst + 12u) & ~3u, 4u);
      else
        record(dst + 12u, 12u);
    } else {
      record(dst, 12u);
    }
    cmd_ptr += 4u;
  }
}

[[gnu::noinline]] void VerifyBlend(PPCContext& ctx, uint8_t* base) {
  constexpr uint32_t kStack = wn::kFrameSize;
  thread_local std::vector<WrittenSlice> slices;
  thread_local std::vector<uint8_t> native_verts;

  uint8_t stack_before[kStack], stack_after[kStack];
  const uint32_t r1 = ctx.r1.u32;
  const uint32_t frame = r1 - kStack;
  uint8_t* const stack = wn::At(base, frame);

  const uint64_t in_r3 = ctx.r3.u64, in_r4 = ctx.r4.u64, in_r5 = ctx.r5.u64;
  const uint64_t in_r7 = ctx.r7.u64, in_r10 = ctx.r10.u64, in_lr = ctx.lr;
  const uint64_t in_f1 = ctx.f1.u64, in_f2 = ctx.f2.u64;
  const uint8_t sat_before = ctx.vscr.sat;
  uint64_t saved_before[14] = {ctx.r20.u64, ctx.r21.u64, ctx.r22.u64, ctx.r23.u64, ctx.r24.u64, ctx.r25.u64, ctx.r26.u64,
                               ctx.r27.u64, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64, ctx.r31.u64, ctx.f30.u64, ctx.f31.u64};

  const int32_t idx0 = ctx.r5.s32, idx1 = ctx.r7.s32;
  const uint32_t desc = ctx.r4.u32;
  const bool in_bounds = idx0 >= 0 && idx1 >= 0 && idx0 < static_cast<int32_t>(wn::LoadU32(base, desc + 20u)) &&
                         idx1 < static_cast<int32_t>(wn::LoadU32(base, desc + 20u));

  std::memcpy(stack_before, stack, kStack);
  const int rc = NativeBlend(ctx, base);
  const uint8_t sat_native = ctx.vscr.sat;
  std::memcpy(stack_after, stack, kStack);

  const uint64_t saved_native[14] = {ctx.r20.u64, ctx.r21.u64, ctx.r22.u64, ctx.r23.u64, ctx.r24.u64, ctx.r25.u64, ctx.r26.u64,
                                     ctx.r27.u64, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64, ctx.r31.u64, ctx.f30.u64, ctx.f31.u64};
  const uint32_t r1_native = ctx.r1.u32;

  if (rc != wn::kRunOriginal && in_bounds) SnapshotWrittenVertices(base, frame, desc, slices, native_verts);

  // Restore stack, vscr.sat, and input registers, then run the original recompiled function.
  std::memcpy(stack, stack_before, kStack);
  ctx.vscr.sat = sat_before;
  ctx.r1.u32 = r1;
  ctx.r3.u64 = in_r3;
  ctx.r4.u64 = in_r4;
  ctx.r5.u64 = in_r5;
  ctx.r7.u64 = in_r7;
  ctx.r10.u64 = in_r10;
  ctx.lr = in_lr;
  ctx.f1.u64 = in_f1;
  ctx.f2.u64 = in_f2;
  __imp__sub_82375330(ctx, base);

  const uint64_t calls = g_calls.fetch_add(1, std::memory_order_relaxed) + 1;
  if (rc == wn::kRunOriginal) {
    g_original.fetch_add(1, std::memory_order_relaxed);
  } else {
    const bool same_stack = std::memcmp(stack, stack_after, kStack) == 0;
    const bool same_sat = sat_native == ctx.vscr.sat;
    const bool same_regs = r1_native == r1 && std::memcmp(saved_before, saved_native, sizeof saved_before) == 0;
    bool same_verts = true;
    uint32_t bad_addr = 0;
    if (in_bounds) {
      for (const WrittenSlice& s : slices) {
        if (std::memcmp(wn::At(base, s.addr), native_verts.data() + s.data_offset, s.len) != 0) {
          same_verts = false;
          bad_addr = s.addr;
          break;
        }
      }
    }
    if (!same_stack || !same_sat || !same_regs || !same_verts) {
      uint32_t stack_at = 0;
      while (stack_at < kStack && stack[stack_at] == stack_after[stack_at]) ++stack_at;
      if (g_different.fetch_add(1, std::memory_order_relaxed) < 20)
        REXLOG_ERROR("[doa4][CPU] native worker: sub_82375330 differs: verts {} (at {:08X}), stack {} (from frame+{:d}), "
                     "sat {} (native {} orig {}), regs {}; desc {:08X} idx0 {} idx1 {}",
                     same_verts ? "equal" : "different", bad_addr, same_stack ? "equal" : "different",
                     static_cast<int>(stack_at), same_sat ? "equal" : "different", sat_native, ctx.vscr.sat,
                     same_regs ? "equal" : "different", desc, idx0, idx1);
    }
  }
  if ((calls & (calls - 1)) == 0 || calls % 100000 == 0)
    REXLOG_INFO("[doa4][CPU] native worker: sub_82375330 verified {} calls, {} left to the original, {} different", calls,
                g_original.load(std::memory_order_relaxed), g_different.load(std::memory_order_relaxed));
}
}  // namespace

extern "C" void doa4_worker_native_log() {
  REXLOG_INFO("[doa4][CPU] native worker: {}{}", g_enabled ? "on" : "off", g_verify ? ", verifying each call" : "");
}

REX_HOOK_RAW(sub_82375330) {
  if (!g_enabled) return __imp__sub_82375330(ctx, base);
  if (g_verify) [[unlikely]] return VerifyBlend(ctx, base);
  if (NativeBlend(ctx, base) == wn::kRunOriginal) [[unlikely]] __imp__sub_82375330(ctx, base);
}

REX_HOOK_RAW(sub_823769C0) {
  if (!g_enabled) return __imp__sub_823769C0(ctx, base);
  const uint32_t r1 = ctx.r1.u32;
  const uint32_t arg_r3 = ctx.r3.u32;
  const uint32_t desc = ctx.r4.u32;
  const int32_t idx0 = ctx.r5.s32;
  const int32_t flag_r8 = ctx.r8.s32;
  const double f1 = ctx.f1.f64;
  const uint64_t saved_lr = ctx.lr;
  ctx.r1.u32 = r1 - wn::kFrameSize1;
  const int rc =
      wn::BlendMorphVertices1OverVB(base, r1, arg_r3, desc, idx0, flag_r8, f1, ctx.vscr.sat, CallGuest{ctx, base});
  ctx.r1.u32 = r1;
  ctx.lr = saved_lr;
  if (rc == wn::kRunOriginal) [[unlikely]] {
    ctx.r3.u64 = arg_r3;
    ctx.r4.u64 = desc;
    ctx.r5.s64 = idx0;
    ctx.r8.s64 = flag_r8;
    ctx.f1.f64 = f1;
    __imp__sub_823769C0(ctx, base);
  }
}

REX_HOOK_RAW(sub_82375A50) {
  if (!g_enabled) return __imp__sub_82375A50(ctx, base);
  const uint32_t r1 = ctx.r1.u32;
  const uint32_t arg_r3 = ctx.r3.u32;
  const uint32_t desc = ctx.r4.u32;
  const int32_t idx0 = ctx.r5.s32;
  const int32_t idx1 = ctx.r7.s32;
  const int32_t idx2 = ctx.r9.s32;
  const double f1 = ctx.f1.f64;
  const double f2 = ctx.f2.f64;
  const double f3 = ctx.f3.f64;
  const uint64_t saved_lr = ctx.lr;
  ctx.r1.u32 = r1 - wn::kFrameSize3;
  const int rc = wn::BlendMorphVertices3(base, r1, arg_r3, desc, idx0, idx1, idx2, f1, f2, f3, ctx.vscr.sat,
                                         CallGuest{ctx, base});
  ctx.r1.u32 = r1;
  ctx.lr = saved_lr;
  if (rc == wn::kRunOriginal) [[unlikely]] {
    ctx.r3.u64 = arg_r3;
    ctx.r4.u64 = desc;
    ctx.r5.s64 = idx0;
    ctx.r7.s64 = idx1;
    ctx.r9.s64 = idx2;
    ctx.f1.f64 = f1;
    ctx.f2.f64 = f2;
    ctx.f3.f64 = f3;
    __imp__sub_82375A50(ctx, base);
  }
}
