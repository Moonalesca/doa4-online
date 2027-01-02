// Host test for src/doa4_streamer_mode.h (DOA4 Aerosmith cue, movie, Jukebox ID, and BGM source silencing).
#include "../../src/doa4_streamer_mode.h"

#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace sm = doa4::streamer_mode;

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

constexpr uint32_t kEngineAddr = 0x10000u;
constexpr uint32_t kManagerAddr = 0x12000u;
constexpr uint32_t kMemSize = 0x20000u;

void SetupSourceSlot(uint8_t* base, uint32_t manager, uint32_t idx, uint32_t in_use, uint32_t voice,
                     uint32_t cue_id, uint32_t vol_bits) {
  const uint32_t src = manager + sm::kBgmManagerSourcesOff + idx * sm::kBgmSourceStride;
  WriteBe32(base, src + sm::kBgmSourceInUseOff, in_use);
  WriteBe32(base, src + sm::kBgmSourceVolumeOff, vol_bits);
  WriteBe32(base, src + sm::kBgmSourceVoiceOff, voice);
  WriteBe32(base, src + sm::kBgmSourceCueIdOff, cue_id);
}

void TestBlockedBgmCues() {
  CHECK(sm::IsBlockedBgmCue(sm::kCueAerosmithAmazing));
  CHECK(sm::IsBlockedBgmCue(sm::kCueAerosmithEatTheRich));
  CHECK(sm::IsBlockedBgmCue(0x80000001u));
  CHECK(sm::IsBlockedBgmCue(0x8000000au));

  // Halo (SPARTAN-458) and all DOA4 original cues stay unblocked.
  CHECK(!sm::IsBlockedBgmCue(0x80000021u));  // bgm_spa (Halo)
  CHECK(!sm::IsBlockedBgmCue(0x80000015u));  // bgm_kas
  CHECK(!sm::IsBlockedBgmCue(0x80000000u));  // bgm_alp
  CHECK(!sm::IsBlockedBgmCue(0x8000001fu));  // bgm_select
  CHECK(!sm::IsBlockedBgmCue(0x80000022u));  // bgm_sparring
  CHECK(!sm::IsBlockedBgmCue(0x80000027u));  // rmx_alp (Crash Club)
  CHECK(!sm::IsBlockedBgmCue(0x8000003cu));  // rmx_zac (Crash Club)
  CHECK(!sm::IsBlockedBgmCue(0u));
  CHECK(!sm::IsBlockedBgmCue(0xFFFFFFFFu));
}

void TestBlockedJukeboxIds() {
  CHECK(sm::IsBlockedJukeboxTrackId(sm::kTrackIdAerosmithAmazing));
  CHECK(sm::IsBlockedJukeboxTrackId(sm::kTrackIdAerosmithEatTheRich));
  CHECK(sm::IsBlockedJukeboxTrackId("doa4:bgm_amazing"));
  CHECK(sm::IsBlockedJukeboxTrackId("doa4:bgm_eat"));

  // Halo and all imported Jukebox tracks (including DOA2U/DOA3/DOAX2) stay unblocked.
  CHECK(!sm::IsBlockedJukeboxTrackId("doa4:bgm_spa"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa4:bgm_kas"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa2u:dreamon"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa3:amazing"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa3:hometonight"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa3:ninelives"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doax2:BobMarley"));
  CHECK(!sm::IsBlockedJukeboxTrackId(""));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa4:bgm_eat2"));
  CHECK(!sm::IsBlockedJukeboxTrackId("doa4:bgm_amazing_remix"));
}

void TestBlockedMoviePathsAndTransitions() {
  CHECK(sm::IsBlockedMoviePath("helena.sfd"));
  CHECK(sm::IsBlockedMoviePath("D:\\movie\\helena.sfd"));
  CHECK(sm::IsBlockedMoviePath("D:/MOVIE/HELENA.SFD"));
  CHECK(sm::IsBlockedMoviePath("doa4_usa_cm.sfd"));
  CHECK(sm::IsBlockedMoviePath("D:\\movie\\DOA4_USA_CM.SFD"));
  CHECK(sm::IsBlockedMoviePath("movie/Doa4_Usa_Cm.Sfd"));

  // Unrelated movies, lookalikes, and degenerate paths must not match.
  CHECK(!sm::IsBlockedMoviePath("kasumi.sfd"));
  CHECK(!sm::IsBlockedMoviePath("D:\\movie\\ninja_vi_hd.sfd"));
  CHECK(!sm::IsBlockedMoviePath("my_helena.sfd"));
  CHECK(!sm::IsBlockedMoviePath("helena.sfd.bak"));
  CHECK(!sm::IsBlockedMoviePath("doa4_usa_cm2.sfd"));
  CHECK(!sm::IsBlockedMoviePath(""));
  CHECK(!sm::IsBlockedMoviePath("/"));
  CHECK(!sm::IsBlockedMoviePath("\\"));

  // Active movie state transitions: blocked -> safe clears flag, blocked -> stop clears flag.
  sm::OnMovieStop();
  CHECK(!sm::IsActiveMovieBlocked());
  CHECK(sm::OnMovieStart("D:\\movie\\helena.sfd"));
  CHECK(sm::IsActiveMovieBlocked());
  CHECK(!sm::OnMovieStart("D:\\movie\\kasumi.sfd"));
  CHECK(!sm::IsActiveMovieBlocked());
  CHECK(sm::OnMovieStart("doa4_usa_cm.sfd"));
  CHECK(sm::IsActiveMovieBlocked());
  sm::OnMovieStop();
  CHECK(!sm::IsActiveMovieBlocked());

  // Bounded guest ASCII path reading.
  CHECK(sm::ReadGuestAsciiPath(nullptr).empty());
  const char sample[] = "D:\\movie\\helena.sfd";
  CHECK(sm::ReadGuestAsciiPath(reinterpret_cast<const uint8_t*>(sample)) == sample);
  const uint8_t unterminated[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
  CHECK(sm::ReadGuestAsciiPath(unterminated, 4u) == "abcd");
}

void TestEffectiveMovieVolume() {
  CHECK(sm::EffectiveMovieVolume(0, true, true) == sm::kMovieMuteVolumeDbTenths);
  CHECK(sm::EffectiveMovieVolume(-1, true, true) == sm::kMovieMuteVolumeDbTenths);
  CHECK(sm::EffectiveMovieVolume(-120, true, true) == sm::kMovieMuteVolumeDbTenths);
  CHECK(sm::EffectiveMovieVolume(-960, true, true) == sm::kMovieMuteVolumeDbTenths);

  CHECK(sm::EffectiveMovieVolume(0, false, true) == 0);
  CHECK(sm::EffectiveMovieVolume(-120, false, true) == -120);
  CHECK(sm::EffectiveMovieVolume(-1, true, false) == -1);
  CHECK(sm::EffectiveMovieVolume(-45, false, false) == -45);
}

void TestResolveBgmSourceManagerBounds() {
  CHECK(!sm::ResolveBgmSourceManager(nullptr, kEngineAddr, kMemSize).has_value());

  std::vector<uint8_t> mem(kMemSize, 0u);
  // Misaligned / below min / past limit engine addresses.
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), 0u, kMemSize).has_value());
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), sm::kGuestAddrMin - 4u, kMemSize).has_value());
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), kEngineAddr + 2u, kMemSize).has_value());
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), kMemSize - sm::kSndEngineBgmSourcesOff, kMemSize).has_value());

  // Zero / misaligned / out-of-range manager pointer.
  WriteBe32(mem.data(), kEngineAddr + sm::kSndEngineBgmSourcesOff, 0u);
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), kEngineAddr, kMemSize).has_value());

  WriteBe32(mem.data(), kEngineAddr + sm::kSndEngineBgmSourcesOff, kManagerAddr + 2u);
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), kEngineAddr, kMemSize).has_value());

  // Manager whose criticalSection crosses guest_limit.
  WriteBe32(mem.data(), kEngineAddr + sm::kSndEngineBgmSourcesOff, kMemSize - sm::kBgmManagerCsOff);
  CHECK(!sm::ResolveBgmSourceManager(mem.data(), kEngineAddr, kMemSize).has_value());

  // Valid engine -> manager resolves cleanly.
  WriteBe32(mem.data(), kEngineAddr + sm::kSndEngineBgmSourcesOff, kManagerAddr);
  CHECK(sm::ResolveBgmSourceManager(mem.data(), kEngineAddr, kMemSize) == kManagerAddr);

  // Mapped resolver refusing write access on manager fails safely.
  const auto read_only_map = [&](uint32_t addr, uint32_t size, bool write) -> uint8_t* {
    if (write) return nullptr;
    if (addr < sm::kGuestAddrMin || (addr & 3u) != 0u || uint64_t(addr) + size > kMemSize) return nullptr;
    return mem.data() + addr;
  };
  CHECK(!sm::ResolveBgmSourceManagerMapped(kEngineAddr, read_only_map).has_value());
}

void TestSilencerCrossfadePreservesSafeSourceAndRestoresBits() {
  std::vector<uint8_t> mem(kMemSize, 0u);
  WriteBe32(mem.data(), kEngineAddr + sm::kSndEngineBgmSourcesOff, kManagerAddr);

  const uint32_t vol0_bits = std::bit_cast<uint32_t>(0.85f);
  const uint32_t vol1_bits = std::bit_cast<uint32_t>(0.65f);
  const uint32_t vol2_bits = 0x3F400001u;  // exact raw bit pattern must round-trip untouched

  // Crossfade: slot 0 = Eat the Rich, slot 1 = Kasumi (safe), slot 2 = Amazing.
  SetupSourceSlot(mem.data(), kManagerAddr, 0u, 1u, 0x1001u, sm::kCueAerosmithEatTheRich, vol0_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 1u, 1u, 0x1002u, 0x80000015u, vol1_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 2u, 1u, 0x1003u, sm::kCueAerosmithAmazing, vol2_bits);

  sm::BgmSourceSilencer silencer;
  CHECK(silencer.Apply(mem.data(), kManagerAddr, kMemSize) == 2u);
  CHECK(silencer.active_count() == 2u);

  const uint32_t src0 = kManagerAddr + sm::kBgmManagerSourcesOff + 0u * sm::kBgmSourceStride;
  const uint32_t src1 = kManagerAddr + sm::kBgmManagerSourcesOff + 1u * sm::kBgmSourceStride;
  const uint32_t src2 = kManagerAddr + sm::kBgmManagerSourcesOff + 2u * sm::kBgmSourceStride;

  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == 0u);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == vol1_bits);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == 0u);

  silencer.Restore(mem.data());
  CHECK(silencer.active_count() == 0u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == vol0_bits);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == vol1_bits);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == vol2_bits);

  // Inactive (inUse=0), voiceless (voice=0), and already-zero (0u) blocked slots are skipped.
  SetupSourceSlot(mem.data(), kManagerAddr, 0u, 0u, 0x1001u, sm::kCueAerosmithEatTheRich, vol0_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 1u, 1u, 0u, sm::kCueAerosmithAmazing, vol1_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 2u, 1u, 0x1003u, sm::kCueAerosmithEatTheRich, 0u);
  CHECK(silencer.Apply(mem.data(), kManagerAddr, kMemSize) == 0u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == vol0_bits);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == vol1_bits);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == 0u);

  // Halo (0x80000021) is never silenced.
  SetupSourceSlot(mem.data(), kManagerAddr, 0u, 1u, 0x1001u, 0x80000021u, vol0_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 1u, 0u, 0u, 0u, 0u);
  SetupSourceSlot(mem.data(), kManagerAddr, 2u, 0u, 0u, 0u, 0u);
  CHECK(silencer.Apply(mem.data(), kManagerAddr, kMemSize) == 0u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == vol0_bits);

  // All 3 slots simultaneously blocked (including -0.0f bit pattern preserved on Restore).
  SetupSourceSlot(mem.data(), kManagerAddr, 0u, 1u, 0x1001u, sm::kCueAerosmithEatTheRich, vol0_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 1u, 1u, 0x1002u, sm::kCueAerosmithAmazing, 0x80000000u);
  SetupSourceSlot(mem.data(), kManagerAddr, 2u, 1u, 0x1003u, sm::kCueAerosmithEatTheRich, vol2_bits);
  CHECK(silencer.Apply(mem.data(), kManagerAddr, kMemSize) == 3u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == 0u);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == 0u);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == 0u);
  silencer.Restore(mem.data());
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == vol0_bits);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == 0x80000000u);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == vol2_bits);

  // Partial unmapped slot: ApplyMapped and RestoreMapped skip unmapped slots safely while
  // still silencing and restoring mapped blocked slots.
  SetupSourceSlot(mem.data(), kManagerAddr, 0u, 1u, 0x1001u, sm::kCueAerosmithEatTheRich, vol0_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 1u, 1u, 0x1002u, sm::kCueAerosmithAmazing, vol1_bits);
  SetupSourceSlot(mem.data(), kManagerAddr, 2u, 1u, 0x1003u, sm::kCueAerosmithEatTheRich, vol2_bits);
  auto partial_map = [&](uint32_t addr, uint32_t size, bool) -> uint8_t* {
    if (addr == src1) return nullptr;
    return sm::detail::ValidRange(addr, size, kMemSize) ? mem.data() + addr : nullptr;
  };
  CHECK(silencer.ApplyMapped(kManagerAddr, partial_map) == 2u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == 0u);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == vol1_bits);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == 0u);
  silencer.RestoreMapped(partial_map);
  CHECK(silencer.active_count() == 0u);
  CHECK(ReadBe32(mem.data(), src0 + sm::kBgmSourceVolumeOff) == vol0_bits);
  CHECK(ReadBe32(mem.data(), src1 + sm::kBgmSourceVolumeOff) == vol1_bits);
  CHECK(ReadBe32(mem.data(), src2 + sm::kBgmSourceVolumeOff) == vol2_bits);
}

}  // namespace

int main() {
  TestBlockedBgmCues();
  TestBlockedJukeboxIds();
  TestBlockedMoviePathsAndTransitions();
  TestEffectiveMovieVolume();
  TestResolveBgmSourceManagerBounds();
  TestSilencerCrossfadePreservesSafeSourceAndRestoresBits();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
