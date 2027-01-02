#include "doa4_doa2u_stages.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <rex/kernel/heap.h>
#include <rex/logging/logger.h>
#include <rex/memory.h>
#include <rex/platform/file.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/ui/ui_system.h>

#include "generated/default/dead_or_alive_4_funcs.h"
#include "doa4_afs_overlay.h"
#include "doa4_afs_vfs.h"
#include "doa4_doa2u_stage_data.h"
#include "doa4_doa2u_stage_digest.h"
#include "doa4_doa2u_stage_files.h"
#include "doa4_doa2u_stage_gate.h"
#include "doa4_doa2u_stage_guards.h"
#include "doa4_doa2u_stage_pack.h"
#include "doa4_doa2u_stage_restore.h"
#include "doa4_doa2u_stage_select.h"
#include "doa4_doa2u_stage_snowman.h"
#include "doa4_doa2u_stage_spectator.h"
#include "doa4_doa2u_stage_tables.h"
#include "doa4_doa2u_vbuf_ring.h"
#include "doa4_sea_fish_motion.h"
#include "doa4_freecam_runtime.h"
#include "doa4_host_sfx.h"
#include "doa4_sdk.h"
#include "doa4_stage_tiers_hooks.h"
#include "doa4_unlocked_fps.h"
#include "doa4_utf8.h"
#include "doa4_vanilla.h"
#include "net/np_session.h"
#include "render/doa4_native_capture.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_driver.h"
#include "retail/rpo_addr.h"
#include "retail/rpo_costume_gate.h"
#include "retail/rpo_live.h"
#include "retail/rpo_match.h"
#include "retail/rpo_rollback_runtime.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_8255AB40);  // STAGE_NO_COLL
REX_EXTERN(__imp__sub_82550830);  // Floor::SetMesh
REX_EXTERN(__imp__sub_825504F8);  // Floor::SetGrid
REX_EXTERN(__imp__sub_82555860);  // SetWalls
REX_EXTERN(__imp__sub_827930E0);  // Guest heap malloc(size, flags)
REX_EXTERN(__imp__sub_82401268);  // load_QueueKind3AssetIfAbsent
REX_EXTERN(__imp__sub_82401300);  // load_EnsureKind3AssetLoaded
REX_EXTERN(__imp__sub_82401390);  // STG_Update
REX_EXTERN(__imp__sub_82401640);  // STG_Request
REX_EXTERN(__imp__sub_82403200);  // scene_FrameUpdate: once a frame, before the scene's own work
REX_EXTERN(__imp__sub_823EF9C0);  // fightmode_Replay_AfterSetup: takes a replay's stage and asks for it
REX_EXTERN(__imp__sub_823F74C8);  // fightmode_ResultBannerStep: the menu after a fight, with "save replay"
REX_EXTERN(__imp__sub_824019F8);  // STG_FindLoaded
REX_EXTERN(__imp__sub_82401A48);  // STG_Find
REX_EXTERN(__imp__sub_825381A0);  // netsel_FinishSelectScene: the stage page ends with a pick
REX_EXTERN(__imp__sub_82538178);  // netsel_StopFiberTask3: the stage page ends with a step back
REX_EXTERN(__imp__sub_82522F30);  // scene_ExitFightCleanup: the character page ends with a step back
REX_EXTERN(__imp__sub_82580060);  // AQU stage env/lighting init
REX_EXTERN(__imp__sub_82580350);  // AQU tiled Tatami floor draw loop (ObjGeo[1]/ObjGeo[2])
REX_EXTERN(__imp__sub_82580788);  // AQU skybox draw (ObjGeo[0] translated to cam.x, 0, cam.z)
REX_EXTERN(__imp__sub_825808B8);  // AQU fighter shadow pass (hooked for GL2 planar mirror reflection RT)
REX_EXTERN(__imp__sub_82474170);  // gfx_ClearPassTargets(pass)
REX_EXTERN(__imp__sub_824742B8);  // gfx_BeginMirrorViewPass(pass, mirrorPlane)
REX_EXTERN(__imp__sub_82470E68);  // gfx_EndMirrorViewPass(pass)
REX_EXTERN(__imp__sub_82474658);  // gfx_EndPassResolveToTexture(pass, texture)
REX_EXTERN(__imp__sub_8245EF90);  // gfx_LoadStageRenderParamsB()
REX_EXTERN(__imp__sub_8245EF00);  // gfx_LoadStageRenderParamsA()
REX_EXTERN(__imp__sub_8234F9A8);  // gfx_DrawFighterModelsForPassIndex(side, passIdx)
REX_EXTERN(__imp__sub_82783BA8);  // gfx_RunQueuedDrawNodes(queue, tagMask)
REX_EXTERN(__imp__sub_824511C0);  // gfx_BindScreenBlendPassConstants(bumpTex, reflTex, alpha, bumpU, bumpV)
REX_EXTERN(__imp__sub_8245E580);  // Stage fog setup (0x82C43E68 + stage_id * 0x28 -> sub_8245F048)
REX_EXTERN(__imp__sub_8254D5F0);  // gfx_QueueModelDrawNodeWithMatrix(model, list, matrix)
REX_EXTERN(__imp__sub_8254A8F8);  // gfx_DrawModelObject(model, list)
REX_EXTERN(__imp__sub_827819A0);  // gfx_FrameArenaAlloc(size)
REX_EXTERN(__imp__sub_827830B0);  // gfx_DrawMaterialObject(mat, drawNode)
REX_EXTERN(__imp__sub_827835F8);  // gfx_ApplyMaterialBlend(mat, alpha_0_255)
REX_EXTERN(__imp__sub_824F8FE8);  // stage_GetFloatParamForStage (cliff-drop threshold Y)
REX_EXTERN(__imp__sub_824F8F30);  // stage_LookupVariantRecord (stage transition transport delta)
REX_EXTERN(__imp__sub_824F9048);  // fighter_ApplyStageDisplacement (executes tier transport)
REX_EXTERN(__imp__sub_823E1B30);  // fight_PlaceFightersAtStageStart (resets tier on new round)
REX_EXTERN(__imp__sub_82553F30);  // StageEdgeWorld::GetMaterialAtXZ(world, x, z, tol)
REX_EXTERN(__imp__sub_82567D78);  // stage_QueryFootstepSurfaceSfx(float* pos_xyz, int mode)
REX_EXTERN(__imp__sub_825C9E08);  // stage_GetSurfaceKind10FromCodeByteB (+0x50 / +0xBC)
REX_EXTERN(__imp__sub_824FABF8);  // fighter_StartWallReactionMove(side, mode: 0=freefall, 1=slope roll-down tumble)
REX_EXTERN(__imp__sub_824FAE10);  // fighter_StartCliffFreefall(side) -> redirect to sub_824FAEF8 slope roll-down on GL1!
REX_EXTERN(__imp__sub_824F7EE8);  // fight_StepFighterStageEdgeReaction (exact wall-stun / wall-splat sim step!)
REX_EXTERN(__imp__sub_825005F8);  // fighter_TryStartPairedMoveFromTable(side) -> 0x21 slope throws
REX_EXTERN(__imp__sub_825568A0);  // stage_FindEdgeSegmentHit(edge, outPos, param3, param4)
REX_EXTERN(__imp__sub_8250BE38);  // fighter_FindDownedMoveTableRow(side, outFlag): 1=m2 grab, 2=m3 slope-ride, 3=m4 end, 4=m5 cliff-plunge
REX_EXTERN(__imp__sub_82427020);  // fighter_ClipLaunchAgainstWall(side)
REX_EXTERN(__imp__sub_82559C50);  // edge_QueryNearestEdgePointOptionalOut(edge, outAngle, outDist, x, z)
REX_EXTERN(__imp__sub_823EAF18);  // fight_ApplyRecordRingEntry (spectator packet unpacker)
REX_EXTERN(__imp__sub_823F94F8);  // replay_FillEntryHeader (KO replay header0 writer)
REX_EXTERN(__imp__sub_823F9610);  // replay_ApplyPlaybackHeaderFlags (KO replay header0 reader)
}

namespace doa4::doa2u_stages {

namespace fs = std::filesystem;

namespace {

constexpr uint32_t kNumStageIds        = 0x2Au;
constexpr uint32_t kNumGameFiles       = 1640u;
constexpr uint32_t kMaxStages          = 48u;
constexpr uint32_t kRetailStages       = 17u;

constexpr uint32_t kFileRowsTable      = 0x82C3B2E8u;  // {u8 archive, u8 0, be16 entry} * 1640
constexpr uint32_t kFileNamesTable     = 0x82C5BC10u;  // be32 char* * 1640
constexpr uint32_t kStageFilesTable    = 0x82C5D6A8u;  // {be16 tpr_file, be16 dat_file} * 0x2A
constexpr uint32_t kStageEnvTable      = 0x82C44660u;  // 232-byte fighter env/lighting struct per stage id
constexpr uint32_t kStageWorldEnvTable = 0x82C47498u;  // 232-byte stage world lighting struct per stage id
constexpr uint32_t kStageEnvStride     = 232u;
constexpr uint32_t kStageFogTable      = 0x82C43E68u;  // 40-byte (0x28) per-stage distance fog struct
constexpr uint32_t kStageFogStride     = 40u;

constexpr uint32_t kSelectedStageAddr  = 0x8310B710u;  // u32 BE: Stage Select selected stage ID (0xFF = Random)
constexpr uint32_t kStageListPtrAddr   = 0x8310B728u;
constexpr uint32_t kStageListCntAddr   = 0x8310B72Cu;
constexpr uint32_t kStageCursorAddr    = 0x8310B718u;
constexpr uint32_t kStageCursorObjAddr = 0x8310B730u;  // UiCursorRing g_netsel_StageListCursor
constexpr uint32_t kStageCueMaskAddr   = 0x8310B780u;  // g_netsel_StageListCursor.cueMask
constexpr uint32_t kPreviewSlotAddr    = 0x83103675u;
constexpr uint32_t kPreviewStageAddr   = 0x83103677u;
constexpr uint32_t kPreviewSlotWantedAddr = 0x83103679u;  // u8[2]
constexpr uint32_t kPreviewReadyAddr   = 0x8310367Bu;
constexpr uint32_t kStageSceneActiveAddr = 0x83033A84u;  // u8
constexpr uint32_t kStageSlotsAddr     = 0x830ADCDCu;  // 2 slots * 12 bytes
constexpr uint32_t kCurSlotAddr        = 0x82FCC967u;  // u8 active stage slot (0 or 1)
constexpr uint32_t kMatchChosenStageAddr = 0x82FCC96Eu;  // u8 chosen match stage
constexpr uint32_t kStageIdTableAddr   = 0x83035CC4u;  // u8[2] active stage id per slot
constexpr uint32_t kOnlineWordAddr     = 0x8310B784u;  // be32, not 0 in the game's online modes
constexpr uint32_t kSceneStateAddr     = 0x830318FBu;  // u8: 1 title and replays, 2 online menus, 3 menus, 4 fight
constexpr uint32_t kNextStageAddr      = 0x830AD0BDu;  // u8, u8: the stage and second stage of the fight to load
constexpr uint32_t kNextStageSecondAddr = 0x830AD0BEu;
constexpr uint32_t kReplayRuleAddr     = 0x82FCCC3Eu;  // u8: 5 = the menu after a fight has no "save replay"
constexpr uint32_t kReplayHeaderAddr   = 0x830AD080u;  // be32: the replay's header, its stage at +0x24F
constexpr uint32_t kRoomRosterCountAddr = 0x833FBFA2u;  // be32: frozen guest room roster count (0..16)
constexpr uint32_t kRoomRosterXuidsAddr = 0x833FBFA6u;  // stride 0xC: be64 member XUID
constexpr uint32_t kRoomMatchStageAddr = 0x833FC06Eu;  // u8: (hazards_off << 7) | (stage_id & 0x7F)
constexpr uint32_t kRngShuffleBagAddr  = 0x82E76374u;  // PTR_DAT_82e76374 shuffle bag passed to sub_825211D0
constexpr uint32_t kNetMatchBaseAddr   = 0x830C1CB0u;  // g_net_Match (match_id at +kNmMatchId)

constexpr uint32_t kCameraBaseAddr     = 0x8320D110u;
constexpr uint32_t kCameraStride       = 0x10F0u;
constexpr uint32_t kActiveViewIdxAddr  = 0x8321AF6Du;
constexpr uint32_t kCameraEyeOffset    = 0xA8u;
constexpr uint32_t kCameraTargetOffset = 0xB8u;
constexpr uint32_t kFightPhaseAddr           = 0x82FCC952u;  // u8: 0..5 fight phases, 6 online spectator
constexpr uint32_t kReceivedPhaseAddr        = 0x82FCC8E6u;  // u8: g_net_ReceivedPhase
constexpr uint32_t kCamRawFightPhaseAddr     = 0x82FCC7DFu;  // u8: g_cam_RawFightPhase (stays 6 inside cam_UpdateAllViews)
constexpr uint32_t kPauseHoldAddr            = 0x83033A7Bu;  // u8: g_fight_PauseHoldByte
constexpr uint32_t kLobbyWatchOnAddr         = 0x830335E8u;  // be32: g_match_LobbyWatchOn
constexpr uint32_t kLobbyRoomSceneOnAddr     = 0x831A6354u;  // be32: g_ui_LobbyRoomSceneOn
constexpr uint32_t kStageModeByteAddr        = 0x831A4F03u;  // u8: g_stage_ModeByte
constexpr uint32_t kMatchStateRecordAddr     = 0x830AD358u;  // 99-byte g_match_StateRecord
constexpr uint32_t kNetRecordReceivingAddr   = 0x830AD3BCu;  // u8: g_net_RecordReceiveState.receiving
constexpr uint32_t kNetRecordLastPhaseAddr   = 0x830AD3BEu;  // u8: g_net_RecordReceiveState.lastPhase
constexpr uint32_t kNetRecordAppliedCntAddr  = 0x830AD3CCu;  // be32: g_net_RecordReceiveState.appliedCount
constexpr uint32_t kSpectatorStreamAddr      = 0x833F9F00u;  // g_net_Stream (state, blockIndex, subFrame, ringIndex, ring[24*100], slotStates[4])
constexpr uint32_t kSpectatorRecordRingAddr  = 0x833F9F14u;  // 24 records * 100 bytes
constexpr uint32_t kReplayPlaybackEntryAddr  = 0x830AD820u;  // be32: g_replay_PlaybackEntryPtr
constexpr uint32_t kReplayRecordEntryAddr    = 0x830AD828u;  // be32: g_match_ReplayEntryPtr
constexpr uint32_t kReplayBlendEntryAddr     = 0x830AD5C4u;  // be32: g_replay_BlendEntryPtr
constexpr uint32_t kReplayFrameCountAddr     = 0x830AD83Cu;  // be32: g_replay_RecordedFrameCount
constexpr uint32_t kFadeMagic          = 0x46414445u;  // 'FADE'
constexpr uint32_t kMatTagByteMask     = 0xFF000000u;
constexpr uint32_t kMatTagByte         = 0xD2000000u;
constexpr uint32_t kMatGl1SnowmanTag   = 0xD2F80001u;  // GL1 intact destructible snowman obj[152]
constexpr uint32_t kMatGl2StumpBaseTag = 0xD2F80020u;  // GL2 broken crystal stumps obj[75..79] (+0..4)
constexpr uint32_t kMatGl1BlizSkyTag   = 0xD2F80030u;  // GL1 Blizzard sky dome & backdrop
constexpr uint32_t kMatGl1ClearSkyTag  = 0xD2F80031u;  // GL1 Clear alpine sky dome & backdrop
constexpr uint32_t kMatGl2IceFloorTag  = 0xD2F80040u;  // GL2 reflective ice floor obj[118,119,146]
constexpr uint32_t kMatGl2PlanarReflTag = 0xD2F80041u; // GL2 planar mirror reflection overlay (ScreenBlend)
constexpr uint32_t kMatFlatNormalTag   = 0xD2F80042u;  // Hidden anchor capturing flat tangent normal D3DBaseTexture*
constexpr uint32_t kMatSnowTag         = 0xD2F90001u;  // Dynamic 3D falling snow VBUF (1400 quads)
constexpr uint32_t kMatGlintTag        = 0xD2F90002u;  // Dynamic BC water sun glints VBUF (640 quads)
constexpr uint32_t kMatWaterATag       = 0xD2F90003u;  // Dynamic BC obj[279] ocean wave/caustic layer A
constexpr uint32_t kMatWaterBTag       = 0xD2F90004u;  // Dynamic BC obj[280] ocean counter-wave/reflection layer B
constexpr uint32_t kMatGullsTag        = 0xD2F90005u;  // Dynamic BC 20 3-pose morph seagulls (obj[165/176/184])
constexpr uint32_t kMatFoam0Tag        = 0xD2F90006u;  // Dynamic BC shoreline surf foam tex 7
constexpr uint32_t kMatFoam1Tag        = 0xD2F90007u;  // Dynamic BC shoreline surf foam tex 8
constexpr uint32_t kMatFoam2Tag        = 0xD2F90008u;  // Dynamic BC shoreline surf foam tex 9
constexpr uint32_t kMatCoconutsTag     = 0xD2F90009u;  // Dynamic BC 12 kickable & canopy-drop coconuts (obj[216])
constexpr uint32_t kMatPalmFrondATag   = 0xD2F9000Au;  // Dynamic BC wind-swaying hero palm fronds tex 29
constexpr uint32_t kMatPalmFrondBTag   = 0xD2F9000Bu;  // Dynamic BC wind-swaying hero palm fronds tex 30
constexpr uint32_t kMatSplashTag       = 0xD2F9000Cu;  // Dynamic BC water splash Pool A droplets (192 quads, tex 33)
constexpr uint32_t kMatCrabsTag        = 0xD2F9000Du;  // Dynamic BC 4 yellow rubber ducks body/head (obj[0] tex 126)
constexpr uint32_t kMatDuckEyesTag     = 0xD2F9000Eu;  // Dynamic BC 4 yellow rubber ducks eyes (obj[0] tex 127)
constexpr uint32_t kMatDuckBeakTag     = 0xD2F9000Fu;  // Dynamic BC 4 yellow rubber ducks orange beak (obj[0] tex 128)
constexpr uint32_t kMatBcSandFloorTag  = 0xD2F90030u;  // Dynamic BC 3D deformable beach sand floor (obj[266])
constexpr uint32_t kMatBcSandPrintsTag = 0xD2F90031u;  // Dynamic BC sand footprint & knockdown crater decals (96 quads)
constexpr uint32_t kMatBcSunGlareTag   = 0xD2F90032u;  // Dynamic BC view-dependent sun glare (tex 36, DOA2U 0x16A250)
constexpr uint32_t kMatBcSailsTag      = 0xD2F90033u;  // Dynamic BC wind-billowing catamaran sails (obj[265], 0x167EC0)
constexpr uint32_t kMatBcRipplesTag    = 0xD2F90034u;  // Dynamic BC water splash Pool B expanding rings (96 quads, tex 104)
constexpr uint32_t kMatBcLensFlareTag  = 0xD2F90035u;  // Dynamic BC 14-element tropical lens flare chain (tex 26)
constexpr uint32_t kMatGlSunFlareTag   = 0xD2F90036u;  // Dynamic GL1/GL2 Clear alpine sun glare & lens flare (12 quads, 0x6FED88/0x7007D8)
constexpr uint32_t kMatGl2IceMotesTag  = 0xD2F90037u;  // Dynamic GL2 300 plane-bouncing ice motes (0x1AAE80) + GL1 50-slot snowman powder
constexpr uint32_t kMatGl2CSparksTag   = 0xD2F90038u;  // Dynamic GL2 160-quad colored crystal shatter sparkles & bounce trails (0x7009A0)
constexpr uint32_t kMatSnowChunksTag   = 0xD2F90010u;  // Dynamic GL1 65 shattered snowman snow chunks (obj[87..151])
constexpr uint32_t kMatIceShardsTag    = 0xD2F90011u;  // Dynamic GL2 2x11 shattered ice crystal shards (obj[82..92])
constexpr uint32_t kMatWaterfallTag    = 0xD2F90012u;  // Dynamic GL2 scrolling waterfall/light-shafts (obj[177..183])
constexpr uint32_t kMatFootprintsTag   = 0xD2F90013u;  // Dynamic GL1 live snow footprints & craters (96 quads)
constexpr uint32_t kMatFighterReflTag  = 0xD2F90014u;  // Dynamic GL2 ice / BC water mirrored fighter reflections (8 quads)
constexpr uint32_t kMatSnowHatTag      = 0xD2F90015u;  // Dynamic GL1 shattered snowman winter hat (obj[86])
constexpr uint32_t kMatCloudReflTag    = 0xD2F90016u;  // Dynamic BC drifting ocean sky/cloud reflection ring (tex 15)
constexpr uint32_t kMatBreathTag       = 0xD2F90018u;  // Dynamic GL1+GL2 fighter cold-breath vapor puffs (64 quads)
constexpr uint32_t kMatGl1SnowFloorTag = 0xD2F90019u;  // Dynamic GL1 real-time 3D deformable deep-snow floor (obj[165])
constexpr uint32_t kMatGl1RabbitTag    = 0xD2F9001Au;  // Dynamic GL1 authentic DOA2U white-furred snow rabbit (pdg01)
constexpr uint32_t kMatSeaGodraysTag   = 0xD2F90024u;  // Dynamic SEA 8 scrolling volumetric god-rays (obj[4..11])
constexpr uint32_t kMatSeaSurfaceTag   = 0xD2F90025u;  // Dynamic SEA rippling overhead ocean surface (obj[12])
constexpr uint32_t kMatSeaCausticsTag  = 0xD2F90026u;  // Dynamic SEA shimmering seafloor caustics (obj[15])
constexpr uint32_t kMatSeaChainsTag    = 0xD2F90027u;  // Dynamic SEA 4 interactive hanging chains (obj[16] x 28)
constexpr uint32_t kMatSeaSharkATag    = 0xD2F90028u;  // Dynamic SEA big swimmer A (obj[34] x 1)
constexpr uint32_t kMatSeaSharkBTag    = 0xD2F90029u;  // Dynamic SEA big swimmer B (obj[36] x 2)
constexpr uint32_t kMatSeaWhaleTag     = 0xD2F9002Au;  // Dynamic SEA giant 11m whale shark (obj[47] x 1)
constexpr uint32_t kMatSeaJellyBellTag = 0xD2F9002Bu;  // Dynamic SEA 10 pulsing jellyfish inner core (obj[40] tex 46)
constexpr uint32_t kMatSeaKelpTag      = 0xD2F9002Cu;  // Dynamic SEA 5 swaying underwater kelp clusters (obj[88])
constexpr uint32_t kMatSeaSpecialTag   = 0xD2F9002Du;  // Dynamic SEA special swimmer (obj[50] x 1)
constexpr uint32_t kMatSeaBubblesTag   = 0xD2F9002Eu;  // Dynamic SEA rising underwater air bubbles (96 quads)
constexpr uint32_t kMatSeaJellyTentTag = 0xD2F9002Fu;  // Dynamic SEA 10 pulsing jellyfish outer bell (obj[40] tex 47)
constexpr uint32_t kMatSeaJellyArmsTag = 0xD2F90092u;  // Dynamic SEA 10 pulsing jellyfish trailing tentacles (obj[40] tex 48)
constexpr uint32_t kMatSeaSparksTag    = 0xD2F90039u;  // SEA, 48 quads that are not used
constexpr uint32_t kMatSeaShark2Tag    = 0xD2F9003Au;  // Dynamic SEA big swimmer C (obj[38] x 1)
constexpr uint32_t kMatSeaWaterDomeTag = 0xD2F9003Bu;  // Dynamic SEA overhead water dome (obj[3,13], 31-frame 0x77ED00!)
constexpr uint32_t kMatSeaCaust0Tag    = 0xD2F9003Cu;  // Dynamic SEA projected caustic overlay shark 0 (obj[113])
constexpr uint32_t kMatSeaCaust1Tag    = 0xD2F9003Du;  // Dynamic SEA projected caustic overlay shark 1 (obj[115])
constexpr uint32_t kMatSeaCaust2Tag    = 0xD2F9003Eu;  // Dynamic SEA projected caustic overlay shark 2 (obj[117])
constexpr uint32_t kMatSeaCaust3Tag    = 0xD2F9003Fu;  // Dynamic SEA projected caustic overlay whale shark (obj[119])
constexpr uint32_t kMatSeaCaustSeq1Base = 0xD2F90040u; // 32 hidden texture-anchor stubs (0x40..0x5F -> picture i of the first light sequence)
constexpr uint32_t kMatSeaCaustSeq2Base = 0xD2F90060u; // 31 hidden texture-anchor stubs (0x60..0x7E -> picture i of the second light sequence)
constexpr uint32_t kMatSeaFishSpBase    = 0xD2F90080u; // 18 DOA2U fish species VBUFs (0x80..0x91 -> species 0..17)
constexpr uint32_t kDynSentinelColor   = 0xD250CAFEu;  // Vertex 0 sentinel color to verify guest VBUF address
constexpr uint32_t kStageObjTableAddr  = 0x82C2A6F8u;  // GfxSceneObject*[stage_id * 2 + slot]
constexpr uint32_t kReturnOneFuncAddr  = 0x825A9B38u;  // stage_IsStageModeByteZero (returns 1 when variant==0)
constexpr uint32_t kFighterRecBaseAddr = 0x83033B44u;  // g_fight_FighterRecords[0].posX (stride 0x9C)
constexpr uint32_t kFighterRecStride   = 0x9Cu;

// Dual-tier & weather state (Frozen Peaks: mode 0 = GL1 Blizzard, 1 = GL1 Clear Alpine, 2 = GL2 Lower)
uint8_t  g_fp_select_mode = 0u;
uint8_t  g_selected_start_tier = 0u;
bool     g_gl1_clear_weather = false;
uint8_t  g_active_tier = 0u;
uint8_t  g_active_stage_kind = 0u;  // 1 = Frozen Peaks Dual, 2 = New Zack Island BC, 3 = Aquarium SEA
StageTables g_tables;  // filled by Install, before the game runs. While a kind above is active, its tables are there.
uint32_t g_active_dat_ptr = 0u;
bool     g_cliff_transition_in_progress = false;
bool     g_gl1_entering_slope_displacement = false;
bool     g_gl1_on_cliff_slope = false;
bool     g_gl1_pair_slope_throw = false;
uint32_t g_cliff_victim_side = 0u;
uint32_t g_gl1_cliff_tumble_frames = 0u;
uint32_t g_gl1_slope_frames = 0u;
float    g_gl1_slope_prev_vy = 0.0f;
uint8_t  g_gl1_slope_prev_edge_state = 0u;
// DOA2U-faithful White Storm slope-throw & GL2 landing camera tracking state
float    g_gl1_slope_cam_blend = 0.0f;
float    g_gl1_slope_cam_side = 1.0f;
bool     g_gl1_slope_cam_inited = false;
float    g_gl1_slope_cam_eye[3] = {0.0f, 2.0f, 12.0f};
float    g_gl1_slope_cam_tgt[3] = {0.0f, 0.0f, 8.0f};
float    g_gl1_slope_cam_fov = 0.72f;
uint32_t g_gl2_landing_cam_frames = 0u;
bool     g_gl2_landing_burst_done = false;
uint32_t g_gl1_slope_clod_cursor = 0u;

// Dynamic particle VBUF tracking (snowflakes, BC water sun glints, animated ocean/surf, soaring gulls, etc.)
uint32_t g_snow_mat_ptr = 0u;
uint32_t g_snow_vb_addr = 0u;
uint32_t g_snow_quad_count = 0u;
// Offscreen RT pass (GL2 planar mirror reflection)
uint32_t g_gl2_refl_rt_tex = 0u;
uint32_t g_flat_normal_tex = 0u;
bool g_gl2_refl_rt_valid = false;
thread_local bool g_in_gl2_mirror_pass = false;
uint32_t g_bc_splash_sfx_last_frame = 0u;
uint32_t g_glint_mat_ptr = 0u;
uint32_t g_glint_vb_addr = 0u;
uint32_t g_splash_mat_ptr = 0u;
uint32_t g_splash_vb_addr = 0u;
uint32_t g_bc_ripples_mat_ptr = 0u;
uint32_t g_bc_ripples_vb_addr = 0u;
uint32_t g_bc_sand_prints_mat_ptr = 0u;
uint32_t g_bc_sand_prints_vb_addr = 0u;
uint32_t g_bc_sun_glare_mat_ptr = 0u;
uint32_t g_bc_sun_glare_vb_addr = 0u;
uint32_t g_bc_lens_flare_mat_ptr = 0u;
uint32_t g_bc_lens_flare_vb_addr = 0u;
uint32_t g_gl_sun_flare_mat_ptr = 0u;
uint32_t g_gl_sun_flare_vb_addr = 0u;
uint32_t g_gl2_motes_mat_ptr = 0u;
uint32_t g_gl2_motes_vb_addr = 0u;
uint32_t g_gl2_csparks_mat_ptr = 0u;
uint32_t g_gl2_csparks_vb_addr = 0u;
uint32_t g_footprints_mat_ptr = 0u;
uint32_t g_footprints_vb_addr = 0u;
uint32_t g_fighter_refl_mat_ptr = 0u;
uint32_t g_fighter_refl_vb_addr = 0u;
uint32_t g_breath_mat_ptr = 0u;
uint32_t g_breath_vb_addr = 0u;
uint32_t g_particle_frame = 0u;
uint32_t g_round_active_frames = 0u;

struct DynWaterVert {
  float x, y, z;
  uint32_t col;
  float u, v;
};

struct DynWaterSlot {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t snap_vb_addr = 0u;
  std::vector<DynWaterVert> base_verts;  // pristine vertices 1 .. n_verts-1
};

// 0=obj[279] ocean A, 1=obj[280] ocean B, 2..4=shoreline surf foam tex 7/8/9, 5=BC ocean cloud reflection
std::array<DynWaterSlot, 6> g_bc_water{};

// GL2 scrolling waterfall / icicle light-shafts (obj[177..183])
DynWaterSlot g_gl2_waterfall{};

// Aquarium (stage_SEA) dynamic VBUFs: UV-scrolling god-rays/water/caustics/kelp, bubbles, sparks, swimmers & chains
// 0 = god-rays (obj[4..11]), 1 = ocean surface (obj[12]), 2 = seafloor caustics (obj[15]), 3 = swaying kelp (obj[88])
std::array<DynWaterSlot, 4> g_sea_env{};
uint32_t g_sea_bubbles_mat_ptr = 0u;
uint32_t g_sea_bubbles_vb_addr = 0u;
std::array<uint32_t, 32> g_sea_caustic1_tex{};
std::array<uint32_t, 31> g_sea_caustic2_tex{};

struct DynPropVert {
  float x, y, z;
};

struct SeaSwimmerVert {
  float x, y, z;
  uint32_t base_rgb;
  uint8_t  base_a;
};

struct SeaSwimmerSlot {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t unit_nv = 0u;
  uint32_t n_copies = 0u;
  uint32_t snap_vb_addr = 0u;
  std::vector<SeaSwimmerVert> tpl;
};
// 18 authentic DOA2U fish species VBUFs (557 fish across all 38 DOA2.xbe 0x780378 spline schools!)
std::array<SeaSwimmerSlot, kFishSpecies> g_sea_fish_species{};
std::array<float, kFishSchools> g_sea_school_alpha{};
std::array<doa4::sea_fish::School, kFishSchools> g_sea_schools{};  // start over at a stage load
// Non-school SEA swimmers & props:
// 0=chains(28), 1=shark0(1), 2=shark1(1), 3=shark2(1), 4=whale(1),
// 5=jellyBell(10), 6=jellyTent(10), 7=special(1),
// 8..11=projected dorsal caustic overlays for shark0/1/2 & whale(1 each), 12=jellyArms(10, tex 48 tentacles)
std::array<SeaSwimmerSlot, 13> g_sea_swimmers{};

struct SeaBigState {
  float u = 0.0f;
  float phase_angle = 0.0f;
  int8_t roll_dir = 0;
  float roll_prog = 0.0f;
  float alpha = 1.0f;
  uint32_t rng = 0x13572468u;
  bool inited = false;
};
std::array<SeaBigState, 4> g_sea_big_state{};

struct SeaSpecialState {
  bool inited = false;
  float pos[3] = {0.0f, 0.0f, 0.0f};  // set on the first frame, as tgt is
  float vel[3] = {0.0f, 0.0f, 0.0f};
  float tgt[3] = {0.0f, 0.0f, 0.0f};
  float yaw = 0.0f;
  float pitch = 0.0f;
  uint8_t state = 1u;
  float t_state = 0.0f;
  uint8_t morph_mode = 0u;
  float morph_w = 0.0f;
  uint32_t wp_idx = 3u;
  float alpha = 1.0f;
  uint32_t rng = 0x5EAB1234u;
};
SeaSpecialState g_sea_special{};

// Registered Sheet 8 thumbnail & retail-font title sprite IDs for DOA2U stages (populated once at startup).
std::vector<std::pair<uint8_t, uint32_t>> g_stage_thumb_sprites;
std::vector<std::pair<uint8_t, uint32_t>> g_stage_title_sprites;

uint32_t LookupStageThumbSprite(uint8_t virtual_id) {
  const uint8_t base_id = BaseDoa2uStageId(virtual_id);
  for (const auto& [vid, spr] : g_stage_thumb_sprites) {
    if (vid == base_id) return spr;
  }
  return 0u;
}

uint32_t LookupStageTitleSprite(uint8_t virtual_id) {
  const uint8_t key = IsDoa2uRandomStageId(virtual_id) ? kVirtualStageDoa2uRandom : BaseDoa2uStageId(virtual_id);
  for (const auto& [vid, spr] : g_stage_title_sprites) {
    if (vid == key) return spr;
  }
  return 0u;
}

std::array<float, 2> g_sea_wall_sfx_cd{0.0f, 0.0f};
std::array<bool, 2> g_sea_prev_wall_hit{false, false};

struct SeaChainState {
  float a0 = 0.0f, a1 = 0.0f;
  float v0 = 0.0f, v1 = 0.0f;
  float hit_cd = 0.0f;
};
std::array<SeaChainState, 4> g_sea_chains{};

// BC real-time wind-swaying hero palm fronds (0 = tex 29, 1 = tex 30)
struct DynPalmVert {
  float x, y, z;
  uint32_t col;
  uint8_t palm_idx;
  float bend_w;
};
struct DynPalmSlot {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t snap_vb_addr = 0u;
  std::vector<DynPalmVert> base_verts;
};
std::array<DynPalmSlot, 2> g_bc_palms{};

std::array<float, 6> g_bc_palm_shake{};
std::array<float, 6> g_bc_palm_shake_cd{};

// BC real-time wind-billowing catamaran sails (obj[265] at rec[138..139], DOA2U 0x167EC0 / 0x6EDD10)
struct BcSailVert {
  float x, y, z;
  uint8_t sail_idx;
  float flex;
};
struct BcSailSlot {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t snap_vb_addr = 0u;
  std::vector<BcSailVert> base_verts;
};
BcSailSlot g_bc_sails{};
float g_bc_sail_gust = 1.0f;
int32_t g_bc_sail_gust_timer = 0;

// BC 3-pose DOA2U morph-target seagulls (obj[165] UP, obj[176] LEVEL, obj[184] DOWN — 20 gulls, DOA2U 0x1678D0!)
struct DynGullVert {
  float x, y, z;
};
constexpr uint32_t kBcGullCount = 20u;
uint32_t g_bc_gull_verts = 122u;
uint32_t g_gulls_mat_ptr = 0u;
uint32_t g_gulls_vb_addr = 0u;
uint32_t g_gulls_snap_vb_addr = 0u;
std::vector<DynGullVert> g_gull_up;
std::vector<DynGullVert> g_gull_mid;
std::vector<DynGullVert> g_gull_down;
float g_bc_gull_sfx_cd = 4.5f;
float g_bc_wave_sfx_cd = 7.0f;

// BC 12 kickable rolling/bouncing + canopy-drop coconuts (obj[216], DOA2U 0x169310 / 0x16BC10)
constexpr uint32_t kBcCoconutCount = 12u;
struct BcCoconutBody {
  float x, y, z;
  float vx, vy, vz;
  float rx, ry, rz;
  float avx, avy, avz;
  float kick_cd;
  int8_t held_palm;  // 0..5 = hanging in hero palm canopy until shaken loose, -1 = free on beach
};
uint32_t g_coconuts_mat_ptr = 0u;
uint32_t g_coconuts_vb_addr = 0u;
uint32_t g_coconuts_unit_nv = 0u;
uint32_t g_coconuts_snap_vb_addr = 0u;
std::vector<DynPropVert> g_coconut_template;
std::array<BcCoconutBody, kBcCoconutCount> g_coconuts{};
bool g_coconuts_inited = false;

constexpr uint32_t kBcCrabCount = 4u;
struct BcDuckBody {
  float x, y, z;
  float vx, vy, vz;
  float yaw;
  float rx, rz;
  float avx, avy, avz;
  float kick_cd;
  float phase;
};
uint32_t g_crabs_mat_ptr = 0u;
uint32_t g_crabs_vb_addr = 0u;
uint32_t g_crabs_unit_nv = 0u;
uint32_t g_crabs_snap_vb_addr = 0u;
std::vector<DynPropVert> g_crab_template;
uint32_t g_duck_eyes_mat_ptr = 0u;
uint32_t g_duck_eyes_vb_addr = 0u;
uint32_t g_duck_eyes_unit_nv = 0u;
uint32_t g_duck_eyes_snap_vb_addr = 0u;
std::vector<DynPropVert> g_duck_eyes_template;
uint32_t g_duck_beak_mat_ptr = 0u;
uint32_t g_duck_beak_vb_addr = 0u;
uint32_t g_duck_beak_unit_nv = 0u;
uint32_t g_duck_beak_snap_vb_addr = 0u;
std::vector<DynPropVert> g_duck_beak_template;
std::array<BcDuckBody, kBcCrabCount> g_crabs{};
bool g_crabs_inited = false;

// Exact New Zack Island (BC) sandbar floor height caches:
// 1. High-resolution 0.25m heightmap built directly from rendered obj[266] sand vertices (sub-cm precision!)
// 2. Full-map D2UC collision grid fallback (covers shallow ocean beyond obj[266])
constexpr int kBcSandHmW = 177;  // x in [-18.0, 26.0] at 0.25m
constexpr int kBcSandHmH = 233;  // z in [-20.0, 38.0] at 0.25m
constexpr float kBcSandHmX0 = -18.0f;
constexpr float kBcSandHmZ0 = -20.0f;
constexpr float kBcSandHmCell = 0.25f;
constexpr float kBcWaterSurfaceY = 0.126f;
std::vector<float> g_bc_sand_hm_sum;
std::vector<uint16_t> g_bc_sand_hm_cnt;
std::vector<float> g_bc_sand_hm_y;
bool g_bc_sand_hm_ready = false;
uint32_t g_bc_d2uc_nx = 0u;
uint32_t g_bc_d2uc_nz = 0u;
float g_bc_d2uc_x0 = 0.0f;
float g_bc_d2uc_z0 = 0.0f;
float g_bc_d2uc_cell = 1.0f;
std::vector<float> g_bc_d2uc_y;

// BC dual water-splash pools (DOA2U 0x16A560/0x1680A0/0x168190):
// Pool A: 191 spray/droplet quads (tex 33); Pool B: 95 expanding concentric lagoon ripple rings (tex 104)!
constexpr uint32_t kBcSplashMax = 191u;
constexpr uint32_t kBcRippleMax = 95u;
struct WaterSplashParticle {
  bool active = false;
  bool is_ring = false;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = 0.0f, vz = 0.0f;
  float age = 0.0f, life = 0.6f;
  float size0 = 0.14f, size1 = 0.42f;
};
std::array<WaterSplashParticle, kBcSplashMax> g_splashes{};
uint32_t g_splash_cursor = 0u;
std::array<WaterSplashParticle, kBcRippleMax> g_bc_ripples{};
uint32_t g_bc_ripple_cursor = 0u;

// GL1 destructible snowman (obj[152] -> 18 snow chunks obj[87..104] + hat obj[86])
// & GL2 destructible 5 ice crystals (obj[122..126] -> stumps obj[75..79] + 2x11 shards obj[82..92])
struct DebrisPieceVert {
  uint32_t vb_idx;  // 1-based vertex index in guest VBUF
  float lx, ly, lz;
};
struct DebrisBody {
  bool active = false;
  uint8_t bounces = 0u;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = 0.0f, vz = 0.0f;
  float rx = 0.0f, ry = 0.0f, rz = 0.0f;
  float avx = 0.0f, avy = 0.0f, avz = 0.0f;
  float age = 0.0f, floor_y = 0.0f, scale = 1.0f;
};
struct DebrisPack {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t snap_vb_addr = 0u;
  bool dirty_park = false;
  std::vector<std::vector<DebrisPieceVert>> pieces;
  std::vector<DebrisBody> bodies;
};
DebrisPack g_gl1_snow_chunks{};
DebrisPack g_gl1_snow_hat{};
DebrisPack g_gl2_ice_shards{};
bool g_gl1_snowman_present = false;  // DOA2U 0x1A9720: rare 1-in-16 Easter egg on GL1
bool g_gl1_snowman_broken = false;
std::array<bool, 5> g_gl2_crystal_broken{false, false, false, false, false};
uint32_t g_gl2_shard_next_bank = 0u;
uint32_t g_gl2_shatter_burst_frames = 0u;
float    g_gl2_shatter_burst_x = 0.0f;
float    g_gl2_shatter_burst_z = 0.0f;

// Custom stage SFX IDs (decoded from DOA2U env_GL.wva, env_SEA.wva, & env_BC.wva)
enum class CustomSfxId : uint32_t {
  kCrystalShatter = 0u,   // env_GL SE 2 (slot 9)
  kShardBounce1   = 1u,   // env_GL SE 3 (slot 10)
  kShardBounce2   = 2u,   // env_GL SE 4 (slot 11 / clink)
  kSnowmanBreak   = 3u,   // env_GL SE 13 (slot 7)
  kSeaGlassHit    = 4u,   // env_SEA[0] (cue 0x1AB: circular glass tank impact)
  kSeaChainHit    = 5u,   // env_SEA[1] (cue 0x1AC: hanging chain rattle hit)
  kSeaArchHit     = 6u,   // env_SEA[2] (cue 0x1AD: tunnel arch metal hit)
  kBcSurfLoop     = 7u,   // env_BC[5] (cue 0x101 / 0x1E0: 6.86s looping tropical ocean surf!)
  kBcWaveSwell    = 8u,   // env_BC[0] (0x1DB: shoreline wave swell)
  kBcGull1        = 9u,   // env_BC[1] (cue 0x0FD / 0x1DC: seagull cry A)
  kBcGull2        = 10u,  // env_BC[3] (cue 0x0FF / 0x1DE: seagull cry B)
  kBcCocoKick     = 11u,  // env_BC[6] (cue 0x102 / 0x1E1: coconut kick hit!)
  kBcCocoBounce   = 12u,  // env_BC[7] (cue 0x103 / 0x1E2: coconut bounce/drop!)
  kBcPalmShake    = 13u,  // env_BC[8] (cue 0x104 / 0x1E3: palm frond shake!)
  kBcSplash       = 14u,  // env_BC[14] (cue 0x10A / 0x1EC: lagoon water splash burst!)
  kGlWindBlizzard = 15u,  // env_GL[1] (0x1A41C0: 5.01s stereo howling alpine blizzard wind loop!)
  kGlWindCave     = 16u,  // env_GL[0] (2.93s stereo calm alpine / ice cavern wind loop!)
  kGlSnowStep1    = 17u,  // env_GL[4] (crisp snow footstep crunch A)
  kGlSnowStep2    = 18u,  // env_GL[5] (soft snow footstep crunch B)
  kGlIceScrape    = 19u,  // env_GL[6] (GL2 ice slide / scrape)
  kGlSnowImpact   = 20u,  // env_GL[12] (heavy snow crunch / cliff-tumble impact!)
  kCount          = 21u,
};
void PlayCustomStageSfx(CustomSfxId id, float vol_scale = 1.0f);
// One log line per stage for what goes on all the time: a bit for each sound, and for each fighter's breath.
static_assert(static_cast<uint32_t>(CustomSfxId::kCount) <= 32u);
std::atomic<uint32_t> g_sfx_logged{0u}, g_breath_logged{0u};
bool FirstOnThisStage(std::atomic<uint32_t>& seen, uint32_t which) { return ((seen.fetch_or(1u << which) >> which) & 1u) == 0u; }
void SetAmbientLoopSfx(CustomSfxId id, float vol_scale);
void StopAmbientLoopSfx();
void SetStageSfxPaused(bool paused);
void LeaveStageSfx();

// GL2 300 plane-bouncing diamond-dust ice motes (exact DOA2U 0x1AAE80 / 0x1AD0F0 / 0x7009E0)
constexpr uint32_t kGl2MoteCount = 299u;
struct Gl2IceMote {
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = -0.35f, vz = -0.15f;
  float phase = 0.0f;
  uint8_t col_idx = 0u;
};
std::array<Gl2IceMote, kGl2MoteCount> g_gl2_motes{};
bool g_gl2_motes_inited = false;

// GL1 50-slot snowman shatter snow-powder burst (exact DOA2U 0x6FFA00)
constexpr uint32_t kGl1SnowPowderMax = 50u;
struct Gl1SnowPowder {
  bool active = false;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = 0.0f, vz = 0.0f;
  float size = 0.25f, age = 0.0f, max_age = 1.8f;
};
std::array<Gl1SnowPowder, kGl1SnowPowderMax> g_gl1_snow_powder{};

// GL2 159-slot colored crystal shatter sparkle burst & per-shard bounce trails (exact DOA2U 0x1AD0F0 / 0x1AE0A0 / 0x7009A0)
constexpr uint32_t kGl2CSparkMax = 159u;
struct Gl2CrystalSparkle {
  bool active = false;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = 0.0f, vz = 0.0f;
  float phase = 0.0f, size = 0.055f;
  uint8_t col_idx = 0u;
};
std::array<Gl2CrystalSparkle, kGl2CSparkMax> g_gl2_csparks{};
uint32_t g_gl2_cspark_cursor = 0u;
uint32_t g_gl_rng_state = 0x3A9E5B17u;
inline float GlRand01() {
  g_gl_rng_state = g_gl_rng_state * 1664525u + 1013904223u;
  return static_cast<float>((g_gl_rng_state >> 8) & 0x00FFFFFFu) / 16777216.0f;
}
void InitGl2IceMotes() {
  g_gl2_motes_inited = true;
  const GroundPoint middle = g_tables.frozen_peaks->skylight;
  for (uint32_t i = 0; i < kGl2MoteCount; ++i) {
    auto& m = g_gl2_motes[i];
    const float ang = GlRand01() * 6.2831853f;
    const float rad = std::sqrt(GlRand01()) * 8.2f;
    m.x = middle.x + std::cos(ang) * rad;
    m.y = 0.20f + GlRand01() * 9.5f;
    m.z = middle.z + std::sin(ang) * rad;
    m.vx = (GlRand01() - 0.5f) * 0.14f;
    m.vy = -(0.28f + GlRand01() * 0.32f);
    m.vz = -(0.08f + GlRand01() * 0.22f);
    m.phase = GlRand01() * 6.2831853f;
    m.col_idx = static_cast<uint8_t>(i & 7u);
  }
}
void SpawnGl1SnowmanPowder(float sx, float sy, float sz, float dir_x, float dir_z) {
  for (uint32_t i = 0; i < kGl1SnowPowderMax; ++i) {
    auto& p = g_gl1_snow_powder[i];
    const float ang = static_cast<float>(i) * (6.2831853f / static_cast<float>(kGl1SnowPowderMax)) + GlRand01() * 0.4f;
    const float spd = 1.2f + GlRand01() * 3.4f;
    p.active = true;
    p.x = sx + std::cos(ang) * (0.15f + GlRand01() * 0.35f);
    p.y = sy + (GlRand01() - 0.35f) * 0.95f;
    p.z = sz + std::sin(ang) * (0.15f + GlRand01() * 0.35f);
    p.vx = std::cos(ang) * spd + dir_x * (1.2f + GlRand01() * 1.4f);
    p.vy = 1.2f + GlRand01() * 3.2f;
    p.vz = std::sin(ang) * spd + dir_z * (1.2f + GlRand01() * 1.4f);
    p.size = 0.14f + GlRand01() * 0.24f;
    p.age = 0.0f;
    p.max_age = 1.15f + GlRand01() * 1.25f;
  }
}
void SpawnGl2CrystalSparkles(float ox, float oy, float oz, uint32_t count, float spread_spd) {
  for (uint32_t k = 0; k < count; ++k) {
    auto& sp = g_gl2_csparks[g_gl2_cspark_cursor];
    g_gl2_cspark_cursor = (g_gl2_cspark_cursor + 1u) % kGl2CSparkMax;
    const float ang = GlRand01() * 6.2831853f;
    const float spd = (0.25f + GlRand01() * 0.85f) * spread_spd;
    sp.active = true;
    sp.x = ox + std::cos(ang) * (0.08f + GlRand01() * 0.28f);
    sp.y = std::max(0.08f, oy + (GlRand01() - 0.4f) * 0.85f);
    sp.z = oz + std::sin(ang) * (0.08f + GlRand01() * 0.28f);
    sp.vx = std::cos(ang) * spd;
    sp.vy = (0.35f + GlRand01() * 0.90f) * spread_spd * 0.72f;
    sp.vz = std::sin(ang) * spd;
    sp.phase = GlRand01() * 0.65f;
    sp.size = 0.036f + GlRand01() * 0.052f;
    sp.col_idx = static_cast<uint8_t>(g_gl_rng_state & 7u);
  }
}

// Fighter cold-breath translucent white vapor puffs (DOA2U 0x1A81E0 / 0x1A7C80)
// Quads 1..40: fighter cold-breath vapor; Quads 41..63 on GL2: post-shatter shimmering icy-air mist plume!
constexpr uint32_t kBreathPuffMax = 40u;
struct BreathPuff {
  bool active = false;
  bool snow_spray = false;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float vx = 0.0f, vy = 0.0f, vz = 0.0f;
  float size = 0.04f, rot = 0.0f, vrot = 0.0f;
  float age = 0.0f, max_age = 0.90f;
};
std::array<BreathPuff, kBreathPuffMax> g_breath_puffs{};
uint32_t g_breath_cursor = 0u;
struct FighterBreathState {
  int32_t cooldown = 30;
  int32_t exhale_left = 0;
};
std::array<FighterBreathState, 2> g_fighter_breath{};

// GL1 authentic DOA2U White-Furred Snow Rabbit (pdg01.xpr + pdg01.cat, 512x512 atlas, 0xD2F9001A)
// Animated with DOA4 Waterfall (stage_BRI / sBRI_dat.bin) 17-bone skeletal keyframes & hop speed curves!
struct Gl1RabbitVert {
  float x, y, z;
  uint8_t bone;      // 0..14 exact pdg01 bone matching DOA4 sBRI bones 0..14
  uint8_t weight15;  // 0..15 child bone weight (0 = 100% parent bone, 15 = 100% child bone)
};
struct Gl1RabbitState {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t snap_vb_addr = 0u;
  std::vector<Gl1RabbitVert> tpl;
  bool inited = false;
  float x = -1.85f, y = 0.0f, z = 2.65f;
  float yaw = 1.05f;
  float target_x = 1.95f, target_z = 3.25f;
  uint8_t clip = kHopStart;
  float clip_frame = 0.0f;
  int32_t hops_remaining = 3;
  int32_t prev_step_idx = -1;
  uint32_t rng = 0x7A31C9B5u;
};
Gl1RabbitState g_gl1_rabbit{};

// Runtime breakable-prop wall-collision backup (GL1 snowman = last 6 outline edges;
// GL2 5 ice crystals/stalagmites = last 30 outline edges, 6 edges per crystal).
// Disables DOA4 StageEdgeWorld wall edges (edge[+11]=0 + vertices parked off-arena)
// immediately when a prop shatters, and restores them cleanly on round/sparring reset.
// The stage data each backup came from. The next stage loads at the same address, so nothing is written back unless
// that data is still there (writing blindly broke New Zack Island's floor after Frozen Peaks).
bool IsGuestRwMapped(uint32_t address, uint32_t size);
StageWalls g_walls;

void SetGl1CliffRimWallsEnabled(uint8_t* base, bool enabled) { g_walls.SetRim(base, enabled, IsGuestRwMapped); }

// Exact right-hand boundary X(z) of stage_GL1.xpr obj[165]'s visible snowy mountainside.
// Left of this line (below the rim's 0x21 edges) has a real 3D snow slope down to z~14.0m.
// Right of this line (below its 0x16 edges) is a sheer 21m vertical cliff chasm with NO slope!
float Gl1SlopeMaxX(float z) {
  if (!g_tables.frozen_peaks) return 0.0f;
  const auto& e = g_tables.frozen_peaks->slope_edge;
  if (z <= e[0].z) return e[0].x;
  if (z <= e[1].z) return e[0].x + (e[1].x - e[0].x) * ((z - e[0].z) / (e[1].z - e[0].z));
  if (z <= e[2].z) return e[1].x + (e[2].x - e[1].x) * ((z - e[1].z) / (e[2].z - e[1].z));
  return e[2].x - 1.50f * (z - e[2].z);
}

bool IsOnGl1SnowSlopeZone(float x, float z) {
  return x <= Gl1SlopeMaxX(z) - 0.12f;
}

// Desired DOA4 facingAngles[0] so slope-roll moves 0x441E..0x4421 roll STRAIGHT DOWNHILL
// along obj[165]'s snowy mountainside (angled slightly toward -X/+Z so even e[18] corner hits
// stay centered on the real snow face instead of drifting off the right chasm edge!).
uint32_t Gl1SlopeUphillFacingU16(float x) {
  const float dnx = std::clamp((-2.8f - x) * 0.16f, -0.58f, 0.18f);
  const float dnz = std::sqrt(std::max(0.01f, 1.0f - dnx * dnx));
  const float ang = std::atan2(dnx, dnz);  // 0 -> straight +Z downhill; negative -> -X/+Z along snow ridge
  const int32_t u = static_cast<int32_t>(std::lround(ang * 10430.378f)) + 0x4000;
  return static_cast<uint32_t>(u & 0xFFFF);
}

// Piecewise-linear GL1 cliff rim Z coordinate matching the actual 0x2626 outline edges.
float Gl1CliffRimZ(float x) {
  if (!g_tables.frozen_peaks) return 0.0f;
  const auto& pts = g_tables.frozen_peaks->cliff_rim;
  if (x <= pts.front().x) return pts.front().z;
  if (x >= pts.back().x) return pts.back().z;
  for (size_t i = 0; i + 1u < pts.size(); ++i) {
    if (x >= pts[i].x && x <= pts[i + 1u].x) {
      const float t = (x - pts[i].x) / std::max(1e-4f, pts[i + 1u].x - pts[i].x);
      return pts[i].z + t * (pts[i + 1u].z - pts[i].z);
    }
  }
  return pts[3].z;
}

// GL1 live snow footprints & knockdown craters (95 active quads: quad 0 = sentinel)
constexpr uint32_t kGl1FootprintMax = 95u;
struct SnowFootprint {
  bool active = false;
  float x = 0.0f, y = -500.0f, z = 0.0f;
  float dx = 0.0f, dz = 1.0f;
  float hw = 0.14f, hl = 0.24f;
  float age = 0.0f, max_age = 16.0f;
};
std::array<SnowFootprint, kGl1FootprintMax> g_footprints{};
uint32_t g_footprint_cursor = 0u;

// GL1 real-time 3D deformable deep-snow arena floor (obj[165], matches DOA2U FUN_00273CB0)
using Gl1SnowVert = guards::FloorVert;
struct Gl1SnowFloorChunk {
  uint32_t mat_ptr = 0u;
  uint32_t vb_addr = 0u;
  uint32_t n_verts = 0u;
  uint32_t stride = 20u;
  uint32_t snap_vb_addr = 0u;  // the buffer `verts` was taken from; kept while the chunk is not bound
  bool reset_pending = false;  // a round reset came while it was not bound: smooth it when it is drawn again
  std::vector<Gl1SnowVert> verts;
};
// Room for the chunks of both stage memory slots (7 snow chunks a slot), so a kept snapshot is not pushed out.
std::array<Gl1SnowFloorChunk, 16> g_gl1_snow_floor{};
uint32_t g_gl1_snow_floor_count = 0u;

// BC real-time 3D deformable beach sand floor (obj[266], matches DOA2U 0x1673A0 / FUN_00272FB0!)
std::array<Gl1SnowFloorChunk, 48> g_bc_sand_floor{};
uint32_t g_bc_sand_floor_count = 0u;
std::array<SnowFootprint, kGl1FootprintMax> g_bc_sand_prints{};
uint32_t g_bc_sand_print_cursor = 0u;

// Per-fighter motion tracker (for destructibles, footprints, splashes, coconuts)
struct FighterTrack {
  bool valid = false;
  float prev_x = 0.0f, prev_y = 0.0f, prev_z = 0.0f;
  float last_step_x = 0.0f, last_step_z = 0.0f;
  bool  left_foot = false;
  float splash_cd = 0.0f;
  uint16_t prev_life = 0xFFFFu;
  uint32_t hit_grace_frames = 0u;
};
std::array<FighterTrack, 2> g_fighter_track{};

struct FadeTri {
  float v0[3];
  float v1[3];
  float v2[3];
};

struct FadeGroup {
  float cx = 0.0f, cy = 0.0f, cz = 0.0f, r = 0.0f;
  std::vector<FadeTri> tris;
  float alpha = 1.0f;
};

std::vector<FadeGroup> g_fade_groups;
uint32_t g_fade_loaded_dat_ptr = 0u;
uint32_t g_fade_loaded_fade_off = 0u;
bool g_fade_active = false;
bool g_prev_fade_valid = false;
thread_local uint32_t g_mat_fade_alpha = 255u;
SpectatorSyncTracker g_spectator_sync{};

struct CustomStageSlot {
  std::string name;
  uint16_t tpr_file_id = 0;
  uint16_t dat_file_id = 0;
  uint8_t virtual_id = 0;
  std::string canonical_name;
};

std::vector<CustomStageSlot> g_slots;
std::vector<StageDigest> g_local_digests;
select::TwoRowState g_two_row_state;
uint8_t g_active_virtual_stage_id = 0u;
uint8_t g_last_preview_virtual_id = 0u;
uint64_t g_online_match_id_seen = 0u;
uint32_t g_online_round_counter = 0u;
// Set for good in Install, before the game runs. With no stage listed, every hook of this file does the game's own work
// and nothing else.
bool NoStages() { return g_slots.empty(); }
// All that is changed in the game's memory, with what stood there (doa4_doa2u_stage_restore.h).
StageSwap g_swap;
uint8_t& g_aqu_stage_id = g_swap.stage;  // Tatami (23 = 0x17; verified dynamically via FindStageIdByCode)
uint8_t g_saf_stage_id = 0x18u;  // Savannah (sunny daylight outdoor env; verified dynamically)

bool g_in_stage_select = false;
bool g_dynamic_prebind_pending = true;

std::atomic<bool> g_stage_process{false};  // SetStageProcess
SnowmanDice g_snowman_dice(true, 0u);      // SetStageProcess
bool g_ours_ran = false;          // one of our stages was shown since the last RestoreTatami
bool g_replay_line_due = true;    // one log line about the replay offer per fight

fs::path GetCustomStagesDir() { return rex::platform::GetExecutableFolder() / "custom_stages"; }

std::string ToLowerAscii(std::string s) {
  for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return s;
}

uint16_t LoadBe16(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint16_t>(base + addr);
}

uint32_t LoadBe32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint64_t LoadBe64(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

void StoreBe16(uint8_t* base, uint32_t addr, uint16_t v) {
  DOA4_RB_ANNOUNCE(base + addr, 2u);
  rex::memory::store_and_swap<uint16_t>(base + addr, v);
}

void StoreBe32(uint8_t* base, uint32_t addr, uint32_t v) {
  DOA4_RB_ANNOUNCE(base + addr, 4u);
  rex::memory::store_and_swap<uint32_t>(base + addr, v);
}

void ClearDynamicParticles();

void SyncFrozenPeaksStateForVirtualId(uint8_t virtual_id) {
  if (BaseDoa2uStageId(virtual_id) != kVirtualFrozenPeaksUpper) return;
  if (virtual_id == kVirtualFrozenPeaksLower) {
    g_fp_select_mode = 2u;
    g_selected_start_tier = 1u;
    g_gl1_clear_weather = false;
  } else if (virtual_id == kVirtualFrozenPeaksClear) {
    g_fp_select_mode = 1u;
    g_selected_start_tier = 0u;
    g_gl1_clear_weather = true;
  } else {
    g_fp_select_mode = 0u;
    g_selected_start_tier = 0u;
    g_gl1_clear_weather = false;
  }
}

void ResetFrozenPeaksSelectState() {
  g_fp_select_mode = 0u;
  g_selected_start_tier = 0u;
  g_gl1_clear_weather = false;
}

const CustomStageSlot* FindSlotForVirtualId(uint8_t virtual_id) {
  if (!IsDoa2uMatchStageId(virtual_id)) return nullptr;
  const uint8_t base_id = BaseDoa2uStageId(virtual_id);
  for (const auto& slot : g_slots) {
    if (BaseDoa2uStageId(slot.virtual_id) == base_id) return &slot;
  }
  return nullptr;
}

bool ActivateVirtualStageFiles(uint8_t* base, uint8_t virtual_id, bool for_preview) {
  if (!g_swap.valid || g_slots.empty()) return false;
  const CustomStageSlot* slot = FindSlotForVirtualId(virtual_id);
  if (!slot) return false;
  SyncFrozenPeaksStateForVirtualId(virtual_id);
  if (for_preview && BaseDoa2uStageId(virtual_id) == kVirtualFrozenPeaksUpper) {
    g_active_tier = g_selected_start_tier;
  }
  const bool files_changed = g_swap.SetFiles(base, slot->tpr_file_id, slot->dat_file_id);
  if (files_changed) {
    REXLOG_INFO("[doa4][DOA2U_STAGES] {} virtual {:#04x} -> {} (tpr={}, dat={})",
                for_preview ? "Preview" : "Selected", unsigned(virtual_id), slot->name,
                slot->tpr_file_id, slot->dat_file_id);
  }
  if (for_preview && virtual_id != g_last_preview_virtual_id) {
    if (base[kPreviewStageAddr] == g_aqu_stage_id && base[kPreviewReadyAddr] == 1u) {
      DOA4_RB_ANNOUNCE(base + kPreviewStageAddr, 1u);
      base[kPreviewStageAddr] = 0xFFu;
    }
    g_last_preview_virtual_id = virtual_id;
    StopAmbientLoopSfx();
    LeaveStageSfx();
    // Only reset particles immediately when staying on the same stage files (e.g. Frozen Peaks tier/weather toggle).
    // When switching to different stage files (e.g. New Zack Island -> Aquarium), keep the outgoing preview intact
    // until sub_8255AB40 swaps in the newly loaded stage cleanly.
    if (!files_changed) {
      ClearDynamicParticles();
    }
  }
  return true;
}

bool InOnlineRoom() { return doa4::rpo::gate::InRoom(); }

uint8_t EffectiveFightPhaseNow(const uint8_t* base) {
  return EffectiveFightPhase(base[kFightPhaseAddr], base[kReceivedPhaseAddr]);
}

bool IsOnlineSpectator(const uint8_t* base) {
  return IsOnlineSpectatorState(base[kFightPhaseAddr], base[kCamRawFightPhaseAddr],
                                base[kNetRecordReceivingAddr]);
}

bool IsStagePreviewNow(const uint8_t* base) {
  return IsStagePreviewActive(base[kFightPhaseAddr], base[kReceivedPhaseAddr],
                              base[kSceneStateAddr], g_in_stage_select);
}

uint8_t FightCameraViewIndex(const uint8_t* base) {
  const bool lobby_watch = LoadBe32(base, kLobbyWatchOnAddr) != 0u;
  return ResolveFightCameraViewIndex(base[kActiveViewIdxAddr], base[kSceneStateAddr], lobby_watch);
}

SpectatorSyncState CaptureSpectatorSyncState(const uint8_t* base) {
  SpectatorSyncState s{};
  s.stage_kind = g_active_stage_kind;
  s.active_tier = g_active_tier;
  s.selected_start_tier = g_selected_start_tier;
  s.gl1_clear_weather = g_gl1_clear_weather;
  s.on_cliff_slope = g_gl1_on_cliff_slope;
  s.pair_slope_throw = g_gl1_pair_slope_throw;
  s.cliff_victim_side = static_cast<uint8_t>(g_cliff_victim_side & 1u);
  s.slope_cam_side_pos = (g_gl1_slope_cam_side >= 0.0f);
  s.slope_mode_byte = (base[kStageModeByteAddr] != 0u);
  s.gl2_landing_cam_frames = static_cast<uint8_t>(std::min<uint32_t>(g_gl2_landing_cam_frames, 255u));
  s.snowman_present = g_gl1_snowman_present;
  s.snowman_broken = g_gl1_snowman_broken;
  s.crystal_broken = g_gl2_crystal_broken;
  s.round_gen = static_cast<uint8_t>(g_online_round_counter & 0xFFu);
  return s;
}

bool IsCustomStageActiveInAqu(const uint8_t* base) {
  if (NoStages()) return false;
  if (g_swap.valid) {
    const uint16_t cur_tpr = LoadBe16(base, kStageFilesTable + static_cast<uint32_t>(g_aqu_stage_id) * 4u);
    if (cur_tpr != g_swap.tpr) return true;
  }
  constexpr uint32_t kDatTable = 0x831A64E4u;
  const uint8_t slot = base[kCurSlotAddr];
  if (slot < 2u && base[kStageIdTableAddr + slot] == g_aqu_stage_id) {
    const uint32_t dat_ptr = LoadBe32(base, kDatTable + slot * 4u);
    if (dat_ptr != 0u && IsGuestRwMapped(dat_ptr, 8u) && LoadBe32(base, dat_ptr + 0x04u) == 0x44325543u) {
      return true;
    }
  }
  return false;
}

void StoreBeFloat(uint8_t* base, uint32_t addr, float v) {
  DOA4_RB_ANNOUNCE(base + addr, 4u);
  rex::memory::store_and_swap<float>(base + addr, v);
}

float LoadBeFloat(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<float>(base + addr);
}

bool IsGuestRwMapped(uint32_t address, uint32_t size) {
  auto* memory = doa4::sdk::GuestSpace();
  if (!memory || size == 0u || uint64_t(address) + size - 1u > 0xFFFFFFFFull) return false;
  auto* heap = memory->LookupHeap(address);
  if (!heap || heap != memory->LookupHeap(address + size - 1u)) return false;
  return heap->QueryRangeAccess(address, address + size - 1u) == rex::memory::PageAccess::kReadWrite;
}

float HalfToFloat(uint16_t h) {
  const uint32_t sign = (static_cast<uint32_t>(h) & 0x8000u) << 16;
  const uint32_t exp  = (h >> 10) & 0x1Fu;
  const uint32_t mant = h & 0x03FFu;
  uint32_t bits = 0u;
  if (exp == 0u) {
    if (mant != 0u) {
      uint32_t m = mant;
      int32_t e = -14;
      while ((m & 0x0400u) == 0u) { m <<= 1; --e; }
      m &= 0x03FFu;
      bits = sign | (static_cast<uint32_t>(e + 127) << 23) | (m << 13);
    } else {
      bits = sign;
    }
  } else if (exp == 31u) {
    bits = sign | 0x7F800000u | (mant << 13);
  } else {
    bits = sign | ((exp + 112u) << 23) | (mant << 13);
  }
  float out = 0.0f;
  std::memcpy(&out, &bits, sizeof(out));
  return out;
}

uint16_t FloatToHalf(float f) {
  f = std::clamp(f, -65504.0f, 65504.0f);
  uint32_t bits = 0u;
  std::memcpy(&bits, &f, sizeof(bits));
  const uint16_t sign = static_cast<uint16_t>((bits >> 16) & 0x8000u);
  const int32_t exp   = static_cast<int32_t>((bits >> 23) & 0xFFu) - 127;
  uint32_t mant       = bits & 0x007FFFFFu;
  if (exp < -24) return sign;
  if (exp < -14) {
    mant |= 0x00800000u;
    const uint32_t shift = static_cast<uint32_t>(-14 - exp + 13);
    return static_cast<uint16_t>(sign | (mant >> shift));
  }
  if (exp > 15) return static_cast<uint16_t>(sign | 0x7BFFu);
  const uint32_t h_exp = static_cast<uint32_t>(exp + 15);
  const uint32_t h_man = (mant + 0x00001000u) >> 13;
  if (h_man >= 0x0400u) {
    return static_cast<uint16_t>(sign | ((h_exp + 1u) << 10));
  }
  return static_cast<uint16_t>(sign | (h_exp << 10) | h_man);
}

VbufRing g_vbuf_ring;

// Finds where the stage code writes a dynamic buffer: the memory that came with the stage, never one of the ring's slots.
uint32_t ResolveDynamicVbufAddr(const uint8_t* base, uint32_t mat, uint32_t expected_n_verts,
                                uint32_t* out_n_verts = nullptr, uint32_t* out_stride = nullptr) {
  const uint32_t gd = LoadBe32(base, mat + 0x0Cu);
  if (gd == 0u || !IsGuestRwMapped(gd, 16u)) return 0u;
  const uint32_t s0 = LoadBe32(base, gd + 0x00u);
  if (s0 == 0u || !IsGuestRwMapped(s0, 16u)) return 0u;
  const uint32_t raw_stride = LoadBe32(base, s0 + 0x04u);
  const uint32_t stride = (raw_stride >= 16u && raw_stride <= 64u && (raw_stride & 3u) == 0u) ? raw_stride : 20u;
  const uint32_t vb = LoadBe32(base, s0 + 0x08u);
  if (vb == 0u || !IsGuestRwMapped(vb, 20u)) return 0u;
  const uint32_t raw_base = g_vbuf_ring.SourceFetch(vb, LoadBe32(base, vb + VbufRing::kFetchOff));
  if (raw_base == 0u) return 0u;
  const uint32_t phys = raw_base & 0x1FFFFFFCu;
  uint32_t n_verts = expected_n_verts;
  if (n_verts == 0u) {
    const uint32_t raw_sz = LoadBe32(base, vb + 0x10u) & ~3u;
    n_verts = raw_sz / stride;
  }
  if (n_verts < 2u || n_verts > 16384u) return 0u;
  const uint32_t byte_sz = n_verts * stride;
  const uint32_t bases[4] = {0xA0000000u, 0xC0000000u, 0xE0000000u, 0x00000000u};
  for (uint32_t b : bases) {
    const uint32_t cand = b | phys;
    if (IsGuestRwMapped(cand, byte_sz) && LoadBe32(base, cand + 0x0Cu) == kDynSentinelColor) {
      if (out_n_verts) *out_n_verts = n_verts;
      if (out_stride) *out_stride = stride;
      return cand;
    }
  }
  return 0u;
}

// Before a dynamic material is drawn: gives the draw its own copy of the buffer as it is now, so both halves of the
// screen and a GPU thread that runs a frame behind see one whole pose (doa4_doa2u_vbuf_ring.h).
void PublishDynamicVbuf(uint8_t* base, uint32_t mat) {
  if (doa4::rpo::rollback::ResimActive()) return;
  const uint32_t gd = LoadBe32(base, mat + 0x0Cu);
  const uint32_t s0 = (gd != 0u && IsGuestRwMapped(gd, 16u)) ? LoadBe32(base, gd) : 0u;
  const uint32_t vb = (s0 != 0u && IsGuestRwMapped(s0, 16u)) ? LoadBe32(base, s0 + 0x08u) : 0u;
  if (vb == 0u || !IsGuestRwMapped(vb, 0x14u) || g_vbuf_ring.Publish(base, vb)) return;
  uint32_t nv = 0u, stride = 0u;
  const uint32_t src = ResolveDynamicVbufAddr(base, mat, 0u, &nv, &stride);
  if (src == 0u) return;
  static bool s_tried = false;
  if (!s_tried) {
    s_tried = true;
    constexpr uint32_t kArenaBytes = 8u << 20;  // New Zack Island, the largest stage, needs about 7 MB
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t arena = space ? space->AllocPhysical(kArenaBytes, 0x10000u,
                                                        rex::kernel::kMemoryProtectRead | rex::kernel::kMemoryProtectWrite,
                                                        0u, 0x1FFFFFFFu, 0x10000u)
                                 : 0u;
    if (arena != 0u) {
      g_vbuf_ring.SetArena(arena, kArenaBytes);
      REXLOG_INFO("[doa4][DOA2U_STAGES] moving models: {} copies each, {} MB at {:#010x}", VbufRing::kSlots,
                  kArenaBytes >> 20, arena);
    } else {
      REXLOG_WARN("[doa4][DOA2U_STAGES] moving models: no memory for the copies; they may show a seam");
    }
  }
  static bool s_full_logged = false;
  if (!g_vbuf_ring.Add(base, vb, src, nv * stride) && g_vbuf_ring.HasArena() && !s_full_logged) {
    s_full_logged = true;
    REXLOG_WARN("[doa4][DOA2U_STAGES] moving models: no room for material {:#010x} ({} bytes, {} in use)",
                LoadBe32(base, mat + 0x04u), nv * stride, g_vbuf_ring.UsedBytes());
  }
}

void WriteParticleQuad(uint8_t* base, uint32_t vb_addr, uint32_t q,
                       float cx, float cy, float cz,
                       float rx, float ry, float rz,
                       float ux, float uy, float uz,
                       uint32_t argb) {
  if (doa4::rpo::rollback::ResimActive()) return;
  const uint32_t off = vb_addr + q * 4u * 20u;
  const float px[4] = {cx - rx - ux, cx - rx + ux, cx + rx - ux, cx + rx + ux};
  const float py[4] = {cy - ry - uy, cy - ry + uy, cy + ry - uy, cy + ry + uy};
  const float pz[4] = {cz - rz - uz, cz - rz + uz, cz + rz - uz, cz + rz + uz};
  const uint16_t hu[4] = {0x0000u, 0x0000u, 0x3C00u, 0x3C00u};  // IEEE float16 0.0 / 1.0
  const uint16_t hv[4] = {0x3C00u, 0x0000u, 0x3C00u, 0x0000u};
  for (uint32_t vi = 0; vi < 4u; ++vi) {
    const uint32_t vo = off + vi * 20u;
    StoreBeFloat(base, vo + 0u, px[vi]);
    StoreBeFloat(base, vo + 4u, py[vi]);
    StoreBeFloat(base, vo + 8u, pz[vi]);
    StoreBe32(base, vo + 12u, argb);
    StoreBe16(base, vo + 16u, hu[vi]);
    StoreBe16(base, vo + 18u, hv[vi]);
  }
}

void WriteFlatGroundQuad(uint8_t* base, uint32_t vb_addr, uint32_t q,
                         float cx, float cy, float cz,
                         float fx, float fz, float half_w, float half_l,
                         uint32_t argb) {
  const float rx =  fz * half_w;
  const float rz = -fx * half_w;
  const float ux =  fx * half_l;
  const float uz =  fz * half_l;
  WriteParticleQuad(base, vb_addr, q, cx, cy, cz, rx, 0.0f, rz, ux, 0.0f, uz, argb);
}

void RotateEulerXYZ(float lx, float ly, float lz, float rx, float ry, float rz,
                    float& ox, float& oy, float& oz) {
  const float cx = std::cos(rx), sx = std::sin(rx);
  const float cy = std::cos(ry), sy = std::sin(ry);
  const float cz = std::cos(rz), sz = std::sin(rz);
  // Rz
  const float x1 = lx * cz - ly * sz;
  const float y1 = lx * sz + ly * cz;
  const float z1 = lz;
  // Rx
  const float x2 = x1;
  const float y2 = y1 * cx - z1 * sx;
  const float z2 = y1 * sx + z1 * cx;
  // Ry
  ox =  x2 * cy + z2 * sy;
  oy =  y2;
  oz = -x2 * sy + z2 * cy;
}

void RebuildBcSandHeightmapFromAccum() {
  const size_t total = static_cast<size_t>(kBcSandHmW) * static_cast<size_t>(kBcSandHmH);
  if (g_bc_sand_hm_sum.size() != total || g_bc_sand_hm_cnt.size() != total) return;
  g_bc_sand_hm_y.assign(total, std::numeric_limits<float>::quiet_NaN());
  uint32_t filled = 0u;
  for (size_t i = 0; i < total; ++i) {
    if (g_bc_sand_hm_cnt[i] > 0u) {
      g_bc_sand_hm_y[i] = g_bc_sand_hm_sum[i] / static_cast<float>(g_bc_sand_hm_cnt[i]);
      ++filled;
    }
  }
  if (filled == 0u) {
    g_bc_sand_hm_ready = false;
    return;
  }
  // 3-pass 3x3 neighbor dilation fills tiny gaps between sparse underwater/outer vertices
  std::vector<float> tmp(total);
  for (int pass = 0; pass < 3; ++pass) {
    tmp = g_bc_sand_hm_y;
    for (int iz = 0; iz < kBcSandHmH; ++iz) {
      for (int ix = 0; ix < kBcSandHmW; ++ix) {
        const size_t idx = static_cast<size_t>(iz * kBcSandHmW + ix);
        if (!std::isnan(g_bc_sand_hm_y[idx])) continue;
        float s = 0.0f;
        int c = 0;
        for (int dz = -1; dz <= 1; ++dz) {
          const int nz = iz + dz;
          if (nz < 0 || nz >= kBcSandHmH) continue;
          for (int dx = -1; dx <= 1; ++dx) {
            const int nx = ix + dx;
            if (nx < 0 || nx >= kBcSandHmW) continue;
            const float v = g_bc_sand_hm_y[static_cast<size_t>(nz * kBcSandHmW + nx)];
            if (!std::isnan(v)) {
              s += v;
              ++c;
            }
          }
        }
        if (c > 0) tmp[idx] = s / static_cast<float>(c);
      }
    }
    g_bc_sand_hm_y.swap(tmp);
  }
  g_bc_sand_hm_ready = true;
}

float BcSandFloorY(float x, float z) {
  // 1. Prefer high-res 0.25m bilinear heightmap sampled directly from rendered obj[266] sandbar
  if (g_bc_sand_hm_ready && g_bc_sand_hm_y.size() == static_cast<size_t>(kBcSandHmW * kBcSandHmH)) {
    const float fx = (x - kBcSandHmX0) / kBcSandHmCell;
    const float fz = (z - kBcSandHmZ0) / kBcSandHmCell;
    const int ix = static_cast<int>(std::floor(fx));
    const int iz = static_cast<int>(std::floor(fz));
    if (ix >= 0 && ix < kBcSandHmW - 1 && iz >= 0 && iz < kBcSandHmH - 1) {
      const float tx = fx - static_cast<float>(ix);
      const float tz = fz - static_cast<float>(iz);
      const float y00 = g_bc_sand_hm_y[static_cast<size_t>(iz * kBcSandHmW + ix)];
      const float y10 = g_bc_sand_hm_y[static_cast<size_t>(iz * kBcSandHmW + ix + 1)];
      const float y01 = g_bc_sand_hm_y[static_cast<size_t>((iz + 1) * kBcSandHmW + ix)];
      const float y11 = g_bc_sand_hm_y[static_cast<size_t>((iz + 1) * kBcSandHmW + ix + 1)];
      if (!std::isnan(y00) && !std::isnan(y10) && !std::isnan(y01) && !std::isnan(y11)) {
        return (1.0f - tx) * (1.0f - tz) * y00 + tx * (1.0f - tz) * y10 +
               (1.0f - tx) * tz * y01 + tx * tz * y11;
      }
    }
  }
  // 2. Fallback to exact D2UC collision floor grid (covers full 116m x 116m map)
  if (g_bc_d2uc_nx > 0u && g_bc_d2uc_nz > 0u && g_bc_d2uc_cell > 1e-4f &&
      g_bc_d2uc_y.size() == static_cast<size_t>((g_bc_d2uc_nx + 1u) * (g_bc_d2uc_nz + 1u))) {
    const float fx = (x - g_bc_d2uc_x0) / g_bc_d2uc_cell;
    const float fz = (z - g_bc_d2uc_z0) / g_bc_d2uc_cell;
    const int ix = std::clamp(static_cast<int>(std::floor(fx)), 0, static_cast<int>(g_bc_d2uc_nx) - 1);
    const int iz = std::clamp(static_cast<int>(std::floor(fz)), 0, static_cast<int>(g_bc_d2uc_nz) - 1);
    const float tx = std::clamp(fx - static_cast<float>(ix), 0.0f, 1.0f);
    const float tz = std::clamp(fz - static_cast<float>(iz), 0.0f, 1.0f);
    const uint32_t stride = g_bc_d2uc_nz + 1u;
    const float y00 = g_bc_d2uc_y[static_cast<size_t>(ix) * stride + static_cast<size_t>(iz)];
    const float y10 = g_bc_d2uc_y[static_cast<size_t>(ix + 1) * stride + static_cast<size_t>(iz)];
    const float y01 = g_bc_d2uc_y[static_cast<size_t>(ix) * stride + static_cast<size_t>(iz + 1)];
    const float y11 = g_bc_d2uc_y[static_cast<size_t>(ix + 1) * stride + static_cast<size_t>(iz + 1)];
    return (1.0f - tx) * (1.0f - tz) * y00 + tx * (1.0f - tz) * y10 +
           (1.0f - tx) * tz * y01 + tx * tz * y11;
  }
  // 3. Last-resort smooth approximation before stage collision loads
  const float r = std::sqrt(x * x + (z - 1.5f) * (z - 1.5f));
  if (r < 6.0f) return 0.50f;
  if (r < 18.0f) return 0.50f - (r - 6.0f) * (0.40f / 12.0f);
  return 0.10f;
}

void InitBcCoconuts() {
  // One coconut on the sand, ready to kick, and 11 in the palms. Retail hangs all 12, two to a palm (0x169250); the one
  // on the sand is taken from the palm farthest from the fight. The palm beside the fight comes first and keeps two.
  g_coconuts_inited = false;
  if (!g_tables.zack_island) return;
  const auto& crowns = g_tables.zack_island->palm_crowns;
  static constexpr uint32_t kPalmOfCoconut[kBcCoconutCount - 1u] = { 5u, 0u, 1u, 2u, 3u, 4u, 5u, 0u, 1u, 2u, 3u };
  for (uint32_t i = 0; i < kBcCoconutCount; ++i) {
    auto& c = g_coconuts[i];
    if (i == 0u) {
      c.x = 3.6f;
      c.z = -2.4f;
      c.y = BcSandFloorY(c.x, c.z) + 0.068f;
      c.held_palm = -1;
      c.rx = 0.0f;
      c.ry = 0.90f * static_cast<float>(i);
      c.rz = 0.0f;
    } else {
      const uint32_t pi = kPalmOfCoconut[i - 1u];
      const float side = (i <= 6u) ? 1.0f : -1.0f;  // a palm's second one hangs across the trunk from its first
      c.x = crowns[pi][0] + side * ((pi & 1u) ? 0.35f : -0.35f);
      c.y = crowns[pi][1] - 0.55f;
      c.z = crowns[pi][2] + side * ((pi & 2u) ? 0.30f : -0.30f);
      c.held_palm = static_cast<int8_t>(pi);
      c.rx = 0.25f * static_cast<float>(i);
      c.ry = 0.90f * static_cast<float>(i);
      c.rz = 0.15f * static_cast<float>(i);
    }
    c.vx = c.vy = c.vz = 0.0f;
    c.avx = c.avy = c.avz = 0.0f;
    c.kick_cd = 0.0f;
  }
  g_bc_palm_shake.fill(0.0f);
  g_bc_palm_shake_cd.fill(0.0f);
  g_coconuts_inited = true;
}

void InitBcCrabs() {
  // 4 DOA2U Zack Island yellow rubber ducks (obj[0]): 2 resting on sand ready to kick, 2 bobbing near shallow tide!
  static constexpr float kDuckSpawns[kBcCrabCount][3] = {
    {  4.2f, -3.1f,  0.55f },
    { -4.5f, -2.4f, -0.85f },
    {  5.8f,  7.8f,  2.20f },
    { -6.2f,  8.4f, -2.10f },
  };
  for (uint32_t i = 0; i < kBcCrabCount; ++i) {
    auto& dk = g_crabs[i];
    dk.x = kDuckSpawns[i][0];
    dk.z = kDuckSpawns[i][1];
    const float sand_y = BcSandFloorY(dk.x, dk.z);
    const float sand_rest_y = sand_y + 0.042f;
    dk.y = (sand_y < kBcWaterSurfaceY + 0.045f) ? std::max(sand_rest_y, kBcWaterSurfaceY + 0.018f) : sand_rest_y;
    dk.vx = dk.vy = dk.vz = 0.0f;
    dk.yaw = kDuckSpawns[i][2];
    dk.rx = dk.rz = 0.0f;
    dk.avx = dk.avy = dk.avz = 0.0f;
    dk.kick_cd = 0.0f;
    dk.phase = static_cast<float>(i) * 1.65f;
  }
  g_crabs_inited = true;
}

void SpawnWaterSplash(float x, float y, float z, float intensity) {
  if (g_active_stage_kind != 2u) return;
  const float base_y = std::max(0.08f, std::min(y, 0.26f));
  const uint32_t n_drops = static_cast<uint32_t>(std::clamp(intensity * 10.0f, 6.0f, 18.0f));
  for (uint32_t k = 0; k < n_drops; ++k) {
    WaterSplashParticle& p = g_splashes[g_splash_cursor];
    g_splash_cursor = (g_splash_cursor + 1u) % kBcSplashMax;
    const float ang = (static_cast<float>(k) / static_cast<float>(n_drops)) * 6.283185f +
                      static_cast<float>(g_particle_frame & 31u) * 0.21f;
    const float spd = (0.75f + 0.95f * static_cast<float>((k * 7u + g_particle_frame) & 15u) / 15.0f) * intensity;
    p.active = true;
    p.is_ring = false;
    p.x = x + std::cos(ang) * 0.14f;
    p.y = base_y + 0.06f;
    p.z = z + std::sin(ang) * 0.14f;
    p.vx = std::cos(ang) * spd;
    p.vy = (1.65f + 1.45f * static_cast<float>((k * 5u + 3u) & 7u) / 7.0f) * std::clamp(intensity, 0.7f, 1.5f);
    p.vz = std::sin(ang) * spd;
    p.age = 0.0f;
    p.life = 0.42f + 0.26f * static_cast<float>(k & 3u) / 3.0f;
    p.size0 = 0.09f * std::clamp(intensity, 0.8f, 1.4f);
    p.size1 = 0.28f * std::clamp(intensity, 0.8f, 1.5f);
  }
  // Pool B: spawn 3 expanding concentric horizontal lagoon ripple rings (tex 104 from obj[335], DOA2U 0x168190!)
  for (uint32_t r = 0; r < 3u; ++r) {
    WaterSplashParticle& p = g_bc_ripples[g_bc_ripple_cursor];
    g_bc_ripple_cursor = (g_bc_ripple_cursor + 1u) % kBcRippleMax;
    p.active = true;
    p.is_ring = true;
    p.x = x;
    p.y = base_y + 0.032f + 0.006f * static_cast<float>(r);
    p.z = z;
    p.vx = p.vy = p.vz = 0.0f;
    p.age = 0.0f;
    p.life = 0.58f + 0.22f * static_cast<float>(r);
    p.size0 = 0.20f + 0.10f * static_cast<float>(r);
    p.size1 = (0.95f + 0.45f * static_cast<float>(r)) * std::clamp(intensity, 0.8f, 1.6f);
  }
  // Only play DOA2U's 1.44s lagoon plunge splash WAV on heavy knockdowns/landings (not tiny footsteps/sidesteps,
  // which already trigger DOA4's crisp short native water footstep SFX via sfx_class = 7u).
  if (intensity >= 1.30f &&
      (g_bc_splash_sfx_last_frame == 0u || g_particle_frame - g_bc_splash_sfx_last_frame >= 36u)) {
    g_bc_splash_sfx_last_frame = g_particle_frame ? g_particle_frame : 1u;
    PlayCustomStageSfx(CustomSfxId::kBcSplash, std::clamp(intensity * 0.42f, 0.25f, 0.65f));
  }
}

uint32_t PackHend3n(float nx, float ny, float nz) {
  const float len = std::sqrt(nx * nx + ny * ny + nz * nz);
  if (len > 1e-6f) { nx /= len; ny /= len; nz /= len; } else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }
  const uint32_t ix = static_cast<uint32_t>(std::clamp(static_cast<int32_t>(std::lround(nx * 1023.0f)), -1023, 1023)) & 0x7FFu;
  const uint32_t iy = static_cast<uint32_t>(std::clamp(static_cast<int32_t>(std::lround(ny * 1023.0f)), -1023, 1023)) & 0x7FFu;
  const uint32_t iz = static_cast<uint32_t>(std::clamp(static_cast<int32_t>(std::lround(nz * 511.0f)),  -511,  511))  & 0x3FFu;
  return ix | (iy << 11) | (iz << 22);
}

void UnpackHend3n(uint32_t p, float& nx, float& ny, float& nz) {
  int32_t ix = static_cast<int32_t>(p & 0x7FFu);
  if (ix & 0x400) ix -= 0x800;
  int32_t iy = static_cast<int32_t>((p >> 11) & 0x7FFu);
  if (iy & 0x400) iy -= 0x800;
  int32_t iz = static_cast<int32_t>((p >> 22) & 0x3FFu);
  if (iz & 0x200) iz -= 0x400;
  nx = static_cast<float>(ix) / 1023.0f;
  ny = static_cast<float>(iy) / 1023.0f;
  nz = static_cast<float>(iz) / 511.0f;
}

void ResetGl1SnowFloorMesh(uint8_t* base) {
  if (!base) return;
  for (uint32_t ci = 0; ci < g_gl1_snow_floor_count; ++ci) {
    auto& ch = g_gl1_snow_floor[ci];
    if (ch.vb_addr == 0u) {
      ch.reset_pending = !ch.verts.empty();
      continue;
    }
    if (ch.n_verts < 2u || !IsGuestRwMapped(ch.vb_addr, ch.n_verts * ch.stride)) continue;
    for (auto& v : ch.verts) {
      if (v.depth > 0.0f) guards::RestoreFloorVert(base, v);
    }
  }
}

void ResetBcSandFloorMesh(uint8_t* base) {
  if (!base) return;
  for (uint32_t ci = 0; ci < g_bc_sand_floor_count; ++ci) {
    auto& ch = g_bc_sand_floor[ci];
    if (ch.vb_addr == 0u) {
      ch.reset_pending = !ch.verts.empty();
      continue;
    }
    if (ch.n_verts < 2u || !IsGuestRwMapped(ch.vb_addr, ch.n_verts * ch.stride)) continue;
    for (auto& v : ch.verts) {
      if (v.depth > 0.0f) guards::RestoreFloorVert(base, v);
    }
  }
}

void StampBcSandPrint(float x, float y, float z, float dx, float dz, float hw, float hl) {
  SnowFootprint& fp = g_bc_sand_prints[g_bc_sand_print_cursor];
  g_bc_sand_print_cursor = (g_bc_sand_print_cursor + 1u) % kGl1FootprintMax;
  const float len = std::sqrt(dx * dx + dz * dz);
  fp.active = true;
  fp.x = x;
  fp.y = y + 0.022f;
  fp.z = z;
  if (len > 1e-4f) { fp.dx = dx / len; fp.dz = dz / len; } else { fp.dx = 0.0f; fp.dz = 1.0f; }
  fp.hw = hw;
  fp.hl = hl;
  fp.age = 0.0f;
  fp.max_age = 18.0f;
}

void StampSnowFootprint(float x, float y, float z, float dx, float dz, float hw, float hl) {
  SnowFootprint& fp = g_footprints[g_footprint_cursor];
  g_footprint_cursor = (g_footprint_cursor + 1u) % kGl1FootprintMax;
  const float len = std::sqrt(dx * dx + dz * dz);
  fp.active = true;
  fp.x = x;
  // Sits cleanly inside the carved 3D snow trench (+8.2cm above boot soles, below the ~14cm untouched snowdrift)
  fp.y = y + 0.082f;
  fp.z = z;
  if (len > 1e-4f) { fp.dx = dx / len; fp.dz = dz / len; } else { fp.dx = 0.0f; fp.dz = 1.0f; }
  fp.hw = hw;
  fp.hl = hl;
  fp.age = 0.0f;
  fp.max_age = 16.0f;
}

void ParkDebrisPack(uint8_t* base, DebrisPack& pack) {
  if (doa4::rpo::rollback::ResimActive()) return;
  if (pack.vb_addr == 0u || pack.n_verts < 2u) return;
  if (!IsGuestRwMapped(pack.vb_addr, pack.n_verts * 20u)) return;
  for (uint32_t vi = 1u; vi < pack.n_verts; ++vi) {
    StoreBeFloat(base, pack.vb_addr + vi * 20u + 4u, -500.0f);
  }
  pack.dirty_park = false;
}

void BindDebrisPack(uint8_t* base, uint32_t mat, DebrisPack& pack, uint32_t alpha_base, const char* label) {
  if (mat == pack.mat_ptr && pack.vb_addr != 0u) return;
  uint32_t nv = 0u;
  const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
  if (addr == 0u || nv < 2u) return;
  pack.mat_ptr = mat;
  pack.vb_addr = addr;
  pack.n_verts = nv;
  if (addr != pack.snap_vb_addr || pack.pieces.empty()) {
    pack.snap_vb_addr = addr;
    pack.pieces.clear();
    for (uint32_t vi = 1u; vi < nv; ++vi) {
      const uint32_t vo = addr + vi * 20u;
      const float lx = LoadBeFloat(base, vo + 0u);
      const float ly = LoadBeFloat(base, vo + 4u);
      const float lz = LoadBeFloat(base, vo + 8u);
      const uint32_t col = LoadBe32(base, vo + 12u);
      const uint32_t a = (col >> 24) & 0xFFu;
      const uint32_t pid = (a >= alpha_base) ? (a - alpha_base) : 0u;
      if (pid >= pack.pieces.size()) pack.pieces.resize(pid + 1u);
      pack.pieces[pid].push_back({vi, lx, ly, lz});
      // Restore full opaque alpha in guest VBUF & park offscreen
      StoreBe32(base, vo + 12u, 0xFF000000u | (col & 0x00FFFFFFu));
      StoreBeFloat(base, vo + 4u, -500.0f);
    }
    pack.bodies.assign(pack.pieces.size(), DebrisBody{});
    pack.dirty_park = false;
    REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic {} VBUF @ {:#010x} ({} pieces, {} verts)",
                label, addr, pack.pieces.size(), nv);
  }
}

void UpdateDebrisPack(uint8_t* base, DebrisPack& pack, float dt, float bounce_restitution, float max_age,
                      bool play_ice_bounce_sfx = false) {
  if (pack.vb_addr == 0u || pack.pieces.empty()) return;
  if (!IsGuestRwMapped(pack.vb_addr, pack.n_verts * 20u)) return;
  const bool resim = doa4::rpo::rollback::ResimActive();
  if (pack.dirty_park && !resim) {
    ParkDebrisPack(base, pack);
  }
  uint32_t bounce_sfx_this_frame = 0u;
  for (size_t pi = 0; pi < pack.pieces.size(); ++pi) {
    DebrisBody& b = pack.bodies[pi];
    if (!b.active) continue;
    b.age += dt;
    if (b.age >= max_age) {
      b.active = false;
      if (!resim) {
        for (const auto& dv : pack.pieces[pi]) {
          StoreBeFloat(base, pack.vb_addr + dv.vb_idx * 20u + 4u, -500.0f);
        }
      }
      continue;
    }
    b.vy -= 11.5f * dt;
    b.x += b.vx * dt;
    b.y += b.vy * dt;
    b.z += b.vz * dt;
    b.rx += b.avx * dt;
    b.ry += b.avy * dt;
    b.rz += b.avz * dt;
    if (b.y < b.floor_y + 0.08f) {
      b.y = b.floor_y + 0.08f;
      if (b.vy < -0.6f) {
        b.vy = -b.vy * bounce_restitution;
        b.vx *= 0.68f;
        b.vz *= 0.68f;
        b.avx *= 0.65f;
        b.avy *= 0.65f;
        b.avz *= 0.65f;
        if (play_ice_bounce_sfx && b.bounces < 2u) {
          SpawnGl2CrystalSparkles(b.x, b.y + 0.06f, b.z, 6u, 1.55f);
        }
        if (play_ice_bounce_sfx && b.bounces == 0u && bounce_sfx_this_frame < 2u && (pi % 3u) == 0u) {
          PlayCustomStageSfx((pi & 1u) ? CustomSfxId::kShardBounce1 : CustomSfxId::kShardBounce2,
                             (pi & 1u) ? 0.22f : 0.62f);
          ++bounce_sfx_this_frame;
        }
        if (b.bounces < 255u) ++b.bounces;
      } else {
        b.vy = 0.0f;
        b.vx *= 0.84f;
        b.vz *= 0.84f;
        b.avx *= 0.78f;
        b.avy *= 0.78f;
        b.avz *= 0.78f;
      }
    }
    if (!resim) {
      for (const auto& dv : pack.pieces[pi]) {
        float ox, oy, oz;
        RotateEulerXYZ(dv.lx * b.scale, dv.ly * b.scale, dv.lz * b.scale, b.rx, b.ry, b.rz, ox, oy, oz);
        const uint32_t vo = pack.vb_addr + dv.vb_idx * 20u;
        StoreBeFloat(base, vo + 0u, b.x + ox);
        StoreBeFloat(base, vo + 4u, b.y + oy);
        StoreBeFloat(base, vo + 8u, b.z + oz);
      }
    }
  }
}

void SetPropWallEnabled(uint8_t* base, PropWall& wb, bool enabled) { g_walls.Set(base, wb, enabled, IsGuestRwMapped); }

void RestoreAllPropWalls(uint8_t* base) { g_walls.AllOn(base, IsGuestRwMapped); }

void TriggerGl1SnowmanShatter(uint8_t* base, float hit_x, float hit_z, float hit_vx, float hit_vz, float floor_y) {
  if (!g_gl1_snowman_present || g_gl1_snowman_broken) return;
  g_gl1_snowman_broken = true;
  SetPropWallEnabled(base, g_walls.snowman, false);
  PlayCustomStageSfx(CustomSfxId::kSnowmanBreak, 0.38f);
  const float sx = 0.71f, sy = floor_y + 0.68f, sz = 4.33f;
  float dir_x = sx - hit_x, dir_z = sz - hit_z;
  const float dlen = std::sqrt(dir_x * dir_x + dir_z * dir_z);
  if (dlen > 1e-4f) { dir_x /= dlen; dir_z /= dlen; } else { dir_x = 0.0f; dir_z = 1.0f; }

  for (size_t i = 0; i < g_gl1_snow_chunks.bodies.size(); ++i) {
    DebrisBody& b = g_gl1_snow_chunks.bodies[i];
    const float ang = static_cast<float>(i) * (6.283185f / std::max<size_t>(1u, g_gl1_snow_chunks.bodies.size()));
    const float radial = 1.6f + 2.2f * static_cast<float>((i * 5u + 2u) % 7u) / 6.0f;
    b.active = true;
    b.bounces = 0u;
    b.scale = 1.0f;
    b.x = sx + std::cos(ang) * 0.25f;
    b.y = sy + (static_cast<float>(i % 5u) - 2.0f) * 0.18f;
    b.z = sz + std::sin(ang) * 0.25f;
    b.vx = std::cos(ang) * radial + dir_x * 2.4f + hit_vx * 0.35f;
    b.vy = 2.6f + 2.8f * static_cast<float>((i * 3u + 1u) % 5u) / 4.0f;
    b.vz = std::sin(ang) * radial + dir_z * 2.4f + hit_vz * 0.35f;
    b.rx = b.ry = b.rz = 0.0f;
    b.avx = 4.5f * std::cos(ang);
    b.avy = 5.2f * ((i & 1u) ? 1.0f : -1.0f);
    b.avz = 4.5f * std::sin(ang);
    b.age = 0.0f;
    b.floor_y = floor_y;
  }
  if (!g_gl1_snow_hat.bodies.empty()) {
    DebrisBody& h = g_gl1_snow_hat.bodies[0];
    h.active = true;
    h.x = sx;
    h.y = floor_y + 1.42f;
    h.z = sz;
    h.vx = dir_x * 2.2f + hit_vx * 0.30f;
    h.vy = 5.0f;
    h.vz = dir_z * 2.2f + hit_vz * 0.30f;
    h.rx = h.ry = h.rz = 0.0f;
    h.avx = 7.5f;
    h.avy = 4.2f;
    h.avz = -5.8f;
    h.age = 0.0f;
    h.floor_y = floor_y;
  }
  StampSnowFootprint(sx, floor_y, sz, dir_x, dir_z, 0.72f, 0.72f);
  SpawnGl1SnowmanPowder(sx, sy, sz, dir_x, dir_z);
  REXLOG_INFO("[doa4][DOA2U_STAGES] GL1 Snowman shattered into {} snow chunks + 50 powder burst + winter hat!",
              g_gl1_snow_chunks.bodies.size());
}

void TriggerGl2CrystalShatter(uint8_t* base, uint32_t ci, float cx, float cz, float hit_x, float hit_z, float hit_vx, float hit_vz) {
  if (ci >= 5u || g_gl2_crystal_broken[ci]) return;
  g_gl2_crystal_broken[ci] = true;
  SetPropWallEnabled(base, g_walls.crystals[ci], false);
  PlayCustomStageSfx(CustomSfxId::kCrystalShatter, 0.38f);
  // Match DOA2U 001AFCF0/001AF370/001AB090: 100-bit colored ice sparkle burst (0x7009A0) + ~3.65s icy mist!
  SpawnGl2CrystalSparkles(cx, 0.95f, cz, 100u, 3.60f);
  g_gl2_shatter_burst_frames = 220u;
  g_gl2_shatter_burst_x = cx;
  g_gl2_shatter_burst_z = cz;
  float dir_x = cx - hit_x, dir_z = cz - hit_z;
  const float dlen = std::sqrt(dir_x * dir_x + dir_z * dir_z);
  if (dlen > 1e-4f) { dir_x /= dlen; dir_z /= dlen; } else { dir_x = 0.0f; dir_z = 1.0f; }

  const size_t n_total = g_gl2_ice_shards.bodies.size();
  const size_t bank_sz = (n_total >= 22u) ? 11u : n_total;
  const size_t bank_start = (n_total >= 22u) ? ((g_gl2_shard_next_bank & 1u) * 11u) : 0u;
  ++g_gl2_shard_next_bank;
  for (size_t k = 0; k < bank_sz && (bank_start + k) < n_total; ++k) {
    DebrisBody& b = g_gl2_ice_shards.bodies[bank_start + k];
    const float ang = static_cast<float>(k) * (6.283185f / static_cast<float>(bank_sz)) + static_cast<float>(ci) * 0.7f;
    const float radial = 2.0f + 2.4f * static_cast<float>((k * 3u + 1u) % 5u) / 4.0f;
    b.active = true;
    b.bounces = 0u;
    b.scale = 1.0f;
    b.x = cx + std::cos(ang) * 0.28f;
    b.y = 0.45f + static_cast<float>(k % 4u) * 0.42f;
    b.z = cz + std::sin(ang) * 0.28f;
    b.vx = std::cos(ang) * radial + dir_x * 2.5f + hit_vx * 0.30f;
    b.vy = 2.4f + 3.0f * static_cast<float>((k * 5u + 2u) % 6u) / 5.0f;
    b.vz = std::sin(ang) * radial + dir_z * 2.5f + hit_vz * 0.30f;
    b.rx = b.ry = b.rz = 0.0f;
    b.avx = 6.0f * std::cos(ang);
    b.avy = 7.5f * ((k & 1u) ? 1.0f : -1.0f);
    b.avz = 6.0f * std::sin(ang);
    b.age = 0.0f;
    b.floor_y = 0.02f;
  }
  REXLOG_INFO("[doa4][DOA2U_STAGES] GL2 Ice Crystal #{} shattered at ({:.2f}, {:.2f}) — collision cleared!", ci, cx, cz);
}

void CheckGl2CrystalWallStun(uint8_t* base) {
  if (g_active_stage_kind != 1u || g_active_tier != 1u || g_round_active_frames <= 20u) return;
  const auto& crystals = g_tables.frozen_peaks->crystals;
  static constexpr float kRadius[5] = {0.72f, 0.72f, 0.78f, 0.92f, 0.80f};  // ours, between a crystal's half widths
  for (uint32_t p = 0; p < 2u; ++p) {
    const uint32_t rec0 = (kFighterRecBaseAddr - 4u) + p * kFighterRecStride;  // 0x83033B40 + p*0x9C
    const uint32_t frec = kFighterRecBaseAddr + p * kFighterRecStride;
    const uint32_t sblk = 0x83101900u + p * 0x250u;
    const uint8_t  cmode  = base[rec0 + 0x44u];
    const uint8_t  wstun  = base[sblk + 0x92u];
    const uint8_t  wpmk   = base[sblk + 0xA7u];  // FighterSideBlock +143: wallPairMoveKind (1/2 during wall throws)
    const uint8_t  wcf    = base[sblk + 0xACu];  // FighterSideBlock +148: wallContactFound
    const uint8_t  wca    = base[sblk + 0xADu];  // FighterSideBlock +149: wallContactActive
    const uint32_t wseg   = LoadBe32(base, sblk + 0xD8u);
    const uint8_t  wreact = base[sblk + 0xE4u];
    const uint8_t  wstart = base[sblk + 0xF0u];
    const uint8_t  throw_wall_cue = base[rec0 + 0x69u];  // FighterRecord +105: throwWallCue (set on wall-throw slam)
    const float fx = LoadBeFloat(base, frec + 0u);
    const float fy = LoadBeFloat(base, frec + 4u);
    const float fz = LoadBeFloat(base, frec + 8u);
    // Ignore fighters still high in the air during the GL1 -> GL2 cliff plunge, while allowing high wall throws (e.g. Tengu)
    if (!std::isfinite(fy) || fy > 3.8f || (g_gl2_landing_cam_frames > 0u && fy > 2.2f)) continue;
    // Strictly require an ACTUAL opponent-inflicted wall-splat / hit / wall-throw into a crystal:
    // - cmode == 1u (DOA4 primary wall-splat) or wstun != 0u (wall-stun) always counts,
    // - wall-throw impact (824FCB10.c:68-81: wallPairMoveKind != 0 with wallContactActive == 1 or throwWallCue == 1)
    //   always counts (covers wallPairMoveKind == 1 throws like Tengu's that don't set wstun/wreact!),
    // - active wall contact (wca + wreact/wstart) counts ONLY while in hitstun/launch/knockdown (fstate 0x0A/0x0B),
    //   never during walking or ukemi/tech-rolls (cmode == 4 / fstate != 0x0A,0x0B)!
    const uint8_t fstate = base[rec0 + 0x37u];
    const bool wall_throw_impact = (wpmk != 0u) && ((wca != 0u) || (wcf != 0u && throw_wall_cue != 0u));
    const bool in_hit_or_slam = (fstate == 0x0Au || fstate == 0x0Bu || wstun != 0u || cmode == 1u);
    const bool wall_contact = (cmode == 1u || wstun != 0u || (wca != 0u && (wreact != 0u || wstart != 0u)));
    const bool wall_slam_now = wall_throw_impact || (in_hit_or_slam && wall_contact);
    if (!wall_slam_now) continue;

    const float wcp_x = LoadBeFloat(base, sblk + 0xB0u);
    const float wcp_z = LoadBeFloat(base, sblk + 0xB8u);
    const bool wcp_ok = std::isfinite(wcp_x) && std::isfinite(wcp_z) && std::fabs(wcp_x) < 60.0f && std::fabs(wcp_z) < 60.0f;

    for (uint32_t ci = 0; ci < 5u; ++ci) {
      if (g_gl2_crystal_broken[ci]) continue;
      bool hit_this_crystal = false;
      const auto& wb = g_walls.crystals[ci];
      if (wseg != 0u && g_walls.p4 != 0u && wb.edge_count > 0u) {
        const uint32_t elo = g_walls.p4 + wb.edge_start * 12u;
        const uint32_t ehi = elo + wb.edge_count * 12u;
        if (wseg >= elo && wseg < ehi) {
          hit_this_crystal = true;
        }
      }
      if (!hit_this_crystal && wcp_ok) {
        const float dx = wcp_x - crystals[ci].x;
        const float dz = wcp_z - crystals[ci].z;
        if (dx * dx + dz * dz <= (kRadius[ci] + 0.22f) * (kRadius[ci] + 0.22f)) {
          hit_this_crystal = true;
        }
      }
      if (!hit_this_crystal && (wstun != 0u || wreact != 0u || wall_throw_impact) &&
          std::isfinite(fx) && std::isfinite(fz)) {
        const float dx = fx - crystals[ci].x;
        const float dz = fz - crystals[ci].z;
        if (dx * dx + dz * dz <= (kRadius[ci] + 0.55f) * (kRadius[ci] + 0.55f)) {
          hit_this_crystal = true;
        }
      }
      if (hit_this_crystal) {
        const float hvx = (g_fighter_track[p].valid) ? ((fx - g_fighter_track[p].prev_x) * 60.0f) : 0.0f;
        const float hvz = (g_fighter_track[p].valid) ? ((fz - g_fighter_track[p].prev_z) * 60.0f) : 0.0f;
        TriggerGl2CrystalShatter(base, ci, crystals[ci].x, crystals[ci].z, fx, fz, hvx, hvz);
        break;
      }
    }
  }
}

void ResetRoundStageState(uint8_t* base, bool for_spectator = false) {
  g_round_active_frames = 0u;
  // As DOA2U does it (0x1A9720): the GL1 snowman stands there in 1 of 16 rounds, never in Story and Sparring. Its mesh and
  // its 6 collision edges go together.
  constexpr uint32_t kGameModeAddr = 0x83035CC0u;
  if (!for_spectator) {
    if (InOnlineRoom()) {
      const uint64_t match_id = LoadBe64(base, kNetMatchBaseAddr + rpo::match::kNmMatchId);
      if (match_id != g_online_match_id_seen) {
        g_online_match_id_seen = match_id;
        g_online_round_counter = 0u;
      } else {
        ++g_online_round_counter;
      }
      g_gl1_snowman_present = SnowmanOnlineRound(match_id, g_online_round_counter, base[kGameModeAddr]);
    } else {
      g_gl1_snowman_present = g_snowman_dice.NextRound(base[kGameModeAddr]);
    }
  }
  g_gl1_snowman_broken = false;
  g_gl2_crystal_broken = {false, false, false, false, false};
  g_gl2_shard_next_bank = 0u;
  g_gl2_shatter_burst_frames = 0u;
  g_gl1_cliff_tumble_frames = 0u;
  g_gl1_on_cliff_slope = false;
  g_gl1_pair_slope_throw = false;
  g_gl1_entering_slope_displacement = false;
  g_gl1_slope_frames = 0u;
  g_gl1_slope_prev_vy = 0.0f;
  g_gl1_slope_prev_edge_state = 0u;
  g_gl1_slope_cam_blend = 0.0f;
  g_gl1_slope_cam_inited = false;
  g_gl2_landing_cam_frames = 0u;
  g_gl2_landing_burst_done = false;
  g_gl1_rabbit.inited = false;
  if (!for_spectator) {
    g_swap.SlopeOff(base);
  }
  SetGl1CliffRimWallsEnabled(base, true);
  SetPropWallEnabled(base, g_walls.snowman, g_gl1_snowman_present);
  for (uint32_t ci = 0; ci < 5u; ++ci) {
    SetPropWallEnabled(base, g_walls.crystals[ci], true);
  }
  ResetGl1SnowFloorMesh(base);
  ResetBcSandFloorMesh(base);
  for (auto& b : g_gl1_snow_chunks.bodies) b.active = false;
  g_gl1_snow_chunks.dirty_park = true;
  for (auto& b : g_gl1_snow_hat.bodies) b.active = false;
  g_gl1_snow_hat.dirty_park = true;
  for (auto& b : g_gl2_ice_shards.bodies) b.active = false;
  g_gl2_ice_shards.dirty_park = true;
  for (auto& fp : g_footprints) fp.active = false;
  g_footprint_cursor = 0u;
  for (auto& fp : g_bc_sand_prints) fp.active = false;
  g_bc_sand_print_cursor = 0u;
  for (auto& sp : g_splashes) sp.active = false;
  g_splash_cursor = 0u;
  for (auto& pw : g_gl1_snow_powder) pw.active = false;
  for (auto& cs : g_gl2_csparks) cs.active = false;
  g_gl2_cspark_cursor = 0u;
  for (auto& rp : g_bc_ripples) rp.active = false;
  g_bc_ripple_cursor = 0u;
  for (auto& bp : g_breath_puffs) bp.active = false;
  g_breath_cursor = 0u;
  g_fighter_breath[0] = FighterBreathState{10, 0};
  g_fighter_breath[1] = FighterBreathState{28, 0};
  for (auto& ft : g_fighter_track) ft = FighterTrack{};
  InitBcCoconuts();
  InitBcCrabs();
  for (auto& ch : g_sea_chains) ch = SeaChainState{};
  g_sea_wall_sfx_cd = {0.0f, 0.0f};
  g_sea_prev_wall_hit = {false, false};
  g_sea_school_alpha.fill(1.0f);
  for (auto& bs : g_sea_big_state) bs.inited = false;
  g_sea_special.inited = false;
}

void BindSeaSwimmerSlot(uint8_t* base, uint32_t mat, SeaSwimmerSlot& slot, uint32_t expected_copies, const char* label) {
  if (mat == slot.mat_ptr && slot.vb_addr != 0u) return;
  uint32_t nv = 0u;
  const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
  if (addr == 0u || nv <= 1u || expected_copies == 0u || ((nv - 1u) % expected_copies) != 0u) return;
  const uint32_t unv = (nv - 1u) / expected_copies;
  slot.mat_ptr = mat;
  slot.vb_addr = addr;
  slot.unit_nv = unv;
  slot.n_copies = expected_copies;
  if (addr != slot.snap_vb_addr || slot.tpl.size() != unv) {
    slot.snap_vb_addr = addr;
    slot.tpl.resize(unv);
    for (uint32_t vi = 0; vi < unv; ++vi) {
      const uint32_t vo = addr + (1u + vi) * 20u;
      slot.tpl[vi].x = LoadBeFloat(base, vo + 0u);
      slot.tpl[vi].y = LoadBeFloat(base, vo + 4u);
      slot.tpl[vi].z = LoadBeFloat(base, vo + 8u);
      const uint32_t col = LoadBe32(base, vo + 12u);
      slot.tpl[vi].base_rgb = col & 0x00FFFFFFu;
      slot.tpl[vi].base_a   = static_cast<uint8_t>((col >> 24) & 0xFFu);
    }
    REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic SEA {} VBUF @ {:#010x} ({} x {} verts)",
                label, addr, expected_copies, unv);
  }
}

// How the Aquarium's fish swim. 1: a wave runs through each fish's body (the port's own look). 0: retail's motion, a
// rigid fish that turns from side to side (DOA2U 0x2243F0). Build with -DDOA4_SEA_FISH_BEND=0 for retail's.
// The flat fish turn as in retail either way.
#ifndef DOA4_SEA_FISH_BEND
#define DOA4_SEA_FISH_BEND 1
#endif

// `wag` turns the model about its own up axis before roll, pitch and yaw.
void WriteSeaSwimmerCopy(uint8_t* base, const SeaSwimmerSlot& slot, uint32_t ci,
                         float px, float py, float pz,
                         float yaw, float pitch, float roll,
                         float sx, float sy, float sz,
                         float bend_amp, float bend_phase, float bend_freq,
                         float alpha_mul = 1.0f, float wag = 0.0f) {
  if (doa4::rpo::rollback::ResimActive()) return;
  if (slot.vb_addr == 0u || ci >= slot.n_copies || slot.tpl.size() != slot.unit_nv) return;
  const uint32_t base_v = 1u + ci * slot.unit_nv;
  if (alpha_mul <= 0.02f) {
    for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
      const uint32_t vo = slot.vb_addr + (base_v + vi) * 20u;
      StoreBeFloat(base, vo + 4u, -500.0f);
    }
    return;
  }
  const float cy = std::cos(yaw),   syw = std::sin(yaw);
  const float cp = std::cos(pitch), sp  = std::sin(pitch);
  const float cr = std::cos(roll),  sr  = std::sin(roll);
  const float cw = std::cos(wag),   sw  = std::sin(wag);
  const bool mod_alpha = (alpha_mul < 0.995f);
  for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
    const auto& v = slot.tpl[vi];
    float lx = v.x * sx;
    float ly = v.y * sy;
    float lz = v.z * sz;
    if (wag != 0.0f) {
      const float wlx = lx * cw + lz * sw;
      lz = lz * cw - lx * sw;
      lx = wlx;
    }
    if (bend_amp > 1e-4f) {
      const float tail_w = std::max(0.0f, 0.35f - lz * 0.45f);
      lx += std::sin(bend_phase + lz * bend_freq) * bend_amp * tail_w;
    }
    const float x1 = lx * cr - ly * sr;
    const float y1 = lx * sr + ly * cr;
    const float z1 = lz;
    const float x2 = x1;
    const float y2 = y1 * cp - z1 * sp;
    const float z2 = y1 * sp + z1 * cp;
    const float wx = px + (x2 * cy + z2 * syw);
    const float wy = py + y2;
    const float wz = pz + (-x2 * syw + z2 * cy);
    const uint32_t vo = slot.vb_addr + (base_v + vi) * 20u;
    StoreBeFloat(base, vo + 0u, wx);
    StoreBeFloat(base, vo + 4u, wy);
    StoreBeFloat(base, vo + 8u, wz);
    const uint32_t a8 = mod_alpha
        ? static_cast<uint32_t>(std::clamp(static_cast<float>(v.base_a) * alpha_mul, 0.0f, 255.0f))
        : static_cast<uint32_t>(v.base_a);
    StoreBe32(base, vo + 12u, (a8 << 24) | v.base_rgb);
  }
}

// Blend up to 3 exact DOA2U APV morph poses (int16 millimeters, n_points in each)
// and transform into world space using an orthonormal 3x3 basis (right, up, fwd) + scale.
void WriteSeaMorphCopyBasis(uint8_t* base, const SeaSwimmerSlot& slot,
                            uint32_t n_points,
                            const ShapePoint* poseA, float wA,
                            const ShapePoint* poseB, float wB,
                            const ShapePoint* poseC, float wC,
                            const float pos[3], const float right[3], const float up[3], const float fwd[3],
                            float scale, float alpha_mul, bool additive_rgb, float dorsal_lift = 0.0f) {
  if (slot.vb_addr == 0u || slot.n_copies == 0u || slot.tpl.size() != slot.unit_nv || slot.unit_nv > n_points) return;
  const uint32_t base_v = 1u;
  if (alpha_mul <= 0.02f) {
    for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
      StoreBeFloat(base, slot.vb_addr + (base_v + vi) * 20u + 4u, -500.0f);
    }
    return;
  }
  const float kMm = 0.001f * scale;
  for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
    float lx = static_cast<float>(poseA[vi][0]) * wA;
    float ly = static_cast<float>(poseA[vi][1]) * wA;
    float lz = static_cast<float>(poseA[vi][2]) * wA;
    if (poseB && std::fabs(wB) > 1e-4f) {
      lx += static_cast<float>(poseB[vi][0]) * wB;
      ly += static_cast<float>(poseB[vi][1]) * wB;
      lz += static_cast<float>(poseB[vi][2]) * wB;
    }
    if (poseC && std::fabs(wC) > 1e-4f) {
      lx += static_cast<float>(poseC[vi][0]) * wC;
      ly += static_cast<float>(poseC[vi][1]) * wC;
      lz += static_cast<float>(poseC[vi][2]) * wC;
    }
    lx *= kMm;
    ly = ly * kMm + dorsal_lift;
    lz *= kMm;
    const float wx = pos[0] + right[0] * lx + up[0] * ly + fwd[0] * lz;
    const float wy = pos[1] + right[1] * lx + up[1] * ly + fwd[1] * lz;
    const float wz = pos[2] + right[2] * lx + up[2] * ly + fwd[2] * lz;
    const uint32_t vo = slot.vb_addr + (base_v + vi) * 20u;
    StoreBeFloat(base, vo + 0u, wx);
    StoreBeFloat(base, vo + 4u, wy);
    StoreBeFloat(base, vo + 8u, wz);
    const auto& v = slot.tpl[vi];
    if (additive_rgb) {
      // Preserve Team Ninja's hand-painted per-vertex alpha fade (e.g. shark/dolphin dorsal caustic shells
      // obj[113,115,117,119] fade from 255 on the spine down to 0 at flank/fin borders!).
      const float va = (static_cast<float>(v.base_a) / 255.0f) * std::clamp(alpha_mul, 0.0f, 1.0f);
      const uint32_t r8 = static_cast<uint32_t>(std::clamp(static_cast<float>((v.base_rgb >> 16) & 0xFFu) * va, 0.0f, 255.0f));
      const uint32_t g8 = static_cast<uint32_t>(std::clamp(static_cast<float>((v.base_rgb >> 8)  & 0xFFu) * va, 0.0f, 255.0f));
      const uint32_t b8 = static_cast<uint32_t>(std::clamp(static_cast<float>( v.base_rgb        & 0xFFu) * va, 0.0f, 255.0f));
      const uint32_t a8 = static_cast<uint32_t>(std::clamp(va * 255.0f, 0.0f, 255.0f));
      StoreBe32(base, vo + 12u, (a8 << 24) | (r8 << 16) | (g8 << 8) | b8);
    } else {
      const uint32_t a8 = static_cast<uint32_t>(std::clamp(static_cast<float>(v.base_a) * alpha_mul, 0.0f, 255.0f));
      StoreBe32(base, vo + 12u, (a8 << 24) | v.base_rgb);
    }
  }
}

// Exact DOA2U FUN_00225960 sphere-vs-camera-to-fighter sightline test:
// returns true if sphere (cx,cy,cz,rad) intersects the segment from camera eye to either fighter or touches camera lens.
bool SeaSightlineBlocked(const float eye[3], const float fpos[2][3], const bool fvalid[2],
                         float cx, float cy, float cz, float rad) {
  const float ex = cx - eye[0], ey = cy - eye[1], ez = cz - eye[2];
  const float r2 = rad * rad;
  if (ex * ex + ey * ey + ez * ez < r2) return true;
  for (uint32_t p = 0; p < 2u; ++p) {
    if (!fvalid[p]) continue;
    const float tx = fpos[p][0] - eye[0];
    const float ty = (fpos[p][1] + 0.95f) - eye[1];
    const float tz = fpos[p][2] - eye[2];
    const float len2 = tx * tx + ty * ty + tz * tz;
    if (len2 < 1e-4f) continue;
    const float proj = (ex * tx + ey * ty + ez * tz) / len2;
    if (proj <= 0.0f || proj >= 1.0f) continue;
    const float dx = ex - tx * proj;
    const float dy = ey - ty * proj;
    const float dz = ez - tz * proj;
    if (dx * dx + dy * dy + dz * dz < r2) return true;
  }
  return false;
}

void EvalClosedCatmullRom(const Point* pts, int n_pts, float u_norm, float out_pos[3], float out_tan[3]) {
  float u = u_norm - std::floor(u_norm);
  const float s = u * static_cast<float>(n_pts);
  const int i1 = static_cast<int>(std::floor(s)) % n_pts;
  const int i0 = (i1 + n_pts - 1) % n_pts;
  const int i2 = (i1 + 1) % n_pts;
  const int i3 = (i1 + 2) % n_pts;
  const float f = s - std::floor(s);
  const float f2 = f * f;
  const float f3 = f2 * f;
  for (int c = 0; c < 3; ++c) {
    const float p0 = pts[i0][c], p1 = pts[i1][c], p2 = pts[i2][c], p3 = pts[i3][c];
    out_pos[c] = 0.5f * ((2.0f * p1) +
                         (-p0 + p2) * f +
                         (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * f2 +
                         (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * f3);
    out_tan[c] = 0.5f * ((-p0 + p2) +
                         2.0f * (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * f +
                         3.0f * (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * f2);
  }
}

void UpdateDynamicParticles(uint8_t* base) {
  static double g_particle_time = 0.0;
  const bool resim = doa4::rpo::rollback::ResimActive();
  const bool sim_paused =
      doa4::freecam::runtime::ShouldFreezeTimers() ||
      (base[doa4::unlocked_fps::kPauseFlagAddr] != 0u);
  const float raw_ts = LoadBeFloat(base, doa4::unlocked_fps::kTimeScaleAddr);
  const float time_scale = (std::isfinite(raw_ts) && raw_ts >= 0.0f && raw_ts <= 2.5f) ? raw_ts : 1.0f;
  const float dt = sim_paused ? 0.0f : ((1.0f / 60.0f) * time_scale);
  if (!sim_paused) {
    ++g_particle_frame;
    g_particle_time += static_cast<double>(dt);
  }
  const float t = static_cast<float>(g_particle_time);
  const bool sim_frozen = !(dt > 0.0f);  // paused, or time scale 0: no counter below may advance

  const uint8_t view_idx = FightCameraViewIndex(base);
  const uint32_t cam = kCameraBaseAddr + static_cast<uint32_t>(view_idx) * kCameraStride;
  const float eye[3] = {
    LoadBeFloat(base, cam + kCameraEyeOffset + 0u),
    LoadBeFloat(base, cam + kCameraEyeOffset + 4u),
    LoadBeFloat(base, cam + kCameraEyeOffset + 8u),
  };
  const float tgt[3] = {
    LoadBeFloat(base, cam + kCameraTargetOffset + 0u),
    LoadBeFloat(base, cam + kCameraTargetOffset + 4u),
    LoadBeFloat(base, cam + kCameraTargetOffset + 8u),
  };
  float fx = tgt[0] - eye[0], fy = tgt[1] - eye[1], fz = tgt[2] - eye[2];
  const float flen = std::sqrt(fx * fx + fy * fy + fz * fz);
  if (!std::isfinite(flen) || flen < 0.05f || flen > 500.0f) return;
  fx /= flen; fy /= flen; fz /= flen;
  // Camera right = normalize(cross(world_up, forward))
  float rx = fz, ry = 0.0f, rz = -fx;
  const float rlen = std::sqrt(rx * rx + rz * rz);
  if (rlen > 1e-4f) { rx /= rlen; rz /= rlen; } else { rx = 1.0f; rz = 0.0f; }
  // Camera up = cross(forward, right)
  const float ux = fy * rz - fz * ry;
  const float uy = fz * rx - fx * rz;
  const float uz = fx * ry - fy * rx;

  const bool spectator = IsOnlineSpectator(base);
  const bool in_fight = !IsStagePreviewNow(base);
  if (in_fight) {
    if (!sim_paused) {
      ++g_round_active_frames;
    }
  } else {
    g_round_active_frames = 0u;
  }
  float fpos[2][3] = {};
  float fvel[2][3] = {};
  float fspd[2] = {0.0f, 0.0f};
  bool fvalid[2] = {false, false};
  bool fbeing_hit[2] = {false, false};
  bool fexerting[2] = {false, false};
  if (in_fight) {
    for (uint32_t p = 0; p < 2u; ++p) {
      const uint32_t rec0 = (kFighterRecBaseAddr - 4u) + p * kFighterRecStride;  // 0x83033B40 + p*0x9C
      const uint32_t frec = kFighterRecBaseAddr + p * kFighterRecStride;
      const uint32_t sblk = 0x83101900u + p * 0x250u;
      const float x = LoadBeFloat(base, frec + 0u);
      const float y = LoadBeFloat(base, frec + 4u);
      const float z = LoadBeFloat(base, frec + 8u);
      if (std::isfinite(x) && std::isfinite(y) && std::isfinite(z) && std::fabs(x) < 180.0f && std::fabs(z) < 180.0f) {
        fpos[p][0] = x; fpos[p][1] = y; fpos[p][2] = z;
        fvalid[p] = true;
        auto& tr = g_fighter_track[p];
        const uint16_t life = LoadBe16(base, rec0 + 0x24u);
        const uint16_t pending_dmg = LoadBe16(base, rec0 + 0x26u);
        const uint8_t fstate = base[rec0 + 0x37u];
        const uint8_t stage_cmode = base[rec0 + 0x44u];
        const uint8_t launch_st = base[sblk + 0x168u];
        const bool took_dmg = (tr.prev_life != 0xFFFFu && life < tr.prev_life) || (pending_dmg > 0u);
        tr.prev_life = life;
        // DOA4 fighter hit/launch/knockdown/wall-slam states:
        // fstate 0x0A/0x0B = hitstun/launched/knockdown, stage_cmode 1/4 = wall/edge slam, launch_st 3 = launched
        const bool hit_state_now = (fstate == 0x0Au || fstate == 0x0Bu ||
                                    stage_cmode == 1u || stage_cmode == 4u ||
                                    launch_st == 3u || took_dmg);
        if (hit_state_now) {
          tr.hit_grace_frames = 45u;
        } else if (tr.hit_grace_frames > 0u && !sim_frozen) {
          --tr.hit_grace_frames;
        }
        fbeing_hit[p] = hit_state_now || (tr.hit_grace_frames > 0u);
        fexerting[p] = (fstate == 3u || fstate == 4u || fstate == 6u || hit_state_now);

        if (tr.valid) {
          const float dx = x - tr.prev_x;
          const float dy = y - tr.prev_y;
          const float dz = z - tr.prev_z;
          const float step = std::sqrt(dx * dx + dz * dz);
          if (step < 3.0f && !sim_frozen) {  // ignore round teleport jumps; no speed (and no 0/0) at a standstill
            fvel[p][0] = dx / dt;
            fvel[p][1] = dy / dt;
            fvel[p][2] = dz / dt;
            fspd[p] = step / dt;
          }
          tr.splash_cd = std::max(0.0f, tr.splash_cd - dt);
        } else {
          tr.last_step_x = x;
          tr.last_step_z = z;
        }
      }
    }
  }

  auto hash01 = [](uint32_t x) -> float {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return static_cast<float>(x & 0xFFFFu) * (1.0f / 65536.0f);
  };
  auto wrap_box = [](float v, float c, float span) -> float {
    float d = std::fmod(v - c, span);
    if (d < -0.5f * span) d += span;
    if (d >  0.5f * span) d -= span;
    return c + d;
  };

  // 1. Frozen Peaks 3D falling snow & Blue Cave diamond-dust / carried-over blizzard (DOA2U 0x1A47B0 / 0x1AD0F0)
  //    GL1 Blizzard: up to 1,399 fast driving wind-streaked flakes (near/mid dense core + far storm veil);
  //    GL1 Clear Alpine: 48 crisp sparkling diamond-dust flakes;
  //    GL2 Blue Cave: up to 649 carried-over blizzard flakes (mode 0), or 180 twinkling cos^2 diamond-dust motes
  //                   + 79 faint cavern snow flurries (+ sparkling burst around a freshly shattered crystal!).
  const uint32_t snow_quads = (g_snow_quad_count >= 2u) ? g_snow_quad_count : 260u;
  if (g_snow_vb_addr != 0u && IsGuestRwMapped(g_snow_vb_addr, snow_quads * 4u * 20u)) {
    const bool is_blizzard = (g_active_tier == 0u && !g_gl1_clear_weather);
    const bool is_gl2_cave = (g_active_tier == 1u);
    if (g_gl2_shatter_burst_frames > 0u && !sim_frozen) --g_gl2_shatter_burst_frames;

    auto write_wind_flake = [&](uint32_t idx, float px, float py, float pz,
                                float vx, float vy, float vz, float sz, float streak_mult, uint32_t argb) {
      const float dr = vx * rx + vy * ry + vz * rz;
      const float du = vx * ux + vy * uy + vz * uz;
      const float dlen = std::sqrt(dr * dr + du * du);
      if (dlen > 1e-3f && streak_mult > 1.05f) {
        const float nr = dr / dlen;
        const float nu = du / dlen;
        const float sr = sz * streak_mult;
        const float pr = sz * 0.86f;
        const float sx = (rx * nr + ux * nu) * sr;
        const float sy = (ry * nr + uy * nu) * sr;
        const float sz_ = (rz * nr + uz * nu) * sr;
        const float px_ = (rx * -nu + ux * nr) * pr;
        const float py_ = (ry * -nu + uy * nr) * pr;
        const float pz_ = (rz * -nu + uz * nr) * pr;
        WriteParticleQuad(base, g_snow_vb_addr, idx, px, py, pz, px_, py_, pz_, sx, sy, sz_, argb);
      } else {
        WriteParticleQuad(base, g_snow_vb_addr, idx, px, py, pz,
                          rx * sz, ry * sz, rz * sz, ux * sz, uy * sz, uz * sz, argb);
      }
    };

    if (is_gl2_cave) {
      // Exact DOA2U Blue Cave (0x1AD0F0): slowly drifting ice-crystal diamond-dust glitter (cos^2 twinkle)
      // + carried-over swirling blizzard snow (when entering from blizzard weather).
      static constexpr uint32_t kGl2GlitterPalette[8] = {
        0x00FFFFFFu, 0x00E6F6FFu, 0x00C8EEFFu, 0x00F2FAFFu,
        0x00B8E8FFu, 0x00FFFFFFu, 0x00D8F2FFu, 0x00EEF8FFu,
      };
      const float box_cx = tgt[0];
      const float box_cz = tgt[2];
      const bool burst_on = (g_gl2_shatter_burst_frames > 0u);
      const float burst_t = burst_on ? (1.0f - static_cast<float>(g_gl2_shatter_burst_frames) / 220.0f) : 0.0f;
      const bool gl2_blizzard = (g_fp_select_mode == 0u);
      const uint32_t gl2_active_n = gl2_blizzard ? std::min(snow_quads, 650u) : std::min(snow_quads, 260u);

      // Collect live flying/bouncing GL2 crystal shards for DOA2U 001AB090 trailing shiny-air sparkles
      float shard_pos[22][3];
      uint32_t n_live_shards = 0u;
      for (const auto& sb : g_gl2_ice_shards.bodies) {
        if (sb.active && sb.age < 3.6f && n_live_shards < 22u) {
          shard_pos[n_live_shards][0] = sb.x;
          shard_pos[n_live_shards][1] = sb.y;
          shard_pos[n_live_shards][2] = sb.z;
          ++n_live_shards;
        }
      }

      for (uint32_t i = 1u; i < snow_quads; ++i) {
        if (i >= gl2_active_n) {
          WriteParticleQuad(base, g_snow_vb_addr, i, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        const float h0 = hash01(i * 17u + 1u);
        const float h1 = hash01(i * 17u + 2u);
        const float h2 = hash01(i * 17u + 3u);
        const float h3 = hash01(i * 17u + 4u);
        const float h4 = hash01(i * 17u + 5u);

        if (burst_on && i >= 150u && i < 230u) {
          // 80 intense shimmering diamond-dust icy-air sparkles (DOA2U 001AF370) swirling around the shattered stalagmite
          const float swirl = h0 * 6.283185f + burst_t * (1.2f + h3 * 1.4f) * ((i & 1u) ? 1.0f : -1.0f);
          const float rad = (0.16f + h1 * 2.15f) * std::pow(burst_t + 0.04f, 0.45f);
          const float px = g_gl2_shatter_burst_x + std::cos(swirl) * rad;
          const float pz = g_gl2_shatter_burst_z + std::sin(swirl) * rad;
          const float base_h = 0.16f + h2 * 2.35f;
          const float drift_y = (0.65f * h3 - 0.12f) * burst_t - 0.50f * burst_t * burst_t + 0.16f * std::sin(t * 2.8f + h0 * 6.28f);
          const float py = std::max(0.08f, base_h + drift_y);
          const float tw = std::cos(t * (7.0f + h4 * 8.0f) + h0 * 14.0f);
          const float env = std::min(1.0f, burst_t * 12.0f) * (1.0f - burst_t) * (1.0f - 0.25f * burst_t);
          const float sparkle = (0.42f + 0.58f * tw * tw) * env;
          const float sz = (0.045f + h4 * 0.052f) * (0.75f + 0.72f * tw * tw);
          const uint32_t alpha = static_cast<uint32_t>(std::clamp(sparkle * 255.0f, 0.0f, 255.0f));
          static constexpr uint32_t kBurstSparklePal[4] = {0x00FFFFFFu, 0x00B4EEFFu, 0x00D8F6FFu, 0x008CE2FFu};
          WriteParticleQuad(base, g_snow_vb_addr, i, px, py, pz,
                            rx * sz, ry * sz, rz * sz,
                            ux * sz, uy * sz, uz * sz, (alpha << 24) | kBurstSparklePal[i & 3u]);
          continue;
        }
        if (burst_on && i >= 230u && i < 260u && n_live_shards > 0u) {
          // 30 shimmering shard-trail sparkles (DOA2U 001AB090) glinting off flying/bouncing ice shards
          const uint32_t si = (i - 230u) % n_live_shards;
          const float jit = 0.12f + 0.36f * h1;
          const float ang = h0 * 6.283185f + t * 2.2f;
          const float px = shard_pos[si][0] + std::cos(ang) * jit;
          const float py = std::max(0.06f, shard_pos[si][1] + 0.08f + h2 * 0.34f);
          const float pz = shard_pos[si][2] + std::sin(ang) * jit;
          const float tw = std::cos(t * (9.5f + h4 * 7.5f) + h0 * 16.0f);
          const float sparkle = (0.38f + 0.62f * tw * tw) * (1.0f - burst_t);
          const float sz = (0.034f + h3 * 0.038f) * (0.78f + 0.68f * tw * tw);
          const uint32_t alpha = static_cast<uint32_t>(std::clamp(sparkle * 255.0f, 0.0f, 255.0f));
          WriteParticleQuad(base, g_snow_vb_addr, i, px, py, pz,
                            rx * sz, ry * sz, rz * sz,
                            ux * sz, uy * sz, uz * sz, (alpha << 24) | 0x00B8F0FFu);
          continue;
        }

        if (gl2_blizzard) {
          // Exact DOA2U 0x1AB9A0 / 0x701390: carried-over swirling blizzard snow blowing into Blue Cave!
          const float span_xz = 17.0f;
          const float span_y  = 8.5f;
          const float vx = 3.2f + h3 * 2.6f;
          const float vy = -(2.1f + h4 * 1.8f);
          const float vz = -(1.3f + h3 * 1.2f);
          const float flutter = std::sin(t * (2.6f + h3 * 2.4f) + h0 * 6.283f) * 0.38f;
          const float px = wrap_box(h0 * span_xz + vx * t + flutter, box_cx, span_xz);
          const float py = wrap_box(h1 * span_y  + vy * t,           3.4f,   span_y);
          const float pz = wrap_box(h2 * span_xz + vz * t - flutter * 0.5f, box_cz, span_xz);
          const float sz = 0.034f + h4 * 0.038f;
          const uint32_t alpha = static_cast<uint32_t>(160.0f + h3 * 75.0f);
          write_wind_flake(i, px, py, pz, vx, vy, vz, sz, 1.32f, (alpha << 24) | 0x00EEF8FFu);
          continue;
        }
        const bool is_glitter = (i <= 180u);
        const float span_xz = is_glitter ? 15.0f : 18.0f;
        const float span_y  = is_glitter ? 5.8f  : 7.5f;
        const float vx = (h3 - 0.5f) * (is_glitter ? 0.34f : 0.42f);
        const float vy = is_glitter ? -(0.24f + h4 * 0.28f) : -(0.38f + h4 * 0.36f);
        const float vz = is_glitter ? -(0.14f + h3 * 0.20f) : (0.12f + (h4 - 0.5f) * 0.30f);
        const float flutter = std::sin(t * (1.2f + h3 * 1.6f) + h0 * 6.283f) * (is_glitter ? 0.24f : 0.28f);

        const float px = wrap_box(h0 * span_xz + vx * t + flutter, box_cx, span_xz);
        const float py = wrap_box(h1 * span_y  + vy * t,           2.8f,   span_y);
        const float pz = wrap_box(h2 * span_xz + vz * t - flutter * 0.5f, box_cz, span_xz);

        if (is_glitter) {
          // Exact DOA2U 0x1AD0F0 twinkling cos^2 diamond-dust sparkle curve!
          const float c = std::cos(t * (2.6f + h3 * 3.6f) + h0 * 6.28318f + h2 * 3.14f);
          const float twinkle = c * c;
          const float sz = (0.018f + h4 * 0.022f) * (0.68f + 0.62f * twinkle);
          const uint32_t alpha = static_cast<uint32_t>(std::clamp((0.14f + 0.86f * twinkle) * 230.0f, 0.0f, 242.0f));
          WriteParticleQuad(base, g_snow_vb_addr, i, px, py, pz,
                            rx * sz, ry * sz, rz * sz,
                            ux * sz, uy * sz, uz * sz, (alpha << 24) | kGl2GlitterPalette[i & 7u]);
        } else {
          // Faint, delicate translucent cave snow flurries
          const float sz = 0.026f + h4 * 0.022f;
          const uint32_t alpha = static_cast<uint32_t>(98.0f + h3 * 72.0f);
          WriteParticleQuad(base, g_snow_vb_addr, i, px, py, pz,
                            rx * sz, ry * sz, rz * sz,
                            ux * sz, uy * sz, uz * sz, (alpha << 24) | 0x00E4F4FFu);
        }
      }
    } else {
      const uint32_t active_n = is_blizzard ? snow_quads : std::min(snow_quads, 49u);
      const uint32_t near_end = std::min(snow_quads, 901u);
      const float box_cx = tgt[0] + fx * -1.4f;
      const float box_cz = tgt[2] + fz * -1.4f;

      for (uint32_t i = 1u; i < snow_quads; ++i) {
        if (i >= active_n) {
          WriteParticleQuad(base, g_snow_vb_addr, i, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        const float h0 = hash01(i * 17u + 1u);
        const float h1 = hash01(i * 17u + 2u);
        const float h2 = hash01(i * 17u + 3u);
        const float h3 = hash01(i * 17u + 4u);
        const float h4 = hash01(i * 17u + 5u);
        if (is_blizzard) {
          const bool far_veil = (i >= near_end);
          const float span_xz = far_veil ? 34.0f : 17.5f;
          const float span_y  = far_veil ? 14.0f : 9.0f;
          const float box_cy  = tgt[1] + (far_veil ? 4.2f : 2.4f);
          const float vx = far_veil ? (6.2f + h3 * 4.4f) : (5.4f + h3 * 4.2f);
          const float vy = far_veil ? -(3.6f + h4 * 2.6f) : -(3.4f + h4 * 2.8f);
          const float vz = far_veil ? -(2.6f + h3 * 2.2f) : -(2.4f + h3 * 2.2f);
          const float flutter = std::sin(t * (3.6f + h3 * 3.4f) + h0 * 6.283f) * 0.44f +
                                std::cos(t * (1.5f + h4 * 1.8f) + h2 * 6.283f) * 0.22f;

          const float px = wrap_box(h0 * span_xz + vx * t + flutter, box_cx, span_xz);
          const float py = wrap_box(h1 * span_y  + vy * t,           box_cy, span_y);
          const float pz = wrap_box(h2 * span_xz + vz * t - flutter * 0.6f, box_cz, span_xz);

          const float sz = far_veil ? (0.055f + h4 * 0.060f) : (0.038f + h4 * 0.044f);
          const uint32_t alpha = far_veil
              ? static_cast<uint32_t>(115.0f + h3 * 65.0f)
              : static_cast<uint32_t>(190.0f + h3 * 60.0f);
          write_wind_flake(i, px, py, pz, vx, vy, vz, sz, far_veil ? 1.45f : 1.55f, (alpha << 24) | 0x00F6FAFFu);
        } else {
          const float span_xz = 18.0f;
          const float span_y  = 8.5f;
          const float box_cy  = tgt[1] + 2.2f;
          const float vx = 0.65f + h3 * 0.55f;
          const float vy = -(0.50f + h4 * 0.45f);
          const float vz = 0.20f + h4 * 0.25f;
          const float flutter = std::sin(t * (1.8f + h3 * 2.2f) + h0 * 6.283f) * 0.22f;

          const float px = wrap_box(h0 * span_xz + vx * t + flutter, box_cx, span_xz);
          const float py = wrap_box(h1 * span_y  + vy * t,           box_cy, span_y);
          const float pz = wrap_box(h2 * span_xz + vz * t - flutter * 0.6f, box_cz, span_xz);

          const float sz = 0.028f + h4 * 0.028f;
          const uint32_t alpha = static_cast<uint32_t>(115.0f + h3 * 65.0f);
          WriteParticleQuad(base, g_snow_vb_addr, i, px, py, pz,
                            rx * sz, ry * sz, rz * sz,
                            ux * sz, uy * sz, uz * sz, (alpha << 24) | 0x00FFFFFFu);
        }
      }
    }
  }

  // 1b. Frozen Peaks (GL1 & GL2) Fighter Cold-Breath Vapor Puffs (DOA2U 0x1A81E0 / 0x1A7C80)
  //     Reads each fighter's live head (bone 1) + eye (bones 17 & 21) world matrices from DOA4's
  //     bone palette (0x8302F090 + p*2048) so translucent white breath rises right from their mouth!
  if (g_active_stage_kind == 1u && g_breath_vb_addr != 0u &&
      IsGuestRwMapped(g_breath_vb_addr, 64u * 4u * 20u)) {
    constexpr uint32_t kPaletteBase   = 0x8302F090u;
    constexpr uint32_t kPaletteStride = 2048u;
    constexpr uint32_t kHeadSlotOff   = 64u;
    constexpr uint32_t kEyeLSlotOff   = 1088u;
    constexpr uint32_t kEyeRSlotOff   = 1344u;

    if (in_fight && !sim_frozen && g_round_active_frames > 15u) {
      for (uint32_t p = 0; p < 2u; ++p) {
        if (!fvalid[p]) continue;
        auto& bs = g_fighter_breath[p];
        if (fexerting[p] && bs.exhale_left <= 0 && bs.cooldown > 16) {
          bs.cooldown = 14;  // heavier breathing during combat exertion (matches DOA2U 0x1A81E0)
        }
        if (bs.exhale_left <= 0) {
          if (--bs.cooldown <= 0) {
            bs.exhale_left = 26;  // ~0.43s exhalation burst (DOA2U 0x18 frames)
            bs.cooldown = 44 + static_cast<int32_t>(hash01(g_particle_frame * 37u + p * 97u) * 32.0f);
          }
        }
        if (bs.exhale_left > 0) {
          --bs.exhale_left;
          if ((bs.exhale_left & 1) == 0) {
            // Resolve exact mouth position & face-forward direction from DOA4's live bone palette
            float mx = fpos[p][0], my = fpos[p][1] + 1.46f, mz = fpos[p][2];
            float dfx = (p == 0u) ? 1.0f : -1.0f, dfy = -0.04f, dfz = 0.0f;
            if (fvalid[p ^ 1u]) {
              const float ox = fpos[p ^ 1u][0] - fpos[p][0];
              const float oz = fpos[p ^ 1u][2] - fpos[p][2];
              const float ol = std::sqrt(ox * ox + oz * oz);
              if (ol > 1e-4f) { dfx = ox / ol; dfz = oz / ol; }
            }
            const uint32_t pal = kPaletteBase + p * kPaletteStride;
            const uint32_t hmat = pal + kHeadSlotOff;
            const uint32_t e1mat = pal + kEyeLSlotOff;
            const uint32_t e2mat = pal + kEyeRSlotOff;
            const float hx = LoadBeFloat(base, hmat + 48u);
            const float hy = LoadBeFloat(base, hmat + 52u);
            const float hz = LoadBeFloat(base, hmat + 56u);
            const bool head_ok = std::isfinite(hx) && std::isfinite(hy) && std::isfinite(hz) &&
                                 std::fabs(hx - fpos[p][0]) < 2.2f && std::fabs(hz - fpos[p][2]) < 2.2f &&
                                 hy > fpos[p][1] - 0.5f && hy < fpos[p][1] + 2.6f;
            bool used_eyes = false;
            if (head_ok) {
              const float e1x = LoadBeFloat(base, e1mat + 48u), e1y = LoadBeFloat(base, e1mat + 52u), e1z = LoadBeFloat(base, e1mat + 56u);
              const float e2x = LoadBeFloat(base, e2mat + 48u), e2y = LoadBeFloat(base, e2mat + 52u), e2z = LoadBeFloat(base, e2mat + 56u);
              const float ex_mid = 0.5f * (e1x + e2x);
              const float ey_mid = 0.5f * (e1y + e2y);
              const float ez_mid = 0.5f * (e1z + e2z);
              const float ed = std::sqrt((ex_mid - hx) * (ex_mid - hx) + (ey_mid - hy) * (ey_mid - hy) + (ez_mid - hz) * (ez_mid - hz));
              const float eye_sep = std::sqrt((e2x - e1x) * (e2x - e1x) + (e2y - e1y) * (e2y - e1y) + (e2z - e1z) * (e2z - e1z));
              if (std::isfinite(ed) && ed > 0.03f && ed < 0.35f && eye_sep > 0.02f && eye_sep < 0.25f) {
                used_eyes = true;
                // Compute face-outward normal from eye baseline & head-to-eyes vector
                const float r_x = (e2x - e1x) / eye_sep, r_y = (e2y - e1y) / eye_sep, r_z = (e2z - e1z) / eye_sep;
                // Head up vector: project world up perpendicular to eye baseline
                float u_x = -r_y * r_x, u_y = 1.0f - r_y * r_y, u_z = -r_y * r_z;
                const float ul = std::sqrt(u_x * u_x + u_y * u_y + u_z * u_z);
                if (ul > 1e-3f) { u_x /= ul; u_y /= ul; u_z /= ul; } else { u_x = 0.0f; u_y = 1.0f; u_z = 0.0f; }
                // Face forward = cross(r, u), orient outward from skull center (dot with E - H > 0)
                float f_x = r_y * u_z - r_z * u_y;
                float f_y = r_z * u_x - r_x * u_z;
                float f_z = r_x * u_y - r_y * u_x;
                if ((f_x * (ex_mid - hx) + f_y * (ey_mid - hy) + f_z * (ez_mid - hz)) < 0.0f) {
                  f_x = -f_x; f_y = -f_y; f_z = -f_z;
                }
                dfx = f_x; dfy = f_y - 0.04f; dfz = f_z;
                // Mouth sits ~5.5 cm below eye midpoint and ~5.5 cm forward in front of the lips
                mx = ex_mid - u_x * 0.055f + f_x * 0.055f;
                my = ey_mid - u_y * 0.055f + f_y * 0.055f;
                mz = ez_mid - u_z * 0.055f + f_z * 0.055f;
              } else {
                mx = hx + dfx * 0.13f;
                my = hy + 0.04f;
                mz = hz + dfz * 0.13f;
              }
            }
            if (g_round_active_frames < 80u && bs.exhale_left == 24 && FirstOnThisStage(g_breath_logged, p)) {
              REXLOG_INFO("[doa4][DOA2U_STAGES] Cold breath P{} mouth=({:.2f},{:.2f},{:.2f}) fpos=({:.2f},{:.2f},{:.2f}) head_ok={} eyes={}",
                          p, mx, my, mz, fpos[p][0], fpos[p][1], fpos[p][2], head_ok ? 1 : 0, used_eyes ? 1 : 0);
            }

            BreathPuff& bp = g_breath_puffs[g_breath_cursor];
            g_breath_cursor = (g_breath_cursor + 1u) % kBreathPuffMax;
            const float j0 = hash01(g_particle_frame * 53u + p * 17u + g_breath_cursor) - 0.5f;
            const float j1 = hash01(g_particle_frame * 59u + p * 23u + g_breath_cursor) - 0.5f;
            const float j2 = hash01(g_particle_frame * 61u + p * 31u + g_breath_cursor) - 0.5f;
            const float spd = 0.45f + 0.24f * hash01(g_particle_frame * 67u + g_breath_cursor);
            bp.active = true;
            bp.snow_spray = false;
            bp.x = mx + j0 * 0.025f;
            bp.y = my + j1 * 0.020f;
            bp.z = mz + j2 * 0.025f;
            // Gentle forward exhale + slight upward warmth + soft alpine breeze on GL1
            const float wind_x = (g_active_tier == 0u && !g_gl1_clear_weather) ? 0.32f : 0.04f;
            bp.vx = dfx * spd + fvel[p][0] * 0.18f + j0 * 0.14f + wind_x;
            bp.vy = dfy * spd + 0.16f + j1 * 0.08f;
            bp.vz = dfz * spd + fvel[p][2] * 0.18f + j2 * 0.14f;
            bp.size = 0.056f + 0.018f * std::fabs(j0);
            bp.rot = (j2 + 0.5f) * 6.28318f;
            bp.vrot = (j0 >= 0.0f ? 1.0f : -1.0f) * (0.9f + 1.2f * std::fabs(j1));
            bp.age = 0.0f;
            bp.max_age = 0.85f + 0.25f * std::fabs(j1);
          }
        }
      }
    }

    for (uint32_t i = 0; i < kBreathPuffMax; ++i) {
      BreathPuff& bp = g_breath_puffs[i];
      if (!bp.active) {
        WriteParticleQuad(base, g_breath_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      bp.age += dt;
      if (bp.age >= bp.max_age) {
        bp.active = false;
        WriteParticleQuad(base, g_breath_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      bp.x += bp.vx * dt;
      bp.y += bp.vy * dt;
      bp.z += bp.vz * dt;
      if (bp.snow_spray) {
        bp.vx *= 0.94f;
        bp.vz *= 0.94f;
        bp.vy -= 2.40f * dt;  // snow powder gravity arc
      } else {
        bp.vx *= 0.962f;
        bp.vz *= 0.962f;
        bp.vy += 0.26f * dt;  // warm breath buoyancy (matches DOA2U 0x1A7C80)
      }
      bp.rot += bp.vrot * dt;
      const float u_age = bp.age / bp.max_age;
      const float sz = bp.snow_spray ? (bp.size * (1.0f + 1.85f * u_age)) : (bp.size * (1.0f + 2.65f * u_age));
      const float fade_in = std::min(1.0f, bp.age / (bp.snow_spray ? 0.04f : 0.10f));
      const float fade_out = (1.0f - u_age) * (1.0f - u_age);
      const float max_a = bp.snow_spray ? 238.0f : 182.0f;
      const uint32_t alpha = static_cast<uint32_t>(std::clamp(fade_in * fade_out * max_a, 0.0f, 245.0f));
      const float cr = std::cos(bp.rot), sr = std::sin(bp.rot);
      const float brx = (rx * cr + ux * sr) * sz;
      const float bry = (ry * cr + uy * sr) * sz;
      const float brz = (rz * cr + uz * sr) * sz;
      const float bux = (-rx * sr + ux * cr) * sz;
      const float buy = (-ry * sr + uy * cr) * sz;
      const float buz = (-rz * sr + uz * cr) * sz;
      WriteParticleQuad(base, g_breath_vb_addr, i + 1u, bp.x, bp.y, bp.z,
                        brx, bry, brz, bux, buy, buz, (alpha << 24) | 0x00F4FAFFu);
    }

    // Quads 41..63: GL2 post-shatter shimmering translucent icy-air vapor/mist plume!
    const bool show_gl2_mist = (g_active_tier == 1u && g_gl2_shatter_burst_frames > 0u);
    const float mist_u = show_gl2_mist ? (1.0f - static_cast<float>(g_gl2_shatter_burst_frames) / 220.0f) : 1.0f;
    for (uint32_t mq = kBreathPuffMax + 1u; mq < 64u; ++mq) {
      if (!show_gl2_mist) {
        WriteParticleQuad(base, g_breath_vb_addr, mq, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const uint32_t mi = mq - (kBreathPuffMax + 1u);
      const float mh0 = hash01(mi * 41u + 7u);
      const float mh1 = hash01(mi * 41u + 13u);
      const float mh2 = hash01(mi * 41u + 19u);
      const float ang = mh0 * 6.283185f + mist_u * 0.85f * ((mi & 1u) ? 1.0f : -1.0f);
      const float rad = (0.16f + mh1 * 1.15f) * std::sqrt(mist_u + 0.06f);
      const float mx = g_gl2_shatter_burst_x + std::cos(ang) * rad;
      const float mz = g_gl2_shatter_burst_z + std::sin(ang) * rad;
      const float my = 0.24f + mh2 * 1.65f + mist_u * 0.55f;
      const float rot = mh0 * 6.283185f + t * (0.45f + mh1 * 0.55f) * ((mi & 1u) ? 1.0f : -1.0f);
      const float sz = (0.36f + mh1 * 0.28f) * (0.78f + 1.55f * mist_u);
      const float fade_in = std::min(1.0f, mist_u * 14.0f);
      const float fade_out = (1.0f - mist_u) * (1.0f - 0.65f * mist_u);
      const float shimmer = 0.80f + 0.20f * std::sin(t * 5.2f + mh0 * 9.0f);
      const uint32_t alpha = static_cast<uint32_t>(std::clamp(fade_in * fade_out * shimmer * 208.0f, 0.0f, 218.0f));
      const float cr = std::cos(rot), sr = std::sin(rot);
      const float mrx = (rx * cr + ux * sr) * sz;
      const float mry = (ry * cr + uy * sr) * sz;
      const float mrz = (rz * cr + uz * sr) * sz;
      const float mux = (-rx * sr + ux * cr) * sz;
      const float muy = (-ry * sr + uy * cr) * sz;
      const float muz = (-rz * sr + uz * cr) * sz;
      WriteParticleQuad(base, g_breath_vb_addr, mq, mx, my, mz,
                        mrx, mry, mrz, mux, muy, muz, (alpha << 24) | 0x00B8F2FFu);
    }
  }

  // 2. New Zack Island high-density sparkling lagoon sun glints (DOA2U 0x169B20: 640 quads, tex 101!)
  if (g_glint_vb_addr != 0u && IsGuestRwMapped(g_glint_vb_addr, 640u * 4u * 20u)) {
    for (uint32_t i = 1u; i < 640u; ++i) {
      const float h0 = hash01(i * 29u + 11u);
      const float h1 = hash01(i * 29u + 12u);
      const float h2 = hash01(i * 29u + 13u);
      const float h3 = hash01(i * 29u + 14u);
      float gx, gz;
      if (i < 280u) {
        // Concentrated shimmering sun-reflection path toward DOA2U's sun
        gx = -95.0f + h0 * 115.0f;
        gz = 24.0f + h1 * 120.0f;
      } else if (i < 480u) {
        gx = -75.0f + h0 * 150.0f;
        gz = 32.0f + h1 * 88.0f;
      } else {
        gx = -58.0f + h0 * 116.0f;
        gz = -60.0f + h1 * 42.0f;
      }
      const float gy = 0.145f;
      const float wave = std::sin(t * (2.8f + h2 * 4.8f) + h3 * 6.28318f);
      float spark = (wave > 0.0f) ? (wave * wave * wave * wave) : 0.0f;
      if (spark < 0.05f) {
        WriteParticleQuad(base, g_glint_vb_addr, i, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const float dist = std::sqrt((gx - eye[0]) * (gx - eye[0]) + (gz - eye[2]) * (gz - eye[2]));
      const float sz = (0.14f + 0.0085f * std::min(dist, 105.0f)) * (0.50f + 0.85f * spark);
      const uint32_t alpha = static_cast<uint32_t>(std::clamp(spark * 238.0f, 0.0f, 248.0f));
      const uint32_t argb = (alpha << 24) | 0x00FFFCE8u;
      WriteParticleQuad(base, g_glint_vb_addr, i, gx, gy, gz,
                        rx * (sz * 1.48f), ry * (sz * 1.48f), rz * (sz * 1.48f),
                        ux * (sz * 0.70f), uy * (sz * 0.70f), uz * (sz * 0.70f), argb);
    }
  }

  // 2b. Dynamic GL1 Blizzard fog gust pulsing (visual, runs in preview & fight) + Ambient looping environment audio
  //     (in fights only — matching DOA4 retail, which never loads or plays stage ambient SFX during Stage Select preview).
  if (g_active_stage_kind == 1u && !sim_paused && g_active_tier == 0u && !g_gl1_clear_weather &&
      !resim && g_swap.rows_held) {
    const uint32_t aqu_fog = kStageFogTable + static_cast<uint32_t>(g_aqu_stage_id) * kStageFogStride;
    const float pulse = 0.5f + 0.5f * std::sin(t * 0.48f) * std::cos(t * 0.23f);
    StoreBeFloat(base, aqu_fog + 16u, 98.0f + 46.0f * (1.0f - pulse));
    StoreBeFloat(base, aqu_fog + 32u, 12.3f + 8.5f * (1.0f - pulse));
    StoreBeFloat(base, aqu_fog + 36u, 0.48f + 0.18f * pulse);
  }
  if (in_fight && g_active_stage_kind == 1u && !sim_paused) {
    const float cam_d = std::sqrt(eye[0] * eye[0] + eye[2] * eye[2]);
    const float dist_atten = 1.0f / (1.0f + std::max(0.0f, cam_d - 6.0f) * 0.045f);
    const float gust = 0.82f + 0.18f * std::sin(t * 0.58f) + 0.10f * std::sin(t * 1.37f);
    if (g_active_tier == 0u && !g_gl1_clear_weather) {
      SetAmbientLoopSfx(CustomSfxId::kGlWindBlizzard, 0.56f * dist_atten * gust);
    } else if (g_active_tier == 1u && g_fp_select_mode == 0u) {
      // Carried-over blizzard howling down through Blue Cave ceiling opening
      SetAmbientLoopSfx(CustomSfxId::kGlWindBlizzard, 0.36f * dist_atten * gust);
    } else {
      // Calm Clear Alpine breeze (GL1 Clear) or hollow glacial cavern draft (GL2 Clear)
      SetAmbientLoopSfx(CustomSfxId::kGlWindCave, 0.34f * dist_atten);
    }
  } else if (in_fight && g_active_stage_kind == 2u && !sim_paused) {
    SetAmbientLoopSfx(CustomSfxId::kBcSurfLoop, 0.58f);
    g_bc_gull_sfx_cd -= dt;
    if (g_bc_gull_sfx_cd <= 0.0f) {
      const bool alt = ((g_particle_frame / 19u) & 1u) != 0u;
      PlayCustomStageSfx(alt ? CustomSfxId::kBcGull2 : CustomSfxId::kBcGull1, 0.28f);
      g_bc_gull_sfx_cd = 6.5f + 7.5f * hash01(g_particle_frame * 37u + 5u);
    }
    g_bc_wave_sfx_cd -= dt;
    if (g_bc_wave_sfx_cd <= 0.0f) {
      PlayCustomStageSfx(CustomSfxId::kBcWaveSwell, 0.48f);
      g_bc_wave_sfx_cd = 7.5f + 5.0f * hash01(g_particle_frame * 53u + 11u);
    }
  } else if (!sim_paused) {
    StopAmbientLoopSfx();
  }
  // Pause the stage's own sounds as the game pauses its own. This comes after the loops above, so a loop is already
  // refreshed when the mixer wakes up and plays on from its spot. The game runs the countdown at 0x82C2C684 when a match
  // is left from the pause menu, where it stops its sounds for good.
  constexpr uint32_t kLeaveSoundCountdownAddr = 0x82C2C684u;
  if (static_cast<int32_t>(LoadBe32(base, kLeaveSoundCountdownAddr)) > 0) {
    LeaveStageSfx();
  } else {
    SetStageSfxPaused(sim_paused);
  }

  // 2b2. Frozen Peaks Clear Alpine (0x6FED88) & Clear Blue Cave (0x7007D8) view-dependent Sun Glare & Lens Flare!
  if (g_active_stage_kind == 1u && g_gl_sun_flare_vb_addr != 0u &&
      IsGuestRwMapped(g_gl_sun_flare_vb_addr, 12u * 4u * 20u)) {
    const bool show_gl1_sun = (g_active_tier == 0u && g_gl1_clear_weather);
    const bool show_gl2_sun = (g_active_tier == 1u && g_fp_select_mode != 0u);
    if (show_gl1_sun || show_gl2_sun) {
      // Exact DOA2U sun world positions (GL1 0x6FED88, GL2 0x7007D8)
      const Point& sun = g_tables.frozen_peaks->suns[show_gl1_sun ? 0 : 1];
      float sdx = sun[0] - eye[0], sdy = sun[1] - eye[1], sdz = sun[2] - eye[2];
      const float slen = std::sqrt(sdx * sdx + sdy * sdy + sdz * sdz);
      if (slen > 1e-4f) { sdx /= slen; sdy /= slen; sdz /= slen; }
      const float sdot = sdx * fx + sdy * fy + sdz * fz;
      const float glow_k = (sdot > 0.15f) ? ((sdot - 0.15f) / 0.85f) : 0.0f;
      const float flare_k = (sdot > 0.68f) ? std::clamp((sdot - 0.68f) / 0.32f, 0.0f, 1.0f) : 0.0f;
      if (glow_k > 0.02f) {
        const float dist = show_gl1_sun ? 115.0f : 72.0f;
        const float gx = eye[0] + sdx * dist;
        const float gy = eye[1] + sdy * dist;
        const float gz = eye[2] + sdz * dist;
        const float sz0 = (show_gl1_sun ? 13.0f : 8.5f) * (0.75f + 0.55f * glow_k);
        const uint32_t a0 = static_cast<uint32_t>(std::clamp(glow_k * glow_k * (show_gl1_sun ? 185.0f : 150.0f), 0.0f, 195.0f));
        WriteParticleQuad(base, g_gl_sun_flare_vb_addr, 1u, gx, gy, gz,
                          rx * sz0, ry * sz0, rz * sz0, ux * sz0, uy * sz0, uz * sz0,
                          (a0 << 24) | (show_gl1_sun ? 0x00FFF8E8u : 0x00D8F4FFu));
        // Wide crisp icy-alpine horizon glare streak
        const float sz_w = sz0 * 1.95f, sz_h = sz0 * 0.24f;
        const uint32_t a1 = static_cast<uint32_t>(std::clamp(flare_k * 135.0f, 0.0f, 145.0f));
        WriteParticleQuad(base, g_gl_sun_flare_vb_addr, 2u, gx, gy, gz,
                          rx * sz_w, ry * sz_w, rz * sz_w, ux * sz_h, uy * sz_h, uz * sz_h,
                          (a1 << 24) | (show_gl1_sun ? 0x00E8F6FFu : 0x00B8ECFFu));
        // 9 rings; their places, sizes and colours are ours
        static constexpr float kGlFlareT[9] = {0.72f, 0.48f, 0.26f, 0.06f, -0.14f, -0.34f, -0.56f, -0.80f, -1.06f};
        static constexpr float kGlFlareSz[9] = {0.55f, 0.34f, 0.22f, 0.42f, 0.26f, 0.62f, 0.36f, 0.78f, 0.48f};
        static constexpr uint32_t kGlFlareCol[9] = {
            0x00E8F8FFu, 0x00B8E8FFu, 0x00FFF2D8u, 0x00C4F0FFu, 0x00D8D8FFu,
            0x00A8E4FFu, 0x00E4F8FFu, 0x009CD8FFu, 0x00C8EEFFu,
        };
        const float pd = 12.0f;
        const float cx = eye[0] + fx * pd, cy = eye[1] + fy * pd, cz = eye[2] + fz * pd;
        const float sx_p = eye[0] + sdx * (pd / std::max(0.25f, sdot));
        const float sy_p = eye[1] + sdy * (pd / std::max(0.25f, sdot));
        const float sz_p = eye[2] + sdz * (pd / std::max(0.25f, sdot));
        for (uint32_t fi = 0; fi < 9u; ++fi) {
          if (flare_k <= 0.02f) {
            WriteParticleQuad(base, g_gl_sun_flare_vb_addr, 3u + fi, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
            continue;
          }
          const float tt = kGlFlareT[fi];
          const float px = cx + (sx_p - cx) * tt;
          const float py = cy + (sy_p - cy) * tt;
          const float pz = cz + (sz_p - cz) * tt;
          const float fsz = kGlFlareSz[fi] * (0.72f + 0.42f * flare_k);
          const uint32_t fa = static_cast<uint32_t>(std::clamp(flare_k * 102.0f, 0.0f, 118.0f));
          WriteParticleQuad(base, g_gl_sun_flare_vb_addr, 3u + fi, px, py, pz,
                            rx * fsz, ry * fsz, rz * fsz, ux * fsz, uy * fsz, uz * fsz,
                            (fa << 24) | kGlFlareCol[fi]);
        }
      } else {
        for (uint32_t q = 1u; q < 12u; ++q) {
          WriteParticleQuad(base, g_gl_sun_flare_vb_addr, q, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        }
      }
    } else {
      for (uint32_t q = 1u; q < 12u; ++q) {
        WriteParticleQuad(base, g_gl_sun_flare_vb_addr, q, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
      }
    }
  }

  // 2c. New Zack Island view-dependent sun glare & 14-element tropical lens flare chain (after DOA2U 0x169F30/0x16A250)
  if (g_active_stage_kind == 2u && (g_bc_sun_glare_vb_addr != 0u || g_bc_lens_flare_vb_addr != 0u)) {
    // Exact DOA2U sun position (0x6ED710)
    const Point& sun = g_tables.zack_island->sun;
    float sdx = sun[0] - eye[0];
    float sdy = sun[1] - eye[1];
    float sdz = sun[2] - eye[2];
    const float slen = std::sqrt(sdx * sdx + sdy * sdy + sdz * sdz);
    if (slen > 1e-4f) { sdx /= slen; sdy /= slen; sdz /= slen; }
    const float sdot = sdx * fx + sdy * fy + sdz * fz;
    const float glow_k = (sdot > 0.0f) ? (sdot * sdot) : 0.0f;
    // DOA2U starts the chain at a fixed angle to the sun; this one is ours and a little wider
    const float flare_k = (sdot > 0.72f) ? std::clamp((sdot - 0.72f) / 0.28f, 0.0f, 1.0f) : 0.0f;

    if (g_bc_sun_glare_vb_addr != 0u && IsGuestRwMapped(g_bc_sun_glare_vb_addr, 4u * 4u * 20u)) {
      if (glow_k > 0.04f) {
        const float dist = 120.0f;
        const float gx = eye[0] + sdx * dist;
        const float gy = eye[1] + sdy * dist;
        const float gz = eye[2] + sdz * dist;
        const float sz0 = 14.0f + 16.0f * glow_k;
        const uint32_t a0 = static_cast<uint32_t>(std::clamp(glow_k * glow_k * 165.0f, 0.0f, 175.0f));
        WriteParticleQuad(base, g_bc_sun_glare_vb_addr, 1u, gx, gy, gz,
                          rx * sz0, ry * sz0, rz * sz0, ux * sz0, uy * sz0, uz * sz0,
                          (a0 << 24) | 0x00FFF2C8u);
        // Horizontal sun-glint water column flare (DOA2U 0x16A250 stretch along sun azimuth)
        const float sz_w = 24.0f + 14.0f * flare_k;
        const float sz_h = 3.5f + 4.0f * flare_k;
        const uint32_t a1 = static_cast<uint32_t>(std::clamp(flare_k * 135.0f, 0.0f, 145.0f));
        WriteParticleQuad(base, g_bc_sun_glare_vb_addr, 2u, gx, gy, gz,
                          rx * sz_w, ry * sz_w, rz * sz_w, ux * sz_h, uy * sz_h, uz * sz_h,
                          (a1 << 24) | 0x00FFE8A8u);
        WriteParticleQuad(base, g_bc_sun_glare_vb_addr, 3u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
      } else {
        for (uint32_t q = 1u; q < 4u; ++q) {
          WriteParticleQuad(base, g_bc_sun_glare_vb_addr, q, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        }
      }
    }
    if (g_bc_lens_flare_vb_addr != 0u && IsGuestRwMapped(g_bc_lens_flare_vb_addr, 14u * 4u * 20u)) {
      // 13 bokeh flare rings along the camera-axis <-> sun-axis line; their places, sizes and colours are ours
      static constexpr float kFlareT[13] = {
        0.85f, 0.62f, 0.44f, 0.28f, 0.14f, -0.08f, -0.22f, -0.38f, -0.52f, -0.68f, -0.84f, -1.02f, -1.24f
      };
      static constexpr float kFlareSz[13] = {
        0.55f, 0.34f, 0.24f, 0.42f, 0.18f, 0.28f, 0.50f, 0.22f, 0.36f, 0.64f, 0.30f, 0.48f, 0.72f
      };
      static constexpr uint32_t kFlareRgb[13] = {
        0x00FFF0C0u, 0x00C8F4FFu, 0x00FFE0B0u, 0x00D4FFE8u, 0x00FFD0E8u,
        0x00C0E8FFu, 0x00FFF4C8u, 0x00D8FFD8u, 0x00FFD8B8u, 0x00B8E4FFu,
        0x00FFE8C4u, 0x00D0F8FFu, 0x00FFE4C0u
      };
      for (uint32_t q = 1u; q < 14u; ++q) {
        if (flare_k < 0.03f) {
          WriteParticleQuad(base, g_bc_lens_flare_vb_addr, q, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        const uint32_t fi = q - 1u;
        // Project sun offset in camera view plane: sun_in_plane = sun_dir - sdot * cam_fwd
        const float px = sdx - sdot * fx;
        const float py = sdy - sdot * fy;
        const float pz = sdz - sdot * fz;
        const float dist = 16.0f;
        const float ft = kFlareT[fi];
        const float qx = eye[0] + (fx + px * ft) * dist;
        const float qy = eye[1] + (fy + py * ft) * dist;
        const float qz = eye[2] + (fz + pz * ft) * dist;
        const float sz = kFlareSz[fi] * (0.75f + 0.55f * flare_k);
        const uint32_t a8 = static_cast<uint32_t>(std::clamp(flare_k * 88.0f, 0.0f, 96.0f));
        WriteParticleQuad(base, g_bc_lens_flare_vb_addr, q, qx, qy, qz,
                          rx * sz, ry * sz, rz * sz, ux * sz, uy * sz, uz * sz,
                          (a8 << 24) | kFlareRgb[fi]);
      }
    }
  }

  // 3. New Zack Island multi-axis 3D ocean wave grid simulation (obj[279], obj[280]),
  //    lapping shoreline surf foam (tex 7, 8, 9), drifting sky/cloud reflection (tex 15),
  //    and DOA2U 0x167EC0 wind-billowing catamaran sails (obj[265])!
  for (size_t wi = 0; !resim && wi < g_bc_water.size(); ++wi) {
    const DynWaterSlot& ws = g_bc_water[wi];
    if (ws.vb_addr == 0u || ws.base_verts.empty()) continue;
    if (!IsGuestRwMapped(ws.vb_addr, ws.n_verts * 20u)) continue;

    const bool is_ocean_a = (wi == 0u);
    const bool is_ocean_b = (wi == 1u);
    const bool is_cloud_r = (wi == 5u);
    const float du = is_ocean_a ? std::fmod(t * 0.11f, 1.0f)
                   : is_ocean_b ? -std::fmod(t * 0.085f, 1.0f)
                   : is_cloud_r ? std::fmod(t * 0.014f, 1.0f)
                                : std::fmod(t * 0.055f, 1.0f);
    const float dv = is_ocean_a ? std::fmod(t * 0.07f, 1.0f)
                   : is_ocean_b ? std::fmod(t * 0.095f, 1.0f)
                   : is_cloud_r ? std::fmod(t * 0.009f, 1.0f)
                                : (0.26f * std::sin(t * 1.25f));

    for (size_t k = 0; k < ws.base_verts.size(); ++k) {
      const DynWaterVert& bv = ws.base_verts[k];
      const uint32_t vo = ws.vb_addr + static_cast<uint32_t>(k + 1u) * 20u;
      float py = bv.y;
      float a_scale = 1.0f;
      if (is_ocean_a) {
        // Multi-axis traveling ocean swell + chop (attenuated near combat sandbar to keep waterline crisp!)
        const float r_shore = std::clamp((std::sqrt(bv.x * bv.x + bv.z * bv.z) - 18.0f) / 30.0f, 0.08f, 1.0f);
        const float w1 = std::sin(bv.x * 0.12f + bv.z * 0.09f + t * 2.15f);
        const float w2 = std::sin(bv.x * 0.05f - bv.z * 0.14f + t * 1.55f);
        py = bv.y + (0.045f * w1 + 0.025f * w2) * r_shore;
        a_scale = 0.72f + 0.28f * (0.6f * w1 + 0.4f * w2);
      } else if (is_ocean_b) {
        const float r_shore = std::clamp((std::sqrt(bv.x * bv.x + bv.z * bv.z) - 18.0f) / 30.0f, 0.08f, 1.0f);
        const float w1 = std::cos(bv.x * 0.10f - bv.z * 0.12f + t * 1.85f);
        const float w2 = std::sin(bv.x * 0.08f + bv.z * 0.07f - t * 1.40f);
        py = bv.y + (0.040f * w1 + 0.022f * w2) * r_shore;
        a_scale = 0.70f + 0.30f * (0.6f * w1 + 0.4f * w2);
      } else if (is_cloud_r) {
        py = bv.y + 0.0040f * std::sin(bv.x * 0.03f + bv.z * 0.025f + t * 0.95f);
        a_scale = 0.80f + 0.20f * std::sin(bv.x * 0.02f - bv.z * 0.02f + t * 0.85f);
      } else {
        py = bv.y + 0.0025f * std::sin(t * 1.25f + bv.x * 0.15f);
        a_scale = 0.62f + 0.38f * (0.5f + 0.5f * std::sin(t * 1.25f + bv.z * 0.08f));
      }
      const uint32_t base_a = (bv.col >> 24) & 0xFFu;
      const uint32_t new_a = static_cast<uint32_t>(std::clamp(static_cast<float>(base_a) * a_scale, 0.0f, 255.0f));
      const uint32_t new_col = (new_a << 24) | (bv.col & 0x00FFFFFFu);
      StoreBeFloat(base, vo + 4u, py);
      StoreBe32(base, vo + 12u, new_col);
      StoreBe16(base, vo + 16u, FloatToHalf(bv.u + du));
      StoreBe16(base, vo + 18u, FloatToHalf(bv.v + dv));
    }
  }
  // 3b. Real-time wind-billowing catamaran sails (obj[265], DOA2U 0x167EC0 / 0x6EDD10 gust envelope!)
  if (!resim && g_bc_sails.vb_addr != 0u && !g_bc_sails.base_verts.empty() &&
      IsGuestRwMapped(g_bc_sails.vb_addr, g_bc_sails.n_verts * 20u)) {
    if (!sim_paused) {
      if (g_bc_sail_gust <= 1.01f && g_bc_sail_gust_timer <= 0 && ((g_particle_frame % 90u) == 0u)) {
        g_bc_sail_gust_timer = 55 + static_cast<int32_t>(g_particle_frame & 31u);
      }
      if (g_bc_sail_gust_timer > 0) {
        --g_bc_sail_gust_timer;
        g_bc_sail_gust = std::min(2.6f, g_bc_sail_gust + 0.045f);
      } else {
        g_bc_sail_gust = std::max(1.0f, g_bc_sail_gust - 0.020f);
      }
    }
    for (size_t k = 0; k < g_bc_sails.base_verts.size(); ++k) {
      const BcSailVert& bv = g_bc_sails.base_verts[k];
      const uint32_t vo = g_bc_sails.vb_addr + static_cast<uint32_t>(k + 1u) * 20u;
      const float ph = t * 3.4f + bv.flex * 4.2f + bv.y * 0.65f + static_cast<float>(bv.sail_idx) * 1.9f;
      const float amp = (0.075f + 0.065f * (g_bc_sail_gust - 1.0f)) * bv.flex;
      const float sway = std::sin(ph) * amp + 0.025f * bv.flex * std::cos(ph * 2.1f);
      StoreBeFloat(base, vo + 0u, bv.x + sway * 0.85f);
      StoreBeFloat(base, vo + 4u, bv.y + std::cos(ph) * amp * 0.18f);
      StoreBeFloat(base, vo + 8u, bv.z + sway * 0.55f);
    }
  }

  // 4. New Zack Island 20 soaring & real DOA2U 3-pose morph-target seagulls (obj[165/176/184], DOA2U 0x1678D0!)
  if (!resim && g_gulls_vb_addr != 0u && g_bc_gull_verts > 0u &&
      g_gull_up.size() == g_bc_gull_verts && g_gull_mid.size() == g_bc_gull_verts && g_gull_down.size() == g_bc_gull_verts &&
      IsGuestRwMapped(g_gulls_vb_addr, (1u + kBcGullCount * g_bc_gull_verts) * 20u)) {
    struct GullOrbit {
      float cx, cz, rx, rz, base_y, omega, phase, scale, flap_hz;
    };
    // The circles are ours; DOA2U's two flocks (0x6ED658) fly wider ones.
    static constexpr GullOrbit kOrbits[kBcGullCount] = {
      {  0.0f,  12.0f, 18.0f, 15.0f,  5.2f,  0.34f, 0.20f, 0.52f, 5.8f },
      { -4.0f,  18.0f, 22.0f, 17.0f,  6.4f, -0.29f, 1.35f, 0.50f, 6.4f },
      {  6.0f,  16.0f, 25.0f, 20.0f,  7.6f,  0.26f, 2.45f, 0.54f, 5.5f },
      {  0.0f,  -4.0f, 21.0f, 19.0f,  5.8f,  0.31f, 3.60f, 0.50f, 6.1f },
      { -8.0f,   8.0f, 27.0f, 22.0f,  8.2f, -0.25f, 4.70f, 0.55f, 5.3f },
      { 10.0f,   4.0f, 24.0f, 20.0f,  6.9f,  0.28f, 5.55f, 0.48f, 6.6f },
      {  0.0f,  24.0f, 30.0f, 18.0f,  8.8f, -0.22f, 0.85f, 0.56f, 5.2f },
      { -5.0f, -14.0f, 26.0f, 18.0f,  6.6f,  0.27f, 2.05f, 0.52f, 6.0f },
      {  4.0f,  10.0f, 33.0f, 26.0f,  9.4f,  0.21f, 3.15f, 0.58f, 5.0f },
      { -2.0f,   6.0f, 19.0f, 16.0f,  4.8f, -0.33f, 4.25f, 0.46f, 6.5f },
      { 18.0f,  26.0f, 28.0f, 22.0f, 10.2f,  0.23f, 0.55f, 0.54f, 5.4f },
      {-20.0f,  22.0f, 31.0f, 24.0f, 11.0f, -0.20f, 1.85f, 0.56f, 5.1f },
      { 26.0f,  -8.0f, 24.0f, 20.0f,  8.6f,  0.25f, 2.90f, 0.50f, 5.9f },
      {-24.0f, -10.0f, 26.0f, 19.0f,  9.2f, -0.24f, 4.05f, 0.52f, 5.6f },
      {  8.0f,  36.0f, 36.0f, 22.0f, 12.2f,  0.19f, 5.15f, 0.58f, 4.9f },
      {-12.0f,  32.0f, 34.0f, 25.0f, 11.6f, -0.21f, 0.95f, 0.55f, 5.3f },
      { 16.0f,   8.0f, 22.0f, 18.0f,  7.4f,  0.29f, 2.25f, 0.49f, 6.2f },
      {-16.0f,  14.0f, 25.0f, 21.0f,  7.9f, -0.27f, 3.40f, 0.51f, 5.7f },
      {  2.0f, -24.0f, 32.0f, 20.0f, 10.4f,  0.22f, 4.55f, 0.56f, 5.2f },
      { -6.0f,  18.0f, 38.0f, 28.0f, 13.0f, -0.18f, 5.80f, 0.60f, 4.8f },
    };

    for (uint32_t gi = 0; gi < kBcGullCount; ++gi) {
      const GullOrbit& o = kOrbits[gi];
      const float ang = o.phase + o.omega * t;
      const float ca = std::cos(ang);
      const float sa = std::sin(ang);
      const float gx = o.cx + o.rx * ca;
      const float gz = o.cz + o.rz * sa;
      const float gy = o.base_y + 0.55f * std::sin(ang * 2.0f + static_cast<float>(gi));

      const float vx = -o.rx * o.omega * sa;
      const float vz =  o.rz * o.omega * ca;
      const float vlen = std::sqrt(vx * vx + vz * vz);
      const float fwd_x = (vlen > 1e-4f) ? (vx / vlen) : 0.0f;
      const float fwd_z = (vlen > 1e-4f) ? (vz / vlen) : 1.0f;
      const float r0_x =  fwd_z;
      const float r0_z = -fwd_x;
      const float bank = (o.omega > 0.0f ? 0.24f : -0.24f) + 0.08f * std::sin(t * 1.1f + o.phase);
      const float cb = std::cos(bank);
      const float sb = std::sin(bank);
      const float r_x = r0_x * cb, r_y = sb,  r_z = r0_z * cb;
      const float u_x = -r0_x * sb, u_y = cb, u_z = -r0_z * sb;

      // Exact DOA2U 3-keyframe wingbeat morphing (glide in LEVEL, flap smoothly UP <-> LEVEL <-> DOWN)
      const float flap_env = 0.28f + 0.72f * std::max(0.0f, std::sin(t * 0.72f + static_cast<float>(gi) * 1.37f));
      const float flap = std::clamp(std::sin(t * o.flap_hz + static_cast<float>(gi) * 2.13f) * flap_env, -1.0f, 1.0f);
      const std::vector<DynGullVert>& target_pose = (flap >= 0.0f) ? g_gull_up : g_gull_down;
      const float w = std::fabs(flap);

      const uint32_t base_v = 1u + gi * g_bc_gull_verts;
      for (uint32_t vi = 0; vi < g_bc_gull_verts; ++vi) {
        const DynGullVert& vm = g_gull_mid[vi];
        const DynGullVert& vt = target_pose[vi];
        const float lx = (vm.x + (vt.x - vm.x) * w) * o.scale;
        const float ly = (vm.y + (vt.y - vm.y) * w) * o.scale;
        const float lz = (vm.z + (vt.z - vm.z) * w) * o.scale;

        const float wx = gx + r_x * lx + u_x * ly + fwd_x * lz;
        const float wy = gy + r_y * lx + u_y * ly;
        const float wz = gz + r_z * lx + u_z * ly + fwd_z * lz;

        const uint32_t vo = g_gulls_vb_addr + (base_v + vi) * 20u;
        StoreBeFloat(base, vo + 0u, wx);
        StoreBeFloat(base, vo + 4u, wy);
        StoreBeFloat(base, vo + 8u, wz);
      }
    }
  }

  // 5. New Zack Island real-time tropical wind-swaying hero palm fronds + trunk impact shake & canopy coconut drops (DOA2U 0x16B2E0 / 0x169310)!
  if (g_active_stage_kind == 2u) {
    const auto& trunks = g_tables.zack_island->palm_trunks;
    for (uint32_t p = 0; p < 6u; ++p) {
      g_bc_palm_shake[p] = std::max(0.0f, g_bc_palm_shake[p] - dt * 1.15f);
      g_bc_palm_shake_cd[p] = std::max(0.0f, g_bc_palm_shake_cd[p] - dt);
      if (in_fight && g_round_active_frames > 15u && g_bc_palm_shake_cd[p] <= 0.0f) {
        for (uint32_t fi = 0; fi < 2u; ++fi) {
          if (!fvalid[fi]) continue;
          const float dx = fpos[fi][0] - trunks[p][0];
          const float dz = fpos[fi][2] - trunks[p][2];
          if (dx * dx + dz * dz < 1.55f * 1.55f && (fbeing_hit[fi] || fspd[fi] > 2.2f)) {
            g_bc_palm_shake[p] = 1.0f;
            g_bc_palm_shake_cd[p] = 1.10f;
            PlayCustomStageSfx(CustomSfxId::kBcPalmShake, 0.55f);
            // Shake one of this palm's coconuts loose; the next hit drops the next (DOA2U 0x169310)
            for (uint32_t ci = 0; ci < kBcCoconutCount; ++ci) {
              BcCoconutBody& c = g_coconuts[ci];
              if (c.held_palm == static_cast<int8_t>(p)) {
                c.held_palm = -1;
                c.vx = (dx >= 0.0f ? 0.55f : -0.55f) + 0.35f * std::sin(t + static_cast<float>(ci));
                c.vz = (dz >= 0.0f ? 0.55f : -0.55f) + 0.35f * std::cos(t + static_cast<float>(ci));
                c.vy = -0.35f;
                c.avx = 4.2f; c.avy = 2.8f; c.avz = -3.6f;
                c.kick_cd = 0.35f;
                break;
              }
            }
            break;
          }
        }
      }
    }
  }
  for (size_t pi = 0; !resim && pi < g_bc_palms.size(); ++pi) {
    const DynPalmSlot& ps = g_bc_palms[pi];
    if (ps.vb_addr == 0u || ps.base_verts.empty()) continue;
    if (!IsGuestRwMapped(ps.vb_addr, ps.n_verts * 20u)) continue;

    // Trade-wind primary gust + trunk-impact vigorous canopy shake per hero palm
    float gust_x[6], gust_y[6], gust_z[6];
    bool hidden[6];
    for (uint32_t p = 0; p < 6u; ++p) {
      const float ph = static_cast<float>(p) * 1.15f;
      const float gust = 0.65f + 0.35f * std::sin(t * 0.55f + ph);
      const float shk = g_bc_palm_shake[p];
      const float shk_x = shk * 0.36f * std::sin(t * 22.0f + ph);
      const float shk_z = shk * 0.30f * std::cos(t * 19.5f + ph);
      const float shk_y = shk * 0.18f * std::sin(t * 26.0f + ph);
      gust_x[p] = gust * (0.14f * std::sin(t * 1.65f + ph) + 0.04f * std::sin(t * 3.4f + ph * 2.1f)) + shk_x;
      gust_z[p] = gust * (0.11f * std::cos(t * 1.42f + ph * 0.8f) + 0.03f * std::cos(t * 3.1f + ph)) + shk_z;
      gust_y[p] = gust * (0.07f * std::sin(t * 2.10f + ph * 1.3f)) + shk_y;
      hidden[p] = (g_fade_active && p < g_fade_groups.size() && g_fade_groups[p].alpha < 0.35f);
    }
    for (size_t k = 0; k < ps.base_verts.size(); ++k) {
      const DynPalmVert& bv = ps.base_verts[k];
      const uint32_t vo = ps.vb_addr + static_cast<uint32_t>(k + 1u) * 20u;
      if (hidden[bv.palm_idx]) {
        StoreBeFloat(base, vo + 4u, -500.0f);
        continue;
      }
      const float w = bv.bend_w;
      const float flutter = 0.025f * w * std::sin(t * 4.2f + bv.x * 0.9f + bv.z * 0.7f);
      StoreBeFloat(base, vo + 0u, bv.x + gust_x[bv.palm_idx] * w + flutter);
      StoreBeFloat(base, vo + 4u, bv.y + gust_y[bv.palm_idx] * w + flutter * 0.6f);
      StoreBeFloat(base, vo + 8u, bv.z + gust_z[bv.palm_idx] * w);
    }
  }

  // 6. New Zack Island 12 kickable rolling/bouncing beach coconuts (obj[216])
  if (g_coconuts_vb_addr != 0u && g_coconuts_unit_nv > 0u && !g_coconut_template.empty() &&
      IsGuestRwMapped(g_coconuts_vb_addr, (1u + kBcCoconutCount * g_coconuts_unit_nv) * 20u)) {
    if (!g_coconuts_inited) InitBcCoconuts();
    for (uint32_t ci = 0; ci < kBcCoconutCount; ++ci) {
      BcCoconutBody& c = g_coconuts[ci];
      c.kick_cd = std::max(0.0f, c.kick_cd - dt);
      if (c.held_palm >= 0 && c.held_palm < 6) {
        // Perched up in hero palm canopy, swaying gently with the crown until shaken loose!
        const uint32_t hp = static_cast<uint32_t>(c.held_palm);
        const float ph = static_cast<float>(hp) * 1.15f;
        const float sway_x = 0.06f * std::sin(t * 1.65f + ph);
        const float sway_z = 0.05f * std::cos(t * 1.42f + ph);
        const uint32_t base_v = 1u + ci * g_coconuts_unit_nv;
        if (!resim) {
          for (uint32_t vi = 0; vi < g_coconuts_unit_nv; ++vi) {
            const DynPropVert& tv = g_coconut_template[vi];
            const uint32_t vo = g_coconuts_vb_addr + (base_v + vi) * 20u;
            StoreBeFloat(base, vo + 0u, c.x + sway_x + tv.x);
            StoreBeFloat(base, vo + 4u, c.y + tv.y);
            StoreBeFloat(base, vo + 8u, c.z + sway_z + tv.z);
          }
        }
        continue;
      }
      if (in_fight && c.kick_cd <= 0.0f) {
        for (uint32_t p = 0; p < 2u; ++p) {
          if (!fvalid[p]) continue;
          const float dx = c.x - fpos[p][0];
          const float dz = c.z - fpos[p][2];
          const float d2 = dx * dx + dz * dz;
          if (d2 < 0.85f * 0.85f && (fspd[p] > 0.45f || d2 < 0.55f * 0.55f)) {
            const float d = std::max(0.10f, std::sqrt(d2));
            const float nx = dx / d, nz = dz / d;
            const float kick = std::clamp(2.8f + fspd[p] * 0.85f, 3.0f, 6.8f);
            c.vx = nx * kick + fvel[p][0] * 0.45f;
            c.vz = nz * kick + fvel[p][2] * 0.45f;
            c.vy = std::clamp(1.6f + fspd[p] * 0.35f, 1.8f, 3.4f);
            c.avx =  nz * kick * 2.4f;
            c.avz = -nx * kick * 2.4f;
            c.avy = ((ci & 1u) ? 3.0f : -3.0f);
            c.kick_cd = 0.25f;
            PlayCustomStageSfx(CustomSfxId::kBcCocoKick, 0.42f);
            if (BcSandFloorY(c.x, c.z) < kBcWaterSurfaceY + 0.05f) {
              SpawnWaterSplash(c.x, c.y, c.z, 0.85f);
            }
            break;
          }
        }
      }
      // Integrate rolling / bouncing physics
      c.vy -= 9.8f * dt;
      c.x += c.vx * dt;
      c.y += c.vy * dt;
      c.z += c.vz * dt;
      // Keep inside playable beach ring
      const float r = std::sqrt(c.x * c.x + c.z * c.z);
      if (r > 38.0f) {
        const float nx = c.x / r, nz = c.z / r;
        c.x = nx * 38.0f;
        c.z = nz * 38.0f;
        c.vx = -c.vx * 0.5f;
        c.vz = -c.vz * 0.5f;
      }
      c.rx += c.avx * dt;
      c.ry += c.avy * dt;
      c.rz += c.avz * dt;

      // Rotate all coconut vertices once so we know its EXACT rotated lowest point (min_oy)
      // and rest it flush/nestled 1.2cm into the true sandbar mesh at ANY orientation!
      float ox_buf[512], oy_buf[512], oz_buf[512];
      const uint32_t unv = std::min<uint32_t>(g_coconuts_unit_nv, 512u);
      float min_oy = 0.0f;
      for (uint32_t vi = 0; vi < unv; ++vi) {
        const DynPropVert& tv = g_coconut_template[vi];
        RotateEulerXYZ(tv.x, tv.y, tv.z, c.rx, c.ry, c.rz, ox_buf[vi], oy_buf[vi], oz_buf[vi]);
        if (vi == 0u || oy_buf[vi] < min_oy) min_oy = oy_buf[vi];
      }
      const float sand_y = BcSandFloorY(c.x, c.z);
      const float fy_c = sand_y - min_oy - 0.012f;
      const bool on_ground = (c.y <= fy_c) || (std::abs(c.vy) < 0.01f && c.y <= fy_c + 0.06f);
      if (on_ground) {
        c.y = fy_c;
        if (c.vy < -0.55f) {
          const float b_vol = std::clamp(-c.vy * 0.14f, 0.22f, 0.75f);
          PlayCustomStageSfx(CustomSfxId::kBcCocoBounce, b_vol);
          c.vy = -c.vy * 0.45f;
          c.vx *= 0.82f;
          c.vz *= 0.82f;
          if (sand_y < kBcWaterSurfaceY + 0.05f) SpawnWaterSplash(c.x, c.y, c.z, 0.70f);
        } else {
          c.vy = 0.0f;
          c.vx *= 0.94f;
          c.vz *= 0.94f;
          const float hspd = std::sqrt(c.vx * c.vx + c.vz * c.vz);
          if (hspd < 0.12f) {
            c.vx = c.vz = 0.0f;
            c.avx *= 0.80f;
            c.avz *= 0.80f;
            c.avy *= 0.85f;
            // Settle naturally onto its broad side so it never freezes standing on its tip
            c.rx *= 0.90f;
            c.rz *= 0.90f;
          } else {
            c.avx =  c.vz * 4.5f;
            c.avz = -c.vx * 4.5f;
            c.avy *= 0.92f;
          }
        }
      }

      const uint32_t base_v = 1u + ci * g_coconuts_unit_nv;
      if (!resim) {
        for (uint32_t vi = 0; vi < unv; ++vi) {
          const uint32_t vo = g_coconuts_vb_addr + (base_v + vi) * 20u;
          StoreBeFloat(base, vo + 0u, c.x + ox_buf[vi]);
          StoreBeFloat(base, vo + 4u, c.y + oy_buf[vi]);
          StoreBeFloat(base, vo + 8u, c.z + oz_buf[vi]);
        }
      }
    }
  }

  // 7. New Zack Island 4 kickable & shoreline-bobbing yellow rubber ducks (obj[0]: body tex 126 + eyes tex 127 + beak tex 128)
  if (g_crabs_vb_addr != 0u && g_crabs_unit_nv > 0u && !g_crab_template.empty() &&
      IsGuestRwMapped(g_crabs_vb_addr, (1u + kBcCrabCount * g_crabs_unit_nv) * 20u)) {
    if (!g_crabs_inited) InitBcCrabs();
    const bool has_eyes = (g_duck_eyes_vb_addr != 0u && g_duck_eyes_unit_nv > 0u &&
                           g_duck_eyes_template.size() == g_duck_eyes_unit_nv &&
                           IsGuestRwMapped(g_duck_eyes_vb_addr, (1u + kBcCrabCount * g_duck_eyes_unit_nv) * 20u));
    const bool has_beak = (g_duck_beak_vb_addr != 0u && g_duck_beak_unit_nv > 0u &&
                           g_duck_beak_template.size() == g_duck_beak_unit_nv &&
                           IsGuestRwMapped(g_duck_beak_vb_addr, (1u + kBcCrabCount * g_duck_beak_unit_nv) * 20u));
    for (uint32_t ci = 0; ci < kBcCrabCount; ++ci) {
      BcDuckBody& dk = g_crabs[ci];
      dk.kick_cd = std::max(0.0f, dk.kick_cd - dt);
      if (in_fight && g_round_active_frames > 15u && dk.kick_cd <= 0.0f) {
        for (uint32_t p = 0; p < 2u; ++p) {
          if (!fvalid[p]) continue;
          const float dx = dk.x - fpos[p][0];
          const float dz = dk.z - fpos[p][2];
          const float d2 = dx * dx + dz * dz;
          if (d2 < 0.90f * 0.90f && (fspd[p] > 0.45f || d2 < 0.55f * 0.55f)) {
            const float d = std::max(0.10f, std::sqrt(d2));
            const float nx = dx / d, nz = dz / d;
            const float kick = std::clamp(3.0f + fspd[p] * 0.95f, 3.2f, 7.2f);
            dk.vx = nx * kick + fvel[p][0] * 0.45f;
            dk.vz = nz * kick + fvel[p][2] * 0.45f;
            dk.vy = std::clamp(2.2f + fspd[p] * 0.40f, 2.2f, 4.2f);
            dk.avx = nz * 5.0f;
            dk.avz = -nx * 5.0f;
            dk.avy = ((ci & 1u) ? 7.0f : -7.0f);
            dk.kick_cd = 0.25f;
            if (BcSandFloorY(dk.x, dk.z) < kBcWaterSurfaceY + 0.05f) {
              SpawnWaterSplash(dk.x, dk.y, dk.z, 0.90f);
            }
            break;
          }
        }
      }
      dk.vy -= 9.8f * dt;
      dk.x = std::clamp(dk.x + dk.vx * dt, -20.0f, 20.0f);
      dk.y += dk.vy * dt;
      dk.z = std::clamp(dk.z + dk.vz * dt, -16.0f, 20.0f);
      const float sand_y = BcSandFloorY(dk.x, dk.z);
      const bool in_water = (sand_y < kBcWaterSurfaceY + 0.045f);
      // Local duck bottom (scale=1.12) is y=-0.0505m -> +0.042m nestles 8mm into soft sand; floats on lagoon water
      const float sand_rest_y = sand_y + 0.042f;
      const float fy_d = in_water ? std::max(sand_rest_y, kBcWaterSurfaceY + 0.018f) : sand_rest_y;
      if (dk.y <= fy_d || (std::abs(dk.vy) < 0.01f && dk.y <= fy_d + 0.06f)) {
        dk.y = fy_d;
        if (dk.vy < -0.60f) {
          dk.vy = -dk.vy * 0.52f;
          dk.vx *= 0.78f;
          dk.vz *= 0.78f;
          if (in_water) SpawnWaterSplash(dk.x, dk.y, dk.z, 0.80f);
        } else {
          dk.vy = 0.0f;
          dk.vx *= 0.92f;
          dk.vz *= 0.92f;
          // Right upright gently after tumbling
          dk.rx *= 0.85f;
          dk.rz *= 0.85f;
          dk.avx *= 0.80f;
          dk.avz *= 0.80f;
          dk.avy *= 0.88f;
        }
      }
      dk.rx += dk.avx * dt;
      dk.yaw += dk.avy * dt;
      dk.rz += dk.avz * dt;
      // Gentle wave bobbing when floating in shallow lagoon water!
      const float bob_y = (in_water && dk.vy == 0.0f) ? (0.018f * std::sin(t * 2.4f + dk.phase)) : 0.0f;
      const float bob_r = (in_water && dk.vy == 0.0f) ? (0.09f * std::cos(t * 2.1f + dk.phase)) : 0.0f;
      const float wy = dk.y + bob_y;
      const float wrz = dk.rz + bob_r;

      auto write_duck_part = [&](uint32_t vb_addr, uint32_t unv, const std::vector<DynPropVert>& tmpl) {
        const uint32_t base_v = 1u + ci * unv;
        for (uint32_t vi = 0; vi < unv; ++vi) {
          const DynPropVert& tv = tmpl[vi];
          float ox, oy, oz;
          RotateEulerXYZ(tv.x, tv.y, tv.z, dk.rx, dk.yaw, wrz, ox, oy, oz);
          const uint32_t vo = vb_addr + (base_v + vi) * 20u;
          StoreBeFloat(base, vo + 0u, dk.x + ox);
          StoreBeFloat(base, vo + 4u, wy + oy);
          StoreBeFloat(base, vo + 8u, dk.z + oz);
        }
      };
      if (!resim) {
        write_duck_part(g_crabs_vb_addr, g_crabs_unit_nv, g_crab_template);
        if (has_eyes) write_duck_part(g_duck_eyes_vb_addr, g_duck_eyes_unit_nv, g_duck_eyes_template);
        if (has_beak) write_duck_part(g_duck_beak_vb_addr, g_duck_beak_unit_nv, g_duck_beak_template);
      }
    }
  }

  // 8. New Zack Island dual water-splash pools (Pool A: 192 droplets tex 33; Pool B: 96 ripple rings tex 104)
  //    AND real-time 3D deformable beach sand footprints & knockdown craters (obj[266], DOA2U 0x1673A0!)
  if (g_active_stage_kind == 2u && in_fight) {
    struct SandStamp { float x, y, z, r, max_dep; };
    SandStamp s_stamps[24];
    uint32_t n_sstamps = 0u;
    for (uint32_t p = 0; p < 2u; ++p) {
      if (!fvalid[p]) continue;
      auto& tr = g_fighter_track[p];
      const bool in_water = (fpos[p][1] <= 0.16f);
      if (in_water && tr.splash_cd <= 0.0f) {
        const bool landed = (tr.valid && (tr.prev_y - fpos[p][1]) > 0.18f);
        if (landed) {
          SpawnWaterSplash(fpos[p][0], fpos[p][1], fpos[p][2], 1.45f);
          tr.splash_cd = 0.18f;
        } else if (fspd[p] > 1.35f) {
          SpawnWaterSplash(fpos[p][0], fpos[p][1], fpos[p][2], std::clamp(fspd[p] * 0.28f, 0.55f, 0.90f));
          tr.splash_cd = 0.14f;
        }
      }
      // On dry/wet beach sand (y > 0.14m): deform 3D sand mesh + stamp sand footprints & knockdown craters!
      if (!in_water && g_round_active_frames > 14u) {
        if (g_bc_sand_floor_count > 0u) {
          const uint32_t bone_base = 0x8302F090u + p * 2048u;
          bool any_bone = false;
          for (uint32_t b = 0; b < 32u && n_sstamps < 24u; ++b) {
            const uint32_t bo = bone_base + b * 64u + 0x30u;
            const float bx = LoadBeFloat(base, bo + 0u);
            const float by = LoadBeFloat(base, bo + 4u);
            const float bz = LoadBeFloat(base, bo + 8u);
            if (!std::isfinite(bx) || !std::isfinite(by) || !std::isfinite(bz)) continue;
            const float rdx = bx - fpos[p][0], rdy = by - fpos[p][1], rdz = bz - fpos[p][2];
            if (rdx * rdx + rdz * rdz > 2.25f || rdy < -0.35f || rdy > 0.24f) continue;
            bool dup = false;
            for (uint32_t s = 0; s < n_sstamps; ++s) {
              const float sdx = bx - s_stamps[s].x, sdz = bz - s_stamps[s].z;
              if (sdx * sdx + sdz * sdz < 0.016f) { dup = true; break; }
            }
            if (!dup) {
              s_stamps[n_sstamps++] = SandStamp{bx, by, bz, 0.26f, 0.055f};
              any_bone = true;
            }
          }
          if (!any_bone && n_sstamps < 24u) {
            s_stamps[n_sstamps++] = SandStamp{fpos[p][0], fpos[p][1], fpos[p][2], 0.28f, 0.055f};
          }
        }
        if (tr.valid) {
          const float step_dx = fpos[p][0] - tr.last_step_x;
          const float step_dz = fpos[p][2] - tr.last_step_z;
          const float step_d = std::sqrt(step_dx * step_dx + step_dz * step_dz);
          const bool heavy_land = ((tr.prev_y - fpos[p][1]) > 0.26f && fpos[p][1] < 0.95f);
          if (heavy_land) {
            StampBcSandPrint(fpos[p][0], fpos[p][1], fpos[p][2], step_dx, step_dz, 0.56f, 0.68f);
            if (n_sstamps < 24u) {
              s_stamps[n_sstamps++] = SandStamp{fpos[p][0], fpos[p][1], fpos[p][2], 0.54f, 0.078f};
            }
            tr.last_step_x = fpos[p][0];
            tr.last_step_z = fpos[p][2];
          } else if (step_d >= 0.42f && step_d < 2.8f && std::fabs(fvel[p][1]) < 1.8f) {
            const float inv = 1.0f / step_d;
            const float sx = step_dx * inv, sz = step_dz * inv;
            const float side = tr.left_foot ? 0.14f : -0.14f;
            tr.left_foot = !tr.left_foot;
            StampBcSandPrint(fpos[p][0] + sz * side, fpos[p][1], fpos[p][2] - sx * side, sx, sz, 0.15f, 0.26f);
            tr.last_step_x = fpos[p][0];
            tr.last_step_z = fpos[p][2];
          }
        }
      }
    }
    // Apply 3D beach sand vertex deformation across bound obj[266] chunks!
    if (!resim && n_sstamps > 0u && g_bc_sand_floor_count > 0u) {
      for (uint32_t ci = 0; ci < g_bc_sand_floor_count; ++ci) {
        auto& ch = g_bc_sand_floor[ci];
        if (ch.vb_addr == 0u || ch.verts.empty() || !IsGuestRwMapped(ch.vb_addr, ch.n_verts * ch.stride)) continue;
        for (auto& v : ch.verts) {
          // Keep waterline/seabed seam edges completely locked so adjacent tex 144 / obj[268] never tear open!
          const float dry_w = std::clamp((v.base_y - 0.16f) / 0.12f, 0.0f, 1.0f);
          if (dry_w <= 0.001f) continue;
          float best_d = v.depth;
          float rim_nx = 0.0f, rim_nz = 0.0f;
          for (uint32_t si = 0; si < n_sstamps; ++si) {
            const auto& st = s_stamps[si];
            const float dx = v.x - st.x;
            const float dz = v.z - st.z;
            const float r2 = st.r * st.r;
            const float d2 = dx * dx + dz * dz;
            if (d2 >= r2) continue;
            const float u = 1.0f - std::sqrt(d2 / r2);
            const float dep = st.max_dep * dry_w * u * u * (3.0f - 2.0f * u);
            if (dep > best_d) {
              best_d = dep;
              const float inv = 1.0f / std::max(0.05f, std::sqrt(d2));
              rim_nx = -dx * inv * (0.45f * u);
              rim_nz = -dz * inv * (0.45f * u);
            }
          }
          if (best_d > v.depth + 0.0015f) {
            v.depth = best_d;
            StoreBeFloat(base, v.vo + 4u, v.base_y - best_d);
            StoreBe32(base, v.vo + 12u, PackHend3n(v.nx + rim_nx, v.ny, v.nz + rim_nz));
          }
        }
      }
    }
  }
  // Pool A: vertical water spray droplets (192 quads, tex 33)
  if (g_splash_vb_addr != 0u && IsGuestRwMapped(g_splash_vb_addr, 192u * 4u * 20u)) {
    for (uint32_t i = 0; i < kBcSplashMax; ++i) {
      WaterSplashParticle& sp = g_splashes[i];
      if (!sp.active) {
        WriteParticleQuad(base, g_splash_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      sp.age += dt;
      if (sp.age >= sp.life) {
        sp.active = false;
        WriteParticleQuad(base, g_splash_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const float frac = sp.age / sp.life;
      const float sz = sp.size0 + (sp.size1 - sp.size0) * frac;
      const float alpha_f = (1.0f - frac) * (1.0f - frac) * 232.0f;
      const uint32_t argb = (static_cast<uint32_t>(std::clamp(alpha_f, 0.0f, 255.0f)) << 24) | 0x00ECFBFFu;
      sp.vy -= 9.2f * dt;
      sp.x += sp.vx * dt;
      sp.y += sp.vy * dt;
      sp.z += sp.vz * dt;
      if (sp.y < 0.06f) sp.y = 0.06f;
      WriteParticleQuad(base, g_splash_vb_addr, i + 1u, sp.x, sp.y, sp.z,
                        rx * sz, ry * sz, rz * sz,
                        ux * sz, uy * sz, uz * sz, argb);
    }
  }
  // Pool B: expanding concentric lagoon water ripple rings (96 quads, tex 104 from obj[335]!)
  if (g_bc_ripples_vb_addr != 0u && IsGuestRwMapped(g_bc_ripples_vb_addr, 96u * 4u * 20u)) {
    for (uint32_t i = 0; i < kBcRippleMax; ++i) {
      WaterSplashParticle& rp = g_bc_ripples[i];
      if (!rp.active) {
        WriteParticleQuad(base, g_bc_ripples_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      rp.age += dt;
      if (rp.age >= rp.life) {
        rp.active = false;
        WriteParticleQuad(base, g_bc_ripples_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const float frac = rp.age / rp.life;
      const float sz = rp.size0 + (rp.size1 - rp.size0) * std::sqrt(frac);
      const float alpha_f = (1.0f - frac) * (1.0f - frac) * 195.0f;
      const uint32_t argb = (static_cast<uint32_t>(std::clamp(alpha_f, 0.0f, 255.0f)) << 24) | 0x00DCF8FFu;
      WriteFlatGroundQuad(base, g_bc_ripples_vb_addr, i + 1u, rp.x, rp.y, rp.z, 0.0f, 1.0f, sz, sz, argb);
    }
  }
  // BC Beach sand footprint & knockdown crater decals (96 quads, warm shaded sand-imprint tint!)
  if (g_bc_sand_prints_vb_addr != 0u && IsGuestRwMapped(g_bc_sand_prints_vb_addr, 96u * 4u * 20u)) {
    for (uint32_t i = 0; i < kGl1FootprintMax; ++i) {
      SnowFootprint& fp = g_bc_sand_prints[i];
      if (!fp.active) {
        WriteParticleQuad(base, g_bc_sand_prints_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      fp.age += dt;
      if (fp.age >= fp.max_age) {
        fp.active = false;
        WriteParticleQuad(base, g_bc_sand_prints_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const float fade = (fp.age > fp.max_age - 3.5f) ? std::clamp((fp.max_age - fp.age) / 3.5f, 0.0f, 1.0f) : 1.0f;
      const uint32_t a8 = static_cast<uint32_t>(std::clamp(fade * 42.0f, 0.0f, 48.0f));
      WriteFlatGroundQuad(base, g_bc_sand_prints_vb_addr, i + 1u, fp.x, fp.y, fp.z, fp.dx, fp.dz, fp.hw, fp.hl,
                          (a8 << 24) | 0x00FFD28Cu);
    }
  }

  // 9. Frozen Peaks Upper (GL1): Destructible Snowman (obj[152] -> 18 snow chunks + winter hat),
  //    Real-Time 3D Deformable Deep-Snow Arena Floor (obj[165]), & Live Snow Footprints
  if (g_active_stage_kind == 1u && g_active_tier == 0u) {
    if (in_fight) {
      struct SnowStamp { float x, y, z, r, max_dep; };
      SnowStamp stamps[24];
      uint32_t n_stamps = 0u;
      for (uint32_t p = 0; p < 2u; ++p) {
        if (!fvalid[p]) continue;
        auto& tr = g_fighter_track[p];
        // Destructible snowman check at (0.71, 4.33) — only present on DOA2U's 1-in-16 Easter egg roll,
        // and only shatters when a fighter is hit/knocked/thrown into it!
        if (!(spectator && g_spectator_sync.Active()) &&
            g_gl1_snowman_present && !g_gl1_snowman_broken && g_round_active_frames > 20u && fbeing_hit[p]) {
          const float dx = fpos[p][0] - 0.71f;
          const float dz = fpos[p][2] - 4.33f;
          const float d = std::sqrt(dx * dx + dz * dz);
          if (d < 1.55f) {
            TriggerGl1SnowmanShatter(base, fpos[p][0], fpos[p][2], fvel[p][0], fvel[p][2], fpos[p][1] + 0.12f);
          }
        }
        // Live snow footprints, knockdown craters, & 3D bone snow-carving (skip once fighter tumbles past cliff rim!)
        const uint32_t fp_sblk = 0x83101900u + p * 0x250u;
        const bool over_cliff = (base[fp_sblk + 0xECu] != 0u) || (fpos[p][1] < -0.55f) || (fpos[p][2] > 6.75f);
        if (!over_cliff && g_round_active_frames > 18u && g_gl1_snow_floor_count > 0u) {
          // Sample live 32-bone skeleton (feet, ankles, knees, hands, or full body when downed in snow!)
          const uint32_t bone_base = 0x8302F090u + p * 2048u;
          bool any_bone = false;
          for (uint32_t b = 0; b < 32u && n_stamps < 24u; ++b) {
            const uint32_t bo = bone_base + b * 64u + 0x30u;
            const float bx = LoadBeFloat(base, bo + 0u);
            const float by = LoadBeFloat(base, bo + 4u);
            const float bz = LoadBeFloat(base, bo + 8u);
            if (!std::isfinite(bx) || !std::isfinite(by) || !std::isfinite(bz)) continue;
            const float rdx = bx - fpos[p][0], rdy = by - fpos[p][1], rdz = bz - fpos[p][2];
            if (rdx * rdx + rdz * rdz > 2.25f || rdy < -0.35f || rdy > 0.28f) continue;
            bool dup = false;
            for (uint32_t s = 0; s < n_stamps; ++s) {
              const float sdx = bx - stamps[s].x, sdz = bz - stamps[s].z;
              if (sdx * sdx + sdz * sdz < 0.014f) { dup = true; break; }
            }
            if (!dup) {
              stamps[n_stamps++] = SnowStamp{bx, by, bz, 0.28f, 0.082f};
              any_bone = true;
            }
          }
          if (!any_bone && n_stamps < 24u) {
            stamps[n_stamps++] = SnowStamp{fpos[p][0], fpos[p][1], fpos[p][2], 0.30f, 0.082f};
          }
        }
        if (tr.valid && g_round_active_frames > 10u && !over_cliff) {
          const float step_dx = fpos[p][0] - tr.last_step_x;
          const float step_dz = fpos[p][2] - tr.last_step_z;
          const float step_d = std::sqrt(step_dx * step_dx + step_dz * step_dz);
          const bool heavy_land = ((tr.prev_y - fpos[p][1]) > 0.28f && fpos[p][1] < 0.6f);
          if (heavy_land) {
            StampSnowFootprint(fpos[p][0], fpos[p][1], fpos[p][2], step_dx, step_dz, 0.62f, 0.76f);
            if (n_stamps < 24u) {
              stamps[n_stamps++] = SnowStamp{fpos[p][0], fpos[p][1], fpos[p][2], 0.58f, 0.095f};
            }
            PlayCustomStageSfx(CustomSfxId::kGlSnowImpact, 0.46f);
            tr.last_step_x = fpos[p][0];
            tr.last_step_z = fpos[p][2];
          } else if (step_d >= 0.42f && step_d < 2.8f && std::fabs(fvel[p][1]) < 1.8f) {
            const float inv = 1.0f / step_d;
            const float sx = step_dx * inv, sz = step_dz * inv;
            const float side = tr.left_foot ? 0.14f : -0.14f;
            tr.left_foot = !tr.left_foot;
            StampSnowFootprint(fpos[p][0] + sz * side, fpos[p][1], fpos[p][2] - sx * side, sx, sz, 0.18f, 0.30f);
            PlayCustomStageSfx(tr.left_foot ? CustomSfxId::kGlSnowStep1 : CustomSfxId::kGlSnowStep2, 0.22f);
            tr.last_step_x = fpos[p][0];
            tr.last_step_z = fpos[p][2];
          }
        }
      }
      // Active GL1 snowy cliffside roll-down (Seaside Market slope mode, g_gl1_on_cliff_slope == true):
      // kick up dramatic DOA2U snow sprays on every slope bounce & roll, and guard against stuck edge cases!
      // Not while the game stands still: the frame count below ends the roll and forces the drop to GL2.
      if (sim_frozen) {
      } else if (g_gl1_on_cliff_slope && in_fight) {
        ++g_gl1_slope_frames;
        const uint32_t vside = g_cliff_victim_side & 1u;
        const uint32_t vfrec = kFighterRecBaseAddr + vside * kFighterRecStride;
        const float vx = LoadBeFloat(base, vfrec + 0u);
        const float vy = LoadBeFloat(base, vfrec + 4u);
        const float vz = LoadBeFloat(base, vfrec + 8u);
        const uint8_t cur_es = base[vfrec + 0x50u];  // edgeState (0x83033B94 = kFighterRecBaseAddr + 0x50)
        const uint8_t cur_st = base[vfrec + 0x33u];

        auto emit_slope_spray = [&](float ox, float oy, float oz, float svx, float svy, float svz, float sz, float life) {
          auto& bp = g_breath_puffs[g_breath_cursor];
          g_breath_cursor = (g_breath_cursor + 1u) % kBreathPuffMax;
          bp.active = true;
          bp.snow_spray = true;
          bp.x = ox; bp.y = oy; bp.z = oz;
          bp.vx = svx; bp.vy = svy; bp.vz = svz;
          bp.size = sz;
          bp.rot = hash01(g_particle_frame * 37u + g_breath_cursor * 19u) * 6.28318f;
          bp.vrot = ((g_breath_cursor & 1u) ? 3.2f : -3.2f);
          bp.age = 0.0f;
          bp.max_age = life;
        };

        // Helper: launch 3D tumbling snow clods down GL1's snowy hillside (matching DOA2U White Storm slope throws!)
        auto emit_slope_clods = [&](float ox, float oy, float oz, uint32_t cnt) {
          if (g_gl1_snowman_broken || g_gl1_snow_chunks.bodies.empty()) return;
          const size_t n_b = g_gl1_snow_chunks.bodies.size();
          for (uint32_t k = 0; k < cnt; ++k) {
            DebrisBody& b = g_gl1_snow_chunks.bodies[g_gl1_slope_clod_cursor % n_b];
            ++g_gl1_slope_clod_cursor;
            const float ang = static_cast<float>(k) * (6.28318f / static_cast<float>(std::max(1u, cnt))) +
                              static_cast<float>(g_gl1_slope_frames) * 0.52f;
            const float h = hash01(g_particle_frame * 29u + k * 47u + g_gl1_slope_clod_cursor);
            b.active = true;
            b.bounces = 0u;
            b.x = ox + std::cos(ang) * 0.28f;
            b.y = oy + 0.22f + h * 0.25f;
            b.z = oz + std::sin(ang) * 0.22f;
            b.vx = std::cos(ang) * (1.35f + 1.45f * h);
            b.vy = 2.15f + 2.30f * hash01(k * 71u + g_particle_frame);
            b.vz = 1.65f + 1.85f * h + std::sin(ang) * 0.85f;
            b.rx = b.ry = b.rz = 0.0f;
            b.avx = 5.5f * std::cos(ang);
            b.avy = 6.2f * ((k & 1u) ? 1.0f : -1.0f);
            b.avz = 5.5f * std::sin(ang);
            b.age = 0.0f;
            b.floor_y = std::max(-4.55f, oy - 1.85f);
            b.scale = 0.36f + 0.20f * h;
          }
        };

        // Keep Seaside Market slope/cliff variant bytes locked on fighters so vtable +0xEC and +0xF0 stay active!
        // Spectators receive stage variant & slope state from the host packet and must never mutate sim state.
        if (!spectator) {
          g_swap.SlopeOn(base);
        }

        if (g_gl1_pair_slope_throw) {
          // Authentic DOA4/DOA2U pair slope-ride throw (e.g. Tina/Zack/Bass/Bayman 0x21 m2->m3->m5):
          // Let DOA4's 8250B8C8 move scripts drive both fighters' root motion, facing, ticking 1-pt damage,
          // chasm launch (m5), and GL2 Blue Cave slam natively! Emit DOA2U snow sprays & tumbling snow clods as
          // the grappled pair slides/tumbles down obj[165]'s snowy hillside!
          const float mid_x = 0.5f * (fpos[0][0] + fpos[1][0]);
          const float mid_y = std::min(fpos[0][1], fpos[1][1]);
          const float mid_z = 0.5f * (fpos[0][2] + fpos[1][2]);
          const float rim_z = Gl1CliffRimZ(mid_x);
          if (mid_z > rim_z - 0.35f && mid_y < 0.35f) {
            if ((g_gl1_slope_frames % 8u) == 1u) {
              for (uint32_t k = 0; k < 12u; ++k) {
                const float ang = static_cast<float>(k) * (6.28318f / 12.0f) + static_cast<float>(g_gl1_slope_frames) * 0.45f;
                const float spd = 1.75f + 1.05f * hash01(g_particle_frame * 17u + k * 31u);
                emit_slope_spray(mid_x + std::cos(ang) * 0.32f, mid_y + 0.20f, mid_z + std::sin(ang) * 0.32f,
                                 std::cos(ang) * spd, 2.05f + 0.95f * hash01(k * 43u + g_gl1_slope_frames),
                                 std::sin(ang) * spd * 0.75f + 0.30f, 0.48f, 1.00f);
              }
              emit_slope_clods(mid_x, mid_y, mid_z, 5u);
              PlayCustomStageSfx(CustomSfxId::kGlSnowImpact, 0.44f);
            } else if ((g_gl1_slope_frames % 2u) == 0u) {
              const float j = hash01(g_particle_frame * 53u + g_gl1_slope_frames) - 0.5f;
              emit_slope_spray(mid_x + j * 0.55f, mid_y + 0.18f, mid_z,
                               j * 1.45f, 1.65f + 0.55f * hash01(g_gl1_slope_frames * 19u), 0.24f, 0.38f, 0.85f);
            }
          }
          // Failsafe cleanup if throw somehow aborts without entering GL2
          if (!spectator) {
            const uint8_t st0 = base[kFighterRecBaseAddr + 0x33u];
            const uint8_t st1 = base[kFighterRecBaseAddr + kFighterRecStride + 0x33u];
            if ((g_gl1_slope_frames > 24u && st0 == 0u && st1 == 0u) || g_gl1_slope_frames > 300u) {
              g_gl1_on_cliff_slope = false;
              g_gl1_pair_slope_throw = false;
              g_swap.SlopeOff(base);
              SetGl1CliffRimWallsEnabled(base, true);
            }
          }
        } else {
          const float dy = vy - g_gl1_slope_prev_vy;
          const bool bounce_impact =
              (g_gl1_slope_frames > 2u) &&
              ((cur_es == 2u && g_gl1_slope_prev_edge_state != 2u) ||
               (dy > 0.008f && g_gl1_slope_frames > 6u && (g_gl1_slope_frames % 5u) == 0u) ||
               (cur_es == 2u && g_gl1_slope_frames >= 12u && (g_gl1_slope_frames % 14u) == 0u));
          g_gl1_slope_prev_vy = vy;
          g_gl1_slope_prev_edge_state = cur_es;

          if (bounce_impact) {
            // Big dramatic DOA2U radial snow-powder spray burst + flying snow clods on every cliffside bounce!
            for (uint32_t k = 0; k < 12u; ++k) {
              const float ang = static_cast<float>(k) * (6.28318f / 12.0f) + static_cast<float>(g_gl1_slope_frames) * 0.35f;
              const float spd = 1.55f + 0.95f * hash01(g_particle_frame * 13u + k * 29u);
              emit_slope_spray(vx + std::cos(ang) * 0.26f, vy + 0.18f, vz + std::sin(ang) * 0.26f,
                               std::cos(ang) * spd, 1.95f + 0.85f * hash01(k * 41u + g_gl1_slope_frames),
                               std::sin(ang) * spd * 0.75f + 0.28f, 0.44f, 1.00f);
            }
            emit_slope_clods(vx, vy, vz, 5u);
            PlayCustomStageSfx(CustomSfxId::kGlSnowImpact, 0.48f);
          } else if ((g_gl1_slope_frames % 2u) == 0u) {
            // Continuous billowing snow wake as the fighter rolls down the snowy mountainside
            const float j = hash01(g_particle_frame * 53u + g_gl1_slope_frames) - 0.5f;
            emit_slope_spray(vx + j * 0.45f, vy + 0.16f, vz,
                             j * 1.25f, 1.45f + 0.42f * hash01(g_gl1_slope_frames * 17u), 0.20f, 0.34f, 0.80f);
          }

          // Fighter simulation steering & cliff-bottom watchdog: strictly host/fighters only (never spectators!).
          if (!spectator) {
            if (cur_es == 1u && g_gl1_slope_frames <= 14u) {
              const float svx = LoadBeFloat(base, 0x83101A8Cu + vside * 0x250u);
              const float svy = LoadBeFloat(base, 0x83101A90u + vside * 0x250u);
              const float svz = LoadBeFloat(base, 0x83101A94u + vside * 0x250u);
              if (std::fabs(svx) > 0.04f) StoreBeFloat(base, 0x83101A8Cu + vside * 0x250u, std::clamp(svx, -0.04f, 0.04f));
              if (svy > -0.08f) StoreBeFloat(base, 0x83101A90u + vside * 0x250u, -0.08f);
              if (svz > 0.07f) StoreBeFloat(base, 0x83101A94u + vside * 0x250u, 0.07f);
            }
            {
              const uint32_t want_f = Gl1SlopeUphillFacingU16(vx);
              const uint32_t cur_f = LoadBe32(base, vfrec + 0x10u) & 0xFFFFu;
              const int32_t diff = static_cast<int16_t>(static_cast<uint16_t>(cur_f - want_f));
              if (std::abs(diff) > 0x1800) {
                StoreBe32(base, vfrec + 0x10u, want_f);
                StoreBe32(base, vfrec + 0x14u, want_f);
                StoreBe32(base, vfrec + 0x18u, want_f);
              }
            }

            // Safety watchdog: if the victim reaches the bottom of the snowy cliffside (or rolls past the
            // diagonal right snow boundary into the chasm, or finishes rolling at st==12), trigger GL2 plunge!
            if (g_gl1_slope_frames >= 24u &&
                (vy <= -4.05f || vz >= 13.8f || vx > Gl1SlopeMaxX(vz) + 0.15f ||
                 (g_gl1_slope_frames >= 48u && cur_st == 12u) || g_gl1_slope_frames > 110u)) {
              const uint32_t cur_phase = LoadBe32(base, 0x83101660u);
              if (cur_phase > 1u) {
                DOA4_RB_ANNOUNCE(base + vfrec + 0x50u, 1u);
                base[vfrec + 0x50u] = 1u;  // edgeState = 1 (0x83033B94)
                StoreBe32(base, 0x83101660u, vside);
              }
            }
          }
        }
      } else if (!spectator && in_fight && g_active_tier == 0u && g_round_active_frames > 20u) {
        // High-launcher / knockback safety net: if a fighter gets launched HIGH over the 0x2626 cliff rim
        // without grazing the wall vertically and drops onto the snowy cliffside, enter Seaside Market
        // slope roll-down immediately so they bounce & roll down into Blue Cave instead of getting stranded!
        const uint32_t cur_phase = LoadBe32(base, 0x83101660u);
        if (cur_phase > 1u) {
          for (uint32_t p = 0; p < 2u; ++p) {
            const uint32_t pfrec = kFighterRecBaseAddr + p * kFighterRecStride;
            const uint8_t pst = base[pfrec + 0x33u];
            // Only catch airborne launched/falling fighters (state 9) — never standing (0), thrower (4/6),
            // attached throw-victim (0xA/0xB), or already-downed (0xC)!
            if (pst != 9u) continue;
            const float px = fpos[p][0], py = fpos[p][1], pz = fpos[p][2];
            const float rim_z = Gl1CliffRimZ(px);
            if (pz > rim_z + 0.55f && py < -0.35f) {
              DOA4_RB_ANNOUNCE(base + pfrec + 0x50u, 1u);
              base[pfrec + 0x50u] = 1u;  // edgeState = 1
              StoreBe32(base, 0x83101660u, p);
              break;
            }
          }
        }
      }

      // Carve real 3D depressed snow tracks & body craters directly into obj[165] GPU VBUFs
      if (!resim && n_stamps > 0u) {
        for (uint32_t ci = 0; ci < g_gl1_snow_floor_count; ++ci) {
          auto& ch = g_gl1_snow_floor[ci];
          if (ch.vb_addr == 0u || ch.n_verts < 2u || !IsGuestRwMapped(ch.vb_addr, ch.n_verts * ch.stride)) continue;
          for (auto& v : ch.verts) {
            float best_d = v.depth;
            float tilt_x = 0.0f, tilt_z = 0.0f;
            for (uint32_t s = 0; s < n_stamps; ++s) {
              const auto& st = stamps[s];
              const float dx = v.x - st.x;
              if (dx > st.r || dx < -st.r) continue;
              const float dz = v.z - st.z;
              if (dz > st.r || dz < -st.r) continue;
              const float d2 = dx * dx + dz * dz;
              if (d2 >= st.r * st.r) continue;
              const float r = std::sqrt(d2);
              const float u = 3.1415926f * (r / st.r);
              const float want_d = st.max_dep * 0.5f * (1.0f + std::cos(u));
              if (want_d > best_d + 0.002f) {
                best_d = want_d;
                if (r > 1e-3f) {
                  const float slope = 0.50f * std::sin(u);
                  tilt_x = -(dx / r) * slope;
                  tilt_z = -(dz / r) * slope;
                }
              }
            }
            if (best_d > v.depth + 0.002f) {
              v.depth = best_d;
              StoreBeFloat(base, v.vo + 4u, v.base_y - v.depth);
              StoreBe32(base, v.vo + 12u, PackHend3n(v.nx + tilt_x, v.ny, v.nz + tilt_z));
            }
          }
        }
      }
    }
    UpdateDebrisPack(base, g_gl1_snow_chunks, dt, 0.34f, 9.0f);
    UpdateDebrisPack(base, g_gl1_snow_hat, dt, 0.42f, 14.0f);
    if (g_footprints_vb_addr != 0u && IsGuestRwMapped(g_footprints_vb_addr, 96u * 4u * 20u)) {
      for (uint32_t i = 0; i < kGl1FootprintMax; ++i) {
        SnowFootprint& fp = g_footprints[i];
        if (!fp.active) {
          WriteParticleQuad(base, g_footprints_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        fp.age += dt;
        if (fp.age >= fp.max_age) {
          fp.active = false;
          WriteParticleQuad(base, g_footprints_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        const float fade = (fp.age < fp.max_age * 0.7f) ? 1.0f : (1.0f - (fp.age - fp.max_age * 0.7f) / (fp.max_age * 0.3f));
        const uint32_t alpha = static_cast<uint32_t>(std::clamp(fade * 76.0f, 0.0f, 84.0f));
        WriteFlatGroundQuad(base, g_footprints_vb_addr, i + 1u, fp.x, fp.y, fp.z, fp.dx, fp.dz, fp.hw, fp.hl, (alpha << 24) | 0x00E8F2FFu);
      }
    }

    // 9b. Authentic DOA2U White-Furred Snow Rabbit (pdg01.xpr + pdg01.cat, 0xD2F9001A)
    //     Animated with DOA4 Waterfall (stage_BRI / sBRI_dat.bin) exact 17-bone skeletal keyframes & hop speed curves!
    if (!resim && g_gl1_rabbit.vb_addr != 0u && !g_gl1_rabbit.tpl.empty() &&
        IsGuestRwMapped(g_gl1_rabbit.vb_addr, g_gl1_rabbit.n_verts * 20u)) {
      auto& rb = g_gl1_rabbit;
      const FrozenPeaksTables& rabbit = *g_tables.frozen_peaks;
      auto next_rand01 = [&]() -> float {
        rb.rng = rb.rng * 1664525u + 1013904223u;
        return static_cast<float>((rb.rng >> 16) & 0xFFFFu) * (1.0f / 65536.0f);
      };
      if (!rb.inited) {
        rb.inited = true;
        rb.x = -2.10f;
        rb.z = 2.75f;
        rb.y = 0.06f;
        rb.yaw = 1.35f;
        rb.target_x = 2.15f;
        rb.target_z = 3.15f;
        rb.clip = kHopStart;
        rb.clip_frame = 0.0f;
        rb.hops_remaining = 3;
        rb.prev_step_idx = -1;
      }

      // Check if either fighter is close so the snow rabbit bounds away (matching DOA4 Waterfall bunny flee)
      bool spooked = false;
      float flee_dx = 0.0f, flee_dz = 0.0f;
      if (in_fight) {
        for (uint32_t p = 0; p < 2u; ++p) {
          if (!fvalid[p]) continue;
          const float dx = rb.x - fpos[p][0];
          const float dz = rb.z - fpos[p][2];
          const float d2 = dx * dx + dz * dz;
          if (d2 < 2.35f * 2.35f && d2 > 1e-4f) {
            const float d = std::sqrt(d2);
            flee_dx += (dx / d);
            flee_dz += (dz / d);
            spooked = true;
          }
        }
      }

      auto wrap_pi = [](float a) -> float {
        while (a >  3.1415926f) a -= 6.2831853f;
        while (a < -3.1415926f) a += 6.2831853f;
        return a;
      };
      auto pick_new_waypoint = [&]() {
        if (spooked) {
          const float fl = std::sqrt(flee_dx * flee_dx + flee_dz * flee_dz);
          if (fl > 1e-4f) {
            rb.target_x = std::clamp(rb.x + (flee_dx / fl) * 3.4f, -4.3f, 3.8f);
            rb.target_z = std::clamp(rb.z + (flee_dz / fl) * 3.4f, -2.4f, 4.6f);
            return;
          }
        }
        rb.target_x = -4.1f + next_rand01() * 7.6f;
        rb.target_z = -2.2f + next_rand01() * 6.4f;
      };

      // If spooked while sitting / standing up, immediately launch into DOA4's HopStart -> HopLoop!
      const bool is_sitting_clip = (rb.clip == kSitIdle ||
                                    rb.clip == kSitLook ||
                                    rb.clip == kStandUp);
      if (!sim_paused && spooked && is_sitting_clip) {
        pick_new_waypoint();
        rb.clip = kHopStart;
        rb.clip_frame = 0.0f;
        rb.hops_remaining = 3;
        rb.prev_step_idx = -1;
      }

      // Advance DOA4 sBRI clip timeline at its native frame rate (60Hz; 30Hz for StandUp)
      const auto& cdesc = rabbit.rabbit_clips[rb.clip];
      const float speed_scale = (spooked && (rb.clip == kHopStart || rb.clip == kHopLoop)) ? 1.12f : 1.0f;
      if (!sim_paused) {
        rb.clip_frame += dt * cdesc.fps * speed_scale;
      }

      // Handle clip completion & state transitions (exact DOA4 Waterfall bunny clip chaining!)
      if (!sim_paused && rb.clip_frame >= static_cast<float>(cdesc.count - 1u)) {
        if (rb.clip == kHopStart) {
          rb.clip = kHopLoop;
          rb.clip_frame = 0.0f;
          rb.prev_step_idx = -1;
        } else if (rb.clip == kHopLoop) {
          const float tdx = rb.target_x - rb.x, tdz = rb.target_z - rb.z;
          const float tdist = std::sqrt(tdx * tdx + tdz * tdz);
          if (spooked) {
            pick_new_waypoint();
            rb.hops_remaining = std::max(rb.hops_remaining, 2);
          }
          if (rb.hops_remaining > 1 && tdist > 1.25f) {
            --rb.hops_remaining;
            rb.clip_frame -= static_cast<float>(cdesc.count - 1u);
            rb.prev_step_idx = -1;
          } else {
            rb.clip = kHopLand;
            rb.clip_frame = 0.0f;
            rb.prev_step_idx = -1;
          }
        } else if (rb.clip == kHopLand || rb.clip == kSingleHop) {
          const float r = next_rand01();
          if (r < 0.30f) {
            rb.clip = kStandUp;  // cute Waterfall bunny periscope on hind legs!
          } else if (r < 0.68f) {
            rb.clip = kSitLook;
          } else {
            rb.clip = kSitIdle;
          }
          rb.clip_frame = 0.0f;
          rb.prev_step_idx = -1;
        } else {
          // Finished SitIdle / SitLook / StandUp: decide next move!
          pick_new_waypoint();
          const float tdx = rb.target_x - rb.x, tdz = rb.target_z - rb.z;
          const float tdist = std::sqrt(tdx * tdx + tdz * tdz);
          const float r = next_rand01();
          if (tdist < 1.35f || r < 0.28f) {
            rb.clip = kSingleHop;
          } else {
            rb.clip = kHopStart;
            rb.hops_remaining = std::clamp(static_cast<int32_t>((tdist - 1.4f) / 0.75f), 1, 5);
          }
          rb.clip_frame = 0.0f;
          rb.prev_step_idx = -1;
        }
      }

      // Sample & linearly interpolate the active DOA4 sBRI keyframe
      const auto& adesc = rabbit.rabbit_clips[rb.clip];
      const float clamped_f = std::clamp(rb.clip_frame, 0.0f, static_cast<float>(adesc.count - 1u));
      const uint32_t k0 = static_cast<uint32_t>(clamped_f);
      const uint32_t k1 = std::min(k0 + 1u, static_cast<uint32_t>(adesc.count - 1u));
      const float frac = clamped_f - static_cast<float>(k0);
      const auto& K0 = rabbit.rabbit_keys[adesc.offset + k0];
      const auto& K1 = rabbit.rabbit_keys[adesc.offset + k1];

      const float root_y_raw = (static_cast<float>(K0.root_y_10k) * (1.0f - frac) +
                                static_cast<float>(K1.root_y_10k) * frac) * 0.0001f;
      const float fwd_step_60 = (static_cast<float>(K0.fwd_step_10k) * (1.0f - frac) +
                                 static_cast<float>(K1.fwd_step_10k) * frac) * 0.0001f;

      // Steer yaw smoothly toward target during hops (and quick turn during HopStart coil-up!)
      {
        const float tdx = rb.target_x - rb.x, tdz = rb.target_z - rb.z;
        if (tdx * tdx + tdz * tdz > 0.04f) {
          const float want_yaw = std::atan2(tdx, tdz);
          const float dyaw = wrap_pi(want_yaw - rb.yaw);
          const float turn_rate = (rb.clip == kHopStart || rb.clip == kSingleHop) ? 7.5f
                                : (rb.clip == kHopLoop || rb.clip == kHopLand) ? 4.2f : 0.8f;
          const float max_d = turn_rate * dt;
          rb.yaw = wrap_pi(rb.yaw + std::clamp(dyaw, -max_d, max_d));
        }
      }

      // Advance world XZ using DOA4 sBRI's exact per-frame speed curve (sec[17..20])
      if (!sim_paused && fwd_step_60 > 1e-5f) {
        const float step_m = fwd_step_60 * (dt * 60.0f) * speed_scale;
        const float nx = rb.x + std::sin(rb.yaw) * step_m;
        const float nz = rb.z + std::cos(rb.yaw) * step_m;
        rb.x = std::clamp(nx, -4.45f, 3.95f);
        rb.z = std::clamp(nz, -2.55f, 4.75f);
        if (std::fabs(nx - rb.x) > 0.01f || std::fabs(nz - rb.z) > 0.01f) {
          rb.target_x = -2.0f + next_rand01() * 4.0f;
          rb.target_z =  0.5f + next_rand01() * 3.0f;
        }
      }

      // Sample exact live GL1 visual snow surface height at (rb.x, rb.z) directly from obj[165]'s snow floor mesh
      // (including hills/valleys and carved fighter snow tracks) so paws always sit cleanly on top of the snow!
      float ground_y = 0.045f + std::clamp(0.012f * (2.5f - rb.z), -0.05f, 0.08f);
      if (g_gl1_snow_floor_count > 0u) {
        float w_sum = 0.0f, y_sum = 0.0f;
        float best_d2 = 1e9f, best_y = ground_y;
        for (uint32_t ci = 0; ci < g_gl1_snow_floor_count; ++ci) {
          const auto& ch = g_gl1_snow_floor[ci];
          if (ch.vb_addr == 0u) continue;
          for (const auto& sv : ch.verts) {
            const float dx = sv.x - rb.x;
            const float dz = sv.z - rb.z;
            const float d2 = dx * dx + dz * dz;
            const float sy = sv.base_y - sv.depth;
            if (d2 < best_d2) {
              best_d2 = d2;
              best_y = sy;
            }
            if (d2 < 0.85f * 0.85f) {
              const float w = 1.0f / (d2 + 0.015f);
              w_sum += w;
              y_sum += w * sy;
            }
          }
        }
        ground_y = ((w_sum > 0.0f) ? (y_sum / w_sum) : best_y) + 0.008f;
      }

      // Stamp tiny rabbit snow tracks on landing troughs (HopLoop f=6, SingleHop f=28, HopLand f=30)
      const int32_t cur_k = static_cast<int32_t>(k0);
      if (!sim_paused && g_round_active_frames > 18u && cur_k != rb.prev_step_idx) {
        const bool landed_now =
            (rb.clip == kHopLoop   && cur_k == 6) ||
            (rb.clip == kSingleHop && cur_k == 28) ||
            (rb.clip == kHopLand   && (cur_k == 5 || cur_k == 30));
        if (landed_now) {
          StampSnowFootprint(rb.x, ground_y - 0.072f, rb.z, std::sin(rb.yaw), std::cos(rb.yaw), 0.11f, 0.16f);
        }
        rb.prev_step_idx = cur_k;
      }

      // 3x3 matrix helpers for exact 15-bone Forward Kinematics driven by DOA4 sBRI_dat.bin keyframes
      struct Mat3 { float m[3][3]; };
      auto rot_x = [](float a) -> Mat3 {
        const float c = std::cos(a), s = std::sin(a);
        return {{{1.0f, 0.0f, 0.0f}, {0.0f, c, -s}, {0.0f, s, c}}};
      };
      auto rot_y = [](float a) -> Mat3 {
        const float c = std::cos(a), s = std::sin(a);
        return {{{c, 0.0f, s}, {0.0f, 1.0f, 0.0f}, {-s, 0.0f, c}}};
      };
      auto rot_z = [](float a) -> Mat3 {
        const float c = std::cos(a), s = std::sin(a);
        return {{{c, -s, 0.0f}, {s, c, 0.0f}, {0.0f, 0.0f, 1.0f}}};
      };
      auto mm = [](const Mat3& A, const Mat3& B) -> Mat3 {
        Mat3 R{};
        for (int r = 0; r < 3; ++r)
          for (int c = 0; c < 3; ++c)
            R.m[r][c] = A.m[r][0]*B.m[0][c] + A.m[r][1]*B.m[1][c] + A.m[r][2]*B.m[2][c];
        return R;
      };
      auto mv = [](const Mat3& M, float x, float y, float z, float& ox, float& oy, float& oz) {
        ox = M.m[0][0]*x + M.m[0][1]*y + M.m[0][2]*z;
        oy = M.m[1][0]*x + M.m[1][1]*y + M.m[1][2]*z;
        oz = M.m[2][0]*x + M.m[2][1]*y + M.m[2][2]*z;
      };
      auto sample_bone = [&](uint32_t bi) -> Mat3 {
        const float rx = (static_cast<float>(K0.rot_mrad[bi][0]) * (1.0f - frac) +
                          static_cast<float>(K1.rot_mrad[bi][0]) * frac) * 0.001f;
        const float ry = (static_cast<float>(K0.rot_mrad[bi][1]) * (1.0f - frac) +
                          static_cast<float>(K1.rot_mrad[bi][1]) * frac) * 0.001f;
        const float rz = (static_cast<float>(K0.rot_mrad[bi][2]) * (1.0f - frac) +
                          static_cast<float>(K1.rot_mrad[bi][2]) * frac) * 0.001f;
        return mm(mm(rot_y(ry), rot_x(rx)), rot_z(rz));
      };

      // Ours has 0.72 of the size of DOA2U's rabbit, so its bones are that much closer together too
      constexpr float kS = 0.72f;
      constexpr float kPiHalf = 1.57079632f;
      const Mat3 kRxP90 = rot_x( kPiHalf);
      const Mat3 kRzP90 = rot_z( kPiHalf);
      const Mat3 kRzM90 = rot_z(-kPiHalf);
      const Mat3 kPawFix = rot_x(-0.95f);

      Mat3 bm[15];
      float bp[15][3];
      auto child_pos = [&](int par, const Mat3& pm, int dst) {
        const Point& joint = rabbit.rabbit_joints[dst];
        float dx, dy, dz;
        mv(pm, joint[0] * kS, joint[1] * kS, joint[2] * kS, dx, dy, dz);
        bp[dst][0] = bp[par][0] + dx;
        bp[dst][1] = bp[par][1] + dy;
        bp[dst][2] = bp[par][2] + dz;
      };

      // Root (Pelvis = bone 0): DOA4 sBRI horizontal (+Z) -> pdg01 vertical (+Y) via Rx(+90 deg)
      rb.y = ground_y + root_y_raw;
      bp[0][0] = 0.0f; bp[0][1] = root_y_raw; bp[0][2] = 0.0f;
      const Mat3 M0_s = sample_bone(0);
      bm[0] = mm(M0_s, kRxP90);

      // Torso (bone 1) & Head+Ears (bone 2)
      child_pos(0, bm[0], 1);
      const Mat3 B1 = sample_bone(1);
      const Mat3 M1_s = mm(M0_s, B1);
      bm[1] = mm(bm[0], B1);

      child_pos(1, bm[1], 2);
      bm[2] = mm(M1_s, sample_bone(2));

      // Left Hind Leg (DOA4 sBRI bones 3, 4, 5)
      child_pos(0, bm[0], 3);
      bm[3] = mm(M0_s, sample_bone(3));
      child_pos(3, bm[3], 4);
      bm[4] = mm(bm[3], sample_bone(4));
      child_pos(4, bm[4], 5);
      bm[5] = mm(bm[4], sample_bone(5));

      // Right Hind Leg (DOA4 sBRI bones 6, 7, 8)
      child_pos(0, bm[0], 6);
      bm[6] = mm(M0_s, sample_bone(6));
      child_pos(6, bm[6], 7);
      bm[7] = mm(bm[6], sample_bone(7));
      child_pos(7, bm[7], 8);
      bm[8] = mm(bm[7], sample_bone(8));

      // Left Front Arm (DOA4 sBRI bones 9, 10, 11; pdg01 -X arm mapped to -Y via Rz(+90 deg))
      child_pos(1, bm[1], 9);
      const Mat3 M9_s = mm(M1_s, sample_bone(9));
      bm[9] = mm(M9_s, kRzP90);
      child_pos(9, bm[9], 10);
      const Mat3 M10_s = mm(M9_s, sample_bone(10));
      bm[10] = mm(M10_s, kRzP90);
      child_pos(10, bm[10], 11);
      bm[11] = mm(mm(mm(M10_s, sample_bone(11)), kPawFix), kRzP90);

      // Right Front Arm (DOA4 sBRI bones 12, 13, 14; pdg01 +X arm mapped to -Y via Rz(-90 deg))
      child_pos(1, bm[1], 12);
      const Mat3 M12_s = mm(M1_s, sample_bone(12));
      bm[12] = mm(M12_s, kRzM90);
      child_pos(12, bm[12], 13);
      const Mat3 M13_s = mm(M12_s, sample_bone(13));
      bm[13] = mm(M13_s, kRzM90);
      child_pos(13, bm[13], 14);
      bm[14] = mm(mm(mm(M13_s, sample_bone(14)), kPawFix), kRzM90);

      // Ear bounce/twitch angles from DOA4 sBRI bones 15 (L ear) & 16 (R ear)
      const float ear_l_rx = (static_cast<float>(K0.rot_mrad[15][0]) * (1.0f - frac) +
                              static_cast<float>(K1.rot_mrad[15][0]) * frac) * 0.001f;
      const float ear_r_rx = (static_cast<float>(K0.rot_mrad[16][0]) * (1.0f - frac) +
                              static_cast<float>(K1.rot_mrad[16][0]) * frac) * 0.001f;

      // Bake world yaw directly into all 15 bone matrices + positions
      const Mat3 Myaw = rot_y(rb.yaw);
      for (int bi = 0; bi < 15; ++bi) {
        bm[bi] = mm(Myaw, bm[bi]);
        float wx, wy, wz;
        mv(Myaw, bp[bi][0], bp[bi][1], bp[bi][2], wx, wy, wz);
        bp[bi][0] = rb.x + wx;
        bp[bi][1] = ground_y + wy;
        bp[bi][2] = rb.z + wz;
      }

      // Convert all 15 bone orientations to unit quaternions once per frame so the 14 joint-sleeve
      // meshes deform via spherical linear interpolation (SLERP) around each joint pivot bp[bi]:
      //   weight15 == 0  -> exact bm[parent] (0.000mm weld to parent rigid mesh)
      //   weight15 == 15 -> exact bm[child]  (0.000mm weld to child rigid mesh)
      //   1..14          -> volume-preserving SLERP (no gaps and no pinching even at 140 deg bends!)
      struct Quat { float w, x, y, z; };
      auto mat3_to_quat = [](const Mat3& M) -> Quat {
        const float tr = M.m[0][0] + M.m[1][1] + M.m[2][2];
        Quat q{};
        if (tr > 0.0f) {
          const float s = std::sqrt(tr + 1.0f) * 2.0f;
          q.w = 0.25f * s;
          q.x = (M.m[2][1] - M.m[1][2]) / s;
          q.y = (M.m[0][2] - M.m[2][0]) / s;
          q.z = (M.m[1][0] - M.m[0][1]) / s;
        } else if (M.m[0][0] > M.m[1][1] && M.m[0][0] > M.m[2][2]) {
          const float s = std::sqrt(std::max(1e-8f, 1.0f + M.m[0][0] - M.m[1][1] - M.m[2][2])) * 2.0f;
          q.w = (M.m[2][1] - M.m[1][2]) / s;
          q.x = 0.25f * s;
          q.y = (M.m[0][1] + M.m[1][0]) / s;
          q.z = (M.m[0][2] + M.m[2][0]) / s;
        } else if (M.m[1][1] > M.m[2][2]) {
          const float s = std::sqrt(std::max(1e-8f, 1.0f + M.m[1][1] - M.m[0][0] - M.m[2][2])) * 2.0f;
          q.w = (M.m[0][2] - M.m[2][0]) / s;
          q.x = (M.m[0][1] + M.m[1][0]) / s;
          q.y = 0.25f * s;
          q.z = (M.m[1][2] + M.m[2][1]) / s;
        } else {
          const float s = std::sqrt(std::max(1e-8f, 1.0f + M.m[2][2] - M.m[0][0] - M.m[1][1])) * 2.0f;
          q.w = (M.m[1][0] - M.m[0][1]) / s;
          q.x = (M.m[0][2] + M.m[2][0]) / s;
          q.y = (M.m[1][2] + M.m[2][1]) / s;
          q.z = 0.25f * s;
        }
        const float len = std::sqrt(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z);
        if (len > 1e-6f) { q.w /= len; q.x /= len; q.y /= len; q.z /= len; }
        return q;
      };
      auto slerp_quat = [](const Quat& a, const Quat& b_in, float w) -> Quat {
        float dot = a.w*b_in.w + a.x*b_in.x + a.y*b_in.y + a.z*b_in.z;
        Quat b = b_in;
        if (dot < 0.0f) {
          dot = -dot;
          b.w = -b.w; b.x = -b.x; b.y = -b.y; b.z = -b.z;
        }
        Quat q{};
        if (dot > 0.9995f) {
          q.w = a.w + (b.w - a.w) * w;
          q.x = a.x + (b.x - a.x) * w;
          q.y = a.y + (b.y - a.y) * w;
          q.z = a.z + (b.z - a.z) * w;
        } else {
          const float theta = std::acos(std::clamp(dot, -1.0f, 1.0f));
          const float inv_s = 1.0f / std::sin(theta);
          const float s0 = std::sin((1.0f - w) * theta) * inv_s;
          const float s1 = std::sin(w * theta) * inv_s;
          q.w = a.w * s0 + b.w * s1;
          q.x = a.x * s0 + b.x * s1;
          q.y = a.y * s0 + b.y * s1;
          q.z = a.z * s0 + b.z * s1;
        }
        const float len = std::sqrt(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z);
        if (len > 1e-6f) { q.w /= len; q.x /= len; q.y /= len; q.z /= len; }
        return q;
      };
      auto quat_rot = [](const Quat& q, float x, float y, float z, float& ox, float& oy, float& oz) {
        const float tx = 2.0f * (q.y * z - q.z * y);
        const float ty = 2.0f * (q.z * x - q.x * z);
        const float tz = 2.0f * (q.x * y - q.y * x);
        ox = x + q.w * tx + (q.y * tz - q.z * ty);
        oy = y + q.w * ty + (q.z * tx - q.x * tz);
        oz = z + q.w * tz + (q.x * ty - q.y * tx);
      };

      Quat bq[15];
      for (int bi = 0; bi < 15; ++bi) bq[bi] = mat3_to_quat(bm[bi]);

      for (size_t vi = 0; vi < rb.tpl.size(); ++vi) {
        const auto& v = rb.tpl[vi];
        const uint8_t bi = (v.bone < 15u) ? v.bone : 0u;
        float lx = v.x, ly = v.y, lz = v.z;
        // Smooth DOA4 Waterfall ear flop/twitch on upper ear vertices of bone 2 (0.000mm seam-free!)
        if (bi == 2u && v.weight15 == 15u && ly > 0.038f) {
          const float ew = std::clamp((ly - 0.038f) / 0.060f, 0.0f, 1.0f);
          const float ea = -(lx < 0.0f ? ear_l_rx : ear_r_rx) * 1.35f * ew;
          const float ce = std::cos(ea), se = std::sin(ea);
          const float dy = ly - 0.038f;
          ly = 0.038f + dy * ce - lz * se;
          lz =          dy * se + lz * ce;
        }
        float rx_o, ry_o, rz_o;
        if (bi == 0u || v.weight15 >= 15u) {
          const Mat3& M = bm[bi];
          rx_o = M.m[0][0]*lx + M.m[0][1]*ly + M.m[0][2]*lz;
          ry_o = M.m[1][0]*lx + M.m[1][1]*ly + M.m[1][2]*lz;
          rz_o = M.m[2][0]*lx + M.m[2][1]*ly + M.m[2][2]*lz;
        } else if (v.weight15 == 0u) {
          const Mat3& M = bm[rabbit.rabbit_parents[bi]];
          rx_o = M.m[0][0]*lx + M.m[0][1]*ly + M.m[0][2]*lz;
          ry_o = M.m[1][0]*lx + M.m[1][1]*ly + M.m[1][2]*lz;
          rz_o = M.m[2][0]*lx + M.m[2][1]*ly + M.m[2][2]*lz;
        } else {
          const float w = static_cast<float>(v.weight15) * (1.0f / 15.0f);
          const Quat q = slerp_quat(bq[rabbit.rabbit_parents[bi]], bq[bi], w);
          quat_rot(q, lx, ly, lz, rx_o, ry_o, rz_o);
        }
        const uint32_t vo = rb.vb_addr + static_cast<uint32_t>(vi + 1u) * 20u;
        StoreBeFloat(base, vo + 0u, bp[bi][0] + rx_o);
        StoreBeFloat(base, vo + 4u, bp[bi][1] + ry_o);
        StoreBeFloat(base, vo + 8u, bp[bi][2] + rz_o);
      }
    }
  }

  // 10. Frozen Peaks Lower (GL2): Destructible 5 Ice Crystals + Scrolling Waterfalls (obj[177..183])
  //     + Dramatic GL2 ice-floor crash snow/frost burst after a GL1->GL2 cliff drop!
  if (g_active_stage_kind == 1u && g_active_tier == 1u) {
    if (g_gl2_landing_cam_frames > 0u && !sim_paused) {
      if (!(spectator && g_spectator_sync.Active())) {
        --g_gl2_landing_cam_frames;
      }
      const uint32_t vside = g_cliff_victim_side & 1u;
      if (!g_gl2_landing_burst_done && in_fight && fvalid[vside] && fpos[vside][1] <= 0.48f) {
        g_gl2_landing_burst_done = true;
        for (uint32_t k = 0; k < 14u; ++k) {
          auto& bp = g_breath_puffs[g_breath_cursor];
          g_breath_cursor = (g_breath_cursor + 1u) % kBreathPuffMax;
          const float ang = static_cast<float>(k) * (6.28318f / 14.0f);
          const float spd = 1.60f + 1.15f * hash01(g_particle_frame * 19u + k * 37u);
          bp.active = true;
          bp.snow_spray = true;
          bp.x = fpos[vside][0] + std::cos(ang) * 0.30f;
          bp.y = fpos[vside][1] + 0.16f;
          bp.z = fpos[vside][2] + std::sin(ang) * 0.30f;
          bp.vx = std::cos(ang) * spd;
          bp.vy = 1.55f + 1.10f * hash01(k * 53u + g_particle_frame);
          bp.vz = std::sin(ang) * spd;
          bp.size = 0.46f;
          bp.rot = ang;
          bp.vrot = (k & 1u) ? 2.8f : -2.8f;
          bp.age = 0.0f;
          bp.max_age = 0.95f;
        }
        PlayCustomStageSfx(CustomSfxId::kGlSnowImpact, 0.50f);
      }
    }
    // Authentic GL2 ice-floor skate/slide scrape SFX on fast dashes/knockbacks
    if (in_fight && g_round_active_frames > 25u) {
      static float s_gl2_scrape_cd = 0.0f;
      s_gl2_scrape_cd = std::max(0.0f, s_gl2_scrape_cd - dt);
      if (s_gl2_scrape_cd <= 0.0f) {
        for (uint32_t p = 0; p < 2u; ++p) {
          if (fvalid[p] && fpos[p][1] < 0.25f && fspd[p] > 3.2f) {
            PlayCustomStageSfx(CustomSfxId::kGlIceScrape, 0.24f);
            s_gl2_scrape_cd = 0.48f;
            break;
          }
        }
      }
    }
    const float fdist_sq = (fvalid[0] && fvalid[1])
        ? ((fpos[0][0] - fpos[1][0]) * (fpos[0][0] - fpos[1][0]) +
           (fpos[0][2] - fpos[1][2]) * (fpos[0][2] - fpos[1][2]))
        : 0.0f;
    if (!(spectator && g_spectator_sync.Active()) &&
        in_fight && g_round_active_frames > 35u && fdist_sq > 0.04f) {
      CheckGl2CrystalWallStun(base);
    }
    UpdateDebrisPack(base, g_gl2_ice_shards, dt, 0.44f, 9.0f, true);

    // GL2 7 scrolling light shafts (obj[177..183], 0x1AC850): HIDDEN in Blizzard-Carried-Over mode (DOA2U DAT_00e2d404 != 0)!
    if (!resim && g_gl2_waterfall.vb_addr != 0u && !g_gl2_waterfall.base_verts.empty() &&
        IsGuestRwMapped(g_gl2_waterfall.vb_addr, g_gl2_waterfall.n_verts * 20u)) {
      const bool hide_shafts = (g_fp_select_mode == 0u);
      const float dv = -std::fmod(t * 0.42f, 1.0f);
      for (size_t k = 0; k < g_gl2_waterfall.base_verts.size(); ++k) {
        const DynWaterVert& bv = g_gl2_waterfall.base_verts[k];
        const uint32_t vo = g_gl2_waterfall.vb_addr + static_cast<uint32_t>(k + 1u) * 20u;
        if (hide_shafts) {
          StoreBeFloat(base, vo + 4u, -500.0f);
          continue;
        }
        StoreBeFloat(base, vo + 4u, bv.y);
        const float shimmer = 0.80f + 0.20f * std::sin(t * 3.1f + bv.x * 0.4f + bv.y * 0.25f);
        const uint32_t base_a = (bv.col >> 24) & 0xFFu;
        const uint32_t new_a = static_cast<uint32_t>(std::clamp(static_cast<float>(base_a) * shimmer, 0.0f, 255.0f));
        StoreBe32(base, vo + 12u, (new_a << 24) | (bv.col & 0x00FFFFFFu));
        StoreBe16(base, vo + 18u, FloatToHalf(bv.v + dv));
      }
    }
  }

  // 10b. Frozen Peaks: GL2 300 Plane-Bouncing Diamond-Dust Ice Motes (0x1AAE80/0x1AD0F0) & GL1 50-Slot Snowman Powder (0xD2F90037)!
  if (g_active_stage_kind == 1u && g_gl2_motes_vb_addr != 0u &&
      IsGuestRwMapped(g_gl2_motes_vb_addr, 300u * 4u * 20u)) {
    if (g_active_tier == 1u && g_fp_select_mode != 0u) {
      if (!g_gl2_motes_inited) InitGl2IceMotes();
      const GroundPoint middle = g_tables.frozen_peaks->skylight;
      for (uint32_t i = 0; i < kGl2MoteCount; ++i) {
        auto& m = g_gl2_motes[i];
        m.x += m.vx * dt;
        m.y += m.vy * dt;
        m.z += m.vz * dt;
        m.vy = std::max(-0.62f, m.vy - 0.020f * dt);
        m.phase += 2.35f * dt;
        // Exact DOA2U 0x7009E0 2-plane cavern bounce: arena ice floor (y=0.05) + angled cavern wall ledge!
        if (m.y < 0.05f && m.vy < 0.0f) {
          m.y = 0.05f;
          if (std::fabs(m.vy) > 0.16f) {
            m.vy = -m.vy * 0.58f;
            m.vx += (GlRand01() - 0.5f) * 0.26f;
            m.vz += (GlRand01() - 0.5f) * 0.26f;
          } else {
            // Respawn near cavern skylight opening (0x700990)
            const float ang = GlRand01() * 6.2831853f;
            const float rad = std::sqrt(GlRand01()) * 8.2f;
            m.x = middle.x + std::cos(ang) * rad;
            m.y = 5.5f + GlRand01() * 5.0f;
            m.z = middle.z + std::sin(ang) * rad;
            m.vx = (GlRand01() - 0.5f) * 0.14f;
            m.vy = -(0.28f + GlRand01() * 0.32f);
            m.vz = -(0.08f + GlRand01() * 0.22f);
          }
        }
        // Second cavern slope/wall bounce plane around perimeter radius ~8.5m
        const float dx_c = m.x - middle.x, dz_c = m.z - middle.z;
        const float r_c = std::sqrt(dx_c * dx_c + dz_c * dz_c);
        if (r_c > 8.6f) {
          const float inv = 1.0f / r_c;
          m.x = middle.x + dx_c * inv * 8.5f;
          m.z = middle.z + dz_c * inv * 8.5f;
          m.vx = -m.vx * 0.7f - dx_c * inv * 0.15f;
          m.vz = -m.vz * 0.7f - dz_c * inv * 0.15f;
        }
        const float c = std::cos(m.phase);
        const float twinkle = c * c;
        const float sz = (0.017f + 0.018f * static_cast<float>(i % 5u) * 0.25f) * (0.65f + 0.65f * twinkle);
        const uint32_t alpha = static_cast<uint32_t>(std::clamp((0.16f + 0.84f * twinkle) * 232.0f, 0.0f, 245.0f));
        WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, m.x, m.y, m.z,
                          rx * sz, ry * sz, rz * sz, ux * sz, uy * sz, uz * sz,
                          (alpha << 24) | g_tables.frozen_peaks->spark_colors[m.col_idx & 7u]);
      }
    } else if (g_active_tier == 0u) {
      // GL1 Upper: quads 1..50 = 50-slot billowing snowman shatter snow-powder burst (0x6FFA00)!
      for (uint32_t i = 0; i < kGl1SnowPowderMax; ++i) {
        auto& pw = g_gl1_snow_powder[i];
        if (!pw.active) {
          WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        pw.age += dt;
        if (pw.age >= pw.max_age) {
          pw.active = false;
          WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
          continue;
        }
        pw.vy -= 4.2f * dt;
        pw.vx *= std::pow(0.95f, dt * 60.0f);
        pw.vz *= std::pow(0.95f, dt * 60.0f);
        pw.x += pw.vx * dt;
        pw.y = std::max(0.05f, pw.y + pw.vy * dt);
        pw.z += pw.vz * dt;
        const float u = pw.age / pw.max_age;
        const float sz = pw.size * (0.85f + 1.55f * u);
        const uint32_t alpha = static_cast<uint32_t>(std::clamp((1.0f - u) * (1.0f - u) * 225.0f, 0.0f, 235.0f));
        WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, pw.x, pw.y, pw.z,
                          rx * sz, ry * sz, rz * sz, ux * sz, uy * sz, uz * sz,
                          (alpha << 24) | 0x00F4FAFFu);
      }
      for (uint32_t i = kGl1SnowPowderMax; i < kGl2MoteCount; ++i) {
        WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
      }
    } else {
      for (uint32_t i = 0; i < kGl2MoteCount; ++i) {
        WriteParticleQuad(base, g_gl2_motes_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
      }
    }
  }

  // 10c. GL2 159-Slot Colored Crystal Shatter Sparkles & Shard-Bounce Sparkle Trails (DOA2U 0x1AD0F0 / 0x1AE0A0 / 0x7009A0)!
  if (g_active_stage_kind == 1u && g_gl2_csparks_vb_addr != 0u &&
      IsGuestRwMapped(g_gl2_csparks_vb_addr, 160u * 4u * 20u)) {
    const float drag = std::pow(g_tables.frozen_peaks->spark_drag, dt * 60.0f);
    for (uint32_t i = 0; i < kGl2CSparkMax; ++i) {
      auto& sp = g_gl2_csparks[i];
      if (!sp.active || g_active_tier != 1u) {
        WriteParticleQuad(base, g_gl2_csparks_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      sp.x += sp.vx * dt;
      sp.y += sp.vy * dt;
      sp.z += sp.vz * dt;
      sp.vy = std::max(-3.0f, sp.vy - 1.95f * dt);
      sp.vx = sp.vx * drag + (GlRand01() - 0.5f) * 0.14f * dt;
      sp.vz = sp.vz * drag + (GlRand01() - 0.5f) * 0.14f * dt;
      sp.phase += 1.45f * dt;
      if (sp.y < 0.02f || sp.phase >= 5.10f) {
        sp.active = false;
        WriteParticleQuad(base, g_gl2_csparks_vb_addr, i + 1u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
        continue;
      }
      const float env = std::clamp((std::sin(sp.phase * 1.15f) + 0.55f) * (1.0f - sp.phase / 5.10f), 0.0f, 1.0f);
      const float twinkle = 0.35f + 0.65f * GlRand01();
      const float sz = sp.size * (0.75f + 0.55f * twinkle);
      const uint32_t alpha = static_cast<uint32_t>(std::clamp(env * twinkle * 255.0f, 0.0f, 255.0f));
      WriteParticleQuad(base, g_gl2_csparks_vb_addr, i + 1u, sp.x, sp.y, sp.z,
                        rx * sz, ry * sz, rz * sz, ux * sz, uy * sz, uz * sz,
                        (alpha << 24) | g_tables.frozen_peaks->spark_colors[sp.col_idx & 7u]);
    }
  }

  // 11. Live Mirrored Fighter Reflections (BC shallow lagoon water; GL2 ice uses real planar mirror RT 0xD2F80041)
  if (g_fighter_refl_vb_addr != 0u && IsGuestRwMapped(g_fighter_refl_vb_addr, 8u * 4u * 20u)) {
    const bool show_gl2 = false;
    const bool show_bc  = (g_active_stage_kind == 2u && in_fight);
    for (uint32_t q = 1u; q < 8u; ++q) {
      WriteParticleQuad(base, g_fighter_refl_vb_addr, q, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0u);
    }
    if (show_gl2 || show_bc) {
      for (uint32_t p = 0; p < 2u; ++p) {
        if (!fvalid[p]) continue;
        const float px = fpos[p][0], py = fpos[p][1], pz = fpos[p][2];
        if (show_bc && py > 0.24f) continue;  // on BC, show reflections ONLY in/over shallow water!
        const float surf_y = show_gl2 ? std::max(0.058f, std::min(py, 0.14f) + 0.036f) : 0.115f;
        const float h_above = std::max(0.0f, py - surf_y);
        const float h_fade = std::clamp(1.0f - h_above * 0.35f, 0.15f, 1.0f);
        // Stretch mirrored reflection away from camera view direction along the reflective plane
        float vx = px - eye[0], vz = pz - eye[2];
        const float vlen = std::sqrt(vx * vx + vz * vz);
        if (vlen > 1e-4f) { vx /= vlen; vz /= vlen; } else { vx = 0.0f; vz = 1.0f; }
        const float len_refl = 0.92f + 0.18f * h_above;
        const float cx = px + vx * (0.48f + 0.22f * h_above);
        const float cz = pz + vz * (0.48f + 0.22f * h_above);
        const uint32_t rgb = show_gl2 ? 0x00244A6Eu : 0x001B5872u;
        const uint32_t a_body = static_cast<uint32_t>((show_gl2 ? 120.0f : 96.0f) * h_fade);
        const uint32_t a_foot = static_cast<uint32_t>((show_gl2 ? 95.0f : 78.0f) * h_fade);
        WriteFlatGroundQuad(base, g_fighter_refl_vb_addr, 1u + p, cx, surf_y, cz, vx, vz, 0.44f, len_refl, (a_body << 24) | rgb);
        WriteFlatGroundQuad(base, g_fighter_refl_vb_addr, 3u + p, px, surf_y + 0.002f, pz, vx, vz, 0.38f, 0.38f, (a_foot << 24) | rgb);
      }
    }
  }

  // 12. Aquarium (stage_SEA, kind == 3): Fish schools, Sharks, 11m Whale Shark, Special Swimmer,
  //     10 Pulsing Jellyfish, 4 Interactive Hanging Chains, 8 UV-scrolling God-Rays, Ocean Surface,
  //     Seafloor Caustics, 5 Swaying Kelp Clusters, and 96 Rising Underwater Air Bubbles!
  if (g_active_stage_kind == 3u) {
    // 12a. 8 Volumetric Underwater God-Ray Curtains (exact DOA2.xbe 0x77ED48 UV scroll speeds!)
    if (!resim && g_sea_env[0].vb_addr != 0u && !g_sea_env[0].base_verts.empty() &&
        IsGuestRwMapped(g_sea_env[0].vb_addr, g_sea_env[0].n_verts * 20u)) {
      const auto& drift = g_tables.aquarium->godray_drift;
      const float frames = static_cast<float>(g_particle_frame);
      for (size_t i = 0; i < g_sea_env[0].base_verts.size(); ++i) {
        const auto& bv = g_sea_env[0].base_verts[i];
        const uint32_t raw_a = (bv.col >> 24) & 0xFFu;
        const uint32_t ci = (raw_a >= 0xE0u && raw_a < 0xE8u) ? (raw_a - 0xE0u) : 0u;
        const float du = std::fmod(frames * drift[ci] * 1.4f, 1.0f);
        const float shimmer = 0.72f + 0.28f * std::sin(t * 1.15f + static_cast<float>(ci) * 0.95f + bv.x * 0.08f);
        const uint32_t r8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>((bv.col >> 16) & 0xFFu) * shimmer));
        const uint32_t g8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>((bv.col >> 8)  & 0xFFu) * shimmer));
        const uint32_t b8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>(bv.col & 0xFFu) * shimmer));
        const uint32_t vo = g_sea_env[0].vb_addr + static_cast<uint32_t>(i + 1u) * 20u;
        StoreBe32(base, vo + 12u, 0xFF000000u | (r8 << 16) | (g8 << 8) | b8);
        StoreBe16(base, vo + 16u, FloatToHalf(bv.u + du));
        StoreBe16(base, vo + 18u, FloatToHalf(bv.v));
      }
    }

    // 12b. Rippling Overhead Ocean Water Surface (obj[12], y=12.28)
    if (!resim && g_sea_env[1].vb_addr != 0u && !g_sea_env[1].base_verts.empty() &&
        IsGuestRwMapped(g_sea_env[1].vb_addr, g_sea_env[1].n_verts * 20u)) {
      const float du = std::fmod(t * 0.022f, 1.0f);
      const float dv = std::fmod(t * 0.014f, 1.0f);
      for (size_t i = 0; i < g_sea_env[1].base_verts.size(); ++i) {
        const auto& bv = g_sea_env[1].base_verts[i];
        const float wave_y = 0.14f * std::sin(bv.x * 0.22f + t * 1.35f) * std::cos(bv.z * 0.20f - t * 1.05f);
        const uint32_t vo = g_sea_env[1].vb_addr + static_cast<uint32_t>(i + 1u) * 20u;
        StoreBeFloat(base, vo + 4u, bv.y + wave_y);
        StoreBe16(base, vo + 16u, FloatToHalf(bv.u + du + 0.015f * std::sin(t * 0.9f + bv.z * 0.15f)));
        StoreBe16(base, vo + 18u, FloatToHalf(bv.v + dv + 0.015f * std::cos(t * 0.8f + bv.x * 0.15f)));
      }
    }

    // 12c. 32-Frame Animated Seafloor Caustics (obj[15], 30Hz texture flipbook 0x77ECC0 + subtle pulse)
    if (!resim && g_sea_env[2].vb_addr != 0u && !g_sea_env[2].base_verts.empty() &&
        IsGuestRwMapped(g_sea_env[2].vb_addr, g_sea_env[2].n_verts * 20u)) {
      for (size_t i = 0; i < g_sea_env[2].base_verts.size(); ++i) {
        const auto& bv = g_sea_env[2].base_verts[i];
        const float pulse = 0.84f + 0.16f * std::sin(t * 2.0f + bv.x * 0.16f + bv.z * 0.16f);
        const uint32_t a8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>((bv.col >> 24) & 0xFFu) * pulse));
        const uint32_t r8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>((bv.col >> 16) & 0xFFu) * pulse));
        const uint32_t g8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>((bv.col >> 8)  & 0xFFu) * pulse));
        const uint32_t b8 = static_cast<uint32_t>(std::min(255.0f, static_cast<float>(bv.col & 0xFFu) * pulse));
        const uint32_t vo = g_sea_env[2].vb_addr + static_cast<uint32_t>(i + 1u) * 20u;
        StoreBe32(base, vo + 12u, (a8 << 24) | (r8 << 16) | (g8 << 8) | b8);
      }
    }

    // 12d. 5 Swaying Underwater Kelp / Coral Clusters (obj[88] at DOA2U 0x77EDF0 spots)
    if (!resim && g_sea_env[3].vb_addr != 0u && !g_sea_env[3].base_verts.empty() &&
        IsGuestRwMapped(g_sea_env[3].vb_addr, g_sea_env[3].n_verts * 20u)) {
      const float sway_a = std::sin(t * 0.85f) * 0.085f;
      const float sway_b = std::cos(t * 1.15f) * 0.070f;
      for (size_t i = 0; i < g_sea_env[3].base_verts.size(); ++i) {
        const auto& bv = g_sea_env[3].base_verts[i];
        const float h = std::clamp(bv.y + 0.85f, 0.0f, 1.0f);
        const float w = h * h;
        const float dx = (sway_a + 0.035f * std::sin(t * 1.6f + bv.z * 0.5f)) * w;
        const float dz = (sway_b + 0.030f * std::cos(t * 1.4f + bv.x * 0.5f)) * w;
        const uint32_t vo = g_sea_env[3].vb_addr + static_cast<uint32_t>(i + 1u) * 20u;
        StoreBeFloat(base, vo + 0u, bv.x + dx);
        StoreBeFloat(base, vo + 8u, bv.z + dz);
      }
    }

    // 12e. ALL 38 Authentic DOA2U Fish Schools across ALL 18 Species (557 fish, 0x780378 splines + 0x225960 sightline fade!)
    //      DOA2U renders static stage_SEA.xpr meshes with MtxTranslate(0, +1.0f, 0) (0x228FF0 line 94), while
    //      fish/sharks/turtle/jellyfish render in DOA2U world space (MtxLoad without +1.0f). Since 03_aquarium_sea/stage.tp
    //      is built in stage_SEA.xpr local space (glass floor y=0..1, seabed y=-0.93..-0.41), subtract 1.0f from world Y!
    constexpr float kSeaWorldYOff = -1.0f;
    const AquariumTables& sea = *g_tables.aquarium;
    for (uint32_t si = 0; si < kFishSchools; ++si) {
      const auto& sc = sea.schools[si];
      auto& slot = g_sea_fish_species[sc.species_idx];
      if (slot.vb_addr == 0u || slot.tpl.empty()) continue;
      if (!IsGuestRwMapped(slot.vb_addr, (1u + slot.n_copies * slot.unit_nv) * 20u)) continue;

      const Point* pts = &sea.school_paths[sc.pt_start];
      const int n_pts = static_cast<int>(sc.pt_count);
      const float fn_pts = static_cast<float>(n_pts);
      auto& school = g_sea_schools[si];
      const auto& motion = (sc.speed < 0.002f) ? sea.motion_under_glass : sea.motion_open_water;
      if (!school.inited) {
        doa4::sea_fish::Init(school, motion, sc.count, sc.init_u, sc.spread_xz, sc.spread_y, 0x13572468u + si * 0x9E3779B9u);
      }
      doa4::sea_fish::Step(school, motion, fn_pts, sc.spread_y, dt * 60.0f);
      if (school.count == 0u) continue;

      // Exact DOA2U 0x225E00 school-centroid sightline fade check (mid-school point + bounding radius * 1.4)
      float p_head[3], p_mid[3], p_tail[3], tan_tmp[3];
      EvalClosedCatmullRom(pts, n_pts, school.fish[0].u / fn_pts, p_head, tan_tmp);
      EvalClosedCatmullRom(pts, n_pts, school.fish[school.count / 2u].u / fn_pts, p_mid, tan_tmp);
      EvalClosedCatmullRom(pts, n_pts, school.fish[school.count - 1u].u / fn_pts, p_tail, tan_tmp);
      p_head[1] += kSeaWorldYOff;
      p_mid[1]  += kSeaWorldYOff;
      p_tail[1] += kSeaWorldYOff;
      const float d1 = std::sqrt((p_head[0] - p_mid[0]) * (p_head[0] - p_mid[0]) +
                                 (p_head[1] - p_mid[1]) * (p_head[1] - p_mid[1]) +
                                 (p_head[2] - p_mid[2]) * (p_head[2] - p_mid[2]));
      const float d2 = std::sqrt((p_tail[0] - p_mid[0]) * (p_tail[0] - p_mid[0]) +
                                 (p_tail[1] - p_mid[1]) * (p_tail[1] - p_mid[1]) +
                                 (p_tail[2] - p_mid[2]) * (p_tail[2] - p_mid[2]));
      const float school_rad = std::max(0.85f, std::max(d1, d2) * 1.35f + sc.spread_xz);
      const bool blocked = in_fight && SeaSightlineBlocked(eye, fpos, fvalid, p_mid[0], p_mid[1], p_mid[2], school_rad);
      if (!sim_paused) {
        g_sea_school_alpha[si] = std::clamp(g_sea_school_alpha[si] + (blocked ? -0.10f : 0.10f), 0.0f, 1.0f);
      }
      const float s_alpha = g_sea_school_alpha[si];
      // Species 12 to 17 are one picture on a flat card: nothing to bend, so they always turn as retail's fish do.
      const bool bends = DOA4_SEA_FISH_BEND != 0 && sc.species_idx < 12u;

      for (uint32_t mi = 0; mi < school.count; ++mi) {
        const auto& fish = school.fish[mi];
        const uint32_t copy_idx = static_cast<uint32_t>(sc.copy_offset) + mi;
        const float h0 = hash01(si * 97u + mi * 31u + 1u);
        const float h3 = hash01(si * 97u + mi * 31u + 4u);
        float pos[3], tanv[3];
        EvalClosedCatmullRom(pts, n_pts, fish.u / fn_pts, pos, tanv);
        const float horiz = std::max(1e-4f, std::sqrt(tanv[0] * tanv[0] + tanv[2] * tanv[2]));
        const float fx_dir = tanv[0] / horiz;
        const float fz_dir = tanv[2] / horiz;
        const float fsc = sc.scale_min + (sc.scale_max - sc.scale_min) * h3;
        // Its place in the school: beside, above and ahead of the path point, in the fish's own scale (0x225E00)
        const float tlen = std::max(1e-4f, std::sqrt(horiz * horiz + tanv[1] * tanv[1]));
        const float tc = horiz / tlen, ts = tanv[1] / tlen;
        const float o_side = fish.off[0] * fsc, o_up = fish.off[1] * fsc, o_fwd = fish.off[2] * fsc;
        const float o_h = o_fwd * tc - o_up * ts;
        const float px = pos[0] + fz_dir * o_side + fx_dir * o_h;
        float py = pos[1] + kSeaWorldYOff + o_up * tc + o_fwd * ts;
        const float pz = pos[2] - fx_dir * o_side + fz_dir * o_h;
        if (si < 6u) {
          // Under-glass seabed schools (clownfish & butterflyfish): strictly between seabed (-0.72) and glass floor!
          const float r_xz = std::sqrt(px * px + pz * pz);
          const float glass_y = std::max(0.0f, (r_xz - 5.0f) * 0.20f);
          py = std::clamp(py, -0.72f, glass_y - 0.20f);
        }
        const float pitch = -std::atan2(tanv[1], horiz);
        // The tail beats on the distance swum, so a fish that bursts beats faster and one that brakes slower (0x2243F0).
        const float heading = std::atan2(tanv[0], tanv[2]);
        if (bends) {
          const float wag = 0.06f * std::sin(fish.swim * (10.5f + h3 * 4.0f) + h0 * 6.283f);
          WriteSeaSwimmerCopy(base, slot, copy_idx, px, py, pz, heading + wag, pitch, 0.0f, fsc, fsc, fsc,
                              0.045f, fish.swim * (11.0f + h3 * 3.0f) + h0 * 6.283f, 7.5f, s_alpha);
        } else {
          // 0x2243F0: every species turns from side to side by a sine whose phase moves on at the school's speed.
          constexpr float kTurn = 6.2831853f;
          const float wag = (sea.fish_wag.turn / 65536.0f * kTurn) *
                            std::sin(fish.swim * 60.0f * (sea.fish_wag.beat / 65536.0f * kTurn) + h0 * kTurn);
          WriteSeaSwimmerCopy(base, slot, copy_idx, px, py, pz, heading, pitch, 0.0f, fsc, fsc, fsc,
                              0.0f, 0.0f, 0.0f, s_alpha, wag);
        }
      }
    }

    // 12f. ALL 4 Big Swimmers (3 Sharks obj[34,36,38] + 11m Whale Shark obj[47]) with:
    //      - Exact DOA2U 0x780390 splines & 3-segment flex curvature
    //      - TRUE 5-pose APV morph target blending (sSEA_dat.bin sub[4,8,12,16])
    //      - Random 120-frame barrel rolls on sharks (0x226310)
    //      - Camera proximity & camera-to-fighter sightline fade (0x226800)
    //      - Additive 30Hz 32-frame projected caustic dorsal overlays (obj[113,115,117,119], sub[5,9,13,17])!
    {
      static constexpr float kBigInitU[4] = { 0.4f, 3.6f, 6.8f, 4.0f };
      auto norm3 = [](float v[3]) {
        const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (l > 1e-5f) { v[0] /= l; v[1] /= l; v[2] /= l; }
      };
      auto cross3 = [](const float a[3], const float b[3], float out[3]) {
        out[0] = a[1] * b[2] - a[2] * b[1];
        out[1] = a[2] * b[0] - a[0] * b[2];
        out[2] = a[0] * b[1] - a[1] * b[0];
      };

      for (uint32_t bi = 0; bi < kBigSwimmers; ++bi) {
        const auto& desc = sea.big_swimmers[bi];
        auto& st = g_sea_big_state[bi];
        if (!st.inited) {
          st.inited = true;
          st.u = kBigInitU[bi];
          st.phase_angle = static_cast<float>(bi) * 16384.0f;
          st.roll_dir = 0;
          st.roll_prog = 0.0f;
          st.alpha = 1.0f;
          st.rng = 0x13572468u + bi * 0x9E3779B9u;
        }
        const Point* pts = &sea.big_paths[desc.pt_start];
        const int n_pts = static_cast<int>(desc.pt_count);
        const float fn_pts = static_cast<float>(n_pts);

        if (!sim_paused) {
          const float df = dt * 60.0f;
          st.u = std::fmod(st.u + desc.speed * df, fn_pts);
          if (st.u < 0.0f) st.u += fn_pts;
          st.phase_angle = std::fmod(st.phase_angle + static_cast<float>(desc.freq) * df, 65536.0f);
          if (desc.can_roll) {
            if (st.roll_dir == 0) {
              st.rng = st.rng * 1664525u + 1013904223u;
              if (((st.rng >> 16) & 0x1FFu) == 0u) {
                st.roll_dir = ((st.rng >> 25) & 1u) ? 1 : -1;
                st.roll_prog = 0.0f;
              }
            } else {
              st.roll_prog += (1.0f / 120.0f) * df;
              if (st.roll_prog >= 1.0f) {
                st.roll_dir = 0;
                st.roll_prog = 0.0f;
              }
            }
          }
        }

        // Exact DOA2U 0x226310 3-segment spline sampling + sinusoidal body wave!
        float sp_pts[4][3], tan_tmp[3];
        for (int k = 0; k < 4; ++k) {
          const float uk = (st.u + static_cast<float>(k) * desc.speed * 20.0f) / fn_pts;
          EvalClosedCatmullRom(pts, n_pts, uk, sp_pts[k], tan_tmp);
          sp_pts[k][1] += kSeaWorldYOff;
        }
        float seg_pos[3][3];
        for (int k = 0; k < 3; ++k) {
          float fdir[3] = { sp_pts[k + 1][0] - sp_pts[k][0],
                            sp_pts[k + 1][1] - sp_pts[k][1],
                            sp_pts[k + 1][2] - sp_pts[k][2] };
          norm3(fdir);
          float wup[3] = { 0.0f, 1.0f, 0.0f };
          float rdir[3], udir[3];
          cross3(wup, fdir, rdir);
          norm3(rdir);
          cross3(fdir, rdir, udir);
          norm3(udir);
          const float ph_rad = (st.phase_angle + static_cast<float>(desc.freq * k * 20)) * (6.2831853f / 65536.0f);
          const float wave = std::sin(ph_rad) * desc.amp;
          const float ox = (desc.axis != 0u) ? wave : 0.0f;
          const float oy = (desc.axis == 0u) ? wave : 0.0f;
          seg_pos[k][0] = sp_pts[k][0] + rdir[0] * ox + udir[0] * oy;
          seg_pos[k][1] = sp_pts[k][1] + rdir[1] * ox + udir[1] * oy;
          seg_pos[k][2] = sp_pts[k][2] + rdir[2] * ox + udir[2] * oy;
        }

        // Build orthonormal basis from segment 0 -> segment 1
        float fwd[3] = { seg_pos[1][0] - seg_pos[0][0],
                         seg_pos[1][1] - seg_pos[0][1],
                         seg_pos[1][2] - seg_pos[0][2] };
        norm3(fwd);
        float wup[3] = { 0.0f, 1.0f, 0.0f };
        float right[3], up[3];
        cross3(wup, fwd, right);
        norm3(right);
        cross3(fwd, right, up);
        norm3(up);

        // Apply smooth 360-degree barrel roll around local forward (+Z) axis if rolling (0x226310 lines 144-153)
        if (st.roll_dir != 0) {
          const float roll_ang = (0.5f - 0.5f * std::cos(st.roll_prog * 3.1415926f)) * 6.2831853f * static_cast<float>(st.roll_dir);
          const float cr = std::cos(roll_ang), sr = std::sin(roll_ang);
          float nr[3], nu[3];
          for (int c = 0; c < 3; ++c) {
            nr[c] = right[c] * cr + up[c] * sr;
            nu[c] = -right[c] * sr + up[c] * cr;
          }
          for (int c = 0; c < 3; ++c) { right[c] = nr[c]; up[c] = nu[c]; }
        }

        // Project seg_pos[2] into local space of seg_pos[0] to derive exact DOA2U morph weights (0x226310 lines 154-216)!
        const float rel2[3] = { seg_pos[2][0] - seg_pos[0][0],
                                seg_pos[2][1] - seg_pos[0][1],
                                seg_pos[2][2] - seg_pos[0][2] };
        const float mx = std::clamp((rel2[0] * right[0] + rel2[1] * right[1] + rel2[2] * right[2]) * 2.5f, -1.5f, 1.5f);
        const float my = std::clamp((rel2[0] * up[0]    + rel2[1] * up[1]    + rel2[2] * up[2])    * 2.5f, -1.5f, 1.5f);
        const uint32_t px_idx = (mx > 0.0f) ? 3u : ((mx < 0.0f) ? 4u : 0u);
        const uint32_t py_idx = (my > 0.0f) ? 2u : ((my < 0.0f) ? 1u : 0u);
        const float wx = std::fabs(mx);
        const float wy = std::fabs(my);
        const float w0 = 1.0f - wx - wy;

        // Exact DOA2U 0x226800 camera-proximity & camera-to-fighter sightline fade!
        const bool blocked = in_fight && SeaSightlineBlocked(eye, fpos, fvalid, seg_pos[0][0], seg_pos[0][1], seg_pos[0][2], desc.fade_r);
        if (!sim_paused) {
          st.alpha = std::clamp(st.alpha + (blocked ? -0.10f : 0.10f), 0.0f, 1.0f);
        }

        // Body mesh (slots 1..4)
        const Shape& body = sea.big_bodies[bi];
        WriteSeaMorphCopyBasis(base, g_sea_swimmers[1u + bi], body.points,
                               body.Pose(0), w0,
                               body.Pose(px_idx), wx,
                               body.Pose(py_idx), wy,
                               seg_pos[0], right, up, fwd, desc.scale, st.alpha, false, 0.0f);
        // Additive 30Hz projected caustic dorsal overlay (slots 8..11, exact DOA2U 0x226800: max(0, up.y)*0.5!)
        const float caust_inten = (st.alpha >= 0.99f) ? (std::clamp(up[1], 0.0f, 1.0f) * 0.50f) : 0.0f;
        const Shape& caustic = sea.big_caustics[bi];
        WriteSeaMorphCopyBasis(base, g_sea_swimmers[8u + bi], caustic.points,
                               caustic.Pose(0), w0,
                               caustic.Pose(px_idx), wx,
                               caustic.Pose(py_idx), wy,
                               seg_pos[0], right, up, fwd, desc.scale, caust_inten, true, 0.003f * desc.scale);
      }
    }

    // 12f2. Special Swimmer obj[50] (Sea Turtle / Manta Ray): Exact DOA2U 16-State AI (0x226D50)
    //       + True 11-Pose APV Morph Blending (sSEA_dat.bin sub[18]) + Sightline Fade!
    if (g_sea_swimmers[7].vb_addr != 0u && !g_sea_swimmers[7].tpl.empty()) {
      auto& sp = g_sea_special;
      const SpecialMotion& motion = sea.special_motion;
      if (!sp.inited) {
        sp.inited = true;
        sp.wp_idx = 2u;
        sp.pos[0] = sea.special_waypoints[2][0];
        sp.pos[1] = sea.special_waypoints[2][1] + kSeaWorldYOff;
        sp.pos[2] = sea.special_waypoints[2][2];
        sp.wp_idx = 3u;
        sp.tgt[0] = sea.special_waypoints[3][0];
        sp.tgt[1] = sea.special_waypoints[3][1] + kSeaWorldYOff;
        sp.tgt[2] = sea.special_waypoints[3][2];
        sp.vel[0] = sp.vel[1] = sp.vel[2] = 0.0f;
        sp.yaw = std::atan2(sp.tgt[0] - sp.pos[0], sp.tgt[2] - sp.pos[2]);
        sp.pitch = 0.0f;
        sp.state = 2u;
        sp.t_state = 0.0f;
        sp.morph_mode = 0u;
        sp.morph_w = 0.0f;
        sp.alpha = 1.0f;
      }
      auto sp_rand = [&]() -> uint32_t {
        sp.rng = sp.rng * 1664525u + 1013904223u;
        return (sp.rng >> 16) & 0x7FFFu;
      };
      auto wrap_pi = [](float a) -> float {
        while (a >  3.1415926f) a -= 6.2831853f;
        while (a < -3.1415926f) a += 6.2831853f;
        return a;
      };
      if (!sim_paused) {
        const float df = dt * 60.0f;
        // Integrate position, global drag & greatest speed
        for (int c = 0; c < 3; ++c) {
          sp.pos[c] += sp.vel[c] * df;
          sp.vel[c] *= std::pow(motion.drag, df);
        }
        const float vlen = std::sqrt(sp.vel[0] * sp.vel[0] + sp.vel[1] * sp.vel[1] + sp.vel[2] * sp.vel[2]);
        if (vlen > motion.fastest) {
          const float s = motion.fastest / vlen;
          sp.vel[0] *= s; sp.vel[1] *= s; sp.vel[2] *= s;
        }
        const float dx = sp.tgt[0] - sp.pos[0];
        const float dy = sp.tgt[1] - sp.pos[1];
        const float dz = sp.tgt[2] - sp.pos[2];
        const float dist_tgt = std::sqrt(dx * dx + dy * dy + dz * dz);
        const float hdist_tgt = std::max(1e-4f, std::sqrt(dx * dx + dz * dz));
        const float want_yaw = std::atan2(dx, dz);
        const float want_pitch = std::atan2(dy, hdist_tgt);
        const float fwd_x = std::cos(sp.pitch) * std::sin(sp.yaw);
        const float fwd_y = std::sin(sp.pitch);
        const float fwd_z = std::cos(sp.pitch) * std::cos(sp.yaw);
        const float rx_dir = std::cos(sp.yaw), rz_dir = -std::sin(sp.yaw);

        auto advance_wp_if_near = [&]() {
          if (dist_tgt < 4.5f) {
            sp.wp_idx = (sp.wp_idx + 1u) % uint32_t(sea.special_waypoints.size());
            sp.tgt[0] = sea.special_waypoints[sp.wp_idx][0];
            sp.tgt[1] = sea.special_waypoints[sp.wp_idx][1] + kSeaWorldYOff;
            sp.tgt[2] = sea.special_waypoints[sp.wp_idx][2];
          }
        };

        switch (sp.state) {
          case 0:  // Idle hover gentle wing pulse
            sp.t_state = std::min(1.0f, sp.t_state + 0.008333f * df);
            sp.morph_mode = 0u;
            sp.morph_w = 0.125f - 0.125f * std::cos(sp.t_state * 6.2831853f);
            if (sp.t_state >= 1.0f) {
              sp.t_state = 0.0f;
              sp.state = (dist_tgt >= 3.0f) ? 6u : (((sp_rand() & 3u) != 0u) ? 1u : 0u);
            }
            break;
          case 1:  // Smoothly turn toward next waypoint
            advance_wp_if_near();
            sp.t_state = std::min(1.0f, sp.t_state + 0.008333f * df);
            sp.yaw = wrap_pi(sp.yaw + wrap_pi(want_yaw - sp.yaw) * 0.045f * df);
            sp.pitch += (want_pitch - sp.pitch) * 0.045f * df;
            sp.morph_mode = 0u;
            sp.morph_w = 0.0f;
            if (sp.t_state >= 1.0f) { sp.state = 2u; sp.t_state = 0.0f; }
            break;
          case 2:  // Power thrust stroke
            sp.t_state = std::min(1.0f, sp.t_state + 0.016667f * df);
            sp.yaw = wrap_pi(sp.yaw + wrap_pi(want_yaw - sp.yaw) * 0.06f * df);
            sp.pitch += (want_pitch - sp.pitch) * 0.06f * df;
            for (int c = 0; c < 3; ++c) sp.vel[c] *= std::pow(motion.brake, df);
            sp.vel[0] += fwd_x * motion.thrust * df;
            sp.vel[1] += fwd_y * motion.thrust * df;
            sp.vel[2] += fwd_z * motion.thrust * df;
            sp.morph_mode = 0u;
            sp.morph_w = 0.5f * (1.0f - std::cos(sp.t_state * 3.1415926f));
            if (sp.t_state >= 1.0f) { sp.state = 3u; sp.t_state = 0.0f; sp.morph_w = 1.0f; }
            break;
          case 3:  // Glide cruise
            sp.morph_mode = 0u;
            sp.morph_w = 1.0f;
            if (dist_tgt < 5.0f) {
              sp.t_state = 0.0f;
              sp.state = ((sp_rand() & 7u) < 5u) ? 15u : 14u;
            } else if (vlen < motion.slow) {
              sp.t_state = 0.0f;
              sp.state = 5u;
            }
            break;
          case 4:  // Slowdown recovery stroke
            sp.t_state = std::min(1.0f, sp.t_state + 0.016667f * df);
            for (int c = 0; c < 3; ++c) sp.vel[c] *= std::pow(motion.brake, df);
            sp.morph_mode = 0u;
            sp.morph_w = 0.5f * (1.0f + std::cos(sp.t_state * 3.1415926f));
            if (sp.t_state >= 1.0f) {
              sp.t_state = 0.0f;
              sp.morph_w = 0.0f;
              sp.state = ((sp_rand() & 3u) == 0u) ? 1u : 6u;
            }
            break;
          case 5:  // Wing reset -> next thrust stroke
            sp.t_state = std::min(1.0f, sp.t_state + 0.016667f * df);
            sp.morph_mode = 0u;
            sp.morph_w = 0.5f * (1.0f + std::cos(sp.t_state * 3.1415926f));
            if (sp.t_state >= 1.0f) {
              sp.t_state = 0.0f;
              sp.morph_w = 0.0f;
              const float dot_t = dx * fwd_x + dy * fwd_y + dz * fwd_z;
              sp.state = (dot_t < 0.0f) ? 1u : 2u;
            }
            break;
          case 6:  // Level out pitch
            sp.t_state = std::min(1.0f, sp.t_state + 0.016667f * df);
            sp.pitch *= std::pow(0.92f, df);
            for (int c = 0; c < 3; ++c) sp.vel[c] *= std::pow(motion.idle_brake, df);
            if (sp.t_state >= 1.0f) { sp.state = 7u; sp.t_state = 0.0f; sp.morph_mode = 0u; sp.morph_w = 0.0f; }
            break;
          case 7:  // Hover decision
            if (dist_tgt >= 2.5f) {
              sp.state = 1u;
            } else {
              const uint32_t r = sp_rand() % 12u;
              sp.state = (r < 6u) ? static_cast<uint8_t>(8u + r) : ((r == 6u) ? 1u : 0u);
            }
            sp.t_state = 0.0f;
            break;
          case 8: case 9: case 10: case 11: case 12: case 13: {
            // Subtle hover drifts with exact morph modes 1..4 (poses 7..10!)
            sp.t_state = std::min(1.0f, sp.t_state + 0.008333f * df);
            for (int c = 0; c < 3; ++c) sp.vel[c] *= std::pow(motion.idle_brake, df);
            const float impulse = (sp.t_state < 0.5f) ? (motion.drift * df) : 0.0f;
            if (sp.state == 8u)       { sp.morph_mode = 2u; sp.morph_w = 0.5f - 0.5f * std::cos(sp.t_state * 6.2831853f); sp.vel[0] += fwd_x * impulse; sp.vel[2] += fwd_z * impulse; }
            else if (sp.state == 9u)  { sp.morph_mode = 1u; sp.morph_w = 0.5f - 0.5f * std::cos(sp.t_state * 6.2831853f); sp.vel[0] -= fwd_x * impulse; sp.vel[2] -= fwd_z * impulse; }
            else if (sp.state == 10u) { sp.morph_mode = 4u; sp.morph_w = 0.5f - 0.5f * std::cos(sp.t_state * 6.2831853f); sp.vel[0] += rx_dir * impulse; sp.vel[2] += rz_dir * impulse; }
            else if (sp.state == 11u) { sp.morph_mode = 3u; sp.morph_w = 0.5f - 0.5f * std::cos(sp.t_state * 6.2831853f); sp.vel[0] -= rx_dir * impulse; sp.vel[2] -= rz_dir * impulse; }
            else if (sp.state == 12u) { sp.morph_mode = 0u; sp.morph_w = 0.25f - 0.25f * std::cos(sp.t_state * 6.2831853f); sp.vel[1] += impulse * 0.5f; }
            else                      { sp.morph_mode = 0u; sp.morph_w = 0.0f; sp.vel[1] -= impulse * 0.5f; }
            if (sp.t_state >= 1.0f) { sp.state = 7u; sp.t_state = 0.0f; sp.morph_mode = 0u; sp.morph_w = 0.0f; }
            break;
          }
          case 14:  // Arrival brake & level
            sp.t_state = std::min(1.0f, sp.t_state + 0.011111f * df);
            sp.pitch *= std::pow(0.92f, df);
            for (int c = 0; c < 3; ++c) sp.vel[c] *= std::pow(motion.brake, df);
            sp.morph_mode = 0u;
            sp.morph_w = 0.5f * (1.0f + std::cos(sp.t_state * 3.1415926f));
            if (sp.t_state >= 1.0f) { sp.state = 7u; sp.t_state = 0.0f; sp.morph_w = 0.0f; }
            break;
          case 15:  // Arrival turn directly onto next waypoint
            advance_wp_if_near();
            sp.t_state = std::min(1.0f, sp.t_state + 0.016667f * df);
            sp.yaw = wrap_pi(sp.yaw + wrap_pi(want_yaw - sp.yaw) * 0.06f * df);
            sp.pitch += (want_pitch - sp.pitch) * 0.06f * df;
            sp.morph_mode = 0u;
            sp.morph_w = 0.5f * (1.0f + std::cos(sp.t_state * 3.1415926f));
            if (sp.t_state >= 1.0f) { sp.state = 2u; sp.t_state = 0.0f; sp.morph_w = 0.0f; }
            break;
          default:
            sp.state = 1u;
            sp.t_state = 0.0f;
            break;
        }
        const bool sp_blocked = in_fight && SeaSightlineBlocked(eye, fpos, fvalid, sp.pos[0], sp.pos[1], sp.pos[2], 2.5f);
        sp.alpha = std::clamp(sp.alpha + (sp_blocked ? -0.10f : 0.10f), 0.0f, 1.0f);
      }

      // Build basis from (yaw, pitch)
      const float cp = std::cos(sp.pitch), s_p = std::sin(sp.pitch);
      const float cy = std::cos(sp.yaw),   sy = std::sin(sp.yaw);
      const float fwd[3]   = { cp * sy, s_p, cp * cy };
      const float right[3] = { cy, 0.0f, -sy };
      const float up[3]    = { -s_p * sy, cp, -s_p * cy };

      // Exact DOA2U 0x226D50 lines 720-785 11-pose APV morph blend!
      uint32_t pA = 1u, pB = 1u;
      float wA = 1.0f, wB = 0.0f;
      if (sp.morph_mode == 0u) {
        const float w = std::clamp(sp.morph_w, 0.0f, 1.0f);
        if (w < 0.25f)      { pA = 1u; pB = 2u; wB = w * 4.0f; wA = 1.0f - wB; }
        else if (w < 0.50f) { pA = 2u; pB = 3u; wB = (w - 0.25f) * 4.0f; wA = 1.0f - wB; }
        else if (w < 0.75f) { pA = 3u; pB = 4u; wB = (w - 0.50f) * 4.0f; wA = 1.0f - wB; }
        else                { pA = 4u; pB = 5u; wB = (w - 0.75f) * 4.0f; wA = 1.0f - wB; }
      } else if (sp.morph_mode >= 1u && sp.morph_mode <= 4u) {
        pA = 1u;
        pB = 6u + sp.morph_mode;  // poses 7, 8, 9, 10
        wB = std::clamp(sp.morph_w, 0.0f, 1.0f);
        wA = 1.0f - wB;
      }
      WriteSeaMorphCopyBasis(base, g_sea_swimmers[7], sea.special_body.points,
                             sea.special_body.Pose(pA), wA,
                             sea.special_body.Pose(pB), wB,
                             nullptr, 0.0f,
                             sp.pos, right, up, fwd, 1.0f, sp.alpha, false, 0.0f);
    }

    // 12g. 10 Pulsing Additive Jellyfish (exact DOA2.xbe 0x780440..0x7804D0 positions + FUN_00224CA0 squash/stretch!)
    for (uint32_t ji = 0; ji < 10u; ++ji) {
      const float ph = t * 2.25f + static_cast<float>(ji) * 0.87f;
      const float s = std::sin(ph);
      const float sc_xz = ((s + 1.0f) * 0.5f + 1.0f) * 0.5f;
      const float sc_y  = (s - 1.0f) * -0.5f * 0.5f + 0.75f;
      const float base_sc = 0.92f + 0.22f * static_cast<float>(ji % 4u) / 3.0f;
      const float jx = sea.jellyfish[ji][0] + 0.45f * std::sin(t * 0.42f + static_cast<float>(ji) * 1.3f);
      const float jy = sea.jellyfish[ji][1] + kSeaWorldYOff + 0.55f * std::sin(t * 0.65f + static_cast<float>(ji) * 0.9f) + 0.14f * std::max(0.0f, -s);
      const float jz = sea.jellyfish[ji][2] + 0.45f * std::cos(t * 0.38f + static_cast<float>(ji) * 1.1f);
      const float yaw = static_cast<float>(ji) * 0.7f + t * 0.15f;
      const float pitch = 0.12f * std::sin(t * 0.55f + static_cast<float>(ji));
      const float roll  = 0.12f * std::cos(t * 0.48f + static_cast<float>(ji));
      WriteSeaSwimmerCopy(base, g_sea_swimmers[5], ji, jx, jy, jz, yaw, pitch, roll,
                          sc_xz * base_sc, sc_y * base_sc, sc_xz * base_sc, 0.0f, 0.0f, 0.0f);
      WriteSeaSwimmerCopy(base, g_sea_swimmers[6], ji, jx, jy, jz, yaw, pitch, roll,
                          sc_xz * base_sc, sc_y * base_sc, sc_xz * base_sc, 0.0f, 0.0f, 0.0f);
      WriteSeaSwimmerCopy(base, g_sea_swimmers[12], ji, jx, jy, jz, yaw, pitch, roll,
                          sc_xz * base_sc, sc_y * base_sc, sc_xz * base_sc, 0.0f, 0.0f, 0.0f);
    }

    // 12h. 4 Interactive Hanging Chains + Tunnel Arch + Glass Tank Wall Hits (exact DOA2U 0x224EB0!)
    //      Triggers authentic env_SEA.wva SFX (0x1AB glass, 0x1AC chain rattle, 0x1AD arch clang) + spark bursts at the rings' height!
    const auto& anchors = sea.chain_anchors;
    const Tunnel& tunnel = sea.tunnel;
    const ChainMotion& swing = sea.chain_motion;
    for (uint32_t p = 0; p < 2u; ++p) {
      if (g_sea_wall_sfx_cd[p] > 0.0f) g_sea_wall_sfx_cd[p] = std::max(0.0f, g_sea_wall_sfx_cd[p] - dt);
    }
    if (in_fight && g_round_active_frames > 20u && !sim_paused) {
      for (uint32_t p = 0; p < 2u; ++p) {
        if (!fvalid[p] || !g_fighter_track[p].valid) continue;
        const uint32_t rec0 = (kFighterRecBaseAddr - 4u) + p * kFighterRecStride;
        const uint32_t sblk = 0x83101900u + p * 0x250u;
        const uint8_t cmode = base[rec0 + 0x44u];
        const uint8_t wstun = base[sblk + 0x92u];
        const bool wall_hit = (cmode == 1u || cmode == 4u || wstun != 0u);
        const bool wall_hit_edge = wall_hit && !g_sea_prev_wall_hit[p];
        g_sea_prev_wall_hit[p] = wall_hit;
        const float px = fpos[p][0], pz = fpos[p][2];

        // Rising-edge only (matches DOA2U 0x224EB0 single-frame wall-impact event; no multi-bonk during one stun,
        // and no walk-by chain brush trigger away from the hanging rings at tunnel.rings_z).
        if (wall_hit_edge && g_sea_wall_sfx_cd[p] <= 0.0f) {
          g_sea_wall_sfx_cd[p] = 0.25f;
          if (pz >= tunnel.end_z) {
            // Circular glass tank wall impact -> DOA2U cue 0x1AB (env_SEA[0])
            PlayCustomStageSfx(CustomSfxId::kSeaGlassHit, 0.36f);
          } else {
            int hit_chain = -1;
            for (uint32_t ci = 0; ci < 4u; ++ci) {
              if (px >= anchors[ci][1] && px <= anchors[ci][0]) {
                hit_chain = static_cast<int>(ci);
                break;
              }
            }
            if (hit_chain >= 0) {
              // Exact DOA2U 0x224EB0 hanging chain strike -> impulse + 3D spatial cue 0x1AC (emitter 0x371 is audio, not VFX).
              const float imp0 = swing.knock * (0.5f + hash01(g_particle_frame * 23u + p * 17u));
              const float imp1 = swing.knock * (0.5f + hash01(g_particle_frame * 31u + p * 29u));
              g_sea_chains[hit_chain].v0 = -imp0;
              g_sea_chains[hit_chain].v1 = -imp1;
              g_sea_chains[hit_chain].hit_cd = 0.50f;
              PlayCustomStageSfx(CustomSfxId::kSeaChainHit, 0.72f);
            } else if (px >= tunnel.left_x && px <= -tunnel.left_x &&
                       !((px >= anchors[3][0] && px <= anchors[2][1]) || (px >= anchors[1][0] && px <= anchors[0][1]))) {
              // Exact DOA2U 0x224EB0 tunnel arch metal strike -> 3D spatial cue 0x1AD (emitter 0x372 is audio, not VFX).
              PlayCustomStageSfx(CustomSfxId::kSeaArchHit, 0.52f);
            } else {
              PlayCustomStageSfx(CustomSfxId::kSeaGlassHit, 0.34f);
            }
          }
        }
      }
    }
    for (uint32_t ci = 0; ci < 4u; ++ci) {
      auto& ch = g_sea_chains[ci];
      if (!sim_paused) {
        if (ch.hit_cd > 0.0f) ch.hit_cd = std::max(0.0f, ch.hit_cd - dt);
        const float nv0 = (ch.a1 - ch.a0) * swing.follows + ch.v0 * swing.keeps + ch.a0 * swing.back;
        const float old_a0 = ch.a0;
        ch.v0 = nv0;
        ch.a0 = std::clamp(ch.a0 + ch.v0, -1.0f, 1.0f);
        const float nv1 = (old_a0 - ch.a1) * swing.follows + ch.a1 * swing.back + ch.v1 * swing.keeps;
        ch.v1 = nv1;
        ch.a1 = std::clamp(ch.a1 + ch.v1, -1.0f, 1.0f);
      }
      if (g_sea_swimmers[0].vb_addr != 0u && !g_sea_swimmers[0].tpl.empty()) {
        // Exact DOA2U 0x2252F0 + 0x02DC70 + 0x2251C0: 6 interlocking chain links along cubic Bezier catenary
        // between the anchor rings!
        const auto& slot = g_sea_swimmers[0];
        const float xA = anchors[ci][0];
        const float xB = anchors[ci][1];
        const float yAnchor = tunnel.rings_y + kSeaWorldYOff;  // the railing's rings
        const float zAnchor = tunnel.rings_z;
        const float ang0 = (ch.a0 + 0.025f * std::sin(t * 1.1f + static_cast<float>(ci))) * 1.309f;
        const float ang1 = (ch.a1 + 0.025f * std::cos(t * 1.0f + static_cast<float>(ci))) * 1.309f;
        constexpr float kCtrlDrop = 0.28f;
        const float P0[3] = { xA, yAnchor, zAnchor };
        const float C0[3] = { xA + (xB - xA) * 0.33f, yAnchor - kCtrlDrop * std::cos(ang0), zAnchor + kCtrlDrop * std::sin(ang0) };
        const float C1[3] = { xA + (xB - xA) * 0.67f, yAnchor - kCtrlDrop * std::cos(ang1), zAnchor + kCtrlDrop * std::sin(ang1) };
        const float P1[3] = { xB, yAnchor, zAnchor };

        float Q[7][3];
        for (uint32_t k = 0; k <= 6u; ++k) {
          const float u = static_cast<float>(k) / 6.0f;
          const float om = 1.0f - u;
          const float b0 = om * om * om;
          const float b1 = 3.0f * om * om * u;
          const float b2 = 3.0f * om * u * u;
          const float b3 = u * u * u;
          for (int c = 0; c < 3; ++c) {
            Q[k][c] = b0 * P0[c] + b1 * C0[c] + b2 * C1[c] + b3 * P1[c];
          }
        }
        // Check if obj[95] (fade group 4) is faded so hanging chains fade seamlessly with the railings!
        float chain_a = 1.0f;
        if (g_fade_active && g_fade_groups.size() >= 4u) {
          chain_a = g_fade_groups[3].alpha;
        }
        for (uint32_t li = 0; li < 6u; ++li) {
          const uint32_t copy_i = ci * 7u + li;
          if (copy_i >= slot.n_copies || slot.tpl.size() != slot.unit_nv) continue;
          const uint32_t base_v = 1u + copy_i * slot.unit_nv;
          if (chain_a <= 0.04f) {
            if (!resim) {
              for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
                StoreBeFloat(base, slot.vb_addr + (base_v + vi) * 20u + 4u, -500.0f);
              }
            }
            continue;
          }
          const float mx = 0.5f * (Q[li][0] + Q[li + 1u][0]);
          const float my = 0.5f * (Q[li][1] + Q[li + 1u][1]);
          const float mz = 0.5f * (Q[li][2] + Q[li + 1u][2]);
          float ax[3] = { Q[li][0] - Q[li + 1u][0], Q[li][1] - Q[li + 1u][1], Q[li][2] - Q[li + 1u][2] };
          const float seg_len = std::max(1e-4f, std::sqrt(ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2]));
          ax[0] /= seg_len; ax[1] /= seg_len; ax[2] /= seg_len;
          // Orthonormal frame (0x2251C0) with alternating 90-degree link twist so adjacent oval links interlock!
          const float ref_z[3] = { 0.0f, 0.0f, 1.0f };
          float ay[3] = {
            ref_z[1] * ax[2] - ref_z[2] * ax[1],
            ref_z[2] * ax[0] - ref_z[0] * ax[2],
            ref_z[0] * ax[1] - ref_z[1] * ax[0],
          };
          const float yl = std::max(1e-4f, std::sqrt(ay[0] * ay[0] + ay[1] * ay[1] + ay[2] * ay[2]));
          ay[0] /= yl; ay[1] /= yl; ay[2] /= yl;
          float az[3] = {
            ax[1] * ay[2] - ax[2] * ay[1],
            ax[2] * ay[0] - ax[0] * ay[2],
            ax[0] * ay[1] - ax[1] * ay[0],
          };
          if (li & 1u) {
            // Twist odd links 90 degrees around local X axis
            const float ty0 = ay[0], ty1 = ay[1], ty2 = ay[2];
            ay[0] = az[0]; ay[1] = az[1]; ay[2] = az[2];
            az[0] = -ty0;  az[1] = -ty1;  az[2] = -ty2;
          }
          // obj[16] spans x in [-0.10, +0.10] (0.20m) -> scale slightly so links physically interlock end-to-end!
          const float sx = (seg_len / 0.162f);
          constexpr float syz = 1.10f;
          if (!resim) {
            for (uint32_t vi = 0; vi < slot.unit_nv; ++vi) {
              const auto& v = slot.tpl[vi];
              const float lx = v.x * sx;
              const float ly = v.y * syz;
              const float lz = (v.z - 0.015f) * syz;  // center obj[16] local z=[0..0.03] on link centerline
              const uint32_t vo = slot.vb_addr + (base_v + vi) * 20u;
              StoreBeFloat(base, vo + 0u, mx + ax[0] * lx + ay[0] * ly + az[0] * lz);
              StoreBeFloat(base, vo + 4u, my + ax[1] * lx + ay[1] * ly + az[1] * lz);
              StoreBeFloat(base, vo + 8u, mz + ax[2] * lx + ay[2] * ly + az[2] * lz);
              StoreBe32(base, vo + 12u, (static_cast<uint32_t>(v.base_a) << 24) | v.base_rgb);
            }
          }
        }
        // Park unused 7th link slot offscreen
        WriteSeaSwimmerCopy(base, slot, ci * 7u + 6u, 0.0f, -500.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                            1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }

    // 12i. 96 Rising Underwater Air Bubbles around the outer glass tank (tex 32, additive)
    if (g_sea_bubbles_vb_addr != 0u && IsGuestRwMapped(g_sea_bubbles_vb_addr, 96u * 4u * 20u)) {
      float rx_c = tgt[0] - eye[0], rz_c = tgt[2] - eye[2];
      float rl = std::sqrt(rx_c * rx_c + rz_c * rz_c);
      float right_x = 1.0f, right_z = 0.0f;
      if (rl > 1e-4f) { right_x = -rz_c / rl; right_z = rx_c / rl; }
      for (uint32_t q = 1u; q < 96u; ++q) {
        const uint32_t h1 = q * 2654435761u;
        const uint32_t h2 = (q + 41u) * 2246822519u;
        const float u1 = static_cast<float>(h1 & 0xFFFFu) / 65535.0f;
        const float u2 = static_cast<float>(h2 & 0xFFFFu) / 65535.0f;
        const float ang = u1 * 6.2831853f;
        const float rad = 11.6f + u2 * 6.5f;
        const float spd = 0.55f + 0.65f * static_cast<float>((h1 >> 16) & 0xFFu) / 255.0f;
        const float cyc = std::fmod(u2 + t * spd * 0.085f, 1.0f);
        const float by = -0.2f + cyc * 11.4f;
        const float wob = 0.18f * std::sin(t * 2.6f + u1 * 18.0f + cyc * 8.0f);
        float bx = std::cos(ang) * rad + wob;
        float bz = std::sin(ang) * rad + 0.14f * std::cos(t * 2.1f + u2 * 15.0f);
        // Keep all rising tank bubbles strictly outside the dry -Z viewing tunnel (|x| < 7.2m, z < -6.5m)!
        if (bz < -6.5f && std::fabs(bx) < 7.2f) {
          bx = (bx >= 0.0f) ? (7.2f + bx * 0.45f) : (-7.2f + bx * 0.45f);
        }
        const float sz = (0.045f + 0.075f * static_cast<float>((h2 >> 16) & 0xFFu) / 255.0f) * (0.75f + 0.45f * cyc);
        const float fade = std::sin(cyc * 3.1415926f);
        const uint32_t a8 = static_cast<uint32_t>(std::clamp(fade * 165.0f, 0.0f, 200.0f));
        const uint32_t col = (a8 << 24) | 0x00B8EEFFu;
        WriteParticleQuad(base, g_sea_bubbles_vb_addr, q, bx, by, bz,
                          right_x * sz, 0.0f, right_z * sz, 0.0f, sz, 0.0f, col);
      }
    }
  }

  // Save current fighter positions for next-frame velocity / footprint / splash deltas
  if (in_fight) {
    for (uint32_t p = 0; p < 2u; ++p) {
      if (fvalid[p]) {
        if (!g_fighter_track[p].valid) {
          g_fighter_track[p].last_step_x = fpos[p][0];
          g_fighter_track[p].last_step_z = fpos[p][2];
        }
        g_fighter_track[p].valid = true;
        g_fighter_track[p].prev_x = fpos[p][0];
        g_fighter_track[p].prev_y = fpos[p][1];
        g_fighter_track[p].prev_z = fpos[p][2];
      }
    }
  }
}

void ClearDynamicParticles() {
  g_dynamic_prebind_pending = true;
  g_snow_mat_ptr = 0u;
  g_snow_vb_addr = 0u;
  g_snow_quad_count = 0u;
  g_gl2_refl_rt_tex = 0u;
  g_flat_normal_tex = 0u;
  g_gl2_refl_rt_valid = false;
  g_bc_splash_sfx_last_frame = 0u;
  g_glint_mat_ptr = 0u;
  g_glint_vb_addr = 0u;
  g_splash_mat_ptr = 0u;
  g_splash_vb_addr = 0u;
  g_bc_ripples_mat_ptr = 0u;
  g_bc_ripples_vb_addr = 0u;
  g_bc_sand_prints_mat_ptr = 0u;
  g_bc_sand_prints_vb_addr = 0u;
  g_bc_sun_glare_mat_ptr = 0u;
  g_bc_sun_glare_vb_addr = 0u;
  g_bc_lens_flare_mat_ptr = 0u;
  g_bc_lens_flare_vb_addr = 0u;
  g_gl_sun_flare_mat_ptr = 0u;
  g_gl_sun_flare_vb_addr = 0u;
  g_gl2_motes_mat_ptr = 0u;
  g_gl2_motes_vb_addr = 0u;
  g_gl2_csparks_mat_ptr = 0u;
  g_gl2_csparks_vb_addr = 0u;
  StopAmbientLoopSfx();
  LeaveStageSfx();
  g_sfx_logged = 0u;
  g_breath_logged = 0u;
  for (auto& sf : g_bc_sand_floor) {
    sf.mat_ptr = 0u;
    sf.vb_addr = 0u;
  }
  g_bc_sails.mat_ptr = 0u;
  g_bc_sails.vb_addr = 0u;
  g_footprints_mat_ptr = 0u;
  g_footprints_vb_addr = 0u;
  g_fighter_refl_mat_ptr = 0u;
  g_fighter_refl_vb_addr = 0u;
  g_breath_mat_ptr = 0u;
  g_breath_vb_addr = 0u;
  g_gl1_rabbit.mat_ptr = 0u;
  g_gl1_rabbit.vb_addr = 0u;
  for (auto& sf : g_gl1_snow_floor) {
    sf.mat_ptr = 0u;
    sf.vb_addr = 0u;
  }
  for (auto& ws : g_bc_water) {
    ws.mat_ptr = 0u;
    ws.vb_addr = 0u;
  }
  g_gl2_waterfall.mat_ptr = 0u;
  g_gl2_waterfall.vb_addr = 0u;
  for (auto& se : g_sea_env) {
    se.mat_ptr = 0u;
    se.vb_addr = 0u;
  }
  g_sea_bubbles_mat_ptr = 0u;
  g_sea_bubbles_vb_addr = 0u;
  g_sea_caustic1_tex.fill(0u);
  g_sea_caustic2_tex.fill(0u);
  for (auto& sc : g_sea_schools) sc.inited = false;
  for (auto& sw : g_sea_fish_species) {
    sw.mat_ptr = 0u;
    sw.vb_addr = 0u;
  }
  for (auto& sw : g_sea_swimmers) {
    sw.mat_ptr = 0u;
    sw.vb_addr = 0u;
  }
  for (auto& ps : g_bc_palms) {
    ps.mat_ptr = 0u;
    ps.vb_addr = 0u;
  }
  g_gulls_mat_ptr = 0u;
  g_gulls_vb_addr = 0u;
  g_coconuts_mat_ptr = 0u;
  g_coconuts_vb_addr = 0u;
  g_crabs_mat_ptr = 0u;
  g_crabs_vb_addr = 0u;
  g_duck_eyes_mat_ptr = 0u;
  g_duck_eyes_vb_addr = 0u;
  g_duck_beak_mat_ptr = 0u;
  g_duck_beak_vb_addr = 0u;
  auto clear_debris = [&](DebrisPack& pack) {
    pack.mat_ptr = 0u;
    pack.vb_addr = 0u;
  };
  clear_debris(g_gl1_snow_chunks);
  clear_debris(g_gl1_snow_hat);
  clear_debris(g_gl2_ice_shards);
}

// Binds one DOA2U dynamic material (0xD2F9xxxx VBUF or hidden texture-anchor tag) and snapshots its initial vertices.
// Returns true ONLY when a template-instanced dynamic VBUF (whose TPR holds raw unpositioned meshes at world origin,
// e.g. New Zack Island's 3-pose morph seagulls) was newly bound on this call and has not yet been updated by
// UpdateDynamicParticles.
bool BindDynamicMaterial(uint8_t* base, uint32_t mat) {
  if (base == nullptr || mat == 0u) return false;
  const uint32_t tag = LoadBe32(base, mat + 0x04u);
  if ((tag & kMatTagByteMask) != kMatTagByte) return false;

  if (tag == kMatFlatNormalTag) {
    g_flat_normal_tex = LoadBe32(base, mat + 0xCCu);
    return false;
  }
  if (tag == kMatGl2PlanarReflTag) {
    g_gl2_refl_rt_tex = LoadBe32(base, mat + 0xCCu);
    return false;
  }
  if (tag >= kMatSeaCaustSeq1Base && tag < kMatSeaCaustSeq1Base + 32u) {
    g_sea_caustic1_tex[tag - kMatSeaCaustSeq1Base] = LoadBe32(base, mat + 0xCCu);
    return false;
  }
  if (tag >= kMatSeaCaustSeq2Base && tag < kMatSeaCaustSeq2Base + 31u) {
    g_sea_caustic2_tex[tag - kMatSeaCaustSeq2Base] = LoadBe32(base, mat + 0xCCu);
    return false;
  }
  if ((tag & 0xFFFF0000u) != 0xD2F90000u) return false;

  bool newly_bound = false;
  if (tag == kMatSnowTag) {
    if (mat != g_snow_mat_ptr || g_snow_vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 8u && (nv % 4u) == 0u) {
        g_snow_mat_ptr = mat;
        g_snow_vb_addr = addr;
        g_snow_quad_count = nv / 4u;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic snow VBUF @ {:#010x} ({} quads, mat {:#010x})",
                    addr, g_snow_quad_count, mat);
      }
    }
    return false;
  }
  if (tag == kMatBreathTag) {
    if (mat != g_breath_mat_ptr || g_breath_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 64u * 4u);
      if (addr != 0u) {
        g_breath_mat_ptr = mat;
        g_breath_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic fighter cold-breath VBUF @ {:#010x} (mat {:#010x})", addr, mat);
      }
    }
    return false;
  }
  if (tag == kMatGlintTag) {
    if (mat != g_glint_mat_ptr || g_glint_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 640u * 4u);
      if (addr != 0u) {
        g_glint_mat_ptr = mat;
        g_glint_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC water glint VBUF @ {:#010x} (640 quads, mat {:#010x})", addr, mat);
      }
    }
    return false;
  }
  if (tag == kMatSplashTag) {
    if (mat != g_splash_mat_ptr || g_splash_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 192u * 4u);
      if (addr != 0u) {
        g_splash_mat_ptr = mat;
        g_splash_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC water splash Pool A VBUF @ {:#010x} (192 quads)", addr);
      }
    }
    return false;
  }
  if (tag == kMatBcRipplesTag) {
    if (mat != g_bc_ripples_mat_ptr || g_bc_ripples_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 96u * 4u);
      if (addr != 0u) {
        g_bc_ripples_mat_ptr = mat;
        g_bc_ripples_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC water ripple Pool B VBUF @ {:#010x} (96 quads)", addr);
      }
    }
    return false;
  }
  if (tag == kMatBcSandPrintsTag) {
    if (mat != g_bc_sand_prints_mat_ptr || g_bc_sand_prints_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 96u * 4u);
      if (addr != 0u) {
        g_bc_sand_prints_mat_ptr = mat;
        g_bc_sand_prints_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC sand footprints VBUF @ {:#010x} (96 quads)", addr);
      }
    }
    return false;
  }
  if (tag == kMatGlSunFlareTag) {
    if (mat != g_gl_sun_flare_mat_ptr || g_gl_sun_flare_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 12u * 4u);
      if (addr != 0u) {
        g_gl_sun_flare_mat_ptr = mat;
        g_gl_sun_flare_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL1/GL2 alpine sun glare & lens flare VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatGl2IceMotesTag) {
    if (mat != g_gl2_motes_mat_ptr || g_gl2_motes_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 300u * 4u);
      if (addr != 0u) {
        g_gl2_motes_mat_ptr = mat;
        g_gl2_motes_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL2 300 ice motes / GL1 snowman powder VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatGl2CSparksTag) {
    if (mat != g_gl2_csparks_mat_ptr || g_gl2_csparks_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 160u * 4u);
      if (addr != 0u) {
        g_gl2_csparks_mat_ptr = mat;
        g_gl2_csparks_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL2 160 colored crystal sparkles VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatBcSunGlareTag) {
    if (mat != g_bc_sun_glare_mat_ptr || g_bc_sun_glare_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 4u * 4u);
      if (addr != 0u) {
        g_bc_sun_glare_mat_ptr = mat;
        g_bc_sun_glare_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC sun glare VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatBcLensFlareTag) {
    if (mat != g_bc_lens_flare_mat_ptr || g_bc_lens_flare_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 14u * 4u);
      if (addr != 0u) {
        g_bc_lens_flare_mat_ptr = mat;
        g_bc_lens_flare_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC 14-element lens flare VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatBcSandFloorTag) {
    bool found = false;
    for (uint32_t ci = 0; ci < g_bc_sand_floor_count; ++ci) {
      if (g_bc_sand_floor[ci].mat_ptr == mat && g_bc_sand_floor[ci].vb_addr != 0u) {
        found = true;
        break;
      }
    }
    if (!found) {
      uint32_t nv = 0u, vstride = 20u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv, &vstride);
      if (addr != 0u && nv >= 2u) {
        const size_t slot = guards::PickFloorChunk(g_bc_sand_floor, g_bc_sand_floor_count, addr);
        if (slot < g_bc_sand_floor.size()) {
          auto& ch = g_bc_sand_floor[slot];
          const bool need_snap = (ch.n_verts != nv || ch.snap_vb_addr != addr || ch.stride != vstride ||
                                  !guards::RebindFloor(base, ch.verts, ch.reset_pending));
          ch.reset_pending = false;
          ch.mat_ptr = mat;
          ch.vb_addr = addr;
          ch.snap_vb_addr = addr;
          ch.n_verts = nv;
          ch.stride = vstride;
          if (need_snap) {
            ch.verts.clear();
            const size_t hm_total = static_cast<size_t>(kBcSandHmW) * static_cast<size_t>(kBcSandHmH);
            if (g_bc_sand_hm_sum.size() != hm_total) {
              g_bc_sand_hm_sum.assign(hm_total, 0.0f);
              g_bc_sand_hm_cnt.assign(hm_total, 0u);
            }
            for (uint32_t vi = 1u; vi < nv; ++vi) {
              const uint32_t vo = addr + vi * vstride;
              const float vx = LoadBeFloat(base, vo + 0u);
              const float vy = LoadBeFloat(base, vo + 4u);
              const float vz = LoadBeFloat(base, vo + 8u);
              const uint32_t hn = LoadBe32(base, vo + 12u);
              float nx = 0.0f, ny = 1.0f, nz = 0.0f;
              UnpackHend3n(hn, nx, ny, nz);
              if (ny >= 0.55f && vy >= -0.35f && vy <= 1.60f) {
                const int ix = static_cast<int>(std::lround((vx - kBcSandHmX0) / kBcSandHmCell));
                const int iz = static_cast<int>(std::lround((vz - kBcSandHmZ0) / kBcSandHmCell));
                if (ix >= 0 && ix < kBcSandHmW && iz >= 0 && iz < kBcSandHmH) {
                  const size_t hidx = static_cast<size_t>(iz * kBcSandHmW + ix);
                  if (g_bc_sand_hm_cnt[hidx] < 60000u) {
                    g_bc_sand_hm_sum[hidx] += vy;
                    g_bc_sand_hm_cnt[hidx] += 1u;
                  }
                }
              }
              if (vx < -18.0f || vx > 26.0f || vz < -20.0f || vz > 38.0f || vy < 0.14f || vy > 1.20f) continue;
              if (ny < 0.65f) continue;
              ch.verts.push_back(Gl1SnowVert{vo, vx, vy, vz, nx, ny, nz, hn, 0.0f});
            }
            RebuildBcSandHeightmapFromAccum();
            // Snap any resting coconuts/ducks immediately to the newly refined rendered sand surface
            if (g_coconuts_inited) {
              for (auto& c : g_coconuts) {
                if (c.held_palm < 0 && std::abs(c.vy) < 0.01f) {
                  c.y = BcSandFloorY(c.x, c.z) + 0.068f;
                }
              }
            }
            if (g_crabs_inited) {
              for (auto& dk : g_crabs) {
                if (std::abs(dk.vy) < 0.01f) {
                  const float sy = BcSandFloorY(dk.x, dk.z);
                  const float sr = sy + 0.042f;
                  dk.y = (sy < kBcWaterSurfaceY + 0.045f) ? std::max(sr, kBcWaterSurfaceY + 0.018f) : sr;
                }
              }
            }
          }
          if (slot == g_bc_sand_floor_count) ++g_bc_sand_floor_count;
          REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC deformable sand floor chunk #{} @ {:#010x} ({} arena verts / {} total)",
                      slot, addr, ch.verts.size(), nv);
        }
      }
    }
    return false;
  }
  if (tag == kMatBcSailsTag) {
    auto& sl = g_bc_sails;
    if (mat != sl.mat_ptr || sl.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        sl.mat_ptr = mat;
        sl.vb_addr = addr;
        sl.n_verts = nv;
        if (addr != sl.snap_vb_addr || sl.base_verts.size() != nv - 1u) {
          sl.snap_vb_addr = addr;
          sl.base_verts.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            BcSailVert& bv = sl.base_verts[vi - 1u];
            bv.x = LoadBeFloat(base, vo + 0u);
            bv.y = LoadBeFloat(base, vo + 4u);
            bv.z = LoadBeFloat(base, vo + 8u);
            const uint32_t raw_col = LoadBe32(base, vo + 12u);
            const uint32_t a8 = (raw_col >> 24) & 0xFFu;
            bv.sail_idx = static_cast<uint8_t>((a8 >> 7) & 1u);
            bv.flex = static_cast<float>(a8 & 0x7Fu) / 127.0f;
            StoreBe32(base, vo + 12u, 0xFF000000u | (raw_col & 0x00FFFFFFu));
          }
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC wind-billowing catamaran sails VBUF @ {:#010x} ({} verts)",
                    addr, nv);
      }
    }
    return false;
  }
  if (tag == kMatFootprintsTag) {
    if (g_active_tier != 0u) return false;
    if (mat != g_footprints_mat_ptr || g_footprints_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 96u * 4u);
      if (addr != 0u) {
        g_footprints_mat_ptr = mat;
        g_footprints_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL1 snow footprints VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatGl1SnowFloorTag) {
    if (g_active_tier != 0u) return false;
    bool found = false;
    for (uint32_t ci = 0; ci < g_gl1_snow_floor_count; ++ci) {
      if (g_gl1_snow_floor[ci].mat_ptr == mat && g_gl1_snow_floor[ci].vb_addr != 0u) {
        found = true;
        break;
      }
    }
    if (!found) {
      uint32_t nv = 0u, vstride = 20u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv, &vstride);
      if (addr != 0u && nv >= 2u) {
        const size_t slot = guards::PickFloorChunk(g_gl1_snow_floor, g_gl1_snow_floor_count, addr);
        if (slot < g_gl1_snow_floor.size()) {
          auto& ch = g_gl1_snow_floor[slot];
          const bool need_snap = (ch.n_verts != nv || ch.snap_vb_addr != addr || ch.stride != vstride ||
                                  !guards::RebindFloor(base, ch.verts, ch.reset_pending));
          ch.reset_pending = false;
          ch.mat_ptr = mat;
          ch.vb_addr = addr;
          ch.snap_vb_addr = addr;
          ch.n_verts = nv;
          ch.stride = vstride;
          if (need_snap) {
            ch.verts.clear();
            for (uint32_t vi = 1u; vi < nv; ++vi) {
              const uint32_t vo = addr + vi * vstride;
              const float vx = LoadBeFloat(base, vo + 0u);
              const float vy = LoadBeFloat(base, vo + 4u);
              const float vz = LoadBeFloat(base, vo + 8u);
              if (std::fabs(vx) > 9.5f || vz < -9.5f || vz > 7.8f || vy < -0.65f || vy > 0.75f) continue;
              const uint32_t hn = LoadBe32(base, vo + 12u);
              float nx = 0.0f, ny = 1.0f, nz = 0.0f;
              UnpackHend3n(hn, nx, ny, nz);
              if (ny < 0.65f) continue;
              ch.verts.push_back(Gl1SnowVert{vo, vx, vy, vz, nx, ny, nz, hn, 0.0f});
            }
          }
          if (slot == g_gl1_snow_floor_count) ++g_gl1_snow_floor_count;
          REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL1 deformable snow floor chunk #{} @ {:#010x} ({} arena verts / {} total)",
                      slot, addr, ch.verts.size(), nv);
        }
      }
    }
    return false;
  }
  if (tag == kMatGl1RabbitTag) {
    if (g_active_tier != 0u) return false;
    auto& rb = g_gl1_rabbit;
    if (mat != rb.mat_ptr || rb.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        rb.mat_ptr = mat;
        rb.vb_addr = addr;
        rb.n_verts = nv;
        newly_bound = true;
        if (addr != rb.snap_vb_addr || rb.tpl.size() != nv - 1u) {
          rb.snap_vb_addr = addr;
          rb.tpl.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            rb.tpl[vi - 1u].x = LoadBeFloat(base, vo + 0u);
            rb.tpl[vi - 1u].y = LoadBeFloat(base, vo + 4u);
            rb.tpl[vi - 1u].z = LoadBeFloat(base, vo + 8u);
            const uint32_t col = LoadBe32(base, vo + 12u);
            const uint32_t a = (col >> 24) & 0xFFu;
            rb.tpl[vi - 1u].bone = static_cast<uint8_t>(((a & 0x0Fu) < 15u) ? (a & 0x0Fu) : 0u);
            rb.tpl[vi - 1u].weight15 = static_cast<uint8_t>((a != 0xFFu) ? ((a >> 4) & 0x0Fu) : 15u);
            StoreBe32(base, vo + 12u, 0xFF000000u | (col & 0x00FFFFFFu));
          }
          rb.inited = false;
          REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL1 DOA2U White Snow Rabbit VBUF @ {:#010x} ({} verts)",
                      addr, nv);
        }
      }
    }
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  if (tag == kMatFighterReflTag) {
    if (g_active_stage_kind == 1u && g_active_tier != 1u) return false;
    if (mat != g_fighter_refl_mat_ptr || g_fighter_refl_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 8u * 4u);
      if (addr != 0u) {
        g_fighter_refl_mat_ptr = mat;
        g_fighter_refl_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic mirrored fighter reflection VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag == kMatSnowChunksTag) {
    if (g_active_tier != 0u) return false;
    BindDebrisPack(base, mat, g_gl1_snow_chunks, 0x80u, "GL1 snowman chunks");
    return false;
  }
  if (tag == kMatSnowHatTag) {
    if (g_active_tier != 0u) return false;
    BindDebrisPack(base, mat, g_gl1_snow_hat, 0xF0u, "GL1 snowman winter hat");
    return false;
  }
  if (tag == kMatIceShardsTag) {
    if (g_active_tier != 1u) return false;
    BindDebrisPack(base, mat, g_gl2_ice_shards, 0xD0u, "GL2 ice crystal shards");
    return false;
  }
  if (tag == kMatWaterfallTag) {
    if (g_active_tier != 1u) return false;
    auto& ws = g_gl2_waterfall;
    if (mat != ws.mat_ptr || ws.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        ws.mat_ptr = mat;
        ws.vb_addr = addr;
        ws.n_verts = nv;
        if (addr != ws.snap_vb_addr || ws.base_verts.size() != nv - 1u) {
          ws.snap_vb_addr = addr;
          ws.base_verts.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            DynWaterVert& bv = ws.base_verts[vi - 1u];
            bv.x = LoadBeFloat(base, vo + 0u);
            bv.y = LoadBeFloat(base, vo + 4u);
            bv.z = LoadBeFloat(base, vo + 8u);
            bv.col = LoadBe32(base, vo + 12u);
            bv.u = HalfToFloat(LoadBe16(base, vo + 16u));
            bv.v = HalfToFloat(LoadBe16(base, vo + 18u));
          }
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic GL2 waterfalls VBUF @ {:#010x} ({} verts)", addr, nv);
      }
    }
    return false;
  }
  if (tag == kMatGullsTag) {
    if (mat != g_gulls_mat_ptr || g_gulls_vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      const uint32_t per_bird = (nv > 1u) ? ((nv - 1u) / kBcGullCount) : 0u;
      if (addr != 0u && per_bird >= 122u && 1u + kBcGullCount * per_bird == nv) {
        g_gulls_mat_ptr = mat;
        g_gulls_vb_addr = addr;
        g_bc_gull_verts = per_bird;
        newly_bound = true;
        if (addr != g_gulls_snap_vb_addr || g_gull_mid.size() != g_bc_gull_verts) {
          g_gulls_snap_vb_addr = addr;
          g_gull_up.resize(g_bc_gull_verts);
          g_gull_mid.resize(g_bc_gull_verts);
          g_gull_down.resize(g_bc_gull_verts);
          auto snap_pose = [&](uint32_t copy_idx, std::vector<DynGullVert>& dst) {
            const uint32_t base_v = 1u + copy_idx * g_bc_gull_verts;
            for (uint32_t vi = 0; vi < g_bc_gull_verts; ++vi) {
              const uint32_t vo = addr + (base_v + vi) * 20u;
              dst[vi].x = LoadBeFloat(base, vo + 0u);
              dst[vi].y = LoadBeFloat(base, vo + 4u);
              dst[vi].z = LoadBeFloat(base, vo + 8u);
            }
          };
          snap_pose(0u, g_gull_up);
          snap_pose(1u, g_gull_mid);
          snap_pose(2u, g_gull_down);
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC 3-pose morph seagulls VBUF @ {:#010x} ({} gulls x {} verts)",
                    addr, kBcGullCount, g_bc_gull_verts);
      }
    }
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  if ((tag == kMatPalmFrondATag || tag == kMatPalmFrondBTag) && g_tables.zack_island) {
    const auto& crowns = g_tables.zack_island->palm_crowns;
    auto& ps = g_bc_palms[(tag == kMatPalmFrondATag) ? 0u : 1u];
    if (mat != ps.mat_ptr || ps.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        ps.mat_ptr = mat;
        ps.vb_addr = addr;
        ps.n_verts = nv;
        if (addr != ps.snap_vb_addr || ps.base_verts.size() != nv - 1u) {
          ps.snap_vb_addr = addr;
          ps.base_verts.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            DynPalmVert& bv = ps.base_verts[vi - 1u];
            bv.x = LoadBeFloat(base, vo + 0u);
            bv.y = LoadBeFloat(base, vo + 4u);
            bv.z = LoadBeFloat(base, vo + 8u);
            const uint32_t raw_col = LoadBe32(base, vo + 12u);
            const uint32_t a = (raw_col >> 24) & 0xFFu;
            bv.palm_idx = static_cast<uint8_t>((a >= 0xF0u && a < 0xF6u) ? (a - 0xF0u) : 0u);
            bv.col = 0xFF000000u | (raw_col & 0x00FFFFFFu);
            StoreBe32(base, vo + 12u, bv.col);
            const float dx = bv.x - crowns[bv.palm_idx][0];
            const float dy = bv.y - crowns[bv.palm_idx][1];
            const float dz = bv.z - crowns[bv.palm_idx][2];
            const float nr = std::clamp(std::sqrt(dx * dx + dy * dy + dz * dz) / 3.0f, 0.0f, 1.35f);
            bv.bend_w = nr * nr;
          }
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC swaying palm fronds slot {} @ {:#010x} ({} verts)",
                    (tag == kMatPalmFrondATag) ? 0u : 1u, addr, nv);
      }
    }
    return false;
  }
  if (tag == kMatCoconutsTag) {
    if (mat != g_coconuts_mat_ptr || g_coconuts_vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv > 1u && ((nv - 1u) % kBcCoconutCount) == 0u) {
        const uint32_t unv = (nv - 1u) / kBcCoconutCount;
        g_coconuts_mat_ptr = mat;
        g_coconuts_vb_addr = addr;
        g_coconuts_unit_nv = unv;
        newly_bound = true;
        if (addr != g_coconuts_snap_vb_addr || g_coconut_template.size() != unv) {
          g_coconuts_snap_vb_addr = addr;
          g_coconut_template.resize(unv);
          for (uint32_t vi = 0; vi < unv; ++vi) {
            const uint32_t vo = addr + (1u + vi) * 20u;
            g_coconut_template[vi].x = LoadBeFloat(base, vo + 0u);
            g_coconut_template[vi].y = LoadBeFloat(base, vo + 4u);
            g_coconut_template[vi].z = LoadBeFloat(base, vo + 8u);
          }
          if (!g_coconuts_inited) InitBcCoconuts();
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC coconuts VBUF @ {:#010x} ({} x {} verts)",
                    addr, kBcCoconutCount, unv);
      }
    }
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  if (tag == kMatCrabsTag || tag == kMatDuckEyesTag || tag == kMatDuckBeakTag) {
    uint32_t& mat_ptr      = (tag == kMatCrabsTag) ? g_crabs_mat_ptr      : (tag == kMatDuckEyesTag) ? g_duck_eyes_mat_ptr      : g_duck_beak_mat_ptr;
    uint32_t& vb_addr      = (tag == kMatCrabsTag) ? g_crabs_vb_addr      : (tag == kMatDuckEyesTag) ? g_duck_eyes_vb_addr      : g_duck_beak_vb_addr;
    uint32_t& unit_nv      = (tag == kMatCrabsTag) ? g_crabs_unit_nv      : (tag == kMatDuckEyesTag) ? g_duck_eyes_unit_nv      : g_duck_beak_unit_nv;
    uint32_t& snap_vb_addr = (tag == kMatCrabsTag) ? g_crabs_snap_vb_addr : (tag == kMatDuckEyesTag) ? g_duck_eyes_snap_vb_addr : g_duck_beak_snap_vb_addr;
    auto& tmpl             = (tag == kMatCrabsTag) ? g_crab_template      : (tag == kMatDuckEyesTag) ? g_duck_eyes_template     : g_duck_beak_template;
    if (mat != mat_ptr || vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv > 1u && ((nv - 1u) % kBcCrabCount) == 0u) {
        const uint32_t unv = (nv - 1u) / kBcCrabCount;
        mat_ptr = mat;
        vb_addr = addr;
        unit_nv = unv;
        newly_bound = true;
        if (addr != snap_vb_addr || tmpl.size() != unv) {
          snap_vb_addr = addr;
          tmpl.resize(unv);
          for (uint32_t vi = 0; vi < unv; ++vi) {
            const uint32_t vo = addr + (1u + vi) * 20u;
            tmpl[vi].x = LoadBeFloat(base, vo + 0u);
            tmpl[vi].y = LoadBeFloat(base, vo + 4u);
            tmpl[vi].z = LoadBeFloat(base, vo + 8u);
          }
          if (tag == kMatCrabsTag && !g_crabs_inited) InitBcCrabs();
        }
        const char* part_name = (tag == kMatCrabsTag) ? "body" : (tag == kMatDuckEyesTag) ? "eyes" : "beak";
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC rubber duck ({}) VBUF @ {:#010x} ({} x {} verts)",
                    part_name, addr, kBcCrabCount, unv);
      }
    }
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  if (tag == kMatWaterATag || tag == kMatWaterBTag ||
      tag == kMatFoam0Tag  || tag == kMatFoam1Tag  ||
      tag == kMatFoam2Tag  || tag == kMatCloudReflTag) {
    const size_t wi = (tag == kMatWaterATag)   ? 0u
                    : (tag == kMatWaterBTag)   ? 1u
                    : (tag == kMatFoam0Tag)    ? 2u
                    : (tag == kMatFoam1Tag)    ? 3u
                    : (tag == kMatFoam2Tag)    ? 4u : 5u;
    auto& ws = g_bc_water[wi];
    if (mat != ws.mat_ptr || ws.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        ws.mat_ptr = mat;
        ws.vb_addr = addr;
        ws.n_verts = nv;
        if (addr != ws.snap_vb_addr || ws.base_verts.size() != nv - 1u) {
          ws.snap_vb_addr = addr;
          ws.base_verts.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            DynWaterVert& bv = ws.base_verts[vi - 1u];
            bv.x = LoadBeFloat(base, vo + 0u);
            bv.y = LoadBeFloat(base, vo + 4u);
            bv.z = LoadBeFloat(base, vo + 8u);
            bv.col = LoadBe32(base, vo + 12u);
            bv.u = HalfToFloat(LoadBe16(base, vo + 16u));
            bv.v = HalfToFloat(LoadBe16(base, vo + 18u));
          }
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic BC water/surf slot {} @ {:#010x} ({} verts)", wi, addr, nv);
      }
    }
    return false;
  }
  if (tag == kMatSeaGodraysTag || tag == kMatSeaSurfaceTag ||
      tag == kMatSeaCausticsTag || tag == kMatSeaKelpTag) {
    const size_t si = (tag == kMatSeaGodraysTag)  ? 0u
                    : (tag == kMatSeaSurfaceTag)  ? 1u
                    : (tag == kMatSeaCausticsTag) ? 2u : 3u;
    auto& se = g_sea_env[si];
    if (mat != se.mat_ptr || se.vb_addr == 0u) {
      uint32_t nv = 0u;
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 0u, &nv);
      if (addr != 0u && nv >= 2u) {
        se.mat_ptr = mat;
        se.vb_addr = addr;
        se.n_verts = nv;
        if (addr != se.snap_vb_addr || se.base_verts.size() != nv - 1u) {
          se.snap_vb_addr = addr;
          se.base_verts.resize(nv - 1u);
          for (uint32_t vi = 1u; vi < nv; ++vi) {
            const uint32_t vo = addr + vi * 20u;
            DynWaterVert& bv = se.base_verts[vi - 1u];
            bv.x = LoadBeFloat(base, vo + 0u);
            bv.y = LoadBeFloat(base, vo + 4u);
            bv.z = LoadBeFloat(base, vo + 8u);
            bv.col = LoadBe32(base, vo + 12u);
            bv.u = HalfToFloat(LoadBe16(base, vo + 16u));
            bv.v = HalfToFloat(LoadBe16(base, vo + 18u));
          }
        }
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic SEA env slot {} @ {:#010x} ({} verts)", si, addr, nv);
      }
    }
    return false;
  }
  if (tag == kMatSeaBubblesTag) {
    if (mat != g_sea_bubbles_mat_ptr || g_sea_bubbles_vb_addr == 0u) {
      const uint32_t addr = ResolveDynamicVbufAddr(base, mat, 96u * 4u);
      if (addr != 0u) {
        g_sea_bubbles_mat_ptr = mat;
        g_sea_bubbles_vb_addr = addr;
        REXLOG_INFO("[doa4][DOA2U_STAGES] Bound dynamic SEA bubbles VBUF @ {:#010x}", addr);
      }
    }
    return false;
  }
  if (tag >= kMatSeaFishSpBase && tag < kMatSeaFishSpBase + kFishSpecies && g_tables.aquarium) {
    const size_t sp_i = static_cast<size_t>(tag - kMatSeaFishSpBase);
    auto& slot = g_sea_fish_species[sp_i];
    const bool was_unbound = (mat != slot.mat_ptr || slot.vb_addr == 0u);
    BindSeaSwimmerSlot(base, mat, slot, static_cast<uint32_t>(g_tables.aquarium->species_counts[sp_i]), "fishSpecies");
    newly_bound = was_unbound && (slot.vb_addr != 0u);
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  if (tag == kMatSeaChainsTag || tag == kMatSeaSharkATag || tag == kMatSeaSharkBTag ||
      tag == kMatSeaShark2Tag || tag == kMatSeaWhaleTag || tag == kMatSeaJellyBellTag ||
      tag == kMatSeaJellyTentTag || tag == kMatSeaJellyArmsTag || tag == kMatSeaSpecialTag ||
      (tag >= kMatSeaCaust0Tag && tag <= kMatSeaCaust3Tag)) {
    struct SeaBindSpec { uint32_t tag; size_t idx; uint32_t copies; const char* name; };
    static constexpr SeaBindSpec kSeaSpecs[] = {
      { kMatSeaChainsTag,    0u, 28u, "chains" },
      { kMatSeaSharkATag,    1u,  1u, "shark0" },
      { kMatSeaSharkBTag,    2u,  1u, "shark1" },
      { kMatSeaShark2Tag,    3u,  1u, "shark2" },
      { kMatSeaWhaleTag,     4u,  1u, "whaleShark" },
      { kMatSeaJellyBellTag, 5u, 10u, "jellyBell" },
      { kMatSeaJellyTentTag, 6u, 10u, "jellyTent" },
      { kMatSeaSpecialTag,   7u,  1u, "specialSwimmer" },
      { kMatSeaCaust0Tag,    8u,  1u, "shark0Caust" },
      { kMatSeaCaust1Tag,    9u,  1u, "shark1Caust" },
      { kMatSeaCaust2Tag,   10u,  1u, "shark2Caust" },
      { kMatSeaCaust3Tag,   11u,  1u, "whaleCaust" },
      { kMatSeaJellyArmsTag, 12u, 10u, "jellyArms" },
    };
    for (const auto& sp : kSeaSpecs) {
      if (sp.tag == tag) {
        auto& slot = g_sea_swimmers[sp.idx];
        const bool was_unbound = (mat != slot.mat_ptr || slot.vb_addr == 0u);
        BindSeaSwimmerSlot(base, mat, slot, sp.copies, sp.name);
        newly_bound = was_unbound && (slot.vb_addr != 0u);
        break;
      }
    }
    return newly_bound && guards::IsTemplateInstancedDynamicTag(tag);
  }
  return false;
}

uint32_t PrebindMeshSetDynamicMaterials(uint8_t* base, uint32_t mesh_set) {
  return guards::ForEachMeshSetMaterial(base, mesh_set, IsGuestRwMapped,
                                        [base](uint32_t mat) { BindDynamicMaterial(base, mat); });
}

int64_t NowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

// A bad file is one line in the log and no sound.
bool LoadWavPcm16(const fs::path& path, WavPcm& out) {
  std::error_code ec;
  const uintmax_t size = fs::file_size(path, ec);
  std::ifstream f(path, std::ios::binary);
  const std::string why = (ec || !f) ? std::string("it cannot be read") : ReadWavPcm16(f, size, out);
  if (why.empty()) return true;
  REXLOG_WARN("[doa4][DOA2U_STAGES] The sound {} is not used: {}", doa4::Utf8(path), why);
  return false;
}

// ============================================================================
// The stages' own sounds (from DOA2U's env_GL, env_SEA and env_BC sound banks), on the mixer of doa4_host_sfx.h
// ============================================================================
std::atomic<float> g_sfx_host_vol{1.0f};  // SetHostSeVolume

// Both stay until the process is gone: the game may ask for a sound while the program ends.
doa4::host_sfx::SfxOut& SfxMixer() {
  static auto& mixer = *new doa4::host_sfx::SfxOut(
      doa4::host_sfx::MakeSfxDevice(), static_cast<size_t>(CustomSfxId::kCount), [](bool warning, const std::string& line) {
        if (warning) {
          REXLOG_WARN("[doa4][DOA2U_STAGES] {}", line);
        } else {
          REXLOG_INFO("[doa4][DOA2U_STAGES] {}", line);
        }
      });
  return mixer;
}
doa4::host_sfx::SfxThread& SfxMixerThread() {
  static auto& thread = *new doa4::host_sfx::SfxThread;
  return thread;
}

// Main thread only; StopSounds lets go of it. Without it no sound could ever play, so none is tried.
void HoldSounds() {
  const std::string why = doa4::host_sfx::HoldSfxAudio(true);
  if (why.empty()) return;
  SfxMixerThread().Stop();
  REXLOG_WARN("[doa4][DOA2U_STAGES] The stages' own sounds stay off, SDL's audio did not start: {}", why);
}

// The mixer thread, before every pass. The settings have locks of their own, and the window's focus may be asked for on
// any thread (rex/ui/ui_system.h). Without a window there is no focus to lose.
doa4::host_sfx::SfxSettings ReadSfxSettings() {
  const auto* ui = REX_INTERFACE(rex::ui::IUISystem);
  return {.focused = !ui || !ui->HasWindow() || ui->IsFocused(),
          .mute_unfocused = rex::cvar::Query<bool>("audio_mute_unfocused"),
          .game_volume = g_sfx_host_vol.load(std::memory_order_relaxed),
          .audio_volume = rex::cvar::Query<int32_t>("audio_volume"),
          .audio_mute = rex::cvar::Query<bool>("audio_mute")};
}

bool LoadMono44kWav(const fs::path& path, std::vector<int16_t>& out_mono) {
  WavPcm wav;
  if (!LoadWavPcm16(path, wav)) return false;
  const std::vector<int16_t>& raw = wav.samples;
  const uint32_t rate = wav.rate;
  const uint16_t ch = wav.channels;
  const size_t in_frames = raw.size() / ch;
  if (in_frames == 0) return false;
  std::vector<float> mono(in_frames, 0.0f);
  if (ch == 1) {
    for (size_t i = 0; i < in_frames; ++i) mono[i] = static_cast<float>(raw[i]);
  } else {
    for (size_t i = 0; i < in_frames; ++i) {
      mono[i] = 0.5f * (static_cast<float>(raw[i * 2]) + static_cast<float>(raw[i * 2 + 1]));
    }
  }
  const double ratio = static_cast<double>(rate) / static_cast<double>(doa4::host_sfx::kRate);
  const size_t out_frames = std::max<size_t>(1, static_cast<size_t>(std::llround(static_cast<double>(in_frames) / ratio)));
  out_mono.resize(out_frames);
  for (size_t i = 0; i < out_frames; ++i) {
    const double src_pos = static_cast<double>(i) * ratio;
    const size_t idx0 = std::min(in_frames - 1, static_cast<size_t>(src_pos));
    const size_t idx1 = std::min(in_frames - 1, idx0 + 1);
    const float frac = static_cast<float>(src_pos - static_cast<double>(idx0));
    const float v = mono[idx0] * (1.0f - frac) + mono[idx1] * frac;
    out_mono[i] = static_cast<int16_t>(std::clamp(v, -32767.0f, 32767.0f));
  }
  return true;
}

// The files of the stages' sounds, in the order of CustomSfxId; in an installed set the stage's name comes first.
constexpr const char* kSoundNames[static_cast<size_t>(CustomSfxId::kCount)] = {
    "sfx_crystal_shatter.wav",
    "sfx_shard_bounce1.wav",
    "sfx_shard_bounce2.wav",
    "sfx_snowman_break.wav",
    "sfx_sea_glass_hit.wav",
    "sfx_sea_chain_hit.wav",
    "sfx_sea_arch_hit.wav",
    "sfx_bc_surf_loop.wav",
    "sfx_bc_wave_swell.wav",
    "sfx_bc_gull1.wav",
    "sfx_bc_gull2.wav",
    "sfx_bc_coco_kick.wav",
    "sfx_bc_coco_bounce.wav",
    "sfx_bc_palm_shake.wav",
    "sfx_bc_splash.wav",
    "sfx_gl_wind_blizzard.wav",
    "sfx_gl_wind_cave.wav",
    "sfx_gl_snow_step1.wav",
    "sfx_gl_snow_step2.wav",
    "sfx_gl_ice_scrape.wav",
    "sfx_gl_snow_impact.wav",
};

void LoadStageSounds(const StageFiles& stage) {
  uint32_t loaded = 0u;
  for (size_t i = 0; i < std::size(kSoundNames); ++i) {
    const fs::path* path = SoundFile(stage, kSoundNames[i]);
    std::vector<int16_t> pcm;
    if (path && LoadMono44kWav(*path, pcm)) {
      SfxMixer().SetClip(i, std::move(pcm));
      ++loaded;
    }
  }
  if (loaded > 0u) REXLOG_INFO("[doa4][DOA2U_STAGES] Loaded {} DOA2U stage SFX WAVs of {}", loaded, stage.name);
}

// Nothing plays before the first sound: no thread, no device.
void PlayCustomStageSfx(CustomSfxId id, float vol_scale) {
  if (doa4::rpo::rollback::ResimActive()) return;
  if (!SfxMixer().Play(static_cast<size_t>(id), vol_scale, NowMs())) return;
  SfxMixerThread().Start(SfxMixer(), ReadSfxSettings, NowMs);
  if (FirstOnThisStage(g_sfx_logged, static_cast<uint32_t>(id))) {
    REXLOG_INFO("[doa4][DOA2U_STAGES] PlayCustomStageSfx(id={}, vol={:.2f})", static_cast<uint32_t>(id), vol_scale);
  }
}

void SetAmbientLoopSfx(CustomSfxId id, float vol_scale) {
  if (doa4::rpo::rollback::ResimActive()) return;
  if (!SfxMixer().SetLoop(static_cast<size_t>(id), vol_scale, NowMs())) return;
  SfxMixerThread().Start(SfxMixer(), ReadSfxSettings, NowMs);
}

void StopAmbientLoopSfx() { SfxMixer().StopLoop(); }

void SetStageSfxPaused(bool paused) { SfxMixer().SetPaused(paused, NowMs()); }

void LeaveStageSfx() { SfxMixer().Leave(); }

void SetAquCliffVtable(PPCContext& ctx, uint8_t* base, bool enable) {
  const uint32_t obj0 = LoadBe32(base, kStageObjTableAddr + (static_cast<uint32_t>(g_aqu_stage_id) * 2u + 0u) * 4u);
  const uint32_t obj1 = LoadBe32(base, kStageObjTableAddr + (static_cast<uint32_t>(g_aqu_stage_id) * 2u + 1u) * 4u);
  if (enable) {
    if (g_swap.cliff_table == 0u) {
      const uint32_t ref_obj = (obj0 != 0u) ? obj0 : obj1;
      if (ref_obj == 0u) return;
      g_swap.own_table = LoadBe32(base, ref_obj);
      if (g_swap.own_table == 0u) return;
      const PPCContext saved = ctx;
      ctx.r3.u64 = 0x420u;
      ctx.r4.u64 = 0u;
      __imp__sub_827930E0(ctx, base);
      const uint32_t raw_alloc = ctx.r3.u32;
      ctx = saved;
      if (raw_alloc == 0u) return;
      g_swap.cliff_table = raw_alloc + 0x10u;
      DOA4_RB_ANNOUNCE(base + raw_alloc, 0x410u);
      std::memcpy(base + raw_alloc, base + g_swap.own_table - 0x10u, 0x410u);
      // Exact DOA4 Seaside Market (stage 0x0E) cliff/slope vtable hooks (ONLY active on GL1 Upper):
      //   +0x50 & +0xBC: 0x825C9E08 -> returns eventId 8 for 0x22/0x26/0x27 cliff edges, 0 for 0x12 rock walls
      //   +0xC4 & +0xE8: 0x825A9B38 -> returns 1 (enables 0x26 cliff/slope throws & oblique edge hits in 824F9CE0)
      //   +0xEC & +0xF0: 0x82658680 -> Seaside Market's native (g_stage_VariantByte == 1) predicate!
      //     - VariantByte == 0 (Upper arena): returns 0 -> normal 0x12 wall-splats & 0x26 cliff launches work!
      //     - VariantByte == 1 (On snowy cliffside slope): returns 1 -> 824FDA70 loops DOA4's authentic 0x441E..0x4421
      //       slope bounce & roll-down animations with camera tracking until landing on surfaceType 7 (0x0708) -> GL2!
      constexpr uint32_t kWallKind10FuncAddr = 0x825C9E08u;
      constexpr uint32_t kModeIs1PredAddr    = 0x82658680u;
      StoreBe32(base, g_swap.cliff_table + 0x50u, kWallKind10FuncAddr);
      StoreBe32(base, g_swap.cliff_table + 0xBCu, kWallKind10FuncAddr);
      StoreBe32(base, g_swap.cliff_table + 0xC4u, kReturnOneFuncAddr);
      StoreBe32(base, g_swap.cliff_table + 0xE8u, kReturnOneFuncAddr);
      StoreBe32(base, g_swap.cliff_table + 0xECu, kModeIs1PredAddr);
      StoreBe32(base, g_swap.cliff_table + 0xF0u, kModeIs1PredAddr);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Created AQU Seaside-Market slope/cliff vtable {:#010x} (orig {:#010x}, +0x50/+0xBC={:#010x}, +0xC4/+0xE8={:#010x}, +0xEC/+0xF0={:#010x})",
                  g_swap.cliff_table, g_swap.own_table, kWallKind10FuncAddr, kReturnOneFuncAddr, kModeIs1PredAddr);
    }
  }
  g_swap.SetTable(base, enable);
}

void ClearFadeOccluders() {
  g_fade_groups.clear();
  g_fade_loaded_dat_ptr = 0u;
  g_fade_loaded_fade_off = 0u;
  g_fade_active = false;
  g_prev_fade_valid = false;
}

void LoadFadeOccludersFromDat(const uint8_t* base, uint32_t dat_ptr) {
  if (dat_ptr == 0u || LoadBe32(base, dat_ptr + 0x04u) != 0x44325543u) {
    ClearFadeOccluders();
    return;
  }
  const uint32_t fade_off = LoadBe32(base, dat_ptr + 0x30u);
  if (fade_off == 0u) {
    ClearFadeOccluders();
    return;
  }
  if (dat_ptr == g_fade_loaded_dat_ptr && fade_off == g_fade_loaded_fade_off && !g_fade_groups.empty()) {
    g_fade_active = true;
    return;
  }
  const uint32_t fbase = dat_ptr + fade_off;
  if (LoadBe32(base, fbase + 0u) != kFadeMagic) {
    ClearFadeOccluders();
    return;
  }
  const uint32_t count = LoadBe32(base, fbase + 4u);
  if (count == 0u || count > 32u) {
    ClearFadeOccluders();
    return;
  }
  g_fade_groups.clear();
  g_fade_groups.resize(count);
  uint32_t total_tris = 0u;
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t eo = fbase + 8u + i * 24u;
    FadeGroup& fg = g_fade_groups[i];
    fg.cx = LoadBeFloat(base, eo + 0u);
    fg.cy = LoadBeFloat(base, eo + 4u);
    fg.cz = LoadBeFloat(base, eo + 8u);
    fg.r  = LoadBeFloat(base, eo + 12u);
    const uint32_t tri_off = LoadBe32(base, eo + 16u);
    const uint32_t tri_cnt = LoadBe32(base, eo + 20u);
    fg.alpha = 1.0f;
    if (tri_cnt > 0u && tri_cnt <= 2048u) {
      fg.tris.resize(tri_cnt);
      const uint32_t tbase = fbase + tri_off;
      for (uint32_t ti = 0; ti < tri_cnt; ++ti) {
        const uint32_t to = tbase + ti * 36u;
        FadeTri& ft = fg.tris[ti];
        for (int k = 0; k < 3; ++k) {
          ft.v0[k] = LoadBeFloat(base, to + static_cast<uint32_t>(k) * 4u);
          ft.v1[k] = LoadBeFloat(base, to + 12u + static_cast<uint32_t>(k) * 4u);
          ft.v2[k] = LoadBeFloat(base, to + 24u + static_cast<uint32_t>(k) * 4u);
        }
      }
      total_tris += tri_cnt;
    }
  }
  g_fade_loaded_dat_ptr = dat_ptr;
  g_fade_loaded_fade_off = fade_off;
  g_fade_active = true;
  REXLOG_INFO("[doa4][DOA2U_STAGES] Loaded {} camera-occluder fade groups ({} tris)", count, total_tris);
}

bool SegmentHitsSphere(const float p0[3], const float p1[3], float cx, float cy, float cz, float r) {
  const float dx = p1[0] - p0[0], dy = p1[1] - p0[1], dz = p1[2] - p0[2];
  const float len2 = dx * dx + dy * dy + dz * dz;
  float t = 0.0f;
  if (len2 > 1e-8f) {
    t = ((cx - p0[0]) * dx + (cy - p0[1]) * dy + (cz - p0[2]) * dz) / len2;
    t = std::clamp(t, 0.0f, 1.0f);
  }
  const float px = p0[0] + t * dx - cx;
  const float py = p0[1] + t * dy - cy;
  const float pz = p0[2] + t * dz - cz;
  return (px * px + py * py + pz * pz) <= r * r;
}

// Double-sided Möller-Trumbore segment-triangle intersection for t in [0.0, t_max].
bool SegmentHitsTri(const float p0[3], const float p1[3], const FadeTri& tri, float t_max) {
  const float dir[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
  const float e1[3]  = {tri.v1[0] - tri.v0[0], tri.v1[1] - tri.v0[1], tri.v1[2] - tri.v0[2]};
  const float e2[3]  = {tri.v2[0] - tri.v0[0], tri.v2[1] - tri.v0[1], tri.v2[2] - tri.v0[2]};
  const float hx = dir[1] * e2[2] - dir[2] * e2[1];
  const float hy = dir[2] * e2[0] - dir[0] * e2[2];
  const float hz = dir[0] * e2[1] - dir[1] * e2[0];
  const float a = e1[0] * hx + e1[1] * hy + e1[2] * hz;
  if (std::fabs(a) < 1e-7f) return false;
  const float f = 1.0f / a;
  const float sx = p0[0] - tri.v0[0];
  const float sy = p0[1] - tri.v0[1];
  const float sz = p0[2] - tri.v0[2];
  const float u = f * (sx * hx + sy * hy + sz * hz);
  if (u < -0.005f || u > 1.005f) return false;
  const float qx = sy * e1[2] - sz * e1[1];
  const float qy = sz * e1[0] - sx * e1[2];
  const float qz = sx * e1[1] - sy * e1[0];
  const float v = f * (dir[0] * qx + dir[1] * qy + dir[2] * qz);
  if (v < -0.005f || (u + v) > 1.005f) return false;
  const float t = f * (e2[0] * qx + e2[1] * qy + e2[2] * qz);
  return (t >= 0.0f && t <= t_max);
}

// Squared distance from point p to triangle (Ericson, Real-Time Collision Detection),
// optionally writing the closest point on the triangle to out_q.
float PointTriDistSq(const float p[3], const FadeTri& tri, float out_q[3] = nullptr) {
  const float ab[3] = {tri.v1[0] - tri.v0[0], tri.v1[1] - tri.v0[1], tri.v1[2] - tri.v0[2]};
  const float ac[3] = {tri.v2[0] - tri.v0[0], tri.v2[1] - tri.v0[1], tri.v2[2] - tri.v0[2]};
  const float ap[3] = {p[0] - tri.v0[0], p[1] - tri.v0[1], p[2] - tri.v0[2]};
  auto dot3 = [](const float a[3], const float b[3]) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; };
  auto finish = [&](const float q[3]) {
    if (out_q) { out_q[0] = q[0]; out_q[1] = q[1]; out_q[2] = q[2]; }
    const float dx = p[0] - q[0], dy = p[1] - q[1], dz = p[2] - q[2];
    return dx*dx + dy*dy + dz*dz;
  };
  const float d1 = dot3(ab, ap), d2 = dot3(ac, ap);
  if (d1 <= 0.0f && d2 <= 0.0f) return finish(tri.v0);
  const float bp[3] = {p[0] - tri.v1[0], p[1] - tri.v1[1], p[2] - tri.v1[2]};
  const float d3 = dot3(ab, bp), d4 = dot3(ac, bp);
  if (d3 >= 0.0f && d4 <= d3) return finish(tri.v1);
  const float vc = d1 * d4 - d3 * d2;
  if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) {
    const float v = d1 / (d1 - d3);
    const float q[3] = {tri.v0[0] + v * ab[0], tri.v0[1] + v * ab[1], tri.v0[2] + v * ab[2]};
    return finish(q);
  }
  const float cp[3] = {p[0] - tri.v2[0], p[1] - tri.v2[1], p[2] - tri.v2[2]};
  const float d5 = dot3(ab, cp), d6 = dot3(ac, cp);
  if (d6 >= 0.0f && d5 <= d6) return finish(tri.v2);
  const float vb = d5 * d2 - d1 * d6;
  if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) {
    const float w = d2 / (d2 - d6);
    const float q[3] = {tri.v0[0] + w * ac[0], tri.v0[1] + w * ac[1], tri.v0[2] + w * ac[2]};
    return finish(q);
  }
  const float va = d3 * d6 - d5 * d4;
  if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) {
    const float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
    const float q[3] = {
      tri.v1[0] + w * (tri.v2[0] - tri.v1[0]),
      tri.v1[1] + w * (tri.v2[1] - tri.v1[1]),
      tri.v1[2] + w * (tri.v2[2] - tri.v1[2]),
    };
    return finish(q);
  }
  const float denom = 1.0f / (va + vb + vc);
  const float v = vb * denom;
  const float w = vc * denom;
  const float q[3] = {
    tri.v0[0] + ab[0] * v + ac[0] * w,
    tri.v0[1] + ab[1] * v + ac[1] * w,
    tri.v0[2] + ab[2] * v + ac[2] * w,
  };
  return finish(q);
}

void UpdateOccluderFades(const uint8_t* base) {
  // Ensure active stage/tier's FADE footer is loaded (covers both Fight Mode and Stage Select Preview)
  constexpr uint32_t kDatTable = 0x831A64E4u;
  const uint8_t slot = base[kCurSlotAddr];
  if (slot < 2u && base[kStageIdTableAddr + slot] == g_aqu_stage_id) {
    const uint32_t dat_ptr = LoadBe32(base, kDatTable + slot * 4u);
    if (dat_ptr != 0u && LoadBe32(base, dat_ptr + 0x04u) == 0x44325543u) {
      const uint32_t tier1_off = LoadBe32(base, dat_ptr + 0x34u);
      const uint32_t block_ptr = (g_active_tier == 1u && tier1_off != 0u) ? (dat_ptr + tier1_off) : dat_ptr;
      LoadFadeOccludersFromDat(base, block_ptr);
    } else {
      ClearFadeOccluders();
    }
  } else {
    ClearFadeOccluders();
  }
  if (!g_fade_active || g_fade_groups.empty()) return;

  const uint8_t view_idx = FightCameraViewIndex(base);
  const uint32_t cam = kCameraBaseAddr + static_cast<uint32_t>(view_idx) * kCameraStride;
  const float eye[3] = {
    LoadBeFloat(base, cam + kCameraEyeOffset + 0u),
    LoadBeFloat(base, cam + kCameraEyeOffset + 4u),
    LoadBeFloat(base, cam + kCameraEyeOffset + 8u),
  };
  const float tgt[3] = {
    LoadBeFloat(base, cam + kCameraTargetOffset + 0u),
    LoadBeFloat(base, cam + kCameraTargetOffset + 4u),
    LoadBeFloat(base, cam + kCameraTargetOffset + 8u),
  };
  const float fx = tgt[0] - eye[0], fy = tgt[1] - eye[1], fz = tgt[2] - eye[2];
  const float dist2 = fx * fx + fy * fy + fz * fz;
  if (!std::isfinite(dist2) || dist2 < 0.04f || dist2 > 250000.0f) return;

  // Exact DOA4 retail stage wall transparency (82549E10 + 82549A30 + 825662E8 + 8231D750):
  //   1) Camera clearance sphere at cam_eye with DOA4's exact live nearPlane / cos(hfov/2) + 0.10f
  //      (read from 0x83033154 and 0x830366A0, typically ~0.25-0.45m -- NEVER an oversized 1.15-1.45m
  //      sphere that falsely fades nearby gates/railings like Aquarium obj[95] or side walls!).
  //   2) Fighter pelvis sightlines from cam_eye to both active fighters (0x83032938 / 0x83032B38,
  //      matching 82549E10), stopping 0.18m short of the pelvis so walls a fighter is pressed flat
  //      against NEVER fade.
  //   3) For Frozen Peaks rock/ice cave walls (GL1/GL2 groups 1..10) ONLY, add narrow +-0.26m
  //      body-silhouette rays strictly capped 0.80m in front of each fighter so a foreground cave
  //      slab partially covering a fighter's back shoulder/leg fades cleanly while any wall beside
  //      or behind the fighters can NEVER trigger.
  //   4) NO Pass-2 frustum wipeout (which falsely faded 20m curved background walls behind fighters).
  //   5) Smooth DOA4 0.10/frame fade with instant 1.0 snap on camera cuts (82549A30:56).
  constexpr uint32_t kCamNearPlaneAddr = 0x83033154u;
  constexpr uint32_t kCamCosHalfHfovAddr = 0x830366A0u;
  constexpr uint32_t kFighterPelvisBaseAddr = 0x83032938u;  // stride 0x200 (82549E10)
  constexpr uint32_t kFighterPelvisStride = 0x200u;
  constexpr uint32_t kFighterActiveBaseAddr = 0x83033B40u;  // +0x20 byte, stride 0x9C (82549E10)

  const bool in_preview = IsStagePreviewNow(base);
  if (in_preview) {
    for (auto& fg : g_fade_groups) fg.alpha = 1.0f;
    return;
  }
  float targets[6][3];
  float ray_dists[6];
  bool  ray_is_silhouette[6];
  int n_rays = 0;
  float max_fighter_y = 0.0f;

  const float flen_norm = std::sqrt(dist2);
  const float cam_fwd[3] = { fx / flen_norm, fy / flen_norm, fz / flen_norm };
  float rx = cam_fwd[2], rz = -cam_fwd[0];
  const float rlen = std::sqrt(rx * rx + rz * rz);
  if (rlen > 1e-4f) { rx /= rlen; rz /= rlen; } else { rx = 1.0f; rz = 0.0f; }

  // Detect camera cuts (eye displacement > 1.25m or look direction jump > 35 deg) for instant DOA4 snap
  static float s_prev_fade_eye[3] = {0.0f, 0.0f, 0.0f};
  static float s_prev_fade_fwd[3] = {0.0f, 0.0f, 1.0f};
  const float cut_dx = eye[0] - s_prev_fade_eye[0];
  const float cut_dy = eye[1] - s_prev_fade_eye[1];
  const float cut_dz = eye[2] - s_prev_fade_eye[2];
  const float fwd_dot = cam_fwd[0] * s_prev_fade_fwd[0] +
                        cam_fwd[1] * s_prev_fade_fwd[1] +
                        cam_fwd[2] * s_prev_fade_fwd[2];
  const bool camera_cut = !g_prev_fade_valid ||
                          (cut_dx * cut_dx + cut_dy * cut_dy + cut_dz * cut_dz) > (1.25f * 1.25f) ||
                          fwd_dot < 0.82f;
  s_prev_fade_eye[0] = eye[0];
  s_prev_fade_eye[1] = eye[1];
  s_prev_fade_eye[2] = eye[2];
  s_prev_fade_fwd[0] = cam_fwd[0];
  s_prev_fade_fwd[1] = cam_fwd[1];
  s_prev_fade_fwd[2] = cam_fwd[2];
  g_prev_fade_valid = true;

  auto add_ray = [&](float tx, float ty, float tz, bool is_sil) {
    const float dx = tx - eye[0], dy = ty - eye[1], dz = tz - eye[2];
    const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (d > 0.45f && n_rays < 6) {
      targets[n_rays][0] = tx;
      targets[n_rays][1] = ty;
      targets[n_rays][2] = tz;
      ray_dists[n_rays] = d;
      ray_is_silhouette[n_rays] = is_sil;
      ++n_rays;
    }
  };

  const bool is_frozen_peaks = (g_active_stage_kind == 1u);
  if (!in_preview) {
    for (uint32_t side = 0u; side < 2u; ++side) {
      if (base[kFighterActiveBaseAddr + side * kFighterRecStride + 0x20u] == 0u) continue;
      // Prefer DOA4's exact pelvis position (0x83032938 + side * 0x200), falling back to fighter root + 0.90m.
      float px = LoadBeFloat(base, kFighterPelvisBaseAddr + side * kFighterPelvisStride + 0u);
      float py = LoadBeFloat(base, kFighterPelvisBaseAddr + side * kFighterPelvisStride + 4u);
      float pz = LoadBeFloat(base, kFighterPelvisBaseAddr + side * kFighterPelvisStride + 8u);
      const float rpx = LoadBeFloat(base, kFighterRecBaseAddr + side * kFighterRecStride + 0u);
      const float rpy = LoadBeFloat(base, kFighterRecBaseAddr + side * kFighterRecStride + 4u);
      const float rpz = LoadBeFloat(base, kFighterRecBaseAddr + side * kFighterRecStride + 8u);
      const bool pelvis_ok = std::isfinite(px) && std::isfinite(py) && std::isfinite(pz) &&
                             std::fabs(px) < 200.0f && std::fabs(pz) < 200.0f &&
                             (px != 0.0f || py != 0.0f || pz != 0.0f);
      if (!pelvis_ok) {
        if (!std::isfinite(rpx) || !std::isfinite(rpy) || !std::isfinite(rpz) ||
            std::fabs(rpx) >= 200.0f || std::fabs(rpz) >= 200.0f) {
          continue;
        }
        px = rpx;
        py = rpy + 0.90f;
        pz = rpz;
      }
      if (std::isfinite(rpy) && rpy > max_fighter_y) max_fighter_y = rpy;
      if (py - 0.90f > max_fighter_y) max_fighter_y = py - 0.90f;
      add_ray(px, py, pz, false);
      if (is_frozen_peaks) {
        // Tight foreground-only shoulder silhouette rays (+-0.26m, t_max stops 0.80m in front of fighter)
        add_ray(px - rx * 0.26f, py, pz - rz * 0.26f, true);
        add_ray(px + rx * 0.26f, py, pz + rz * 0.26f, true);
      }
    }
  }
  if (n_rays == 0) {
    add_ray(tgt[0], tgt[1] + 0.50f, tgt[2], false);
  }

  const bool is_gl2_cave = (g_active_stage_kind == 1u && g_active_tier == 1u);
  // Only hide GL2's upper cavern ceiling/overhang (Group 18 = 8,285 verts, y=[5.3, 23.8]) when the
  // CAMERA ITSELF is high up inside/above the cavern overhang looking DOWN (e.g. GL1->GL2 plunge),
  // NEVER just because fighters are lifted into an air throw (Tengu/Ryu) while the camera looks UP!
  const bool cam_in_gl2_overhang =
      (is_gl2_cave && !in_preview &&
       (eye[1] > 5.4f || (g_gl2_landing_cam_frames > 0u && eye[1] > 4.5f)));
  // Exact DOA4 82549A30:199-210 sphere radius: nearPlane / cos(hfov/2) + 0.10f
  const float near_plane = LoadBeFloat(base, kCamNearPlaneAddr);
  const float cos_half_hfov = LoadBeFloat(base, kCamCosHalfHfovAddr);
  float doa4_sphere_r = 0.36f;
  if (std::isfinite(near_plane) && near_plane > 0.02f && near_plane < 2.0f &&
      std::isfinite(cos_half_hfov) && cos_half_hfov > 0.35f && cos_half_hfov <= 1.0f) {
    doa4_sphere_r = std::clamp(near_plane / cos_half_hfov + 0.10f, 0.25f, 0.75f);
  }
  const float wall_near_rad = cam_in_gl2_overhang ? 1.25f : doa4_sphere_r;
  const float prop_near_rad = cam_in_gl2_overhang ? 1.00f : doa4_sphere_r;

  for (size_t gi = 0; gi < g_fade_groups.size(); ++gi) {
    FadeGroup& fg = g_fade_groups[gi];
    if (is_gl2_cave && gi == 17u) {
      if (cam_in_gl2_overhang) {
        fg.alpha = 0.0f;
      } else {
        fg.alpha = std::min(1.0f, fg.alpha + 0.12f);
      }
      continue;
    }
    if (fg.tris.empty()) {
      fg.alpha = 1.0f;
      continue;
    }
    const bool is_perimeter_wall = (g_active_stage_kind == 1u && gi < 10u) ||
                                   (g_active_stage_kind == 3u && gi >= 1u);
    const bool allow_sil_rays = (g_active_stage_kind == 1u && g_active_tier == 0u && gi < 10u);
    const float cam_near_rad = is_perimeter_wall ? wall_near_rad : prop_near_rad;
    const float cam_near_rad_sq = cam_near_rad * cam_near_rad;
    const float stop_margin = is_gl2_cave ? (is_perimeter_wall ? 0.35f : 0.25f)
                                          : (is_perimeter_wall ? 0.18f : 0.25f);

    bool occluded = false;
    const float ex = eye[0] - fg.cx, ey = eye[1] - fg.cy, ez = eye[2] - fg.cz;
    const float broad_r = fg.r + cam_near_rad + 0.5f;
    bool in_broad = (ex * ex + ey * ey + ez * ez) <= broad_r * broad_r;
    if (!in_broad) {
      for (int ri = 0; ri < n_rays; ++ri) {
        if (ray_is_silhouette[ri] && !allow_sil_rays) continue;
        if (SegmentHitsSphere(eye, targets[ri], fg.cx, fg.cy, fg.cz, fg.r + 0.5f)) {
          in_broad = true;
          break;
        }
      }
    }
    if (in_broad) {
      for (const FadeTri& tri : fg.tris) {
        // 1) Exact DOA4 camera near-plane clearance sphere test (82549A30:210 geom_SphereVsMeshTest)
        float q[3];
        const float d2_eye = PointTriDistSq(eye, tri, q);
        if (d2_eye <= cam_near_rad_sq) {
          occluded = true;
          break;
        }
        // 2) Exact DOA4 segment-vs-mesh fighter sightlines (82549A30:179 geom_SegmentVsMeshTest)
        for (int ri = 0; ri < n_rays; ++ri) {
          if (ray_is_silhouette[ri] && !allow_sil_rays) continue;
          const float d = ray_dists[ri];
          const float margin = ray_is_silhouette[ri] ? 0.80f : stop_margin;
          if (d <= margin + 0.15f) continue;
          const float t_max = std::clamp((d - margin) / d, 0.05f, ray_is_silhouette[ri] ? 0.86f : 0.96f);
          if (SegmentHitsTri(eye, targets[ri], tri, t_max)) {
            occluded = true;
            break;
          }
        }
        if (occluded) break;
      }
    }
    if (occluded) {
      const float fade_step = (camera_cut || cam_in_gl2_overhang) ? 1.0f : (is_perimeter_wall ? 0.10f : 0.20f);
      fg.alpha = std::max(0.0f, fg.alpha - fade_step);
    } else {
      const float fade_step = camera_cut ? 1.0f : 0.10f;
      fg.alpha = std::min(1.0f, fg.alpha + fade_step);
    }
  }
}

void UpdateAquEnvironment(uint8_t* base) {
  const uint32_t aqu_env  = kStageEnvTable      + static_cast<uint32_t>(g_aqu_stage_id) * kStageEnvStride;
  const uint32_t aqu_wenv = kStageWorldEnvTable + static_cast<uint32_t>(g_aqu_stage_id) * kStageEnvStride;
  const uint32_t aqu_fog  = kStageFogTable      + static_cast<uint32_t>(g_aqu_stage_id) * kStageFogStride;
  if (StagesAllowedNow(base) && g_swap.LightIsOurs(base, IsGuestRwMapped)) {
    g_swap.KeepRows(base);
    g_ours_ran = true;
    const uint32_t saf_env  = kStageEnvTable      + static_cast<uint32_t>(g_saf_stage_id) * kStageEnvStride;
    const uint32_t saf_wenv = kStageWorldEnvTable + static_cast<uint32_t>(g_saf_stage_id) * kStageEnvStride;
    const uint32_t saf_fog  = kStageFogTable      + static_cast<uint32_t>(g_saf_stage_id) * kStageFogStride;
    DOA4_RB_ANNOUNCE(base + aqu_env, kStageEnvStride);
    std::memcpy(base + aqu_env, base + saf_env, kStageEnvStride);
    DOA4_RB_ANNOUNCE(base + aqu_wenv, kStageEnvStride);
    std::memcpy(base + aqu_wenv, base + saf_wenv, kStageEnvStride);
    DOA4_RB_ANNOUNCE(base + aqu_fog, kStageFogStride);
    std::memcpy(base + aqu_fog, base + saf_fog, kStageFogStride);

    // Detect active custom stage kind from D2UC + 0x38 (1 = Frozen Peaks Dual, 2 = New Zack Island BC)
    uint32_t kind = g_active_stage_kind;
    constexpr uint32_t kDatTable = 0x831A64E4u;
    const uint8_t slot = base[kCurSlotAddr];
    if (slot < 2u && base[kStageIdTableAddr + slot] == g_aqu_stage_id) {
      const uint32_t dat_ptr = LoadBe32(base, kDatTable + slot * 4u);
      if (dat_ptr != 0u && LoadBe32(base, dat_ptr + 0x04u) == 0x44325543u) {
        kind = LoadBe32(base, dat_ptr + 0x38u);
      }
    }

    // The fog of every stage below is made by hand; none of it is DOA2U's own.
    if (kind == 1u && g_active_tier == 0u) {
      if (g_gl1_clear_weather) {
        // Frozen Peaks Upper (GL1 Clear Alpine): crisp sunny mountain air
        StoreBeFloat(base, aqu_fog + 0u,  520.0f);
        StoreBeFloat(base, aqu_fog + 4u,  178.0f);
        StoreBeFloat(base, aqu_fog + 8u,  204.0f);
        StoreBeFloat(base, aqu_fog + 12u, 236.0f);
        StoreBeFloat(base, aqu_fog + 16u, 320.0f);
        StoreBeFloat(base, aqu_fog + 20u, 192.0f);
        StoreBeFloat(base, aqu_fog + 24u, 214.0f);
        StoreBeFloat(base, aqu_fog + 28u, 240.0f);
        StoreBeFloat(base, aqu_fog + 32u, 45.0f);
        StoreBeFloat(base, aqu_fog + 36u, 0.14f);
      } else {
        // Frozen Peaks Upper (GL1 Blizzard): soft overcast winter blizzard mist
        StoreBeFloat(base, aqu_fog + 0u,  220.0f);
        StoreBeFloat(base, aqu_fog + 4u,  172.0f);
        StoreBeFloat(base, aqu_fog + 8u,  180.0f);
        StoreBeFloat(base, aqu_fog + 12u, 192.0f);
        StoreBeFloat(base, aqu_fog + 16u, 115.0f);
        StoreBeFloat(base, aqu_fog + 20u, 178.0f);
        StoreBeFloat(base, aqu_fog + 24u, 185.0f);
        StoreBeFloat(base, aqu_fog + 28u, 196.0f);
        StoreBeFloat(base, aqu_fog + 32u, 18.0f);
        StoreBeFloat(base, aqu_fog + 36u, 0.58f);
      }
    } else if (kind == 1u && g_active_tier == 1u) {
      // Frozen Peaks Lower (GL2): Clear Blue Cave vs Blizzard-Carried-Over
      if (g_fp_select_mode == 0u) {
        StoreBeFloat(base, aqu_fog + 0u,  195.0f);
        StoreBeFloat(base, aqu_fog + 4u,   96.0f);
        StoreBeFloat(base, aqu_fog + 8u,  120.0f);
        StoreBeFloat(base, aqu_fog + 12u, 146.0f);
        StoreBeFloat(base, aqu_fog + 16u, 102.0f);
        StoreBeFloat(base, aqu_fog + 20u, 114.0f);
        StoreBeFloat(base, aqu_fog + 24u, 138.0f);
        StoreBeFloat(base, aqu_fog + 28u, 162.0f);
        StoreBeFloat(base, aqu_fog + 32u, 16.0f);
        StoreBeFloat(base, aqu_fog + 36u, 0.48f);
      } else {
        StoreBeFloat(base, aqu_fog + 0u,  260.0f);
        StoreBeFloat(base, aqu_fog + 4u,  116.0f);
        StoreBeFloat(base, aqu_fog + 8u,  146.0f);
        StoreBeFloat(base, aqu_fog + 12u, 174.0f);
        StoreBeFloat(base, aqu_fog + 16u, 145.0f);
        StoreBeFloat(base, aqu_fog + 20u, 136.0f);
        StoreBeFloat(base, aqu_fog + 24u, 162.0f);
        StoreBeFloat(base, aqu_fog + 28u, 186.0f);
        StoreBeFloat(base, aqu_fog + 32u, 28.0f);
        StoreBeFloat(base, aqu_fog + 36u, 0.28f);
      }
    } else if (kind == 3u) {
      // The Aquarium (SEA): deep azure underwater gallery haze (crystal clear inside arena, lush ocean depth outside)
      StoreBeFloat(base, aqu_fog + 0u,  210.0f);
      StoreBeFloat(base, aqu_fog + 4u,   12.0f);
      StoreBeFloat(base, aqu_fog + 8u,   76.0f);
      StoreBeFloat(base, aqu_fog + 12u, 126.0f);
      StoreBeFloat(base, aqu_fog + 16u, 140.0f);
      StoreBeFloat(base, aqu_fog + 20u,  14.0f);
      StoreBeFloat(base, aqu_fog + 24u,  88.0f);
      StoreBeFloat(base, aqu_fog + 28u, 142.0f);
      StoreBeFloat(base, aqu_fog + 32u,  36.0f);
      StoreBeFloat(base, aqu_fog + 36u, 0.44f);
    } else if (kind == 2u) {
      // New Zack Island (BC): soft warm tropical horizon sky-blue haze
      // (crystal clear across the beach & lagoon, gently blending far islands into the tropical horizon!)
      StoreBeFloat(base, aqu_fog + 0u,  680.0f);
      StoreBeFloat(base, aqu_fog + 4u,  126.0f);
      StoreBeFloat(base, aqu_fog + 8u,  164.0f);
      StoreBeFloat(base, aqu_fog + 12u, 198.0f);
      StoreBeFloat(base, aqu_fog + 16u, 520.0f);
      StoreBeFloat(base, aqu_fog + 20u, 134.0f);
      StoreBeFloat(base, aqu_fog + 24u, 174.0f);
      StoreBeFloat(base, aqu_fog + 28u, 206.0f);
      StoreBeFloat(base, aqu_fog + 32u, 190.0f);
      StoreBeFloat(base, aqu_fog + 36u, 0.34f);
    } else {
      // Other clear stages: disable distance fog completely
      StoreBeFloat(base, aqu_fog + 0u,  5000.0f);
      StoreBeFloat(base, aqu_fog + 4u,  150.0f);
      StoreBeFloat(base, aqu_fog + 8u,  200.0f);
      StoreBeFloat(base, aqu_fog + 12u, 240.0f);
      StoreBeFloat(base, aqu_fog + 16u, 4000.0f);
      StoreBeFloat(base, aqu_fog + 20u, 150.0f);
      StoreBeFloat(base, aqu_fog + 24u, 200.0f);
      StoreBeFloat(base, aqu_fog + 28u, 240.0f);
      StoreBeFloat(base, aqu_fog + 32u, 1000.0f);
      StoreBeFloat(base, aqu_fog + 36u, 0.0f);
    }
  } else {
    g_swap.PutRowsBack(base);
  }
}

uint8_t FindStageIdByCode(const uint8_t* base, const char* code) {
  std::string needle = "\\stage_" + ToLowerAscii(code) + "\\";
  for (uint32_t id = 0; id < kNumStageIds; ++id) {
    const uint16_t fid = LoadBe16(base, kStageFilesTable + id * 4u);
    if (fid >= kNumGameFiles) continue;
    const uint32_t name_ptr = LoadBe32(base, kFileNamesTable + fid * 4u);
    if (name_ptr < 0x82000000u || name_ptr > 0x83600000u) continue;
    std::string path;
    for (uint32_t k = 0; k < 96u; ++k) {
      char c = static_cast<char>(base[name_ptr + k]);
      if (c == '\0') break;
      path.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    if (path.find(needle) != std::string::npos) {
      return static_cast<uint8_t>(id);
    }
  }
  return 0xFFu;
}

void InstallD2ucCollisionBlock(PPCContext& ctx, uint8_t* base, uint32_t block_ptr) {
  constexpr uint32_t kFloorObj = 0x82E76500u;
  constexpr uint32_t kFlagWord = 0x82E764F0u;
  constexpr uint32_t kWallsObj = 0x82E76580u;

  LoadFadeOccludersFromDat(base, block_ptr);

  const uint32_t sec_off = LoadBe32(base, block_ptr + 0x08u);
  const uint32_t nv      = LoadBe32(base, block_ptr + 0x0Cu);
  const uint32_t nt      = LoadBe32(base, block_ptr + 0x10u);
  const uint32_t ne      = LoadBe32(base, block_ptr + 0x14u);
  const uint32_t nx      = LoadBe32(base, block_ptr + 0x18u);
  const uint32_t nz      = LoadBe32(base, block_ptr + 0x1Cu);
  const float x0         = LoadBeFloat(base, block_ptr + 0x20u);
  const float z0         = LoadBeFloat(base, block_ptr + 0x24u);
  const float cell       = LoadBeFloat(base, block_ptr + 0x28u);
  const float height     = LoadBeFloat(base, block_ptr + 0x2Cu);

  const uint32_t sec = block_ptr + sec_off;
  const uint32_t p0 = sec + LoadBe32(base, sec + 0x00u);
  const uint32_t p1 = sec + LoadBe32(base, sec + 0x04u);
  const uint32_t p2 = sec + LoadBe32(base, sec + 0x08u);
  const uint32_t p3 = sec + LoadBe32(base, sec + 0x0Cu);
  const uint32_t p4 = sec + LoadBe32(base, sec + 0x10u);

  StoreBe32(base, kFlagWord, 1u);

  const PPCContext saved = ctx;
  ctx.r1.u32 -= 0x90u;

  // 1. Floor::SetMesh(floor, verts, nv, tris, nt, height)
  ctx.r3.u64 = kFloorObj;
  ctx.r4.u64 = p0;
  ctx.r5.u64 = nv;
  ctx.r6.u64 = p1;
  ctx.r7.u64 = nt;
  ctx.f1.f64 = static_cast<double>(height);
  __imp__sub_82550830(ctx, base);

  // Cache exact D2UC floor height grid for New Zack Island (BC) so coconuts & ducks rest on true terrain height!
  if (g_active_stage_kind == 2u && nx > 0u && nz > 0u && nv == (nx + 1u) * (nz + 1u) &&
      IsGuestRwMapped(p0, nv * 16u)) {
    g_bc_d2uc_nx = nx;
    g_bc_d2uc_nz = nz;
    g_bc_d2uc_x0 = x0;
    g_bc_d2uc_z0 = z0;
    g_bc_d2uc_cell = cell;
    g_bc_d2uc_y.resize(nv);
    for (uint32_t i = 0u; i < nv; ++i) {
      g_bc_d2uc_y[i] = LoadBeFloat(base, p0 + i * 16u + 4u);
    }
  }

  // 2. Floor::SetGrid(floor, grid, xmin, xmax, zmin, zmax, cell, nz, nx)
  ctx.r3.u64 = kFloorObj;
  ctx.r4.u64 = p2;
  ctx.r7.u64 = nz;
  ctx.r10.u64 = nx;
  StoreBe32(base, ctx.r1.u32 + 0x54u, nz);
  ctx.f1.f64 = static_cast<double>(x0);
  ctx.f2.f64 = static_cast<double>(x0 + static_cast<float>(nx) * cell);
  ctx.f3.f64 = static_cast<double>(z0);
  ctx.f4.f64 = static_cast<double>(z0 + static_cast<float>(nz) * cell);
  ctx.f5.f64 = static_cast<double>(cell);
  __imp__sub_825504F8(ctx, base);

  // 3. Walls: restore any previously parked breakable-prop vertices if re-installing the same buffer,
  // then run SetWalls(0x82E76580) and snapshot/sync the breakable prop cylinders (GL1 snowman, GL2 crystals).
  // Always restore GL1's 0x2626 cliff rim edges in tier-0 memory BEFORE switching away or re-snapshotting!
  SetGl1CliffRimWallsEnabled(base, true);
  const guards::WallSource source{g_active_dat_ptr, block_ptr, ne, p3, p4};
  RestoreAllPropWalls(base);
  const bool prev_source_valid = guards::WallSourceStillLoaded(base, g_walls.source, IsGuestRwMapped);
  const bool source_changed = (p3 != g_walls.p3 || p4 != g_walls.p4 || ne != g_walls.ne || !prev_source_valid);
  if (source_changed) {
    if (g_walls.source.dat_ptr != source.dat_ptr || !prev_source_valid) {
      g_walls.ClearPropCache();
    } else {
      g_walls.CacheActiveProps();
    }
    g_walls.ForgetProps();
  }
  g_walls.source = source;
  g_walls.p3 = p3;
  g_walls.p4 = p4;
  g_walls.ne = ne;
  const bool restored_from_cache = source_changed && g_walls.RestoreCachedProps(source);
  const bool need_snapshot = source_changed && !restored_from_cache;
  StoreBe32(base, kWallsObj + 0x04u, ne);
  StoreBe32(base, kWallsObj + 0x08u, p3);
  StoreBe32(base, kWallsObj + 0x0Cu, p4);
  ctx.r3.u64 = kWallsObj;
  __imp__sub_82555860(ctx, base);

  // Snapshot ALL GL1 inner arena wall edges (excluding the 0xFE outer chasm boundary and the last 6
  // breakable snowman edges) AFTER sub_82555860 resolves byte +0xB. During the ~50-frame cliffside slope
  // roll-down (g_gl1_on_cliff_slope), disabling all inner upper-arena edges prevents ANY DOA4 wall/edge
  // clamp (including the far-left corner's 0x10 edge) from teleporting a far-left tumbling victim back
  // uphill onto the plateau; SetGl1CliffRimWallsEnabled(true) restores every edge byte-for-byte!
  if (g_active_stage_kind == 1u && g_active_tier == 0u &&
      (p4 != g_walls.rim_p4 || ne != g_walls.rim_ne || g_walls.rim.empty()) &&
      IsGuestRwMapped(p4, ne * 12u)) {
    g_walls.rim.clear();
    g_walls.rim_p4 = p4;
    g_walls.rim_ne = ne;
    g_walls.rim_source = source;
    const uint32_t inner_limit = (ne > 6u) ? (ne - 6u) : ne;
    for (uint32_t ei = 0; ei < inner_limit; ++ei) {
      const uint32_t e_addr = p4 + ei * 12u;
      const uint16_t mat = LoadBe16(base, e_addr + 6u);
      const uint8_t m_lo = static_cast<uint8_t>(mat & 0xFFu);
      const uint8_t m_hi = static_cast<uint8_t>(mat >> 8);
      if (m_lo != 0xFEu && m_hi != 0xFEu) {
        RimEdge ce{};
        ce.edge_idx = ei;
        std::memcpy(ce.orig_bytes, base + e_addr, 12u);
        g_walls.rim.push_back(ce);
      }
    }
  }
  if (g_active_stage_kind == 1u && g_active_tier == 0u &&
      (g_gl1_on_cliff_slope || g_gl1_entering_slope_displacement)) {
    SetGl1CliffRimWallsEnabled(base, false);
  }

  const uint32_t n_ov = (p4 > p3) ? ((p4 - p3) / 12u) : 0u;
  auto snapshot_prop = [&](PropWall& wb, uint32_t e0, uint32_t ec) {
    if (e0 + ec > ne || e0 + ec > n_ov) return;
    wb.edge_start = e0;
    wb.edge_count = ec;
    wb.vert_start = e0;
    wb.vert_count = ec;
    wb.orig_mat11.resize(ec);
    wb.orig_verts.resize(ec * 3u);
    for (uint32_t i = 0; i < ec; ++i) {
      wb.orig_mat11[i] = base[p4 + (e0 + i) * 12u + 11u];
      const uint32_t v_addr = p3 + (e0 + i) * 12u;
      wb.orig_verts[i * 3u + 0u] = LoadBeFloat(base, v_addr + 0u);
      wb.orig_verts[i * 3u + 1u] = LoadBeFloat(base, v_addr + 4u);
      wb.orig_verts[i * 3u + 2u] = LoadBeFloat(base, v_addr + 8u);
    }
  };
  if (g_active_stage_kind == 1u && g_active_tier == 0u && ne >= 6u) {
    if (need_snapshot || g_walls.snowman.orig_verts.empty()) {
      snapshot_prop(g_walls.snowman, ne - 6u, 6u);
      g_walls.CacheActiveProps();
    }
    if (!g_gl1_snowman_present || g_gl1_snowman_broken) {
      SetPropWallEnabled(base, g_walls.snowman, false);
    } else if (restored_from_cache) {
      if (!g_walls.PropMatchesGuest(base, g_walls.snowman, true, IsGuestRwMapped)) {
        SetPropWallEnabled(base, g_walls.snowman, true);
      } else {
        g_walls.snowman.off = false;
      }
    }
  } else if (g_active_stage_kind == 1u && g_active_tier == 1u && ne >= 30u) {
    bool snapped_any = false;
    for (uint32_t ci = 0; ci < 5u; ++ci) {
      if (need_snapshot || g_walls.crystals[ci].orig_verts.empty()) {
        snapshot_prop(g_walls.crystals[ci], ne - 30u + ci * 6u, 6u);
        snapped_any = true;
      }
      if (g_gl2_crystal_broken[ci]) {
        SetPropWallEnabled(base, g_walls.crystals[ci], false);
      } else if (restored_from_cache) {
        if (!g_walls.PropMatchesGuest(base, g_walls.crystals[ci], true, IsGuestRwMapped)) {
          SetPropWallEnabled(base, g_walls.crystals[ci], true);
        } else {
          g_walls.crystals[ci].off = false;
        }
      }
    }
    if (snapped_any) g_walls.CacheActiveProps();
  }

  ctx = saved;
  REXLOG_INFO("[doa4][DOA2U_STAGES] Installed D2UC collision tier={} (nv={}, nt={}, ne={}, grid={}x{})",
              unsigned(g_active_tier), nv, nt, ne, nx, nz);
}

void ActivateCustomTier(PPCContext& ctx, uint8_t* base, uint8_t want_tier) {
  constexpr uint32_t kDatTable = 0x831A64E4u;
  const uint8_t slot = base[kCurSlotAddr];
  if (slot >= 2u || base[kStageIdTableAddr + slot] != g_aqu_stage_id) {
    SetAquCliffVtable(ctx, base, false);
    return;
  }
  const uint32_t dat_ptr = LoadBe32(base, kDatTable + slot * 4u);
  if (dat_ptr == 0u || LoadBe32(base, dat_ptr + 0x04u) != 0x44325543u) {
    g_active_stage_kind = 0u;
    g_active_tier = 0u;
    g_active_dat_ptr = 0u;
    g_walls.ClearPropCache();
    SetAquCliffVtable(ctx, base, false);
    ClearFadeOccluders();
    return;
  }
  const uint32_t tier1_off = LoadBe32(base, dat_ptr + 0x34u);
  const uint32_t stage_kind = LoadBe32(base, dat_ptr + 0x38u);
  const uint8_t tier = (want_tier != 0u && tier1_off != 0u) ? 1u : 0u;

  // Install lists no stage without its tables; the word comes from game memory, so it is not trusted with a null pointer.
  const uint8_t prev_tier = g_active_tier;
  g_active_stage_kind = g_tables.Has(stage_kind) ? static_cast<uint8_t>(stage_kind) : uint8_t(0);
  g_active_tier = tier;
  g_active_dat_ptr = dat_ptr;
  if (tier != prev_tier) {
    g_prev_fade_valid = false;
  }
  const bool is_spectator = IsOnlineSpectator(base);
  const bool in_ko_replay = (EffectiveFightPhaseNow(base) == 4u);
  const bool preserve_slope = ShouldPreserveSlopeModeOnReset(
      is_spectator, g_active_stage_kind, tier, in_ko_replay,
      g_gl1_entering_slope_displacement, base[kStageModeByteAddr] != 0u);
  if (!preserve_slope) {
    g_round_active_frames = 0u;
    g_gl1_on_cliff_slope = false;
    g_gl1_slope_frames = 0u;
    g_swap.SlopeOff(base);
  }

  const uint32_t block_ptr = (tier == 1u) ? (dat_ptr + tier1_off) : dat_ptr;
  InstallD2ucCollisionBlock(ctx, base, block_ptr);
  // Enable Seaside Market-style cliff/stair throws & snowy cliff-side tumble ONLY on GL1 Upper (tier 0);
  // restore AQU's original vtable on GL2 Lower (tier 1) and all other custom stages.
  SetAquCliffVtable(ctx, base, (g_active_stage_kind == 1u && tier == 0u));
  UpdateAquEnvironment(base);
  g_dynamic_prebind_pending = true;
}

}  // namespace

void SetStageProcess(bool stage_process, bool scripted) {
  g_snowman_dice = SnowmanDice(scripted, static_cast<uint64_t>(std::chrono::system_clock::now().time_since_epoch().count()));
  g_stage_process = stage_process;
}

bool StagesAllowedNow(const uint8_t* base) {
  if (base == nullptr) return false;
  const bool in_room = InOnlineRoom();
  const bool room_ok = in_room && (doa4::rpo::live::RoomHasSharedDoa2uStages() ||
                                   (IsDoa2uMatchStageId(g_active_virtual_stage_id) && g_swap.valid &&
                                    g_swap.OurStageLoaded(base, IsGuestRwMapped)));
  return StagesAllowed({.np_online = doa4::np::Online(),
                        .rpo_in_room = in_room,
                        .rpo_room_stages_ok = room_ok,
                        .vanilla = doa4::vanilla::Running(),
                        .lobby_process = g_stage_process,
                        .guest_online_word = LoadBe32(base, kOnlineWordAddr)});
}

void RestoreTatami(uint8_t* base) {
  if (base == nullptr || NoStages() || !g_swap.valid) return;
  const PutBack done = PutTatamiBack(base, g_swap, g_walls, g_vbuf_ring, IsGuestRwMapped);
  g_active_virtual_stage_id = 0u;
  g_last_preview_virtual_id = 0u;
  g_spectator_sync.Reset();
  if (g_ours_ran || done.Any()) {
    // Our own side of it: the sounds stop, and nothing keeps an address in the stage that is left.
    g_ours_ran = false;
    ClearFadeOccluders();
    ClearDynamicParticles();
    g_gl1_on_cliff_slope = false;
    g_gl1_pair_slope_throw = false;
    g_gl1_entering_slope_displacement = false;
    if (IsGuestRwMapped(kMatchStateRecordAddr + kSpectatorSyncOffset, kSpectatorSyncBytes) &&
        base[kMatchStateRecordAddr + kSpectatorSyncOffset] == kSpectatorSyncMagic) {
      DOA4_RB_ANNOUNCE(base + kMatchStateRecordAddr + kSpectatorSyncOffset, kSpectatorSyncBytes);
      std::memset(base + kMatchStateRecordAddr + kSpectatorSyncOffset, 0, kSpectatorSyncBytes);
    }
    if (!g_swap.OurStageLoaded(base, IsGuestRwMapped)) {
      g_active_stage_kind = 0u;
      g_active_tier = 0u;
      g_active_dat_ptr = 0u;
      g_walls.ClearPropCache();
    }
  }
  if (done.Any()) {
    REXLOG_INFO("[doa4][DOA2U_STAGES] Tatami put back: files={} light={} table={} walls={} buffers={} slope={} list={} "
                "slots dropped={:#x} loading={:#x}",
                done.files, done.light, done.table, done.walls, done.buffers, done.slope, done.list,
                unsigned(done.slots_dropped), unsigned(done.slots_loading));
  }
}

// For hooks on the game's main thread that do not draw: the gate, and when it is closed, Tatami put back before the game
// goes on. The hooks that draw ask StagesAllowedNow only.
//
// For whoever lets a room open in another way than the online menus: a gate that closes between sub_823E45F8, which asks for
// the fight's stage, and sub_823E4C48, which looks for it, is not covered. FindSlot then answers -1 for a slot loaded with
// ours, and the game stores that as the active slot without a check.
bool GateOpen(uint8_t* base) {
  if (StagesAllowedNow(base)) return true;
  RestoreTatami(base);
  return false;
}

// One of a stage's files, as it is or packed (NAME.pak). Null when it cannot be opened or is damaged.
std::shared_ptr<const doa4::afs::Source> OpenStageFile(const fs::path& path) {
  std::shared_ptr<const doa4::afs::Source> file = doa4::afs::FileSource::Open(path);
  if (path.extension() != ".pak") return file;
  auto src = PackedSource::Open(std::move(file));
  if (!src) REXLOG_WARN("[doa4][DOA2U_STAGES] {} is damaged: this stage is left out", doa4::Utf8(path));
  return src;
}

// The word at +0x38 of a stage's data: 1 Frozen Peaks, 2 New Zack Island, 3 Aquarium. False when anything in the file
// points out of it (StageDataProblem).
bool ReadStageKind(const doa4::afs::Source& dat, uint32_t* kind, std::string* why) {
  constexpr uint64_t kMostBytes = 64u << 20;  // the largest one the import makes has less than 1 MB
  *why = "stage_dat.bin cannot be read";
  if (dat.size() > kMostBytes) return false;
  std::vector<uint8_t> bytes(static_cast<size_t>(dat.size()));
  if (!dat.Read(0, bytes.data(), bytes.size())) return false;
  *why = StageDataProblem(bytes);
  if (!why->empty()) {
    *why = "stage_dat.bin: " + *why;
    return false;
  }
  *kind = guards::ReadBe32(bytes.data(), 0x38u);
  return true;
}

struct OpenStage {
  StageFiles files;
  std::shared_ptr<const doa4::afs::Source> tp, dat;
};

// The stages of a set that can be shown: their files open, their number tables taken in.
std::vector<OpenStage> OpenStages(StageSet set) {
  for (const std::string& problem : set.problems) REXLOG_WARN("[doa4][DOA2U_STAGES] {}", problem);
  std::vector<OpenStage> out;
  for (StageFiles& stage : set.stages) {
    // LoadStageSet read these files a moment ago to check them. One that changes in between is not found out by its SHA-1:
    // accepted, since each part of a .pak has its own CRC and motion.bin is checked where it is read.
    auto tp = OpenStageFile(stage.tp), dat = OpenStageFile(stage.dat);
    if (!tp || !dat) continue;
    std::string why;
    uint32_t kind = 0u;
    if (!ReadStageKind(*dat, &kind, &why) || !g_tables.Load(stage.motion, kind, &why)) {
      REXLOG_WARN("[doa4][DOA2U_STAGES] The stage '{}' is not listed: {}", stage.name, why);
      continue;
    }
    out.push_back({std::move(stage), std::move(tp), std::move(dat)});
  }
  return out;
}

bool ReadSourceBytes(const doa4::afs::Source& src, std::vector<uint8_t>* out) {
  constexpr uint64_t kMostBytes = 64u << 20;
  if (src.size() > kMostBytes) return false;
  out->resize(static_cast<size_t>(src.size()));
  return out->empty() || src.Read(0, out->data(), out->size());
}

bool ReadMotionBytes(const fs::path& path, std::vector<uint8_t>* out) {
  constexpr uintmax_t kMostBytes = 1u << 20;
  std::error_code ec;
  if (!fs::is_regular_file(path, ec)) return false;
  const uintmax_t size = fs::file_size(path, ec);
  if (ec || size > kMostBytes) return false;
  out->resize(static_cast<size_t>(size));
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  return size == 0u || static_cast<bool>(in.read(reinterpret_cast<char*>(out->data()), std::streamsize(size)));
}

std::vector<StageDigest> LocalStageDigests() {
  if (NoStages()) return {};
  return g_local_digests;
}

ListedStages Install(rex::filesystem::IFileSystem& vfs, const fs::path& game_root, uint8_t* guest_base,
                     const std::function<StageSet()>& installed_set) {
  if (!g_stage_process) return {};
  g_local_digests.clear();
  ListedStages listed;
  std::vector<OpenStage> stages;
  std::error_code ec;
  if (const fs::path custom_dir = GetCustomStagesDir(); !custom_dir.empty() && fs::is_directory(custom_dir, ec)) {
    const std::string unread = ForEachEntry(custom_dir, [](const fs::directory_entry& entry) {
      std::error_code file_ec;
      const std::string ext = ToLowerAscii(doa4::TryUtf8(entry.path().extension()).value_or(""));
      if (!entry.is_regular_file(file_ec) || (ext != ".tp" && ext != ".bin")) return true;
      REXLOG_WARN("[doa4][DOA2U_STAGES] {} is not used: a stage needs its own folder in custom_stages/slots, with its motion.bin",
                  doa4::TryUtf8(entry.path().filename()).value_or("A file in custom_stages"));
      return false;
    });
    if (!unread.empty()) {
      REXLOG_WARN("[doa4][DOA2U_STAGES] {} could not be read to its end: {}", doa4::Utf8(custom_dir), unread);
    }
    stages = OpenStages(FolderStageSet(custom_dir / "slots", kSoundNames));
    listed.custom = !stages.empty();
    if (listed.custom) {
      REXLOG_INFO("[doa4][DOA2U_STAGES] The {} stage(s) of {} are used, and no installed set", stages.size(),
                  doa4::Utf8(custom_dir / "slots"));
    }
  }
  if (stages.empty()) stages = OpenStages(installed_set());
  if (stages.empty()) return listed;

  const fs::path stg_path = game_root / "stg.afs";
  auto orig = doa4::afs::FileSource::Open(stg_path);
  if (!orig) {
    REXLOG_WARN("[doa4][DOA2U_STAGES] Could not open {}", doa4::Utf8(stg_path));
    return listed;
  }

  std::string err;
  auto toc = doa4::afs::ReadToc(*orig, &err);
  if (!toc) {
    REXLOG_WARN("[doa4][DOA2U_STAGES] Failed reading stg.afs TOC: {}", err);
    return listed;
  }
  std::vector<doa4::afs::Replacement> replacements;
  std::map<uint32_t, std::string> labels;

  if (guest_base != nullptr) {
    const uint8_t aqu_id = FindStageIdByCode(guest_base, "AQU");
    if (aqu_id != 0xFFu) g_aqu_stage_id = aqu_id;
    g_swap.tpr = LoadBe16(guest_base, kStageFilesTable + static_cast<uint32_t>(g_aqu_stage_id) * 4u);
    g_swap.dat = LoadBe16(guest_base, kStageFilesTable + static_cast<uint32_t>(g_aqu_stage_id) * 4u + 2u);
    g_swap.valid = (g_swap.tpr < kNumGameFiles && g_swap.dat < kNumGameFiles);

    const uint8_t saf_id = FindStageIdByCode(guest_base, "SAF");
    if (saf_id != 0xFFu) g_saf_stage_id = saf_id;
    REXLOG_INFO("[doa4][DOA2U_STAGES] Resolved AQU={:#04x} (tpr={}, dat={}), SAF={:#04x}",
                unsigned(g_aqu_stage_id), g_swap.tpr, g_swap.dat, unsigned(g_saf_stage_id));

    if (g_swap.valid) {
      const uint8_t stg_archive_id = guest_base[kFileRowsTable + g_swap.tpr * 4u];

      // Find all distinct unused dmy.bin entries in stg.afs (entries >= 49) that have file_ids
      std::vector<std::pair<uint16_t, uint16_t>> free_pairs;  // (file_id, afs_entry_idx)
      std::set<uint16_t> seen_entries;
      for (uint16_t fid = 0; fid < kNumGameFiles; ++fid) {
        const uint8_t arch = guest_base[kFileRowsTable + fid * 4u];
        if (arch != stg_archive_id) continue;
        const uint16_t afs_idx = LoadBe16(guest_base, kFileRowsTable + fid * 4u + 2u);
        if (afs_idx < 49u || afs_idx >= toc->count) continue;
        if (seen_entries.insert(afs_idx).second) {
          free_pairs.push_back({fid, afs_idx});
        }
      }

      size_t pair_cursor = 0;
      uint8_t next_custom_vid = 0x45u;
      std::set<uint8_t> used_vids;
      std::set<std::string> seen_digest_names;
      for (const OpenStage& stage : stages) {
        const std::string& sname = stage.files.name;
        if (pair_cursor + 1 >= free_pairs.size()) {
          REXLOG_WARN("[doa4][DOA2U_STAGES] Out of stg.afs placeholder slots for {}", sname);
          break;
        }
        uint8_t vid = 0u;
        std::string canonical = sname;
        if (const auto base_id = BaseIdForSlotName(sname); base_id && !used_vids.count(*base_id)) {
          vid = *base_id;
          if (const auto spec = LookupVirtualStage(vid)) canonical = std::string(spec->canonical_name);
        } else if (next_custom_vid < kVirtualStageDoa2uRandom) {
          while (next_custom_vid < kVirtualStageDoa2uRandom && used_vids.count(next_custom_vid)) ++next_custom_vid;
          if (next_custom_vid >= kVirtualStageDoa2uRandom) {
            REXLOG_WARN("[doa4][DOA2U_STAGES] Out of offline virtual stage IDs for {}", sname);
            break;
          }
          vid = next_custom_vid++;
        } else {
          REXLOG_WARN("[doa4][DOA2U_STAGES] Out of offline virtual stage IDs for {}", sname);
          break;
        }
        used_vids.insert(vid);

        const auto [tpr_fid, tpr_afs] = free_pairs[pair_cursor++];
        const auto [dat_fid, dat_afs] = free_pairs[pair_cursor++];

        replacements.push_back({tpr_afs, stage.tp});
        replacements.push_back({dat_afs, stage.dat});
        labels[tpr_afs] = sname + " (.tp)";
        labels[dat_afs] = sname + " (_dat.bin)";

        LoadStageSounds(stage.files);

        if (stage.files.stages_version > 0) {
          if (const auto fp = ParseFingerprintHex(stage.files.fingerprint)) {
            if (seen_digest_names.insert(sname).second) {
              g_local_digests.push_back(StageDigest{sname, static_cast<uint32_t>(stage.files.stages_version), *fp});
            }
          }
        } else if (stage.files.fingerprint.empty() && IsCanonicalStageName(sname)) {
          std::vector<uint8_t> dat_bytes, motion_bytes;
          if (ReadSourceBytes(*stage.dat, &dat_bytes) && ReadMotionBytes(stage.files.motion, &motion_bytes)) {
            if (seen_digest_names.insert(sname).second) {
              g_local_digests.push_back(
                  StageDigest{sname, 1u, ComputeStageContentFingerprint(dat_bytes, motion_bytes)});
            }
          } else {
            REXLOG_WARN("[doa4][DOA2U_STAGES] Could not compute online fingerprint for dev stage '{}'", sname);
          }
        }

        g_slots.push_back({sname, tpr_fid, dat_fid, vid, canonical});
        REXLOG_INFO("[doa4][DOA2U_STAGES] Registered dedicated slot '{}' -> virtual {:#04x}, stg.afs[{}, {}] (fid {}, {}, {} + {} bytes)",
                    sname, unsigned(vid), tpr_afs, dat_afs, tpr_fid, dat_fid, stage.tp->size(), stage.dat->size());
      }
      std::sort(g_local_digests.begin(), g_local_digests.end(),
                [](const StageDigest& a, const StageDigest& b) { return a.name < b.name; });
    }
  }

  if (replacements.empty()) {
    return listed;
  }

  auto overlay = doa4::afs::Overlay::Build(orig, std::move(replacements), &err);
  if (overlay) err = doa4::afs::InstallOverlays(vfs, {{"stg.afs", overlay}}, {{"stg.afs", labels}});
  if (!overlay || !err.empty()) {
    g_slots.clear();
    REXLOG_WARN("[doa4][DOA2U_STAGES] No stage is listed: their files cannot be put into stg.afs: {}", err);
    return listed;
  }

  REXLOG_INFO("[doa4][DOA2U_STAGES] Installed stg.afs overlay ({} entries, {} dedicated Stage Select slot(s), saf_env={:#04x})",
              labels.size(), g_slots.size(), unsigned(g_saf_stage_id));
  if (!NoStages()) HoldSounds();
  for (const auto& slot : g_slots) listed.names.push_back(slot.name);
  return listed;
}

namespace {
uint32_t BuildDoa2uRowBuffer(PPCContext& ctx, uint8_t* base) {
  const std::vector<uint8_t> row1_ids = g_two_row_state.BuildRow1Ids();
  if (row1_ids.empty() || row1_ids.size() > kMaxStages) return 0u;

  const uint32_t orig_ptr = g_swap.list_held ? g_swap.own_list.ptr : LoadBe32(base, kStageListPtrAddr);
  const uint32_t orig_cnt = g_swap.list_held ? g_swap.own_list.count : LoadBe32(base, kStageListCntAddr);
  if (orig_ptr == 0u || orig_cnt == 0u || orig_cnt > kMaxStages) return 0u;

  if (g_swap.our_list == 0u) {
    const PPCContext saved = ctx;
    ctx.r3.u64 = kMaxStages * 16u;
    ctx.r4.u64 = 0u;
    __imp__sub_827930E0(ctx, base);
    g_swap.our_list = ctx.r3.u32;
    ctx = saved;
    if (g_swap.our_list == 0u) {
      REXLOG_WARN("[doa4][DOA2U_STAGES] Guest alloc for DOA2U stage row failed");
      return 0u;
    }
  }

  // Copy card thumbnails from the untouched retail list (never mutate or append to the retail list).
  uint8_t rand_row[16] = {};
  uint8_t aqu_thumb[8] = {};
  uint8_t saf_thumb[8] = {};
  uint8_t pol_thumb[8] = {};
  bool has_rand = false, has_aqu = false, has_saf = false, has_pol = false;
  for (uint32_t i = 0; i < orig_cnt; ++i) {
    const uint32_t row_addr = orig_ptr + i * 16u;
    const uint8_t sid = base[row_addr];
    if (sid == 0xFFu) {
      std::memcpy(rand_row, base + row_addr, 16u);
      has_rand = true;
    } else if (sid == g_aqu_stage_id) {
      std::memcpy(aqu_thumb, base + row_addr + 4u, 8u);
      has_aqu = true;
    } else if (sid == g_saf_stage_id) {
      std::memcpy(saf_thumb, base + row_addr + 4u, 8u);
      has_saf = true;
    } else if (sid == 0x29u) {  // POL
      std::memcpy(pol_thumb, base + row_addr + 4u, 8u);
      has_pol = true;
    }
  }

  for (size_t i = 0; i < row1_ids.size(); ++i) {
    const uint32_t dst = g_swap.our_list + static_cast<uint32_t>(i) * 16u;
    const uint8_t vid = row1_ids[i];
    if (IsDoa2uRandomStageId(vid)) {
      if (has_rand) {
        DOA4_RB_ANNOUNCE(base + dst, 16u);
        std::memcpy(base + dst, rand_row, 16u);
      } else {
        DOA4_RB_ANNOUNCE(base + dst, 16u);
        std::memset(base + dst, 0, 16u);
      }
      DOA4_RB_ANNOUNCE(base + dst + 0u, 1u);
      base[dst + 0u] = kVirtualStageDoa2uRandom;
      DOA4_RB_ANNOUNCE(base + dst + 1u, 1u);
      base[dst + 1u] = 1u;  // selectable in Tag / Team too
      if (const uint32_t real_title = LookupStageTitleSprite(vid); real_title != 0u) {
        StoreBe32(base, dst + 8u, real_title);
      }
      StoreBe32(base, dst + 0x0Cu, 3u);
      continue;
    }

    DOA4_RB_ANNOUNCE(base + dst, 16u);
    std::memset(base + dst, 0, 16u);
    DOA4_RB_ANNOUNCE(base + dst + 0u, 1u);
    base[dst + 0u] = vid;
    DOA4_RB_ANNOUNCE(base + dst + 1u, 1u);
    base[dst + 1u] = 1u;  // selectable in Tag / Team too
    const CustomStageSlot* slot = FindSlotForVirtualId(vid);
    const std::string lname = slot ? ToLowerAscii(slot->name) : std::string{};
    if (has_saf && (lname.find("zack") != std::string::npos || lname.find("_bc") != std::string::npos)) {
      DOA4_RB_ANNOUNCE(base + dst + 4u, 8u);
      std::memcpy(base + dst + 4u, saf_thumb, 8u);
    } else if (has_pol && lname.find("gl2") != std::string::npos) {
      DOA4_RB_ANNOUNCE(base + dst + 4u, 8u);
      std::memcpy(base + dst + 4u, pol_thumb, 8u);
    } else if (has_aqu) {
      DOA4_RB_ANNOUNCE(base + dst + 4u, 8u);
      std::memcpy(base + dst + 4u, aqu_thumb, 8u);
    }
    if (const uint32_t real_thumb = LookupStageThumbSprite(vid); real_thumb != 0u) {
      StoreBe32(base, dst + 4u, real_thumb);
    }
    if (const uint32_t real_title = LookupStageTitleSprite(vid); real_title != 0u) {
      StoreBe32(base, dst + 8u, real_title);
    }
    StoreBe32(base, dst + 0x0Cu, 3u);  // selectable!
  }
  return static_cast<uint32_t>(row1_ids.size());
}

void ResetCarouselCursor(PPCContext& ctx, uint8_t* base, int32_t initial_idx, uint32_t entry_count, uint8_t shown) {
  const int32_t drawn_slot = (entry_count > 5u) ? static_cast<int32_t>(shown / 2u) : initial_idx;
  {
    const PPCContext saved = ctx;
    ctx.r3.u64 = kStageCursorObjAddr;
    ctx.r4.u64 = 1u;
    ctx.r5.s64 = initial_idx;
    ctx.r6.s64 = drawn_slot;
    ctx.f1.f64 = 200.0;
    sub_8252C8C0(ctx, base);
    ctx = saved;
  }
  uint32_t cue_mask = LoadBe32(base, kStageCueMaskAddr);
  if (LoadBe32(base, kOnlineWordAddr) != 0u) cue_mask &= ~8u;
  cue_mask &= ~0x22u;
  StoreBe32(base, kStageCueMaskAddr, cue_mask);
  StoreBe32(base, kStageCursorAddr, entry_count > 0u ? static_cast<uint32_t>(initial_idx) : 0u);
}

void PublishStageSelectChoice(PPCContext& ctx, uint8_t* base) {
  const PPCContext saved = ctx;
  ctx.r3.u64 = kSelectedStageAddr;
  sub_82538E88(ctx, base);
  ctx = saved;
}

bool SwitchToRow1(PPCContext& ctx, uint8_t* base, uint8_t initial_stage_id) {
  const uint32_t cnt = BuildDoa2uRowBuffer(ctx, base);
  if (cnt == 0u) return false;
  if (!g_swap.list_held || !g_swap.ListIsOurs(base)) {
    g_swap.KeepList(base);
  }
  const uint8_t want_id = BaseDoa2uStageId(initial_stage_id);
  int32_t initial_idx = 0;
  for (uint32_t i = 0; i < cnt; ++i) {
    if (base[g_swap.our_list + i * 16u] == want_id) {
      initial_idx = static_cast<int32_t>(i);
      break;
    }
  }
  const uint8_t shown = static_cast<uint8_t>(std::min<uint32_t>(cnt, 5u));
  g_swap.left_on = StageSwap::kNoRow;
  g_swap.ShowList(base, cnt, static_cast<uint16_t>(cnt), shown);
  ResetCarouselCursor(ctx, base, initial_idx, cnt, shown);
  g_last_preview_virtual_id = 0u;
  g_in_stage_select = true;
  return true;
}

void SwitchToRow0(PPCContext& ctx, uint8_t* base, uint8_t initial_stage_id) {
  if (g_swap.list_held) {
    g_swap.PutListBack(base);
  }
  const uint32_t ptr = LoadBe32(base, kStageListPtrAddr);
  const uint32_t cnt = LoadBe32(base, kStageListCntAddr);
  uint32_t enabled_cnt = 0u;
  int32_t target_idx = 0;
  bool found = false;
  if (ptr != 0u && cnt > 0u && cnt <= kMaxStages) {
    for (uint32_t i = 0; i < cnt; ++i) {
      if (LoadBe32(base, ptr + i * 16u + 0x0Cu) == 0u) continue;
      if (!found && base[ptr + i * 16u] == initial_stage_id) {
        target_idx = static_cast<int32_t>(enabled_cnt);
        found = true;
      }
      ++enabled_cnt;
    }
  }
  const uint8_t shown = static_cast<uint8_t>(std::min<uint32_t>(enabled_cnt, 5u));
  ResetCarouselCursor(ctx, base, found ? target_idx : 0, enabled_cnt, shown);
  StoreBe32(base, kSelectedStageAddr, initial_stage_id);
  g_last_preview_virtual_id = 0u;
}

std::vector<uint32_t> ReadGuestRoomOtherMemberNumbers(const uint8_t* base) {
  const uint32_t roster_count = LoadBe32(base, kRoomRosterCountAddr);
  if (roster_count == 0u || roster_count > 16u) return {0u};  // unpopulated roster fails closed
  const uint64_t own_xuid = doa4::rpo::live::Xuid();
  std::vector<uint32_t> others;
  others.reserve(roster_count);
  for (uint32_t i = 0; i < roster_count; ++i) {
    const uint64_t xuid = LoadBe64(base, kRoomRosterXuidsAddr + i * 0xCu);
    if (xuid == 0ull) return {0u};  // unpopulated roster slot fails closed
    if (xuid == own_xuid) continue;
    const auto num = doa4::rpo::NumberOfXuid(xuid);
    const uint32_t mapped = num.value_or(0u);
    if (std::find(others.begin(), others.end(), mapped) == others.end()) {
      others.push_back(mapped);
    }
  }
  return others;
}

// Has the game's own request load Tatami's number into a slot again that is idle with other files under that number: the
// preview (0x8252C130) waits for ever for a slot that seems to be loaded already.
void ReloadStaleSlot(PPCContext& ctx, uint8_t* base) {
  if (g_swap.FindSlot(base, g_aqu_stage_id, false) >= 0) return;
  uint8_t active = base[kPreviewSlotAddr];
  if (active == 0xFFu) active = base[kCurSlotAddr];
  const uint32_t target = (active < 2u) ? (1u - static_cast<uint32_t>(active)) : 0u;
  const uint32_t st = kStageSlotsAddr + 12u * target;
  if (base[st] == 0xFFu && base[st + 3u] == g_aqu_stage_id && !g_swap.SlotFilesMatch(base, target, g_aqu_stage_id)) {
    DOA4_RB_ANNOUNCE(base + st + 2u, 1u);
    base[st + 2u] = 0xFFu;
    const PPCContext saved = ctx;
    ctx.r3.u64 = target;
    ctx.r4.u64 = g_aqu_stage_id;
    ctx.r5.u64 = 0u;
    __imp__sub_82401640(ctx, base);
    ctx = saved;
  }
}
}  // namespace

// The game has just made the list, so a new choice begins: snapshot DOA2U availability once and reconcile stale IDs.
void OnStageListInit(PPCContext& ctx, uint8_t* base) {
  if (NoStages() || !g_swap.valid) return;
  if (!GateOpen(base)) {
    g_two_row_state.SnapshotForSelect({});
    const uint8_t cur = static_cast<uint8_t>(
        (ctx.r3.u32 < 0x100u && IsDoa2uVirtualStageId(static_cast<uint8_t>(ctx.r3.u32)))
            ? ctx.r3.u32
            : (LoadBe32(base, kSelectedStageAddr) & 0xFFu));
    const auto decision = g_two_row_state.OnSelectEnter(cur);
    if (decision.restore_tatami) {
      ResetFrozenPeaksSelectState();
      SwitchToRow0(ctx, base, decision.normalized_stage_id);
      RestoreTatami(base);
    }
    return;
  }
  RestoreTatami(base);
  g_swap.left_on = StageSwap::kNoRow;

  std::vector<select::StageRowEntry> available;
  if (InOnlineRoom()) {
    const std::vector<uint32_t> others = ReadGuestRoomOtherMemberNumbers(base);
    const std::vector<std::string> shared = doa4::rpo::live::RoomSharedDoa2uStagesForMembers(others);
    for (const std::string& name : shared) {
      for (const auto& slot : g_slots) {
        if (slot.canonical_name == name && IsDoa2uMatchStageId(slot.virtual_id)) {
          available.push_back({BaseDoa2uStageId(slot.virtual_id), slot.canonical_name});
          break;
        }
      }
    }
  } else {
    for (const auto& slot : g_slots) {
      if (IsDoa2uMatchStageId(slot.virtual_id)) {
        available.push_back({BaseDoa2uStageId(slot.virtual_id), slot.canonical_name});
      }
    }
  }
  g_two_row_state.SnapshotForSelect(std::move(available));

  const uint8_t incoming = static_cast<uint8_t>(
      (ctx.r3.u32 < 0x100u && IsDoa2uVirtualStageId(static_cast<uint8_t>(ctx.r3.u32)))
          ? ctx.r3.u32
          : (LoadBe32(base, kSelectedStageAddr) & 0xFFu));
  const auto decision = g_two_row_state.OnSelectEnter(incoming);
  if (decision.restore_tatami) {
    ResetFrozenPeaksSelectState();
    RestoreTatami(base);
    SwitchToRow0(ctx, base, decision.normalized_stage_id);
    return;
  }
  if (decision.row == select::Row::kDoa2u) {
    ResetFrozenPeaksSelectState();
    StoreBe32(base, kSelectedStageAddr, decision.normalized_stage_id);
    SwitchToRow1(ctx, base, decision.normalized_stage_id);
    return;
  }
  g_in_stage_select = true;
}

// Re-entering Stage Select (Change Stage or after B-backout) without rebuilding the retail list.
void OnStagePageOpen(PPCContext& ctx, uint8_t* base) {
  if (NoStages() || !g_swap.valid) return;
  if (!GateOpen(base)) {
    g_two_row_state.SnapshotForSelect({});
    const uint8_t cur = static_cast<uint8_t>(LoadBe32(base, kSelectedStageAddr) & 0xFFu);
    const auto decision = g_two_row_state.OnSelectEnter(cur);
    if (decision.restore_tatami) {
      ResetFrozenPeaksSelectState();
      SwitchToRow0(ctx, base, decision.normalized_stage_id);
      RestoreTatami(base);
    }
    return;
  }
  const uint8_t cur = static_cast<uint8_t>(LoadBe32(base, kSelectedStageAddr) & 0xFFu);
  const auto decision = g_two_row_state.OnSelectEnter(cur);
  if (decision.restore_tatami) {
    ResetFrozenPeaksSelectState();
    RestoreTatami(base);
    SwitchToRow0(ctx, base, decision.normalized_stage_id);
    return;
  }
  if (decision.row == select::Row::kDoa2u) {
    ResetFrozenPeaksSelectState();
    StoreBe32(base, kSelectedStageAddr, decision.normalized_stage_id);
    if (!g_swap.ListIsOurs(base)) {
      SwitchToRow1(ctx, base, decision.normalized_stage_id);
    }
    return;
  }
  if (g_swap.ListIsOurs(base)) {
    SwitchToRow0(ctx, base, decision.normalized_stage_id);
  }
}

bool HandleStageSelectUpDown(PPCContext& ctx, uint8_t* base, int dir) {
  if (base == nullptr || NoStages() || !g_swap.valid || !StagesAllowedNow(base) || dir == 0) return false;
  const uint8_t cur = static_cast<uint8_t>(LoadBe32(base, kSelectedStageAddr) & 0xFFu);
  const auto action = g_two_row_state.HandleUpDown(cur, dir);
  switch (action.kind) {
    case select::UpDownActionKind::kSwitchToDoa2uRow:
      ResetFrozenPeaksSelectState();
      if (!SwitchToRow1(ctx, base, action.next_stage_id)) return false;
      StoreBe32(base, kSelectedStageAddr, action.next_stage_id);
      PublishStageSelectChoice(ctx, base);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Stage Select switched to DOA2U row ({:#04x})", unsigned(action.next_stage_id));
      return true;
    case select::UpDownActionKind::kSwitchToRetailRow:
      ResetFrozenPeaksSelectState();
      SwitchToRow0(ctx, base, action.next_stage_id);
      PublishStageSelectChoice(ctx, base);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Stage Select switched back to retail row ({:#04x})", unsigned(action.next_stage_id));
      return true;
    case select::UpDownActionKind::kCycleVariant:
      SyncFrozenPeaksStateForVirtualId(action.next_stage_id);
      StoreBe32(base, kSelectedStageAddr, action.next_stage_id);
      PublishStageSelectChoice(ctx, base);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Cycled DOA2U stage variant {:#04x} -> {:#04x}",
                  unsigned(cur), unsigned(action.next_stage_id));
      return true;
    case select::UpDownActionKind::kNone:
    default:
      return false;
  }
}

std::optional<uint8_t> ResolveStageSelectConfirm(PPCContext& ctx, uint8_t* base, uint8_t raw_stage) {
  if (base == nullptr || NoStages() || !g_swap.valid || !StagesAllowedNow(base)) return std::nullopt;
  if (!IsDoa2uVirtualStageId(raw_stage)) return std::nullopt;
  if (IsDoa2uRandomStageId(raw_stage)) {
    const auto& entries = g_two_row_state.entries();
    if (entries.empty()) return std::nullopt;
    uint32_t pick = 0u;
    {
      const PPCContext saved = ctx;
      ctx.r3.u64 = kRngShuffleBagAddr;
      sub_825211D0(ctx, base);
      pick = ctx.r3.u32;
      ctx = saved;
    }
    uint32_t variant_rng = 0u;
    if (BaseDoa2uStageId(entries[static_cast<size_t>(pick) % entries.size()].virtual_id) == kVirtualFrozenPeaksUpper) {
      const PPCContext saved = ctx;
      sub_824061A0(ctx, base);
      variant_rng = ctx.r3.u32;
      ctx = saved;
    }
    const auto resolved = g_two_row_state.ResolveConfirm(raw_stage, pick, variant_rng);
    if (resolved) {
      REXLOG_INFO("[doa4][DOA2U_STAGES] DOA2U RANDOM resolved -> {:#04x}", unsigned(*resolved));
    }
    return resolved;
  }
  return g_two_row_state.ResolveConfirm(raw_stage, 0u, 0u);
}

void SetStageThumbSprites(const std::vector<std::pair<uint8_t, uint32_t>>& sprites) {
  g_stage_thumb_sprites = sprites;
}

void SetStageTitleSprites(const std::vector<std::pair<uint8_t, uint32_t>>& sprites) {
  g_stage_title_sprites = sprites;
}

const char16_t* StageSelectTitleText(const uint8_t* base, uint8_t raw_stage) {
  if (base == nullptr || NoStages() || !g_swap.valid || !StagesAllowedNow(base)) return nullptr;
  // When our DOA2U row is active and a native retail-font Sheet 8 title banner sprite is installed for this
  // stage, sub_82538438 draws it directly through 0x82C78258 (no DrawText16 fallback needed).
  if (g_swap.ListIsOurs(base) && LookupStageTitleSprite(raw_stage) != 0u) return nullptr;
  if (IsDoa2uRandomStageId(raw_stage)) return u"DOA2U  RANDOM";
  if (const auto spec = LookupVirtualStage(raw_stage)) return spec->title_text;
  if (IsDoa2uMatchStageId(raw_stage)) return u"DOA2U  STAGE";
  return nullptr;
}

const char16_t* StageSelectPillLabel(const uint8_t* base, uint8_t raw_stage, bool has_banner) {
  if (base == nullptr || NoStages() || !g_swap.valid || !StagesAllowedNow(base)) return nullptr;
  if (raw_stage == 0xFFu) return nullptr;
  if (IsDoa2uRandomStageId(raw_stage)) return has_banner ? nullptr : u"DOA2U RANDOM";
  if (const auto spec = LookupVirtualStage(raw_stage)) {
    return has_banner ? spec->picker_label : spec->spectator_label;
  }
  if (IsDoa2uMatchStageId(raw_stage)) return has_banner ? nullptr : u"DOA2U STAGE";
  return nullptr;
}

bool StageSelectShowArrows(const uint8_t* base, uint8_t raw_stage) {
  if (base == nullptr || NoStages() || !g_swap.valid || !StagesAllowedNow(base)) return false;
  if (raw_stage == 0xFFu) return g_two_row_state.HasDoa2uStages();
  if (IsDoa2uRandomStageId(raw_stage)) return true;
  if (const auto spec = LookupVirtualStage(raw_stage)) return spec->has_variants;
  return false;
}

uint8_t StageSelectBannerProxy(uint8_t raw_stage) {
  if (IsDoa2uRandomStageId(raw_stage)) return 0xFFu;
  if (IsDoa2uMatchStageId(raw_stage)) return 0x17u;
  return raw_stage;
}

uint8_t OnOnlineRoomSelectionBegin(uint8_t* base) {
  if (base == nullptr || NoStages() || !GateOpen(base)) return 0xFFu;
  const uint8_t raw = base[kRoomMatchStageAddr];
  const uint8_t id = raw & 0x7Fu;
  if (!IsDoa2uMatchStageId(id)) return 0xFFu;
  DOA4_RB_ANNOUNCE(base + kRoomMatchStageAddr, 1u);
  base[kRoomMatchStageAddr] = static_cast<uint8_t>((raw & 0x80u) | g_aqu_stage_id);
  return raw;
}

void OnOnlineRoomSelectionEnd(uint8_t* base, uint8_t saved_raw_stage) {
  if (base == nullptr || NoStages() || !IsDoa2uMatchStageId(saved_raw_stage & 0x7Fu)) return;
  const uint8_t id = saved_raw_stage & 0x7Fu;
  DOA4_RB_ANNOUNCE(base + kRoomMatchStageAddr, 1u);
  base[kRoomMatchStageAddr] = saved_raw_stage;
  DOA4_RB_ANNOUNCE(base + kMatchChosenStageAddr, 1u);
  base[kMatchChosenStageAddr] = id;
  DOA4_RB_ANNOUNCE(base + kNextStageAddr, 1u);
  base[kNextStageAddr] = id;
  DOA4_RB_ANNOUNCE(base + kNextStageSecondAddr, 1u);
  base[kNextStageSecondAddr] = 0xFFu;
}

// Before the stages of a fight are asked for. Virtual IDs resolve into Tatami; retail stages put Tatami back.
void OnFightStageLoad(uint8_t* base) {
  if (NoStages() || !g_swap.valid || !GateOpen(base)) return;
  g_in_stage_select = false;
  g_spectator_sync.Reset();
  g_replay_line_due = true;
  const uint8_t req = base[kNextStageAddr];
  const uint8_t second = base[kNextStageAddr + 1u];
  if (IsDoa2uMatchStageId(req)) {
    if (ActivateVirtualStageFiles(base, req, false)) {
      g_active_virtual_stage_id = req;
      DOA4_RB_ANNOUNCE(base + kNextStageAddr, 1u);
      base[kNextStageAddr] = g_aqu_stage_id;
      return;
    }
    RestoreTatami(base);
    DOA4_RB_ANNOUNCE(base + kNextStageAddr, 1u);
    base[kNextStageAddr] = g_aqu_stage_id;
    return;
  }
  if (InOnlineRoom()) {
    const uint8_t room_stage = base[kRoomMatchStageAddr] & 0x7Fu;
    if (req == 0xFFu) {
      if (IsDoa2uMatchStageId(room_stage) && ActivateVirtualStageFiles(base, room_stage, false)) {
        g_active_virtual_stage_id = room_stage;
      } else {
        RestoreTatami(base);
      }
      return;
    }
    if (req == g_aqu_stage_id) {
      if (!IsDoa2uMatchStageId(room_stage)) {
        RestoreTatami(base);
      }
      return;
    }
    if (second != g_aqu_stage_id) {
      RestoreTatami(base);
    }
    return;
  }
  if (req != 0xFFu && req != g_aqu_stage_id && second != g_aqu_stage_id) {
    RestoreTatami(base);
  } else if (req == g_aqu_stage_id && g_active_virtual_stage_id == 0u) {
    RestoreTatami(base);
  }
}

bool OnStagePreview(PPCContext& ctx, uint8_t* base) {
  if (NoStages() || !g_swap.valid) return false;
  if (ctx.r3.u32 >= 0x100u) return false;
  const uint8_t req = static_cast<uint8_t>(ctx.r3.u32);
  if (!GateOpen(base)) {
    if (IsDoa2uVirtualStageId(req)) {
      g_last_preview_virtual_id = 0u;
      ctx.r3.u64 = 0u;
      return true;
    }
    // A slot that still holds our stage would stop Tatami's preview here too.
    if (g_swap.AnySlotIsOurs(base) && req == g_aqu_stage_id) ReloadStaleSlot(ctx, base);
    return false;
  }
  g_in_stage_select = true;
  StopAmbientLoopSfx();
  LeaveStageSfx();
  if (IsDoa2uRandomStageId(req)) {
    DOA4_RB_ANNOUNCE(base + kPreviewSlotWantedAddr, 1u);
    base[kPreviewSlotWantedAddr] = 0u;
    DOA4_RB_ANNOUNCE(base + kPreviewSlotWantedAddr + 1u, 1u);
    base[kPreviewSlotWantedAddr + 1u] = 0u;
    DOA4_RB_ANNOUNCE(base + kStageSceneActiveAddr, 1u);
    base[kStageSceneActiveAddr] = 0u;
    g_last_preview_virtual_id = 0u;
    ClearDynamicParticles();
    ctx.r3.u64 = 0u;
    return true;
  }
  if (IsDoa2uMatchStageId(req)) {
    if (!ActivateVirtualStageFiles(base, req, true)) {
      ctx.r3.u64 = 0u;
      return true;
    }
    UpdateAquEnvironment(base);
    ReloadStaleSlot(ctx, base);
    ctx.r3.u64 = g_aqu_stage_id;
    return false;
  }
  if (req == g_aqu_stage_id) {
    RestoreTatami(base);
    ReloadStaleSlot(ctx, base);
  }
  g_last_preview_virtual_id = 0u;
  return false;
}

bool ComputeCustomPreviewCamera(const uint8_t* base, uint32_t tick, float eye[3], float target[3], float& fov_rad) {
  if (NoStages() || !g_swap.valid || !StagesAllowedNow(base)) return false;
  // Drive the custom preview camera strictly from the stage ACTUALLY loaded in the displayed slot,
  // not the cursor's pending virtual ID, so moving New Zack Island -> The Aquarium never snaps the
  // camera to Aquarium's low pose while New Zack Island's beach is still on screen during async load.
  constexpr uint32_t kDatTable = 0x831A64E4u;
  const uint8_t slot = base[kCurSlotAddr];
  if (slot >= 2u || base[kStageIdTableAddr + slot] != g_aqu_stage_id) return false;
  const uint32_t dat_ptr = LoadBe32(base, kDatTable + slot * 4u);
  if (dat_ptr == 0u || !IsGuestRwMapped(dat_ptr, 0x40u) || LoadBe32(base, dat_ptr + 0x04u) != 0x44325543u) {
    return false;
  }
  const uint32_t loaded_kind = LoadBe32(base, dat_ptr + 0x38u);
  if (loaded_kind == 1u && g_active_tier == 1u) {
    // Orbit gently inside GL2's ice cavern so Stage Select previews the frozen floor & glowing ice crystal!
    const float ang = static_cast<float>(tick) * 0.0045f + 0.85f;
    eye[0] = 1.0f + std::cos(ang) * 5.2f;
    eye[1] = 2.05f;
    eye[2] = 0.5f + std::sin(ang) * 5.2f;
    target[0] = 1.6f;
    target[1] = 1.25f;
    target[2] = 0.3f;
    fov_rad = 0.68f;
    return true;
  }
  if (loaded_kind == 2u) {
    // Frame The Island's actual sandy fighting beach (centered around (0, 0.65, 0)) instead of falling back to
    // Tatami's stock preview camera over the shallow water: smooth beach sweep showcasing the combat sandbar,
    // leaning Hero Palm #6 on the left, billowing catamaran sails on the far shore, turquoise lagoon, and peak.
    const float ang = 0.69f + std::sin(static_cast<float>(tick) * 0.0038f) * 0.34f;
    eye[0] = -0.8f + std::sin(ang) * 9.8f;
    eye[1] = 2.45f;
    eye[2] = -1.2f + std::cos(ang) * 9.8f;
    target[0] = -1.6f;
    target[1] = 1.95f;
    target[2] = -1.6f;
    fov_rad = 0.74f;
    return true;
  }
  if (loaded_kind == 3u) {
    // Showcase the grand underwater glass dome, red tunnel staircase, dolphin pillars & swimming marine life!
    const float ang = std::sin(static_cast<float>(tick) * 0.0042f) * 0.52f;
    eye[0] = std::sin(ang) * 5.8f;
    eye[1] = 2.35f;
    eye[2] = 5.2f * std::cos(ang) + 0.5f;
    target[0] = 0.0f;
    target[1] = 2.10f;
    target[2] = -5.8f;
    fov_rad = 0.72f;
    return true;
  }
  return false;
}

void ApplyCustomFightCamera(uint8_t* base, uint32_t view_ptr) {
  if (base == nullptr || NoStages() || !StagesAllowedNow(base)) return;
  if (!IsCustomStageActiveInAqu(base) || g_active_stage_kind != 1u) {
    g_gl1_slope_cam_blend = 0.0f;
    g_gl1_slope_cam_inited = false;
    g_gl2_landing_cam_frames = 0u;
    return;
  }
  if (IsStagePreviewNow(base)) {
    g_gl1_slope_cam_blend = 0.0f;
    g_gl1_slope_cam_inited = false;
    g_gl2_landing_cam_frames = 0u;
    return;
  }
  const uint8_t view_idx = FightCameraViewIndex(base);
  const uint32_t active_cam = kCameraBaseAddr + static_cast<uint32_t>(view_idx) * kCameraStride;
  if (view_ptr != active_cam) return;

  const uint8_t eff_phase = EffectiveFightPhaseNow(base);
  const bool on_gl1_slope = (g_active_tier == 0u && g_gl1_on_cliff_slope);
  const bool on_gl2_land  = (g_active_tier == 1u && g_gl2_landing_cam_frames > 0u && eff_phase != 4u);
  if (!on_gl1_slope && !on_gl2_land) {
    g_gl1_slope_cam_blend = 0.0f;
    g_gl1_slope_cam_inited = false;
    // On Upper White Storm (GL1) flat-arena fighting, keep low cameras above the snow plateau and the
    // surrounding permanent snow cutaway floors (obj[166..168], max y ~0.85m within r<=13m) so a camera
    // orbiting behind a faded cliff wall can never dip underneath the map.
    if (g_active_tier == 0u) {
      const float ex = LoadBeFloat(base, view_ptr + kCameraEyeOffset + 0u);
      const float ey = LoadBeFloat(base, view_ptr + kCameraEyeOffset + 4u);
      const float ez = LoadBeFloat(base, view_ptr + kCameraEyeOffset + 8u);
      if (std::isfinite(ex) && std::isfinite(ey) && std::isfinite(ez) && ez < 6.5f) {
        const bool behind_perimeter_wall = (ex > 4.2f || ex < -5.8f || ez < -4.2f);
        const float min_cam_y = behind_perimeter_wall ? 0.92f : 0.25f;
        if (ey < min_cam_y) {
          StoreBeFloat(base, view_ptr + kCameraEyeOffset + 4u, min_cam_y);
        }
      }
    }
    return;
  }

  constexpr uint32_t kCameraFovOffset = 0xD8u;
  const float game_eye[3] = {
    LoadBeFloat(base, view_ptr + kCameraEyeOffset + 0u),
    LoadBeFloat(base, view_ptr + kCameraEyeOffset + 4u),
    LoadBeFloat(base, view_ptr + kCameraEyeOffset + 8u),
  };
  const float game_tgt[3] = {
    LoadBeFloat(base, view_ptr + kCameraTargetOffset + 0u),
    LoadBeFloat(base, view_ptr + kCameraTargetOffset + 4u),
    LoadBeFloat(base, view_ptr + kCameraTargetOffset + 8u),
  };
  const float game_fov = LoadBeFloat(base, view_ptr + kCameraFovOffset);

  const uint32_t vside = g_cliff_victim_side & 1u;
  const uint32_t aside = vside ^ 1u;
  const uint32_t vfrec = kFighterRecBaseAddr + vside * kFighterRecStride;
  const uint32_t afrec = kFighterRecBaseAddr + aside * kFighterRecStride;
  const float vp[3] = { LoadBeFloat(base, vfrec + 0u), LoadBeFloat(base, vfrec + 4u), LoadBeFloat(base, vfrec + 8u) };
  const float ap[3] = { LoadBeFloat(base, afrec + 0u), LoadBeFloat(base, afrec + 4u), LoadBeFloat(base, afrec + 8u) };
  if (!std::isfinite(vp[0]) || !std::isfinite(vp[1]) || !std::isfinite(vp[2])) return;

  float want_eye[3], want_tgt[3];
  float want_fov = 0.72f;
  float alpha = 1.0f;

  if (on_gl1_slope) {
    // Match the 2 DOA2U White Storm slope-throw videos:
    //   - Pair ride-down (Tina video 1): low-side down-slope angle looking up/across at both fighters
    //     surfing down the snowy face in billowing snow plumes, then pulling wide as they soar off the drop!
    //   - Single-victim flip/tumble (Kasumi video 2): smooth medium-range side tracking parallel to the
    //     steep snowy mountainside keeping the tumbling fighter + snow shadow + slope rim cleanly framed!
    const float sgn = (g_gl1_slope_cam_side >= 0.0f) ? 1.0f : -1.0f;
    if (g_gl1_pair_slope_throw) {
      const float mx = 0.5f * (vp[0] + ap[0]);
      const float my = 0.5f * (vp[1] + ap[1]);
      const float mz = 0.5f * (vp[2] + ap[2]);
      const float drop_t = std::clamp((-my - 1.6f) / 2.6f, 0.0f, 1.0f);
      want_tgt[0] = mx;
      want_tgt[1] = my + 0.65f - 0.15f * drop_t;
      want_tgt[2] = mz + 0.25f;
      // Always positioned in open chasm air (+Z down-slope & side offset) -> impossible to clip into rock walls!
      want_eye[0] = mx + sgn * (3.75f + 1.15f * drop_t);
      want_eye[1] = my + 1.15f - 0.45f * drop_t;
      want_eye[2] = mz + (2.55f + 1.25f * drop_t);
      want_fov = 0.70f + 0.10f * drop_t;
    } else {
      const float drop_t = std::clamp((-vp[1] - 2.0f) / 2.2f, 0.0f, 1.0f);
      want_tgt[0] = vp[0];
      want_tgt[1] = vp[1] + 0.60f;
      want_tgt[2] = vp[2] + 0.35f;
      want_eye[0] = vp[0] + sgn * (3.95f + 0.85f * drop_t);
      want_eye[1] = vp[1] + 1.40f - 0.35f * drop_t;
      want_eye[2] = vp[2] + (1.85f + 1.15f * drop_t);
      want_fov = 0.70f + 0.08f * drop_t;
    }
    // Smooth blend-in over first 10 frames of slope throw so camera sweeps smoothly from combat view
    g_gl1_slope_cam_blend = std::min(1.0f, g_gl1_slope_cam_blend + 0.11f);
    const float u = g_gl1_slope_cam_blend;
    alpha = u * u * (3.0f - 2.0f * u);
  } else {
    // GL2 Blue Cave plunge & ice-floor impact framing (00:05-00:06 in both DOA2U videos!):
    // Track victim crashing onto the glowing turquoise ice floor, then cubic-ease smoothly back to DOA4's camera!
    const float sgn = (g_gl1_slope_cam_side >= 0.0f) ? 1.0f : -1.0f;
    const float vy_c = std::clamp(vp[1], 0.0f, 6.0f);
    const float ay_c = std::isfinite(ap[1]) ? std::clamp(ap[1], 0.0f, 6.0f) : vy_c;
    const float hi_y = std::max(vy_c, ay_c);
    const float avg_y = 0.5f * (vy_c + ay_c);
    const float fx = std::isfinite(ap[0]) ? (0.65f * vp[0] + 0.35f * ap[0]) : vp[0];
    const float fz = std::isfinite(ap[2]) ? (0.65f * vp[2] + 0.35f * ap[2]) : vp[2];
    const float drop_pull = std::clamp((hi_y - 1.0f) / 3.5f, 0.0f, 1.0f);
    want_tgt[0] = fx;
    want_tgt[1] = std::max(0.85f, avg_y * 0.85f + 0.65f);
    want_tgt[2] = fz;
    want_eye[0] = fx + sgn * (3.95f + 1.15f * drop_pull);
    want_eye[1] = std::max(1.65f, avg_y * 0.72f + 1.45f);
    want_eye[2] = fz + (2.55f + 1.10f * drop_pull);
    want_fov = 0.74f + 0.06f * drop_pull;
    const float u = std::clamp(static_cast<float>(g_gl2_landing_cam_frames) / 28.0f, 0.0f, 1.0f);
    alpha = u * u * (3.0f - 2.0f * u);
  }

  if (!g_gl1_slope_cam_inited) {
    g_gl1_slope_cam_inited = true;
    for (int c = 0; c < 3; ++c) {
      g_gl1_slope_cam_eye[c] = game_eye[c];
      g_gl1_slope_cam_tgt[c] = game_tgt[c];
    }
    g_gl1_slope_cam_fov = std::isfinite(game_fov) ? game_fov : 0.72f;
  }

  const float smooth = on_gl2_land ? 0.22f : 0.26f;
  for (int c = 0; c < 3; ++c) {
    g_gl1_slope_cam_eye[c] += (want_eye[c] - g_gl1_slope_cam_eye[c]) * smooth;
    g_gl1_slope_cam_tgt[c] += (want_tgt[c] - g_gl1_slope_cam_tgt[c]) * smooth;
  }
  g_gl1_slope_cam_fov += (want_fov - g_gl1_slope_cam_fov) * smooth;

  for (int c = 0; c < 3; ++c) {
    const float out_eye = game_eye[c] * (1.0f - alpha) + g_gl1_slope_cam_eye[c] * alpha;
    const float out_tgt = game_tgt[c] * (1.0f - alpha) + g_gl1_slope_cam_tgt[c] * alpha;
    StoreBeFloat(base, view_ptr + kCameraEyeOffset + static_cast<uint32_t>(c) * 4u, out_eye);
    StoreBeFloat(base, view_ptr + kCameraTargetOffset + static_cast<uint32_t>(c) * 4u, out_tgt);
  }
  if (std::isfinite(game_fov)) {
    const float out_fov = game_fov * (1.0f - alpha) + g_gl1_slope_cam_fov * alpha;
    StoreBeFloat(base, view_ptr + kCameraFovOffset, out_fov);
  }
}

void PackOnlineSpectatorTrailer(uint8_t* base, uint32_t record_addr) {
  if (base == nullptr || NoStages() || !StagesAllowedNow(base) || record_addr == 0u) return;
  if (!InOnlineRoom() || IsOnlineSpectator(base) || !IsCustomStageActiveInAqu(base)) return;
  if (!IsGuestRwMapped(record_addr + kSpectatorSyncOffset, kSpectatorSyncBytes)) return;
  const SpectatorSyncState state = CaptureSpectatorSyncState(base);
  DOA4_RB_ANNOUNCE(base + record_addr + kSpectatorSyncOffset, kSpectatorSyncBytes);
  PackSpectatorSyncTrailer(base + record_addr + kSpectatorSyncOffset, state);
}

void OnSparringReset(PPCContext& ctx, uint8_t* base) {
  if (NoStages() || !GateOpen(base)) return;
  if (IsCustomStageActiveInAqu(base)) {
    ResetRoundStageState(base);
    if (g_active_stage_kind == 1u && g_active_tier != g_selected_start_tier) {
      ActivateCustomTier(ctx, base, g_selected_start_tier);
    }
  }
}

bool IsCustomStageActive(const uint8_t* base) {
  return !NoStages() && StagesAllowedNow(base) && IsCustomStageActiveInAqu(base);
}

bool IsDoa2uMatchStage(const uint8_t* base) {
  if (base == nullptr || NoStages() || !StagesAllowedNow(base)) return false;
  if (InOnlineRoom() && IsDoa2uMatchStageId(base[kRoomMatchStageAddr] & 0x7Fu)) return true;
  return IsDoa2uMatchStageId(g_active_virtual_stage_id) || IsCustomStageActiveInAqu(base);
}

void SetHostSeVolume(float vol) {
  if (std::isfinite(vol)) {
    g_sfx_host_vol.store(std::clamp(vol, 0.0f, 1.0f), std::memory_order_relaxed);
  }
}

void StopSounds() {
  SfxMixerThread().Stop();
  doa4::host_sfx::HoldSfxAudio(false);
}

}  // namespace doa4::doa2u_stages

// The stage page ends with a pick (the word at +0x1C of its record 0x821B4E64; a step back goes to sub_82538178 instead). One
// of ours: its files stay for the fight. Another stage: Tatami is put back. An invitation leaves the page this way too, with
// nothing picked; sub_82403200 puts Tatami back when the online menus begin.
REX_HOOK_RAW(sub_825381A0) {
  doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera();
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_825381A0(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_825381A0(ctx, base);
    return;
  }
  const uint8_t selected = static_cast<uint8_t>(doa4::doa2u_stages::LoadBe32(base, doa4::doa2u_stages::kSelectedStageAddr) & 0xFFu);
  if (doa4::doa2u_stages::IsDoa2uMatchStageId(selected)) {
    doa4::doa2u_stages::ActivateVirtualStageFiles(base, selected, false);
  } else {
    doa4::doa2u_stages::RestoreTatami(base);
  }
  __imp__sub_825381A0(ctx, base);
}

// The stage page ends with a step back (+0x10 of the same record), half a second after B. The preview may still be shown, or
// load: the character page, which begins in this same step, stops the picture before anything is drawn, and empties both
// stage slots a frame later. OnStagePageOpen brings our cards and the cursor back.
REX_HOOK_RAW(sub_82538178) {
  doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera();
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82538178(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_82538178(ctx, base);
    return;
  }
  doa4::doa2u_stages::RestoreTatami(base);
  __imp__sub_82538178(ctx, base);
}

// The character page ends with a step back. After a fight on one of ours, "Character Select" opens that page with our files
// and list still in place, and B leads from there to the main menu without the stage page.
REX_HOOK_RAW(sub_82522F30) {
  doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera();
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82522F30(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_82522F30(ctx, base);
    return;
  }
  doa4::doa2u_stages::RestoreTatami(base);
  __imp__sub_82522F30(ctx, base);
}

// Hook STG_FindLoaded (0x824019F8) so a cached AQU slot is only reused if its files match.
REX_HOOK_RAW(sub_824019F8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824019F8(ctx, base);
    return;
  }
  // With the gate closed too, as long as a slot still holds one of our stages: the game would take it for Tatami.
  if (!doa4::doa2u_stages::GateOpen(base) && !doa4::doa2u_stages::g_swap.AnySlotIsOurs(base)) {
    __imp__sub_824019F8(ctx, base);
    return;
  }
  ctx.r3.s64 = doa4::doa2u_stages::g_swap.FindSlot(base, ctx.r3.u32, false);
}

// Hook STG_Find (0x82401A48) so a cached AQU slot is only reused if its files match.
REX_HOOK_RAW(sub_82401A48) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82401A48(ctx, base);
    return;
  }
  // With the gate closed too, as long as a slot still holds one of our stages: the game would take it for Tatami.
  if (!doa4::doa2u_stages::GateOpen(base) && !doa4::doa2u_stages::g_swap.AnySlotIsOurs(base)) {
    __imp__sub_82401A48(ctx, base);
    return;
  }
  ctx.r3.s64 = doa4::doa2u_stages::g_swap.FindSlot(base, ctx.r3.u32, true);
}

// Hook STG_Update (0x82401390) to track which files each stage slot loaded and restart on swap.
REX_HOOK_RAW(sub_82401390) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82401390(ctx, base);
    return;
  }
  // With the gate closed too, as long as a slot still holds or loads one of our stages: a load that began with our files
  // starts again with Tatami's.
  if (!doa4::doa2u_stages::GateOpen(base) && !doa4::doa2u_stages::g_swap.AnySlotIsOurs(base)) {
    __imp__sub_82401390(ctx, base);
    return;
  }
  const uint32_t slot = ctx.r3.u32 & 0xFFu;
  ctx.r3.u64 = doa4::doa2u_stages::StepSlotLoad(
      base, doa4::doa2u_stages::g_swap, slot, doa4::doa2u_stages::kNumStageIds,
      [&](uint8_t id, uint8_t priority) {
        const PPCContext saved = ctx;
        ctx.r3.u64 = slot;
        ctx.r4.u64 = id;
        ctx.r5.u64 = priority;
        __imp__sub_82401640(ctx, base);
        ctx = saved;
      },
      [&] {
        __imp__sub_82401390(ctx, base);
        return ctx.r3.u64;
      });
}

// Hook stage fog apply (0x8245E580): ensure DOA2U stages use clear sky fog (opacity=0)
// and vanilla Tatami keeps its original dark-void fog.
REX_HOOK_RAW(sub_8245E580) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_8245E580(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_8245E580(ctx, base);
    return;
  }
  doa4::doa2u_stages::UpdateAquEnvironment(base);
  __imp__sub_8245E580(ctx, base);
}

// Hook AQU stage env init (0x82580060): swap in outdoor daylight env (no Tatami black fog)
// whenever a DOA2U custom stage is active, and restore vanilla Tatami env otherwise.
REX_HOOK_RAW(sub_82580060) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82580060(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_82580060(ctx, base);
    return;
  }
  doa4::doa2u_stages::UpdateAquEnvironment(base);
  __imp__sub_82580060(ctx, base);
}

// Hook AQU tiled Tatami floor loop (0x82580350): when a DOA2U custom stage is active,
// draw ObjGeo[1] (0x82E885D8, which holds all lit shadow-receiving shader 0x20 arena geometry)
// ONCE at world identity (0,0,0) with AQU's native shadow-receiving node (vtable 0x8229BB10),
// instead of Tatami's 10x10 tiled loop.
REX_HOOK_RAW(sub_82580350) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82580350(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    // Our stage is still the loaded one, and the game would lay the whole of it out as a floor tile, hundreds of times. This
    // is only a safeguard: no room opens during an offline fight. The game makes and joins rooms from its online menus, and
    // for an invite sub_82403200 ends the fight first.
    if (!doa4::doa2u_stages::g_swap.OurStageLoaded(base, doa4::doa2u_stages::IsGuestRwMapped)) {
      __imp__sub_82580350(ctx, base);
    }
    return;
  }
  if (!doa4::doa2u_stages::IsCustomStageActiveInAqu(base)) {
    doa4::doa2u_stages::ClearFadeOccluders();
    doa4::doa2u_stages::RestoreAllPropWalls(base);
    doa4::doa2u_stages::ClearDynamicParticles();
    if (!doa4::doa2u_stages::g_vbuf_ring.Empty()) {
      doa4::doa2u_stages::g_vbuf_ring.Restore(base, doa4::doa2u_stages::IsGuestRwMapped);
    }
    __imp__sub_82580350(ctx, base);
    return;
  }
  constexpr uint32_t kObj0Addr = 0x82E885B0u;
  constexpr uint32_t kObj1Addr = 0x82E885D8u;
  constexpr uint32_t kShadowNodeVtbl = 0x8229BB10u;

  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - 144u) & ~15u;
  ctx.r1.u32 = sp;
  const uint32_t list_addr  = sp + 16u;  // 8 bytes: {head, tail} for ObjGeo[1]
  const uint32_t list0_addr = sp + 24u;  // 8 bytes: scratch {head, tail} for ObjGeo[0] pre-bind
  const uint32_t mat_addr   = sp + 32u;  // 64 bytes: 4x4 identity matrix
  doa4::doa2u_stages::StoreBe32(base, list_addr + 0u, 0u);
  doa4::doa2u_stages::StoreBe32(base, list_addr + 4u, 0u);
  for (uint32_t i = 0; i < 16u; ++i) {
    doa4::doa2u_stages::StoreBeFloat(base, mat_addr + i * 4u, (i % 5u == 0u) ? 1.0f : 0.0f);
  }

  // On Frame 1 after a stage load or tier change, pre-bind ObjGeo[1] and ObjGeo[0] dynamic materials BEFORE
  // UpdateDynamicParticles runs so template-instanced meshes (e.g. New Zack Island's 3-pose morph seagulls at
  // world origin, ducks, coconuts, Aquarium fish/sharks/jellyfish, Frozen Peaks rabbit/snow) are already placed
  // in their live Frame 1 poses before a single triangle is queued or published to the VBUF ring.
  uint32_t mesh_set_0 = 0u;
  const bool do_prebind =
      doa4::doa2u_stages::g_dynamic_prebind_pending && !doa4::rpo::rollback::ResimActive();
  if (do_prebind) {
    doa4::doa2u_stages::StoreBe32(base, list0_addr + 0u, 0u);
    doa4::doa2u_stages::StoreBe32(base, list0_addr + 4u, 0u);
    ctx.r3.u64 = kObj0Addr;
    ctx.r4.u64 = list0_addr;
    ctx.r5.u64 = mat_addr;
    __imp__sub_8254D5F0(ctx, base);
    const uint32_t node0 = doa4::doa2u_stages::LoadBe32(base, list0_addr + 0u);
    if (node0 != 0u && doa4::doa2u_stages::IsGuestRwMapped(node0, 12u)) {
      mesh_set_0 = doa4::doa2u_stages::LoadBe32(base, node0 + 8u);
    }
  }

  ctx.r3.u64 = kObj1Addr;
  ctx.r4.u64 = list_addr;
  ctx.r5.u64 = mat_addr;
  __imp__sub_8254D5F0(ctx, base);

  if (do_prebind) {
    uint32_t mesh_set_1 = 0u;
    const uint32_t node1 = doa4::doa2u_stages::LoadBe32(base, list_addr + 0u);
    if (node1 != 0u && doa4::doa2u_stages::IsGuestRwMapped(node1, 12u)) {
      mesh_set_1 = doa4::doa2u_stages::LoadBe32(base, node1 + 8u);
    }
    const uint32_t visited1 = doa4::doa2u_stages::PrebindMeshSetDynamicMaterials(base, mesh_set_1);
    const uint32_t visited0 = doa4::doa2u_stages::PrebindMeshSetDynamicMaterials(base, mesh_set_0);
    if (visited1 + visited0 > 0u) {
      doa4::doa2u_stages::g_dynamic_prebind_pending = false;
    }
  }

  doa4::doa2u_stages::UpdateOccluderFades(base);
  doa4::doa2u_stages::UpdateDynamicParticles(base);

  ctx.r3.u64 = 8u;
  __imp__sub_827819A0(ctx, base);
  const uint32_t node = ctx.r3.u32;
  if (node != 0u) {
    doa4::doa2u_stages::StoreBe32(base, node + 0u, kShadowNodeVtbl);
    doa4::doa2u_stages::StoreBe32(base, node + 4u, 0u);
    const uint32_t head = doa4::doa2u_stages::LoadBe32(base, list_addr + 0u);
    if (head == 0u) {
      doa4::doa2u_stages::StoreBe32(base, list_addr + 0u, node);
    } else {
      const uint32_t tail = doa4::doa2u_stages::LoadBe32(base, list_addr + 4u);
      doa4::doa2u_stages::StoreBe32(base, tail + 4u, node);
    }
    doa4::doa2u_stages::StoreBe32(base, list_addr + 4u, node);
  }

  ctx.r3.u64 = kObj1Addr;
  ctx.r4.u64 = list_addr;
  __imp__sub_8254A8F8(ctx, base);
  ctx = saved;
}

// Hook AQU ObjGeo[0] draw (0x82580788): draw ObjGeo[0] (sky, translucent water/ice/snow overlays,
// cliff decals, waterfalls, particles) at world identity in DOA4's dedicated Post-Opaque Translucent
// layer queue (ObjGeo+0x0C = 0x20 -> sub_82782F48 pass 2, queue r31+80, sort priority 100) so it
// ALWAYS renders strictly AFTER opaque ObjGeo[1] (never competing in sub_82782130's tied (0,0,0)
// opaque bucket where ObjGeo[0] could sort before ObjGeo[1] and get overwritten mid-combat!).
REX_HOOK_RAW(sub_82580788) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82580788(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    // Our stage is still the loaded one, and the game would lay the whole of it out as a floor tile, hundreds of times. This
    // is only a safeguard: no room opens during an offline fight. The game makes and joins rooms from its online menus, and
    // for an invite sub_82403200 ends the fight first.
    if (!doa4::doa2u_stages::g_swap.OurStageLoaded(base, doa4::doa2u_stages::IsGuestRwMapped)) {
      __imp__sub_82580788(ctx, base);
    }
    return;
  }
  if (!doa4::doa2u_stages::IsCustomStageActiveInAqu(base)) {
    __imp__sub_82580788(ctx, base);
    return;
  }
  constexpr uint32_t kObj0Addr = 0x82E885B0u;
  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;
  ctx.r1.u32 = sp;
  const uint32_t list_addr = sp + 16u;
  const uint32_t mat_addr  = sp + 32u;
  doa4::doa2u_stages::StoreBe32(base, list_addr + 0u, 0u);
  doa4::doa2u_stages::StoreBe32(base, list_addr + 4u, 0u);
  for (uint32_t i = 0; i < 16u; ++i) {
    doa4::doa2u_stages::StoreBeFloat(base, mat_addr + i * 4u, (i % 5u == 0u) ? 1.0f : 0.0f);
  }
  ctx.r3.u64 = kObj0Addr;
  ctx.r4.u64 = list_addr;
  ctx.r5.u64 = mat_addr;
  __imp__sub_8254D5F0(ctx, base);

  const uint16_t orig_layer_flags = doa4::doa2u_stages::LoadBe16(base, kObj0Addr + 0x0Cu);
  const uint32_t orig_layer_prio  = doa4::doa2u_stages::LoadBe32(base, kObj0Addr + 0x10u);
  // Queue 2 (0x10 -> sub_82782F48 r4=1, r31+48): draws strictly AFTER Queue 1 (opaque ObjGeo[1] + opaque
  // fighter bodies) AND strictly BEFORE Queue 3 (translucent fighter hair/ribbons, e.g. Christie's white hair)
  // so feathered hair tips blend over the already-drawn ocean/sky/sand/pillars with ZERO black clear-color halo!
  doa4::doa2u_stages::StoreBe16(base, kObj0Addr + 0x0Cu, 0x10u);  // Queue 2: post-opaque stage, pre-fighter-hair
  doa4::doa2u_stages::StoreBe32(base, kObj0Addr + 0x10u, 100u);   // Deterministic priority

  ctx.r3.u64 = kObj0Addr;
  ctx.r4.u64 = list_addr;
  __imp__sub_8254A8F8(ctx, base);

  doa4::doa2u_stages::StoreBe16(base, kObj0Addr + 0x0Cu, orig_layer_flags);
  doa4::doa2u_stages::StoreBe32(base, kObj0Addr + 0x10u, orig_layer_prio);
  ctx = saved;
}

namespace {

void DrawStageModelImmediate(PPCContext& ctx, uint8_t* base, uint32_t obj_addr, bool with_shadow_node) {
  using namespace doa4::doa2u_stages;
  constexpr uint32_t kShadowNodeVtbl = 0x8229BB10u;
  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;
  ctx.r1.u32 = sp;
  const uint32_t list_addr = sp + 16u;
  const uint32_t mat_addr  = sp + 32u;
  StoreBe32(base, list_addr + 0u, 0u);
  StoreBe32(base, list_addr + 4u, 0u);
  for (uint32_t i = 0; i < 16u; ++i) {
    StoreBeFloat(base, mat_addr + i * 4u, (i % 5u == 0u) ? 1.0f : 0.0f);
  }
  ctx.r3.u64 = obj_addr;
  ctx.r4.u64 = list_addr;
  ctx.r5.u64 = mat_addr;
  __imp__sub_8254D5F0(ctx, base);

  if (with_shadow_node) {
    ctx.r3.u64 = 8u;
    __imp__sub_827819A0(ctx, base);
    const uint32_t node = ctx.r3.u32;
    if (node != 0u) {
      StoreBe32(base, node + 0u, kShadowNodeVtbl);
      StoreBe32(base, node + 4u, 0u);
      const uint32_t head = LoadBe32(base, list_addr + 0u);
      if (head == 0u) {
        StoreBe32(base, list_addr + 0u, node);
      } else {
        const uint32_t tail = LoadBe32(base, list_addr + 4u);
        StoreBe32(base, tail + 4u, node);
      }
      StoreBe32(base, list_addr + 4u, node);
    }
  }

  const uint16_t orig_flags = LoadBe16(base, obj_addr + 0x0Cu);
  const uint32_t orig_prio  = LoadBe32(base, obj_addr + 0x10u);
  StoreBe16(base, obj_addr + 0x0Cu, 0u);  // immediate synchronous draw into currently bound RT
  StoreBe32(base, obj_addr + 0x10u, 0u);

  ctx.r3.u64 = obj_addr;
  ctx.r4.u64 = list_addr;
  __imp__sub_8254A8F8(ctx, base);

  StoreBe16(base, obj_addr + 0x0Cu, orig_flags);
  StoreBe32(base, obj_addr + 0x10u, orig_prio);
  ctx = saved;
}

}  // namespace

// Hook AQU shadow pass (0x825808B8): after DOA4 finishes rendering the fighter shadow map into sampler 14,
// render Frozen Peaks Lower (GL2)'s planar mirror reflection (y=0, normal=(0,1,0)) of cave walls, crystals &
// fighters onto DOA4's shared 256x256 texture pass (0x82E6EE10).
REX_HOOK_RAW(sub_825808B8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_825808B8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_825808B8(ctx, base);
    return;
  }
  __imp__sub_825808B8(ctx, base);

  using namespace doa4::doa2u_stages;
  if (!IsCustomStageActiveInAqu(base) || doa4::rpo::rollback::ResimActive()) {
    return;
  }
  constexpr uint32_t kTexPassAddr     = 0x82E6EE10u;
  constexpr uint32_t kModelDrawFlags  = 0x831A64D4u;
  constexpr uint32_t kCharReflConst   = 0x830C9500u;
  constexpr uint32_t kActiveFrustum   = 0x83303D40u;
  constexpr uint32_t kActiveFovY      = 0x83033150u;
  constexpr uint32_t kDeferredQueue   = 0x8357D1F8u;
  constexpr uint32_t kObj0Addr        = 0x82E885B0u;
  constexpr uint32_t kObj1Addr        = 0x82E885D8u;

  const uint32_t rt_color = LoadBe32(base, kTexPassAddr + 0x1Cu);
  const uint32_t rt_depth = LoadBe32(base, kTexPassAddr + 0x18u);
  if (rt_color == 0u || rt_depth == 0u) return;

  // --- GL2 Blue Cave Planar Mirror Reflection ---
  // Skip planar mirror RT pass during Avatar Lobby TV rendering (gfx_EndMirrorViewPass binds defaultTargets
  // and clears the deferred draw queue, which would clobber the active Lobby TV off-screen render target).
  if (g_active_stage_kind == 1u && g_active_tier == 1u &&
      !(LoadBe32(base, kLobbyWatchOnAddr) != 0u && LoadBe32(base, kLobbyRoomSceneOnAddr) != 0u)) {
    if (g_gl2_refl_rt_tex == 0u || g_flat_normal_tex == 0u) {
      g_gl2_refl_rt_valid = false;
      return;
    }
    const PPCContext saved = ctx;
    const uint32_t orig_draw_flags = LoadBe32(base, kModelDrawFlags);
    uint32_t saved_refl_c[4];
    for (uint32_t i = 0; i < 4u; ++i) saved_refl_c[i] = LoadBe32(base, kCharReflConst + i * 4u);
    uint32_t saved_frustum[32];
    for (uint32_t i = 0; i < 32u; ++i) saved_frustum[i] = LoadBe32(base, kActiveFrustum + i * 4u);

    const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;
    ctx.r1.u32 = sp;
    const uint32_t plane_ptr = sp + 16u;  // 16-byte aligned 48-byte mirrorPlane struct
    StoreBeFloat(base, plane_ptr + 0x00u, LoadBeFloat(base, kActiveFovY));
    StoreBeFloat(base, plane_ptr + 0x04u, 0.1f);
    StoreBeFloat(base, plane_ptr + 0x08u, 3000.0f);
    StoreBeFloat(base, plane_ptr + 0x0Cu, 1.7777778f);
    StoreBeFloat(base, plane_ptr + 0x10u, 0.0f);
    StoreBeFloat(base, plane_ptr + 0x14u, 0.0f);  // ice floor plane y = 0.0
    StoreBeFloat(base, plane_ptr + 0x18u, 0.0f);
    StoreBeFloat(base, plane_ptr + 0x1Cu, 0.0f);
    StoreBeFloat(base, plane_ptr + 0x20u, 0.0f);
    StoreBeFloat(base, plane_ptr + 0x24u, 1.0f);  // normal = (0, 1, 0)
    StoreBeFloat(base, plane_ptr + 0x28u, 0.0f);
    StoreBeFloat(base, plane_ptr + 0x2Cu, 1.0f);

    auto* const native_drv = doa4::native_render::ActiveNativeDriver();
    const bool native_refl_active =
        native_drv != nullptr && native_drv->HasSurface() && !native_drv->IsGpuDiscardActive();
    int32_t native_refl_mode = 2;
    uint16_t native_refl_scale = 100u;
    if (native_refl_active) {
      native_refl_mode = doa4::native_render::CaptureGetLowSpecOptions().reflections_mode;
      native_refl_scale = static_cast<uint16_t>(
          doa4::native_render::ResolveNativeReflectionScalePct(native_refl_mode));
    }

    g_in_gl2_mirror_pass = true;
    ctx.r3.u64 = kTexPassAddr;
    {
      doa4::native_render::ScopedOffscreenScalePct clear_scale(
          native_refl_active && native_refl_scale != 100u, native_refl_scale);
      __imp__sub_82474170(ctx, base);  // gfx_ClearPassTargets
    }
    if (native_refl_active && native_refl_mode < 2) {
      doa4::native_render::CaptureBeginReflectionPass(base, native_refl_mode == 0,
                                                      native_refl_scale);
    }

    StoreBe32(base, kModelDrawFlags, 10u);  // bit 2 (skip frustum) | bit 8 (use 0x82E6EE10 mirror matrix)
    ctx.r3.u64 = kTexPassAddr;
    ctx.r4.u64 = plane_ptr;
    __imp__sub_824742B8(ctx, base);  // gfx_BeginMirrorViewPass

    DrawStageModelImmediate(ctx, base, kObj1Addr, true);

    __imp__sub_8245EF90(ctx, base);  // gfx_LoadStageRenderParamsB
    StoreBe32(base, kCharReflConst + 0x00u, 0xC2C80000u);  // -100.0f (native 825C9298.c)
    StoreBe32(base, kCharReflConst + 0x04u, 0x3C23D70Au);  // 0.01f
    StoreBe32(base, kCharReflConst + 0x08u, 0u);
    StoreBe32(base, kCharReflConst + 0x0Cu, 0u);
    if (base[0x83033B60u] != 0u) {
      ctx.r3.u64 = 0u;
      ctx.r4.u64 = 1u;
      __imp__sub_8234F9A8(ctx, base);
    }
    if (base[0x83033BFCu] != 0u) {
      ctx.r3.u64 = 1u;
      ctx.r4.u64 = 1u;
      __imp__sub_8234F9A8(ctx, base);
    }
    __imp__sub_8245EF00(ctx, base);  // gfx_LoadStageRenderParamsA

    ctx.r3.u64 = kDeferredQueue;
    ctx.r4.u64 = 0x23u;
    __imp__sub_82783BA8(ctx, base);  // gfx_RunQueuedDrawNodes

    DrawStageModelImmediate(ctx, base, kObj0Addr, false);

    g_in_gl2_mirror_pass = false;
    StoreBe32(base, kModelDrawFlags, orig_draw_flags);
    for (uint32_t i = 0; i < 4u; ++i) StoreBe32(base, kCharReflConst + i * 4u, saved_refl_c[i]);
    for (uint32_t i = 0; i < 32u; ++i) StoreBe32(base, kActiveFrustum + i * 4u, saved_frustum[i]);

    if (native_refl_active && native_refl_mode < 2) {
      doa4::native_render::CaptureEndReflectionPass();
    }
    ctx.r3.u64 = kTexPassAddr;
    __imp__sub_82470E68(ctx, base);  // gfx_EndMirrorViewPass
    ctx.r3.u64 = kTexPassAddr;
    ctx.r4.u64 = g_gl2_refl_rt_tex;
    {
      doa4::native_render::ScopedOffscreenScalePct res_scale(
          native_refl_active && native_refl_scale != 100u, native_refl_scale);
      __imp__sub_82474658(ctx, base);  // gfx_EndPassResolveToTexture
    }
    g_gl2_refl_rt_valid = true;
    ctx = saved;
    return;
  }

  g_gl2_refl_rt_valid = false;
}

// Hook STAGE_NO_COLL (0x8255AB40): if the active stage's dat buffer starts with
// our 'D2UC' custom collision descriptor (at +0x04), install its floor mesh,
// spatial grid, and wall edges instead of leaving an endless wall-less floor.
REX_HOOK_RAW(sub_8255AB40) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_8255AB40(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_8255AB40(ctx, base);
    return;
  }
  // Always run the stock stub first so mesh2 / second outline are cleanly zeroed.
  __imp__sub_8255AB40(ctx, base);

  constexpr uint32_t kDatTable = 0x831A64E4u;
  const uint8_t slot = base[doa4::doa2u_stages::kCurSlotAddr];
  if (slot >= 2u || base[doa4::doa2u_stages::kStageIdTableAddr + slot] != doa4::doa2u_stages::g_aqu_stage_id) {
    doa4::doa2u_stages::RestoreAllPropWalls(base);
    doa4::doa2u_stages::ClearDynamicParticles();
    doa4::doa2u_stages::g_vbuf_ring.Restore(base, doa4::doa2u_stages::IsGuestRwMapped);
    doa4::doa2u_stages::SetAquCliffVtable(ctx, base, false);
    doa4::doa2u_stages::UpdateAquEnvironment(base);
    return;
  }
  const uint32_t dat_ptr = doa4::doa2u_stages::LoadBe32(base, kDatTable + slot * 4u);
  if (dat_ptr == 0u || !doa4::doa2u_stages::IsGuestRwMapped(dat_ptr, 8u) ||
      doa4::doa2u_stages::LoadBe32(base, dat_ptr + 0x04u) != 0x44325543u) {
    doa4::doa2u_stages::RestoreAllPropWalls(base);
    doa4::doa2u_stages::ClearDynamicParticles();
    doa4::doa2u_stages::g_vbuf_ring.Restore(base, doa4::doa2u_stages::IsGuestRwMapped);
    doa4::doa2u_stages::g_active_stage_kind = 0u;
    doa4::doa2u_stages::g_active_tier = 0u;
    doa4::doa2u_stages::SetAquCliffVtable(ctx, base, false);
    doa4::doa2u_stages::ClearFadeOccluders();
    doa4::doa2u_stages::UpdateAquEnvironment(base);
    return;
  }

  const bool is_spectator = doa4::doa2u_stages::IsOnlineSpectator(base);
  const bool in_ko_replay = (doa4::doa2u_stages::EffectiveFightPhaseNow(base) == 4u);
  const bool same_dat_ptr = (dat_ptr == doa4::doa2u_stages::g_active_dat_ptr && dat_ptr != 0u);
  // Preserve the live tier during cliff transitions, online spectating, and KO replays on the same loaded D2UC;
  // otherwise honor the user's chosen start tier.
  const bool preserve_active_tier =
      doa4::doa2u_stages::g_cliff_transition_in_progress ||
      ((is_spectator || in_ko_replay) && same_dat_ptr && doa4::doa2u_stages::g_active_stage_kind == 1u);
  const uint8_t target_tier = preserve_active_tier
      ? doa4::doa2u_stages::g_active_tier
      : doa4::doa2u_stages::g_selected_start_tier;
  const bool keep_fx = doa4::doa2u_stages::ShouldKeepParticlesAndVbufsOnStageReset(
      is_spectator, in_ko_replay, same_dat_ptr, doa4::doa2u_stages::g_active_stage_kind,
      doa4::doa2u_stages::g_active_tier, target_tier);
  if (!keep_fx) {
    doa4::doa2u_stages::RestoreAllPropWalls(base);
    doa4::doa2u_stages::ClearDynamicParticles();
    doa4::doa2u_stages::g_vbuf_ring.Restore(base, doa4::doa2u_stages::IsGuestRwMapped);
  }
  doa4::doa2u_stages::ActivateCustomTier(ctx, base, target_tier);
}

// Hook stage_GetSurfaceKind10FromCodeByteB (0x825C9E08): on GL1 Upper 0x22 cliff edges,
// return eventId 8 (DOA4's Seaside Market slope/cliff-side tumble animation!) instead of 10 (mid-air vault),
// while returning 0 for 0x12 rock walls so normal wall-splats remain 100% untouched.
REX_HOOK_RAW(sub_825C9E08) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_825C9E08(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_825C9E08(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u) {
    const uint32_t seg = ctx.r4.u32;
    if (seg != 0u) {
      const uint8_t b = base[seg + 0x0Bu];
      if (b == 0x22u || b == 0x26u || b == 0x27u) {
        ctx.r3.u64 = 8u;
        return;
      }
    }
    ctx.r3.u64 = 0u;
    return;
  }
  __imp__sub_825C9E08(ctx, base);
}

// Hook fight_StepFighterStageEdgeReaction (0x824F7EE8): catch DOA4's exact simulation-frame
// wall-stun / wall-slam collision on GL2 ice stalagmites (even on 1-frame stageContactMode pulses!)
// so stalagmites ONLY explode on real wall-stuns/wall-slams into them, NEVER on proximity attacks!
REX_HOOK_RAW(sub_824F7EE8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824F7EE8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824F7EE8(ctx, base);
    return;
  }
  const bool check_gl2 = doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
                         doa4::doa2u_stages::g_active_stage_kind == 1u &&
                         doa4::doa2u_stages::g_active_tier == 1u &&
                         !(doa4::doa2u_stages::IsOnlineSpectator(base) && doa4::doa2u_stages::g_spectator_sync.Active());
  if (check_gl2) {
    doa4::doa2u_stages::CheckGl2CrystalWallStun(base);
  }
  __imp__sub_824F7EE8(ctx, base);
  if (check_gl2) {
    doa4::doa2u_stages::CheckGl2CrystalWallStun(base);
  }
}

// Hook fighter_StartCliffFreefall (0x824FAE10): on GL1 Upper's left/center 0x21 snowy slope, redirect
// vertical balcony drop into DOA4's Seaside Market / Kyoto slope roll-down tumble initializer (sub_824FAEF8).
// On GL1's right-hand 0x16 sheer vertical cliff (where stage_GL1.xpr has NO snow slope), keep authentic
// DOA4 sheer-cliff vertical freefall!
REX_HOOK_RAW(sub_824FAE10) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824FAE10(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824FAE10(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u) {
    const uint32_t side = ctx.r3.u32 & 1u;
    const uint32_t frec = doa4::doa2u_stages::kFighterRecBaseAddr + side * doa4::doa2u_stages::kFighterRecStride;
    const float fx = doa4::doa2u_stages::LoadBeFloat(base, frec + 0u);
    const float fz = doa4::doa2u_stages::LoadBeFloat(base, frec + 8u);
    const uint8_t started = base[0x83101900u + side * 0x250u + 0xF0u];
    if (started == 0u && doa4::doa2u_stages::IsOnGl1SnowSlopeZone(fx, fz)) {
      doa4::doa2u_stages::g_gl1_cliff_tumble_frames = 0u;
      sub_824FAEF8(ctx, base);
      return;
    }
  }
  __imp__sub_824FAE10(ctx, base);
}

// Hook fighter_StartWallReactionMove (0x824FABF8): ONLY on GL1 Upper's left/center 0x21 snowy slope, switch
// vertical balcony freefall (param_2 == 0) to DOA4's slope roll-down tumble animation (param_2 == 1).
// On the right-hand 0x16 sheer cliff (no slope), preserve authentic sheer-cliff vertical freefall (param_2 == 0)!
REX_HOOK_RAW(sub_824FABF8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824FABF8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824FABF8(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u &&
      ctx.r4.u32 == 0u) {
    const uint32_t side = ctx.r3.u32 & 1u;
    const uint32_t frec = doa4::doa2u_stages::kFighterRecBaseAddr + side * doa4::doa2u_stages::kFighterRecStride;
    const float fx = doa4::doa2u_stages::LoadBeFloat(base, frec + 0u);
    const float fz = doa4::doa2u_stages::LoadBeFloat(base, frec + 8u);
    if (doa4::doa2u_stages::IsOnGl1SnowSlopeZone(fx, fz)) {
      ctx.r4.u64 = 1u;  // DOA4 slope/stair roll-down tumble move table (DAT_82c3a880 row 1)!
      DOA4_RB_ANNOUNCE(base + 0x83101900u + side * 0x250u + 0x1Du, 1u);
      base[0x83101900u + side * 0x250u + 0x1Du] = 5u;  // nextReactionState = 5 (slope roll-down)
      doa4::doa2u_stages::g_gl1_cliff_tumble_frames = 0u;
    }
  }
  __imp__sub_824FABF8(ctx, base);
}

// Hook stage_GetFloatParamForStage (0x824F8FE8):
// - On GL1 left/center 0x21 snowy slope: return +999.0 immediately so Step 1 enters slope roll-down at top of obj[165];
//   then once on the slope, return +999.0 so Step 2 fires on surfaceType == 7 at the bottom of the snowy slope!
// - On GL1 right-hand 0x16 sheer vertical cliff (no slope!): wait until the fighter visibly plunges down to y <= -2.8m
//   (returning -999.0 while above -2.8m, then +999.0) before firing direct sheer-cliff transition into GL2 Blue Cave!
REX_HOOK_RAW(sub_824F8FE8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824F8FE8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824F8FE8(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u) {
    if (doa4::doa2u_stages::g_gl1_on_cliff_slope) {
      ctx.f1.f64 = doa4::doa2u_stages::g_gl1_pair_slope_throw ? -1.8 : 999.0;
      return;
    }
    constexpr uint32_t kTransitionPhaseAddr = 0x83101660u;
    const uint32_t phase = doa4::doa2u_stages::LoadBe32(base, kTransitionPhaseAddr);
    if (phase < 2u) {
      ++doa4::doa2u_stages::g_gl1_cliff_tumble_frames;
      const uint32_t vfrec = doa4::doa2u_stages::kFighterRecBaseAddr + phase * doa4::doa2u_stages::kFighterRecStride;
      const float vx = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 0u);
      const float vy = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 4u);
      const float vz = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 8u);
      if (doa4::doa2u_stages::IsOnGl1SnowSlopeZone(vx, vz)) {
        // Snowy mountainside slope (0x21): enter Step 1 slope roll-down immediately at top of slope!
        ctx.f1.f64 = 999.0;
      } else {
        // Sheer vertical cliff drop (0x16): visibly freefall straight down the chasm to y <= -2.8m, then enter GL2!
        ctx.f1.f64 = (vy <= -2.8f || doa4::doa2u_stages::g_gl1_cliff_tumble_frames > 34u) ? 999.0 : -999.0;
      }
    } else {
      doa4::doa2u_stages::g_gl1_cliff_tumble_frames = 0u;
      ctx.f1.f64 = -4.1;
    }
    return;
  }
  __imp__sub_824F8FE8(ctx, base);
}

// Hook stage_LookupVariantRecord (0x824F8F30):
// - Call 1 (entering GL1 snowy cliffside slope): zero displacement (0,0,0) so fighters stay on GL1's snowy hillside!
// - Call 2 (bottom of snowy cliffside -> GL2 Blue Cave): transport to GL2 cavern center (0.8, +5.2, 0.5)!
REX_HOOK_RAW(sub_824F8F30) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824F8F30(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824F8F30(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::g_gl1_entering_slope_displacement) {
    const uint32_t out_ptr = ctx.r3.u32;
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x00u, 0.0f);
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x04u, 0.0f);
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x08u, 0.0f);
    doa4::doa2u_stages::StoreBe16(base, out_ptr + 0x0Cu, 0u);
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x0Eu, 1u);
    base[out_ptr + 0x0Eu] = 0u;  // flip_slot = 0
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x0Fu, 1u);
    base[out_ptr + 0x0Fu] = 0u;  // kind = 0
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x10u, 1u);
    base[out_ptr + 0x10u] = 0u;  // mode = 0
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x11u, 1u);
    base[out_ptr + 0x11u] = 0u;
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x12u, 1u);
    base[out_ptr + 0x12u] = 0u;
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x13u, 1u);
    base[out_ptr + 0x13u] = 0u;
    ctx.r3.u64 = 0u;
    return;
  }
  if (doa4::doa2u_stages::g_cliff_transition_in_progress) {
    const uint32_t out_ptr = ctx.r3.u32;
    const uint32_t side = doa4::doa2u_stages::g_cliff_victim_side & 1u;
    const uint32_t frec = doa4::doa2u_stages::kFighterRecBaseAddr + side * doa4::doa2u_stages::kFighterRecStride;
    const float vx = doa4::doa2u_stages::LoadBeFloat(base, frec + 0u);
    const float vy = doa4::doa2u_stages::LoadBeFloat(base, frec + 4u);
    const float vz = doa4::doa2u_stages::LoadBeFloat(base, frec + 8u);
    // Mode 0 subtracts (dx, dy, dz) from both fighters & camera -> victim arrives right at GL2's
    // widest open cavern center (0.8, +5.2, 0.5), clear of cave walls for Izuna Drops & cliff plunges!
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x00u, vx - 0.8f);
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x04u, vy - 5.2f);
    doa4::doa2u_stages::StoreBeFloat(base, out_ptr + 0x08u, vz - 0.5f);
    doa4::doa2u_stages::StoreBe16(base, out_ptr + 0x0Cu, 0u);
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x0Eu, 1u);
    base[out_ptr + 0x0Eu] = 0u;  // flip_slot = 0 (stay in AQU slot)
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x0Fu, 1u);
    base[out_ptr + 0x0Fu] = 0u;  // kind = 0
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x10u, 1u);
    base[out_ptr + 0x10u] = 0u;  // mode = 0 (subtract delta from fighters + camera)
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x11u, 1u);
    base[out_ptr + 0x11u] = 0u;
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x12u, 1u);
    base[out_ptr + 0x12u] = 0u;
    DOA4_RB_ANNOUNCE(base + out_ptr + 0x13u, 1u);
    base[out_ptr + 0x13u] = 0u;
    ctx.r3.u64 = 0u;
    return;
  }
  __imp__sub_824F8F30(ctx, base);
}

// Hook fighter_ApplyStageDisplacement (0x824F9048): exact DOA4 Seaside Market two-step cliffside transition!
//   Step 1 (GL1 Upper -> GL1 Snowy Cliffside Slope): keep GL1 loaded, enable g_stage_VariantByte = 1 (+0xEC/+0xF0 = 1)
//           so DOA4's native slope engine bounces & rolls the victim down obj[165]'s mountainside with camera tracking!
//   Step 2 (Bottom of Snowy Cliffside surfaceType==7 -> GL2 Blue Cave): switch tier to GL2 and plunge into Blue Cave!
REX_HOOK_RAW(sub_824F9048) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_824F9048(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_824F9048(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u) {
    const uint32_t vside = (ctx.r3.u32 < 2u) ? ctx.r3.u32 : 0u;
    const uint32_t vfrec0 = doa4::doa2u_stages::kFighterRecBaseAddr + vside * doa4::doa2u_stages::kFighterRecStride;
    const uint8_t uses_opp_tbl = base[vfrec0 + 0x32u];  // FighterRecord +54: 0 = thrower (PAIR-RIDE), 1 = thrown victim (SOLO-TOSS)
    const uint8_t vstate0 = base[vfrec0 + 0x33u];
    const float vy0 = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 4u);
    // Check DOA4's native 0x21 slope-throw table (0x8250BE38):
    //   1 = m2 (slope-throw entry: PAIR-RIDE throwers call ApplyStageDisplacement with uses_opp_tbl==0 & state==4;
    //           SOLO-TOSS throwers like Tengu/Kasumi/Jann Lee call it on release for the victim with uses_opp_tbl==1 & state==0x0A!)
    //   2 = m3 (pair rolling/sliding down snowy slope together)
    //   3 = m4 (slope-bottom finish -> Call 2 into GL2)
    //   4 = m5 (cliff-plunge finish after sliding off slope -> Call 2 into GL2)
    uint32_t slope_row = 0u;
    {
      const PPCContext saved_q = ctx;
      ctx.r1.u32 -= 0x60u;
      ctx.r3.u64 = vside;
      ctx.r4.u64 = 0u;
      __imp__sub_8250BE38(ctx, base);
      slope_row = ctx.r3.u32;
      ctx = saved_q;
    }
    if (!doa4::doa2u_stages::g_gl1_on_cliff_slope && slope_row == 1u && uses_opp_tbl == 0u && vstate0 == 4u) {
      doa4::doa2u_stages::g_cliff_victim_side = vside ^ 1u;
      doa4::doa2u_stages::g_gl1_on_cliff_slope = true;
      doa4::doa2u_stages::g_gl1_pair_slope_throw = true;
      doa4::doa2u_stages::g_gl1_entering_slope_displacement = true;
      doa4::doa2u_stages::g_gl1_slope_frames = 0u;
      doa4::doa2u_stages::g_gl1_slope_prev_vy = vy0;
      doa4::doa2u_stages::g_gl1_slope_prev_edge_state = base[vfrec0 + 0x50u];
      {
        const uint8_t vi = doa4::doa2u_stages::FightCameraViewIndex(base);
        const float cex = doa4::doa2u_stages::LoadBeFloat(base, doa4::doa2u_stages::kCameraBaseAddr + vi * doa4::doa2u_stages::kCameraStride + doa4::doa2u_stages::kCameraEyeOffset);
        const float fx0 = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 0u);
        doa4::doa2u_stages::g_gl1_slope_cam_side = (cex >= fx0) ? 1.0f : -1.0f;
        doa4::doa2u_stages::g_gl1_slope_cam_blend = 0.0f;
        doa4::doa2u_stages::g_gl1_slope_cam_inited = false;
      }
      __imp__sub_824F9048(ctx, base);
      doa4::doa2u_stages::g_gl1_entering_slope_displacement = false;
      doa4::doa2u_stages::g_gl1_on_cliff_slope = true;
      doa4::doa2u_stages::g_gl1_pair_slope_throw = true;
      doa4::doa2u_stages::g_swap.SlopeOn(base);
      doa4::doa2u_stages::SetGl1CliffRimWallsEnabled(base, false);
      const uint16_t mv = doa4::doa2u_stages::LoadBe16(base, vfrec0 + 0x2Eu);
      const float vx = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 0u);
      const float vz = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 8u);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Entered GL1 PAIR slope-throw roll-down (thrower side {}, move={:#06x}, pos=({:.2f},{:.2f},{:.2f}))!",
                  vside, unsigned(mv), vx, vy0, vz);
      return;
    }
    // Multi-tier pair cliff-plunge throws (Izuna Drop, Kasumi diving cliff throw where thrower state is 4/6
    // and NOT a 0x21 slope-throw entry) OR knockbacks off the right-hand 0x16 sheer cliff (where stage_GL1.xpr
    // has NO snow slope, only a 21m sheer drop!) go straight into GL2 Blue Cave without fake midair slope rolling!
    const float vx0 = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 0u);
    const float vz0 = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 8u);
    const bool is_sheer_cliff_drop = (slope_row != 1u) && !doa4::doa2u_stages::IsOnGl1SnowSlopeZone(vx0, vz0);
    const bool is_pair_cliff_plunge =
        (vstate0 == 4u || vstate0 == 6u || vstate0 == 0u || vy0 < -5.5f || is_sheer_cliff_drop);
    if (!doa4::doa2u_stages::g_gl1_on_cliff_slope && !is_pair_cliff_plunge) {
      doa4::doa2u_stages::g_cliff_victim_side = vside;
      doa4::doa2u_stages::g_gl1_on_cliff_slope = true;
      doa4::doa2u_stages::g_gl1_pair_slope_throw = false;
      doa4::doa2u_stages::g_gl1_entering_slope_displacement = true;
      doa4::doa2u_stages::g_gl1_slope_frames = 0u;
      {
        const uint8_t vi = doa4::doa2u_stages::FightCameraViewIndex(base);
        const float cex = doa4::doa2u_stages::LoadBeFloat(base, doa4::doa2u_stages::kCameraBaseAddr + vi * doa4::doa2u_stages::kCameraStride + doa4::doa2u_stages::kCameraEyeOffset);
        const float fx0 = doa4::doa2u_stages::LoadBeFloat(base, vfrec0 + 0u);
        doa4::doa2u_stages::g_gl1_slope_cam_side = (cex >= fx0) ? 1.0f : -1.0f;
        doa4::doa2u_stages::g_gl1_slope_cam_blend = 0.0f;
        doa4::doa2u_stages::g_gl1_slope_cam_inited = false;
      }
      const uint32_t vfrec = vfrec0;
      doa4::doa2u_stages::g_gl1_slope_prev_vy = vy0;
      doa4::doa2u_stages::g_gl1_slope_prev_edge_state = base[vfrec + 0x50u];
      DOA4_RB_ANNOUNCE(base + 0x830CA6B2u, 1u);
      base[0x830CA6B2u] = static_cast<uint8_t>(vside);
      __imp__sub_824F9048(ctx, base);
      doa4::doa2u_stages::g_gl1_entering_slope_displacement = false;
      // Restore Seaside Market slope-mode state & disable 0x2626 rim walls so victim rolls freely down obj[165]!
      doa4::doa2u_stages::g_gl1_on_cliff_slope = true;
      doa4::doa2u_stages::g_swap.SlopeOn(base);
      doa4::doa2u_stages::SetGl1CliffRimWallsEnabled(base, false);
      // Ensure victim is cleanly past the cliff rim onto the steep 0x2188 snowy mountainside
      // and cap excessive horizontal knockback speed so even heavy strikes (4P+K) arc onto obj[165]'s
      // upper snow face and visibly bounce & roll 3-4 times downhill with snow sprays instead of
      // sailing over the entire mountainside in 16 frames!
      float vx = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 0u);
      float vy = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 4u);
      float vz = doa4::doa2u_stages::LoadBeFloat(base, vfrec + 8u);
      const float rim_z = doa4::doa2u_stages::Gl1CliffRimZ(vx);
      const uint32_t vsb = 0x831019FCu + vside * 0x250u;
      if (vz < rim_z + 0.90f) {
        const float dz = (rim_z + 0.95f) - vz;
        vz += dz;
        doa4::doa2u_stages::StoreBeFloat(base, vfrec + 8u, vz);
        for (uint32_t off : {0x18u, 0x28u, 0x38u}) {
          const float pv = doa4::doa2u_stages::LoadBeFloat(base, vsb + off);
          doa4::doa2u_stages::StoreBeFloat(base, vsb + off, pv + dz);
        }
      }
      const float vel_x = doa4::doa2u_stages::LoadBeFloat(base, 0x83101A8Cu + vside * 0x250u);
      const float vel_y = doa4::doa2u_stages::LoadBeFloat(base, 0x83101A90u + vside * 0x250u);
      const float vel_z = doa4::doa2u_stages::LoadBeFloat(base, 0x83101A94u + vside * 0x250u);
      const float want_vx = (vx > 0.20f)
          ? std::clamp(vel_x * 0.35f - 0.035f, -0.065f, 0.0f)
          : std::clamp(vel_x * 0.40f, -0.05f, 0.05f);
      doa4::doa2u_stages::StoreBeFloat(base, 0x83101A8Cu + vside * 0x250u, want_vx);
      if (vel_y > 0.08f) {
        doa4::doa2u_stages::StoreBeFloat(base, 0x83101A90u + vside * 0x250u, 0.08f);
      }
      doa4::doa2u_stages::StoreBeFloat(base, 0x83101A94u + vside * 0x250u, std::clamp(vel_z, 0.06f, 0.12f));
      const uint32_t want_f = doa4::doa2u_stages::Gl1SlopeUphillFacingU16(vx);
      doa4::doa2u_stages::StoreBe32(base, vfrec + 0x10u, want_f);
      doa4::doa2u_stages::StoreBe32(base, vfrec + 0x14u, want_f);
      doa4::doa2u_stages::StoreBe32(base, vfrec + 0x18u, want_f);
      REXLOG_INFO("[doa4][DOA2U_STAGES] Entered GL1 snowy cliffside slope roll-down (victim side {}, st={}, pos=({:.2f},{:.2f},{:.2f}), rim_z={:.2f}, face=0x{:04X})!",
                  vside, unsigned(vstate0), vx, vy, vz, rim_z, want_f);
      return;
    }
    // Ignore immediate re-entrant call from 824F74C0 line 173 (cliff throw release) so victim rolls down the slope first!
    if (doa4::doa2u_stages::g_gl1_on_cliff_slope && !doa4::doa2u_stages::g_gl1_pair_slope_throw &&
        doa4::doa2u_stages::g_gl1_slope_frames < 14u) {
      return;
    }
    const uint32_t total_slope_frames = doa4::doa2u_stages::g_gl1_slope_frames;
    const bool was_pair_slope = doa4::doa2u_stages::g_gl1_pair_slope_throw;
    doa4::doa2u_stages::g_cliff_victim_side = vside;
    doa4::doa2u_stages::g_gl1_on_cliff_slope = false;
    doa4::doa2u_stages::g_gl1_pair_slope_throw = false;
    doa4::doa2u_stages::SetGl1CliffRimWallsEnabled(base, true);
    doa4::doa2u_stages::g_swap.SlopeOff(base);
    doa4::doa2u_stages::g_cliff_transition_in_progress = true;
    doa4::doa2u_stages::g_active_tier = 1u;
    __imp__sub_824F9048(ctx, base);
    doa4::doa2u_stages::g_cliff_transition_in_progress = false;
    doa4::doa2u_stages::ActivateCustomTier(ctx, base, 1u);
    doa4::doa2u_stages::SnapCamerasForTierSwitch(base);
    // Engage smooth GL2 Blue Cave plunge & ice-floor crash landing camera (56 frames -> seamless cubic handoff!)
    doa4::doa2u_stages::g_gl2_landing_cam_frames = 56u;
    doa4::doa2u_stages::g_gl2_landing_burst_done = false;
    doa4::doa2u_stages::g_gl1_slope_cam_inited = false;
    REXLOG_INFO("[doa4][DOA2U_STAGES] Cliff transition GL1 slope -> GL2 Blue Cave complete (side {}, pair_slope={}, slope frames={})!",
                doa4::doa2u_stages::g_cliff_victim_side, was_pair_slope ? 1 : 0, total_slope_frames);
    return;
  }
  __imp__sub_824F9048(ctx, base);
}

namespace {
thread_local bool g_gl1_in_slope_throw_probe = false;
thread_local uint32_t g_gl1_slope_win_edge_ang = 0xFFFFu;
thread_local bool g_gl1_skip_slope_wall_clip = false;
}  // namespace

// Hook fighter_ClipLaunchAgainstWall (0x82427020) + edge_QueryNearestEdgePointOptionalOut (0x82559C50):
// While a knocked-off victim is rolling down Frozen Peaks Upper's (GL1) open snowy mountainside
// OUTSIDE the upper arena polygon (g_gl1_on_cliff_slope), every slope-bounce move transition
// (0x4416 -> 0x441E -> 0x4424, etc.) calls fighter_BeginLaunchPhysics -> fighter_ClipLaunchAgainstWall.
// Without skipping the upper-arena wall clip, edge_QueryNearestEdgePointOptionalOut hits the nearest
// enabled 0x10/0x12 upper-arena corner wall (e.g. the far-left one) with negative signed distance
// and teleports the tumbling fighter meters back uphill onto the cliff plateau!
// Returning 0 from sub_82559C50 ONLY inside sub_82427020 for the falling victim lets DOA4 compute
// landingTarget cleanly while keeping the victim rolling smoothly downhill into Blue Cave.
REX_HOOK_RAW(sub_82559C50) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82559C50(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_82559C50(ctx, base);
    return;
  }
  if (g_gl1_skip_slope_wall_clip) {
    ctx.r3.u64 = 0u;
    return;
  }
  __imp__sub_82559C50(ctx, base);
}

REX_HOOK_RAW(sub_82427020) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82427020(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_82427020(ctx, base);
    return;
  }
  const uint32_t side = ctx.r3.u32;
  const bool skip =
      doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
      doa4::doa2u_stages::g_active_stage_kind == 1u &&
      doa4::doa2u_stages::g_active_tier == 0u &&
      (doa4::doa2u_stages::g_gl1_on_cliff_slope || doa4::doa2u_stages::g_gl1_entering_slope_displacement) &&
      !doa4::doa2u_stages::g_gl1_pair_slope_throw &&
      side == (doa4::doa2u_stages::g_cliff_victim_side & 1u);
  if (skip) {
    g_gl1_skip_slope_wall_clip = true;
    __imp__sub_82427020(ctx, base);
    g_gl1_skip_slope_wall_clip = false;
    return;
  }
  __imp__sub_82427020(ctx, base);
}

// Hook stage_FindEdgeSegmentHit (0x825568A0): ONLY while fighter_TryStartPairedMoveFromTable (0x825005F8)
// is probing for a 0x21 slope throw on Frozen Peaks Upper (GL1):
// - GL1's natural cliff rim turns so sharply at its right-hand corner, where the snow slope ends, that DOA4's
//   +/-45 deg straight-stair cone (0x2000) drops throws aimed straight toward the cliff rim (and adjacent
//   0x10 side ledges can win sort_mode=2).
// - If the vanilla call returns != 0x21 (and NOT a solid 0x12 rock wall!), retry once with a 0x3200 (+/-70 deg)
//   forward cone and prefer any 0x21 hit in g_stage_EdgeHitLogRecords within the same vanilla radius.
REX_HOOK_RAW(sub_825568A0) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_825568A0(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_825568A0(ctx, base);
    return;
  }
  if (!g_gl1_in_slope_throw_probe) {
    __imp__sub_825568A0(ctx, base);
    return;
  }
  const uint32_t edge_obj = ctx.r3.u32;
  const uint32_t out_pos  = ctx.r4.u32;
  const uint32_t p3       = ctx.r5.u32;
  const uint32_t p4       = ctx.r6.u32;
  const float    radius   = doa4::doa2u_stages::LoadBeFloat(base, p3);
  const uint32_t orig_tol = doa4::doa2u_stages::LoadBe32(base, p3 + 0x10u);
  const uint32_t orig_ang = doa4::doa2u_stages::LoadBe32(base, p4 + 0x10u);

  __imp__sub_825568A0(ctx, base);
  const uint32_t first_mat = ctx.r3.u32;
  if (first_mat == 0x21u) {
    const uint32_t seg = doa4::doa2u_stages::LoadBe32(base, out_pos + 0x14u);
    if (seg != 0u) g_gl1_slope_win_edge_ang = doa4::doa2u_stages::LoadBe16(base, seg + 4u);
    return;
  }
  // Never override a solid 0x12 rock wall OR a sheer 0x16 vertical cliff blocking/defining the throw!
  if (first_mat == 0x12u || first_mat == 0x1Fu || first_mat == 0x16u) {
    return;
  }

  auto pick_logged_21 = [&]() -> bool {
    const uint32_t cnt = doa4::doa2u_stages::LoadBe32(base, 0x8310BA68u);
    int best_k = -1;
    float best_d = radius + 0.001f;
    for (uint32_t k = 0; k < cnt && k < 16u; ++k) {
      const uint32_t rec = 0x8310BA80u + k * 24u;
      const uint32_t seg = doa4::doa2u_stages::LoadBe32(base, rec + 0x14u);
      if (seg == 0u || base[seg + 11u] != 0x21u) continue;
      const float d = doa4::doa2u_stages::LoadBeFloat(base, rec);
      if (d >= 0.0f && d <= best_d) {
        best_d = d;
        best_k = static_cast<int>(k);
      }
    }
    if (best_k >= 0) {
      const uint32_t rec = 0x8310BA80u + static_cast<uint32_t>(best_k) * 24u;
      DOA4_RB_ANNOUNCE(base + out_pos, 24u);
      std::memcpy(base + out_pos, base + rec, 24u);
      DOA4_RB_ANNOUNCE(base + out_pos + 0x0Cu, 1u);
      base[out_pos + 0x0Cu] = 0u;
      DOA4_RB_ANNOUNCE(base + out_pos + 0x0Du, 1u);
      base[out_pos + 0x0Du] = 0u;
      const uint32_t seg = doa4::doa2u_stages::LoadBe32(base, rec + 0x14u);
      if (seg != 0u) g_gl1_slope_win_edge_ang = doa4::doa2u_stages::LoadBe16(base, seg + 4u);
      ctx.r3.u64 = 0x21u;
      return true;
    }
    return false;
  };

  if (pick_logged_21()) return;

  // Save original output in case widened retry also finds no 0x21 edge
  uint8_t saved_out[24];
  std::memcpy(saved_out, base + out_pos, 24u);

  // Retry with widened forward-hemisphere cone (0x3200 = +/-70 deg) for GL1's curved cliff corners
  if (orig_tol < 0x3200u) {
    doa4::doa2u_stages::StoreBe32(base, p3 + 0x10u, 0x3200u);
    doa4::doa2u_stages::StoreBe32(base, p4 + 0x10u, orig_ang);
    ctx.r3.u64 = edge_obj;
    ctx.r4.u64 = out_pos;
    ctx.r5.u64 = p3;
    ctx.r6.u64 = p4;
    __imp__sub_825568A0(ctx, base);
    doa4::doa2u_stages::StoreBe32(base, p3 + 0x10u, orig_tol);
    if (ctx.r3.u32 == 0x21u) {
      const uint32_t seg = doa4::doa2u_stages::LoadBe32(base, out_pos + 0x14u);
      if (seg != 0u) g_gl1_slope_win_edge_ang = doa4::doa2u_stages::LoadBe16(base, seg + 4u);
      return;
    }
    if (ctx.r3.u32 != 0x12u && ctx.r3.u32 != 0x1Fu && pick_logged_21()) {
      return;
    }
  }
  DOA4_RB_ANNOUNCE(base + out_pos, 24u);
  std::memcpy(base + out_pos, saved_out, 24u);
  ctx.r3.u64 = first_mat;
}

// Hook fighter_TryStartPairedMoveFromTable (0x825005F8):
// Enable GL1 curved-rim slope-throw probe assist, and when a 0x21 slope throw starts on the right-side
// cliff (x > +1.55m, e[61..71]), steer the pair's downhill slide angle smoothly toward obj[165]'s visible
// snowy mountainside so fighters slide onto the real snow slope instead of straight over the right chasm!
REX_HOOK_RAW(sub_825005F8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_825005F8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_825005F8(ctx, base);
    return;
  }
  const bool on_gl1 = doa4::doa2u_stages::IsCustomStageActiveInAqu(base) &&
                      doa4::doa2u_stages::g_active_stage_kind == 1u &&
                      doa4::doa2u_stages::g_active_tier == 0u;
  if (!on_gl1) {
    __imp__sub_825005F8(ctx, base);
    return;
  }
  const uint32_t side = ctx.r3.u32 & 1u;
  const uint32_t opp  = side ^ 1u;
  g_gl1_in_slope_throw_probe = true;
  g_gl1_slope_win_edge_ang = 0xFFFFu;
  __imp__sub_825005F8(ctx, base);
  g_gl1_in_slope_throw_probe = false;

  if (ctx.r3.u32 == 1u && g_gl1_slope_win_edge_ang != 0xFFFFu) {
    const uint32_t f_side = doa4::doa2u_stages::kFighterRecBaseAddr + side * doa4::doa2u_stages::kFighterRecStride;
    const uint32_t f_opp  = doa4::doa2u_stages::kFighterRecBaseAddr + opp  * doa4::doa2u_stages::kFighterRecStride;
    const float ox = doa4::doa2u_stages::LoadBeFloat(base, f_opp + 0u);
    const float oz = doa4::doa2u_stages::LoadBeFloat(base, f_opp + 8u);
    // On the right-hand cliff, obj[165]'s visible snowy mountainside ends at the rim's corner and drops into an
    // open ice chasm to the right. Match DOA4's own Kyoto/Seaside-Market slope-entry anchor (825005F8.c:173-194)
    // by anchoring the throw onto the main snowy mountainside crest at the exact same setback distance from
    // the rim, preserving forward (0x025d) vs back-to-cliff (0x025f) orientation so fighters slide 100%
    // grounded in deep snow instead of hovering over the right ice chasm!
    if (ox > 1.25f) {
      constexpr int32_t kSnowCrestAng = -0x0B6F;  // the crest edge's downhill normal
      constexpr float kNx = -0.2756f;
      constexpr float kNz =  0.9613f;
      const int32_t orig_edge_ang = static_cast<int16_t>(g_gl1_slope_win_edge_ang & 0xFFFFu);
      const float rim_z = doa4::doa2u_stages::Gl1CliffRimZ(ox);
      const float d_back = std::clamp(rim_z - oz, 0.55f, 2.75f);
      const float new_ox = -0.20f - kNx * d_back;
      const float new_oz =  7.26f - kNz * d_back;
      const int32_t delta = kSnowCrestAng - orig_edge_ang;
      const uint32_t cur_opp_ang  = doa4::doa2u_stages::LoadBe32(base, f_opp  + 0x10u);
      const uint32_t cur_side_ang = doa4::doa2u_stages::LoadBe32(base, f_side + 0x10u);
      const uint32_t new_opp_ang  = static_cast<uint32_t>((static_cast<int32_t>(cur_opp_ang)  + delta) & 0xFFFF);
      const uint32_t new_side_ang = static_cast<uint32_t>((static_cast<int32_t>(cur_side_ang) + delta) & 0xFFFF);
      doa4::doa2u_stages::StoreBeFloat(base, f_opp + 0u, new_ox);
      doa4::doa2u_stages::StoreBeFloat(base, f_opp + 8u, new_oz);
      doa4::doa2u_stages::StoreBe32(base, f_opp  + 0x10u, new_opp_ang);
      doa4::doa2u_stages::StoreBe32(base, f_side + 0x10u, new_side_ang);
      REXLOG_INFO("[doa4][DOA2U_STAGES] GL1 right-cliff 0x21 slope throw anchored to snow crest: opp=({:.2f},{:.2f})->({:.2f},{:.2f}) edge_ang={:#06x}->0xf491 (d_back={:.2f})",
                  ox, oz, new_ox, new_oz, g_gl1_slope_win_edge_ang, d_back);
    }
  }
}

// Hook fight_PlaceFightersAtStageStart (0x823E1B30): reset Frozen Peaks tier & destructible/beach round state on each new round.
REX_HOOK_RAW(sub_823E1B30) {
  doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera();
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823E1B30(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    doa4::doa2u_stages::g_in_stage_select = false;
    __imp__sub_823E1B30(ctx, base);
    return;
  }
  doa4::doa2u_stages::g_in_stage_select = false;
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base)) {
    doa4::doa2u_stages::ResetRoundStageState(base);
    if (doa4::doa2u_stages::g_active_stage_kind == 1u &&
        doa4::doa2u_stages::g_active_tier != doa4::doa2u_stages::g_selected_start_tier) {
      doa4::doa2u_stages::ActivateCustomTier(ctx, base, doa4::doa2u_stages::g_selected_start_tier);
    }
  }
  __imp__sub_823E1B30(ctx, base);
}

// GL2 crystal snow mound collars (obj[122..126] & broken stumps obj[75..79], tex 99) live in Queue 1 ObjGeo[1]
// (shader 0x20, blend=1, zwrite=0). Because Queue 2 ObjGeo[0] translucent ice floor overlays (obj[119]/146/150) draw
// after Queue 1, leaving zwrite=0 lets the distant ice floor and horizon bleed straight through the opaque upper half
// of the collar. Draw the opaque snow core (alpha >= 176) with alpha-test + zwrite=1 first, then restore the soft
// feathered blend pass for the outer skirt on the floor.
static bool DrawGl2CollarTwoPass(PPCContext& ctx, uint8_t* base, uint32_t mat) {
  using namespace doa4::doa2u_stages;
  if (g_active_stage_kind != 1u || g_active_tier != 1u) return false;
  if (LoadBe32(base, mat + 0x30u) != 0x20u) return false;
  const uint32_t orig_blend  = LoadBe32(base, mat + 0x50u);
  const uint32_t orig_atest  = LoadBe32(base, mat + 0x60u);
  const uint32_t orig_aref   = LoadBe32(base, mat + 0x64u);
  const uint32_t orig_zwrite = LoadBe32(base, mat + 0x68u);
  if (orig_blend != 1u || orig_atest != 0u || orig_zwrite != 0u) return false;

  const PPCContext saved = ctx;
  StoreBe32(base, mat + 0x50u, 0u);
  StoreBe32(base, mat + 0x60u, 1u);
  StoreBe32(base, mat + 0x64u, 0xB0u);
  StoreBe32(base, mat + 0x68u, 1u);
  __imp__sub_827830B0(ctx, base);
  ctx = saved;
  StoreBe32(base, mat + 0x50u, orig_blend);
  StoreBe32(base, mat + 0x60u, orig_atest);
  StoreBe32(base, mat + 0x64u, orig_aref);
  StoreBe32(base, mat + 0x68u, orig_zwrite);
  __imp__sub_827830B0(ctx, base);
  return true;
}

// Hook gfx_DrawMaterialObject (0x827830B0):
// 1) Handle mutually-exclusive destructibles, weather skies, & GL2 reflective ice floor (0xD2F8xxxx)
// 2) Bind & tier-filter dynamic VBUFs (0xD2F9xxxx: snow, glints, ocean, morph gulls, palms, coconuts, crabs, debris, waterfalls, footprints, reflections)
// 3) Filter dual-tier materials (0xD201xxxx = Tier 0 GL1, 0xD202xxxx = Tier 1 GL2) + hide shattered GL2 crystals
// 4) Smoothly fade DOA2U camera-occluder wall/pillar materials (0xD2TTaabb)
REX_HOOK_RAW(sub_827830B0) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_827830B0(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_827830B0(ctx, base);
    return;
  }
  const uint32_t mat = ctx.r3.u32;
  if (mat != 0u && doa4::doa2u_stages::IsCustomStageActiveInAqu(base)) {
    const uint32_t tag = doa4::doa2u_stages::LoadBe32(base, mat + 0x04u);
    if (doa4::doa2u_stages::g_in_gl2_mirror_pass) {
      if ((tag & doa4::doa2u_stages::kMatTagByteMask) != doa4::doa2u_stages::kMatTagByte) {
        ctx.r3.u64 = 0u;
        return;
      }
      using namespace doa4::doa2u_stages;
      if (tag == kMatGl2IceFloorTag || tag == kMatGl2PlanarReflTag || tag == kMatFlatNormalTag ||
          tag == kMatSnowTag || tag == kMatBreathTag || tag == kMatFootprintsTag ||
          tag == kMatFighterReflTag || tag == kMatGlSunFlareTag || tag == kMatGl2IceMotesTag ||
          tag == kMatGl2CSparksTag) {
        ctx.r3.u64 = 0u;
        return;
      }
    }
    if ((tag & doa4::doa2u_stages::kMatTagByteMask) == doa4::doa2u_stages::kMatTagByte) {
      using namespace doa4::doa2u_stages;

      // --- 0xD2F8xxxx: Stage toggles & destructibles ---
      if (tag == kMatGl1SnowmanTag) {
        if (g_active_tier != 0u || !g_gl1_snowman_present || g_gl1_snowman_broken) { ctx.r3.u64 = 0u; return; }
        __imp__sub_827830B0(ctx, base);
        return;
      }
      if (tag >= kMatGl2StumpBaseTag && tag < kMatGl2StumpBaseTag + 5u) {
        const uint32_t ci = tag - kMatGl2StumpBaseTag;
        if (g_active_tier != 1u || !g_gl2_crystal_broken[ci]) { ctx.r3.u64 = 0u; return; }
        if (!DrawGl2CollarTwoPass(ctx, base, mat)) __imp__sub_827830B0(ctx, base);
        return;
      }
      if (tag == kMatGl1BlizSkyTag) {
        if (g_active_tier != 0u || g_gl1_clear_weather) { ctx.r3.u64 = 0u; return; }
        __imp__sub_827830B0(ctx, base);
        return;
      }
      if (tag == kMatGl1ClearSkyTag) {
        if (g_active_tier != 0u || !g_gl1_clear_weather) { ctx.r3.u64 = 0u; return; }
        __imp__sub_827830B0(ctx, base);
        return;
      }
      if (tag == kMatGl2IceFloorTag) {
        if (g_active_tier != 1u) { ctx.r3.u64 = 0u; return; }
        __imp__sub_827830B0(ctx, base);
        return;
      }
      if (tag == kMatFlatNormalTag) {
        g_flat_normal_tex = LoadBe32(base, mat + 0xCCu);
        ctx.r3.u64 = 0u;
        return;
      }
      if (tag == kMatGl2PlanarReflTag) {
        g_gl2_refl_rt_tex = LoadBe32(base, mat + 0xCCu);
        if (g_active_tier != 1u || !g_gl2_refl_rt_valid || g_gl2_refl_rt_tex == 0u || g_flat_normal_tex == 0u) {
          ctx.r3.u64 = 0u;
          return;
        }
        const PPCContext saved = ctx;
        ctx.r1.u32 = (ctx.r1.u32 - 64u) & ~15u;
        ctx.r3.u64 = g_flat_normal_tex;
        ctx.r4.u64 = g_gl2_refl_rt_tex;
        ctx.f1.f64 = 0.30;  // ~DOA2U 0.275 ice floor reflection opacity
        ctx.f2.f64 = 0.0;
        ctx.f3.f64 = 0.0;
        __imp__sub_824511C0(ctx, base);  // gfx_BindScreenBlendPassConstants
        ctx = saved;
        const uint32_t orig_vs_sel = LoadBe32(base, 0x8357B344u);
        const uint32_t orig_ps_sel = LoadBe32(base, 0x8357B348u);
        StoreBe32(base, 0x8357B344u, 0u);
        StoreBe32(base, 0x8357B348u, 0u);
        __imp__sub_827830B0(ctx, base);
        StoreBe32(base, 0x8357B344u, orig_vs_sel);
        StoreBe32(base, 0x8357B348u, orig_ps_sel);
        return;
      }

      // --- 0xD2F9xxxx: Dynamic VBUFs & caustic texture stubs ---
      if ((tag & 0xFFFF0000u) == 0xD2F90000u) {
        if (tag >= kMatSeaCaustSeq1Base && tag < kMatSeaCaustSeq1Base + 32u) {
          g_sea_caustic1_tex[tag - kMatSeaCaustSeq1Base] = LoadBe32(base, mat + 0xCCu);
          ctx.r3.u64 = 0u;
          return;
        }
        if (tag >= kMatSeaCaustSeq2Base && tag < kMatSeaCaustSeq2Base + 31u) {
          g_sea_caustic2_tex[tag - kMatSeaCaustSeq2Base] = LoadBe32(base, mat + 0xCCu);
          ctx.r3.u64 = 0u;
          return;
        }
        if (tag == kMatFootprintsTag || tag == kMatGl1SnowFloorTag || tag == kMatGl1RabbitTag ||
            tag == kMatSnowChunksTag || tag == kMatSnowHatTag) {
          if (g_active_tier != 0u) { ctx.r3.u64 = 0u; return; }
        } else if (tag == kMatFighterReflTag) {
          if (g_active_stage_kind == 1u && g_active_tier != 1u) { ctx.r3.u64 = 0u; return; }
        } else if (tag == kMatIceShardsTag || tag == kMatWaterfallTag) {
          if (g_active_tier != 1u) { ctx.r3.u64 = 0u; return; }
        }
        // Bind BEFORE PublishDynamicVbuf so any first-bind vertex cleanup/parking happens before snapshotting.
        // If a template-instanced VBUF was somehow not pre-bound before UpdateDynamicParticles ran this frame,
        // skip drawing its unpositioned raw (0,0,0) template mesh for this call.
        if (BindDynamicMaterial(base, mat)) {
          ctx.r3.u64 = 0u;
          return;
        }
        PublishDynamicVbuf(base, mat);
        // Swap DOA2U's exact 30 Hz caustic flipbook textures on Aquarium seafloor, water dome & big swimmers!
        if (tag == kMatSeaCausticsTag || (tag >= kMatSeaCaust0Tag && tag <= kMatSeaCaust3Tag)) {
          const uint32_t tex_ptr = g_sea_caustic1_tex[(g_particle_frame >> 1) & 31u];
          if (tex_ptr != 0u) {
            StoreBe32(base, mat + 0xCCu, tex_ptr);
          }
        } else if (tag == kMatSeaWaterDomeTag) {
          const uint32_t tex_ptr = g_sea_caustic2_tex[(g_particle_frame >> 1) % 31u];
          if (tex_ptr != 0u) {
            StoreBe32(base, mat + 0xCCu, tex_ptr);
          }
        }
        __imp__sub_827830B0(ctx, base);
        return;
      }

      const uint32_t mat_tier = (tag >> 16) & 0xFFu;
      if (mat_tier == 1u && g_active_tier != 0u) {
        ctx.r3.u64 = 0u;
        return;
      }
      if (mat_tier == 2u && g_active_tier != 1u) {
        ctx.r3.u64 = 0u;
        return;
      }
      // Hide intact GL2 crystal (obj[122..126]) AND its 3D planar mirror reflection once shattered!
      if (mat_tier == 2u) {
        const uint32_t ga = (tag >> 8) & 0xFFu;
        if (ga >= 11u && ga <= 15u && g_gl2_crystal_broken[ga - 11u]) {
          ctx.r3.u64 = 0u;
          return;
        }
      }

      if (doa4::doa2u_stages::g_fade_active && !doa4::doa2u_stages::g_fade_groups.empty()) {
        const uint32_t ga = (tag >> 8) & 0xFFu;
        const uint32_t gb = tag & 0xFFu;
        if (ga != 0u) {
          float a = 1.0f;
          const auto& groups = doa4::doa2u_stages::g_fade_groups;
          if (ga >= 1u && ga <= groups.size()) {
            a = std::min(a, groups[ga - 1u].alpha);
          }
          if (gb >= 1u && gb <= groups.size()) {
            a = std::min(a, groups[gb - 1u].alpha);
          }
          if (a <= 0.04f) {
            ctx.r3.u64 = 0u;
            return;
          }
          if (a < 0.99f) {
            const uint32_t orig_blend  = doa4::doa2u_stages::LoadBe32(base, mat + 0x50u);
            const uint32_t orig_src    = doa4::doa2u_stages::LoadBe32(base, mat + 0x54u);
            const uint32_t orig_dst    = doa4::doa2u_stages::LoadBe32(base, mat + 0x58u);
            const uint32_t orig_atest  = doa4::doa2u_stages::LoadBe32(base, mat + 0x60u);
            const uint32_t orig_zwrite = doa4::doa2u_stages::LoadBe32(base, mat + 0x68u);
            if (orig_blend != 0u && orig_atest == 0u) {
              if (a < 0.85f) {
                ctx.r3.u64 = 0u;
                return;
              }
            } else {
              doa4::doa2u_stages::StoreBe32(base, mat + 0x50u, 1u);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x54u, 1u);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x58u, 13u);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x68u, 0u);
              doa4::doa2u_stages::g_mat_fade_alpha = static_cast<uint32_t>(std::clamp(a * 255.0f, 1.0f, 254.0f));
              __imp__sub_827830B0(ctx, base);
              doa4::doa2u_stages::g_mat_fade_alpha = 255u;
              doa4::doa2u_stages::StoreBe32(base, mat + 0x50u, orig_blend);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x54u, orig_src);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x58u, orig_dst);
              doa4::doa2u_stages::StoreBe32(base, mat + 0x68u, orig_zwrite);
              return;
            }
          }
        }
      }
      if (mat_tier == 2u && DrawGl2CollarTwoPass(ctx, base, mat)) {
        return;
      }
    }
  }
  __imp__sub_827830B0(ctx, base);
}

// Hook gfx_ApplyMaterialBlend (0x827835F8): modulate alpha byte r4 when fading an occluder material.
REX_HOOK_RAW(sub_827835F8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_827835F8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_827835F8(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::g_mat_fade_alpha < 255u) {
    ctx.r4.u64 = (ctx.r4.u32 * doa4::doa2u_stages::g_mat_fade_alpha) / 255u;
  }
  __imp__sub_827835F8(ctx, base);
}

// Hook stage_QueryFootstepSurfaceSfx (0x82567D78): AQU's stock vtable[+0x120] (sub_82580348) hardcodes
// 15 (Tatami mat) without reading the floor triangle material byte. For DOA2U custom stages, query
// StageEdgeWorld::GetMaterialAtXZ (0x82553F30) and return DOA4's exact native surface sound class:
//   mat 3 / 12 -> 7  (shallow water splash SFX for running, sliding, and body-slams on New Zack Island!)
//   mat 8      -> 6  (beach sand / soft snow crunch SFX)
//   mat 13     -> 13 (ice cavern / wet stone SFX)
REX_HOOK_RAW(sub_82567D78) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82567D78(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_82567D78(ctx, base);
    return;
  }
  if (doa4::doa2u_stages::IsCustomStageActiveInAqu(base)) {
    const uint32_t pos_ptr = ctx.r3.u32;
    if (pos_ptr != 0u) {
      const float px = doa4::doa2u_stages::LoadBeFloat(base, pos_ptr + 0u);
      const float pz = doa4::doa2u_stages::LoadBeFloat(base, pos_ptr + 8u);
      const PPCContext saved = ctx;
      ctx.r1.u32 -= 0x40u;
      ctx.r3.u64 = 0x82E76500u;  // kFloorObj (StageEdgeWorld)
      ctx.f1.f64 = static_cast<double>(px);
      ctx.f2.f64 = static_cast<double>(pz);
      ctx.f3.f64 = 0.1;
      __imp__sub_82553F30(ctx, base);
      const uint32_t mat_id = ctx.r3.u32 & 0x7Fu;
      ctx = saved;
      uint32_t sfx_class = 0u;
      if (mat_id == 3u || mat_id == 12u) {
        sfx_class = 7u;   // DOA4 native water splash SFX (MK2 stream / DS jungle / SAF water)
        const float py = doa4::doa2u_stages::LoadBeFloat(base, pos_ptr + 4u);
        doa4::doa2u_stages::SpawnWaterSplash(px, py, pz, (ctx.r4.u32 != 0u) ? 1.35f : 0.78f);
      } else if (mat_id == 8u) {
        sfx_class = 6u;   // DOA4 native sand / soft snow SFX
      } else if (mat_id == 6u) {
        sfx_class = 11u;  // grass
      } else if (mat_id == 13u) {
        sfx_class = 13u;  // ice / wet rock
      }
      static uint32_t s_logged_mask = 0u;
      if (sfx_class < 32u && (s_logged_mask & (1u << sfx_class)) == 0u) {
        s_logged_mask |= (1u << sfx_class);
        REXLOG_INFO("[doa4][DOA2U_STAGES] Footstep/impact surface SFX class={} (mat={} at x={:.2f}, z={:.2f})",
                    sfx_class, mat_id, px, pz);
      }
      ctx.r3.u64 = sfx_class;
      return;
    }
  }
  __imp__sub_82567D78(ctx, base);
}

// Once a frame, before the scene's own work: the gate's closing puts Tatami back here at the latest. At the title and in
// the online menus no fight of ours can go on; the title shows replays, which may be fought on Tatami.
REX_HOOK_RAW(sub_82403200) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82403200(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::GateOpen(base)) {
    __imp__sub_82403200(ctx, base);
    return;
  }
  static uint8_t s_scene = 0xFFu;
  static bool s_kept_in_lobby = false;
  const uint8_t scene = base[doa4::doa2u_stages::kSceneStateAddr];
  if (scene != s_scene && scene != 4u) {
    doa4::doa2u_stages::StopAmbientLoopSfx();
    doa4::doa2u_stages::LeaveStageSfx();
  }
  const bool keep_in_lobby = doa4::doa2u_stages::ShouldKeepCustomStageInLobby(
      scene, doa4::doa2u_stages::InOnlineRoom(),
      doa4::doa2u_stages::IsDoa2uMatchStageId(base[doa4::doa2u_stages::kRoomMatchStageAddr] & 0x7Fu),
      doa4::doa2u_stages::LoadBe32(base, doa4::doa2u_stages::kLobbyWatchOnAddr) != 0u,
      base[doa4::doa2u_stages::kNetRecordReceivingAddr] != 0u,
      doa4::doa2u_stages::LoadBe32(base, doa4::doa2u_stages::kSpectatorStreamAddr));
  if ((scene != s_scene && scene == 1u) ||
      (scene == 2u && !keep_in_lobby && (scene != s_scene || s_kept_in_lobby))) {
    doa4::doa2u_stages::RestoreTatami(base);
  }
  s_kept_in_lobby = (scene == 2u && keep_in_lobby);
  s_scene = scene;
  __imp__sub_82403200(ctx, base);
}

REX_HOOK_RAW(sub_82401268) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82401268(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_82401268(ctx, base);
    return;
  }
  if (ctx.r3.u32 < 0x100u && doa4::doa2u_stages::IsDoa2uMatchStageId(static_cast<uint8_t>(ctx.r3.u32))) {
    ctx.r3.u64 = doa4::doa2u_stages::g_aqu_stage_id;
  }
  __imp__sub_82401268(ctx, base);
}

REX_HOOK_RAW(sub_82401300) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_82401300(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_82401300(ctx, base);
    return;
  }
  if (ctx.r3.u32 < 0x100u && doa4::doa2u_stages::IsDoa2uMatchStageId(static_cast<uint8_t>(ctx.r3.u32))) {
    ctx.r3.u64 = doa4::doa2u_stages::g_aqu_stage_id;
  }
  __imp__sub_82401300(ctx, base);
}

// A replay names its stage by number and asks for it by number, past the search that knows our files: whatever it names,
// Tatami is Tatami before it starts. For an online spectator joining a DOA2U match, activate that virtual stage into Tatami.
REX_HOOK_RAW(sub_823EF9C0) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823EF9C0(ctx, base);
    return;
  }
  {
    using namespace doa4::doa2u_stages;
    const uint8_t room_stage = InOnlineRoom() ? (base[kRoomMatchStageAddr] & 0x7Fu) : uint8_t(0xFFu);
    if (IsDoa2uMatchStageId(room_stage) && StagesAllowedNow(base) &&
        ActivateVirtualStageFiles(base, room_stage, false)) {
      g_in_stage_select = false;
      g_spectator_sync.Reset();
      g_active_virtual_stage_id = room_stage;
      g_active_tier = g_selected_start_tier;
      for (uint32_t slot = 0u; slot < 2u; ++slot) {
        if (base[kStageIdTableAddr + slot] == room_stage) {
          DOA4_RB_ANNOUNCE(base + kStageIdTableAddr + slot, 1u);
          base[kStageIdTableAddr + slot] = g_aqu_stage_id;
        }
      }
      REXLOG_INFO("[doa4][DOA2U_STAGES] Online spectator join: virtual stage {:#04x} -> Tatami {:#04x}",
                  unsigned(room_stage), unsigned(g_aqu_stage_id));
    } else {
      RestoreTatami(base);
      const uint32_t header = LoadBe32(base, kReplayHeaderAddr);
      const uint32_t files = g_swap.FilesAt(g_aqu_stage_id);
      const uint8_t* const a = base + kStageSlotsAddr;
      const uint8_t* const b = a + 12u;
      REXLOG_INFO("[doa4][DOA2U_STAGES] Replay starts: stage {:#04x}, Tatami's files tpr={} dat={} (its own: {} {}), "
                  "slot 0 state={:#04x} asked={:#04x} loaded={:#04x}, slot 1 state={:#04x} asked={:#04x} loaded={:#04x}",
                  header != 0u && IsGuestRwMapped(header + 0x24Fu, 1u) ? unsigned(base[header + 0x24Fu]) : 0xFFu,
                  LoadBe16(base, files), LoadBe16(base, files + 2u), g_swap.tpr, g_swap.dat, unsigned(a[0]), unsigned(a[2]),
                  unsigned(a[3]), unsigned(b[0]), unsigned(b[2]), unsigned(b[3]));
    }
  }
  __imp__sub_823EF9C0(ctx, base);
}

// The menu after a fight offers no replay of a fight on one of our stages (WithoutReplayOffer says why). What counts is
// the stage that is loaded, not the one that would be loaded next.
REX_HOOK_RAW(sub_823F74C8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823F74C8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_823F74C8(ctx, base);
    return;
  }
  using namespace doa4::doa2u_stages;
  const bool ours = g_swap.OurStageLoaded(base, IsGuestRwMapped);
  const uint8_t slot = base[kCurSlotAddr];
  const uint8_t stage = slot < 2u ? base[kStageIdTableAddr + slot] : uint8_t(0xFFu);
  const ReplayOffer offer = WithoutReplayOffer(base, kReplayRuleAddr, ours, [&] { __imp__sub_823F74C8(ctx, base); });
  if (g_replay_line_due) {
    g_replay_line_due = false;
    REXLOG_INFO("[doa4][DOA2U_STAGES] After the fight: stage {:#04x} loaded, ours={}, replay rule before={} during={} after={}",
                unsigned(stage), ours, unsigned(offer.before), unsigned(offer.during), unsigned(offer.after));
  }
  static bool s_told = false;
  if (offer.changed_by_game && !s_told) {
    s_told = true;
    REXLOG_WARN("[doa4][DOA2U_STAGES] After the fight: the game changed the replay rule itself, to {}; it is left so",
                unsigned(offer.after));
  }
}

// Spectator packet unpacker (fight_ApplyRecordRingEntry, 0x823EAF18): decode the 7-byte DOA2U sync trailer
// before retail resolves ground heights so White Storm GL1 <-> GL2 tier switches, slope/landing cameras,
// weather, destructible snowman/crystals, mid-match joins, and per-round resets stay 100% synced.
REX_HOOK_RAW(sub_823EAF18) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823EAF18(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_823EAF18(ctx, base);
    return;
  }
  using namespace doa4::doa2u_stages;
  const uint8_t pre_last_phase = base[kNetRecordLastPhaseAddr];
  bool synced_this_frame = false;

  if (IsCustomStageActiveInAqu(base) &&
      base[kNetRecordReceivingAddr] != 0u &&
      base[kPauseHoldAddr] == 0u &&
      LoadBe32(base, kSpectatorStreamAddr + 0u) == 5u) {
    const uint32_t cur_chunk = LoadBe32(base, kSpectatorStreamAddr + 4u);
    const uint32_t ring_idx = LoadBe32(base, kSpectatorStreamAddr + 12u);
    const uint32_t slot_state = LoadBe32(base, kSpectatorStreamAddr + 2420u + (cur_chunk & 3u) * 4u);
    if (slot_state == 2u && ring_idx < 24u) {
      const uint32_t rec_addr = kSpectatorRecordRingAddr + ring_idx * 100u;
      SpectatorSyncState pkt{};
      if (UnpackSpectatorSyncTrailer(base + rec_addr + kSpectatorSyncOffset, &pkt) &&
          pkt.stage_kind != 0u && pkt.stage_kind == g_active_stage_kind) {
        synced_this_frame = true;
        const SpectatorSyncDecision d = g_spectator_sync.Step(
            pkt, g_active_tier, g_gl1_clear_weather, g_gl1_snowman_broken, g_gl2_crystal_broken);

        if (d.reset_round) {
          ResetRoundStageState(base, /*for_spectator=*/true);
        }

        const bool start_or_weather_changed =
            (g_active_stage_kind == 1u) &&
            (d.update_weather || g_selected_start_tier != pkt.selected_start_tier);
        g_selected_start_tier = pkt.selected_start_tier;
        g_gl1_clear_weather = pkt.gl1_clear_weather;
        if (g_active_stage_kind == 1u) {
          g_fp_select_mode = (g_selected_start_tier != 0u) ? 2u : (g_gl1_clear_weather ? 1u : 0u);
        }

        if (d.switch_tier) {
          ActivateCustomTier(ctx, base, d.target_tier);
          SnapCamerasForTierSwitch(base);
          g_gl1_slope_cam_inited = false;
          g_gl2_landing_burst_done = false;
          g_prev_fade_valid = false;
          REXLOG_INFO("[doa4][DOA2U_STAGES] Online spectator synced tier -> {} (weather={}, round_gen={})",
                      unsigned(d.target_tier), g_gl1_clear_weather ? "clear" : "blizzard", unsigned(pkt.round_gen));
        } else if (start_or_weather_changed) {
          UpdateAquEnvironment(base);
        }

        // Sync White Storm slope / landing camera state
        g_gl1_on_cliff_slope = pkt.on_cliff_slope;
        g_gl1_pair_slope_throw = pkt.pair_slope_throw;
        g_cliff_victim_side = pkt.cliff_victim_side;
        g_gl1_slope_cam_side = pkt.slope_cam_side_pos ? 1.0f : -1.0f;
        g_gl2_landing_cam_frames = pkt.gl2_landing_cam_frames;
        if (d.entered_slope) {
          g_gl1_slope_frames = 0u;
          g_gl1_slope_cam_blend = 0.0f;
          g_gl1_slope_cam_inited = false;
          SetGl1CliffRimWallsEnabled(base, false);
        } else if (d.exited_slope) {
          SetGl1CliffRimWallsEnabled(base, true);
        }

        // Sync White Storm destructibles (snowman & 5 GL2 ice crystals)
        if (g_active_stage_kind == 1u) {
          if (g_gl1_snowman_present != pkt.snowman_present) {
            g_gl1_snowman_present = pkt.snowman_present;
            SetPropWallEnabled(base, g_walls.snowman, g_gl1_snowman_present && !pkt.snowman_broken);
          }
          if (d.newly_broken_snowman) {
            g_gl1_snowman_present = true;
            TriggerGl1SnowmanShatter(base, 0.71f, 3.83f, 0.0f, 0.0f, 0.12f);
          } else if (g_gl1_snowman_broken != pkt.snowman_broken) {
            g_gl1_snowman_broken = pkt.snowman_broken;
            SetPropWallEnabled(base, g_walls.snowman, g_gl1_snowman_present && !g_gl1_snowman_broken);
          }
          for (uint32_t ci = 0u; ci < 5u; ++ci) {
            if ((d.newly_broken_crystals_mask & (1u << ci)) != 0u && g_tables.frozen_peaks != nullptr) {
              const auto& cr = g_tables.frozen_peaks->crystals[ci];
              TriggerGl2CrystalShatter(base, ci, cr.x, cr.z, cr.x, cr.z - 0.5f, 0.0f, 0.0f);
            } else if (g_gl2_crystal_broken[ci] != pkt.crystal_broken[ci]) {
              g_gl2_crystal_broken[ci] = pkt.crystal_broken[ci];
              SetPropWallEnabled(base, g_walls.crystals[ci], !g_gl2_crystal_broken[ci]);
            }
          }
        }
      }
    }
  }

  __imp__sub_823EAF18(ctx, base);

  if (ctx.r3.u32 != 0u) {
    const uint8_t post_phase = base[kReceivedPhaseAddr];
    if (post_phase != 0u) {
      g_in_stage_select = false;
    }
    // Legacy fallback when watching an unpatched host without the DOA2U sync trailer:
    // detect round transitions cleanly so round props/floor/tier reset on new rounds.
    if (!synced_this_frame && !g_spectator_sync.Active() &&
        pre_last_phase != 1u && post_phase == 1u && IsCustomStageActiveInAqu(base)) {
      ResetRoundStageState(base, /*for_spectator=*/true);
      if (g_active_stage_kind == 1u && g_active_tier != g_selected_start_tier) {
        ActivateCustomTier(ctx, base, g_selected_start_tier);
        SnapCamerasForTierSwitch(base);
      }
    }
  }
}

// KO Replay frame recorder (replay_FillEntryHeader, 0x823F94F8): stamp unused bits 12..15 of header0
// with White Storm's active tier, slope state, and weather so KO replays across GL1 <-> GL2 match cleanly.
REX_HOOK_RAW(sub_823F94F8) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823F94F8(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_823F94F8(ctx, base);
    return;
  }
  __imp__sub_823F94F8(ctx, base);
  using namespace doa4::doa2u_stages;
  if (!IsCustomStageActiveInAqu(base) || g_active_stage_kind != 1u) {
    return;
  }
  const uint32_t entry = LoadBe32(base, kReplayRecordEntryAddr);
  if (entry != 0u && IsGuestRwMapped(entry, 2u)) {
    const uint16_t h0 = LoadBe16(base, entry);
    StoreBe16(base, entry, EncodeReplayHeader0Doa2u(h0, g_active_tier, g_gl1_on_cliff_slope, g_gl1_clear_weather));
  }
}

// KO Replay header playback (replay_ApplyPlaybackHeaderFlags, 0x823F9610): restore White Storm's
// recorded tier, slope state, and weather per replay frame and signal scene break across GL1 <-> GL2.
REX_HOOK_RAW(sub_823F9610) {
  if (doa4::doa2u_stages::NoStages()) {
    __imp__sub_823F9610(ctx, base);
    return;
  }
  if (!doa4::doa2u_stages::StagesAllowedNow(base)) {
    __imp__sub_823F9610(ctx, base);
    return;
  }
  __imp__sub_823F9610(ctx, base);
  using namespace doa4::doa2u_stages;
  if (!IsCustomStageActiveInAqu(base) || g_active_stage_kind != 1u) {
    return;
  }
  if (LoadBe32(base, kReplayFrameCountAddr) == 0u) return;
  const uint32_t pb = LoadBe32(base, kReplayPlaybackEntryAddr);
  if (pb == 0u || !IsGuestRwMapped(pb, 2u)) return;
  ReplayHeader0Doa2u dec{};
  if (!DecodeReplayHeader0Doa2u(LoadBe16(base, pb), &dec)) return;

  const bool weather_changed = (g_gl1_clear_weather != dec.clear_weather);
  g_gl1_clear_weather = dec.clear_weather;
  g_gl1_on_cliff_slope = dec.on_slope;
  if (dec.tier != g_active_tier) {
    ActivateCustomTier(ctx, base, dec.tier);
    SnapCamerasForTierSwitch(base);
    g_gl1_slope_cam_inited = false;
    g_prev_fade_valid = false;
    ctx.r3.u64 = 0u;  // cross-tier replay boundary: do not interpolate poses across GL1 <-> GL2
  } else if (weather_changed) {
    UpdateAquEnvironment(base);
  }
  const uint32_t bl = LoadBe32(base, kReplayBlendEntryAddr);
  if (bl != 0u && IsGuestRwMapped(bl, 2u)) {
    ReplayHeader0Doa2u bdec{};
    if (DecodeReplayHeader0Doa2u(LoadBe16(base, bl), &bdec) && bdec.tier != dec.tier) {
      ctx.r3.u64 = 0u;
    }
  }
}

namespace doa4::doa2u_stages {

RollbackSnap SnapshotRollbackState() {
  if (NoStages() || !g_swap.valid || (!IsDoa2uMatchStageId(g_active_virtual_stage_id) && g_active_stage_kind == 0u)) {
    return RollbackSnap{};
  }
  RollbackSnap s{};
  s.active = true;
  s.active_virtual_stage_id = g_active_virtual_stage_id;
  s.active_stage_kind = g_active_stage_kind;
  s.active_tier = g_active_tier;
  s.selected_start_tier = g_selected_start_tier;
  s.gl1_clear_weather = g_gl1_clear_weather;
  s.gl1_snowman_present = g_gl1_snowman_present;
  s.gl1_snowman_broken = g_gl1_snowman_broken;
  s.gl2_crystal_broken = g_gl2_crystal_broken;
  s.active_dat_ptr = g_active_dat_ptr;
  s.round_active_frames = g_round_active_frames;
  s.online_round_counter = g_online_round_counter;
  s.cliff_transition_in_progress = g_cliff_transition_in_progress;
  s.gl1_entering_slope_displacement = g_gl1_entering_slope_displacement;
  s.gl1_on_cliff_slope = g_gl1_on_cliff_slope;
  s.gl1_pair_slope_throw = g_gl1_pair_slope_throw;
  s.cliff_victim_side = g_cliff_victim_side;
  s.gl1_cliff_tumble_frames = g_gl1_cliff_tumble_frames;
  s.gl1_slope_frames = g_gl1_slope_frames;
  s.gl1_slope_prev_vy = g_gl1_slope_prev_vy;
  s.gl1_slope_prev_edge_state = g_gl1_slope_prev_edge_state;
  s.gl1_slope_win_edge_ang = g_gl1_slope_win_edge_ang;
  s.gl2_landing_cam_frames = g_gl2_landing_cam_frames;
  s.gl2_landing_burst_done = g_gl2_landing_burst_done;
  for (size_t p = 0; p < 2u; ++p) {
    s.fighter_track[p].valid = g_fighter_track[p].valid;
    s.fighter_track[p].prev_x = g_fighter_track[p].prev_x;
    s.fighter_track[p].prev_y = g_fighter_track[p].prev_y;
    s.fighter_track[p].prev_z = g_fighter_track[p].prev_z;
    s.fighter_track[p].prev_life = g_fighter_track[p].prev_life;
    s.fighter_track[p].hit_grace_frames = g_fighter_track[p].hit_grace_frames;
  }
  s.walls_snowman_off = g_walls.snowman.off;
  for (size_t ci = 0; ci < 5u; ++ci) s.walls_crystal_off[ci] = g_walls.crystals[ci].off;
  s.walls_rim_off = g_walls.rim_off;
  s.slope_held = g_swap.slope_held;
  s.own_slope[0] = g_swap.own_slope[0];
  s.own_slope[1] = g_swap.own_slope[1];
  s.gl_rng_state = g_gl_rng_state;
  return s;
}

uint8_t ActiveTierForRollback() { return g_active_tier; }

void RestoreRollbackHostState(const RollbackSnap& snap) {
  if (!snap.active) return;
  g_active_virtual_stage_id = snap.active_virtual_stage_id;
  const uint32_t stage_kind = snap.active_stage_kind;
  g_active_stage_kind = g_tables.Has(stage_kind) ? static_cast<uint8_t>(stage_kind) : uint8_t(0);
  g_active_tier = snap.active_tier;
  g_selected_start_tier = snap.selected_start_tier;
  g_gl1_clear_weather = snap.gl1_clear_weather;
  if (g_active_stage_kind == 1u) {
    g_fp_select_mode = (snap.selected_start_tier != 0u) ? 2u : (snap.gl1_clear_weather ? 1u : 0u);
  }
  g_gl1_snowman_present = snap.gl1_snowman_present;
  g_gl1_snowman_broken = snap.gl1_snowman_broken;
  g_gl2_crystal_broken = snap.gl2_crystal_broken;
  g_active_dat_ptr = snap.active_dat_ptr;
  g_round_active_frames = snap.round_active_frames;
  g_online_round_counter = snap.online_round_counter;
  g_cliff_transition_in_progress = snap.cliff_transition_in_progress;
  g_gl1_entering_slope_displacement = snap.gl1_entering_slope_displacement;
  g_gl1_on_cliff_slope = snap.gl1_on_cliff_slope;
  g_gl1_pair_slope_throw = snap.gl1_pair_slope_throw;
  g_cliff_victim_side = snap.cliff_victim_side;
  g_gl1_cliff_tumble_frames = snap.gl1_cliff_tumble_frames;
  g_gl1_slope_frames = snap.gl1_slope_frames;
  g_gl1_slope_prev_vy = snap.gl1_slope_prev_vy;
  g_gl1_slope_prev_edge_state = snap.gl1_slope_prev_edge_state;
  g_gl1_slope_win_edge_ang = snap.gl1_slope_win_edge_ang;
  g_gl2_landing_cam_frames = snap.gl2_landing_cam_frames;
  g_gl2_landing_burst_done = snap.gl2_landing_burst_done;
  for (size_t p = 0; p < 2u; ++p) {
    g_fighter_track[p].valid = snap.fighter_track[p].valid;
    g_fighter_track[p].prev_x = snap.fighter_track[p].prev_x;
    g_fighter_track[p].prev_y = snap.fighter_track[p].prev_y;
    g_fighter_track[p].prev_z = snap.fighter_track[p].prev_z;
    g_fighter_track[p].prev_life = snap.fighter_track[p].prev_life;
    g_fighter_track[p].hit_grace_frames = snap.fighter_track[p].hit_grace_frames;
  }
  g_swap.slope_held = snap.slope_held;
  g_swap.own_slope[0] = snap.own_slope[0];
  g_swap.own_slope[1] = snap.own_slope[1];
  g_gl_rng_state = snap.gl_rng_state;
}

void SyncRestoredGuestStage(PPCContext& ctx, uint8_t* base, uint8_t pre_load_tier, const RollbackSnap& snap) {
  if (!snap.active || base == nullptr || NoStages() || !g_swap.valid) return;
  // Review Focus #4: if rollback crossed the Frozen Peaks GL1 <-> GL2 cliff drop boundary,
  // reinstall Floor, StageEdgeWorld, and wall snapshots for snap.active_tier before wall sync.
  if (pre_load_tier != snap.active_tier && snap.active_dat_ptr != 0u && IsGuestRwMapped(snap.active_dat_ptr, 0x40u) &&
      LoadBe32(base, snap.active_dat_ptr + 0x04u) == guards::kD2ucMagic) {
    const uint32_t tier1_off = LoadBe32(base, snap.active_dat_ptr + 0x34u);
    const uint32_t block_ptr = (snap.active_tier == 1u && tier1_off != 0u) ? (snap.active_dat_ptr + tier1_off) : snap.active_dat_ptr;
    InstallD2ucCollisionBlock(ctx, base, block_ptr);
  }
  g_walls.SyncFromSnap(base, snap, IsGuestRwMapped);
  // Re-sync image .data tables (0x82C2A6F8 / 0x82C44660 / 0x82C47498 / 0x82C43E68) outside rb_data_owners.inc.
  SetAquCliffVtable(ctx, base, snap.active_stage_kind == 1u && snap.active_tier == 0u);
  UpdateAquEnvironment(base);
}

}  // namespace doa4::doa2u_stages
