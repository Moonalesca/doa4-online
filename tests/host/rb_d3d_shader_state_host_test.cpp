// Host test of src/rollback/rb_d3d_shader_state.h (D3DDevice constant snapshot/restore and
// g_gfx_ShaderStateCache VS/PS reconciliation on rollback).
// Built by run_rb_d3d_shader_state_test.bat with clang-cl, no CMake, no SDK.
#include "../../src/rollback/rb_d3d_shader_state.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using namespace doa4::rb;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const std::string& what) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}

struct FakeGuest {
  std::map<uint32_t, std::vector<uint8_t>> regions;

  void AddRegion(uint32_t base, uint32_t size) { regions[base] = std::vector<uint8_t>(size, 0); }

  uint8_t* Ptr(uint32_t addr, uint32_t n) {
    if (n == 0) return nullptr;
    for (auto& [base, buf] : regions) {
      if (addr >= base && uint64_t(addr) + n <= uint64_t(base) + buf.size()) {
        return buf.data() + (addr - base);
      }
    }
    return nullptr;
  }

  bool Committed(uint32_t addr, uint32_t n) { return Ptr(addr, n) != nullptr; }

  bool Read(uint32_t addr, uint8_t* out, uint32_t n) {
    uint8_t* p = Ptr(addr, n);
    if (p == nullptr) return false;
    std::memcpy(out, p, n);
    return true;
  }

  bool Write(uint32_t addr, const uint8_t* in, uint32_t n) {
    uint8_t* p = Ptr(addr, n);
    if (p == nullptr) return false;
    std::memcpy(p, in, n);
    return true;
  }

  void WriteBe32(uint32_t addr, uint32_t v) {
    uint8_t b[4] = {uint8_t(v >> 24), uint8_t(v >> 16), uint8_t(v >> 8), uint8_t(v)};
    (void)Write(addr, b, 4);
  }

  uint32_t ReadBe32(uint32_t addr) {
    uint8_t b[4] = {};
    (void)Read(addr, b, 4);
    return (uint32_t{b[0]} << 24) | (uint32_t{b[1]} << 16) | (uint32_t{b[2]} << 8) | uint32_t{b[3]};
  }

  void WriteBe64(uint32_t addr, uint64_t v) {
    uint8_t b[8] = {uint8_t(v >> 56), uint8_t(v >> 48), uint8_t(v >> 40), uint8_t(v >> 32),
                    uint8_t(v >> 24), uint8_t(v >> 16), uint8_t(v >> 8),  uint8_t(v)};
    (void)Write(addr, b, 8);
  }

  uint64_t ReadBe64(uint32_t addr) {
    uint8_t b[8] = {};
    (void)Read(addr, b, 8);
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i) v = (v << 8) | b[i];
    return v;
  }
};

void TestCaptureAndRestoreConstantsAndDirtyBits() {
  constexpr uint32_t kDev = 0x40000800u;
  FakeGuest mem;
  mem.AddRegion(kDev, 0x6000u);
  mem.AddRegion(0x8357B000u, 0x1000u);

  // Frame F state: populate VS/PS float constants and PS/VS bool constants (e.g. Alpha-152 b1, b16..b18, b22).
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 0, 0x3F800000u);          // VS c0.x = 1.0
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 4992, 0x40400000u);       // PS c56.x (device + 6144) = 3.0
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 8188, 0xBF800000u);       // last PS float = -1.0
  mem.WriteBe32(kDev + kD3dBoolConstsOffset + 0, 0x00470002u);           // PS bools b1, b16..b18, b22 set
  mem.WriteBe32(kDev + kD3dBoolConstsOffset + 16, 0x00000005u);          // VS bools b0, b2 set
  mem.WriteBe32(kDev + kD3dBoundPsOffset, 0x40050100u);
  mem.WriteBe32(kDev + kD3dBoundVsOffset, 0x40050200u);
  mem.WriteBe32(kDev + kD3dCachedVsOffset, 0x40050200u);
  mem.WriteBe32(kShaderCacheVsAddr, 0x40050200u);
  mem.WriteBe32(kShaderCachePsAddr, 0x40050100u);

  auto read_fn = [&](uint32_t a, uint8_t* o, uint32_t n) { return mem.Read(a, o, n); };
  auto write_fn = [&](uint32_t a, const uint8_t* i, uint32_t n) { return mem.Write(a, i, n); };
  auto comm_fn = [&](uint32_t a, uint32_t n) { return mem.Committed(a, n); };

  Check(D3dShaderStateCommitted(kDev, comm_fn), "committed: full device passes");

  D3dShaderState snap{};
  Check(CaptureD3dShaderState(kDev, &snap, read_fn, comm_fn), "capture: succeeds on committed device");

  // Speculative frames mutate D3DDevice constants and clear dirty bits (flushed to PM4).
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 0, 0xDEADBEEFu);
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 4992, 0x12345678u);
  mem.WriteBe32(kDev + kD3dFloatConstsOffset + 8188, 0x00000000u);
  mem.WriteBe32(kDev + kD3dBoolConstsOffset + 0, 0x00000000u);
  mem.WriteBe32(kDev + kD3dBoolConstsOffset + 16, 0xFFFFFFFFu);
  mem.WriteBe64(kDev + kD3dVsFloatDirtyOffset, 0ull);
  mem.WriteBe64(kDev + kD3dPsFloatDirtyOffset, 0ull);
  mem.WriteBe64(kDev + kD3dMiscDirtyOffset, 0x0011223300004455ull);  // other dirty bits set, bool bit 31 clear

  // Rollback restores D3DDevice shader state.
  Check(RestoreD3dShaderState(kDev, snap, read_fn, write_fn, comm_fn), "restore: succeeds");
  Check(mem.ReadBe32(kDev + kD3dFloatConstsOffset + 0) == 0x3F800000u, "restore: VS c0.x restored");
  Check(mem.ReadBe32(kDev + kD3dFloatConstsOffset + 4992) == 0x40400000u, "restore: PS c56.x restored");
  Check(mem.ReadBe32(kDev + kD3dFloatConstsOffset + 8188) == 0xBF800000u, "restore: last PS float restored");
  Check(mem.ReadBe32(kDev + kD3dBoolConstsOffset + 0) == 0x00470002u, "restore: PS bools restored");
  Check(mem.ReadBe32(kDev + kD3dBoolConstsOffset + 16) == 0x00000005u, "restore: VS bools restored");
  Check(mem.ReadBe64(kDev + kD3dVsFloatDirtyOffset) == ~0ull, "restore: VS float dirty mask all-ones");
  Check(mem.ReadBe64(kDev + kD3dPsFloatDirtyOffset) == ~0ull, "restore: PS float dirty mask all-ones");
  Check(mem.ReadBe64(kDev + kD3dMiscDirtyOffset) == (0x0011223300004455ull | kD3dBoolDirtyBit),
        "restore: misc dirty mask ORs bool bit 31 while preserving other bits");
  // Matching VS/PS shadow pointers stay untouched.
  Check(mem.ReadBe32(kShaderCacheVsAddr) == 0x40050200u, "restore: matching VS cache untouched");
  Check(mem.ReadBe32(kShaderCachePsAddr) == 0x40050100u, "restore: matching PS cache untouched");
}

void TestShaderCacheReconciliationOnMismatch() {
  constexpr uint32_t kDev = 0x40000800u;
  FakeGuest mem;
  mem.AddRegion(kDev, 0x6000u);
  mem.AddRegion(0x8357B000u, 0x1000u);

  auto read_fn = [&](uint32_t a, uint8_t* o, uint32_t n) { return mem.Read(a, o, n); };
  auto write_fn = [&](uint32_t a, const uint8_t* i, uint32_t n) { return mem.Write(a, i, n); };
  auto comm_fn = [&](uint32_t a, uint32_t n) { return mem.Committed(a, n); };

  D3dShaderState snap{};
  Check(CaptureD3dShaderState(kDev, &snap, read_fn, comm_fn), "mismatch: capture ok");

  // Case 1: g_gfx_ShaderStateCache rewound to frame F's shaders while D3DDevice holds speculative shaders.
  mem.WriteBe32(kShaderCacheVsAddr, 0x40050200u);
  mem.WriteBe32(kShaderCachePsAddr, 0x40050100u);
  mem.WriteBe32(kDev + kD3dBoundVsOffset, 0x40059999u);
  mem.WriteBe32(kDev + kD3dCachedVsOffset, 0x40059999u);
  mem.WriteBe32(kDev + kD3dBoundPsOffset, 0x40058888u);

  Check(RestoreD3dShaderState(kDev, snap, read_fn, write_fn, comm_fn), "mismatch: restore ok");
  Check(mem.ReadBe32(kShaderCacheVsAddr) == 0u, "mismatch: stale VS cache cleared to 0");
  Check(mem.ReadBe32(kShaderCachePsAddr) == 0u, "mismatch: stale PS cache cleared to 0");

  // Case 2: only device + 20456 (sub_827686A0 VS slot) differs from kShaderCacheVsAddr while PS matches.
  mem.WriteBe32(kShaderCacheVsAddr, 0x40050200u);
  mem.WriteBe32(kShaderCachePsAddr, 0x40058888u);
  mem.WriteBe32(kDev + kD3dBoundVsOffset, 0x40050200u);
  mem.WriteBe32(kDev + kD3dCachedVsOffset, 0x40057777u);
  mem.WriteBe32(kDev + kD3dBoundPsOffset, 0x40058888u);

  Check(RestoreD3dShaderState(kDev, snap, read_fn, write_fn, comm_fn), "partial mismatch: restore ok");
  Check(mem.ReadBe32(kShaderCacheVsAddr) == 0u, "partial mismatch: VS cache cleared when cached VS differs");
  Check(mem.ReadBe32(kShaderCachePsAddr) == 0x40058888u, "partial mismatch: matching PS cache preserved");
}

void TestUncommittedGuards() {
  constexpr uint32_t kDev = 0x40000800u;
  FakeGuest small_dev;
  // Device covers constants (< kDeclOffset = 11408) but NOT bound shader slots at 12944/20456.
  small_dev.AddRegion(kDev, 11412u);

  auto read_fn = [&](uint32_t a, uint8_t* o, uint32_t n) { return small_dev.Read(a, o, n); };
  auto write_fn = [&](uint32_t a, const uint8_t* i, uint32_t n) { return small_dev.Write(a, i, n); };
  auto comm_fn = [&](uint32_t a, uint32_t n) { return small_dev.Committed(a, n); };

  Check(D3dShaderStateCommitted(kDev, comm_fn), "small_dev: constants committed within DeviceInRange");
  D3dShaderState snap{};
  Check(CaptureD3dShaderState(kDev, &snap, read_fn, comm_fn), "small_dev: capture succeeds");
  Check(RestoreD3dShaderState(kDev, snap, read_fn, write_fn, comm_fn),
        "small_dev: restore succeeds when optional shader-slot pages are uncommitted");

  // Uncommitted bool constants fail cleanly.
  FakeGuest tiny_dev;
  tiny_dev.AddRegion(kDev, 9344u);  // stops before bool constants at 10112
  auto tiny_comm = [&](uint32_t a, uint32_t n) { return tiny_dev.Committed(a, n); };
  auto tiny_read = [&](uint32_t a, uint8_t* o, uint32_t n) { return tiny_dev.Read(a, o, n); };
  Check(!D3dShaderStateCommitted(kDev, tiny_comm), "tiny_dev: uncommitted bool constants rejected");
  Check(!CaptureD3dShaderState(kDev, &snap, tiny_read, tiny_comm), "tiny_dev: capture fails cleanly");
}

}  // namespace

int main() {
  TestCaptureAndRestoreConstantsAndDirtyBits();
  TestShaderCacheReconciliationOnMismatch();
  TestUncommittedGuards();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
