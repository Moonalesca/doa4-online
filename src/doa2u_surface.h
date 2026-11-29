// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace doa4::doa2u {

// Host-owned immutable inputs. Matrices use column-major storage, column vectors.
using Vec3 = std::array<double, 3>;
using Matrix = std::array<double, 16>;
using BoneBank = std::array<Matrix, 32>;
struct Vertex { Vec3 position, normal; };
struct Record { Vertex value; std::vector<uint32_t> destinations; };
struct Group { uint32_t weight; std::vector<Record> records; };
struct Object {
  uint32_t source_object, bone1, bone2, kind;  // 0: rigid; 1: spline; 2: two-frame weighted
  std::array<Vec3, 10> controls;
  std::vector<Vertex> rest;
  std::vector<Group> groups;
  std::vector<float> weights;  // kind 2: first-frame weight; controls[0] is parent offset
};
struct Surface {
  std::vector<Object> objects;
  std::vector<std::array<uint32_t,2>> native_aliases{{8,30},{14,31}};
  bool forearm_frames=false;
  uint32_t joint_frame_flags=0;
};

// Native 4/10 already contain the first forearm half rotation. Reconstruct only
// source aliases 24/25 and aligned wrist frames 28/29, never blend 4/10 twice.
std::array<Matrix,2> ForearmAliases(const Matrix& final_forearm,const Matrix& hand,bool extra_blend);
BoneBank AdaptPhysicalFrames(const Surface& surface,const BoneBank& native);

// Versioned extracted source data, never a relocated CAT or a guest pointer.
Surface ReadSurface(std::span<const uint8_t> bytes);
Matrix Identity();
Matrix InverseAffine(const Matrix& matrix);
Matrix Multiply(const Matrix& a, const Matrix& b);
Vec3 Transform(const Matrix& matrix, const Vec3& value, bool point);
Matrix SplineFrame(const std::array<Vec3, 10>& controls,
                   const Matrix& relative, uint32_t weight);

// Calculate the entire object from immutable rest data on every call. The
// caller supplies source-compatible physical frames (DOA4 raw arms 30/31 ->
// source 8/14), and the single matrix the draw will apply to these vertices.
// Native weighted skinning is NOT compatible with this output contract.
std::vector<Vertex> Evaluate(const Object& object, const BoneBank& physical,
                             const Matrix& draw_to_world);

// Atomic with respect to validation: all extents/values are checked before any
// writes. Preserves texture coordinates and padding. F32 big-endian XYZ/normal
// only; no packed normals, weights, tangents, or guest pointer ownership here.
void WriteVertices(std::span<uint8_t> stream, size_t stride,
                   size_t position_offset, size_t normal_offset,
                   std::span<const Vertex> vertices);

// Original 285760 angle extraction, including its retained X rotation at a
// Y-axis singularity. The optional bound covers native float trig residuals.
std::array<uint16_t,3> SourceMatrixAngles(const Matrix& matrix,float singular_epsilon=1.e-8f);
}  // namespace doa4::doa2u
