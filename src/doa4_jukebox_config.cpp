#include "doa4_jukebox_config.h"

#include <algorithm>
#include <fstream>
#include <optional>
#include <unordered_set>

#include "doa4_durable.h"
#include "doa4_jukebox_json.h"

namespace doa4::jukebox {

namespace fs = std::filesystem;

namespace {

constexpr uint32_t kConfigVersion = 1;
constexpr size_t kMaxConfigBytes = 4u * 1024u * 1024u;

const char* PresetToString(Preset p) {
  switch (p) {
    case Preset::kRetailDefault: return "retail_default";
    case Preset::kDoa4: return "doa4";
    case Preset::kDoa2u: return "doa2u";
    case Preset::kDoa3: return "doa3";
    case Preset::kDoaX2: return "doax2";
    case Preset::kAllGames: return "all_games";
    case Preset::kPlaylist1: return "playlist_1";
    case Preset::kPlaylist2: return "playlist_2";
    case Preset::kPlaylist3: return "playlist_3";
    case Preset::kCustom: return "custom";
  }
  return "retail_default";
}

std::optional<Preset> ParsePreset(std::string_view s) {
  if (s == "retail_default") return Preset::kRetailDefault;
  if (s == "doa4") return Preset::kDoa4;
  if (s == "doa2u") return Preset::kDoa2u;
  if (s == "doa3") return Preset::kDoa3;
  if (s == "doax2") return Preset::kDoaX2;
  if (s == "all_games") return Preset::kAllGames;
  if (s == "playlist_1") return Preset::kPlaylist1;
  if (s == "playlist_2") return Preset::kPlaylist2;
  if (s == "playlist_3") return Preset::kPlaylist3;
  if (s == "custom") return Preset::kCustom;
  return std::nullopt;
}

const char* PlayOrderToString(PlayOrder o) {
  return (o == PlayOrder::kShuffle) ? "shuffle" : "in_order";
}

std::optional<PlayOrder> ParsePlayOrder(std::string_view s) {
  if (s == "in_order") return PlayOrder::kInOrder;
  if (s == "shuffle") return PlayOrder::kShuffle;
  return std::nullopt;
}

const char* VersusModeToString(VersusMode m) {
  return (m == VersusMode::kPlaylist) ? "playlist" : "retail";
}

std::optional<VersusMode> ParseVersusMode(std::string_view s) {
  if (s == "retail") return VersusMode::kRetail;
  if (s == "playlist") return VersusMode::kPlaylist;
  return std::nullopt;
}

const char* StoryModeToString(StoryMode m) {
  return (m == StoryMode::kPlaylist) ? "playlist" : "retail";
}

std::optional<StoryMode> ParseStoryMode(std::string_view s) {
  if (s == "retail") return StoryMode::kRetail;
  if (s == "playlist") return StoryMode::kPlaylist;
  return std::nullopt;
}

const char* SlotModeToString(SlotMode m) {
  switch (m) {
    case SlotMode::kDefault: return "default";
    case SlotMode::kPlaylist: return "playlist";
    case SlotMode::kPinned: return "pinned";
  }
  return "default";
}

std::optional<SlotMode> ParseSlotMode(std::string_view s) {
  if (s == "default") return SlotMode::kDefault;
  if (s == "playlist") return SlotMode::kPlaylist;
  if (s == "pinned") return SlotMode::kPinned;
  return std::nullopt;
}

bool ContainsId(const std::vector<std::string>& ids, std::string_view id) {
  return std::find(ids.begin(), ids.end(), id) != ids.end();
}

bool AddUniqueSorted(std::vector<std::string>& ids, const std::string& id) {
  if (id.empty()) return false;
  auto it = std::lower_bound(ids.begin(), ids.end(), id);
  if (it != ids.end() && *it == id) return false;
  ids.insert(it, id);
  return true;
}

bool EraseId(std::vector<std::string>& ids, std::string_view id) {
  const auto it = std::remove(ids.begin(), ids.end(), id);
  if (it == ids.end()) return false;
  ids.erase(it, ids.end());
  return true;
}

void SortAndDedupe(std::vector<std::string>& ids) {
  ids.erase(std::remove_if(ids.begin(), ids.end(),
                           [](const std::string& s) { return s.empty(); }),
            ids.end());
  std::sort(ids.begin(), ids.end());
  ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
}

void AppendStringArray(std::string& out, const std::vector<std::string>& arr) {
  std::vector<std::string> clean = arr;
  SortAndDedupe(clean);
  out.push_back('[');
  for (size_t i = 0; i < clean.size(); ++i) {
    if (i > 0) out += ", ";
    json::AppendQuotedString(out, clean[i]);
  }
  out.push_back(']');
}

void ParseSlot(const json::Value* v, SlotConfig& slot) {
  if (!v || !v->IsObject()) return;
  if (const auto* mode_v = v->Find("mode"); mode_v && mode_v->IsString()) {
    if (const auto parsed = ParseSlotMode(mode_v->str_val)) slot.mode = *parsed;
  }
  if (const auto* track_v = v->Find("track_id"); track_v && track_v->IsString()) {
    slot.track_id = track_v->str_val;
  }
}

void ParseStringList(const json::Value* v, std::vector<std::string>& out) {
  if (!v || !v->IsArray()) return;
  out.clear();
  for (const auto& elem : v->arr_val) {
    if (elem.IsString() && !elem.str_val.empty()) {
      out.push_back(elem.str_val);
    }
  }
  SortAndDedupe(out);
}

}  // namespace

Config DefaultConfig() {
  return Config{};
}

void ApplyPreset(Config& cfg, Preset preset) {
  switch (preset) {
    case Preset::kRetailDefault:
      cfg.preset = Preset::kRetailDefault;
      cfg.versus_mode = VersusMode::kRetail;
      break;
    case Preset::kDoa4:
      cfg.preset = Preset::kDoa4;
      cfg.versus_mode = VersusMode::kPlaylist;
      cfg.enabled_games = {true, false, false, false};
      cfg.disabled_tracks.clear();
      cfg.enabled_tracks_override.clear();
      break;
    case Preset::kDoa2u:
      cfg.preset = Preset::kDoa2u;
      cfg.versus_mode = VersusMode::kPlaylist;
      cfg.enabled_games = {false, true, false, false};
      cfg.disabled_tracks.clear();
      cfg.enabled_tracks_override.clear();
      break;
    case Preset::kDoa3:
      cfg.preset = Preset::kDoa3;
      cfg.versus_mode = VersusMode::kPlaylist;
      cfg.enabled_games = {false, false, true, false};
      cfg.disabled_tracks.clear();
      cfg.enabled_tracks_override.clear();
      break;
    case Preset::kDoaX2:
      cfg.preset = Preset::kDoaX2;
      cfg.versus_mode = VersusMode::kPlaylist;
      cfg.enabled_games = {false, false, false, true};
      cfg.disabled_tracks.clear();
      cfg.enabled_tracks_override.clear();
      break;
    case Preset::kAllGames:
      cfg.preset = Preset::kAllGames;
      cfg.versus_mode = VersusMode::kPlaylist;
      cfg.enabled_games = {true, true, true, true};
      cfg.disabled_tracks.clear();
      cfg.enabled_tracks_override.clear();
      break;
    case Preset::kPlaylist1:
    case Preset::kPlaylist2:
    case Preset::kPlaylist3:
      cfg.preset = preset;
      cfg.versus_mode = VersusMode::kPlaylist;
      break;
    case Preset::kCustom:
      cfg.preset = Preset::kCustom;
      break;
  }
}

bool IsTrackEnabled(const Config& cfg, const TrackInfo& track) {
  if (const int pi = CustomPlaylistIndex(cfg.preset); pi >= 0) {
    return ContainsId(cfg.custom_playlists[static_cast<size_t>(pi)].tracks, track.id);
  }
  const size_t gi = static_cast<size_t>(track.game);
  if (gi >= cfg.enabled_games.size() || !cfg.enabled_games[gi]) return false;
  if (track.default_in_pool) {
    return !ContainsId(cfg.disabled_tracks, track.id);
  }
  return ContainsId(cfg.enabled_tracks_override, track.id);
}

void SetTrackEnabled(Config& cfg, const TrackInfo& track, bool on) {
  if (track.id.empty()) return;
  if (const int pi = CustomPlaylistIndex(cfg.preset); pi >= 0) {
    auto& list = cfg.custom_playlists[static_cast<size_t>(pi)].tracks;
    SortAndDedupe(list);
    if (on) {
      AddUniqueSorted(list, track.id);
    } else {
      EraseId(list, track.id);
    }
    return;
  }
  bool changed = false;
  SortAndDedupe(cfg.disabled_tracks);
  SortAndDedupe(cfg.enabled_tracks_override);
  if (track.default_in_pool) {
    if (on) {
      changed |= EraseId(cfg.disabled_tracks, track.id);
      changed |= EraseId(cfg.enabled_tracks_override, track.id);
    } else {
      changed |= AddUniqueSorted(cfg.disabled_tracks, track.id);
      changed |= EraseId(cfg.enabled_tracks_override, track.id);
    }
  } else {
    if (on) {
      changed |= AddUniqueSorted(cfg.enabled_tracks_override, track.id);
      changed |= EraseId(cfg.disabled_tracks, track.id);
    } else {
      changed |= EraseId(cfg.enabled_tracks_override, track.id);
      changed |= EraseId(cfg.disabled_tracks, track.id);
    }
  }
  if (changed) {
    cfg.preset = Preset::kCustom;
  }
}

void SetGameEnabled(Config& cfg, Game game, bool on) {
  const size_t gi = static_cast<size_t>(game);
  if (gi >= cfg.enabled_games.size()) return;
  if (cfg.enabled_games[gi] != on) {
    cfg.enabled_games[gi] = on;
    cfg.preset = Preset::kCustom;
  }
}

void SetGameBatch(Config& cfg, const Catalog& catalog, Game game, Batch batch) {
  if (game >= Game::kCount) return;
  const auto tracks = catalog.TracksFor(game);
  if (tracks.empty()) return;

  std::unordered_set<std::string> game_ids;
  game_ids.reserve(tracks.size());
  for (const auto& t : tracks) game_ids.insert(t.id);

  if (const int pi = CustomPlaylistIndex(cfg.preset); pi >= 0) {
    auto& list = cfg.custom_playlists[static_cast<size_t>(pi)].tracks;
    std::vector<std::string> next_tracks;
    next_tracks.reserve(list.size() + tracks.size());
    for (const auto& id : list) {
      if (!game_ids.contains(id)) next_tracks.push_back(id);
    }
    switch (batch) {
      case Batch::kAll:
        for (const auto& t : tracks) next_tracks.push_back(t.id);
        break;
      case Batch::kBattleDefaults:
        for (const auto& t : tracks) {
          if (t.default_in_pool) next_tracks.push_back(t.id);
        }
        break;
      case Batch::kNone:
        break;
    }
    SortAndDedupe(next_tracks);
    list = std::move(next_tracks);
    return;
  }

  std::vector<std::string> next_disabled;
  next_disabled.reserve(cfg.disabled_tracks.size() + tracks.size());
  for (const auto& id : cfg.disabled_tracks) {
    if (!game_ids.contains(id)) next_disabled.push_back(id);
  }

  std::vector<std::string> next_override;
  next_override.reserve(cfg.enabled_tracks_override.size() + tracks.size());
  for (const auto& id : cfg.enabled_tracks_override) {
    if (!game_ids.contains(id)) next_override.push_back(id);
  }

  switch (batch) {
    case Batch::kAll:
      for (const auto& t : tracks) {
        if (!t.default_in_pool) next_override.push_back(t.id);
      }
      break;
    case Batch::kBattleDefaults:
      break;
    case Batch::kNone:
      for (const auto& t : tracks) {
        if (t.default_in_pool) next_disabled.push_back(t.id);
      }
      break;
  }

  SortAndDedupe(next_disabled);
  SortAndDedupe(next_override);
  SortAndDedupe(cfg.disabled_tracks);
  SortAndDedupe(cfg.enabled_tracks_override);

  if (next_disabled != cfg.disabled_tracks || next_override != cfg.enabled_tracks_override) {
    cfg.disabled_tracks = std::move(next_disabled);
    cfg.enabled_tracks_override = std::move(next_override);
    cfg.preset = Preset::kCustom;
  }
}

std::string SerializeConfig(const Config& cfg) {
  std::string out;
  out.reserve(512);
  out += "{\n";
  out += "  \"version\": 1,\n";
  out += "  \"preset\": ";
  json::AppendQuotedString(out, PresetToString(cfg.preset));
  out += ",\n";
  out += "  \"play_order\": ";
  json::AppendQuotedString(out, PlayOrderToString(cfg.play_order));
  out += ",\n";
  out += "  \"versus_mode\": ";
  json::AppendQuotedString(out, VersusModeToString(cfg.versus_mode));
  out += ",\n";
  out += "  \"keep_crash_club\": ";
  out += cfg.keep_crash_club ? "true" : "false";
  out += ",\n";
  out += "  \"keep_halo_stage\": ";
  out += cfg.keep_halo_stage ? "true" : "false";
  out += ",\n";
  out += "  \"story_time_attack_mode\": ";
  json::AppendQuotedString(out, StoryModeToString(cfg.story_time_attack_mode));
  out += ",\n";
  out += "  \"menu_slot\": { \"mode\": ";
  json::AppendQuotedString(out, SlotModeToString(cfg.menu_slot.mode));
  out += ", \"track_id\": ";
  json::AppendQuotedString(out, cfg.menu_slot.track_id);
  out += " },\n";
  out += "  \"char_select_slot\": { \"mode\": ";
  json::AppendQuotedString(out, SlotModeToString(cfg.char_select_slot.mode));
  out += ", \"track_id\": ";
  json::AppendQuotedString(out, cfg.char_select_slot.track_id);
  out += " },\n";
  out += "  \"online_slot\": { \"mode\": ";
  json::AppendQuotedString(out, SlotModeToString(cfg.online_slot.mode));
  out += ", \"track_id\": ";
  json::AppendQuotedString(out, cfg.online_slot.track_id);
  out += " },\n";
  out += "  \"sparring_slot\": { \"mode\": ";
  json::AppendQuotedString(out, SlotModeToString(cfg.sparring_slot.mode));
  out += ", \"track_id\": ";
  json::AppendQuotedString(out, cfg.sparring_slot.track_id);
  out += " },\n";
  out += "  \"enabled_games\": { \"doa4\": ";
  out += cfg.enabled_games[0] ? "true" : "false";
  out += ", \"doa2u\": ";
  out += cfg.enabled_games[1] ? "true" : "false";
  out += ", \"doa3\": ";
  out += cfg.enabled_games[2] ? "true" : "false";
  out += ", \"doax2\": ";
  out += cfg.enabled_games[3] ? "true" : "false";
  out += " },\n";
  out += "  \"disabled_tracks\": ";
  AppendStringArray(out, cfg.disabled_tracks);
  out += ",\n";
  out += "  \"enabled_tracks_override\": ";
  AppendStringArray(out, cfg.enabled_tracks_override);
  out += ",\n";
  out += "  \"custom_playlists\": [\n";
  for (size_t i = 0; i < kCustomPlaylistCount; ++i) {
    const auto& pl = cfg.custom_playlists[i];
    out += "    { \"name\": ";
    json::AppendQuotedString(out, pl.name.empty() ? ("My Playlist " + std::to_string(i + 1)) : pl.name);
    out += ", \"tracks\": ";
    AppendStringArray(out, pl.tracks);
    out += (i + 1 < kCustomPlaylistCount) ? " },\n" : " }\n";
  }
  out += "  ]\n}\n";
  return out;
}

Config ParseConfig(std::string_view input) {
  Config cfg = DefaultConfig();
  const auto root = json::Parse(input);
  if (!root || !root->IsObject()) return cfg;

  if (const auto* ver_v = root->Find("version")) {
    if (ver_v->AsInt() != static_cast<int64_t>(kConfigVersion)) {
      return DefaultConfig();
    }
  }

  if (const auto* v = root->Find("preset"); v && v->IsString()) {
    if (const auto p = ParsePreset(v->str_val)) cfg.preset = *p;
  }
  if (const auto* v = root->Find("play_order"); v && v->IsString()) {
    if (const auto o = ParsePlayOrder(v->str_val)) cfg.play_order = *o;
  }
  if (const auto* v = root->Find("versus_mode"); v && v->IsString()) {
    if (const auto m = ParseVersusMode(v->str_val)) cfg.versus_mode = *m;
  }
  if (const auto* v = root->Find("keep_crash_club"); v && v->IsBool()) {
    cfg.keep_crash_club = v->bool_val;
  }
  if (const auto* v = root->Find("keep_halo_stage"); v && v->IsBool()) {
    cfg.keep_halo_stage = v->bool_val;
  }
  if (const auto* v = root->Find("story_time_attack_mode"); v && v->IsString()) {
    if (const auto m = ParseStoryMode(v->str_val)) cfg.story_time_attack_mode = *m;
  }

  ParseSlot(root->Find("menu_slot"), cfg.menu_slot);
  ParseSlot(root->Find("char_select_slot"), cfg.char_select_slot);
  ParseSlot(root->Find("online_slot"), cfg.online_slot);
  ParseSlot(root->Find("sparring_slot"), cfg.sparring_slot);

  if (const auto* games = root->Find("enabled_games"); games && games->IsObject()) {
    for (size_t i = 0; i < static_cast<size_t>(Game::kCount); ++i) {
      const char* key = GameKey(static_cast<Game>(i));
      if (const auto* gv = games->Find(key); gv && gv->IsBool()) {
        cfg.enabled_games[i] = gv->bool_val;
      }
    }
  }

  ParseStringList(root->Find("disabled_tracks"), cfg.disabled_tracks);
  ParseStringList(root->Find("enabled_tracks_override"), cfg.enabled_tracks_override);
  if (const auto* pls = root->Find("custom_playlists"); pls && pls->IsArray()) {
    const size_t n = std::min(pls->arr_val.size(), kCustomPlaylistCount);
    for (size_t i = 0; i < n; ++i) {
      const auto& elem = pls->arr_val[i];
      if (!elem.IsObject()) continue;
      if (const auto* nv = elem.Find("name"); nv && nv->IsString() && !nv->str_val.empty()) {
        cfg.custom_playlists[i].name = nv->str_val;
      }
      ParseStringList(elem.Find("tracks"), cfg.custom_playlists[i].tracks);
    }
  }
  return cfg;
}

bool SaveConfig(const fs::path& path, const Config& cfg) {
  std::error_code ec;
  const fs::path parent = path.parent_path();
  if (!parent.empty()) {
    fs::create_directories(parent, ec);
    if (ec) return false;
  }
  return doa4::durable::WriteFile(path, SerializeConfig(cfg)).empty();
}

Config LoadConfig(const fs::path& path) {
  std::error_code ec;
  if (!fs::is_regular_file(path, ec) || ec) return DefaultConfig();
  const uint64_t fsz = fs::file_size(path, ec);
  if (ec || fsz == 0 || fsz > kMaxConfigBytes) return DefaultConfig();

  std::ifstream in(path, std::ios::binary);
  if (!in) return DefaultConfig();
  std::string text;
  text.resize(static_cast<size_t>(fsz));
  in.read(text.data(), static_cast<std::streamsize>(fsz));
  if (!in && !in.eof()) return DefaultConfig();
  return ParseConfig(text);
}

}  // namespace doa4::jukebox
