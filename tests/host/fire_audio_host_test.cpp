// Host test for src/doa4_fire_audio.h (13% reduced level on DOATEC Great Hall Burning fire cues
// and 50% reduced level on Tritower Heliport Burning/Inferno fire/explosion/helicopter cues;
// all other cues untouched).
#include "../../src/doa4_fire_audio.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

namespace fa = doa4::fire_audio;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(expr)) {                                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);                 \
      ++g_failures;                                                               \
    }                                                                             \
  } while (0)

void WriteBe32(uint8_t* base, uint32_t addr, uint32_t val) {
  base[addr + 0] = static_cast<uint8_t>(val >> 24);
  base[addr + 1] = static_cast<uint8_t>(val >> 16);
  base[addr + 2] = static_cast<uint8_t>(val >> 8);
  base[addr + 3] = static_cast<uint8_t>(val);
}

uint32_t ReadBe32(const uint8_t* base, uint32_t addr) {
  return (uint32_t(base[addr + 0]) << 24) | (uint32_t(base[addr + 1]) << 16) |
         (uint32_t(base[addr + 2]) << 8) | uint32_t(base[addr + 3]);
}

void WriteBeFloat(uint8_t* base, uint32_t addr, float f) {
  WriteBe32(base, addr, std::bit_cast<uint32_t>(f));
}

float ReadBeFloat(const uint8_t* base, uint32_t addr) {
  return std::bit_cast<float>(ReadBe32(base, addr));
}

struct NodeInit {
  uint32_t addr;
  uint32_t handle;
  uint32_t cue_id;
  uint32_t state;
  float volume;
  uint32_t next;
};

void WriteNode(uint8_t* base, const NodeInit& n) {
  WriteBe32(base, n.addr + fa::kVoiceNodeHandleOff, n.handle);
  WriteBe32(base, n.addr + fa::kVoiceNodeCueIdOff, n.cue_id);
  WriteBe32(base, n.addr + fa::kVoiceNodeStateOff, n.state);
  WriteBeFloat(base, n.addr + fa::kVoiceNodeVolumeOff, n.volume);
  WriteBe32(base, n.addr + fa::kVoiceNodeNextOff, n.next);
}

bool ApproxEqual(float a, float b, float eps = 1e-6f) { return std::fabs(a - b) <= eps; }

void TestCueClassification() {
  // DOATEC Great Hall Burning fire cues -> 13% reduced (0.87f).
  CHECK(fa::IsFireStageNoiseCue(fa::kCueGreatHallBurnBack));
  CHECK(fa::IsFireStageNoiseCue(fa::kCueGreatHallBurnFront));
  CHECK(fa::FireStageNoiseGainScale(fa::kCueGreatHallBurnBack) == 0.87f);
  CHECK(fa::FireStageNoiseGainScale(fa::kCueGreatHallBurnFront) == 0.87f);

  // Tritower Heliport Burning/Inferno fire, timed building explosions, and helicopter cues -> 50% reduced (0.50f).
  CHECK(fa::IsFireStageNoiseCue(fa::kCueHeliportBurnLfe));
  CHECK(fa::IsFireStageNoiseCue(fa::kCueHeliportBurnStereo));
  CHECK(fa::IsFireStageNoiseCue(fa::kCueHeliportExpLfe));
  CHECK(fa::IsFireStageNoiseCue(fa::kCueHeliportExpStereo));
  CHECK(fa::FireStageNoiseGainScale(fa::kCueHeliportBurnLfe) == 0.50f);
  CHECK(fa::FireStageNoiseGainScale(fa::kCueHeliportBurnStereo) == 0.50f);
  CHECK(fa::FireStageNoiseGainScale(fa::kCueHeliportExpLfe) == 0.50f);
  CHECK(fa::FireStageNoiseGainScale(fa::kCueHeliportExpStereo) == 0.50f);
  for (uint32_t c = fa::kCueHeliportHeliFirst; c <= fa::kCueHeliportHeliLast; ++c) {
    CHECK(fa::IsFireStageNoiseCue(c));
    CHECK(fa::FireStageNoiseGainScale(c) == 0.50f);
  }

  // All other Stage 0x0D (DOATEC Great Hall) cues MUST stay at 1.0f.
  for (uint32_t c = 0x300D0002u; c <= 0x300D0010u; ++c) {
    CHECK(!fa::IsFireStageNoiseCue(c));
    CHECK(fa::FireStageNoiseGainScale(c) == 1.0f);
  }

  // Non-burning Stage 0x25 cues (alpha voice, ambience, electric arcs, electric rope dangerzone 0x30250010,
  // and sentinel 0x30250024) MUST stay at 1.0f.
  for (uint32_t c = 0x30250000u; c <= 0x3025000Bu; ++c) {
    CHECK(!fa::IsFireStageNoiseCue(c));
    CHECK(fa::FireStageNoiseGainScale(c) == 1.0f);
  }
  CHECK(!fa::IsFireStageNoiseCue(0x30250010u));  // hel_danger (electric rope dangerzone)
  CHECK(fa::FireStageNoiseGainScale(0x30250010u) == 1.0f);
  CHECK(!fa::IsFireStageNoiseCue(0x30250024u));
  CHECK(fa::FireStageNoiseGainScale(0x30250024u) == 1.0f);

  // Other stages, UI, fighter SFX, and BGM cues MUST stay at 1.0f.
  CHECK(!fa::IsFireStageNoiseCue(0x00000000u));
  CHECK(!fa::IsFireStageNoiseCue(0x300F0000u));  // Ninja Hideout (torches)
  CHECK(!fa::IsFireStageNoiseCue(0x400000B6u));  // UI SFX
  CHECK(!fa::IsFireStageNoiseCue(0x8000001Fu));  // BGM
  CHECK(!fa::IsFireStageNoiseCue(0xFFFFFFFFu));

  CHECK(fa::kGreatHallFireGainScale == 0.87f);
  CHECK(fa::kHeliportFireGainScale == 0.50f);
}

void TestResolveVoiceBankBounds() {
  std::vector<uint8_t> mem(0x30000u, 0);
  const uint64_t limit = mem.size();
  constexpr uint32_t kEngine = 0x10000u;
  constexpr uint32_t kBank = 0x11000u;

  CHECK(!fa::ResolveVoiceBank(nullptr, kEngine, limit).has_value());
  CHECK(!fa::ResolveVoiceBank(mem.data(), 0u, limit).has_value());
  CHECK(!fa::ResolveVoiceBank(mem.data(), fa::kGuestAddrMin - 4u, limit).has_value());
  CHECK(!fa::ResolveVoiceBank(mem.data(), kEngine + 2u, limit).has_value());  // unaligned

  WriteBe32(mem.data(), kEngine + fa::kSndEngineVoiceBankOff, 0u);
  CHECK(!fa::ResolveVoiceBank(mem.data(), kEngine, limit).has_value());

  WriteBe32(mem.data(), kEngine + fa::kSndEngineVoiceBankOff, kBank + 2u);
  CHECK(!fa::ResolveVoiceBank(mem.data(), kEngine, limit).has_value());

  WriteBe32(mem.data(), kEngine + fa::kSndEngineVoiceBankOff, static_cast<uint32_t>(limit));
  CHECK(!fa::ResolveVoiceBank(mem.data(), kEngine, limit).has_value());

  WriteBe32(mem.data(), kEngine + fa::kSndEngineVoiceBankOff, kBank);
  CHECK(fa::ResolveVoiceBank(mem.data(), kEngine, limit) == kBank);

  CHECK(fa::detail::ValidRange(0xE0010000u, fa::kVoiceNodeSize, fa::kGuestFlatEnd));
}

void TestGreatHallAndHeliportAttenuationAndExactRestore() {
  std::vector<uint8_t> mem(0x40000u, 0);
  const uint64_t limit = mem.size();
  constexpr uint32_t kEngine = 0x10000u;
  constexpr uint32_t kBank = 0x11000u;
  constexpr uint32_t kHead = 0x12000u;
  constexpr uint32_t kNodeBase = 0x12400u;
  constexpr uint32_t kStride = fa::kVoiceNodeSize;

  WriteBe32(mem.data(), kEngine + fa::kSndEngineVoiceBankOff, kBank);
  WriteBe32(mem.data(), kBank + fa::kVoiceBankListHeadOff, kHead);

  const std::vector<NodeInit> nodes = {
      // 0: DOATEC Great Hall front fire (active -> 0.87f)
      {kNodeBase + 0 * kStride, 10u, fa::kCueGreatHallBurnFront, 3u, 0.75f, kNodeBase + 1 * kStride},
      // 1: DOATEC Great Hall back fire (active -> 0.87f)
      {kNodeBase + 1 * kStride, 11u, fa::kCueGreatHallBurnBack, 3u, 0.15f, kNodeBase + 2 * kStride},
      // 2: DOATEC Great Hall glass break (non-fire -> untouched)
      {kNodeBase + 2 * kStride, 12u, 0x300D0004u, 3u, 0.60f, kNodeBase + 3 * kStride},
      // 3: Heliport fire stereo (active -> 0.50f)
      {kNodeBase + 3 * kStride, 13u, fa::kCueHeliportBurnStereo, 3u, 0.40f, kNodeBase + 4 * kStride},
      // 4: Heliport fire LFE (active -> 0.50f)
      {kNodeBase + 4 * kStride, 14u, fa::kCueHeliportBurnLfe, 2u, 0.10f, kNodeBase + 5 * kStride},
      // 5: Heliport dangerzone (non-fire -> untouched)
      {kNodeBase + 5 * kStride, 15u, 0x30250010u, 3u, 0.80f, kNodeBase + 6 * kStride},
      // 6: Heliport timed building explosion stereo (Burning event -> 0.50f)
      {kNodeBase + 6 * kStride, 16u, fa::kCueHeliportExpStereo, 3u, 0.50f, kNodeBase + 7 * kStride},
      // 7: Heliport evacuating helicopter flight (Burning event -> 0.50f)
      {kNodeBase + 7 * kStride, 17u, 0x30250015u, 3u, 0.80f, kNodeBase + 8 * kStride},
      // 8: Skipped state==1 Heliport fire node -> untouched
      {kNodeBase + 8 * kStride, 18u, fa::kCueHeliportBurnStereo, 1u, 0.40f, kNodeBase + 9 * kStride},
      // 9: Invalid handle==-1 Great Hall fire node -> untouched
      {kNodeBase + 9 * kStride, 0xFFFFFFFFu, fa::kCueGreatHallBurnFront, 3u, 0.75f, kNodeBase + 10 * kStride},
      // 10: Zero-volume fire node -> untouched
      {kNodeBase + 10 * kStride, 19u, fa::kCueHeliportBurnStereo, 3u, 0.0f, kNodeBase + 11 * kStride},
      // 11: NaN-volume fire node -> untouched
      {kNodeBase + 11 * kStride, 20u, fa::kCueGreatHallBurnFront, 3u, std::numeric_limits<float>::quiet_NaN(),
       kNodeBase + 12 * kStride},
      // 12: Heliport stage ambience (always plays on normal too -> untouched)
      {kNodeBase + 12 * kStride, 21u, 0x30250002u, 3u, 0.35f, 0u},
  };
  WriteBe32(mem.data(), kHead + fa::kVoiceNodeNextOff, nodes[0].addr);
  for (const auto& n : nodes) WriteNode(mem.data(), n);

  std::vector<uint32_t> orig_bits;
  for (const auto& n : nodes) {
    orig_bits.push_back(ReadBe32(mem.data(), n.addr + fa::kVoiceNodeVolumeOff));
  }

  fa::FireVoiceAttenuator atten;
  for (int tick = 0; tick < 5; ++tick) {
    const size_t n_scaled = atten.Apply(mem.data(), kBank, limit);
    CHECK(n_scaled == 6u);
    CHECK(atten.active_count() == 6u);

    // DOATEC Great Hall fire nodes -> 13% reduced (0.87f).
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[0].addr + fa::kVoiceNodeVolumeOff), 0.75f * 0.87f));
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[1].addr + fa::kVoiceNodeVolumeOff), 0.15f * 0.87f));
    // Tritower Heliport fire, timed explosion, and helicopter nodes -> 50% reduced (0.50f).
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[3].addr + fa::kVoiceNodeVolumeOff), 0.40f * 0.50f));
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[4].addr + fa::kVoiceNodeVolumeOff), 0.10f * 0.50f));
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[6].addr + fa::kVoiceNodeVolumeOff), 0.50f * 0.50f));
    CHECK(ApproxEqual(ReadBeFloat(mem.data(), nodes[7].addr + fa::kVoiceNodeVolumeOff), 0.80f * 0.50f));

    // All non-matching (glass, hel_danger, ambience), skipped, invalid-handle, zero, and NaN nodes stay untouched.
    for (size_t idx : {size_t(2), size_t(5), size_t(8), size_t(9), size_t(10), size_t(11), size_t(12)}) {
      CHECK(ReadBe32(mem.data(), nodes[idx].addr + fa::kVoiceNodeVolumeOff) == orig_bits[idx]);
    }

    atten.Restore(mem.data());
    CHECK(atten.active_count() == 0u);

    for (size_t i = 0; i < nodes.size(); ++i) {
      CHECK(ReadBe32(mem.data(), nodes[i].addr + fa::kVoiceNodeVolumeOff) == orig_bits[i]);
    }
  }
}

void TestCyclicListDoesNotDoubleScale() {
  std::vector<uint8_t> mem(0x30000u, 0);
  const uint64_t limit = mem.size();
  constexpr uint32_t kBank = 0x11000u;
  constexpr uint32_t kHead = 0x12000u;
  constexpr uint32_t kN0 = 0x12400u;
  constexpr uint32_t kN1 = 0x12800u;

  WriteBe32(mem.data(), kBank + fa::kVoiceBankListHeadOff, kHead);
  WriteBe32(mem.data(), kHead + fa::kVoiceNodeNextOff, kN0);
  // Intentional cycle: kN0 -> kN1 -> kN0
  WriteNode(mem.data(), {kN0, 1u, fa::kCueHeliportBurnStereo, 3u, 0.40f, kN1});
  WriteNode(mem.data(), {kN1, 2u, fa::kCueGreatHallBurnFront, 3u, 0.75f, kN0});

  const uint32_t orig0 = ReadBe32(mem.data(), kN0 + fa::kVoiceNodeVolumeOff);
  const uint32_t orig1 = ReadBe32(mem.data(), kN1 + fa::kVoiceNodeVolumeOff);

  fa::FireVoiceAttenuator atten;
  CHECK(atten.Apply(mem.data(), kBank, limit) == 2u);
  CHECK(ApproxEqual(ReadBeFloat(mem.data(), kN0 + fa::kVoiceNodeVolumeOff), 0.40f * 0.50f));
  CHECK(ApproxEqual(ReadBeFloat(mem.data(), kN1 + fa::kVoiceNodeVolumeOff), 0.75f * 0.87f));

  atten.Restore(mem.data());
  CHECK(ReadBe32(mem.data(), kN0 + fa::kVoiceNodeVolumeOff) == orig0);
  CHECK(ReadBe32(mem.data(), kN1 + fa::kVoiceNodeVolumeOff) == orig1);
}

void TestModeGatingExcludesStoryAndCutscenes() {
  // Story Mode (mode 3) and any active Story/RTM cutscene (rtm != 0) MUST keep original retail levels.
  CHECK(!fa::ShouldAttenuateForMode(fa::kGameModeStory, 0u));
  CHECK(!fa::ShouldAttenuateForMode(fa::kGameModeStory, 1u));
  CHECK(!fa::ShouldAttenuateForMode(2u, 1u));    // RTM cutscene from menu/gallery
  CHECK(!fa::ShouldAttenuateForMode(5u, 1u));    // RTM active overrides any mode
  CHECK(!fa::ShouldAttenuateForMode(0x13u, 1u)); // Movie Theater / Gallery RTM
  CHECK(!fa::ShouldAttenuateForMode(5u, 2u));    // Any non-zero RTM flag stays untouched

  // Non-Story modes with no RTM active MUST attenuate:
  // Stage Select preview (2), Time Attack (4), Offline/Online Versus (5), Survival / Online Survival (6),
  // Team Battle (8), Sparring/Training (9..12), Watch/Replays (13..16).
  for (uint8_t mode : {uint8_t(0u), uint8_t(1u), uint8_t(2u), uint8_t(4u), uint8_t(5u), uint8_t(6u), uint8_t(8u),
                       uint8_t(9u), uint8_t(10u), uint8_t(11u), uint8_t(12u), uint8_t(13u), uint8_t(14u),
                       uint8_t(15u), uint8_t(16u)}) {
    CHECK(fa::ShouldAttenuateForMode(mode, 0u));
  }

  // Guest-memory wrapper checks (bounds, null, Story, RTM, Versus).
  std::vector<uint8_t> mem(0x2000u, 0);
  constexpr uint32_t kModeOff = 0x100u;
  constexpr uint32_t kRtmOff = 0x104u;

  CHECK(!fa::ShouldAttenuateGuest(nullptr));
  CHECK(!fa::ShouldAttenuateGuest(mem.data(), mem.size()));  // guest_limit smaller than 0x83035CC0
  CHECK(!fa::ShouldAttenuateGuestAt(nullptr, kModeOff, kRtmOff, mem.size()));
  CHECK(!fa::ShouldAttenuateGuestAt(mem.data(), uint32_t(mem.size()), kRtmOff, mem.size()));
  CHECK(!fa::ShouldAttenuateGuestAt(mem.data(), kModeOff, uint32_t(mem.size()), mem.size()));

  mem[kModeOff] = 5u;  // Versus
  mem[kRtmOff] = 0u;
  CHECK(fa::ShouldAttenuateGuestAt(mem.data(), kModeOff, kRtmOff, mem.size()));

  mem[kModeOff] = fa::kGameModeStory;  // Story Mode
  mem[kRtmOff] = 0u;
  CHECK(!fa::ShouldAttenuateGuestAt(mem.data(), kModeOff, kRtmOff, mem.size()));

  mem[kModeOff] = 5u;  // Versus mode byte, but RTM active
  mem[kRtmOff] = 1u;
  CHECK(!fa::ShouldAttenuateGuestAt(mem.data(), kModeOff, kRtmOff, mem.size()));
}

void TestNullAndInvalidPointers() {
  fa::FireVoiceAttenuator atten;
  CHECK(atten.Apply(nullptr, 0x11000u, 0x30000u) == 0u);
  atten.Restore(nullptr);
}

void TestPhysicalAliasMapping() {
  // Simulate a virtual engine/bank and non-flat high physical voice arena.
  constexpr uint32_t kEngine = 0x10000u, kBank = 0x20000u;
  constexpr uint32_t kHead = 0xE0000000u, kNode = 0xE0000220u;
  uint8_t engine[0x64]{}, bank[0x20]{}, head[fa::kVoiceNodeSize]{}, node[fa::kVoiceNodeSize]{};
  WriteBe32(engine, fa::kSndEngineVoiceBankOff, kBank);
  WriteBe32(bank, fa::kVoiceBankListHeadOff, kHead);
  WriteBe32(head, fa::kVoiceNodeNextOff, kNode);
  WriteBe32(node, fa::kVoiceNodeHandleOff, 42);
  WriteBe32(node, fa::kVoiceNodeCueIdOff, fa::kCueGreatHallBurnFront);
  WriteBeFloat(node, fa::kVoiceNodeVolumeOff, 1.0f);
  // An invalid next link must stop traversal without dereferencing it.
  WriteBe32(node, fa::kVoiceNodeNextOff, 0x00120013u);
  auto map = [&](uint32_t addr, uint32_t size, bool) -> uint8_t* {
    if (addr == kEngine && size <= sizeof(engine)) return engine;
    if (addr == kBank && size <= sizeof(bank)) return bank;
    if (addr == kHead && size <= sizeof(head)) return head;
    if (addr == kNode && size <= sizeof(node)) return node;
    return nullptr;
  };
  CHECK(fa::ResolveVoiceBankMapped(kEngine, map) == kBank);
  fa::FireVoiceAttenuator atten;
  CHECK(atten.ApplyMapped(kBank, map) == 1u);
  CHECK(ReadBeFloat(node, fa::kVoiceNodeVolumeOff) == 0.87f);
  atten.RestoreMapped(map);
  CHECK(ReadBeFloat(node, fa::kVoiceNodeVolumeOff) == 1.0f);
  CHECK(atten.active_count() == 0u);
}

}  // namespace

int main() {
  TestCueClassification();
  TestModeGatingExcludesStoryAndCutscenes();
  TestResolveVoiceBankBounds();
  TestGreatHallAndHeliportAttenuationAndExactRestore();
  TestCyclicListDoesNotDoubleScale();
  TestNullAndInvalidPointers();
  TestPhysicalAliasMapping();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
