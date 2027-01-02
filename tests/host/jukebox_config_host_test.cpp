#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "../../src/doa4_jukebox_catalog.h"
#include "../../src/doa4_jukebox_config.h"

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

namespace fs = std::filesystem;
using namespace doa4::jukebox;

void PutBe32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0] = uint8_t((v >> 24) & 0xFFu);
  buf[off + 1] = uint8_t((v >> 16) & 0xFFu);
  buf[off + 2] = uint8_t((v >> 8) & 0xFFu);
  buf[off + 3] = uint8_t(v & 0xFFu);
}

bool WriteMinimalXwbV23(const fs::path& path, uint32_t entry_count) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  constexpr uint32_t kBankDataOff = 0x30u;
  constexpr uint32_t kBankDataLen = 96u;
  constexpr uint32_t kEntrySize = 24u;
  const uint32_t entry_meta_off = kBankDataOff + kBankDataLen;
  const uint32_t entry_meta_len = entry_count * kEntrySize;
  const uint32_t data_off = (entry_meta_off + entry_meta_len + 0xFFFu) & ~0xFFFu;
  const uint32_t data_len = 256u;

  std::vector<uint8_t> buf(data_off + data_len, 0u);
  buf[0] = 'D';
  buf[1] = 'N';
  buf[2] = 'B';
  buf[3] = 'W';
  PutBe32(buf, 4, 23u);
  PutBe32(buf, 8, kBankDataOff);
  PutBe32(buf, 12, kBankDataLen);
  PutBe32(buf, 16, entry_meta_off);
  PutBe32(buf, 20, entry_meta_len);
  PutBe32(buf, 40, data_off);
  PutBe32(buf, 44, data_len);

  PutBe32(buf, kBankDataOff, 1u);
  PutBe32(buf, kBankDataOff + 4, entry_count);
  PutBe32(buf, kBankDataOff + 72, kEntrySize);

  for (uint32_t i = 0; i < entry_count; ++i) {
    const size_t eo = entry_meta_off + size_t(i) * kEntrySize;
    const uint32_t sr = (i == 44 || i == 50 || i == 51 || i >= 82) ? 44100u : 48000u;
    const uint32_t dur = 1000u;
    const uint32_t fmt = 1u | (2u << 1) | (sr << 4);
    PutBe32(buf, eo + 0, dur << 4);
    PutBe32(buf, eo + 4, fmt);
    PutBe32(buf, eo + 8, 0u);
    PutBe32(buf, eo + 12, 16u);
  }

  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write(reinterpret_cast<const char*>(buf.data()), std::streamsize(buf.size()));
  return bool(out);
}

bool WriteTextFile(const fs::path& path, std::string_view text) {
  std::error_code ec;
  if (!path.parent_path().empty()) {
    fs::create_directories(path.parent_path(), ec);
  }
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write(text.data(), std::streamsize(text.size()));
  return bool(out);
}

std::string ReadTextFile(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return {};
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

fs::path MakeTempDir(const char* tag) {
  const fs::path dir = fs::temp_directory_path() / tag;
  std::error_code ec;
  fs::remove_all(dir, ec);
  fs::create_directories(dir, ec);
  return dir;
}

void TestCatalogCountsAndAliases() {
  Catalog catalog;
  CHECK(catalog.TracksFor(Game::kDoa4).size() == 46u);
  CHECK(catalog.TracksFor(Game::kDoa2u).size() == 50u);
  CHECK(catalog.TracksFor(Game::kDoa3).size() == 26u);
  CHECK(catalog.TracksFor(Game::kDoaX2).size() == 21u);
  CHECK(catalog.AllTracks().size() == 143u);
  CHECK(catalog.TracksFor(Game::kCount).empty());

  auto count_defaults = [&](Game g) {
    size_t n = 0;
    for (const auto& t : catalog.TracksFor(g)) {
      if (t.default_in_pool) ++n;
    }
    return n;
  };
  CHECK(count_defaults(Game::kDoa4) == 38u);
  if (const TrackInfo* t = catalog.FindById("doa4:bgm_amazing")) CHECK(!t->default_in_pool);
  CHECK(count_defaults(Game::kDoa2u) == 33u);
  if (const TrackInfo* t = catalog.FindById("doa2u:bgm_doa2_online")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa2u:dreamon")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa2u:ups")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa2u:tgs2004")) CHECK(!t->default_in_pool);
  CHECK(count_defaults(Game::kDoa3) == 17u);
  if (const TrackInfo* t = catalog.FindById("doa3:tgs_sng")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa3:amazing")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa3:hometonight")) CHECK(!t->default_in_pool);
  if (const TrackInfo* t = catalog.FindById("doa3:ninelives")) CHECK(!t->default_in_pool);
  CHECK(count_defaults(Game::kDoaX2) == 20u);

  std::set<std::string> ids;
  for (const auto& t : catalog.AllTracks()) {
    CHECK(!t.id.empty());
    CHECK(!t.title.empty());
    CHECK(!t.available);
    CHECK(ids.insert(t.id).second);
    const std::string prefix = std::string(GameKey(t.game)) + ":";
    CHECK(t.id.rfind(prefix, 0) == 0);
  }

  // Spot-check verified DOA4 cue IDs, XWB wave indices, svol, and alias cues.
  const TrackInfo* bgm_eat = catalog.FindById("doa4:bgm_eat");
  CHECK(bgm_eat != nullptr);
  if (bgm_eat) {
    CHECK(bgm_eat->doa4_cue_id == 0x8000000au);
    CHECK(bgm_eat->xwb_intro_wave == -1);
    CHECK(bgm_eat->xwb_loop_wave == 1);
    CHECK(bgm_eat->xsb_vol == 165u);
    CHECK(!bgm_eat->default_in_pool);
  }

  const TrackInfo* bgm_spa = catalog.FindById("doa4:bgm_spa");
  CHECK(bgm_spa != nullptr);
  if (bgm_spa) {
    CHECK(bgm_spa->doa4_cue_id == 0x80000021u);
    CHECK(bgm_spa->xwb_intro_wave == -1);
    CHECK(bgm_spa->xwb_loop_wave == 44);
    CHECK(bgm_spa->xsb_vol == 191u);
    CHECK(bgm_spa->sample_rate == 44100u);
    CHECK(bgm_spa->subtitle.find("Nassau Station") != std::string::npos);
    CHECK(bgm_spa->default_in_pool);
  }

  const TrackInfo* bgm_bas = catalog.FindById("doa4:bgm_bas");
  CHECK(bgm_bas != nullptr);
  if (bgm_bas) {
    CHECK(bgm_bas->doa4_cue_id == 0x80000003u);
    CHECK(bgm_bas->xwb_intro_wave == 6);
    CHECK(bgm_bas->xwb_loop_wave == 7);
    CHECK(bgm_bas->xsb_vol == 153u);
    CHECK(MatchesDoa4Cue(*bgm_bas, 0x80000003u));
    CHECK(MatchesDoa4Cue(*bgm_bas, 0x80000004u));  // bgm_bas_doa2
    CHECK(MatchesDoa4Cue(*bgm_bas, 0x80000005u));  // bgm_bas_doa3
    CHECK(!MatchesDoa4Cue(*bgm_bas, 0x80000006u));
  }

  const TrackInfo* bgm_select = catalog.FindById("doa4:bgm_select");
  CHECK(bgm_select != nullptr);
  if (bgm_select) {
    CHECK(bgm_select->doa4_cue_id == 0x8000001fu);
    CHECK(bgm_select->xwb_intro_wave == 40);
    CHECK(bgm_select->xwb_loop_wave == 41);
    CHECK(bgm_select->xsb_vol == 113u);
    CHECK(!bgm_select->default_in_pool);
    CHECK(MatchesDoa4Cue(*bgm_select, 0x8000001fu));
    CHECK(MatchesDoa4Cue(*bgm_select, 0x80000025u));  // bgm_ups
  }

  const TrackInfo* rmx_alp = catalog.FindById("doa4:rmx_alp");
  CHECK(rmx_alp != nullptr);
  if (rmx_alp) {
    CHECK(rmx_alp->doa4_cue_id == 0x80000027u);
    CHECK(rmx_alp->xwb_intro_wave == 66);
    CHECK(rmx_alp->xwb_loop_wave == 67);
    CHECK(rmx_alp->xsb_vol == 170u);
    CHECK(rmx_alp->title == "Alpha-152 / Kasumi Remix");
    CHECK(rmx_alp->subtitle == "Crash Club");
    CHECK(MatchesDoa4Cue(*rmx_alp, 0x80000034u));  // rmx_kas
  }
  const TrackInfo* rmx_bay = catalog.FindById("doa4:rmx_bay");
  CHECK(rmx_bay != nullptr);
  if (rmx_bay) {
    CHECK(rmx_bay->title == "Bayman / Leon Remix");
    CHECK(rmx_bay->subtitle == "Crash Club");
  }
  for (const auto& t : catalog.TracksFor(Game::kDoa4)) {
    if (t.id.rfind("doa4:rmx_", 0) == 0) {
      CHECK(t.subtitle == "Crash Club");
      CHECK(t.subtitle.find("Nassau Station") == std::string::npos);
      CHECK(t.subtitle.find('(') == std::string::npos);
    }
  }

  const TrackInfo* bgm_ein = catalog.FindById("doa4:bgm_ein");
  CHECK(bgm_ein != nullptr);
  if (bgm_ein) {
    CHECK(bgm_ein->xwb_intro_wave == 82);
    CHECK(bgm_ein->xwb_loop_wave == 83);
    CHECK(MatchesDoa4Cue(*bgm_ein, 0x8000000cu));  // bgm_ein_doa2
  }

  const TrackInfo* bgm_ending = catalog.FindById("doax2:bgm_ending");
  CHECK(bgm_ending != nullptr);
  if (bgm_ending) {
    CHECK(!bgm_ending->default_in_pool);
    CHECK(bgm_ending->format == AudioFormat::kWav);
  }

  const TrackInfo* doa3_training = catalog.FindById("doa3:training_sng");
  CHECK(doa3_training != nullptr);
  if (doa3_training) {
    CHECK(!doa3_training->default_in_pool);
    CHECK(doa3_training->format == AudioFormat::kAdx);
  }

  CHECK(catalog.FindById("doa2u:dummy") == nullptr);
  CHECK(catalog.FindById("doa2u:bgm_doa2_he_end") != nullptr);
  CHECK(catalog.FindById("doa2u:bgm_doa2_ks") != nullptr);
  CHECK(catalog.FindById("doa2u:rmx_ko") != nullptr);
}

void TestManifestAndCatalogLoad() {
  const fs::path root = MakeTempDir("doa4_jukebox_cfg_manifest");
  const fs::path game_root = root / "game";
  const fs::path user_data = root / "user";
  const fs::path xwb_path = game_root / "SOUND" / "bgm_stream.xwb";
  CHECK(WriteMinimalXwbV23(xwb_path, 86u));

  const fs::path doa2u_dir = user_data / "jukebox" / "doa2u";
  CHECK(WriteTextFile(doa2u_dir / "bgm_doa2_ks.adx", "ADX!"));
  CHECK(WriteTextFile(doa2u_dir / "rmx_ks.adx", "ADX!"));

  std::vector<TrackInfo> tracks;
  {
    TrackInfo t;
    t.id = "doa2u:bgm_doa2_ks";
    t.title = "Kasumi Theme";
    t.subtitle = "DOA2U";
    t.category = "Character";
    t.game = Game::kDoa2u;
    t.format = AudioFormat::kAdx;
    t.default_in_pool = true;
    t.file_path = doa2u_dir / "bgm_doa2_ks.adx";
    t.sample_rate = 44100u;
    t.channels = 2u;
    t.total_frames = 10167885u;
    t.loop_start = 514016u;
    t.loop_end = 9870452u;
    t.gain_db = -3.5f;
    t.linear_gain = 0.6683f;
    t.lufs = -11.5;
    t.peak = 0.98f;
    tracks.push_back(t);
  }
  {
    // Missing file on disk: should deserialize with available == false.
    TrackInfo t;
    t.id = "doa2u:bgm_doa2_ln";
    t.title = "Leon Theme";
    t.game = Game::kDoa2u;
    t.format = AudioFormat::kAdx;
    t.default_in_pool = true;
    t.file_path = doa2u_dir / "bgm_doa2_ln.adx";
    t.gain_db = std::numeric_limits<float>::quiet_NaN();
    t.linear_gain = std::numeric_limits<float>::infinity();
    tracks.push_back(t);
  }
  {
    // Traversal attempt: must be rejected by ReadGameManifest.
    TrackInfo t;
    t.id = "doa2u:bgm_doa2_gn";
    t.title = "Evil";
    t.game = Game::kDoa2u;
    t.format = AudioFormat::kAdx;
    t.file_path = "../evil.adx";
    tracks.push_back(t);
  }

  const fs::path manifest_path = doa2u_dir / "manifest.json";
  CHECK(WriteGameManifest(manifest_path, Game::kDoa2u, tracks));
  CHECK(!fs::exists(fs::path(manifest_path.string() + ".tmp")));

  // Also inject a raw traversal entry manually to verify ReadGameManifest rejects it.
  const std::string raw_manifest = ReadTextFile(manifest_path);
  CHECK(raw_manifest.find("NaN") == std::string::npos);
  CHECK(raw_manifest.find("Infinity") == std::string::npos);
  CHECK(WriteTextFile(doa2u_dir / "bad_manifest.json",
                      R"({"version":1,"game":"doa2u","tracks":[)"
                      R"({"id":"doa2u:esc","file":"../escape.adx","format":"adx"},)"
                      R"({"id":"doa2u:abs","file":"C:/Windows/win.ini","format":"adx"},)"
                      R"({"id":"doa2u:ok","file":"rmx_ks.adx","format":"adx","gain_db":-2.0,"linear_gain":0.79}]})"));
  auto bad_read = ReadGameManifest(doa2u_dir / "bad_manifest.json", doa2u_dir);
  CHECK(bad_read.has_value());
  if (bad_read) {
    CHECK(bad_read->size() == 1u);
    CHECK((*bad_read)[0].id == "doa2u:ok");
    CHECK((*bad_read)[0].available);
  }

  // Wrong version or corrupt manifest returns nullopt.
  CHECK(WriteTextFile(doa2u_dir / "corrupt.json", "{not json"));
  CHECK(!ReadGameManifest(doa2u_dir / "corrupt.json", doa2u_dir).has_value());
  CHECK(WriteTextFile(doa2u_dir / "v2.json", R"({"version":2,"game":"doa2u","tracks":[]})"));
  CHECK(!ReadGameManifest(doa2u_dir / "v2.json", doa2u_dir).has_value());
  CHECK(!ReadGameManifest(doa2u_dir / "nonexistent.json", doa2u_dir).has_value());

  // Unrecognized or non-string "format" entries are skipped; omitted "format" preserves
  // curated DOAX2 MP3/WAV formats (and infers from extension for ReadGameManifest).
  const fs::path doax2_dir = user_data / "jukebox" / "doax2";
  CHECK(WriteTextFile(doax2_dir / "BWitched.mp3", "MP3"));
  CHECK(WriteTextFile(doax2_dir / "bgm_ending.wav", "WAV"));
  CHECK(WriteTextFile(doax2_dir / "bgm_poledance_full.bin", "WAV"));
  CHECK(WriteTextFile(doax2_dir / "bad_fmt.ogg", "OGG"));
  CHECK(WriteTextFile(doax2_dir / "manifest.json",
                      R"({"version":1,"game":"doax2","tracks":[)"
                      R"({"id":"doax2:bgm_rmx_hak","file":"bad_fmt.ogg","format":"ogg"},)"
                      R"({"id":"doax2:BahaMen1","file":"bad_fmt.ogg","format":123},)"
                      R"({"id":"doax2:BWitched","file":"BWitched.mp3"},)"
                      R"({"id":"doax2:bgm_ending","file":"bgm_ending.wav"},)"
                      R"({"id":"doax2:bgm_poledance_full","file":"bgm_poledance_full.bin"}]})"));
  auto x2_read = ReadGameManifest(doax2_dir / "manifest.json", doax2_dir);
  CHECK(x2_read.has_value());
  if (x2_read) {
    CHECK(x2_read->size() == 3u);
    if (x2_read->size() == 3u) {
      CHECK((*x2_read)[0].id == "doax2:BWitched");
      CHECK((*x2_read)[0].format == AudioFormat::kMp3);
      CHECK((*x2_read)[1].id == "doax2:bgm_ending");
      CHECK((*x2_read)[1].format == AudioFormat::kWav);
      CHECK((*x2_read)[2].id == "doax2:bgm_poledance_full");
    }
  }

  // Catalog::Load checks DOA4 XWB (including intro+loop duration sum), DOA2U manifest, and DOAX2 formats.
  Catalog catalog;
  catalog.Load(game_root, user_data);
  CHECK(catalog.ImportedCount(Game::kDoa4) == 46u);
  CHECK(catalog.ImportedCount(Game::kDoa2u) == 1u);
  CHECK(catalog.ImportedCount(Game::kDoa3) == 0u);
  CHECK(catalog.ImportedCount(Game::kDoaX2) == 3u);
  const TrackInfo* loaded_alp = catalog.FindById("doa4:bgm_alp");
  CHECK(loaded_alp != nullptr && loaded_alp->total_frames == 2000u);  // intro(1000) + loop(1000)
  const TrackInfo* loaded_eat = catalog.FindById("doa4:bgm_eat");
  CHECK(loaded_eat != nullptr && loaded_eat->total_frames == 1000u);  // loop-only(1000)

  const TrackInfo* x2_mp3 = catalog.FindById("doax2:BWitched");
  CHECK(x2_mp3 != nullptr && x2_mp3->available && x2_mp3->format == AudioFormat::kMp3);
  const TrackInfo* x2_wav = catalog.FindById("doax2:bgm_ending");
  CHECK(x2_wav != nullptr && x2_wav->available && x2_wav->format == AudioFormat::kWav);
  const TrackInfo* x2_wav_bin = catalog.FindById("doax2:bgm_poledance_full");
  CHECK(x2_wav_bin != nullptr && x2_wav_bin->available && x2_wav_bin->format == AudioFormat::kWav);
  const TrackInfo* x2_bad_ogg = catalog.FindById("doax2:bgm_rmx_hak");
  CHECK(x2_bad_ogg != nullptr && !x2_bad_ogg->available && x2_bad_ogg->format == AudioFormat::kWav);
  const TrackInfo* x2_bad_num = catalog.FindById("doax2:BahaMen1");
  CHECK(x2_bad_num != nullptr && !x2_bad_num->available && x2_bad_num->format == AudioFormat::kMp3);

  const TrackInfo* ks = catalog.FindById("doa2u:bgm_doa2_ks");
  CHECK(ks != nullptr);
  if (ks) {
    CHECK(ks->available);
    CHECK(std::fabs(ks->gain_db - (-3.5f)) < 1e-4f);
    CHECK(std::fabs(ks->linear_gain - 0.6683f) < 1e-4f);
    CHECK(ks->loop_start == 514016u);
    CHECK(ks->loop_end == 9870452u);
  }
  const TrackInfo* ln = catalog.FindById("doa2u:bgm_doa2_ln");
  CHECK(ln != nullptr && !ln->available);

  // Truncated XWB keeps DOA4 unavailable.
  CHECK(WriteMinimalXwbV23(xwb_path, 40u));
  catalog.Load(game_root, user_data);
  CHECK(catalog.ImportedCount(Game::kDoa4) < 46u);
  const TrackInfo* rmx_zac = catalog.FindById("doa4:rmx_zac");
  CHECK(rmx_zac != nullptr && !rmx_zac->available);

  std::error_code ec;
  fs::remove_all(root, ec);
}

void TestDefaultAndJsonRoundTrip() {
  const Config def = DefaultConfig();
  CHECK(def.version == 1u);
  CHECK(def.preset == Preset::kRetailDefault);
  CHECK(def.play_order == PlayOrder::kInOrder);
  CHECK(def.versus_mode == VersusMode::kRetail);
  CHECK(def.keep_crash_club);
  CHECK(def.keep_halo_stage);
  CHECK(def.story_time_attack_mode == StoryMode::kRetail);
  CHECK(def.menu_slot.mode == SlotMode::kDefault);
  CHECK(def.menu_slot.track_id.empty());
  CHECK(def.sparring_slot.mode == SlotMode::kDefault);
  CHECK(def.sparring_slot.track_id.empty());
  CHECK(def.enabled_games[0]);
  CHECK(!def.enabled_games[1]);
  CHECK(!def.enabled_games[2]);
  CHECK(!def.enabled_games[3]);
  CHECK(def.disabled_tracks.empty());
  CHECK(def.enabled_tracks_override.empty());

  const std::string def_json = SerializeConfig(def);
  CHECK(def_json.find("\"version\": 1") != std::string::npos);
  CHECK(def_json.find("\"preset\": \"retail_default\"") != std::string::npos);
  CHECK(def_json.find("\"play_order\": \"in_order\"") != std::string::npos);
  CHECK(def_json.find("\"versus_mode\": \"retail\"") != std::string::npos);
  CHECK(def_json.find("\"keep_crash_club\": true") != std::string::npos);
  CHECK(def_json.find("\"keep_halo_stage\": true") != std::string::npos);
  CHECK(def_json.find("\"story_time_attack_mode\": \"retail\"") != std::string::npos);
  CHECK(def_json.find("\"menu_slot\"") != std::string::npos);
  CHECK(def_json.find("\"char_select_slot\"") != std::string::npos);
  CHECK(def_json.find("\"online_slot\"") != std::string::npos);
  CHECK(def_json.find("\"sparring_slot\"") != std::string::npos);
  CHECK(def_json.find("\"enabled_games\"") != std::string::npos);
  CHECK(def_json.find("\"disabled_tracks\"") != std::string::npos);
  CHECK(def_json.find("\"enabled_tracks_override\"") != std::string::npos);
  CHECK(def_json.find("\"custom_playlists\"") != std::string::npos);
  CHECK(def.custom_playlists.size() == kCustomPlaylistCount);
  CHECK(def.custom_playlists[0].name == "My Playlist 1" && def.custom_playlists[0].tracks.empty());
  CHECK(def.custom_playlists[1].name == "My Playlist 2" && def.custom_playlists[1].tracks.empty());
  CHECK(def.custom_playlists[2].name == "My Playlist 3" && def.custom_playlists[2].tracks.empty());

  Config custom;
  custom.version = 1u;
  custom.preset = Preset::kCustom;
  custom.play_order = PlayOrder::kShuffle;
  custom.versus_mode = VersusMode::kPlaylist;
  custom.keep_crash_club = false;
  custom.keep_halo_stage = false;
  custom.story_time_attack_mode = StoryMode::kPlaylist;
  custom.menu_slot = {SlotMode::kPinned, "doa4:bgm_kas\"\\test\tline"};
  custom.char_select_slot = {SlotMode::kPinned, "doa3:select_sng"};
  custom.online_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_sel"};
  custom.sparring_slot = {SlotMode::kPlaylist, ""};
  custom.enabled_games = {true, true, false, true};
  custom.disabled_tracks = {"doa4:bgm_kas", "doa4:bgm_aya", "doa4:bgm_kas"};
  custom.enabled_tracks_override = {"doa4:bgm_select", "doax2:bgm_ending"};
  custom.custom_playlists[0].tracks = {"doa4:bgm_kas", "doa2u:bgm_doa2_ks", "doa4:bgm_kas"};
  custom.custom_playlists[1].name = "Late Night Mix";
  custom.custom_playlists[1].tracks = {"doa3:ks_sng"};

  const std::string json = SerializeConfig(custom);
  const Config parsed = ParseConfig(json);
  CHECK(parsed.version == 1u);
  CHECK(parsed.preset == Preset::kCustom);
  CHECK(parsed.play_order == PlayOrder::kShuffle);
  CHECK(parsed.versus_mode == VersusMode::kPlaylist);
  CHECK(!parsed.keep_crash_club);
  CHECK(!parsed.keep_halo_stage);
  CHECK(parsed.story_time_attack_mode == StoryMode::kPlaylist);
  CHECK(parsed.menu_slot.mode == SlotMode::kPinned);
  CHECK(parsed.menu_slot.track_id == "doa4:bgm_kas\"\\test\tline");
  CHECK(parsed.char_select_slot.mode == SlotMode::kPinned);
  CHECK(parsed.char_select_slot.track_id == "doa3:select_sng");
  CHECK(parsed.online_slot.mode == SlotMode::kPinned);
  CHECK(parsed.online_slot.track_id == "doa2u:bgm_doa2_sel");
  CHECK(parsed.sparring_slot.mode == SlotMode::kPlaylist);
  CHECK(parsed.enabled_games[0]);
  CHECK(parsed.enabled_games[1]);
  CHECK(!parsed.enabled_games[2]);
  CHECK(parsed.enabled_games[3]);
  CHECK(parsed.disabled_tracks.size() == 2u);
  CHECK(parsed.enabled_tracks_override.size() == 2u);
  CHECK(parsed.custom_playlists[0].tracks.size() == 2u);
  CHECK(parsed.custom_playlists[1].name == "Late Night Mix");
  CHECK(parsed.custom_playlists[1].tracks.size() == 1u);
  CHECK(parsed.custom_playlists[2].tracks.empty());

  // Unknown fields ignored, escaped unicode + surrogate pair decoded.
  const Config with_extra = ParseConfig(
      R"({"version":1,"future_key":{"nested":[1,2,3]},"preset":"all_games",)"
      R"("menu_slot":{"mode":"pinned","track_id":"a\/\u0041\uD83D\uDE00","extra":true},)"
      R"("disabled_tracks":["x","",123,"x"],"enabled_tracks_override":["y"]})");
  CHECK(with_extra.preset == Preset::kAllGames);
  CHECK(with_extra.menu_slot.mode == SlotMode::kPinned);
  CHECK(with_extra.menu_slot.track_id == "a/A\xF0\x9F\x98\x80");
  CHECK(with_extra.char_select_slot.mode == SlotMode::kDefault);  // omitted char_select_slot defaults cleanly
  CHECK(with_extra.online_slot.mode == SlotMode::kDefault);       // omitted online_slot defaults cleanly
  CHECK(with_extra.disabled_tracks.size() == 1u && with_extra.disabled_tracks[0] == "x");
  CHECK(with_extra.enabled_tracks_override.size() == 1u);

  // Corrupt, truncated, trailing garbage, wrong version, and excessive nesting fall back safely.
  const char* bad_inputs[] = {
      "",
      "[]",
      "{",
      R"({"version":1}) trailing)",
      R"({"version":2,"preset":"all_games"})",
      R"({"version":1.5,"preset":"all_games"})",
      R"({"version":1,"preset":"bogus_preset","keep_crash_club":false})",
  };
  for (size_t i = 0; i < sizeof(bad_inputs) / sizeof(bad_inputs[0]); ++i) {
    const Config c = ParseConfig(bad_inputs[i]);
    if (i < 6) {
      CHECK(c.preset == Preset::kRetailDefault);
      CHECK(c.versus_mode == VersusMode::kRetail);
      CHECK(c.keep_crash_club);
    } else {
      // Unknown enum keeps default preset while valid sibling fields still parse.
      CHECK(c.preset == Preset::kRetailDefault);
      CHECK(!c.keep_crash_club);
    }
  }

  std::string deep(200, '[');
  deep += std::string(200, ']');
  CHECK(ParseConfig(deep).preset == Preset::kRetailDefault);

  // SaveConfig / LoadConfig atomic persistence + missing/corrupt fallback.
  const fs::path root = MakeTempDir("doa4_jukebox_cfg_persist");
  const fs::path cfg_path = root / "nested" / "config.json";
  CHECK(LoadConfig(cfg_path).preset == Preset::kRetailDefault);
  CHECK(SaveConfig(cfg_path, custom));
  CHECK(!fs::exists(fs::path(cfg_path.string() + ".tmp")));
  const Config loaded = LoadConfig(cfg_path);
  CHECK(loaded.preset == Preset::kCustom);
  CHECK(loaded.menu_slot.track_id == "doa4:bgm_kas\"\\test\tline");
  CHECK(WriteTextFile(cfg_path, "{corrupt"));
  CHECK(LoadConfig(cfg_path).preset == Preset::kRetailDefault);

  std::error_code ec;
  fs::remove_all(root, ec);
}

void TestPresetsAndTrackInclusion() {
  Catalog catalog;
  Config cfg = DefaultConfig();

  // Retail Default preserves stage exceptions, story mode, and slots.
  cfg.keep_crash_club = false;
  cfg.keep_halo_stage = false;
  cfg.story_time_attack_mode = StoryMode::kPlaylist;
  cfg.menu_slot = {SlotMode::kPinned, "doa4:bgm_kas"};
  cfg.sparring_slot = {SlotMode::kPlaylist, ""};
  cfg.versus_mode = VersusMode::kPlaylist;
  cfg.preset = Preset::kAllGames;
  ApplyPreset(cfg, Preset::kRetailDefault);
  CHECK(cfg.preset == Preset::kRetailDefault);
  CHECK(cfg.versus_mode == VersusMode::kRetail);
  CHECK(!cfg.keep_crash_club);
  CHECK(!cfg.keep_halo_stage);
  CHECK(cfg.story_time_attack_mode == StoryMode::kPlaylist);
  CHECK(cfg.menu_slot.mode == SlotMode::kPinned);
  CHECK(cfg.menu_slot.track_id == "doa4:bgm_kas");
  CHECK(cfg.sparring_slot.mode == SlotMode::kPlaylist);

  // Game presets switch to playlist, enable only that game, and clear overrides.
  cfg.disabled_tracks = {"doa4:bgm_kas"};
  cfg.enabled_tracks_override = {"doa4:bgm_select"};
  ApplyPreset(cfg, Preset::kDoa2u);
  CHECK(cfg.preset == Preset::kDoa2u);
  CHECK(cfg.versus_mode == VersusMode::kPlaylist);
  CHECK(!cfg.enabled_games[0]);
  CHECK(cfg.enabled_games[1]);
  CHECK(!cfg.enabled_games[2]);
  CHECK(!cfg.enabled_games[3]);
  CHECK(cfg.disabled_tracks.empty());
  CHECK(cfg.enabled_tracks_override.empty());

  ApplyPreset(cfg, Preset::kDoa3);
  CHECK(cfg.preset == Preset::kDoa3);
  CHECK(!cfg.enabled_games[0] && !cfg.enabled_games[1] && cfg.enabled_games[2] && !cfg.enabled_games[3]);

  ApplyPreset(cfg, Preset::kDoaX2);
  CHECK(cfg.preset == Preset::kDoaX2);
  CHECK(!cfg.enabled_games[0] && !cfg.enabled_games[1] && !cfg.enabled_games[2] && cfg.enabled_games[3]);

  ApplyPreset(cfg, Preset::kDoa4);
  CHECK(cfg.preset == Preset::kDoa4);
  CHECK(cfg.enabled_games[0] && !cfg.enabled_games[1] && !cfg.enabled_games[2] && !cfg.enabled_games[3]);

  // All Games enables all 4 games and clears overrides.
  cfg.disabled_tracks = {"doa4:bgm_kas"};
  ApplyPreset(cfg, Preset::kAllGames);
  CHECK(cfg.preset == Preset::kAllGames);
  CHECK(cfg.versus_mode == VersusMode::kPlaylist);
  CHECK(cfg.enabled_games[0] && cfg.enabled_games[1] && cfg.enabled_games[2] && cfg.enabled_games[3]);
  CHECK(cfg.disabled_tracks.empty());
  CHECK(cfg.enabled_tracks_override.empty());

  // default_in_pool + disabled_tracks + enabled_tracks_override.
  ApplyPreset(cfg, Preset::kDoa4);
  const TrackInfo* kas = catalog.FindById("doa4:bgm_kas");
  const TrackInfo* sel = catalog.FindById("doa4:bgm_select");
  const TrackInfo* d2_ks = catalog.FindById("doa2u:bgm_doa2_ks");
  CHECK(kas && sel && d2_ks);
  if (kas && sel && d2_ks) {
    CHECK(IsTrackEnabled(cfg, *kas));
    CHECK(!IsTrackEnabled(cfg, *sel));
    CHECK(!IsTrackEnabled(cfg, *d2_ks));

    // Idempotent no-op leaves preset untouched.
    SetTrackEnabled(cfg, *kas, true);
    CHECK(cfg.preset == Preset::kDoa4);

    SetTrackEnabled(cfg, *kas, false);
    CHECK(cfg.preset == Preset::kCustom);
    CHECK(!IsTrackEnabled(cfg, *kas));
    CHECK(cfg.disabled_tracks.size() == 1u);

    SetTrackEnabled(cfg, *sel, true);
    CHECK(IsTrackEnabled(cfg, *sel));
    CHECK(cfg.enabled_tracks_override.size() == 1u);

    SetTrackEnabled(cfg, *kas, true);
    CHECK(IsTrackEnabled(cfg, *kas));
    CHECK(cfg.disabled_tracks.empty());

    SetTrackEnabled(cfg, *sel, false);
    CHECK(!IsTrackEnabled(cfg, *sel));
    CHECK(cfg.enabled_tracks_override.empty());

    ApplyPreset(cfg, Preset::kDoa4);
    SetGameEnabled(cfg, Game::kDoa2u, true);
    CHECK(cfg.preset == Preset::kCustom);
    CHECK(IsTrackEnabled(cfg, *d2_ks));

    // Batch operations on DOA4 leave DOA2U untouched.
    SetTrackEnabled(cfg, *d2_ks, false);
    SetGameBatch(cfg, catalog, Game::kDoa4, Batch::kAll);
    for (const auto& t : catalog.TracksFor(Game::kDoa4)) {
      CHECK(IsTrackEnabled(cfg, t));
    }
    CHECK(!IsTrackEnabled(cfg, *d2_ks));

    SetGameBatch(cfg, catalog, Game::kDoa4, Batch::kNone);
    for (const auto& t : catalog.TracksFor(Game::kDoa4)) {
      CHECK(!IsTrackEnabled(cfg, t));
    }
    CHECK(!IsTrackEnabled(cfg, *d2_ks));

    SetGameBatch(cfg, catalog, Game::kDoa4, Batch::kBattleDefaults);
    for (const auto& t : catalog.TracksFor(Game::kDoa4)) {
      CHECK(IsTrackEnabled(cfg, t) == t.default_in_pool);
    }
    CHECK(!IsTrackEnabled(cfg, *d2_ks));

    // Custom playlists (My Playlist 1..3): start empty, explicit track membership, keep preset.
    ApplyPreset(cfg, Preset::kPlaylist1);
    CHECK(cfg.preset == Preset::kPlaylist1);
    CHECK(cfg.versus_mode == VersusMode::kPlaylist);
    CHECK(!IsTrackEnabled(cfg, *kas));
    CHECK(!IsTrackEnabled(cfg, *d2_ks));
    SetTrackEnabled(cfg, *kas, true);
    SetTrackEnabled(cfg, *d2_ks, true);
    CHECK(cfg.preset == Preset::kPlaylist1);
    CHECK(IsTrackEnabled(cfg, *kas));
    CHECK(IsTrackEnabled(cfg, *d2_ks));
    CHECK(!IsTrackEnabled(cfg, *sel));
    SetGameBatch(cfg, catalog, Game::kDoa4, Batch::kAll);
    CHECK(cfg.preset == Preset::kPlaylist1);
    CHECK(IsTrackEnabled(cfg, *sel));
    CHECK(IsTrackEnabled(cfg, *d2_ks));
    SetGameBatch(cfg, catalog, Game::kDoa4, Batch::kNone);
    CHECK(!IsTrackEnabled(cfg, *kas));
    CHECK(IsTrackEnabled(cfg, *d2_ks));
  }
}

}  // namespace

int main() {
  TestCatalogCountsAndAliases();
  TestManifestAndCatalogLoad();
  TestDefaultAndJsonRoundTrip();
  TestPresetsAndTrackInclusion();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
