// D3DDevice shader-constant snapshot/restore and g_gfx_ShaderStateCache VS/PS reconciliation
// on rollback.
//
// Why this is needed:
// - The game's shader state cache g_gfx_ShaderStateCache (0x8357A970) lies inside the savestate
//   range 0x8357ADB0..0x8357BFB0 (rb_data_owners.inc), so every rollback restores its shadow
//   flags (e.g. Alpha-152 body refraction PS b1 at +2304, outline PS b16..b18 at +2312, glow
//   PS b22 at +2376, rarely-toggled b0/b2/b3 and PS float constants c48/c54/c56, plus cached
//   VS/PS pointers at +2316/+2320).
// - D3DDevice (*(0x83579C64), process heap 0x40000000+) is NOT in the savestate range. Without
//   restoring D3DDevice's float/bool constant tables and marking its dirty masks, a rollback
//   across a constant toggle leaves D3DDevice out of sync with g_gfx_ShaderStateCache, causing
//   subsequent draws to skip D3D updates indefinitely (persisting for the rest of the runtime
//   for rarely-toggled constants).
//
// Pure standard C++ (no Windows or SDK headers). Host-tested by
// tests/host/rb_d3d_shader_state_host_test.cpp (run_rb_d3d_shader_state_test.bat).
#pragma once

#include <cstdint>
#include <cstring>

namespace doa4::rb {

// Xbox 360 D3DDevice offsets (verified from generated PPC in dead_or_alive_4_recomp.*.cpp):
// - m_PendingDirty[0] (+16, u64 BE): 64-bit VS float constant dirty mask (sub_82751BC8)
// - m_PendingDirty[1] (+24, u64 BE): 64-bit PS float constant dirty mask (sub_827518D8, sub_82768D38/E88)
// - m_PendingDirty[2] (+32, u64 BE): misc dirty mask; bit 31 (0x80000000) = bool constants dirty
//   (sub_827514D8, sub_82751530)
inline constexpr uint32_t kD3dVsFloatDirtyOffset = 0x10u;
inline constexpr uint32_t kD3dPsFloatDirtyOffset = 0x18u;
inline constexpr uint32_t kD3dMiscDirtyOffset = 0x20u;
inline constexpr uint32_t kD3dDirtyMasksBytes = 24u;  // offsets 16..39 inclusive
inline constexpr uint64_t kD3dBoolDirtyBit = 0x0000000080000000ull;

// Float constant table: 256 VS float4s (+1152..+5248) + 256 PS float4s (+5248..+9344).
// All offsets < kDeclOffset (11408), so covered by rung2::DeviceInRange(device).
inline constexpr uint32_t kD3dFloatConstsOffset = 1152u;
inline constexpr uint32_t kD3dFloatConstsBytes = 8192u;

// Bool constant table: 128 PS bools (+10112..+10128, sub_827514D8) + 128 VS bools
// (+10128..+10144, sub_82751530). Strictly < kDeclOffset (11408).
inline constexpr uint32_t kD3dBoolConstsOffset = 10112u;
inline constexpr uint32_t kD3dBoolConstsBytes = 32u;

// Bound shader slots on D3DDevice (optional reconciliation, guarded by committed checks):
// - +12944: bound PS (sub_827518D8)
// - +12948: bound VS (sub_82751BC8)
// - +20456: cached VS slot (sub_827686A0)
inline constexpr uint32_t kD3dBoundPsOffset = 12944u;
inline constexpr uint32_t kD3dBoundVsOffset = 12948u;
inline constexpr uint32_t kD3dCachedVsOffset = 20456u;

// g_gfx_ShaderStateCache (0x8357A970) cached VS/PS shadow pointers (sub_827686A0):
// Clearing a mismatched shadow pointer to 0 forces the next sub_827686A0 draw to rebind
// through D3DDevice with proper shader refcounting.
inline constexpr uint32_t kShaderCacheVsAddr = 0x8357B27Cu;
inline constexpr uint32_t kShaderCachePsAddr = 0x8357B280u;

struct D3dShaderState {
  uint8_t float_consts[kD3dFloatConstsBytes] = {};
  uint8_t bool_consts[kD3dBoolConstsBytes] = {};
};

namespace detail {

inline uint32_t LoadBe32(const uint8_t b[4]) {
  return (uint32_t{b[0]} << 24) | (uint32_t{b[1]} << 16) | (uint32_t{b[2]} << 8) | uint32_t{b[3]};
}

template <class ReadFn>
inline bool ReadBe32(uint32_t addr, uint32_t* out, const ReadFn& read) {
  uint8_t b[4] = {};
  if (!read(addr, b, 4u)) return false;
  *out = LoadBe32(b);
  return true;
}

}  // namespace detail

template <class CommittedFn>
inline bool D3dShaderStateCommitted(uint32_t device, const CommittedFn& committed) {
  return committed(device + kD3dVsFloatDirtyOffset, kD3dDirtyMasksBytes) &&
         committed(device + kD3dFloatConstsOffset, kD3dFloatConstsBytes) &&
         committed(device + kD3dBoolConstsOffset, kD3dBoolConstsBytes);
}

template <class ReadFn, class CommittedFn>
inline bool CaptureD3dShaderState(uint32_t device, D3dShaderState* out, const ReadFn& read,
                                  const CommittedFn& committed) {
  if (out == nullptr) return false;
  if (!D3dShaderStateCommitted(device, committed)) return false;
  return read(device + kD3dFloatConstsOffset, out->float_consts, kD3dFloatConstsBytes) &&
         read(device + kD3dBoolConstsOffset, out->bool_consts, kD3dBoolConstsBytes);
}

template <class ReadFn, class WriteFn, class CommittedFn>
inline bool RestoreD3dShaderState(uint32_t device, const D3dShaderState& state, const ReadFn& read,
                                  const WriteFn& write, const CommittedFn& committed) {
  if (!D3dShaderStateCommitted(device, committed)) return false;
  if (!write(device + kD3dFloatConstsOffset, state.float_consts, kD3dFloatConstsBytes)) return false;
  if (!write(device + kD3dBoolConstsOffset, state.bool_consts, kD3dBoolConstsBytes)) return false;

  // Mark all 256 VS and 256 PS float constants dirty so Xbox 360 D3D flushes them on the next draw.
  uint8_t all_dirty[16];
  std::memset(all_dirty, 0xFF, sizeof(all_dirty));
  if (!write(device + kD3dVsFloatDirtyOffset, all_dirty, 16u)) return false;

  // OR bit 31 (kD3dBoolDirtyBit = 0x0000000080000000 BE -> byte +4 |= 0x80) into m_PendingDirty[2]
  // while preserving all other dirty flags.
  uint8_t misc_dirty[8] = {};
  if (!read(device + kD3dMiscDirtyOffset, misc_dirty, 8u)) return false;
  misc_dirty[4] = static_cast<uint8_t>(misc_dirty[4] | 0x80u);
  if (!write(device + kD3dMiscDirtyOffset, misc_dirty, 8u)) return false;

  // Reconcile g_gfx_ShaderStateCache VS/PS shadow pointers with D3DDevice's actual bound shaders.
  // Only clear a shadow pointer when it actually disagrees with D3DDevice (leaves matching state untouched).
  const uint8_t zero4[4] = {0, 0, 0, 0};
  if (committed(kShaderCacheVsAddr, 4u) && committed(device + kD3dBoundVsOffset, 4u) &&
      committed(device + kD3dCachedVsOffset, 4u)) {
    uint32_t cached_vs = 0, bound_vs = 0, dev_cached_vs = 0;
    if (detail::ReadBe32(kShaderCacheVsAddr, &cached_vs, read) &&
        detail::ReadBe32(device + kD3dBoundVsOffset, &bound_vs, read) &&
        detail::ReadBe32(device + kD3dCachedVsOffset, &dev_cached_vs, read)) {
      if (cached_vs != 0u && (cached_vs != bound_vs || cached_vs != dev_cached_vs)) {
        if (!write(kShaderCacheVsAddr, zero4, 4u)) return false;
      }
    }
  }
  if (committed(kShaderCachePsAddr, 4u) && committed(device + kD3dBoundPsOffset, 4u)) {
    uint32_t cached_ps = 0, bound_ps = 0;
    if (detail::ReadBe32(kShaderCachePsAddr, &cached_ps, read) &&
        detail::ReadBe32(device + kD3dBoundPsOffset, &bound_ps, read)) {
      if (cached_ps != 0u && cached_ps != bound_ps) {
        if (!write(kShaderCachePsAddr, zero4, 4u)) return false;
      }
    }
  }
  return true;
}

}  // namespace doa4::rb
