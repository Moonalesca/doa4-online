// Host test for DOA2U Stage Select thumbnail extraction, scaling, quantization, Sheet 8 XPR2 append,
// and guest Sheet 8 table extension (src/doa4_doa2u_stage_thumbs.{h,cpp}).
#include "../../src/doa4_doa2u_stage_thumbs.h"

#include <array>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

using namespace doa4::doa2u_thumbs;

static int checks = 0, failures = 0;
#define CHECK(c)                                         \
  do {                                                   \
    ++checks;                                            \
    if (!(c)) {                                          \
      ++failures;                                        \
      std::printf("FAILED line %d: %s\n", __LINE__, #c); \
    }                                                    \
  } while (0)

namespace {

void PutBe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v & 0xFFu);
}
void PutBe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t((v >> 16) & 0xFFu);
  p[2] = uint8_t((v >> 8) & 0xFFu);
  p[3] = uint8_t(v & 0xFFu);
}
void PutLe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v & 0xFFu);
  p[1] = uint8_t((v >> 8) & 0xFFu);
  p[2] = uint8_t((v >> 16) & 0xFFu);
  p[3] = uint8_t((v >> 24) & 0xFFu);
}
uint32_t Be32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}
uint16_t Be16(const uint8_t* p) { return static_cast<uint16_t>((uint16_t(p[0]) << 8) | uint16_t(p[1])); }

uint32_t Morton128(uint32_t x, uint32_t y) {
  uint32_t r = 0u;
  for (uint32_t bit = 0u; bit < 7u; ++bit) {
    r |= ((x >> bit) & 1u) << (2u * bit);
    r |= ((y >> bit) & 1u) << (2u * bit + 1u);
  }
  return r;
}

uint32_t TiledOffset(uint32_t x, uint32_t y, uint32_t width, uint32_t log_bpp) {
  const uint32_t aligned = (width + 31u) & ~31u;
  const uint32_t macro = ((x >> 5) + (y >> 5) * (aligned >> 5)) << (log_bpp + 7u);
  const uint32_t micro = ((x & 7u) + ((y & 6u) << 2)) << log_bpp;
  const uint32_t offset = macro + ((micro & ~15u) << 1) + (micro & 15u) +
                          ((y & 8u) << (3u + log_bpp)) + ((y & 1u) << 4);
  const uint32_t element = (((offset & ~511u) << 3) + ((offset & 448u) << 2) + (offset & 63u) +
                            ((y & 16u) << 7) + (((((y & 8u) >> 2) + (x >> 3)) & 3u) << 6)) >>
                           log_bpp;
  return element << log_bpp;
}

// Synthetic Xbox 1 XPR0 with 26 pairs (0..25), populating pairs 5, 14, 16, 25 with distinct colors.
std::vector<uint8_t> BuildSyntheticSpStgsel() {
  constexpr uint32_t kPairs = 26u;
  constexpr uint32_t kHdrSz = 0x800u;
  constexpr uint32_t kPairData = 0x4400u;  // 16384 tex + 1024 pal
  const uint32_t total_sz = kHdrSz + kPairs * kPairData;
  std::vector<uint8_t> b(total_sz, 0u);
  std::memcpy(b.data(), "XPR0", 4);
  PutLe32(b.data() + 4u, total_sz);
  PutLe32(b.data() + 8u, kHdrSz);

  size_t pos = 12u;
  for (uint32_t i = 0u; i < kPairs; ++i) {
    const uint32_t tex_off = i * kPairData;
    const uint32_t pal_off = tex_off + 16384u;
    // D3DTexture: rtype=4, fmt=0x0B (P8), w=128 (7<<20), h=128 (7<<24)
    PutLe32(b.data() + pos + 0u, 0x00040001u);
    PutLe32(b.data() + pos + 4u, tex_off);
    PutLe32(b.data() + pos + 12u, (0x0Bu << 8) | (7u << 20) | (7u << 24));
    pos += 20u;
    // D3DPalette: rtype=3
    PutLe32(b.data() + pos + 0u, 0x00030001u);
    PutLe32(b.data() + pos + 4u, pal_off);
    pos += 12u;

    uint8_t* pal = b.data() + kHdrSz + pal_off;
    for (uint32_t c = 0u; c < 256u; ++c) {
      // BGRA8: encode pair index + color index cleanly
      pal[c * 4u + 0u] = uint8_t((i * 9u + c) & 0xFFu);        // B
      pal[c * 4u + 1u] = uint8_t((c * 2u) & 0xFFu);            // G
      pal[c * 4u + 2u] = uint8_t((255u - i * 7u) & 0xFFu);     // R
      pal[c * 4u + 3u] = 255u;                                 // A
    }
    uint8_t* tex = b.data() + kHdrSz + tex_off;
    for (uint32_t y = 0u; y < 128u; ++y) {
      for (uint32_t x = 0u; x < 128u; ++x) {
        const uint8_t val = uint8_t((y < 64u) ? (10u + (x % 40u)) : (120u + (x % 40u)));
        tex[Morton128(x, y)] = val;
      }
    }
  }
  PutLe32(b.data() + pos, 0xFFFFFFFFu);
  return b;
}

// Synthetic retail-shaped Sheet 8 XPR2 (30 TX2D = 15 pairs, hdr_sz=0xFF4, data_sz=0x18A000).
std::vector<uint8_t> BuildSyntheticSheet8Xpr() {
  constexpr uint32_t kHdrSz = 0xFF4u;
  constexpr uint32_t kDataSz = 0x18A000u;
  constexpr uint32_t kResCnt = 30u;
  std::vector<uint8_t> b(size_t(12u) + kHdrSz + kDataSz, 0u);
  std::memcpy(b.data(), "XPR2", 4);
  PutBe32(b.data() + 4u, kHdrSz);
  PutBe32(b.data() + 8u, kDataSz);
  PutBe32(b.data() + 12u, kResCnt);

  const uint32_t name_off = 16u + kResCnt * 16u;
  const uint32_t desc_base = name_off + 4u;
  for (uint32_t i = 0u; i < kResCnt; ++i) {
    uint8_t* ent = b.data() + 16u + i * 16u;
    std::memcpy(ent, "TX2D", 4);
    const uint32_t desc_off = desc_base + i * 40u;
    PutBe32(ent + 4u, desc_off - 12u);
    PutBe32(ent + 8u, 40u);
    PutBe32(ent + 12u, name_off - 12u);
    uint8_t* d = b.data() + desc_off;
    PutBe32(d + 0u, 0x00030001u);
    PutBe32(d + 8u, 0xFFFF0000u);
    PutBe32(d + 12u, 0xFFFF0000u);
    PutBe32(d + 16u, 0x82000002u);
    if (i == 2u) {
      // pair 1: retail 512x512 k_8 stage title sheet at offset 0x28000 (0x40000 bytes)
      PutBe32(d + 16u, 0x84000002u);
      PutBe32(d + 20u, 0x00028000u | 0x02u);
      PutBe32(d + 24u, (511u << 13) | 511u);
      PutBe32(d + 28u, 0x00001400u);
    } else if (i == 3u) {
      // pair 1 palette: 256x1 8888 endian=2 at offset 0x68000 (0x8000 bytes)
      PutBe32(d + 20u, 0x00068000u | 0x86u);
      PutBe32(d + 24u, 0x000000FFu);
      PutBe32(d + 28u, 0x00000C14u);
    } else if ((i & 1u) == 0u) {
      // k_8 256x256 at offset 0x70000 + ((i/2) - 2) * 0x10000 (fits cleanly inside 0x18A000)
      const uint32_t doff = (i == 0u) ? 0x00000000u : (0x00070000u + ((i / 2u) - 2u) * 0x10000u);
      PutBe32(d + 20u, doff | 0x02u);
      PutBe32(d + 24u, (255u << 13) | 255u);
      PutBe32(d + 28u, 0x00001400u);
    } else {
      const uint32_t poff = (i == 1u) ? 0x00020000u : (0x00070000u + ((i / 2u) - 2u) * 0x10000u + 0x8000u);
      PutBe32(d + 20u, poff | 0x86u);
      PutBe32(d + 24u, 0x000000FFu);
      PutBe32(d + 28u, 0x00000C14u);
    }
    PutBe32(d + 36u, 0x00000200u);
  }
  // Seed pair 1 palette: index 0 = transparent, 1..127 = black shadow alpha, 128..255 = bright white glyph!
  const size_t data_base = size_t(12u) + kHdrSz;
  uint8_t* p1_pal = b.data() + data_base + 0x68000u;
  for (uint32_t c = 1u; c < 256u; ++c) {
    const uint32_t at = TiledOffset(c, 0u, 256u, 2u);
    if (c < 128u) {
      p1_pal[at + 0u] = static_cast<uint8_t>(c * 2u);  // A
      p1_pal[at + 1u] = 0u;
      p1_pal[at + 2u] = 0u;
      p1_pal[at + 3u] = 0u;
    } else {
      const uint8_t lum = static_cast<uint8_t>((c - 128u) * 2u + 1u);
      p1_pal[at + 0u] = 255u;
      p1_pal[at + 1u] = lum;
      p1_pal[at + 2u] = lum;
      p1_pal[at + 3u] = lum;
    }
  }
  // Paint synthetic glyph pixels across rows 0..15 of pair 1 so retail cuts find bright ink.
  uint8_t* p1_img = b.data() + data_base + 0x28000u;
  for (uint32_t row = 0u; row < 16u; ++row) {
    for (uint32_t y = 5u; y < 21u; ++y) {
      for (uint32_t x = 50u; x < 340u; ++x) {
        p1_img[TiledOffset(x, row * 32u + y, 512u, 0u)] = 255u;
      }
    }
  }
  return b;
}

void TestLookupAndExtract() {
  const auto* fp = LookupThumbSpecByName("frozen_peaks");
  const auto* fp_old = LookupThumbSpecByName("01_frozen_peaks");
  const auto* bc = LookupThumbSpecByName("new_zack_island");
  const auto* bc_old = LookupThumbSpecByName("02_new_zack_island_bc");
  const auto* sea = LookupThumbSpecByName("aquarium");
  const auto* sea_old = LookupThumbSpecByName("03_aquarium_sea");
  CHECK(fp && fp == fp_old && fp->virtual_base_id == 0x40u && fp->pair_43 == 5u && fp->bottom_43 && fp->pair_169 == 16u &&
        fp->bottom_169);
  CHECK(bc && bc == bc_old && bc->virtual_base_id == 0x43u && bc->pair_43 == 5u && !bc->bottom_43 && bc->pair_169 == 16u &&
        !bc->bottom_169);
  CHECK(sea && sea == sea_old && sea->virtual_base_id == 0x44u && sea->pair_43 == 14u && !sea->bottom_43 &&
        sea->pair_169 == 25u && !sea->bottom_169);
  CHECK(LookupThumbSpecByName("unknown_stage") == nullptr);

  const std::vector<uint8_t> sp = BuildSyntheticSpStgsel();
  std::vector<Rgba> raw_top, raw_bot;
  CHECK(ExtractDoa2uThumb(sp, 5u, false, &raw_top).empty());
  CHECK(ExtractDoa2uThumb(sp, 5u, true, &raw_bot).empty());
  CHECK(raw_top.size() == size_t(kDoa2uCropWidth) * kDoa2uCropHeight);
  CHECK(raw_bot.size() == size_t(kDoa2uCropWidth) * kDoa2uCropHeight);
  CHECK(raw_top[0].g != raw_bot[0].g);  // distinct top vs bottom halves
  std::vector<Rgba> raw_bad;
  CHECK(!ExtractDoa2uThumb(sp, 99u, false, &raw_bad).empty());

  const std::vector<Rgba> scaled = ScaleThumb90x64To160x96(raw_top);
  CHECK(scaled.size() == size_t(kThumbWidth) * kThumbHeight);
  CHECK(scaled[0].a == 255u);
}

void TestAppendXpr2AndQuantize() {
  std::vector<uint8_t> xpr = BuildSyntheticSheet8Xpr();
  const size_t orig_size = xpr.size();

  const std::vector<uint8_t> sp = BuildSyntheticSpStgsel();
  std::vector<std::vector<Rgba>> thumbs;
  for (const auto& spec : kThumbSpecs) {
    std::vector<Rgba> raw;
    CHECK(ExtractDoa2uThumb(sp, spec.pair_169, spec.bottom_169, &raw).empty());
    thumbs.push_back(ScaleThumb90x64To160x96(raw));
  }

  uint32_t first_img = 0u;
  const std::string err = AppendThumbsToStageXpr(&xpr, thumbs, &first_img);
  CHECK(err.empty());
  CHECK(first_img == 15u);
  CHECK(xpr.size() == orig_size + 3u * kAppendedPairBytes);
  CHECK(std::memcmp(xpr.data(), "XPR2", 4) == 0);
  CHECK(Be32(xpr.data() + 4u) == 0xFF4u);                     // fits in existing 4 KiB header!
  CHECK(Be32(xpr.data() + 8u) == 0x18A000u + 3u * 0x10000u);  // data_sz grew cleanly
  CHECK(Be32(xpr.data() + 12u) == 36u);                       // 30 + 6 TX2Ds

  // Verify appended pair 0 (res[30] image + res[31] palette): center opaque, corner (0,0) transparent index 0!
  const uint32_t r30_ro = Be32(xpr.data() + 16u + 30u * 16u + 4u);
  const uint32_t r31_ro = Be32(xpr.data() + 16u + 31u * 16u + 4u);
  const uint32_t img_dw1 = Be32(xpr.data() + 12u + r30_ro + 20u);
  const uint32_t pal_dw1 = Be32(xpr.data() + 12u + r31_ro + 20u);
  CHECK((img_dw1 & 0x3Fu) == 0x02u);
  CHECK((pal_dw1 & 0xFFu) == 0x86u);
  const size_t data_base = 0x1000u;
  const uint32_t img_off = img_dw1 & 0xFFFFF000u;
  const uint32_t pal_off = pal_dw1 & 0xFFFFF000u;
  CHECK(img_off == 0x18A000u);
  CHECK(pal_off == 0x192000u);
  // Corner (0,0) must be masked transparent (index 0 -> palette alpha 0)
  const uint8_t corner_idx = xpr[data_base + img_off + TiledOffset(0u, 0u, 256u, 0u)];
  CHECK(corner_idx == 0u);
  CHECK(xpr[data_base + pal_off + TiledOffset(0u, 0u, 256u, 2u)] == 0u);
  // Center (80,48) must be non-zero opaque palette entry
  const uint8_t center_idx = xpr[data_base + img_off + TiledOffset(80u, 48u, 256u, 0u)];
  CHECK(center_idx != 0u);
  CHECK(xpr[data_base + pal_off + TiledOffset(center_idx, 0u, 256u, 2u)] == 255u);

  // Append retail-font DOA2U title banners on top of the 3 thumbnails (pair 18 = res[36], res[37])!
  uint32_t banner_img = 0u;
  const std::string terr = AppendTitleBannersToStageXpr(&xpr, kTitleSpecs, &banner_img);
  CHECK(terr.empty());
  CHECK(banner_img == 18u);
  CHECK(xpr.size() == orig_size + 3u * kAppendedPairBytes + kTitleAtlasPairBytes);
  CHECK(Be32(xpr.data() + 4u) == 0xFF4u);  // still fits in existing 4 KiB header!
  CHECK(Be32(xpr.data() + 12u) == 38u);    // 30 + 6 thumbs + 2 title banner atlas
  const uint32_t r36_ro = Be32(xpr.data() + 16u + 36u * 16u + 4u);
  const uint32_t b_dw0 = Be32(xpr.data() + 12u + r36_ro + 16u);
  const uint32_t b_dw1 = Be32(xpr.data() + 12u + r36_ro + 20u);
  const uint32_t b_dw2 = Be32(xpr.data() + 12u + r36_ro + 24u);
  CHECK(b_dw0 == 0x84000002u);  // 512-wide pitch
  CHECK((b_dw1 & 0x3Fu) == 0x02u);
  CHECK(((b_dw2 & 0x1FFFu) + 1u) == kTitleAtlasWidth);
  CHECK((((b_dw2 >> 13) & 0x1FFFu) + 1u) == kTitleAtlasHeight);
  // Every one of the 4 stacked 393x32 banner rows must have visible ink inside x=[100..300], y=[4..22]
  const uint32_t b_img_off = b_dw1 & 0xFFFFF000u;
  for (uint32_t row = 0u; row < 4u; ++row) {
    bool has_ink = false;
    for (uint32_t y = 4u; y < 22u && !has_ink; ++y) {
      for (uint32_t x = 100u; x < 300u; ++x) {
        if (xpr[data_base + b_img_off + TiledOffset(x, row * 32u + y, 512u, 0u)] != 0u) {
          has_ink = true;
          break;
        }
      }
    }
    CHECK(has_ink);
  }
}

void TestSheet8Extension() {
  std::map<uint32_t, uint8_t> mem;
  doa4::GuestBytes guest{
      .read = [&](uint32_t a) -> uint8_t {
        auto it = mem.find(a);
        return it == mem.end() ? 0u : it->second;
      },
      .write = [&](uint32_t a, uint8_t v) { mem[a] = v; },
  };
  auto put32 = [&](uint32_t a, uint32_t v) {
    uint8_t tmp[4];
    PutBe32(tmp, v);
    for (uint32_t i = 0; i < 4u; ++i) mem[a + i] = tmp[i];
  };
  auto put16 = [&](uint32_t a, uint16_t v) {
    uint8_t tmp[2];
    PutBe16(tmp, v);
    mem[a] = tmp[0];
    mem[a + 1u] = tmp[1];
  };
  auto get32 = [&](uint32_t a) { return guest.ReadBe32(a); };
  auto get16 = [&](uint32_t a) {
    uint8_t tmp[2] = {guest.Read(a), guest.Read(a + 1u)};
    return Be16(tmp);
  };

  // Seed retail Sheet 8 pointers & sentinel record 44.
  put32(kSheet8RectsPtrAddr, kSheet8OrigRectsAddr);
  put32(kSheet8PlanesPtrAddr, kSheet8OrigPlanesAddr);
  put16(kSheet8EntryCountAddr, kSheet8OrigEntryCount);
  put32(kSheet8SlotSizeAddr, kSheet8OrigSlotSize);
  put16(kSheet8OrigRectsAddr + 44u * 12u + 4u, 250u);  // sentinel width from retail record 0x8002C

  uint32_t bump = 0x84000000u;
  auto alloc = [&](uint32_t sz) -> uint32_t {
    const uint32_t out = bump;
    bump += (sz + 15u) & ~15u;
    return out;
  };

  const std::array<uint8_t, 3> vids = {0x40u, 0x43u, 0x44u};
  const std::array<uint8_t, 4> title_vids = {0x7Eu, 0x40u, 0x43u, 0x44u};
  std::vector<std::pair<uint8_t, uint32_t>> sprites;
  std::vector<std::pair<uint8_t, uint32_t>> title_sprites;
  const uint32_t new_xpr_size = kSheet8OrigSlotSize + 3u * kAppendedPairBytes + kTitleAtlasPairBytes;
  const std::string err =
      InstallSheet8Extension(guest, alloc, vids, new_xpr_size, &sprites, title_vids, &title_sprites);
  CHECK(err.empty());
  CHECK(sprites.size() == 3u);
  CHECK(sprites[0].first == 0x40u && sprites[0].second == 0x0008002Du);
  CHECK(sprites[1].first == 0x43u && sprites[1].second == 0x0008002Eu);
  CHECK(sprites[2].first == 0x44u && sprites[2].second == 0x0008002Fu);
  CHECK(title_sprites.size() == 4u);
  CHECK(title_sprites[0].first == 0x7Eu && title_sprites[0].second == 0x00080030u);
  CHECK(title_sprites[1].first == 0x40u && title_sprites[1].second == 0x00080031u);
  CHECK(title_sprites[2].first == 0x43u && title_sprites[2].second == 0x00080032u);
  CHECK(title_sprites[3].first == 0x44u && title_sprites[3].second == 0x00080033u);

  const uint32_t new_rects = get32(kSheet8RectsPtrAddr);
  const uint32_t new_planes = get32(kSheet8PlanesPtrAddr);
  CHECK(new_rects >= 0x84000000u && new_planes >= 0x84000000u && new_rects != new_planes);
  CHECK(get16(kSheet8EntryCountAddr) == 19u);  // 15 retail + 3 thumbs + 1 title banner atlas
  CHECK(get32(kSheet8SlotSizeAddr) == new_xpr_size);
  // Original record 44 preserved
  CHECK(get16(new_rects + 44u * 12u + 4u) == 250u);
  // Appended records 45..47 point at 160x96 on sheet 8 img 15..17
  for (uint32_t k = 0u; k < 3u; ++k) {
    const uint32_t r = new_rects + (45u + k) * 12u;
    CHECK(get16(r + 0u) == 0u && get16(r + 2u) == 0u);
    CHECK(get16(r + 4u) == 160u && get16(r + 6u) == 96u);
    CHECK(get16(r + 8u) == 8u && get16(r + 10u) == 15u + k);
  }
  // Appended records 48..51 point at 393x32 strips on sheet 8 img 18
  for (uint32_t j = 0u; j < 4u; ++j) {
    const uint32_t r = new_rects + (48u + j) * 12u;
    CHECK(get16(r + 0u) == 0u && get16(r + 2u) == j * 32u);
    CHECK(get16(r + 4u) == 393u && get16(r + 6u) == (j + 1u) * 32u);
    CHECK(get16(r + 8u) == 8u && get16(r + 10u) == 18u);
  }
  // Second call fails cleanly (tables already mutated from retail values)
  std::vector<std::pair<uint8_t, uint32_t>> sprites2;
  CHECK(!InstallSheet8Extension(guest, alloc, vids, new_xpr_size, &sprites2).empty());
}

}  // namespace

int main() {
  TestLookupAndExtract();
  TestAppendXpr2AndQuantize();
  TestSheet8Extension();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures == 0 ? 0 : 1;
}
