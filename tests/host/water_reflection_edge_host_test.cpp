// Host tests for planar water reflection cosmetic fixes (projective UVs, MIRROR border, 512x512 pass).

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../../src/doa4_water_reflection_edge.h"

namespace wre = doa4::water_reflection_edge;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    std::printf("FAIL line %d: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

struct SamplerCall {
  uint32_t stage = 0;
  uint32_t offset = 0;
  uint32_t value = 0;
  uint8_t recording_seen = 0xFFu;
};

struct AnnounceEvent {
  uint8_t* ptr = nullptr;
  std::size_t len = 0;
  uint8_t byte_before_write = 0xFFu;
  std::size_t sampler_calls_so_far = 0;
};

void TestConstants() {
  CHECK(wre::kStateWrapperAddr == 0x83579C28u);
  CHECK(wre::kStateWrapperAddr + wre::kWrapperDeviceOffset == 0x83579C64u);
  CHECK(wre::kStateWrapperAddr + wre::kWrapperRecordingOffset == 0x83579C68u);
  CHECK(wre::kWaterReadyOffset == 4u);
  CHECK(wre::kReflectionSamplerStage == 11u);
  CHECK(wre::kSamplerAddressUOffset == 0u);
  CHECK(wre::kSamplerAddressVOffset == 4u);
  CHECK(wre::kAddressModeMirror == 1u);
  CHECK(wre::kAddressModeClamp == 2u);
}

void TestShouldOverridePredicate() {
  CHECK(!wre::ShouldOverrideReflectionAddress(0u, 1u, 0x40100000u));
  CHECK(!wre::ShouldOverrideReflectionAddress(0x83457F70u, 0u, 0x40100000u));
  CHECK(!wre::ShouldOverrideReflectionAddress(0x83457F70u, 1u, 0u));
  CHECK(!wre::ShouldOverrideReflectionAddress(0u, 0u, 0u));
  CHECK(wre::ShouldOverrideReflectionAddress(0x83457F70u, 1u, 0x40100000u));
  CHECK(wre::ShouldOverrideReflectionAddress(0x834740D0u, 2u, 0x40100000u));
}

void TestSkipCasesTouchNothing() {
  struct Case {
    uint32_t water_addr;
    uint32_t water_ready;
    uint32_t device_addr;
  };
  const std::array<Case, 3> cases = {{
      {0u, 1u, 0x40100000u},
      {0x83457F70u, 0u, 0x40100000u},
      {0x83457F70u, 1u, 0u},
  }};
  for (const Case& c : cases) {
    uint8_t recording = 1u;
    int sampler_calls = 0;
    int announce_calls = 0;
    const bool applied = wre::ApplyReflectionMirrorOverride(
        c.water_addr, c.water_ready, c.device_addr, &recording,
        [&](uint32_t, uint32_t, uint32_t) { ++sampler_calls; },
        [&](uint8_t*, std::size_t) { ++announce_calls; });
    CHECK(!applied);
    CHECK(sampler_calls == 0);
    CHECK(announce_calls == 0);
    CHECK(recording == 1u);
  }
}

void TestSuppressRecordingGuardDirect() {
  // Direct construction with a prvalue lambda, non-zero byte, zero byte, and nullptr.
  uint8_t rec = 0x05u;
  std::vector<AnnounceEvent> events;
  {
    wre::SuppressRecordingGuard guard(&rec, [&](uint8_t* ptr, std::size_t len) {
      events.push_back({ptr, len, ptr ? *ptr : uint8_t{0xFFu}, 0u});
    });
    CHECK(guard.saved() == 0x05u);
    CHECK(rec == 0u);
    CHECK(events.size() == 1u);
    if (events.size() == 1u) {
      CHECK(events[0].ptr == &rec && events[0].len == 1u);
      CHECK(events[0].byte_before_write == 0x05u);  // announced BEFORE zeroing
    }
  }
  CHECK(rec == 0x05u);
  CHECK(events.size() == 2u);
  if (events.size() == 2u) {
    CHECK(events[1].ptr == &rec && events[1].len == 1u);
    CHECK(events[1].byte_before_write == 0u);  // announced BEFORE restoring
  }

  uint8_t zero_rec = 0u;
  int zero_announces = 0;
  {
    wre::SuppressRecordingGuard guard(&zero_rec, [&](uint8_t*, std::size_t) { ++zero_announces; });
    CHECK(guard.saved() == 0u);
    CHECK(zero_rec == 0u);
  }
  CHECK(zero_announces == 0);

  int null_announces = 0;
  {
    wre::SuppressRecordingGuard guard(nullptr, [&](uint8_t*, std::size_t) { ++null_announces; });
    CHECK(guard.saved() == 0u);
  }
  CHECK(null_announces == 0);
}

void TestRecordingActiveSuppressesAnnouncesAndRestores() {
  uint8_t recording = 0x02u;  // non-1 truthy value must be restored verbatim
  std::vector<SamplerCall> calls;
  std::vector<AnnounceEvent> announces;

  const bool applied = wre::ApplyReflectionMirrorOverride(
      0x83457F70u, 1u, 0x40100000u, &recording,
      [&](uint32_t stage, uint32_t offset, uint32_t value) {
        calls.push_back({stage, offset, value, recording});
      },
      [&](uint8_t* ptr, std::size_t len) {
        announces.push_back({ptr, len, ptr ? *ptr : uint8_t{0xFFu}, calls.size()});
      });

  CHECK(applied);
  CHECK(recording == 0x02u);
  CHECK(calls.size() == 2u);
  if (calls.size() == 2u) {
    CHECK(calls[0].stage == 11u);
    CHECK(calls[0].offset == 0u);
    CHECK(calls[0].value == 1u);
    CHECK(calls[0].recording_seen == 0u);

    CHECK(calls[1].stage == 11u);
    CHECK(calls[1].offset == 4u);
    CHECK(calls[1].value == 1u);
    CHECK(calls[1].recording_seen == 0u);
  }
  CHECK(announces.size() == 2u);
  if (announces.size() == 2u) {
    // Announce #1 fires strictly BEFORE zeroing *recording and BEFORE any sampler call.
    CHECK(announces[0].ptr == &recording && announces[0].len == 1u);
    CHECK(announces[0].byte_before_write == 0x02u);
    CHECK(announces[0].sampler_calls_so_far == 0u);

    // Announce #2 fires strictly BEFORE restoring *recording and AFTER both sampler calls.
    CHECK(announces[1].ptr == &recording && announces[1].len == 1u);
    CHECK(announces[1].byte_before_write == 0u);
    CHECK(announces[1].sampler_calls_so_far == 2u);
  }
}

void TestRecordingInactiveAvoidsWriteAndAnnounce() {
  uint8_t recording = 0u;
  std::vector<SamplerCall> calls;
  int announce_calls = 0;

  const bool applied = wre::ApplyReflectionMirrorOverride(
      0x83457F70u, 1u, 0x40100000u, &recording,
      [&](uint32_t stage, uint32_t offset, uint32_t value) {
        calls.push_back({stage, offset, value, recording});
      },
      [&](uint8_t*, std::size_t) { ++announce_calls; });

  CHECK(applied);
  CHECK(recording == 0u);
  CHECK(announce_calls == 0);
  CHECK(calls.size() == 2u);

  // Also safe with nullptr recording_byte.
  int null_calls = 0;
  int null_announces = 0;
  const bool applied_null = wre::ApplyReflectionMirrorOverride(
      0x83457F70u, 1u, 0x40100000u, nullptr,
      [&](uint32_t, uint32_t, uint32_t) { ++null_calls; },
      [&](uint8_t*, std::size_t) { ++null_announces; });
  CHECK(applied_null);
  CHECK(null_calls == 2);
  CHECK(null_announces == 0);
}

void TestExceptionSafetyRestoresRecording() {
  uint8_t recording = 1u;
  std::size_t call_index = 0u;
  std::vector<AnnounceEvent> announces;
  bool caught = false;

  try {
    wre::ApplyReflectionMirrorOverride(
        0x83457F70u, 1u, 0x40100000u, &recording,
        [&](uint32_t, uint32_t, uint32_t) {
          ++call_index;
          if (call_index == 2u) {
            throw std::runtime_error("simulated setter failure");
          }
        },
        [&](uint8_t* ptr, std::size_t len) {
          announces.push_back({ptr, len, ptr ? *ptr : uint8_t{0xFFu}, call_index});
        });
  } catch (const std::runtime_error&) {
    caught = true;
  }

  CHECK(caught);
  CHECK(recording == 1u);
  CHECK(announces.size() == 2u);
  if (announces.size() == 2u) {
    CHECK(announces[0].ptr == &recording && announces[0].len == 1u);
    CHECK(announces[0].byte_before_write == 1u);
    CHECK(announces[0].sampler_calls_so_far == 0u);
    CHECK(announces[1].ptr == &recording && announces[1].len == 1u);
    CHECK(announces[1].byte_before_write == 0u);
    CHECK(announces[1].sampler_calls_so_far == 2u);
  }
}

// Models retail sub_827662C0 (gfx_SetSamplerStateWrapped) + sub_82766148 (gfx_FlushDeferredStateQueue).
struct SimulatedWrapper {
  struct QueueEntry {
    uint32_t sampler = 0;
    uint32_t state_index = 0;
  };
  uint8_t recording = 1u;
  uint32_t queued_count = 0u;
  std::array<QueueEntry, 84> queue{};
  std::array<std::array<uint32_t, 8>, 16> default_table{};
  std::array<std::array<uint32_t, 8>, 16> device_state{};

  void SetSamplerStateWrapped(uint32_t stage, uint32_t state_offset, uint32_t value) {
    const uint32_t state_index = (state_offset >> 2) + 1u;
    if (recording != 0u) {
      if (queued_count >= 84u) return;
      queue[queued_count++] = {stage, state_index};
    }
    device_state[stage][state_index] = value;
  }

  void FlushDeferredStateQueue() {
    while (queued_count > 0u) {
      const QueueEntry e = queue[--queued_count];
      device_state[e.sampler][e.state_index] = default_table[e.sampler][e.state_index];
    }
    recording = 0u;
  }
};

void TestSimulatedRetailBindOverrideAndFlush() {
  SimulatedWrapper retail{};
  SimulatedWrapper hooked{};
  // Retail default AddressU/AddressV for sampler 11 = WRAP (0).
  retail.default_table[11][1] = 0u;
  retail.default_table[11][2] = 0u;
  hooked.default_table[11][1] = 0u;
  hooked.default_table[11][2] = 0u;

  // Retail sub_827179D0 sets sampler 11 AddressU/V to CLAMP (2).
  retail.SetSamplerStateWrapped(11u, 0u, wre::kAddressModeClamp);
  retail.SetSamplerStateWrapped(11u, 4u, wre::kAddressModeClamp);

  hooked.SetSamplerStateWrapped(11u, 0u, wre::kAddressModeClamp);
  hooked.SetSamplerStateWrapped(11u, 4u, wre::kAddressModeClamp);

  // Hook overrides sampler 11 to MIRROR (1) without touching the deferred queue.
  int announces = 0;
  const bool applied = wre::ApplyReflectionMirrorOverride(
      0x83457F70u, 1u, 0x40100000u, &hooked.recording,
      [&](uint32_t stage, uint32_t offset, uint32_t value) {
        hooked.SetSamplerStateWrapped(stage, offset, value);
      },
      [&](uint8_t*, std::size_t) { ++announces; });

  CHECK(applied);
  CHECK(announces == 2);
  // Queue state in guest .data is bit-identical to retail (2 entries, not 4).
  CHECK(hooked.recording == retail.recording);
  CHECK(hooked.queued_count == retail.queued_count);
  CHECK(hooked.queued_count == 2u);
  CHECK(hooked.queue[0].sampler == retail.queue[0].sampler &&
        hooked.queue[0].state_index == retail.queue[0].state_index);
  CHECK(hooked.queue[1].sampler == retail.queue[1].sampler &&
        hooked.queue[1].state_index == retail.queue[1].state_index);

  // Device sees MIRROR (1) during the water draw (vs CLAMP (2) in retail).
  CHECK(retail.device_state[11][1] == wre::kAddressModeClamp);
  CHECK(retail.device_state[11][2] == wre::kAddressModeClamp);
  CHECK(hooked.device_state[11][1] == wre::kAddressModeMirror);
  CHECK(hooked.device_state[11][2] == wre::kAddressModeMirror);

  // Post-draw flush restores both to defaults and clears recording.
  retail.FlushDeferredStateQueue();
  hooked.FlushDeferredStateQueue();
  CHECK(hooked.recording == 0u);
  CHECK(hooked.queued_count == 0u);
  CHECK(hooked.device_state[11][1] == 0u);
  CHECK(hooked.device_state[11][2] == 0u);
}

void TestSwizzleAndAluEncoders() {
  // Exhaustive 256-case round-trip check against Xenos component-relative swizzle decode formula.
  for (uint32_t c0 = 0u; c0 < 4u; ++c0) {
    for (uint32_t c1 = 0u; c1 < 4u; ++c1) {
      for (uint32_t c2 = 0u; c2 < 4u; ++c2) {
        for (uint32_t c3 = 0u; c3 < 4u; ++c3) {
          const uint32_t enc = wre::EncodeXenosSwizzle4(c0, c1, c2, c3);
          const uint32_t expected[4] = {c0, c1, c2, c3};
          for (uint32_t i = 0u; i < 4u; ++i) {
            CHECK((((enc >> (2u * i)) + i) & 3u) == expected[i]);
          }
        }
      }
    }
  }

  CHECK(wre::kSwizXYZW == 0x00u);
  CHECK(wre::kSwizXXXX == 0x6Cu);
  CHECK(wre::kSwizYYYY == 0xB1u);
  CHECK(wre::kSwizWWWW == 0x1Bu);
  CHECK(wre::kSwizYZZZ == 0xC5u);
  CHECK(wre::kSwizZZZW == 0x06u);
  CHECK(wre::kSwizXYYY == 0xB0u);

  // Clean default NOP: max r0._, r0.xyzw, r0.xyzw + retain_prev r0._
  const wre::XenosAluWords nop =
      wre::MakeVectorAlu(wre::kAluVecMax, 0u, 0u, true, 0u, wre::kSwizXYZW, true, 0u, wre::kSwizXYZW);
  CHECK(nop.d0 == 0xC8000000u);
  CHECK(nop.d1 == 0x00000000u);
  CHECK(nop.d2 == 0xC2000000u);

  // add r0.xy__, r2.yzzz, r2.wwww
  const wre::XenosAluWords add_clipw = wre::MakeVectorAlu(
      wre::kAluVecAdd, 0u, 0b0011u, true, 2u, wre::kSwizYZZZ, true, 2u, wre::kSwizWWWW);
  CHECK(add_clipw.d0 == 0xC8030000u);
  CHECK(add_clipw.d1 == 0x00C51B00u);
  CHECK(add_clipw.d2 == 0xC0020200u);

  // mad r1.__zw, r1.zzzw, c255.yyyy, c254.xxxx
  const wre::XenosAluWords rip_mad = wre::MakeVectorAlu(
      wre::kAluVecMad, 1u, 0b1100u,
      true, 1u, wre::kSwizZZZW,
      false, 255u, wre::kSwizYYYY,
      false, 254u, wre::kSwizXXXX);
  CHECK(rip_mad.d0 == 0xC80C0001u);
  CHECK(rip_mad.d1 == 0x0006B16Cu);
  CHECK(rip_mad.d2 == 0x8B01FFFEu);

  // mul r1.xy__, r1.xyyy, r3.wwww
  const wre::XenosAluWords div_uv = wre::MakeVectorAlu(
      wre::kAluVecMul, 1u, 0b0011u, true, 1u, wre::kSwizXYYY, true, 3u, wre::kSwizWWWW);
  CHECK(div_uv.d0 == 0xC8030001u);
  CHECK(div_uv.d1 == 0x00B01B00u);
  CHECK(div_uv.d2 == 0xC1010300u);

  // Vector-half patch preserves every scalar bit and control bit (arbitrary synthetic scalar slot).
  const wre::XenosAluWords synth_scalar = {0xAC201907u, 0x1900005Au, 0x2200004Du};
  const wre::XenosAluWords patched_v = wre::PatchVectorHalfPreservingScalar(
      synth_scalar, wre::kAluVecMax, 4u, 0b1000u, true, 2u, wre::kSwizWWWW, true, 2u, wre::kSwizWWWW);
  CHECK((patched_v.d0 & 0xFEF07F80u) == (synth_scalar.d0 & 0xFEF07F80u));
  CHECK((patched_v.d0 & 0x010F007Fu) == (4u | (0b1000u << 16)));
  CHECK((patched_v.d1 & 0xF90000FFu) == (synth_scalar.d1 & 0xF90000FFu));
  CHECK(((patched_v.d1 >> 8) & 0xFFFFu) == ((wre::kSwizWWWW << 8) | wre::kSwizWWWW));
  CHECK((patched_v.d2 & 0x200000FFu) == (synth_scalar.d2 & 0x200000FFu));
  CHECK((patched_v.d2 & 0xDFFFFF00u) == 0xC2020200u);

  // Scalar-half patch preserves every vector bit (arbitrary synthetic 2-op vector slot).
  const wre::XenosAluWords synth_vec = {0xC80F0009u, 0x14334400u, 0x80097700u};
  const wre::XenosAluWords patched_s = wre::PatchScalarHalfPreservingVector(
      synth_vec, wre::kAluSclRcp, 3u, 0b1000u, true, 3u, wre::kSwizWWWW);
  CHECK((patched_s.d0 & 0x010F80FFu) == (synth_vec.d0 & 0x010F80FFu));
  CHECK((patched_s.d0 & 0xFEF07F00u) == ((3u << 8) | (0b1000u << 20) | (wre::kAluSclRcp << 26)));
  CHECK((patched_s.d1 & 0xFEFFFF00u) == (synth_vec.d1 & 0xFEFFFF00u));
  CHECK((patched_s.d1 & 0x010000FFu) == wre::kSwizWWWW);
  CHECK((patched_s.d2 & 0xDFFFFF00u) == (synth_vec.d2 & 0xDFFFFF00u));
  CHECK((patched_s.d2 & 0x200000FFu) == ((1u << 29) | 3u));
  // All-1s and all-0s bit-clearing / bit-preserving tests for PatchVectorHalfPreservingScalar.
  const wre::XenosAluWords all_ones = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
  const wre::XenosAluWords all_zeros = {0u, 0u, 0u};
  const wre::XenosAluWords v_from_ones = wre::PatchVectorHalfPreservingScalar(
      all_ones, wre::kAluVecMax, 4u, 0b1000u, true, 2u, wre::kSwizWWWW, true, 2u, wre::kSwizWWWW);
  CHECK((v_from_ones.d0 & 0xFEF07F80u) == 0xFEF07F80u);
  CHECK((v_from_ones.d0 & 0x010F007Fu) == (4u | (0b1000u << 16)));
  CHECK((v_from_ones.d1 & 0xF90000FFu) == 0xF90000FFu);
  CHECK((v_from_ones.d1 & 0x06FFFF00u) == ((wre::kSwizWWWW << 16) | (wre::kSwizWWWW << 8)));
  CHECK((v_from_ones.d2 & 0x200000FFu) == 0x200000FFu);
  CHECK((v_from_ones.d2 & 0xDFFFFF00u) == 0xC2020200u);

  const wre::XenosAluWords v_from_zeros = wre::PatchVectorHalfPreservingScalar(
      all_zeros, wre::kAluVecMax, 4u, 0b1000u, true, 2u, wre::kSwizWWWW, true, 2u, wre::kSwizWWWW);
  CHECK((v_from_zeros.d0 & 0xFEF07F80u) == 0u);
  CHECK((v_from_zeros.d0 & 0x010F007Fu) == (4u | (0b1000u << 16)));
  CHECK((v_from_zeros.d1 & 0xF90000FFu) == 0u);
  CHECK((v_from_zeros.d1 & 0x06FFFF00u) == ((wre::kSwizWWWW << 16) | (wre::kSwizWWWW << 8)));
  CHECK((v_from_zeros.d2 & 0x200000FFu) == 0u);
  CHECK((v_from_zeros.d2 & 0xDFFFFF00u) == 0xC2020200u);

  // All-1s and all-0s bit-clearing / bit-preserving tests for PatchScalarHalfPreservingVector.
  const wre::XenosAluWords s_from_ones = wre::PatchScalarHalfPreservingVector(
      all_ones, wre::kAluSclRcp, 3u, 0b1000u, true, 3u, wre::kSwizWWWW);
  CHECK((s_from_ones.d0 & 0x010F80FFu) == 0x010F80FFu);
  CHECK((s_from_ones.d0 & 0xFEF07F00u) == ((3u << 8) | (0b1000u << 20) | (wre::kAluSclRcp << 26)));
  CHECK((s_from_ones.d1 & 0xFEFFFF00u) == 0xFEFFFF00u);
  CHECK((s_from_ones.d1 & 0x010000FFu) == wre::kSwizWWWW);
  CHECK((s_from_ones.d2 & 0xDFFFFF00u) == 0xDFFFFF00u);
  CHECK((s_from_ones.d2 & 0x200000FFu) == ((1u << 29) | 3u));

  const wre::XenosAluWords s_from_zeros = wre::PatchScalarHalfPreservingVector(
      all_zeros, wre::kAluSclRcp, 3u, 0b1000u, true, 3u, wre::kSwizWWWW);
  CHECK((s_from_zeros.d0 & 0x010F80FFu) == 0u);
  CHECK((s_from_zeros.d0 & 0xFEF07F00u) == ((3u << 8) | (0b1000u << 20) | (wre::kAluSclRcp << 26)));
  CHECK((s_from_zeros.d1 & 0xFEFFFF00u) == 0u);
  CHECK((s_from_zeros.d1 & 0x010000FFu) == wre::kSwizWWWW);
  CHECK((s_from_zeros.d2 & 0xDFFFFF00u) == 0u);
  CHECK((s_from_zeros.d2 & 0x200000FFu) == ((1u << 29) | 3u));
}

void TestSyntheticWaterVertexShaderPatch() {
  // Build a synthetic Xenos VS container (zero retail bytes) filled with a deterministic sentinel pattern.
  std::vector<uint8_t> blob(wre::kWaterVsTotalSize, 0xA5u);
  wre::WriteBe32(blob, 4u, wre::kWaterVsHeaderSize);
  wre::WriteBe32(blob, 8u, wre::kWaterVsUcodeSize);
  // Seed slot 22 with an arbitrary synthetic scalar-only op and slot 25 with a synthetic export (with sdst_rel & smask set).
  const wre::XenosAluWords synth_s22 = {0xAC201900u, 0x0000005Au, 0x0200004Du};
  const wre::XenosAluWords synth_s25 = {
      3u | (1u << 14) | (1u << 15) | (0b0111u << 16) | (0b1000u << 20) | (wre::kAluSclRetainPrev << 26),
      (0xC0u << 8) | (0xC0u << 16),
      (19u << 8) | (19u << 16) | (wre::kAluVecMax << 24) | (1u << 30) | (1u << 31),
  };
  wre::WriteAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotSaveClipW, synth_s22);
  wre::WriteAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotExportO3, synth_s25);

  const std::vector<uint8_t> before = blob;
  CHECK(wre::PatchWaterVertexShaderInPlace(blob));

  // Verify exact patched slots.
  const auto s22 = wre::ReadAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotSaveClipW);
  CHECK((s22.d0 & 0xFEF07F80u) == (synth_s22.d0 & 0xFEF07F80u));
  CHECK((s22.d0 & 0x010F007Fu) == (4u | (0b1000u << 16)));
  CHECK(s22.d1 == 0x001B1B5Au);
  CHECK(s22.d2 == 0xC202024Du);

  const auto s25 = wre::ReadAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotExportO3);
  CHECK(s25.d0 == (3u | (1u << 15) | (0b1111u << 16) | (wre::kAluSclRetainPrev << 26)));
  CHECK(s25.d1 == 0x00000000u);
  CHECK(s25.d2 == synth_s25.d2);

  const auto s27 = wre::ReadAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotDropRcp);
  CHECK(s27.d0 == 0xC8000000u && s27.d1 == 0x00000000u && s27.d2 == 0xC2000000u);

  const auto s28 = wre::ReadAluSlot(blob, wre::kWaterVsHeaderSize, wre::kWaterVsSlotAddClipW);
  CHECK(s28.d0 == 0xC8030000u && s28.d1 == 0x00C51B00u && s28.d2 == 0xC0020200u);

  // Every byte outside slots 22, 25, 27, 28 must remain untouched (including header and slot 29).
  auto is_patched_vs_offset = [](std::size_t off) {
    for (uint32_t slot : {wre::kWaterVsSlotSaveClipW, wre::kWaterVsSlotExportO3,
                          wre::kWaterVsSlotDropRcp, wre::kWaterVsSlotAddClipW}) {
      const std::size_t lo = wre::kWaterVsHeaderSize + std::size_t(slot) * wre::kXenosAluSlotBytes;
      if (off >= lo && off < lo + wre::kXenosAluSlotBytes) return true;
    }
    return false;
  };
  for (std::size_t i = 0; i < blob.size(); ++i) {
    if (!is_patched_vs_offset(i)) {
      CHECK(blob[i] == before[i]);
    }
  }

  // Rejects bad container size or mismatched header/ucode sizes.
  std::vector<uint8_t> short_vs(wre::kWaterVsTotalSize - 4u, 0u);
  CHECK(!wre::PatchWaterVertexShaderInPlace(short_vs));
  std::vector<uint8_t> bad_vs_hdr = before;
  wre::WriteBe32(bad_vs_hdr, 4u, wre::kWaterVsHeaderSize - 4u);
  CHECK(!wre::PatchWaterVertexShaderInPlace(bad_vs_hdr));
  std::vector<uint8_t> bad_vs_ucode = before;
  wre::WriteBe32(bad_vs_ucode, 8u, wre::kWaterVsUcodeSize + 16u);
  CHECK(!wre::PatchWaterVertexShaderInPlace(bad_vs_ucode));

  // SHA-256 gate refuses synthetic non-retail blob.
  CHECK(wre::DeriveProjectiveWaterVertexShader(before).empty());
  CHECK(wre::DeriveProjectiveWaterVertexShader({}).empty());
}

void TestSyntheticWaterPixelShaderPatch() {
  std::vector<uint8_t> blob(wre::kWaterPsTotalSize, 0x5Au);
  wre::WriteBe32(blob, 4u, wre::kWaterPsHeaderSize);
  wre::WriteBe32(blob, 8u, wre::kWaterPsUcodeSize);
  wre::WriteBe32(blob, wre::kWaterPsConst255YOffset, 0u);
  const wre::XenosAluWords synth_s6 = {0xC80F0009u, 0x00334400u, 0x80097700u};
  wre::WriteAluSlot(blob, wre::kWaterPsHeaderSize, wre::kWaterPsSlotRcpClipW, synth_s6);

  const std::vector<uint8_t> before = blob;
  CHECK(wre::PatchWaterPixelShaderInPlace(blob));

  // Verify c255.y = 2.0f (0x40000000) and slots 6, 7, 8.
  CHECK(wre::ReadBe32(blob, wre::kWaterPsConst255YOffset) == 0x40000000u);

  const auto s6 = wre::ReadAluSlot(blob, wre::kWaterPsHeaderSize, wre::kWaterPsSlotRcpClipW);
  CHECK((s6.d0 & 0x010F80FFu) == (synth_s6.d0 & 0x010F80FFu));
  CHECK((s6.d0 & 0xFEF07F00u) == ((3u << 8) | (0b1000u << 20) | (wre::kAluSclRcp << 26)));
  CHECK(s6.d1 == 0x0033441Bu);
  CHECK(s6.d2 == 0xA0097703u);

  const auto s7 = wre::ReadAluSlot(blob, wre::kWaterPsHeaderSize, wre::kWaterPsSlotRippleMad);
  CHECK(s7.d0 == 0xC80C0001u && s7.d1 == 0x0006B16Cu && s7.d2 == 0x8B01FFFEu);

  const auto s8 = wre::ReadAluSlot(blob, wre::kWaterPsHeaderSize, wre::kWaterPsSlotDivideUv);
  CHECK(s8.d0 == 0xC8030001u && s8.d1 == 0x00B01B00u && s8.d2 == 0xC1010300u);

  // Every byte outside c255.y and slots 6, 7, 8 must remain untouched.
  auto is_patched_ps_offset = [](std::size_t off) {
    if (off >= wre::kWaterPsConst255YOffset && off < wre::kWaterPsConst255YOffset + 4u) return true;
    for (uint32_t slot : {wre::kWaterPsSlotRcpClipW, wre::kWaterPsSlotRippleMad, wre::kWaterPsSlotDivideUv}) {
      const std::size_t lo = wre::kWaterPsHeaderSize + std::size_t(slot) * wre::kXenosAluSlotBytes;
      if (off >= lo && off < lo + wre::kXenosAluSlotBytes) return true;
    }
    return false;
  };
  for (std::size_t i = 0; i < blob.size(); ++i) {
    if (!is_patched_ps_offset(i)) {
      CHECK(blob[i] == before[i]);
    }
  }

  // Rejects wrong length / wrong header or ucode sizes / wrong SHA-256.
  std::vector<uint8_t> short_ps(wre::kWaterPsTotalSize - 4u, 0u);
  CHECK(!wre::PatchWaterPixelShaderInPlace(short_ps));
  std::vector<uint8_t> bad_ps_hdr = before;
  wre::WriteBe32(bad_ps_hdr, 4u, wre::kWaterPsHeaderSize - 4u);
  CHECK(!wre::PatchWaterPixelShaderInPlace(bad_ps_hdr));
  std::vector<uint8_t> bad_ps_ucode = before;
  wre::WriteBe32(bad_ps_ucode, 8u, wre::kWaterPsUcodeSize + 16u);
  CHECK(!wre::PatchWaterPixelShaderInPlace(bad_ps_ucode));
  CHECK(wre::DeriveProjectiveWaterPixelShader(before).empty());
  CHECK(wre::DeriveProjectiveWaterPixelShader({}).empty());
}

void TestHiResReflectionEdramAndRedirects() {
  CHECK(wre::ComputeEdramTileCount32bpp(0u, 512u) == 0u);
  CHECK(wre::ComputeEdramTileCount32bpp(512u, 0u) == 0u);
  CHECK(wre::ComputeEdramTileCount32bpp(256u, 256u) == 64u);
  CHECK(wre::ComputeEdramTileCount32bpp(512u, 512u) == 224u);
  // Overflow / wrap-around saturation checks (no 32-bit unsigned wrap to small values).
  CHECK(wre::ComputeEdramTileCount32bpp(0xFFFFFFFFu, 16u) > wre::kXbox360EdramTotalTiles);
  CHECK(wre::ComputeEdramTileCount32bpp(0xFFFFFFB1u, 16u) > wre::kXbox360EdramTotalTiles);
  CHECK(wre::ComputeEdramTileCount32bpp(0x8000000u, 0x8000u) == 3435974656u);
  CHECK(wre::ComputeEdramTileCount32bpp(0x8000000u, 0x10000u) == 0xFFFFFFFFu);

  // Bases below kMinSafeHiResEdramBase (1472) are lifted to 1472 when 1472 + pair_tiles <= 2048 so a
  // later 1x->2x MSAA switch (1440->1472) can never overlap the allocated 512x512 targets.
  const auto fit_zero = wre::ComputeHiResReflectionEdramLayout(0u, 512u, 512u);
  CHECK(fit_zero.fits && fit_zero.color_base == 1472u && fit_zero.depth_base == 1696u &&
        fit_zero.total_tiles == 448u);

  const auto fit_1440 = wre::ComputeHiResReflectionEdramLayout(1440u, 512u, 512u);
  CHECK(fit_1440.fits && fit_1440.color_base == 1472u && fit_1440.depth_base == 1696u &&
        fit_1440.total_tiles == 448u);

  const auto fit_exact = wre::ComputeHiResReflectionEdramLayout(1600u, 512u, 512u);
  CHECK(fit_exact.fits && fit_exact.color_base == 1600u && fit_exact.depth_base == 1824u &&
        fit_exact.total_tiles == 448u);

  const auto nofit_1601 = wre::ComputeHiResReflectionEdramLayout(1601u, 512u, 512u);
  CHECK(!nofit_1601.fits && nofit_1601.total_tiles == 448u);
  const auto nofit_2049 = wre::ComputeHiResReflectionEdramLayout(2049u, 512u, 512u);
  CHECK(!nofit_2049.fits && nofit_2049.total_tiles == 448u);
  CHECK(!wre::ComputeHiResReflectionEdramLayout(0u, 2048u, 2048u).fits);
  CHECK(!wre::ComputeHiResReflectionEdramLayout(0u, 0xFFFFFFFFu, 16u).fits);
  CHECK(!wre::ComputeHiResReflectionEdramLayout(0u, 0x8000000u, 0x8000u).fits);

  // Runtime base safety check against live DAT_83579c48.
  CHECK(wre::CanUseHiResReflectionAtEdramBase(1440u, 1472u));
  CHECK(wre::CanUseHiResReflectionAtEdramBase(1472u, 1472u));
  CHECK(!wre::CanUseHiResReflectionAtEdramBase(1473u, 1472u));

  // Resolve and bind redirect predicates.
  CHECK(wre::ShouldRedirectWaterResolveTarget(true, wre::kMirrorPassObjAddr, 0x10002000u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterResolveTarget(false, wre::kMirrorPassObjAddr, 0x10002000u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterResolveTarget(true, 0x82E6EE90u, 0x10002000u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterResolveTarget(true, wre::kMirrorPassObjAddr, 0u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterResolveTarget(true, wre::kMirrorPassObjAddr, 0x10002000u, 0u));

  CHECK(wre::ShouldRedirectWaterBindTexture(0x10002000u, 0x10002000u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterBindTexture(0x10002000u, 0x10003000u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterBindTexture(0u, 0u, 0x40100000u));
  CHECK(!wre::ShouldRedirectWaterBindTexture(0x10002000u, 0x10002000u, 0u));
}

void TestHiResReflectionPassGuard() {
  std::array<uint8_t, 16> fields{};
  wre::WriteBe32(fields, 0u, 256u);
  wre::WriteBe32(fields, 4u, 256u);
  wre::WriteBe32(fields, 8u, 0x40010000u);
  wre::WriteBe32(fields, 12u, 0x40020000u);
  const std::array<uint8_t, 16> retail = fields;

  bool active = false;
  struct Ann {
    uint8_t* ptr;
    std::size_t len;
    uint32_t width_before;
  };
  std::vector<Ann> anns;
  auto announce = [&](uint8_t* p, std::size_t n) {
    anns.push_back({p, n, wre::ReadBe32(std::span<const uint8_t>(p, n), 0u)});
  };

  {
    wre::HiResReflectionPassGuard outer(fields.data(), 512u, 0x40030000u, 0x40040000u, &active, announce);
    CHECK(outer.engaged());
    CHECK(active);
    CHECK(wre::ReadBe32(fields, 0u) == 512u);
    CHECK(wre::ReadBe32(fields, 4u) == 512u);
    CHECK(wre::ReadBe32(fields, 8u) == 0x40030000u);
    CHECK(wre::ReadBe32(fields, 12u) == 0x40040000u);
    CHECK(anns.size() == 1u && anns[0].ptr == fields.data() && anns[0].len == 16u &&
          anns[0].width_before == 256u);

    // Nested (re-entrant) guard must be a no-op and preserve the active state.
    wre::HiResReflectionPassGuard inner(fields.data(), 1024u, 0x40050000u, 0x40060000u, &active, announce);
    CHECK(!inner.engaged());
    CHECK(active);
    CHECK(wre::ReadBe32(fields, 0u) == 512u);
    CHECK(anns.size() == 1u);
  }

  CHECK(!active);
  CHECK(fields == retail);
  CHECK(anns.size() == 2u && anns[1].ptr == fields.data() && anns[1].len == 16u &&
        anns[1].width_before == 512u);

  // Exception safety restores retail fields and clears active flag.
  bool caught = false;
  try {
    wre::HiResReflectionPassGuard guard(fields.data(), 512u, 0x40030000u, 0x40040000u, &active, announce);
    CHECK(guard.engaged());
    throw std::runtime_error("simulated reflection pass error");
  } catch (const std::runtime_error&) {
    caught = true;
  }
  CHECK(caught);
  CHECK(!active);
  CHECK(fields == retail);

  // Zero-target / null-pointer calls are no-ops.
  std::size_t before_anns = anns.size();
  {
    wre::HiResReflectionPassGuard g1(nullptr, 512u, 0x40030000u, 0x40040000u, &active, announce);
    wre::HiResReflectionPassGuard g2(fields.data(), 0u, 0x40030000u, 0x40040000u, &active, announce);
    wre::HiResReflectionPassGuard g3(fields.data(), 512u, 0u, 0x40040000u, &active, announce);
    wre::HiResReflectionPassGuard g4(fields.data(), 512u, 0x40030000u, 0u, &active, announce);
    CHECK(!g1.engaged() && !g2.engaged() && !g3.engaged() && !g4.engaged());
  }
  CHECK(anns.size() == before_anns);
  CHECK(fields == retail);
}

}  // namespace

int main() {
  TestConstants();
  TestShouldOverridePredicate();
  TestSkipCasesTouchNothing();
  TestSuppressRecordingGuardDirect();
  TestRecordingActiveSuppressesAnnouncesAndRestores();
  TestRecordingInactiveAvoidsWriteAndAnnounce();
  TestExceptionSafetyRestoresRecording();
  TestSimulatedRetailBindOverrideAndFlush();
  TestSwizzleAndAluEncoders();
  TestSyntheticWaterVertexShaderPatch();
  TestSyntheticWaterPixelShaderPatch();
  TestHiResReflectionEdramAndRedirects();
  TestHiResReflectionPassGuard();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
