#include "doa4_jukebox_catalog.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <fstream>
#include <iterator>
#include <utility>

#include "doa4_durable.h"
#include "doa4_jukebox_containers.h"
#include "doa4_jukebox_json.h"
#include "doa4_utf8.h"

namespace doa4::jukebox {

namespace fs = std::filesystem;

namespace {

constexpr uint32_t kManifestVersion = 1;
constexpr size_t kMaxManifestBytes = 8u * 1024u * 1024u;

const char* FormatToString(AudioFormat fmt) {
  switch (fmt) {
    case AudioFormat::kDoa4Xwb: return "doa4_xwb";
    case AudioFormat::kAdx: return "adx";
    case AudioFormat::kMp3: return "mp3";
    case AudioFormat::kWav: return "wav";
    case AudioFormat::kOpus: return "opus";
  }
  return "adx";
}

std::optional<AudioFormat> ParseFormat(std::string_view s) {
  if (s == "doa4_xwb") return AudioFormat::kDoa4Xwb;
  if (s == "adx") return AudioFormat::kAdx;
  if (s == "mp3") return AudioFormat::kMp3;
  if (s == "wav") return AudioFormat::kWav;
  if (s == "opus") return AudioFormat::kOpus;
  return std::nullopt;
}

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b);

std::optional<AudioFormat> InferFormatFromExtension(std::string_view rel_path) {
  const size_t slash = rel_path.find_last_of("/\\");
  const size_t dot = rel_path.find_last_of('.');
  if (dot == std::string_view::npos || (slash != std::string_view::npos && dot < slash)) {
    return std::nullopt;
  }
  const std::string_view ext = rel_path.substr(dot);
  if (EqualsIgnoreCaseAscii(ext, ".mp3")) return AudioFormat::kMp3;
  if (EqualsIgnoreCaseAscii(ext, ".wav")) return AudioFormat::kWav;
  if (EqualsIgnoreCaseAscii(ext, ".adx")) return AudioFormat::kAdx;
  if (EqualsIgnoreCaseAscii(ext, ".opus")) return AudioFormat::kOpus;
  if (EqualsIgnoreCaseAscii(ext, ".xwb")) return AudioFormat::kDoa4Xwb;
  return std::nullopt;
}

struct ParsedManifestEntry {
  TrackInfo info;
  bool has_explicit_format = false;
};

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    const unsigned char ca = static_cast<unsigned char>(a[i]);
    const unsigned char cb = static_cast<unsigned char>(b[i]);
    if (std::tolower(ca) != std::tolower(cb)) return false;
  }
  return true;
}

// Rejects empty paths, null bytes, Windows drive prefixes, leading separators,
// and any ".." traversal component on both Windows and Linux.
bool IsSafeRelativeManifestPath(std::string_view rel) {
  if (rel.empty()) return false;
  if (rel.find('\0') != std::string_view::npos) return false;
  if (rel[0] == '/' || rel[0] == '\\') return false;
  if (rel.size() >= 2 && std::isalpha(static_cast<unsigned char>(rel[0])) && rel[1] == ':') {
    return false;
  }
  size_t pos = 0;
  while (pos < rel.size()) {
    size_t sep = rel.find_first_of("/\\", pos);
    const std::string_view seg =
        (sep == std::string_view::npos) ? rel.substr(pos) : rel.substr(pos, sep - pos);
    if (seg == "..") return false;
    if (sep == std::string_view::npos) break;
    pos = sep + 1;
  }
  return true;
}

std::string ManifestFileField(const fs::path& file_path) {
  if (file_path.empty()) return {};
  if (file_path.is_absolute()) {
    return doa4::Utf8(file_path.filename());
  }
  return doa4::Utf8Generic(file_path);
}

fs::path FindChildCaseInsensitive(const fs::path& dir, std::string_view target_name) {
  const fs::path exact = dir / doa4::PathFromUtf8(target_name);
  std::error_code ec;
  if (fs::exists(exact, ec) && !ec) return exact;

  ec.clear();
  if (!fs::is_directory(dir, ec) || ec) return {};
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    const std::string name = doa4::Utf8(entry.path().filename());
    if (EqualsIgnoreCaseAscii(name, target_name)) return entry.path();
  }
  return {};
}

struct Doa4AliasRow {
  uint32_t primary_cue_id;
  uint32_t alias_cue_id;
};

// Exact alias pairs verified from DOA4's SndCueTableRow (0x821881B0) + bgm_stream.xsb.
constexpr Doa4AliasRow kDoa4Aliases[] = {
    {0x80000003u, 0x80000004u},  // bgm_bas <- bgm_bas_doa2
    {0x80000003u, 0x80000005u},  // bgm_bas <- bgm_bas_doa3
    {0x8000000bu, 0x8000000cu},  // bgm_ein <- bgm_ein_doa2
    {0x80000010u, 0x80000011u},  // bgm_hel_doa2 <- bgm_hel_doa3
    {0x8000001cu, 0x8000001du},  // bgm_ryu <- bgm_ryu_doa2
    {0x8000001cu, 0x8000001eu},  // bgm_ryu <- bgm_ryu_doa3
    {0x8000001fu, 0x80000025u},  // bgm_select <- bgm_ups
    {0x80000027u, 0x80000034u},  // rmx_alp <- rmx_kas
    {0x80000028u, 0x80000030u},  // rmx_aya <- rmx_hak
    {0x8000002au, 0x80000037u},  // rmx_bay <- rmx_leo
    {0x8000002bu, 0x80000036u},  // rmx_boy <- rmx_lei
    {0x8000002cu, 0x80000033u},  // rmx_bra <- rmx_jan
    {0x8000002du, 0x80000031u},  // rmx_cri <- rmx_hel
    {0x8000002eu, 0x80000032u},  // rmx_ein <- rmx_hyt
    {0x80000038u, 0x8000003au},  // rmx_lis <- rmx_tin
};

struct Doa4Seed {
  const char* id;
  const char* title;
  const char* subtitle;
  const char* category;
  bool default_in_pool;
  uint32_t cue_id;
  int32_t intro_wave;
  int32_t loop_wave;
  uint8_t xsb_vol;
  uint32_t sample_rate;
  uint32_t channels;
  uint32_t total_frames;
};

// 46 unique DOA4 cues verified directly from SndCueTableRow (0x821881B0),
// bgm_stream.xsb v31, and SOUND/bgm_stream.xwb v23 (86 entries).
constexpr Doa4Seed kDoa4Seeds[] = {
    {"doa4:bgm_alp", "Alpha-152", "Alpha-152 Theme", "Character", true, 0x80000000u, 2, 3, 143, 48000, 2, 17267456},
    {"doa4:bgm_amazing", "Amazing", "Aerosmith", "Bonus", false, 0x80000001u, -1, 0, 143, 48000, 2, 17076480},
    {"doa4:bgm_aya", "Shade", "Ayane Theme", "Character", true, 0x80000002u, 4, 5, 135, 48000, 2, 15119616},
    {"doa4:bgm_bas", "Steel Horse Rider", "Bass Theme", "Character", true, 0x80000003u, 6, 7, 153, 48000, 2, 10394240},
    {"doa4:bgm_bay", "Bayman Theme", "Bayman", "Character", true, 0x80000006u, 8, 9, 151, 48000, 2, 8129920},
    {"doa4:bgm_boy", "Successor", "Eliot Theme", "Character", true, 0x80000007u, 10, 11, 139, 48000, 2, 12438016},
    {"doa4:bgm_bra", "Drunk Wolf", "Brad Wong Theme", "Character", true, 0x80000008u, 12, 13, 143, 48000, 2, 16024448},
    {"doa4:bgm_cri", "Serpent Dance", "Christie Theme", "Character", true, 0x80000009u, 14, 15, 141, 48000, 2, 9630778},
    {"doa4:bgm_eat", "Eat the Rich", "Aerosmith", "Bonus", false, 0x8000000au, -1, 1, 165, 48000, 2, 12024320},
    {"doa4:bgm_ein", "Turn On The Lights", "Ein Theme", "Character", true, 0x8000000bu, 82, 83, 153, 44100, 2, 15440465},
    {"doa4:bgm_gen", "Mentor", "Gen Fu Theme", "Character", true, 0x8000000du, 16, 17, 156, 48000, 2, 10987678},
    {"doa4:bgm_hak", "Hitomi Theme", "Hitomi", "Character", true, 0x8000000eu, 18, 19, 143, 48000, 2, 15511808},
    {"doa4:bgm_hel", "Solitary Desperation", "Helena Theme", "Character", true, 0x8000000fu, 21, 22, 170, 48000, 2, 11039669},
    {"doa4:bgm_hel_doa2", "Blazed Up Melpomene", "Helena (DOA2)", "Character", true, 0x80000010u, 84, 85, 160, 44100, 2, 15990006},
    {"doa4:bgm_heli", "Helicopter", "Stage Cue", "Cue", false, 0x80000012u, -1, 20, 175, 48000, 2, 1042053},
    {"doa4:bgm_hyt", "The Wind Is Howling", "Hayate Theme", "Character", true, 0x80000013u, 23, 24, 143, 48000, 2, 15434240},
    {"doa4:bgm_jan", "Fang", "Jann Lee Theme", "Character", true, 0x80000014u, 25, 26, 153, 48000, 2, 9135883},
    {"doa4:bgm_kas", "Purity", "Kasumi Theme", "Character", true, 0x80000015u, 27, 28, 165, 48000, 2, 9533185},
    {"doa4:bgm_kor", "Moonlit Lady", "Kokoro Theme", "Character", true, 0x80000016u, 29, 30, 151, 48000, 2, 12476288},
    {"doa4:bgm_lei", "Flowerbed", "Leifang Theme", "Character", true, 0x80000017u, 31, 32, 151, 48000, 2, 14263296},
    {"doa4:bgm_leo", "Russian Roulette", "Leon Theme", "Character", true, 0x80000018u, 33, 34, 147, 48000, 2, 9841731},
    {"doa4:bgm_lis", "La Mariposa Theme", "La Mariposa (Lisa)", "Character", true, 0x80000019u, 35, 36, 165, 48000, 2, 11142272},
    {"doa4:bgm_market", "Market", "Story Cue", "Story", false, 0x8000001au, -1, 37, 143, 48000, 2, 2896987},
    {"doa4:bgm_ringin", "Ring In", "Jingle", "Cue", false, 0x8000001bu, -1, 49, 151, 48000, 2, 966544},
    {"doa4:bgm_ryu", "Hunter's Moon", "Ryu Hayabusa Theme", "Character", true, 0x8000001cu, 38, 39, 160, 48000, 2, 8815897},
    {"doa4:bgm_select", "Character Select", "Menu", "Menu", false, 0x8000001fu, 40, 41, 113, 48000, 2, 7327524},
    {"doa4:bgm_shop", "Zack's Shop", "Shop", "Menu", false, 0x80000020u, 42, 43, 131, 48000, 2, 3895516},
    {"doa4:bgm_spa", "SPARTAN-458", "Nassau Station / Nicole", "Stage", true, 0x80000021u, -1, 44, 191, 44100, 2, 11031975},
    {"doa4:bgm_sparring", "Sparring", "Training Mode", "Sparring", false, 0x80000022u, 45, 46, 156, 48000, 2, 14590208},
    {"doa4:bgm_tin", "Tribal Beats", "Tina Theme", "Character", true, 0x80000023u, 47, 48, 143, 48000, 2, 14676096},
    {"doa4:bgm_tng", "Jintsuriki", "Tengu Theme", "Character", true, 0x80000024u, 50, 51, 165, 44100, 2, 17165811},
    {"doa4:bgm_zac", "Zany Zapper", "Zack Theme", "Character", true, 0x80000026u, 52, 53, 127, 48000, 2, 10111453},
    {"doa4:rmx_alp", "Alpha-152 / Kasumi Remix", "Crash Club", "Remix", true, 0x80000027u, 66, 67, 170, 48000, 2, 11934418},
    {"doa4:rmx_aya", "Ayane / Hitomi Remix", "Crash Club", "Remix", true, 0x80000028u, 54, 55, 170, 48000, 2, 9534555},
    {"doa4:rmx_bas", "Bass Remix", "Crash Club", "Remix", true, 0x80000029u, 56, 57, 170, 48000, 2, 6472904},
    {"doa4:rmx_bay", "Bayman / Leon Remix", "Crash Club", "Remix", true, 0x8000002au, 72, 73, 170, 48000, 2, 11434541},
    {"doa4:rmx_boy", "Eliot / Leifang Remix", "Crash Club", "Remix", true, 0x8000002bu, 70, 71, 165, 48000, 2, 10697353},
    {"doa4:rmx_bra", "Brad Wong / Jann Lee Remix", "Crash Club", "Remix", true, 0x8000002cu, 64, 65, 175, 48000, 2, 8721109},
    {"doa4:rmx_cri", "Christie / Helena Remix", "Crash Club", "Remix", true, 0x8000002du, 62, 63, 175, 48000, 2, 5875181},
    {"doa4:rmx_ein", "Ein / Hayate Remix", "Crash Club", "Remix", true, 0x8000002eu, 58, 59, 165, 48000, 2, 8742356},
    {"doa4:rmx_gen", "Gen Fu Remix", "Crash Club", "Remix", true, 0x8000002fu, 60, 61, 170, 48000, 2, 9981000},
    {"doa4:rmx_kor", "Kokoro Remix", "Crash Club", "Remix", true, 0x80000035u, 68, 69, 160, 48000, 2, 11428020},
    {"doa4:rmx_lis", "La Mariposa / Tina Remix", "Crash Club", "Remix", true, 0x80000038u, 76, 77, 170, 48000, 2, 7336137},
    {"doa4:rmx_ryu", "Ryu Hayabusa Remix", "Crash Club", "Remix", true, 0x80000039u, 74, 75, 170, 48000, 2, 9848529},
    {"doa4:rmx_tng", "Tengu Remix", "Crash Club", "Remix", true, 0x8000003bu, 78, 79, 170, 48000, 2, 6939201},
    {"doa4:rmx_zac", "Zack Remix", "Crash Club", "Remix", true, 0x8000003cu, 80, 81, 165, 48000, 2, 13427948},
};

struct ImportedSeed {
  const char* id;
  const char* title;
  const char* subtitle;
  const char* category;
  AudioFormat format;
  bool default_in_pool;
  uint32_t sample_rate;
  uint32_t channels;
  uint32_t total_frames;
  uint32_t loop_start;
  uint32_t loop_end;
};

// 50 unique DOA2U ADX v3 tracks from bgm.afs (skipping dummy.adx and duplicate slot 34 bgm_doa2_he_end.adx).
constexpr ImportedSeed kDoa2uSeeds[] = {
    {"doa2u:bgm_doa2_ks", "Kasumi Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 10167885, 514016, 9870452},
    {"doa2u:bgm_doa2_ln", "Leon Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8958325, 802656, 8739465},
    {"doa2u:bgm_doa2_gn", "Gen Fu Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8288290, 893536, 8048554},
    {"doa2u:bgm_doa2_zk", "Zack Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8685346, 78848, 8389209},
    {"doa2u:bgm_doa2_tg", "Tengu Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 9313825, 841472, 9003650},
    {"doa2u:bgm_doa2_le", "Leifang Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7723704, 320832, 7456496},
    {"doa2u:bgm_doa2_jn", "Jann Lee Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7232225, 906944, 6954489},
    {"doa2u:bgm_doa2_tn", "Tina Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8913126, 82080, 8711462},
    {"doa2u:bgm_doa2_ba", "Bass Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7777580, 921152, 7362935},
    {"doa2u:bgm_doa2_ry", "Ryu Hayabusa Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7819804, 142080, 7479834},
    {"doa2u:bgm_doa2_ay", "Ayane Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7797267, 882240, 7401214},
    {"doa2u:bgm_doa2_he", "Blazed Up Melpomene", "Helena Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8585031, 805248, 8397637},
    {"doa2u:bgm_doa2_ei", "Ein Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8537239, 249856, 7845173},
    {"doa2u:bgm_doa2_by", "Bayman Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 9711334, 1658048, 8714049},
    {"doa2u:bgm_doa2_ko", "Hitomi / Kokoro Theme", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 8990732, 1341056, 8984990},
    {"doa2u:bgm_doa2_sel", "Character Select", "DOA2 Ultimate", "Menu", AudioFormat::kAdx, false, 44100, 2, 3365868, 274752, 1739330},
    {"doa2u:bgm_doa2_staffroll", "Staff Roll", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 3347497, 0, 0},
    {"doa2u:bgm_doa2_name", "Name Entry", "DOA2 Ultimate", "Menu", AudioFormat::kAdx, false, 44100, 2, 1430083, 70592, 635085},
    {"doa2u:bgm_doa2_trainning", "Training", "DOA2 Ultimate", "Sparring", AudioFormat::kAdx, false, 44100, 2, 11286659, 5735328, 10573600},
    {"doa2u:bgm_doa2_zk_end", "Zack Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 2080733, 0, 0},
    {"doa2u:bgm_doa2_he_end", "Helena Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 1219833, 0, 0},
    {"doa2u:bgm_doa2_jn_end", "Jann Lee Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 655672, 0, 0},
    {"doa2u:bgm_doa2_tn_end", "Tina Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 4186802, 0, 0},
    {"doa2u:bgm_doa2_he_con", "Helena Continue", "DOA2 Ultimate", "Cue", AudioFormat::kAdx, false, 44100, 2, 730247, 0, 0},
    {"doa2u:bgm_doa2_ei_con", "Ein Continue", "DOA2 Ultimate", "Cue", AudioFormat::kAdx, false, 44100, 2, 1277743, 0, 0},
    {"doa2u:bgm_doa2_ba_con", "Bass Continue", "DOA2 Ultimate", "Cue", AudioFormat::kAdx, false, 44100, 2, 647962, 0, 0},
    {"doa2u:bgm_doa2_rplyend", "Replay Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 2814449, 0, 0},
    {"doa2u:bgm_doa2_tagend", "Tag Ending", "DOA2 Ultimate", "Ending", AudioFormat::kAdx, false, 44100, 2, 1835753, 0, 0},
    {"doa2u:bgm_doa2_gn2", "Gen Fu Theme (Alt)", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7352052, 3090432, 6621473},
    {"doa2u:bgm_doa2_le2", "Leifang Theme (Alt)", "DOA2 Ultimate", "Character", AudioFormat::kAdx, true, 44100, 2, 7765676, 842400, 7409898},
    {"doa2u:doa12_e3_bgm", "DOA1/2 E3 Theme", "Bonus", "Bonus", AudioFormat::kAdx, true, 44100, 2, 9782172, 0, 0},
    {"doa2u:rmx_ks", "Kasumi Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 5877991, 528000, 5747403},
    {"doa2u:rmx_ln", "Leon Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 5821601, 1099808, 5803808},
    {"doa2u:rmx_gn", "Gen Fu Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 5022934, 835360, 5002817},
    {"doa2u:rmx_zk", "Zack Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 6565360, 695168, 6516367},
    {"doa2u:rmx_tg", "Tengu Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 3753927, 935072, 3655951},
    {"doa2u:rmx_le", "Leifang Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 5767133, 1362144, 5595746},
    {"doa2u:rmx_jn", "Jann Lee Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 4550179, 756704, 4385500},
    {"doa2u:rmx_tn", "Tina Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 3813103, 693952, 3718114},
    {"doa2u:rmx_ba", "Bass Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 3414611, 705504, 3326304},
    {"doa2u:rmx_ry", "Ryu Hayabusa Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 4928152, 727136, 4887743},
    {"doa2u:rmx_ay", "Ayane Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 4660530, 302400, 4535976},
    {"doa2u:rmx_he", "Helena Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 3064807, 600448, 2999932},
    {"doa2u:rmx_ei", "Ein Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 4565088, 1058976, 4545468},
    {"doa2u:rmx_by", "Bayman Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 2837780, 648576, 2766297},
    {"doa2u:rmx_ko", "Hitomi / Kokoro Remix", "DOA2 Ultimate", "Remix", AudioFormat::kAdx, true, 44100, 2, 8990732, 1341056, 8984990},
    {"doa2u:bgm_doa2_online", "DOA Online Lobby", "DOA2 Ultimate", "Bonus", AudioFormat::kAdx, false, 44100, 2, 5983096, 1125184, 5963578},
    {"doa2u:dreamon", "Dream On", "Aerosmith", "Bonus", AudioFormat::kAdx, false, 44100, 2, 11662602, 0, 0},
    {"doa2u:ups", "Upside Down", "DOA2 Ultimate", "Bonus", AudioFormat::kAdx, false, 44100, 2, 6000409, 666720, 5500477},
    {"doa2u:tgs2004", "TGS 2004 Trailer", "DOA2 Ultimate", "Bonus", AudioFormat::kAdx, false, 44100, 2, 11030959, 0, 0},
};

// 26 DOA3 ADX v3 tracks verified slot-for-slot against Default.xbe pointer table
// 0x002d4918 and bgm.afs durations/loop bounds (skipping dummy slot 26).
constexpr ImportedSeed kDoa3Seeds[] = {
    {"doa3:ks_sng", "Eternity", "Kasumi Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7905865, 315968, 7898780},
    {"doa3:gy_sng", "Reincarnate", "Hayate Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7702329, 710528, 7701444},
    {"doa3:fa_sng", "Four Thousand", "Gen Fu Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7611014, 893600, 7609034},
    {"doa3:kl_sng", "I don't believe it!", "Zack Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 10439611, 311584, 8560632},
    {"doa3:bn_sng", "Red Moon", "Leon Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 9213171, 2146944, 9182191},
    {"doa3:le_sng", "Mayflower", "Leifang Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8398408, 894848, 8365791},
    {"doa3:lu_sng", "Trip", "Jann Lee Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7717094, 705824, 7673481},
    {"doa3:tn_sng", "True Beauty", "Tina Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8676805, 875744, 8674468},
    {"doa3:ba_sng", "Power Shovel", "Bass Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8016304, 594464, 8008973},
    {"doa3:km_sng", "Look Ahead", "Ryu Hayabusa Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7365375, 787552, 7364636},
    {"doa3:ay_sng", "Prismatic Butterfly", "Ayane Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8466064, 226816, 8391600},
    {"doa3:hi_sng", "It's to Show", "Hitomi Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 7792427, 674432, 7746466},
    {"doa3:ni_sng", "Knifepoint", "Bayman Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8316535, 453376, 8315629},
    {"doa3:su_sng", "Cracker", "Brad Wong Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8468391, 920352, 8467194},
    {"doa3:ko_sng", "Monster", "Christie Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8604086, 918144, 8562122},
    {"doa3:go_sng", "Blood Tie", "Helena Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8643375, 704896, 8643031},
    {"doa3:sa_sng", "Karma", "Genra / Omega Theme", "Character", AudioFormat::kAdx, true, 44100, 2, 8727724, 1653568, 8709567},
    {"doa3:sel_sng", "Deep Impact", "Character Select", "Menu", AudioFormat::kAdx, false, 44100, 2, 3096651, 13088, 3092153},
    {"doa3:name_sng", "A Wind", "Name Entry", "Menu", AudioFormat::kAdx, false, 44100, 2, 1239025, 302432, 1210281},
    {"doa3:training_sng", "Conditioning", "Sparring", "Sparring", AudioFormat::kAdx, false, 44100, 2, 7938205, 661184, 7937685},
    {"doa3:tgs_sng", "X-ray", "TGS / E3", "Bonus", AudioFormat::kAdx, false, 44100, 2, 11039129, 0, 0},
    {"doa3:c14_sng", "Continue / Ending Cue", "Short Cue", "Ending", AudioFormat::kAdx, false, 44100, 2, 745841, 0, 0},
    {"doa3:amazing", "Amazing", "Aerosmith", "Bonus", AudioFormat::kAdx, false, 44100, 2, 15688730, 0, 0},
    {"doa3:hometonight", "Home Tonight", "Aerosmith", "Bonus", AudioFormat::kAdx, false, 44100, 2, 8555110, 0, 0},
    {"doa3:ninelives", "Nine Lives", "Aerosmith", "Bonus", AudioFormat::kAdx, false, 44100, 2, 10636529, 0, 0},
    {"doa3:endroll_sng", "Staff Roll", "Ending", "Ending", AudioFormat::kAdx, false, 44100, 2, 2116748, 705536, 2116680},
};

// 21 DOAX2 tracks: 18 licensed MP3 songs + 3 original XMA2 BGM tracks decoded to WAV.
constexpr ImportedSeed kDoax2Seeds[] = {
    {"doax2:BWitched", "If It Don't Fit", "B*Witched", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:BahaMen1", "Double Lovin'", "Baha Men", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:BahaMen2", "Holla!", "Baha Men", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:BigMountain", "Sweet Sensual Love", "Big Mountain", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:BobMarley", "Is This Love", "Bob Marley", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:DianaKing", "Summer Breezin'", "Diana King", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:FattyKoo", "Like That Girl", "Fatty Koo", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:GeorgeDuke", "Brazilian Sugar", "George Duke", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:HilaryDuff", "Sweet Sixteen", "Hilary Duff", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:InnerCircle", "Reggae Dancer", "Inner Circle", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:JanetKay", "Lovin' You", "Janet Kay", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:Meja", "How Crazy Are You?", "Meja", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:OlgaTanon", "Quiero Que Me Quieras", "Olga Tanon", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:Play", "Another Love Story", "Play", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:ReelBigFish", "The Kids Don't Like It", "Reel Big Fish", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:SweetFemaleAttitude1", "Dreamin'", "Sweet Female Attitude", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:SweetFemaleAttitude2", "Flowers (Cutfather & Joe Mix)", "Sweet Female Attitude", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:SweetFemaleAttitude3", "Nothing To Lose", "Sweet Female Attitude", "Song", AudioFormat::kMp3, true, 44100, 2, 0, 0, 0},
    {"doax2:bgm_poledance_full", "Pole Dance", "DOAX2 Original", "Bonus", AudioFormat::kWav, true, 48000, 2, 4707840, 384, 4707712},
    {"doax2:bgm_rmx_hak", "Hitomi Remix (DOAX2)", "DOAX2 Original", "Remix", AudioFormat::kWav, true, 44100, 2, 7819264, 539264, 6401152},
    {"doax2:bgm_ending", "Ending Theme", "DOAX2 Original", "Ending", AudioFormat::kWav, false, 44100, 2, 10169856, 384, 10169856},
};

uint32_t JsonToU32(const json::Value* v, uint32_t fallback) {
  if (!v) return fallback;
  const auto iv = v->AsInt();
  if (!iv || *iv < 0 || *iv > static_cast<int64_t>(UINT32_MAX)) return fallback;
  return static_cast<uint32_t>(*iv);
}

float JsonToFiniteFloat(const json::Value* v, float fallback) {
  if (!v) return fallback;
  const auto dv = v->AsDouble();
  if (!dv || !std::isfinite(*dv)) return fallback;
  const float fv = static_cast<float>(*dv);
  return std::isfinite(fv) ? fv : fallback;
}

double JsonToFiniteDouble(const json::Value* v, double fallback) {
  if (!v) return fallback;
  const auto dv = v->AsDouble();
  if (!dv || !std::isfinite(*dv)) return fallback;
  return *dv;
}

}  // namespace

const char* GameKey(Game game) {
  switch (game) {
    case Game::kDoa4: return "doa4";
    case Game::kDoa2u: return "doa2u";
    case Game::kDoa3: return "doa3";
    case Game::kDoaX2: return "doax2";
    case Game::kCount: break;
  }
  return "";
}

const char* GameDisplayName(Game game) {
  switch (game) {
    case Game::kDoa4: return "DOA4";
    case Game::kDoa2u: return "DOA2U";
    case Game::kDoa3: return "DOA3";
    case Game::kDoaX2: return "DOAX2";
    case Game::kCount: break;
  }
  return "";
}

std::optional<Game> ParseGameKey(std::string_view key) {
  if (key == "doa4") return Game::kDoa4;
  if (key == "doa2u") return Game::kDoa2u;
  if (key == "doa3") return Game::kDoa3;
  if (key == "doax2") return Game::kDoaX2;
  return std::nullopt;
}

bool MatchesDoa4Cue(const TrackInfo& track, uint32_t cue_id) {
  if (track.game != Game::kDoa4 || track.doa4_cue_id == 0) return false;
  if (track.doa4_cue_id == cue_id) return true;
  for (const auto& row : kDoa4Aliases) {
    if (row.primary_cue_id == track.doa4_cue_id && row.alias_cue_id == cue_id) {
      return true;
    }
  }
  return false;
}

bool WriteGameManifest(const fs::path& path, Game game, const std::vector<TrackInfo>& tracks) {
  if (game >= Game::kCount) return false;
  std::error_code ec;
  const fs::path parent = path.parent_path();
  if (!parent.empty()) {
    fs::create_directories(parent, ec);
    if (ec) return false;
  }

  std::string out;
  out.reserve(tracks.size() * 256u + 128u);
  out += "{\n";
  out += "  \"version\": 1,\n";
  out += "  \"game\": ";
  json::AppendQuotedString(out, GameKey(game));
  out += ",\n";
  out += "  \"tracks\": [\n";
  for (size_t i = 0; i < tracks.size(); ++i) {
    const TrackInfo& t = tracks[i];
    out += "    {\n";
    out += "      \"id\": ";
    json::AppendQuotedString(out, t.id);
    out += ",\n";
    out += "      \"title\": ";
    json::AppendQuotedString(out, t.title);
    out += ",\n";
    out += "      \"subtitle\": ";
    json::AppendQuotedString(out, t.subtitle);
    out += ",\n";
    out += "      \"category\": ";
    json::AppendQuotedString(out, t.category);
    out += ",\n";
    out += "      \"format\": ";
    json::AppendQuotedString(out, FormatToString(t.format));
    out += ",\n";
    out += "      \"file\": ";
    json::AppendQuotedString(out, ManifestFileField(t.file_path));
    out += ",\n";
    out += "      \"default_in_pool\": ";
    out += t.default_in_pool ? "true" : "false";
    out += ",\n";
    out += "      \"sample_rate\": ";
    out += std::to_string(t.sample_rate);
    out += ",\n";
    out += "      \"channels\": ";
    out += std::to_string(t.channels);
    out += ",\n";
    out += "      \"total_frames\": ";
    out += std::to_string(t.total_frames);
    out += ",\n";
    out += "      \"loop_start\": ";
    out += std::to_string(t.loop_start);
    out += ",\n";
    out += "      \"loop_end\": ";
    out += std::to_string(t.loop_end);
    out += ",\n";
    out += "      \"gain_db\": ";
    json::AppendFiniteDouble(out, t.gain_db, 0.0);
    out += ",\n";
    out += "      \"linear_gain\": ";
    json::AppendFiniteDouble(out, t.linear_gain, 1.0);
    out += ",\n";
    out += "      \"lufs\": ";
    json::AppendFiniteDouble(out, t.lufs, 0.0);
    out += ",\n";
    out += "      \"peak\": ";
    json::AppendFiniteDouble(out, t.peak, 0.0);
    out += "\n    }";
    if (i + 1 < tracks.size()) out.push_back(',');
    out.push_back('\n');
  }
  out += "  ]\n";
  out += "}\n";

  return doa4::durable::WriteFile(path, out).empty();
}

namespace {

std::optional<std::vector<ParsedManifestEntry>> ReadGameManifestEntries(
    const fs::path& path, const fs::path& track_dir) {
  std::error_code ec;
  if (!fs::is_regular_file(path, ec) || ec) return std::nullopt;
  const uint64_t fsz = fs::file_size(path, ec);
  if (ec || fsz == 0 || fsz > kMaxManifestBytes) return std::nullopt;

  std::ifstream in(path, std::ios::binary);
  if (!in) return std::nullopt;
  std::string text;
  text.resize(static_cast<size_t>(fsz));
  in.read(text.data(), static_cast<std::streamsize>(fsz));
  if (!in && !in.eof()) return std::nullopt;

  const auto root = json::Parse(text);
  if (!root || !root->IsObject()) return std::nullopt;

  const auto* ver_v = root->Find("version");
  if (!ver_v || ver_v->AsInt() != static_cast<int64_t>(kManifestVersion)) {
    return std::nullopt;
  }

  const auto* game_v = root->Find("game");
  if (!game_v || !game_v->IsString()) return std::nullopt;
  const auto game = ParseGameKey(*game_v->AsString());
  if (!game) return std::nullopt;

  const auto* tracks_v = root->Find("tracks");
  if (!tracks_v || !tracks_v->IsArray()) return std::nullopt;

  std::vector<ParsedManifestEntry> result;
  result.reserve(tracks_v->arr_val.size());

  for (const auto& item : tracks_v->arr_val) {
    if (!item.IsObject()) continue;
    const auto* id_v = item.Find("id");
    const auto* file_v = item.Find("file");
    if (!id_v || !id_v->IsString() || id_v->str_val.empty()) continue;
    if (!file_v || !file_v->IsString()) continue;
    if (!IsSafeRelativeManifestPath(file_v->str_val)) continue;

    ParsedManifestEntry parsed;
    TrackInfo& info = parsed.info;
    info.id = id_v->str_val;
    info.game = *game;
    if (const auto* v = item.Find("title"); v && v->IsString()) info.title = v->str_val;
    if (const auto* v = item.Find("subtitle"); v && v->IsString()) info.subtitle = v->str_val;
    if (const auto* v = item.Find("category"); v && v->IsString()) info.category = v->str_val;
    if (const auto* v = item.Find("format")) {
      if (!v->IsString()) continue;
      const auto fmt = ParseFormat(v->str_val);
      if (!fmt) continue;
      info.format = *fmt;
      parsed.has_explicit_format = true;
    } else if (const auto inferred = InferFormatFromExtension(file_v->str_val)) {
      info.format = *inferred;
    } else {
      info.format = (*game == Game::kDoa4) ? AudioFormat::kDoa4Xwb : AudioFormat::kAdx;
    }
    if (const auto* v = item.Find("default_in_pool"); v && v->IsBool()) {
      info.default_in_pool = v->bool_val;
    }
    info.sample_rate = JsonToU32(item.Find("sample_rate"), 0);
    info.channels = JsonToU32(item.Find("channels"), 0);
    info.total_frames = JsonToU32(item.Find("total_frames"), 0);
    info.loop_start = JsonToU32(item.Find("loop_start"), 0);
    info.loop_end = JsonToU32(item.Find("loop_end"), 0);
    info.gain_db = JsonToFiniteFloat(item.Find("gain_db"), 0.0f);
    info.linear_gain = JsonToFiniteFloat(item.Find("linear_gain"), 1.0f);
    if (info.linear_gain < 0.0f) info.linear_gain = 1.0f;
    info.lufs = JsonToFiniteDouble(item.Find("lufs"), 0.0);
    info.peak = JsonToFiniteFloat(item.Find("peak"), 0.0f);

    info.file_path = track_dir / doa4::PathFromUtf8(file_v->str_val);
    ec.clear();
    info.available = fs::is_regular_file(info.file_path, ec) && !ec;
    result.push_back(std::move(parsed));
  }

  return result;
}

}  // namespace

std::optional<std::vector<TrackInfo>> ReadGameManifest(const fs::path& path,
                                                       const fs::path& track_dir) {
  auto entries = ReadGameManifestEntries(path, track_dir);
  if (!entries) return std::nullopt;
  std::vector<TrackInfo> result;
  result.reserve(entries->size());
  for (auto& entry : *entries) {
    result.push_back(std::move(entry.info));
  }
  return result;
}

Catalog::Catalog() {
  ResetToCurated();
}

void Catalog::ResetToCurated() {
  tracks_.clear();
  tracks_.reserve(std::size(kDoa4Seeds) + std::size(kDoa2uSeeds) + std::size(kDoa3Seeds) +
                  std::size(kDoax2Seeds));

  auto start_game = [&](Game g) { game_offset_[static_cast<size_t>(g)] = tracks_.size(); };
  auto finish_game = [&](Game g) {
    const size_t idx = static_cast<size_t>(g);
    game_count_[idx] = tracks_.size() - game_offset_[idx];
  };

  start_game(Game::kDoa4);
  for (const auto& s : kDoa4Seeds) {
    TrackInfo t;
    t.id = s.id;
    t.title = s.title;
    t.subtitle = s.subtitle;
    t.category = s.category;
    t.game = Game::kDoa4;
    t.format = AudioFormat::kDoa4Xwb;
    t.default_in_pool = s.default_in_pool;
    t.available = false;
    t.doa4_cue_id = s.cue_id;
    t.xwb_intro_wave = s.intro_wave;
    t.xwb_loop_wave = s.loop_wave;
    t.xsb_vol = s.xsb_vol;
    t.sample_rate = s.sample_rate;
    t.channels = s.channels;
    t.total_frames = s.total_frames;
    tracks_.push_back(std::move(t));
  }
  finish_game(Game::kDoa4);

  auto append_imported = [&](Game g, std::span<const ImportedSeed> seeds) {
    start_game(g);
    for (const auto& s : seeds) {
      TrackInfo t;
      t.id = s.id;
      t.title = s.title;
      t.subtitle = s.subtitle;
      t.category = s.category;
      t.game = g;
      t.format = s.format;
      t.default_in_pool = s.default_in_pool;
      t.available = false;
      t.sample_rate = s.sample_rate;
      t.channels = s.channels;
      t.total_frames = s.total_frames;
      t.loop_start = s.loop_start;
      t.loop_end = s.loop_end;
      tracks_.push_back(std::move(t));
    }
    finish_game(g);
  };

  append_imported(Game::kDoa2u, kDoa2uSeeds);
  append_imported(Game::kDoa3, kDoa3Seeds);
  append_imported(Game::kDoaX2, kDoax2Seeds);

  RebuildIndex();
}

void Catalog::RebuildIndex() {
  index_by_id_.clear();
  index_by_id_.reserve(tracks_.size());
  for (size_t i = 0; i < tracks_.size(); ++i) {
    index_by_id_[tracks_[i].id] = i;
  }
}

void Catalog::Load(const fs::path& game_root, const fs::path& user_data) {
  ResetToCurated();

  // 1. DOA4 native wavebank: <game_root>/SOUND/bgm_stream.xwb (case-insensitive).
  if (!game_root.empty()) {
    const fs::path sound_dir = FindChildCaseInsensitive(game_root, "SOUND");
    const fs::path xwb_path =
        sound_dir.empty() ? fs::path{} : FindChildCaseInsensitive(sound_dir, "bgm_stream.xwb");
    std::error_code ec;
    if (!xwb_path.empty() && fs::is_regular_file(xwb_path, ec) && !ec) {
      const uint64_t xwb_size = fs::file_size(xwb_path, ec);
      if (!ec && xwb_size > 0) {
        std::ifstream xwb_file(xwb_path, std::ios::binary);
        if (xwb_file) {
          containers::ReadAtFn read_at = [&](uint64_t off, void* dst, size_t n) -> bool {
            if (off > xwb_size || n > xwb_size - off) return false;
            xwb_file.clear();
            xwb_file.seekg(static_cast<std::streamoff>(off), std::ios::beg);
            if (!xwb_file) return false;
            xwb_file.read(static_cast<char*>(dst), static_cast<std::streamsize>(n));
            return xwb_file.gcount() == static_cast<std::streamsize>(n);
          };
          if (const auto info = containers::ParseXwbHeader(read_at, xwb_size)) {
            const size_t entry_count = info->entries.size();
            const size_t off4 = game_offset_[static_cast<size_t>(Game::kDoa4)];
            const size_t cnt4 = game_count_[static_cast<size_t>(Game::kDoa4)];
            for (size_t i = 0; i < cnt4; ++i) {
              TrackInfo& t = tracks_[off4 + i];
              const bool loop_ok =
                  t.xwb_loop_wave >= 0 && static_cast<size_t>(t.xwb_loop_wave) < entry_count;
              const bool intro_ok =
                  t.xwb_intro_wave < 0 || static_cast<size_t>(t.xwb_intro_wave) < entry_count;
              if (loop_ok && intro_ok) {
                const auto& wave = info->entries[static_cast<size_t>(t.xwb_loop_wave)];
                t.available = true;
                t.file_path = xwb_path;
                if (wave.sample_rate > 0) t.sample_rate = wave.sample_rate;
                if (wave.channels > 0) t.channels = wave.channels;
                uint64_t combined_frames = wave.duration_samples;
                if (t.xwb_intro_wave >= 0) {
                  const auto& intro = info->entries[static_cast<size_t>(t.xwb_intro_wave)];
                  if (intro.duration_samples > 0) {
                    if (intro.sample_rate > 0 && t.sample_rate > 0 &&
                        intro.sample_rate != t.sample_rate) {
                      combined_frames += static_cast<uint64_t>(std::llround(
                          static_cast<double>(intro.duration_samples) *
                          static_cast<double>(t.sample_rate) /
                          static_cast<double>(intro.sample_rate)));
                    } else {
                      combined_frames += intro.duration_samples;
                    }
                  }
                }
                if (combined_frames > 0) {
                  t.total_frames = static_cast<uint32_t>(
                      std::min<uint64_t>(combined_frames, UINT32_MAX));
                }
              }
            }
          }
        }
      }
    }
  }

  // 2. Imported games: <user_data>/jukebox/<game>/manifest.json.
  if (!user_data.empty()) {
    const fs::path jb_root = user_data / "jukebox";
    const Game imported_games[] = {Game::kDoa2u, Game::kDoa3, Game::kDoaX2};
    for (Game g : imported_games) {
      const fs::path game_dir = jb_root / GameKey(g);
      const fs::path manifest_path = game_dir / "manifest.json";
      const auto manifest_tracks = ReadGameManifestEntries(manifest_path, game_dir);
      if (!manifest_tracks) continue;

      std::vector<TrackInfo> extras;
      for (const ParsedManifestEntry& entry : *manifest_tracks) {
        const TrackInfo& m = entry.info;
        if (m.game != g) continue;
        const auto it = index_by_id_.find(m.id);
        if (it != index_by_id_.end() && tracks_[it->second].game == g) {
          TrackInfo& dst = tracks_[it->second];
          if (!m.title.empty()) dst.title = m.title;
          if (!m.subtitle.empty()) dst.subtitle = m.subtitle;
          if (!m.category.empty()) dst.category = m.category;
          if (entry.has_explicit_format) dst.format = m.format;
          dst.file_path = m.file_path;
          dst.available = m.available;
          if (m.sample_rate > 0) dst.sample_rate = m.sample_rate;
          if (m.channels > 0) dst.channels = m.channels;
          if (m.total_frames > 0) dst.total_frames = m.total_frames;
          dst.loop_start = m.loop_start;
          dst.loop_end = m.loop_end;
          dst.gain_db = m.gain_db;
          dst.linear_gain = m.linear_gain;
          dst.lufs = m.lufs;
          dst.peak = m.peak;
        } else if (it == index_by_id_.end()) {
          extras.push_back(m);
        }
      }

      if (!extras.empty()) {
        const size_t gi = static_cast<size_t>(g);
        const size_t insert_pos = game_offset_[gi] + game_count_[gi];
        tracks_.insert(tracks_.begin() + static_cast<ptrdiff_t>(insert_pos), extras.begin(),
                       extras.end());
        game_count_[gi] += extras.size();
        for (size_t k = gi + 1; k < static_cast<size_t>(Game::kCount); ++k) {
          game_offset_[k] += extras.size();
        }
        RebuildIndex();
      }
    }
  }
}

std::span<const TrackInfo> Catalog::TracksFor(Game game) const {
  const size_t idx = static_cast<size_t>(game);
  if (idx >= static_cast<size_t>(Game::kCount)) return {};
  return std::span<const TrackInfo>(tracks_.data() + game_offset_[idx], game_count_[idx]);
}

const TrackInfo* Catalog::FindById(std::string_view id) const {
  const auto it = index_by_id_.find(std::string(id));
  if (it == index_by_id_.end()) return nullptr;
  return &tracks_[it->second];
}

size_t Catalog::ImportedCount(Game game) const {
  size_t count = 0;
  for (const TrackInfo& t : TracksFor(game)) {
    if (t.available) ++count;
  }
  return count;
}

}  // namespace doa4::jukebox
