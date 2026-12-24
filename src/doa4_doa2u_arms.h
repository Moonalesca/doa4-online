// DOA2U/DOA3 draw-time 2-bone arm proportion solver (DOA4 Online's own code).
//
// DOA2U and DOA3 costumes are evaluated by D2SURF/D2ROLL directly in their source bone coordinate frames, while DOA4's
// skeleton places shoulder pivots (bones 8/14) and upper-arm/forearm lengths (bones 4/10, 5/11) differently for several
// male fighters (most severely Ein, Bass, Gen Fu, Bayman, Leon, Hayate). Moving only the head via D2NECK1 left the
// shoulders elevated at DOA4 height and upper arms at DOA4 length.
//
// At package load, DerivePivots() extracts each costume's authentic source shoulder, elbow, and wrist pivots directly
// from its D2SURF weight-16 rest boundary constraints (no re-import and no hardcoded character tables). Once per frame,
// inside the existing draw-only window (sub_82354DB0 APPLY -> sub_823538E0 fill -> draws -> sub_824F4878 RESTORE),
// SolveSide() re-solves each arm with an analytic 2-bone IK pass from the authentic shoulder socket to DOA4's live
// wrist position and restores every modified palette word bit-exact after draws (zero gameplay/hitbox/rollback impact).
//
// Pure C++ (no SDK headers, no guest memory), tested standalone by tests/host/doa2u_arms_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include "doa2u_surface.h"
#include "doa4_doa2u_eyes.h"

namespace doa4::doa2u_arms {

using doa4::doa2u_eyes::Matrix;
using doa4::doa2u_eyes::Vec3;

// Palette bones moved across both arms (7 per side: twisted/raw/aligned upper arm, twisted/raw/aligned forearm, hand).
// Strictly disjoint from doa2u_neck::kMovedBones {1, 17, 21}.
constexpr size_t kSideBoneCount = 7;
constexpr size_t kBoneCount = 14;
constexpr std::array<uint32_t, kBoneCount> kMovedBones = {4, 5, 8, 10, 11, 14, 24, 25, 26, 27, 28, 29, 30, 31};

// Per-side palette bone indices and pivot-table byte offsets (16 bytes per row).
struct SideSpec {
  uint32_t upper;          // twisted upper arm (8 / 14)
  uint32_t raw_upper;      // raw upper arm (30 / 31)
  uint32_t aligned_upper;  // chest-aligned upper arm (26 / 27)
  uint32_t forearm;        // twisted forearm (4 / 10)
  uint32_t raw_forearm;    // raw forearm (28 / 29)
  uint32_t aligned_forearm;// wrist-aligned forearm (24 / 25)
  uint32_t hand;           // hand / wrist (5 / 11)
  uint32_t pivot_shoulder; // byte offset in DOA4 pivot table (8*16 / 14*16)
  uint32_t pivot_elbow;    // byte offset in DOA4 pivot table (4*16 / 10*16)
  uint32_t pivot_wrist;    // byte offset in DOA4 pivot table (5*16 / 11*16)
  double axis_sign;        // +1 for Left (+X), -1 for Right (-X)
};

constexpr std::array<SideSpec, 2> kSides = {{
    {8, 30, 26, 4, 28, 24, 5, 8 * 16, 4 * 16, 5 * 16, +1.0},
    {14, 31, 27, 10, 29, 25, 11, 14 * 16, 10 * 16, 11 * 16, -1.0},
}};

// Indices into kMovedBones for each side's 7 bones in order: {upper, raw_upper, aligned_upper, forearm, raw_forearm,
// aligned_forearm, hand}.
constexpr std::array<std::array<size_t, kSideBoneCount>, 2> kSideWindowIndices = {{
    {2, 12, 8, 0, 10, 6, 1},   // Left:  8, 30, 26,  4, 28, 24,  5
    {5, 13, 9, 3, 11, 7, 4},   // Right: 14, 31, 27, 10, 29, 25, 11
}};

// Tolerances (metres).
constexpr float kDeriveSpreadTolerance = 0.002f;  // max deviation of weight-16 samples from median
constexpr float kDeriveAxisTolerance = 0.005f;    // max off-X component on elbow/wrist bone lengths
constexpr float kMinBoneLength = 0.05f;           // minimum valid upper-arm / forearm length
constexpr float kMaxPivotCoord = 0.5f;            // matches D2EYE1/D2NECK1 coordinate bound
constexpr size_t kMinDeriveSamples = 3;
constexpr float kModelTolerance = 0.002f;         // live-palette hierarchy guard per axis
constexpr float kCoincidentTolerance = 0.001f;    // raw/aligned/twisted translation agreement
constexpr float kDiffThreshold = 0.001f;          // skip arm solve when source matches DOA4 within 1 mm

struct SidePivots {
  bool has_shoulder = false;
  bool has_elbow = false;
  bool has_wrist = false;
  Vec3 shoulder{};  // bone 8/14 in chest (bone 0) space
  Vec3 elbow{};     // bone 4/10 in upper-arm (bone 8/14) space
  Vec3 wrist{};     // bone 5/11 in forearm (bone 4/10) space
  bool Any() const { return has_shoulder || has_elbow || has_wrist; }
  bool operator==(const SidePivots&) const = default;
};

struct ArmPivots {
  std::array<SidePivots, 2> sides{};  // [0] = Left, [1] = Right
  bool Any() const { return sides[0].Any() || sides[1].Any(); }
  bool operator==(const ArmPivots&) const = default;
};

// Derive source shoulder/elbow/wrist pivots from D2SURF weight-16 rest boundary constraints.
// Returns nullopt if neither side yields at least one tight, finite, valid joint.
std::optional<ArmPivots> DerivePivots(const doa2u::Surface& surface);

// Fill any missing joints on `dst` from `donor` without overwriting already-derived joints.
// Returns true iff at least one joint flag changed from false to true.
bool FillMissingFrom(ArmPivots& dst, const ArmPivots& donor);

// Authentic DOA2U/DOA3 shoulder socket fallback for characters whose loaded costumes can all lack (8,0)/(14,0) D2SURF
// splines (e.g. Ryu Hayabusa, character == 4: doa2u/ryu00..07 and doa3/ryu00 omit shoulder splines and doa2u/ryu08 is
// filtered out when duplicate hiding is active; doa2u/ryu08 and doa3/ryu01..03 agree on (±0.1800, +0.2600, 0.0000)).
// Returns nullopt for characters that do not need a fallback.
std::optional<ArmPivots> CharacterShoulderFallback(uint8_t character);

// Common pack prefix before the first '/' shared by every entry in `names` (e.g. "doa2u" or "doa3"), or empty if
// `names` is empty, any entry lacks a non-empty prefix before '/', or entries disagree.
std::string_view PackPrefix(std::span<const std::string> names);

struct PackagePivotEntry {
  std::string_view pack;
  uint8_t character = 0xFF;
  std::optional<ArmPivots>* pivots = nullptr;
};

// Complete missing per-joint pivots across loaded packages:
// 1. Within each (pack, character) group (non-empty pack, character != 0xFF), form per-side/per-joint median consensus
//    across siblings that derived that joint (requiring agreement within kDeriveSpreadTolerance) and fill missing joints
//    on sibling packages without overwriting already-derived joints.
// 2. For "doa2u" and "doa3" packages that still lack a shoulder pivot on either side, fill from
//    CharacterShoulderFallback(character) when available.
// Returns the number of packages whose pivots gained at least one joint.
size_t CompletePackagePivots(std::span<PackagePivotEntry> entries);

// Map a palette bone index (0..31) to its index in kMovedBones (0..13), or nullopt.
std::optional<size_t> WindowIndexForBone(uint32_t bone);

// 7 live bone matrices for one arm side, in kSideWindowIndices order:
//   [0]=upper (8/14), [1]=raw_upper (30/31), [2]=aligned_upper (26/27),
//   [3]=forearm (4/10), [4]=raw_forearm (28/29), [5]=aligned_forearm (24/25), [6]=hand (5/11).
using SideMatrices = std::array<Matrix, kSideBoneCount>;

struct SideNativePivots {
  Vec3 shoulder{};
  Vec3 elbow{};
  Vec3 wrist{};
};

// Live-palette guard: true iff chest + all 7 arm bones + DOA4 pivot rows are finite, the upper-arm trio and forearm
// trio share translations within kCoincidentTolerance, and the chain (chest -> shoulder -> elbow -> wrist) matches
// DOA4's pivot rows within kModelTolerance per axis.
bool ModelHoldsSide(const Matrix& chest, const SideMatrices& live, const SideNativePivots& d4);

// Analytic 2-bone arm re-solve for one side.
// Reads `chest`, `live` (must have passed ModelHoldsSide), `d4` (DOA4 pivot rows), and `src` (derived source pivots).
// If every present joint in `src` already matches `d4` within kDiffThreshold, returns false and leaves `out` untouched.
// Otherwise writes the re-solved 7 matrices to `out` and returns true.
bool SolveSide(size_t side, const Matrix& chest, const SideMatrices& live, const SideNativePivots& d4,
               const SidePivots& src, SideMatrices& out);

// Raw float bit patterns for one 4x4 bone matrix (16 words) and for all 14 arm bones.
using BoneWords = std::array<uint32_t, 16>;
using BankWords = std::array<BoneWords, kBoneCount>;

Matrix WordsToMatrix(const BoneWords& w);
BoneWords MatrixToWords(const Matrix& m);

// Per-player draw window (exact counterpart of doa2u_neck::Window, covering all 14 arm bones).
// Plain data; caller holds the player's mutex around every use.
struct Window {
  bool open = false;
  uint16_t mask = 0;  // bit b (0..13) set iff kMovedBones[b] was moved on this frame
  BankWords pristine{};
  BankWords moved{};
  uint64_t rewritten = 0, unpaired = 0, stale = 0;

  // For each bone b whose bit is set in `mask` and now[b] == moved[b]: pristine[b]; else now[b].
  BankWords Source(const BankWords& now) const;
  // Opens window (if already open, stale += 1) and records source/moved/mask.
  void Begin(const BankWords& source, const BankWords& moved_words, uint16_t moved_mask);
  // Closes window; restores each bone in `mask` that still holds `moved[b]` back to `pristine[b]`.
  // Writes restored words into `out` and returns the bitmask of bones to store back (0 if none).
  uint16_t End(const BankWords& now, BankWords& out);
  // Draw-frame guard helper: returns pristine[b] if open, bit b is set in `mask`, and now_bone == moved[b]; else now_bone.
  BoneWords GuardBone(size_t b, const BoneWords& now_bone) const;
};

}  // namespace doa4::doa2u_arms
