// Real DOA2U Stage Select thumbnails composed at start-up from the player's own DOA2U copy (spStgsel.xpr in
// datahdd.afs, either in an extracted folder or an XDVDFS .iso) into DOA4's Sheet 8 (spStgN.xpr / spStgW.xpr,
// spr.afs entries 16 and 17) with DOA4's exact rounded-corner alpha mask and dedicated 256-color palettes.
//
// Zero copyrighted art enters the repository: if the player's DOA2U source is unavailable or does not match
// expected layouts, nothing in spr.afs or Sheet 8 is touched and Stage Select falls back gracefully.
//
// Pure C++ over GuestBytes, afs::Overlay, and xdvdfs::FileSource (no rex/ includes), so host tests build it.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "doa4_afs_overlay.h"
#include "doa4_guest.h"

namespace doa4::doa2u_thumbs {

inline constexpr const char* kSprArchive = "spr.afs";
inline constexpr uint32_t kSprStgN = 16u;  // spStgN.xpr (4:3 Stage Select Sheet 8)
inline constexpr uint32_t kSprStgW = 17u;  // spStgW.xpr (16:9 Stage Select Sheet 8)

inline constexpr uint32_t kThumbWidth = 160u;
inline constexpr uint32_t kThumbHeight = 96u;
inline constexpr uint32_t kDoa2uCropWidth = 90u;
inline constexpr uint32_t kDoa2uCropHeight = 64u;
inline constexpr uint32_t kAppendedTexWidth = 256u;
inline constexpr uint32_t kAppendedTexHeight = 128u;
inline constexpr uint32_t kAppendedPairBytes = 0x10000u;  // 0x8000 k_8 image + 0x8000 8888 palette
inline constexpr uint32_t kTitleBannerWidth = 393u;
inline constexpr uint32_t kTitleBannerHeight = 32u;
inline constexpr uint32_t kTitleAtlasWidth = 512u;
inline constexpr uint32_t kTitleAtlasHeight = 128u;       // holds up to 4 stacked 393x32 title banners
inline constexpr uint32_t kTitleAtlasPairBytes = 0x18000u; // 0x10000 512x128 k_8 image + 0x8000 8888 palette

// Verified Sheet 8 guest addresses in default.xex.
inline constexpr uint32_t kSheet8Index = 8u;
inline constexpr uint32_t kSheet8RectsPtrAddr = 0x82C77D28u;   // g_ui_SpriteRectPages[8]
inline constexpr uint32_t kSheet8OrigRectsAddr = 0x82C71030u;  // 45 x 12-byte UiSpriteRect records
inline constexpr uint32_t kSheet8OrigRectCount = 45u;
inline constexpr uint32_t kSheet8PlanesPtrAddr = 0x82C6DBC8u;  // (&PTR_DAT_82c6dba8)[8]
inline constexpr uint32_t kSheet8OrigPlanesAddr = 0x83048DE0u; // 15 x 8-byte GfxTexturePlanes
inline constexpr uint32_t kSheet8EntryCountAddr = 0x82C791F8u; // u16 BE g_res_SlotStates[8].entryCount (15)
inline constexpr uint32_t kSheet8OrigEntryCount = 15u;
inline constexpr uint32_t kSheet8SlotSizeAddr = 0x82C790B4u;   // u32 BE g_res_SlotTable[8].size (0x18B000)
inline constexpr uint32_t kSheet8OrigSlotSize = 0x18B000u;
inline constexpr uint32_t kSlotBuffer2Limit = 0x00800000u;     // 8 MiB g_res_SlotBuffers[2]

struct Rgba {
  uint8_t r = 0, g = 0, b = 0, a = 0;
  bool operator==(const Rgba&) const = default;
};

struct StageThumbSpec {
  std::string_view canonical_name;
  uint8_t virtual_base_id = 0u;
  uint32_t pair_43 = 0u;
  bool bottom_43 = false;
  uint32_t pair_169 = 0u;
  bool bottom_169 = false;
};

// Coordinates of each supported DOA2U stage card inside DOA2U's spStgsel.xpr (30 pairs of 128x128 P8 + BGRA8 pal).
// Future DOA2U stages only need one row added here.
inline constexpr std::array<StageThumbSpec, 3> kThumbSpecs = {{
    {"frozen_peaks", 0x40u, 5u, true, 16u, true},
    {"new_zack_island", 0x43u, 5u, false, 16u, false},
    {"aquarium", 0x44u, 14u, false, 25u, false},
}};

struct StageTitleSpec {
  uint8_t virtual_base_id = 0u;
  std::string_view text;
};

// Stage Select banner titles composed at startup directly from DOA4's own Sheet 8 pair-1 font glyphs and palette.
inline constexpr std::array<StageTitleSpec, 4> kTitleSpecs = {{
    {0x7Eu, "DOA2U RANDOM"},
    {0x40u, "THE WHITE STORM"},
    {0x43u, "THE ISLAND"},
    {0x44u, "THE AQUARIUM"},
}};

// Matches either canonical stage names ("frozen_peaks", "new_zack_island", "aquarium") or legacy dev folder names.
const StageThumbSpec* LookupThumbSpecByName(std::string_view name);

// Reads spStgsel.xpr bytes out of a player's DOA2U source (extracted folder containing datahdd.afs or DOA2/datahdd.afs,
// or an Xbox XDVDFS .iso containing datahdd.afs). Returns "" on success or a human-readable reason.
std::string ReadSpStgselFromSource(const std::filesystem::path& doa2u_source, std::vector<uint8_t>* out);

// Decodes one 90x64 thumbnail from DOA2U spStgsel.xpr (XPR0: 128x128 Morton-swizzled P8 + 256-entry BGRA8 palette).
std::string ExtractDoa2uThumb(std::span<const uint8_t> sp_stgsel, uint32_t pair_idx, bool bottom_half,
                              std::vector<Rgba>* out_90x64);

// Resamples a 90x64 RGBA thumbnail to 160x96 using deterministic Catmull-Rom bicubic interpolation.
std::vector<Rgba> ScaleThumb90x64To160x96(std::span<const Rgba> src_90x64);

// Quantizes a 160x96 RGBA thumbnail to a dedicated 256-entry palette (index 0 = transparent, 1..255 via median cut).
void QuantizeThumb(std::span<const Rgba> rgba_160x96, std::array<Rgba, 256>* out_palette,
                   std::vector<uint8_t>* out_indices);

// Appends N 160x96 thumbnails as new 256x128 k_8 + 256x1 8888 TX2D pairs into a DOA4 spStgN.xpr or spStgW.xpr buffer,
// applying the sheet's own img[3] rounded-corner alpha mask (or a clean fallback mask if absent).
// Returns "" on success and sets *out_first_img_idx to the first appended texture-pair index (15 on retail Sheet 8).
std::string AppendThumbsToStageXpr(std::vector<uint8_t>* xpr, std::span<const std::vector<Rgba>> thumbs_160x96,
                                   uint32_t* out_first_img_idx);

// Appends one 512x128 k_8 + 256x1 8888 TX2D pair to a DOA4 spStgN.xpr or spStgW.xpr buffer holding up to 4
// centered 393x32 Stage Select title banners composed directly from the sheet's own pair-1 retail font & palette.
// Returns "" on success and sets *out_banner_img_idx to the appended texture-pair index.
std::string AppendTitleBannersToStageXpr(std::vector<uint8_t>* xpr, std::span<const StageTitleSpec> specs,
                                         uint32_t* out_banner_img_idx);

struct ThumbBuildResult {
  std::shared_ptr<const afs::Overlay> overlay;
  std::vector<uint8_t> virtual_base_ids;   // order matches appended thumbnail records 0x0008002D + k
  std::vector<uint8_t> title_virtual_ids;  // order matches appended title banner records after thumbnails
  uint32_t new_xpr_size = 0u;
  std::string thumb_warning;               // non-fatal note if thumbnails fell back while titles still composed
  std::string error;
};

// Builds a spr.afs overlay (composed over `over` if non-null, else `<game_root>/spr.afs`) with real DOA2U thumbnails
// and retail-font DOA2U stage title banners appended to entries 16 (spStgN.xpr) and 17 (spStgW.xpr).
ThumbBuildResult BuildStageThumbOverlay(const std::filesystem::path& game_root,
                                        const std::filesystem::path& doa2u_source,
                                        std::span<const std::string> listed_stage_names,
                                        std::shared_ptr<const afs::Overlay> over = nullptr);

using AllocFn = std::function<uint32_t(uint32_t)>;

// Extends Sheet 8's guest sprite-rect table, texture-plane table, entry count, and slot size for appended
// thumbnails and optional retail-font title banners (`new_xpr_size` bytes). Returns "" on success.
std::string InstallSheet8Extension(const GuestBytes& guest, const AllocFn& alloc,
                                   std::span<const uint8_t> virtual_base_ids, uint32_t new_xpr_size,
                                   std::vector<std::pair<uint8_t, uint32_t>>* out_sprites,
                                   std::span<const uint8_t> title_virtual_ids = {},
                                   std::vector<std::pair<uint8_t, uint32_t>>* out_title_sprites = nullptr);

}  // namespace doa4::doa2u_thumbs
