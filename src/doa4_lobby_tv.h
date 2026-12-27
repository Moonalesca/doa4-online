// DOA Online Avatar Lobby TV 60 fps single-frame capture (sub_823EAE20 + sub_824F4E90).
//
// Retail DOA4 drives the lobby TV render-to-texture through the transition object at
// 0x82E76218 (scene_StepTransitionTargets 0x824F4CE8, scene_StepTransition 0x824F4E90):
//   +0x00 state      (0 idle, 1 active, 2 create RTs, 3 release RTs)
//   +0x04 phase      (retail sets 3 -> alternates 3 <-> 4 at 30 fps; our sub_823EAE20 hook
//                     switches it to 1 for 60 fps single-frame capture)
//   +0x10 tex0       (front/back TV texture pointer 0)
//   +0x14 tex1       (front/back TV texture pointer 1)
//   +0x28 idle_skip  (optional extra idle frames between captures; 0 for 60 fps)
//   +0x2C countdown  (remaining idle frames in phase 0/2/5)
//
// Retail's unused `case 1` in sub_824F4E90 (0x824F4F40) has a bug: after stage_CallObjectVfunc18
// (sub_82566B80) it calls sub_824F0F00 (gfx_BeginFrameTilingAndClearDrawLists -> D3DDevice_BeginTiling)
// while the TV RT is bound, and then calls sub_824F0F00 a SECOND time at the end for the main
// lobby scene with no EndTiling in between. The first BeginTiling defers the TV draws + Resolve
// into tiling chunks; the second BeginTiling overwrites dev[0xD38..0xD41] (gfx_SaveTilingCommandState)
// and discards the entire TV pass (solid black TV while fight audio plays), leaking the TV RT
// refcount and orphaning tiling command chunks/fences (freezing Main XThread on DOA2U fights).
//
// Fix: when state == 1, phase == 1, and both TV textures exist, run retail case 3's TV pre-pass +
// scene_TransitionCommitFrame followed immediately by retail case 4's TV draw +
// scene_TransitionCaptureFrame in the same frame, calling sub_824F0F00 ONCE at the end for the
// main lobby scene. Purely local/visual; no online state touched.
//
// Alpha-152 on the TV. Her body is not in the fighters' draw lists: the frame renderer draws it at its end
// (sub_8245D718), onto the finished screen. In a match that is the fight; in the lobby it is the room, so both Alphas were
// drawn over the room at the size of the screen, and the TV showed the stage without them. So in the lobby:
//   - the TV pass draws her body itself, after its draw lists and before the picture is taken (draw_alpha), with the TV's
//     targets in place of the screen's (AlphaTvTargets);
//   - outside the TV pass no fighter counts as hers for her body's pass (sub_8245D598, KeepAlphaOffTheRoom), so the frame's
//     end draws no body over the room. Her gate cannot do that: it is the frame's "picture taken before the effects" flag,
//     and the room's own glow sets it too (sub_824598D0). The rest of the frame's end stays the game's.
// Her pass also wrote over the room itself: three of its textures and its 20 small noise pictures lie in the memory block the
// room's model is loaded into (kRoomBlockAddr; a fight has no room, so the game shares it). The room came out smeared, with
// long spikes, also after the match. In the TV pass these textures lie in memory of their own (kAlphaTvBytes), and what the
// first set-up of her pass writes into the block is taken back.

#pragma once

#include <cstdint>

namespace doa4::lobby_tv {

inline constexpr uint32_t kSpectatorModeAddr = 0x830318FBu;
inline constexpr uint32_t kTvObjAddr = 0x82E76218u;
inline constexpr uint32_t kStateOffset = 0x00u;
inline constexpr uint32_t kPhaseOffset = 0x04u;
inline constexpr uint32_t kTex0Offset = 0x10u;
inline constexpr uint32_t kTex1Offset = 0x14u;
inline constexpr uint32_t kCaptureIndexOffset = 0x18u;
inline constexpr uint32_t kWidthOffset = 0x1Cu;
inline constexpr uint32_t kHeightOffset = 0x20u;
inline constexpr uint32_t kIdleSkipOffset = 0x28u;
inline constexpr uint32_t kCountdownOffset = 0x2Cu;
inline constexpr uint32_t kColorTargetOffset = 0x30u;
inline constexpr uint32_t kDepthTargetOffset = 0x34u;

inline constexpr uint32_t kTvStateAddr = kTvObjAddr + kStateOffset;
inline constexpr uint32_t kTvPhaseAddr = kTvObjAddr + kPhaseOffset;
inline constexpr uint32_t kTvIdleSkipAddr = kTvObjAddr + kIdleSkipOffset;

// Return address retail case 1 passes to sub_82566920 (stage_StepObjectAndQueueRender),
// preserved so np_det_workers's stage-wait site logging sees the expected retail call site.
inline constexpr uint32_t kStageUpdateReturnAddr = 0x824F4F5Cu;

// ---- Alpha-152's body in the TV pass. Guest words, all big-endian 32-bit unless said otherwise. ----
inline constexpr uint32_t kRoomOnAddr = 0x831A6354u;        // the lobby room is drawn (game_UpdateFrame tests it)
inline constexpr uint32_t kRendererAddr = 0x83579C28u;      // the renderer
inline constexpr uint32_t kDeviceAddr = kRendererAddr + 60;
inline constexpr uint32_t kClearColorAddr = kRendererAddr + 1264, kClearDepthAddr = kRendererAddr + 1280,
                          kClearStencilAddr = kRendererAddr + 1284;
inline constexpr uint32_t kScreenTexturesAddr = kRendererAddr + 1296;  // two; the one her see-through body samples is
inline constexpr uint32_t kScreenTextureIndexAddr = kRendererAddr + 1304;  // the index's
inline constexpr uint32_t kDefaultTargetsAddr = kRendererAddr + 1308;  // -> the screen's targets
inline constexpr uint32_t kDefaultColorOffset = 256, kDefaultDepthOffset = 280;
inline constexpr uint32_t kAlphaGateAddr = kRendererAddr + 1312;
inline constexpr uint32_t kResolvedFlagAddr = 0x831A7ABCu;    // not 0: "the screen's targets" are the saved one, no depth
inline constexpr uint32_t kSceneDepthAddr = 0x831A61F0u;      // -> the texture of the scene's depth (hides her behind things)
inline constexpr uint32_t kTextureSizeOffset = 0x18;          // a texture's (height - 1) << 13 | (width - 1)
inline constexpr uint32_t kCompositeDepthAddr = 0x830C60B0u;  // -> the depth target her body is put into the scene with
inline constexpr uint32_t kFightersLessOneAddr = 0x830C5CE8u;  // fighters shown, less 1 (0: her body's picture is blurred)
inline constexpr uint32_t kBodyColorTargetAddr = 0x82E6EC2Cu, kBodyDepthTargetAddr = 0x82E6EC44u;  // her body's own picture
inline constexpr uint32_t kSurfaceBytesOffset = 0x28, kSurfaceInfoOffset = 0x34;  // of a target: its size; its place in EDRAM
inline constexpr uint32_t kEdramTileBytes = 0x1400;
inline constexpr uint32_t kTextureBaseOffset = 0x14;  // a texture's address (the low 12 bits are other fields)

inline constexpr uint32_t kRoomBlockAddr = 0x830364F4u;  // -> the room's block, 0xC10000 bytes
inline constexpr uint32_t kRoomBlockBytes = 0xC10000u;
inline constexpr uint32_t kSetUpAddr = 0x831A6174u;  // not 0: her pass's shaders and textures were made (sub_8245A2B0)
inline constexpr uint32_t kFilterTextures[3] = {0x830C6060u, 0x830C5C48u, 0x830C6038u};  // in the block, one after another
inline constexpr uint32_t kNoiseTextures = 0x830C5D18u, kNoiseCount = 20, kTextureHeaderBytes = 40;  // then these
inline constexpr uint32_t kFilterTextureBytes = 512 * 512 * 2, kNoiseBytes = 0x1000;
inline constexpr uint32_t kNoiseWord = 0x40000000u;  // the game fills every noise picture with this one word
inline constexpr uint32_t kSharedFirst = 0x3A0000u;  // where her textures begin in the block
inline constexpr uint32_t kSharedBytes = 3 * kFilterTextureBytes + kNoiseCount * kNoiseBytes;
// Her own memory for the TV: the three textures, then one noise picture for all 20.
inline constexpr uint32_t kAlphaTvBytes = 3 * kFilterTextureBytes + kNoiseBytes;

inline constexpr uint32_t BaseWord(uint32_t old_word, uint32_t address) noexcept {
  return (address & 0xFFFFF000u) | (old_word & 0xFFFu);
}
// Whether her textures lie in the block where kSharedFirst and kSharedBytes say (the sizes are the game's: checked, not
// assumed, before anything relies on them).
template <class Get>
bool AlphaTexturesAsExpected(const Get& get) {
  const auto base_of = [&get](uint32_t header) { return get(header + kTextureBaseOffset) & 0xFFFFF000u; };
  uint32_t at = (get(kRoomBlockAddr) + kSharedFirst) & 0xFFFFF000u;
  for (const uint32_t header : kFilterTextures) {
    if (base_of(header) != at) return false;
    at += kFilterTextureBytes;
  }
  for (uint32_t i = 0; i < kNoiseCount; ++i, at += kNoiseBytes) {
    if (base_of(kNoiseTextures + i * kTextureHeaderBytes) != at) return false;
  }
  return true;
}

// Whether her body is not to be asked for (sub_8245D628) nor drawn (sub_8245D598): in the lobby room, outside the TV pass.
inline constexpr bool KeepAlphaOffTheRoom(uint32_t room_on, bool in_tv_pass) noexcept { return room_on != 0 && !in_tv_pass; }

// A texture's size word with the size changed: the bits above both sizes stay.
inline constexpr uint32_t SizeWord(uint32_t old_word, uint32_t width, uint32_t height) noexcept {
  return (old_word & 0xFC000000u) | ((height - 1) & 0x1FFFu) << 13 | ((width - 1) & 0x1FFFu);
}

// A target's place in the console's picture memory, in tiles.
struct EdramSpan {
  uint32_t first = 0, tiles = 0;
};
template <class Get>
EdramSpan SpanOf(const Get& get, uint32_t surface) {
  return {get(surface + kSurfaceInfoOffset) & 0xFFFu, (get(surface + kSurfaceBytesOffset) + kEdramTileBytes - 1) / kEdramTileBytes};
}
inline constexpr bool Overlap(EdramSpan a, EdramSpan b) noexcept {
  return a.tiles != 0 && b.tiles != 0 && a.first < b.first + b.tiles && b.first < a.first + a.tiles;
}

// While her body is drawn in the TV pass: what her pass takes for the screen is the TV's.
//   the screen's targets           the TV's, and used (the "resolved" flag off)
//   the picture seen through her   the TV's own texture, into which the caller has put the picture so far
//   the scene's depth              its texture is as large as the screen and the TV's depth fills one corner of it: the size
//                                  is the TV's, so the same place on the picture is the same place in the texture
//   the depth she is put in with   the TV's (as wide as its colour; its content is in the scene's depth texture by now)
//   her textures in the room's     `own`, kAlphaTvBytes of physical memory
//   block
// Everything is put back by the destructor, the last word first.
template <class Get, class Put>
class AlphaTvTargets {
 public:
  AlphaTvTargets(const Get& get, const Put& put, uint32_t tv, uint32_t own) : get_(get), put_(put) {
    const uint32_t color = get(tv + kColorTargetOffset), depth = get(tv + kDepthTargetOffset);
    const uint32_t targets = get(kDefaultTargetsAddr), scene_depth = get(kSceneDepthAddr);
    Set(targets + kDefaultColorOffset, color);
    Set(targets + kDefaultDepthOffset, depth);
    Set(kResolvedFlagAddr, 0);
    Set(kScreenTexturesAddr + 4 * (get(kScreenTextureIndexAddr) & 1), CaptureTexture(get, tv));
    Set(scene_depth + kTextureSizeOffset,
        SizeWord(get(scene_depth + kTextureSizeOffset), get(tv + kWidthOffset), get(tv + kHeightOffset)));
    Set(kCompositeDepthAddr, depth);
    for (uint32_t i = 0; i < 3; ++i) SetBase(kFilterTextures[i], own + i * kFilterTextureBytes);
    for (uint32_t i = 0; i < kNoiseCount; ++i) SetBase(kNoiseTextures + i * kTextureHeaderBytes, own + 3 * kFilterTextureBytes);
  }
  ~AlphaTvTargets() {
    while (used_ != 0) --used_, put_(address_[used_], old_[used_]);
  }
  AlphaTvTargets(const AlphaTvTargets&) = delete;
  AlphaTvTargets& operator=(const AlphaTvTargets&) = delete;

  static uint32_t CaptureTexture(const Get& get, uint32_t tv) {  // the one this frame's picture goes into
    return get(tv + kTex0Offset + 4 * (get(tv + kCaptureIndexOffset) & 1));
  }

 private:
  void Set(uint32_t address, uint32_t value) {
    address_[used_] = address, old_[used_] = get_(address), ++used_;
    put_(address, value);
  }
  void SetBase(uint32_t header, uint32_t address) {
    Set(header + kTextureBaseOffset, BaseWord(get_(header + kTextureBaseOffset), address));
  }
  static constexpr uint32_t kWords = 6 + 3 + kNoiseCount;
  const Get& get_;
  const Put& put_;
  uint32_t address_[kWords] = {}, old_[kWords] = {}, used_ = 0;
};

// Whether every pointer AlphaTvTargets follows is there.
template <class Get>
bool AlphaTvReady(const Get& get, uint32_t tv) {
  return get(tv + kColorTargetOffset) != 0 && get(tv + kDepthTargetOffset) != 0 && get(tv + kWidthOffset) != 0 &&
         get(tv + kHeightOffset) != 0 && get(kDefaultTargetsAddr) != 0 && get(kSceneDepthAddr) != 0 &&
         get(kCompositeDepthAddr) != 0 && get(kBodyColorTargetAddr) != 0 && get(kBodyDepthTargetAddr) != 0;
}

inline constexpr bool ShouldEnableSingleFrameMode(uint8_t spectator_mode, uint32_t state,
                                                  uint32_t phase) noexcept {
  return spectator_mode == 2u && state == 2u && phase == 3u;
}

inline constexpr bool ShouldRunFixedSingleFramePass(uint32_t state, uint32_t phase, uint32_t tex0,
                                                    uint32_t tex1) noexcept {
  return state == 1u && phase == 1u && tex0 != 0u && tex1 != 0u;
}

// Runs the corrected single-frame TV pass (retail case 3 pre-pass + retail case 4 draw/resolve)
// and invokes BeginFrameTilingAndClearDrawLists exactly once, at the end, for the main lobby scene.
template <typename Callbacks>
void RunSingleFrameTvPass(Callbacks& cb, int32_t idle_skip) {
  // Pre-pass (retail case 3 TV half): bind TV RT, clear, run stage vfunc18, commit draw-list
  // and frame-arena watermarks and restore default RT/viewport.
  cb.setup_viewport();
  cb.clear_target();
  cb.stage_vfunc18();
  cb.commit_frame();

  // Main TV draw + resolve (retail case 4 TV half): re-bind TV RT/viewport (stage vfunc18 may
  // have switched RTs for shadow/reflection maps), clear, draw stage/fighters/fx directly into
  // the TV RT (no BeginTiling active), flush, and D3DDevice_Resolve into the TV texture.
  cb.setup_viewport();
  cb.clear_target();
  cb.stage_update();
  cb.draw_fighters();
  cb.run_effects();
  cb.flush_draw_lists();
  cb.draw_alpha();  // her body goes onto the picture the draw lists made
  cb.capture_frame();

  // Lobby banner + single BeginTiling for the main lobby scene (retail case 1/4 epilogue).
  cb.render_split_banner();
  cb.begin_frame_tiling();

  if (idle_skip > 0) {
    cb.schedule_idle_skip(idle_skip);
  }
}

}  // namespace doa4::lobby_tv
