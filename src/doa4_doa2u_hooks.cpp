// The DOA2U runtime's game hooks (DOA2U phase 2 plan, Task 1b). The DOA2U import patch (third-party code used in DOA4
// Online with its authors' permission; see THIRD_PARTY_NOTICES.md) edited 14 guest functions in generated/. generated/
// is never edited here: each of them is one REX_HOOK_RAW wrapper below.
// - Seven where the patch only acted at the body's entry (a scope object whose destructor acts at the exit, or a call
//   or early return before the body): the wrapper does the same around __imp__, the generated body. The prologue the
//   patch put its scope after (REX_FUNC_PROLOGUE) only states an alignment or opens a profiling zone, and a scope's
//   destructor runs after __imp__ returns, as it ran after the body, reading ctx then.
// - Seven where the patch edited lines inside the body: the wrapper calls the CopyOf_ copy (doa4_doa2u_copies.cpp).
//
// Inert without packages: the first statement of every wrapper runs the generated body alone and returns unless
// doa2u::Active() (InstallPackages loaded at least one package). Active, the bridge hook pointers and the runtime's
// package state are all written by InstallPackages, once, in OnPostSetup before any guest code runs (doa2u::InstallAtStartUp,
// called by the app's InstallLobbyCostumes in a lobby process); the hooks only read them.
//
// tests/tools/test_doa2u_copies.py pins every wrapper's statements; tests/host/doa2u_runtime_host_test.cpp drives
// them (cases hooks_inert_without_packages and hooks_route_to_runtime_with_package).

#include <cstdint>

#include <rex/hook.h>
#include <rex/ppc/context.h>

#include "doa2u_bridge.h"
#include "doa2u_runtime.h"
#include "doa4_doa2u_copies.h"
#include "generated/default/dead_or_alive_4_init.h"

// ---- entry/exit wrappers ----------------------------------------------------------------------------------------

// Accessory, kind 0, stage 1: the descriptor in r3.
REX_HOOK_RAW(sub_8233F708) {
  if (!doa4::doa2u::Active()) return __imp__sub_8233F708(ctx, base);
  doa4::SourceAccessoryScope doa2u_accessory{ctx, base, ctx.r3.u32, 0, 1};
  __imp__sub_8233F708(ctx, base);
}

// Accessory, kind 0, stage 0: the descriptor in r5.
REX_HOOK_RAW(sub_8233F8C8) {
  if (!doa4::doa2u::Active()) return __imp__sub_8233F8C8(ctx, base);
  doa4::SourceAccessoryScope doa2u_accessory{ctx, base, ctx.r5.u32, 0};
  __imp__sub_8233F8C8(ctx, base);
}

// Wing frames, kind 7: the descriptor in r4.
REX_HOOK_RAW(sub_823415D8) {
  if (!doa4::doa2u::Active()) return __imp__sub_823415D8(ctx, base);
  doa4::SourceAccessoryScope source_wing_frames{ctx, base, ctx.r4.u32, 7};
  __imp__sub_823415D8(ctx, base);
}

// Effect 9: the runtime draws it itself (and the body is skipped) when it answers true.
REX_HOOK_RAW(sub_82342668) {
  if (!doa4::doa2u::Active()) return __imp__sub_82342668(ctx, base);
  if (doa4::source_effect_hook && doa4::source_effect_hook(ctx, base, ctx.r4.u32, 9)) return;
  __imp__sub_82342668(ctx, base);
}

// Surface binding: the model object in r3, its resource in r4; the model hash is matched here.
REX_HOOK_RAW(sub_8277E158) {
  if (!doa4::doa2u::Active()) return __imp__sub_8277E158(ctx, base);
  doa4::SurfaceBindingScope surface_binding(ctx, base, ctx.r3.u32, ctx.r4.u32);
  __imp__sub_8277E158(ctx, base);
}

// Model destroyed: the runtime forgets the object in r3.
REX_HOOK_RAW(sub_8277E408) {
  if (!doa4::doa2u::Active()) return __imp__sub_8277E408(ctx, base);
  if (doa4::surface_destroy_hook) doa4::surface_destroy_hook(ctx.r3.u32);
  __imp__sub_8277E408(ctx, base);
}

// Material: the submesh in r3.
REX_HOOK_RAW(sub_82783218) {
  if (!doa4::doa2u::Active()) return __imp__sub_82783218(ctx, base);
  doa4::SourceMaterialScope doa2u_material{ctx, base, ctx.r3.u32};
  __imp__sub_82783218(ctx, base);
}

// ---- the mid-body copies ----------------------------------------------------------------------------------------

// Effect 12 (in its loop).
REX_HOOK_RAW(sub_82337CB0) {
  if (!doa4::doa2u::Active()) return __imp__sub_82337CB0(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82337CB0(ctx, base);
}

// Source chain step, reset.
REX_HOOK_RAW(sub_82338668) {
  if (!doa4::doa2u::Active()) return __imp__sub_82338668(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82338668(ctx, base);
}

// Source chain step.
REX_HOOK_RAW(sub_82338C30) {
  if (!doa4::doa2u::Active()) return __imp__sub_82338C30(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82338C30(ctx, base);
}

// Grid terminals.
REX_HOOK_RAW(sub_8233B8B8) {
  if (!doa4::doa2u::Active()) return __imp__sub_8233B8B8(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_8233B8B8(ctx, base);
}

// Accessory draws, kind 8, stages 0-2.
REX_HOOK_RAW(sub_82342408) {
  if (!doa4::doa2u::Active()) return __imp__sub_82342408(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82342408(ctx, base);
}

// Surface draw, after sub_8277EA38.
REX_HOOK_RAW(sub_82350598) {
  if (!doa4::doa2u::Active()) return __imp__sub_82350598(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82350598(ctx, base);
}

// Submit (captures only).
REX_HOOK_RAW(sub_82783700) {
  if (!doa4::doa2u::Active()) return __imp__sub_82783700(ctx, base);
  doa4::doa2u_copy::CopyOf_sub_82783700(ctx, base);
}
