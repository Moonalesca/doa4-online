#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "../../src/doa4_jukebox_catalog.h"
#include "../../src/doa4_jukebox_config.h"
#include "../../src/doa4_jukebox_rules.h"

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
  std::vector<uint8_t> buf(data_off + 256u, 0u);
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
  PutBe32(buf, 44, 256u);
  PutBe32(buf, kBankDataOff, 1u);
  PutBe32(buf, kBankDataOff + 4, entry_count);
  PutBe32(buf, kBankDataOff + 72, kEntrySize);
  for (uint32_t i = 0; i < entry_count; ++i) {
    const size_t eo = entry_meta_off + size_t(i) * kEntrySize;
    PutBe32(buf, eo + 0, 1000u << 4);
    PutBe32(buf, eo + 4, 1u | (2u << 1) | (48000u << 4));
    PutBe32(buf, eo + 12, 16u);
  }
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write(reinterpret_cast<const char*>(buf.data()), std::streamsize(buf.size()));
  return bool(out);
}

bool TouchFile(const fs::path& path) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write("x", 1);
  return bool(out);
}

struct TestEnv {
  fs::path root;
  fs::path game_root;
  fs::path user_data;
  Catalog catalog;

  TestEnv() {
    root = fs::temp_directory_path() / "doa4_jukebox_rules_test";
    std::error_code ec;
    fs::remove_all(root, ec);
    game_root = root / "game";
    user_data = root / "user";
    CHECK(WriteMinimalXwbV23(game_root / "SOUND" / "bgm_stream.xwb", 86u));

    const fs::path d2 = user_data / "jukebox" / "doa2u";
    std::vector<TrackInfo> d2_tracks;
    const char* d2_ids[] = {"doa2u:bgm_doa2_ks", "doa2u:bgm_doa2_ln", "doa2u:bgm_doa2_gn",
                            "doa2u:bgm_doa2_zk", "doa2u:bgm_doa2_tg"};
    for (const char* id : d2_ids) {
      std::string fn = std::string(id + 6) + ".adx";
      CHECK(TouchFile(d2 / fn));
      TrackInfo t;
      t.id = id;
      t.game = Game::kDoa2u;
      t.format = AudioFormat::kAdx;
      t.default_in_pool = true;
      t.file_path = d2 / fn;
      d2_tracks.push_back(t);
    }
    CHECK(WriteGameManifest(d2 / "manifest.json", Game::kDoa2u, d2_tracks));
    catalog.Load(game_root, user_data);
  }

  ~TestEnv() {
    std::error_code ec;
    fs::remove_all(root, ec);
  }
};

void TestPreviewCutsceneShop() {
  TestEnv env;
  Config cfg = DefaultConfig();
  ApplyPreset(cfg, Preset::kDoa2u);
  cfg.story_time_attack_mode = StoryMode::kPlaylist;
  cfg.menu_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_ks"};
  cfg.sparring_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_ks"};
  cfg.keep_crash_club = false;
  cfg.keep_halo_stage = false;

  PlaylistEngine engine;

  // Preview always wins over everything else.
  {
    PlayContext ctx{0x80000015u, 0, 1, false, true};
    CHECK(engine.Resolve(ctx, cfg, env.catalog, 1).action == Resolution::Action::kIgnorePreview);
    ctx.rtm_active = true;
    CHECK(engine.Resolve(ctx, cfg, env.catalog, 2).action == Resolution::Action::kIgnorePreview);
  }

  // Cutscene (rtm_active=true) always keeps retail regardless of mode or slots.
  {
    const PlayContext cases[] = {
        {0x80000015u, 0, 1, true, false},
        {0x80000015u, 3, 1, true, false},
        {0x8000001fu, 0, 0, true, false},
        {0x80000022u, 9, 1, true, false},
    };
    for (const auto& ctx : cases) {
      CHECK(engine.Resolve(ctx, cfg, env.catalog, 3).action == Resolution::Action::kKeepRetail);
    }
  }

  // Zack's Shop (0x80000020) always keeps retail, even with stale sparring game_mode.
  {
    for (uint8_t mode : {uint8_t(0), uint8_t(9), uint8_t(10), uint8_t(0x1B)}) {
      const PlayContext ctx{kCueShop, mode, 0, false, false};
      cfg.sparring_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_ks"};
      CHECK(engine.Resolve(ctx, cfg, env.catalog, 4).action == Resolution::Action::kKeepRetail);
      cfg.sparring_slot = {SlotMode::kPlaylist, ""};
      CHECK(engine.Resolve(ctx, cfg, env.catalog, 5).action == Resolution::Action::kKeepRetail);
    }
  }
}

void TestMenuAndSparringSlots() {
  TestEnv env;
  Config cfg = DefaultConfig();
  ApplyPreset(cfg, Preset::kDoa2u);
  PlaylistEngine engine;

  // Main Menu: kDefault, kPlaylist, kPinned, missing pinned, and same DOA4 cue.
  {
    const PlayContext menu{0x8000001fu, 9, 0x13, false, false};  // menu cue overrides stale mode 9
    cfg.menu_slot = {SlotMode::kDefault, ""};
    CHECK(engine.Resolve(menu, cfg, env.catalog, 1).action == Resolution::Action::kKeepRetail);

    cfg.menu_slot = {SlotMode::kPlaylist, ""};
    auto r = engine.Resolve(menu, cfg, env.catalog, 2);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_ks");

    cfg.menu_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_tg"};
    r = engine.Resolve(menu, cfg, env.catalog, 3);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");

    // Missing/unimported track pinned to Main Menu -> kKeepRetail (Review Focus #2).
    cfg.menu_slot = {SlotMode::kPinned, "doa3:ks_sng"};
    CHECK(engine.Resolve(menu, cfg, env.catalog, 4).action == Resolution::Action::kKeepRetail);

    cfg.menu_slot = {SlotMode::kPinned, "doa2u:does_not_exist"};
    CHECK(engine.Resolve(menu, cfg, env.catalog, 5).action == Resolution::Action::kKeepRetail);

    cfg.menu_slot = {SlotMode::kPinned, ""};
    CHECK(engine.Resolve(menu, cfg, env.catalog, 6).action == Resolution::Action::kKeepRetail);

    // Pinned DOA4 menu cue (or alias bgm_ups) playing on menu -> kKeepRetail.
    cfg.menu_slot = {SlotMode::kPinned, "doa4:bgm_select"};
    CHECK(engine.Resolve(menu, cfg, env.catalog, 7).action == Resolution::Action::kKeepRetail);

    // Character Select slot (MenuZone::kCharSelect):
    // kDefault falls back to menu_slot; kPinned / kPlaylist override Character Select independently.
    const PlayContext char_sel{0x8000001fu, 0, 0, false, false, MenuZone::kCharSelect};
    cfg.menu_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_tg"};
    cfg.char_select_slot = {SlotMode::kDefault, ""};
    r = engine.Resolve(char_sel, cfg, env.catalog, 8);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");

    cfg.char_select_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_ln"};
    r = engine.Resolve(char_sel, cfg, env.catalog, 9);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_ln");
    // Offline Main Menu still uses menu_slot.
    r = engine.Resolve(menu, cfg, env.catalog, 10);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");

    cfg.char_select_slot = {SlotMode::kPlaylist, ""};
    r = engine.Resolve(char_sel, cfg, env.catalog, 11);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);

    // DOA Online menu slot (MenuZone::kOnlineMenu): menus only, never online lobbies.
    // kDefault falls back to menu_slot; kPinned / kPlaylist override DOA Online menus independently.
    const PlayContext online_menu{0x8000001fu, 0, 0, false, false, MenuZone::kOnlineMenu};
    cfg.menu_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_tg"};
    cfg.online_slot = {SlotMode::kDefault, ""};
    r = engine.Resolve(online_menu, cfg, env.catalog, 12);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");

    cfg.online_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_ks"};
    r = engine.Resolve(online_menu, cfg, env.catalog, 13);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_ks");
    // Offline Main Menu still uses menu_slot.
    r = engine.Resolve(menu, cfg, env.catalog, 14);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");

    // Online Lobby (MenuZone::kOnlineLobby) ALWAYS keeps retail audio (neither online_slot nor menu_slot).
    const PlayContext online_lobby{0x8000001fu, 0, 0, false, false, MenuZone::kOnlineLobby};
    CHECK(engine.Resolve(online_lobby, cfg, env.catalog, 145).action ==
          Resolution::Action::kKeepRetail);

    cfg.online_slot = {SlotMode::kPlaylist, ""};
    r = engine.Resolve(online_menu, cfg, env.catalog, 15);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(engine.Resolve(online_lobby, cfg, env.catalog, 155).action ==
          Resolution::Action::kKeepRetail);
    // Zack's Shop inside DOA Online still keeps retail.
    const PlayContext online_shop{kCueShop, 0, 0, false, false, MenuZone::kOnlineMenu};
    CHECK(engine.Resolve(online_shop, cfg, env.catalog, 16).action ==
          Resolution::Action::kKeepRetail);
  }

  // Sparring: game_mode in {9, 10, 0x1B} or cue 0x80000022.
  {
    const PlayContext spar_modes[] = {
        {0x80000015u, 9, 1, false, false},
        {0x80000015u, 10, 1, false, false},
        {0x80000015u, 0x1B, 1, false, false},
        {0x80000022u, 0, 1, false, false},
    };
    cfg.sparring_slot = {SlotMode::kDefault, ""};
    for (const auto& ctx : spar_modes) {
      CHECK(engine.Resolve(ctx, cfg, env.catalog, 1).action == Resolution::Action::kKeepRetail);
    }

    cfg.sparring_slot = {SlotMode::kPlaylist, ""};
    for (const auto& ctx : spar_modes) {
      CHECK(engine.Resolve(ctx, cfg, env.catalog, 2).action == Resolution::Action::kPlayHostTrack);
    }

    cfg.sparring_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_gn"};
    auto r = engine.Resolve(spar_modes[0], cfg, env.catalog, 3);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_gn");

    // Missing pinned track on sparring -> kKeepRetail.
    cfg.sparring_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_by"};
    CHECK(engine.Resolve(spar_modes[0], cfg, env.catalog, 4).action == Resolution::Action::kKeepRetail);

    // Stage 0x13 (Nassau Station / Halo) && game_mode == 0x0A && keep_halo_stage -> kKeepRetail.
    cfg.sparring_slot = {SlotMode::kPinned, "doa2u:bgm_doa2_gn"};
    cfg.keep_halo_stage = true;
    cfg.keep_crash_club = false;
    const PlayContext spar_halo_10{0x80000021u, 0x0A, 0x13, false, false};
    CHECK(engine.Resolve(spar_halo_10, cfg, env.catalog, 5).action == Resolution::Action::kKeepRetail);

    cfg.keep_halo_stage = false;
    r = engine.Resolve(spar_halo_10, cfg, env.catalog, 6);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_gn");

    // Stage 0x13 && game_mode == 9 (not 0x0A) still uses sparring_slot.
    cfg.keep_halo_stage = true;
    const PlayContext spar_halo_9{0x80000022u, 9, 0x13, false, false};
    r = engine.Resolve(spar_halo_9, cfg, env.catalog, 7);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_gn");
  }
}

void TestStoryTimeAttackAndVersusStageExceptions() {
  TestEnv env;
  Config cfg = DefaultConfig();
  ApplyPreset(cfg, Preset::kDoa2u);
  PlaylistEngine engine;

  // Story (3) & Time Attack (4).
  for (uint8_t mode : {uint8_t(3), uint8_t(4)}) {
    cfg.story_time_attack_mode = StoryMode::kRetail;
    CHECK(engine.Resolve({0x80000015u, mode, 1, false, false}, cfg, env.catalog, 1).action ==
          Resolution::Action::kKeepRetail);

    cfg.story_time_attack_mode = StoryMode::kPlaylist;
    CHECK(engine.Resolve({0x80000015u, mode, 1, false, false}, cfg, env.catalog, 2).action ==
          Resolution::Action::kPlayHostTrack);

    // Stage 0x13 = Nassau Station (Halo, bgm_spa); stage 0x24 = Crash Club (rmx_*).
    cfg.keep_halo_stage = true;
    cfg.keep_crash_club = false;
    CHECK(engine.Resolve({0x80000021u, mode, 0x13, false, false}, cfg, env.catalog, 3).action ==
          Resolution::Action::kKeepRetail);
    cfg.keep_halo_stage = false;
    CHECK(engine.Resolve({0x80000021u, mode, 0x13, false, false}, cfg, env.catalog, 4).action ==
          Resolution::Action::kPlayHostTrack);

    cfg.keep_crash_club = true;
    cfg.keep_halo_stage = false;
    CHECK(engine.Resolve({0x80000034u, mode, 0x24, false, false}, cfg, env.catalog, 5).action ==
          Resolution::Action::kKeepRetail);
    cfg.keep_crash_club = false;
    CHECK(engine.Resolve({0x80000034u, mode, 0x24, false, false}, cfg, env.catalog, 6).action ==
          Resolution::Action::kPlayHostTrack);
  }

  // Versus / Online / Survival / Team / Watch / Replays.
  for (uint8_t mode : {uint8_t(0), uint8_t(1), uint8_t(2), uint8_t(5), uint8_t(6), uint8_t(7),
                       uint8_t(8), uint8_t(11), uint8_t(12), uint8_t(13)}) {
    cfg.versus_mode = VersusMode::kRetail;
    CHECK(engine.Resolve({0x80000015u, mode, 1, false, false}, cfg, env.catalog, 1).action ==
          Resolution::Action::kKeepRetail);

    cfg.versus_mode = VersusMode::kPlaylist;
    cfg.keep_crash_club = true;
    cfg.keep_halo_stage = false;
    CHECK(engine.Resolve({0x80000015u, mode, 1, false, false}, cfg, env.catalog, 2).action ==
          Resolution::Action::kPlayHostTrack);
    CHECK(engine.Resolve({0x80000021u, mode, 0x13, false, false}, cfg, env.catalog, 3).action ==
          Resolution::Action::kPlayHostTrack);
    CHECK(engine.Resolve({0x80000034u, mode, 0x24, false, false}, cfg, env.catalog, 4).action ==
          Resolution::Action::kKeepRetail);

    cfg.keep_crash_club = false;
    cfg.keep_halo_stage = true;
    CHECK(engine.Resolve({0x80000021u, mode, 0x13, false, false}, cfg, env.catalog, 5).action ==
          Resolution::Action::kKeepRetail);
    CHECK(engine.Resolve({0x80000034u, mode, 0x24, false, false}, cfg, env.catalog, 6).action ==
          Resolution::Action::kPlayHostTrack);

    cfg.keep_crash_club = false;
    cfg.keep_halo_stage = false;
    CHECK(engine.Resolve({0x80000021u, mode, 0x13, false, false}, cfg, env.catalog, 7).action ==
          Resolution::Action::kPlayHostTrack);
    CHECK(engine.Resolve({0x80000034u, mode, 0x24, false, false}, cfg, env.catalog, 8).action ==
          Resolution::Action::kPlayHostTrack);
  }

  // Custom playlists: empty custom playlist falls back cleanly to retail; populated plays only its tracks.
  {
    Config pl_cfg = DefaultConfig();
    ApplyPreset(pl_cfg, Preset::kPlaylist1);
    CHECK(engine.Resolve({0x80000015u, 0, 1, false, false}, pl_cfg, env.catalog, 1).action ==
          Resolution::Action::kKeepRetail);
    pl_cfg.custom_playlists[0].tracks = {"doa2u:bgm_doa2_tg"};
    auto r = engine.Resolve({0x80000015u, 0, 1, false, false}, pl_cfg, env.catalog, 2);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_tg");
  }
}

void TestInOrderShuffleAndSameCue() {
  TestEnv env;
  Config cfg = DefaultConfig();
  ApplyPreset(cfg, Preset::kDoa2u);
  cfg.play_order = PlayOrder::kInOrder;

  PlaylistEngine engine;
  const PlayContext fight{0x80000015u, 0, 1, false, false};

  // In-order wraps cleanly across all 5 available DOA2U tracks.
  std::vector<std::string> expected = {
      "doa2u:bgm_doa2_ks", "doa2u:bgm_doa2_ln", "doa2u:bgm_doa2_gn",
      "doa2u:bgm_doa2_zk", "doa2u:bgm_doa2_tg",
  };
  for (size_t i = 0; i < 12u; ++i) {
    auto r = engine.Resolve(fight, cfg, env.catalog, i);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == expected[i % expected.size()]);
  }

  // Shuffle visits every active track once per cycle and never repeats across refill.
  cfg.play_order = PlayOrder::kShuffle;
  engine.ResetShuffle();
  std::string prev;
  for (int cycle = 0; cycle < 10; ++cycle) {
    std::set<std::string> seen;
    for (size_t i = 0; i < expected.size(); ++i) {
      // Deliberately reuse a constant seed step to confirm refills stay varied/safe.
      auto r = engine.Resolve(fight, cfg, env.catalog, 42u);
      CHECK(r.action == Resolution::Action::kPlayHostTrack);
      CHECK(r.track_id != prev);
      CHECK(seen.insert(r.track_id).second);
      prev = r.track_id;
    }
    CHECK(seen.size() == expected.size());
  }

  // 2-track pool strictly alternates with no consecutive repeat.
  SetGameBatch(cfg, env.catalog, Game::kDoa2u, Batch::kNone);
  SetTrackEnabled(cfg, *env.catalog.FindById("doa2u:bgm_doa2_ks"), true);
  SetTrackEnabled(cfg, *env.catalog.FindById("doa2u:bgm_doa2_ln"), true);
  engine.ResetShuffle();
  prev.clear();
  for (int i = 0; i < 12; ++i) {
    auto r = engine.Resolve(fight, cfg, env.catalog, uint64_t(i) + 100u);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id != prev);
    prev = r.track_id;
  }

  // 1-track pool works without hanging or crashing.
  SetTrackEnabled(cfg, *env.catalog.FindById("doa2u:bgm_doa2_ln"), false);
  for (int i = 0; i < 4; ++i) {
    auto r = engine.Resolve(fight, cfg, env.catalog, uint64_t(i) + 200u);
    CHECK(r.action == Resolution::Action::kPlayHostTrack);
    CHECK(r.track_id == "doa2u:bgm_doa2_ks");
  }

  // Pool shrink mid-session under InOrder wraps safely.
  PlaylistEngine shrink_engine;
  cfg.play_order = PlayOrder::kInOrder;
  SetGameBatch(cfg, env.catalog, Game::kDoa2u, Batch::kBattleDefaults);
  CHECK(shrink_engine.Resolve(fight, cfg, env.catalog, 1).track_id == "doa2u:bgm_doa2_ks");
  CHECK(shrink_engine.Resolve(fight, cfg, env.catalog, 2).track_id == "doa2u:bgm_doa2_ln");
  CHECK(shrink_engine.Resolve(fight, cfg, env.catalog, 3).track_id == "doa2u:bgm_doa2_gn");
  SetGameBatch(cfg, env.catalog, Game::kDoa2u, Batch::kNone);
  SetTrackEnabled(cfg, *env.catalog.FindById("doa2u:bgm_doa2_ks"), true);
  CHECK(shrink_engine.Resolve(fight, cfg, env.catalog, 4).track_id == "doa2u:bgm_doa2_ks");

  // Same DOA4 cue (both primary and alias) -> kKeepRetail, and advances cursor.
  ApplyPreset(cfg, Preset::kDoa4);
  SetGameBatch(cfg, env.catalog, Game::kDoa4, Batch::kNone);
  SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_bas"), true);
  SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_kas"), true);
  cfg.play_order = PlayOrder::kInOrder;
  PlaylistEngine doa4_engine;
  CHECK(doa4_engine.Resolve({0x80000003u, 0, 1, false, false}, cfg, env.catalog, 1).action ==
        Resolution::Action::kKeepRetail);  // bgm_bas primary
  CHECK(doa4_engine.Resolve({0x80000003u, 0, 1, false, false}, cfg, env.catalog, 2).track_id ==
        "doa4:bgm_kas");
  CHECK(doa4_engine.Resolve({0x80000004u, 0, 1, false, false}, cfg, env.catalog, 3).action ==
        Resolution::Action::kKeepRetail);  // bgm_bas_doa2 alias
}

void TestEmptyPoolFallbacks() {
  TestEnv env;
  PlaylistEngine engine;
  const PlayContext fight{0x80000015u, 0, 1, false, false};

  // All games unchecked.
  Config cfg = DefaultConfig();
  cfg.versus_mode = VersusMode::kPlaylist;
  cfg.enabled_games = {false, false, false, false};
  CHECK(engine.Resolve(fight, cfg, env.catalog, 1).action == Resolution::Action::kKeepRetail);
  cfg.play_order = PlayOrder::kShuffle;
  CHECK(engine.Resolve(fight, cfg, env.catalog, 2).action == Resolution::Action::kKeepRetail);

  // Game enabled, all tracks unchecked.
  ApplyPreset(cfg, Preset::kDoa2u);
  SetGameBatch(cfg, env.catalog, Game::kDoa2u, Batch::kNone);
  CHECK(engine.Resolve(fight, cfg, env.catalog, 3).action == Resolution::Action::kKeepRetail);

  // Game enabled, tracks checked, but files deleted on disk and catalog reloaded.
  ApplyPreset(cfg, Preset::kDoa2u);
  std::error_code ec;
  fs::remove_all(env.user_data / "jukebox" / "doa2u", ec);
  env.catalog.Load(env.game_root, env.user_data);
  CHECK(env.catalog.ImportedCount(Game::kDoa2u) == 0u);
  CHECK(engine.Resolve(fight, cfg, env.catalog, 4).action == Resolution::Action::kKeepRetail);
  cfg.play_order = PlayOrder::kShuffle;
  CHECK(engine.Resolve(fight, cfg, env.catalog, 5).action == Resolution::Action::kKeepRetail);
}

void TestStreamerModeFiltersOnlyDoa4Aerosmith() {
  TestEnv env;
  // Also add DOA2U Dream On, DOA3 Amazing, and DOAX2 Bob Marley to prove non-DOA4 tracks stay untouched.
  const fs::path d2 = env.user_data / "jukebox" / "doa2u";
  const fs::path d3 = env.user_data / "jukebox" / "doa3";
  const fs::path dx = env.user_data / "jukebox" / "doax2";
  {
    std::vector<TrackInfo> d2_tracks;
    for (const char* id : {"doa2u:bgm_doa2_ks", "doa2u:dreamon"}) {
      std::string fn = std::string(id + 6) + ".adx";
      CHECK(TouchFile(d2 / fn));
      TrackInfo t;
      t.id = id;
      t.game = Game::kDoa2u;
      t.format = AudioFormat::kAdx;
      t.default_in_pool = true;
      t.file_path = d2 / fn;
      d2_tracks.push_back(t);
    }
    CHECK(WriteGameManifest(d2 / "manifest.json", Game::kDoa2u, d2_tracks));

    TrackInfo d3_amz;
    d3_amz.id = "doa3:amazing";
    d3_amz.game = Game::kDoa3;
    d3_amz.format = AudioFormat::kAdx;
    d3_amz.default_in_pool = true;
    CHECK(TouchFile(d3 / "amazing.adx"));
    d3_amz.file_path = d3 / "amazing.adx";
    CHECK(WriteGameManifest(d3 / "manifest.json", Game::kDoa3, {d3_amz}));

    TrackInfo dx_bob;
    dx_bob.id = "doax2:BobMarley";
    dx_bob.game = Game::kDoaX2;
    dx_bob.format = AudioFormat::kMp3;
    dx_bob.default_in_pool = true;
    CHECK(TouchFile(dx / "BobMarley.mp3"));
    dx_bob.file_path = dx / "BobMarley.mp3";
    CHECK(WriteGameManifest(dx / "manifest.json", Game::kDoaX2, {dx_bob}));
    env.catalog.Load(env.game_root, env.user_data);
  }

  // 1. Playlist containing ONLY DOA4 Aerosmith tracks falls back to kKeepRetail when streamer_mode is ON.
  {
    Config cfg = DefaultConfig();
    ApplyPreset(cfg, Preset::kDoa4);
    SetGameBatch(cfg, env.catalog, Game::kDoa4, Batch::kNone);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_eat"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_amazing"), true);

    PlayContext fight{0x80000015u, 0, 1, false, false, MenuZone::kMainMenu, true};
    PlaylistEngine engine;
    cfg.play_order = PlayOrder::kInOrder;
    CHECK(engine.Resolve(fight, cfg, env.catalog, 1).action == Resolution::Action::kKeepRetail);
    cfg.play_order = PlayOrder::kShuffle;
    CHECK(engine.Resolve(fight, cfg, env.catalog, 2).action == Resolution::Action::kKeepRetail);

    // Same config with streamer_mode OFF still plays DOA4 Aerosmith tracks normally.
    fight.streamer_mode = false;
    cfg.play_order = PlayOrder::kInOrder;
    const Resolution off_res = engine.Resolve(fight, cfg, env.catalog, 3);
    CHECK(off_res.action == Resolution::Action::kPlayHostTrack);
    CHECK(off_res.track_id == "doa4:bgm_amazing" || off_res.track_id == "doa4:bgm_eat");
  }

  // 2. Mixed pool: DOA4 Aerosmith excluded; DOA4 Kasumi, Halo (bgm_spa), DOA2U Dream On, DOA3 Amazing,
  //    and DOAX2 Bob Marley all remain playable in both In-Order and Shuffle.
  {
    Config cfg = DefaultConfig();
    ApplyPreset(cfg, Preset::kAllGames);
    SetGameBatch(cfg, env.catalog, Game::kDoa4, Batch::kNone);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_eat"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_amazing"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_kas"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa4:bgm_spa"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa2u:dreamon"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doa3:amazing"), true);
    SetTrackEnabled(cfg, *env.catalog.FindById("doax2:BobMarley"), true);

    const PlayContext fight{0x80000002u, 0, 1, false, false, MenuZone::kMainMenu, true};
    for (PlayOrder order : {PlayOrder::kInOrder, PlayOrder::kShuffle}) {
      cfg.play_order = order;
      PlaylistEngine engine;
      std::set<std::string> seen;
      for (uint64_t step = 1; step <= 24; ++step) {
        const Resolution r = engine.Resolve(fight, cfg, env.catalog, step);
        CHECK(r.action == Resolution::Action::kPlayHostTrack);
        CHECK(r.track_id != "doa4:bgm_eat");
        CHECK(r.track_id != "doa4:bgm_amazing");
        seen.insert(r.track_id);
      }
      CHECK(seen.contains("doa4:bgm_kas"));
      CHECK(seen.contains("doa4:bgm_spa"));
      CHECK(seen.contains("doa2u:dreamon"));
      CHECK(seen.contains("doa3:amazing"));
      CHECK(seen.contains("doax2:BobMarley"));
    }
  }

  // 3. Pinned Menu & Sparring slots: DOA4 Aerosmith blocked when streamer_mode is ON, allowed when OFF.
  {
    Config cfg = DefaultConfig();
    cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa4:bgm_eat"};
    cfg.sparring_slot = SlotConfig{SlotMode::kPinned, "doa4:bgm_amazing"};

    PlaylistEngine engine;
    const PlayContext menu_on{kCueMainMenu, 0, 0, false, false, MenuZone::kMainMenu, true};
    const PlayContext menu_off{kCueMainMenu, 0, 0, false, false, MenuZone::kMainMenu, false};
    const PlayContext spar_on{kCueSparring, 9, 1, false, false, MenuZone::kMainMenu, true};
    const PlayContext spar_off{kCueSparring, 9, 1, false, false, MenuZone::kMainMenu, false};
    CHECK(engine.Resolve(menu_on, cfg, env.catalog, 1).action == Resolution::Action::kKeepRetail);
    CHECK(engine.Resolve(spar_on, cfg, env.catalog, 2).action == Resolution::Action::kKeepRetail);
    CHECK(engine.Resolve(menu_off, cfg, env.catalog, 3).track_id == "doa4:bgm_eat");
    CHECK(engine.Resolve(spar_off, cfg, env.catalog, 4).track_id == "doa4:bgm_amazing");

    // Pinned Halo and DOA2U Dream On still play with streamer_mode ON.
    cfg.menu_slot = SlotConfig{SlotMode::kPinned, "doa4:bgm_spa"};
    cfg.sparring_slot = SlotConfig{SlotMode::kPinned, "doa2u:dreamon"};
    CHECK(engine.Resolve(menu_on, cfg, env.catalog, 5).track_id == "doa4:bgm_spa");
    CHECK(engine.Resolve(spar_on, cfg, env.catalog, 6).track_id == "doa2u:dreamon");
  }
}

}  // namespace

int main() {
  TestPreviewCutsceneShop();
  TestMenuAndSparringSlots();
  TestStoryTimeAttackAndVersusStageExceptions();
  TestInOrderShuffleAndSameCue();
  TestEmptyPoolFallbacks();
  TestStreamerModeFiltersOnlyDoa4Aerosmith();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
