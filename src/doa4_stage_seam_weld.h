// In-place mirrored X=0 HEND3N normal seam weld for DOA4 retail stage XPR2 resource packs.
//
// Several retail DOA4 stage meshes (notably Savannah Safari's giraffe, zebra, bird, baby gazelle,
// elephant, and wildebeest, Experimental Playground's dinosaurs, Tritower Heliport's helicopter,
// and rounded symmetrical props on other stages) were authored by mirroring one half across X = 0
// without averaging the HEND3N vertex normals along the centerline seam. Left and right vertices
// at X = 0 share identical positions and UVs, but carry mirrored normals (+nx, ny, nz) vs
// (-nx, ny, nz), producing a harsh vertical lighting crease down the middle of the mesh.
//
// Welding these normals in-place in the raw big-endian XPR2 VBUF data right before the stage pack
// is parsed by sub_8277EFC8 eliminates the seam without modifying disk assets or simulation state.
// Thin double-sided sheets (where |n_a + n_b| < 0.4, e.g. wildebeest mane and stage_TC fins) and
// UV seam boundaries are explicitly preserved.
//
// Pure C++ (no SDK dependency) so it can be unit-tested standalone on the host.

#pragma once

#include <cstddef>
#include <cstdint>

namespace doa4::stage_seam_weld {

struct Vec3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
};

struct WeldStats {
  uint32_t vbufs_scanned = 0;
  uint32_t vbufs_welded = 0;
  uint32_t groups_welded = 0;
  uint32_t vertices_welded = 0;
};

// Stage slot table constants (verified in sub_82401390 / sub_82404E20).
inline constexpr uint32_t kStageSlotCount = 2u;
inline constexpr uint32_t kStageSlotObjTableAddr = 0x830ADCE0u;  // stride 12: (&DAT_830adce0)[slot * 3]
inline constexpr uint32_t kStageSlotObjStride = 12u;
inline constexpr uint32_t kStageModelPackTableAddr = 0x83035E50u;  // stride 20: g_stage_SlotHeaps[slot].modelPackFile
inline constexpr uint32_t kStageModelPackStride = 20u;
inline constexpr uint32_t kStageModelPackMaxBytes = 0x2A80000u;  // 42.5 MiB physical arena per stage slot

// Xbox 360 D3DDECLTYPE_HEND3N (11-bit X, 11-bit Y, 10-bit Z signed normalized).
Vec3 DecodeHend3n(uint32_t packed);
uint32_t EncodeHend3n(float x, float y, float z);

// Welds mirrored X=0 HEND3N normal seams in-place within a raw big-endian XPR2 stage buffer.
// Safe on truncated/malformed input (never throws, never reads or writes out of bounds).
// Idempotent: a second pass on the same buffer welds 0 vertices.
WeldStats WeldStageXpr2InPlace(uint8_t* xpr2_bytes, size_t max_bytes);

}  // namespace doa4::stage_seam_weld
