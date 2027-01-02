#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <vector>

#include "../../src/doa4_audio_guard.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check((x), #x, __LINE__)

using namespace doa4::audio_guard;

void StoreBeF32(uint8_t* p, float v) {
  uint32_t u = 0;
  std::memcpy(&u, &v, 4);
  p[0] = uint8_t(u >> 24);
  p[1] = uint8_t(u >> 16);
  p[2] = uint8_t(u >> 8);
  p[3] = uint8_t(u);
}

float LoadBeF32(const uint8_t* p) {
  const uint32_t u = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  float v = 0.0f;
  std::memcpy(&v, &u, 4);
  return v;
}

void TestVoiceInitResultCheck() {
  CHECK(VoiceInitSucceeded(0u));
  CHECK(VoiceInitSucceeded(42u));
  CHECK(VoiceInitSucceeded(0x7FFFFFFFu));
  // Wrapping 32-bit voice handle counter past 2^31 must still be accepted as valid handles.
  CHECK(VoiceInitSucceeded(0x80000001u));
  CHECK(VoiceInitSucceeded(0xFFFFFFFEu));
  // Original DOA4 bug: snd_AllocVoiceNodesForSource only checked != -1, linking freed nodes on E_FAIL!
  CHECK(!VoiceInitSucceeded(0xFFFFFFFFu));  // -1
  CHECK(!VoiceInitSucceeded(0x80004005u));  // E_FAIL (bank unload / wavebank not prepared)
}

void TestStereoSpreadSanitize() {
  // Non-stereo voices are untouched.
  CHECK(SanitizeStereoSpread(0u, 0.0f) == 0.0f);
  CHECK(SanitizeStereoSpread(0u, -1.0f) == -1.0f);
  // Stereo 3D voices with spread == 0.0f (Safari E[367,370], Heliport, Gambler's Paradise, etc.)
  // must be clamped above 0 so 1.0f / spread never produces +INF.
  CHECK(SanitizeStereoSpread(1u, 0.0f) == kMinStereoSpread);
  CHECK(SanitizeStereoSpread(1u, -0.5f) == kMinStereoSpread);
  CHECK(SanitizeStereoSpread(1u, std::numeric_limits<float>::quiet_NaN()) == kMinStereoSpread);
  CHECK(SanitizeStereoSpread(1u, std::numeric_limits<float>::infinity()) == kMinStereoSpread);
  CHECK(SanitizeStereoSpread(1u, 0.25f) == 0.25f);
  CHECK(SanitizeStereoSpread(1u, 1.0f) == 1.0f);
}

void TestPendingVoiceReapDecision() {
  const uint32_t wb = 0x41234000u;
  // state == 2 (pending start, no XACT stop notification registered) must be marked handle=-1 on wavebank destroy.
  CHECK(ShouldMarkPendingVoiceForReap(wb, wb, 2u));
  CHECK(!ShouldMarkPendingVoiceForReap(wb, wb, 3u));   // running voice has XACT stop event
  CHECK(!ShouldMarkPendingVoiceForReap(wb, wb, 4u));   // already stopped
  CHECK(!ShouldMarkPendingVoiceForReap(wb + 0x100u, wb, 2u));
  CHECK(!ShouldMarkPendingVoiceForReap(0u, 0u, 2u));
}

void TestAvatarTvLifecycleDecisions() {
  // Phase-1 transition during Avatar TV stops stale stage voices.
  CHECK(ShouldStopAvatarTvStageVoices(1u, 0u, 1u));
  CHECK(ShouldStopAvatarTvStageVoices(1u, 2u, 1u));
  CHECK(!ShouldStopAvatarTvStageVoices(1u, 1u, 1u));   // already phase 1
  CHECK(!ShouldStopAvatarTvStageVoices(2u, 1u, 1u));   // not phase 1
  CHECK(!ShouldStopAvatarTvStageVoices(1u, 0u, 0u));   // normal fight already handles it natively

  // Stale reverb DSP inherited from Biolab/Great Hall/Nassau on Avatar TV.
  CHECK(ShouldResetStaleAvatarTvReverb(1u, 1u));
  CHECK(!ShouldResetStaleAvatarTvReverb(1u, 0u));
  CHECK(!ShouldResetStaleAvatarTvReverb(0u, 1u));
}

void TestAvatarTvStopRangesPreserveLobbyAudio() {
  // sub_8277B660 filter semantics:
  //   mode 5 = inclusive [min, max]
  //   mode 6 = exclusive (< min || > max)
  CHECK(VoiceFilterMatches(0x30000001u, 0x30000000u, 0x3FFFFFFFu, 5u));
  CHECK(!VoiceFilterMatches(0x90000001u, 0x30000000u, 0x3FFFFFFFu, 5u));
  CHECK(!VoiceFilterMatches(0x30000001u, 0x30000000u, 0x3FFFFFFFu, 6u));
  CHECK(VoiceFilterMatches(0x90000001u, 0x30000000u, 0x3FFFFFFFu, 6u));

  // Avatar TV phase-1 reset must use inclusive mode 5 ranges that stop stage/fight cues
  // while preserving 0x3xxxxxxx, 0x7xxxxxxx (lobby avatars), 0x9xxxxxxx (lobby BGM/ambient),
  // and 0xFxxxxxxx (matching snd_StopAllSounds 0x82541DE0 + keeping 0x3xxxxxxx).
  CHECK(kAvatarTvStopFilterMode == 5u);

  // Lobby music & ambient cues (0x90000000..0x9FFFFFFF) MUST NOT be stopped.
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x90000000u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x90010001u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x9FFFFFFFu));

  // Lobby avatar voices/SFX (0x70000000..0x7FFFFFFF) MUST NOT be stopped.
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x70000000u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x70020005u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x7FFFFFFFu));

  // Persistent/UI 0x3xxxxxxx and 0xFxxxxxxx cues MUST NOT be stopped.
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x30000000u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x30000123u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0x3FFFFFFFu));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0xF0000000u));
  CHECK(!ShouldAvatarTvPhaseResetStopCue(0xFFFFFFFFu));

  // Fight / stage cues in 0x0..0x2, 0x4..0x6, 0x8, 0xA..0xE MUST be stopped.
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x00000000u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x10000042u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x2FFFFFFFu));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x40000000u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x6FFFFFFFu));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x80000000u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x80010018u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0x8FFFFFFFu));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0xA0000000u));
  CHECK(ShouldAvatarTvPhaseResetStopCue(0xEFFFFFFFu));
}

void TestReverbBufferSanitizer() {
  std::vector<uint8_t> mem(4096, 0);
  const uint32_t ptrs[5] = {64u, 128u, 192u, 256u, 320u};
  // Finite audio passes untouched.
  for (int ch = 0; ch < 5; ++ch) {
    for (uint32_t i = 0; i < 8; ++i) {
      StoreBeF32(mem.data() + ptrs[ch] + i * 4u, 0.25f * float(ch + 1));
    }
  }
  CHECK(!SanitizeBigEndianReverbBuffers(mem.data(), ptrs, 8u, uint32_t(mem.size())));
  CHECK(LoadBeF32(mem.data() + ptrs[0]) == 0.25f);
  CHECK(LoadBeF32(mem.data() + ptrs[4]) == 1.25f);

  // Inject a single NaN in channel 3 sample 5 -> all 5 channels zeroed and returns true.
  StoreBeF32(mem.data() + ptrs[3] + 5u * 4u, std::numeric_limits<float>::quiet_NaN());
  CHECK(SanitizeBigEndianReverbBuffers(mem.data(), ptrs, 8u, uint32_t(mem.size())));
  for (int ch = 0; ch < 5; ++ch) {
    for (uint32_t i = 0; i < 8; ++i) {
      CHECK(LoadBeF32(mem.data() + ptrs[ch] + i * 4u) == 0.0f);
    }
  }

  // Inject +Inf in channel 0 sample 0 -> returns true and zeroes.
  StoreBeF32(mem.data() + ptrs[0], std::numeric_limits<float>::infinity());
  CHECK(SanitizeBigEndianReverbBuffers(mem.data(), ptrs, 8u, uint64_t(mem.size())));
  CHECK(LoadBeF32(mem.data() + ptrs[0]) == 0.0f);
}

// Mapped output channels need not share a common host base.
void TestTranslatedReverbChannels() {
  uint8_t first[8]{}, second[8]{}, unrelated[8]{};
  StoreBeF32(first, 0.5f);
  StoreBeF32(second, std::numeric_limits<float>::quiet_NaN());
  StoreBeF32(unrelated, 0.75f);
  uint8_t* channels[5]{first, nullptr, second, nullptr, nullptr};
  int announced = 0;
  CHECK(SanitizeBigEndianReverbChannels(channels, 2, [&](uint8_t* ptr, size_t bytes) {
    CHECK(ptr == first || ptr == second);
    CHECK(bytes == 8);
    ++announced;
  }));
  CHECK(announced == 2);
  CHECK(LoadBeF32(first) == 0.0f);
  CHECK(LoadBeF32(second) == 0.0f);
  CHECK(LoadBeF32(unrelated) == 0.75f);
}

}  // namespace

int main() {
  TestVoiceInitResultCheck();
  TestStereoSpreadSanitize();
  TestPendingVoiceReapDecision();
  TestAvatarTvLifecycleDecisions();
  TestAvatarTvStopRangesPreserveLobbyAudio();
  TestReverbBufferSanitizer();
  TestTranslatedReverbChannels();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
