// Phase 4's own character slot: the hooks (what they serve: doa4_phase4_slot.h). Each is one flag test in front of the
// game's function while the option is off.
//   sub_8241BD90, sub_8241BF48, sub_823B4580, sub_82501870, sub_82508B08, sub_824197C0
//                 the fight code that asks for Kasumi by her number: Phase 4 reads as her while they run (Alias).
//   sub_82529DB8  (r3 = a player's select struct) the picture of the name on the select screen.
//   sub_823CE060  (r3 = a health bar's struct) the picture of the name at the health bar.
//   sub_823CE2F8  the pictures of the two names before a replayed or watched fight.
//                 The names are pictures and there is none of hers: PHASE 4 is written in the game's font instead, in
//                 the same place and as high as the picture of Kasumi's name.
#include "doa4_phase4_slot_hooks.h"

#include <algorithm>
#include <atomic>
#include <cstring>

#include <xmmintrin.h>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_guest.h"
#include "doa4_phase4_slot.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_8241BD90);
REX_EXTERN(__imp__sub_8241BF48);
REX_EXTERN(__imp__sub_823B4580);
REX_EXTERN(__imp__sub_82501870);
REX_EXTERN(__imp__sub_82508B08);
REX_EXTERN(__imp__sub_824197C0);
REX_EXTERN(__imp__sub_82529DB8);
REX_EXTERN(__imp__sub_823CE060);
REX_EXTERN(__imp__sub_823CE2F8);
REX_EXTERN(sub_82388268);  // puts the 2D drawing state back to its defaults
REX_EXTERN(sub_823CDFF8);  // (a health bar's struct): how far the bar has faded in
REX_EXTERN(sub_823BB470);  // draws a picture
REX_EXTERN(sub_823BB568);  // draws a text
}

namespace doa4::phase4_slot {

namespace {

std::atomic<bool> g_running{false};

constexpr uint32_t kNamePictures = 0x821E7B08;   // be32 a character: (sheet << 16) | picture
constexpr uint32_t kSheets = 0x82C77D08;         // be32 a sheet: its pictures, 12 bytes each: be16 left, top, right, bottom ..
constexpr uint32_t kFontHeight = 0x83049654;     // be16: a line of the first font
constexpr uint32_t kSelectDraws = 0x82C78EB0;    // be32: the select screen's prepared draws, a table of pointers
constexpr uint32_t kSelectNameDraw = 96;         // in that table: the draw of the name
constexpr uint32_t kDrawPicture = 4, kDrawX = 12, kDrawY = 16, kDrawLayer = 20, kDrawFlags = 23;
constexpr uint8_t kDrawVisible = 8;
constexpr uint32_t kSelectCharacter = 29;        // u8, in a player's select struct
constexpr uint32_t kBarRight = 0, kBarCharacter = 3, kBarLayer = 4, kBarX = 40, kBarY = 44;
constexpr uint32_t kWideLayers = 0x83033A7B;     // u8: 1 = the names lie two layers higher
constexpr uint32_t kGameMode = 0x82FCC93B, kFightPhase = 0x82FCC953;
constexpr uint32_t kScreenWidth = 0x83100F18;    // be32

uint32_t Get32(const uint8_t* base, uint32_t a) { return rex::memory::load_and_swap<uint32_t>(base + a); }
uint32_t Get16(const uint8_t* base, uint32_t a) { return rex::memory::load_and_swap<uint16_t>(base + a); }
float GetFloat(const uint8_t* base, uint32_t a) {
  const uint32_t word = Get32(base, a);
  float value;
  std::memcpy(&value, &word, 4);
  return value;
}
void Put8(uint8_t* base, uint32_t a, uint8_t v) {
  DOA4_RB_ANNOUNCE(base + a, 1);
  base[a] = v;
}
void PutHalf(uint8_t* base, uint32_t a, uint16_t v) { Put8(base, a, uint8_t(v >> 8)), Put8(base, a + 1, uint8_t(v)); }
void PutWord(uint8_t* base, uint32_t a, uint32_t v) { PutHalf(base, a, uint16_t(v >> 16)), PutHalf(base, a + 2, uint16_t(v)); }
void PutFloat(uint8_t* base, uint32_t a, float v) {
  uint32_t word;
  std::memcpy(&word, &v, 4);
  PutWord(base, a, word);
}

GuestBytes Guest(uint8_t* base) {
  return GuestBytes{[base](uint32_t address) { return base[address]; },
                    [base](uint32_t address, uint8_t value) { Put8(base, address, value); }};
}

// Calls of the game's functions of our own: every register and the float control word as they were, and a stack frame
// with room for a draw below the caller's.
struct GuestCall {
  PPCContext& ctx;
  PPCContext saved;
  unsigned csr;
  uint32_t draw;
  explicit GuestCall(PPCContext& c) : ctx(c), saved(c), csr(_mm_getcsr()) {
    const uint32_t sp = (ctx.r1.u32 - 160u) & ~15u;
    ctx.r1.u64 = sp;
    draw = sp + 16u;
  }
  ~GuestCall() {
    ctx = saved;
    _mm_setcsr(csr);
  }
};

struct Place {
  float x, y;
  uint8_t align, layer;  // align: 0x80 = ends at x instead of starting there, 0x08 = x counts from the right edge
};

// How much larger than the font the picture of Kasumi's name is.
float NameScale(const uint8_t* base, uint32_t picture) {
  const uint32_t sheet = Get32(base, kSheets + 4 * (picture >> 16));
  const uint32_t font = Get16(base, kFontHeight);
  if (sheet == 0 || font == 0 || font > 255) return 1.0f;
  const uint32_t row = sheet + 12 * (picture & 0xFFFF);
  const int height = int(int16_t(Get16(base, row + 6))) - int(int16_t(Get16(base, row + 2)));
  return std::clamp(float(height) / float(font), 0.5f, 3.0f);
}

// PHASE 4 where the picture `picture` would be. The fields as the game's own texts set them (sub_8253A028).
void DrawName(PPCContext& ctx, uint8_t* base, const Place& at, uint32_t picture) {
  GuestCall call(ctx);
  const uint32_t draw = call.draw;
  const float scale = NameScale(base, picture);
  PutHalf(base, draw, 36);
  PutHalf(base, draw + 2, 264);
  PutWord(base, draw + 4, Get32(base, kNames + 4 * kCharacter));
  PutFloat(base, draw + 8, at.x);
  PutFloat(base, draw + 12, at.y);
  PutWord(base, draw + 16, 0xFFFFFFFFu);
  Put8(base, draw + 20, at.align);
  Put8(base, draw + 21, at.layer);
  Put8(base, draw + 22, 0x21);
  Put8(base, draw + 23, 0x30);
  PutFloat(base, draw + 24, 0.0f);
  PutFloat(base, draw + 28, scale);
  PutFloat(base, draw + 32, scale);
  ctx.r3.u64 = draw;
  ctx.r4.u64 = 1;  // with the 2D drawing state (place, fade), as the pictures are drawn
  sub_823BB568(ctx, base);
}

// A picture as sub_823CE2F8 draws it.
void DrawPicture(PPCContext& ctx, uint8_t* base, const Place& at, uint32_t picture) {
  GuestCall call(ctx);
  const uint32_t draw = call.draw;
  PutHalf(base, draw, 36);
  PutHalf(base, draw + 2, 257);
  PutWord(base, draw + kDrawPicture, picture);
  PutWord(base, draw + 8, 0);
  PutFloat(base, draw + kDrawX, at.x);
  PutFloat(base, draw + kDrawY, at.y);
  Put8(base, draw + kDrawLayer, at.layer);
  Put8(base, draw + 21, at.align);
  Put8(base, draw + 22, 0);
  Put8(base, draw + kDrawFlags, uint8_t(12 | (at.align & 0x80)));
  PutFloat(base, draw + 24, 1.0f);
  PutFloat(base, draw + 28, 1.0f);
  PutWord(base, draw + 32, 0xFFFFFFFFu);
  ctx.r3.u64 = draw;
  sub_823BB470(ctx, base);
}

uint32_t PictureOf(const uint8_t* base, uint32_t character) { return Get32(base, kNamePictures + 4 * character); }

// The game's function with the picture of the name left out, then the name in its place.
void SelectName(PPCContext& ctx, uint8_t* base) {
  const uint32_t player = ctx.r3.u32;
  if (!Running() || base[player + kSelectCharacter] != kCharacter) return __imp__sub_82529DB8(ctx, base);
  const uint32_t draw = Get32(base, Get32(base, kSelectDraws) + kSelectNameDraw);
  const uint8_t flags = base[draw + kDrawFlags];
  Put8(base, draw + kDrawFlags, uint8_t(flags & ~kDrawVisible));
  __imp__sub_82529DB8(ctx, base);
  Put8(base, draw + kDrawFlags, flags);
  DrawName(ctx, base, {GetFloat(base, draw + kDrawX), GetFloat(base, draw + kDrawY), 0, base[draw + kDrawLayer]},
           Get32(base, draw + kDrawPicture));
}

// sub_823CE060 for her: the same calls and tests, a text for the picture.
void BarName(PPCContext& ctx, uint8_t* base) {
  const uint32_t bar = ctx.r3.u32;
  if (!Running() || base[bar + kBarCharacter] != kCharacter) return __imp__sub_823CE060(ctx, base);
  const auto lr = ctx.lr;
  sub_82388268(ctx, base);
  ctx.r3.u64 = bar;
  sub_823CDFF8(ctx, base);
  ctx.lr = lr;
  const uint8_t mode = base[kGameMode];
  if ((mode == 15 || mode == 16) && base[kFightPhase] == 2) return;
  const uint8_t layer = uint8_t(base[bar + kBarLayer] + (base[kWideLayers] == 1 ? 4 : 2));
  DrawName(ctx, base,
           {GetFloat(base, bar + kBarX) + 102.0f, GetFloat(base, bar + kBarY) + 106.0f,
            uint8_t(base[bar + kBarRight] ? 0x88 : 0), layer},
           PictureOf(base, kCharacter));
}

// sub_823CE2F8 for a fight with her in it: the same two places, a text for her picture.
void VersusNames(PPCContext& ctx, uint8_t* base) {
  const uint8_t character[kSides] = {base[kFighterCharacter], base[kFighterCharacter + kFighterStride]};
  if (!Running() || (character[0] != kCharacter && character[1] != kCharacter)) return __imp__sub_823CE2F8(ctx, base);
  const auto lr = ctx.lr;
  sub_82388268(ctx, base);
  ctx.lr = lr;
  const uint8_t layer = base[kWideLayers] == 1 ? 4 : 2;
  for (uint32_t side = 0; side < kSides; ++side) {
    const Place at{side == 0 ? 80.0f : float(int32_t(Get32(base, kScreenWidth)) - 80), 57.0f, uint8_t(side == 0 ? 0 : 0x80), layer};
    const uint32_t picture = PictureOf(base, character[side]);
    if (character[side] == kCharacter) {
      DrawName(ctx, base, at, picture);
    } else {
      DrawPicture(ctx, base, at, picture);
    }
  }
}

// One of the functions that ask for Kasumi by her number.
void AsKasumi(PPCContext& ctx, uint8_t* base, void (*game_function)(PPCContext&, uint8_t*)) {
  if (!Running()) return game_function(ctx, base);
  const GuestBytes guest = Guest(base);
  const Alias alias(guest);
  game_function(ctx, base);
}

}  // namespace

void SetRunning(bool on) { g_running.store(on, std::memory_order_release); }
bool Running() { return g_running.load(std::memory_order_acquire); }

void AfterGrid(uint8_t* base, uint32_t grid, uint32_t cells, uint32_t counts) {
  if (!Running()) return;
  static std::atomic<bool> said{false};
  if (PutCell(Guest(base), grid, cells, counts) && !said.exchange(true)) {
    REXLOG_INFO("[doa4][PHASE4] select screen: Phase 4 is in the last square, {} costumes on offer",
                uint32_t(base[counts + kCharacter]));
  }
}

}  // namespace doa4::phase4_slot

REX_HOOK_RAW(sub_8241BD90) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_8241BD90); }
REX_HOOK_RAW(sub_8241BF48) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_8241BF48); }
REX_HOOK_RAW(sub_823B4580) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_823B4580); }
REX_HOOK_RAW(sub_82501870) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_82501870); }
REX_HOOK_RAW(sub_82508B08) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_82508B08); }
REX_HOOK_RAW(sub_824197C0) { doa4::phase4_slot::AsKasumi(ctx, base, __imp__sub_824197C0); }
REX_HOOK_RAW(sub_82529DB8) { doa4::phase4_slot::SelectName(ctx, base); }
REX_HOOK_RAW(sub_823CE060) { doa4::phase4_slot::BarName(ctx, base); }
REX_HOOK_RAW(sub_823CE2F8) { doa4::phase4_slot::VersusNames(ctx, base); }
