// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <atomic>
#include <cstdint>
#include <exception>

// Maintained-source insertion points. Ordinary executables leave these null;
// the opt-in surface executable installs them before guest threads start.
struct PPCContext;
namespace doa4 {
using SurfaceBindHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t, bool);
using SurfaceDrawHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t);
using SurfaceDestroyHook = void (*)(uint32_t);
using SurfaceSubmitHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t);
using SourceChainHook = bool (*)(PPCContext&, uint8_t*, uint32_t, bool);
using SourceGridSelectHook = uint64_t (*)(uint8_t*, uint32_t);
using SourceGridCompleteHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t, uint64_t);
using SourceAccessoryDrawHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t, uint32_t);
using SourceMaterialHook = void (*)(PPCContext&,uint8_t*,uint32_t);
using SourceEffectHook = bool (*)(PPCContext&,uint8_t*,uint32_t,uint32_t);
inline SurfaceBindHook surface_bind_hook = nullptr;
inline SurfaceDrawHook surface_draw_hook = nullptr;
inline SurfaceDestroyHook surface_destroy_hook = nullptr;
inline SurfaceSubmitHook surface_submit_hook = nullptr;
inline SourceChainHook source_chain_hook = nullptr;
inline SourceGridSelectHook source_grid_select_hook = nullptr;
inline SourceGridCompleteHook source_grid_complete_hook = nullptr;
inline SourceAccessoryDrawHook source_accessory_draw_hook = nullptr;
inline SourceMaterialHook source_material_hook = nullptr;
inline SourceEffectHook source_effect_hook = nullptr;
// DOA4 Online's own (DOA2U phase 2 Task 9), not the patch's: the eye writer sub_8241D7F0's exit, with the player (r3)
// and the slot (r5) read at its entry. Set by doa2u::InstallPackages with the others.
using SourceEyesHook = void (*)(PPCContext&, uint8_t*, uint32_t, uint32_t);
inline SourceEyesHook source_eyes_hook = nullptr;
// DOA4 Online's own (DOA2U/DOA3 eye morph fix): model_InitFighterModelFromLoadedSlot (sub_823550C8) exit, with the
// fighter model slot (r3) read at its entry. Sanitizes legacy DOA2U/DOA3 APA[1] closed-eye mappings on req >= 100.
using SourceModelInitHook = void (*)(PPCContext&, uint8_t*, uint32_t);
inline SourceModelInitHook source_model_init_hook = nullptr;
// DOA4 Online's own (DOA2U/DOA3 Story Mode prop sidecar):
// - sub_823745A8 binds body MPV morph channels, routing face channels 2 (eyes/brows) and 3 (mouth) to
//   kSlotHolders[1][slot] whenever part 1 is non-null (assuming part 1 is a head). When part 1 holds a bound virtual
//   prop sidecar (ryu_nunchuck / jan_nunchuck), hide kSlotHolders[1][slot] across sub_823745A8 so body MPV channels
//   bind to part 0 (where the DOA2U/DOA3 face lives), then restore it on exit.
// - When switching between two outfits that share the same virtual prop sidecar (mode == 1: part 0 reloaded while
//   part 1 stayed cached), sub_82354F80 skips resetting face morph state (sub_82374548) and sub_82355340 passes r6 = 1
//   to sub_82374858 so it skips re-binding APA[1] (eyes) and APA[2] (mouth/lip-sync), leaving them pointing at the
//   previous costume's .cat offset. source_prop_part_active_hook lets both wrappers treat a cached virtual prop
//   sidecar as a body-owned face so face state resets and APA[1]/APA[2] always bind from part 0.
using SourcePropPartActiveHook = bool (*)(uint8_t*, uint32_t);
using SourcePropPartHideHook = uint32_t (*)(uint8_t*, uint32_t);
using SourcePropPartRestoreHook = void (*)(uint8_t*, uint32_t, uint32_t);
inline SourcePropPartActiveHook source_prop_part_active_hook = nullptr;
inline SourcePropPartHideHook source_prop_part_hide_hook = nullptr;
inline SourcePropPartRestoreHook source_prop_part_restore_hook = nullptr;
struct SourcePropPartHideScope {
  uint8_t* base;
  uint32_t slot;
  uint32_t saved;
  SourcePropPartHideScope(uint8_t* b, uint32_t s)
      : base(b), slot(s), saved(source_prop_part_hide_hook ? source_prop_part_hide_hook(b, s) : 0u) {}
  ~SourcePropPartHideScope() {
    if (saved && source_prop_part_restore_hook) source_prop_part_restore_hook(base, slot, saved);
  }
};
// DOA4 Online's own (DOA2U fix 4), not the patch's: the draw window. APPLY runs before the generated body of
// sub_82354DB0, RESTORE after the generated body of sub_824F4878 (once per frame, main thread; plan P4 shape B).
// Set by doa2u::InstallPackages with the others.
using SourceNeckHook = void (*)(PPCContext&, uint8_t*);
inline SourceNeckHook source_neck_apply_hook = nullptr;
inline SourceNeckHook source_neck_restore_hook = nullptr;
// Read-only post-sim-frame tap and local-only 3D light-slot tint hook for the Frame Data HUD
// (doa4_frame_data_runtime.cpp). Both run unconditionally (even when doa2u::Active() is false);
// nullptr when Frame Data / tint is Off.
using FrameDataPostStepHook = void (*)(uint8_t*);
inline std::atomic<FrameDataPostStepHook> frame_data_post_step_hook{nullptr};
using FrameDataLightTintHook = uint32_t (*)(uint8_t* base, uint32_t fighter_index, uint32_t pass_id,
                                            uint32_t orig_light_slot);
inline std::atomic<FrameDataLightTintHook> frame_data_light_tint_hook{nullptr};
// DOA4 Online's own (DOA2U fix 5, select-box portraits; ruling P9), not the patch's: the box draw sub_8252B020. BEFORE
// runs before its generated body (moves the cameras of the raised panels), AFTER after it (puts every saved word back and
// re-copies the last drawn panel's camera). Set by doa2u::InstallPackages with the others.
inline SourceNeckHook source_portrait_before_hook = nullptr;
inline SourceNeckHook source_portrait_after_hook = nullptr;
// Ruling P15 (review C-1): the put-back and the re-copy at the END of the box's panel loop: the entry of sub_82733A90 at
// the box's call right after the loop (return address kPortraitLoopEndReturn, recomp.19:49707-49709). Called as the
// first statement of the one hook on sub_82733A90 (src/doa4_alpha_select_hooks.cpp, Alpha-152's) when doa2u::Active();
// the runtime itself ignores any other lr. AFTER is then the fallback (put back without re-copy, `late_restore`).
inline constexpr uint32_t kPortraitLoopEndReturn = 0x8252B17C;
inline SourceNeckHook source_portrait_loop_end_hook = nullptr;
// AFTER when the box draw's wrapper exits normally. A throw out of the generated body may skip it (under /EHsc the
// compiler may treat the extern "C" body as not throwing, review M-1, N-2); the next BEFORE then puts the words back
// (`late_restore`).
struct SourcePortraitScope {
  PPCContext& context;
  uint8_t* base;
  ~SourcePortraitScope() {
    if (source_portrait_after_hook) source_portrait_after_hook(context, base);
  }
};
// DOA4 Online (DOA2U/DOA3 shadows & reflections):
// - sub_82474818 (SetReflectEnvironmentForCharCallback): imported submeshes carry shader type 2, which native
//   sub_82474818 rejects (binding NULL VS). Returning a stack proxy with shader type 1 binds reflection VS 0x821C9C60
//   (*(0x831A62B4)), whose 7 interpolators and 32-byte fetch match PS var 2 and all D2MAT1 pixel shaders.
// - sub_82354160 (gfx_RunMaterialCommandSet): redirects missing Section 2/3 reflection streams (all DOA2U and
//   pre-fix DOA3 .cats) and extruded OG Xbox stencil-prism Section 4 streams (pre-fix DOA3 buf[4]) to valid meshes.
using SourceReflectShaderHook = uint32_t (*)(PPCContext&, uint8_t*, uint32_t);
inline SourceReflectShaderHook source_reflect_shader_hook = nullptr;
struct SourcePassStreamState {
  uint32_t saved_r1 = 0;
  bool pushed_stack = false;
  uint32_t count = 0;
  uint32_t addrs[2] = {};
  uint32_t saved_ptrs[2] = {};
};
using SourcePassStreamBeginHook = SourcePassStreamState (*)(PPCContext&, uint8_t*, uint32_t, uint32_t);
using SourcePassStreamEndHook = void (*)(PPCContext&, uint8_t*, const SourcePassStreamState&);
inline SourcePassStreamBeginHook source_pass_stream_begin_hook = nullptr;
inline SourcePassStreamEndHook source_pass_stream_end_hook = nullptr;
struct SourcePassStreamScope {
  PPCContext& context;
  uint8_t* base;
  SourcePassStreamState state{};
  SourcePassStreamScope(PPCContext& c, uint8_t* b, uint32_t slot, uint32_t pass_set)
      : context(c),
        base(b),
        state(source_pass_stream_begin_hook ? source_pass_stream_begin_hook(c, b, slot, pass_set)
                                            : SourcePassStreamState{}) {}
  ~SourcePassStreamScope() {
    if (source_pass_stream_end_hook) source_pass_stream_end_hook(context, base, state);
  }
};
struct SourceMaterialScope {
  PPCContext& context;uint8_t* base;uint32_t submesh;
  int exception_depth=std::uncaught_exceptions();
  ~SourceMaterialScope(){if(source_material_hook && std::uncaught_exceptions()==exception_depth)source_material_hook(context,base,submesh);}
};
struct SourceAccessoryScope {
  PPCContext& context;uint8_t* base;uint32_t descriptor,kind,stage=0;
  int exception_depth=std::uncaught_exceptions();
  ~SourceAccessoryScope(){if(source_accessory_draw_hook && std::uncaught_exceptions()==exception_depth)source_accessory_draw_hook(context,base,descriptor,kind,stage);}
};
struct SourceGridScope {
  PPCContext& context; uint8_t* base;
  uint32_t descriptor, selector; uint64_t ticket;
  int exception_depth=std::uncaught_exceptions();
  bool completed=false;
  SourceGridScope(PPCContext& c,uint8_t* b,uint32_t d,uint32_t s)
      :context(c),base(b),descriptor(d),selector(s),
       ticket(source_grid_select_hook?source_grid_select_hook(b,d):0) {}
  ~SourceGridScope() {
    if(completed && ticket && source_grid_complete_hook && std::uncaught_exceptions()==exception_depth)
      source_grid_complete_hook(context,base,descriptor,selector,ticket);
  }
};
struct SurfaceBindingScope {
  PPCContext& context;
  uint8_t* base;
  uint32_t object, resource;
  SurfaceBindingScope(PPCContext& c,uint8_t* b,uint32_t o,uint32_t r)
      : context(c),base(b),object(o),resource(r) {
    if(surface_bind_hook) surface_bind_hook(context,base,object,resource,true);
  }
  ~SurfaceBindingScope() {
    if(surface_bind_hook) surface_bind_hook(context,base,object,resource,false);
  }
};
}  // namespace doa4
