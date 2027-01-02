// What the DOA2U stages change in the game's memory to run in Tatami's place, and how every bit of it is put back. No
// game or SDK types, so the host test (tests/host/doa2u_stage_restore_host_test.cpp) runs the same code as the game.
//
// Each kind of change keeps what stood there just before our first write. PutTatamiBack writes that back, once: a second
// call finds nothing of ours and writes nothing.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

#include "doa4_doa2u_stage_guards.h"
#include "doa4_doa2u_stage_rollback.h"
#include "doa4_doa2u_vbuf_ring.h"
#include "rollback/rb_announce.h"

namespace doa4::doa2u_stages {

inline uint16_t ReadBe16(const uint8_t* base, uint32_t addr) {
  return static_cast<uint16_t>((uint32_t(base[addr]) << 8) | uint32_t(base[addr + 1u]));
}
inline void WriteBe16(uint8_t* base, uint32_t addr, uint16_t v) {
  DOA4_RB_ANNOUNCE(base + addr, 2u);
  base[addr] = static_cast<uint8_t>(v >> 8), base[addr + 1u] = static_cast<uint8_t>(v);
}

// Where the game keeps it. A test sets its own places.
struct StagePlaces {
  uint32_t files = 0x82C5D6A8u;         // per stage: {be16 model file, be16 data file}
  uint32_t env = 0x82C44660u;           // per stage: the fighters' light, env_size bytes
  uint32_t world_env = 0x82C47498u;     // per stage: the stage's light, env_size bytes
  uint32_t env_size = 232u;
  uint32_t fog = 0x82C43E68u;           // per stage: the distance fog, fog_size bytes
  uint32_t fog_size = 40u;
  uint32_t objects = 0x82C2A6F8u;       // per stage and slot: the stage object; its first word is its function table
  uint32_t slots = 0x830ADCDCu;         // the two stage slots, 12 bytes each, see StageSwap::kIdle
  uint32_t active_slot = 0x82FCC967u;   // u8: the slot the scene uses
  uint32_t slot_stage = 0x83035CC4u;    // u8 per slot: the stage the scene wants there
  uint32_t slot_data = 0x831A64E4u;     // be32 per slot: the loaded stage data
  uint32_t list_ptr = 0x8310B728u;      // Stage Select: be32 address of its rows,
  uint32_t list_count = 0x8310B72Cu;    //   be32 number of rows,
  uint32_t list_entries = 0x8310B764u;  //   be16 rows that can be picked,
  uint32_t list_shown = 0x8310B744u;    //   u8 cards on the screen,
  uint32_t list_row = 0x8310B718u;      //   be32 the row the cursor is on
  uint32_t slope_a = 0x831A4F03u;       // u8, u8: the stage's variant; 1 while a fighter rolls down Frozen Peaks' slope
  uint32_t slope_b = 0x82FCC8E7u;
};

// The breakable things' and the cliff rim's collision edges, switched off by overwriting them in the stage's own data.
struct PropWall {
  uint32_t edge_start = 0u, edge_count = 0u;
  uint32_t vert_start = 0u, vert_count = 0u;
  std::vector<float> orig_verts;
  std::vector<uint8_t> orig_mat11;
  bool off = false;
};
struct RimEdge {
  uint32_t edge_idx = 0u;
  uint8_t orig_bytes[12]{};
};

struct StageWalls {
  guards::WallSource source{};
  uint32_t p3 = 0u, p4 = 0u, ne = 0u;  // edge vertices, edges, number of edges
  PropWall snowman{};
  PropWall crystals[5]{};

  guards::WallSource rim_source{};
  uint32_t rim_p4 = 0u, rim_ne = 0u;
  std::vector<RimEdge> rim;
  bool rim_off = false;

  // Immutable original PropWall backups preserved across GL1 <-> GL2 tier switches within the same D2UC load.
  guards::WallSource gl1_cache_source{};
  PropWall gl1_snowman_cache{};
  guards::WallSource gl2_cache_source{};
  PropWall gl2_crystals_cache[5]{};

  static bool SameWallSource(const guards::WallSource& a, const guards::WallSource& b) {
    return a.dat_ptr == b.dat_ptr && a.block_ptr == b.block_ptr &&
           a.n_edges == b.n_edges && a.p3 == b.p3 && a.p4 == b.p4;
  }

  void CacheActiveProps() {
    if (source.dat_ptr == 0u || p3 == 0u || p4 == 0u) return;
    if (!snowman.orig_verts.empty() &&
        (gl1_snowman_cache.orig_verts.empty() || !SameWallSource(gl1_cache_source, source))) {
      gl1_cache_source = source;
      gl1_snowman_cache = snowman;
      gl1_snowman_cache.off = false;
    }
    const bool new_gl2 = !SameWallSource(gl2_cache_source, source);
    bool cleared_gl2 = false;
    for (size_t ci = 0; ci < 5u; ++ci) {
      if (!crystals[ci].orig_verts.empty() && (new_gl2 || gl2_crystals_cache[ci].orig_verts.empty())) {
        if (new_gl2 && !cleared_gl2) {
          for (PropWall& w : gl2_crystals_cache) w = PropWall{};
          cleared_gl2 = true;
        }
        gl2_cache_source = source;
        gl2_crystals_cache[ci] = crystals[ci];
        gl2_crystals_cache[ci].off = false;
      }
    }
  }

  // Restores immutable original PropWall backups for `new_source` if previously cached.
  // Leaves `.off = true` on restored entries so callers either park them or verify/restore intact guest bytes.
  bool RestoreCachedProps(const guards::WallSource& new_source) {
    bool restored = false;
    if (!gl1_snowman_cache.orig_verts.empty() && SameWallSource(gl1_cache_source, new_source)) {
      snowman = gl1_snowman_cache;
      snowman.off = true;
      restored = true;
    }
    if (SameWallSource(gl2_cache_source, new_source)) {
      bool any = false;
      for (size_t ci = 0; ci < 5u; ++ci) {
        if (!gl2_crystals_cache[ci].orig_verts.empty()) {
          crystals[ci] = gl2_crystals_cache[ci];
          crystals[ci].off = true;
          any = true;
        }
      }
      restored = restored || any;
    }
    return restored;
  }

  void ClearPropCache() {
    gl1_cache_source = {};
    gl1_snowman_cache = PropWall{};
    gl2_cache_source = {};
    for (PropWall& w : gl2_crystals_cache) w = PropWall{};
  }

  // True when it wrote. A wall that is on is not written again; one that is off is, as the game works its edges out anew.
  template <typename MappedFn>
  bool Set(uint8_t* base, PropWall& w, bool on, MappedFn mapped) {
    if (base == nullptr || p3 == 0u || p4 == 0u || (on && !w.off)) return false;
    if (w.edge_count == 0u || w.edge_start + w.edge_count > ne) return false;
    if (w.orig_mat11.size() != w.edge_count || w.orig_verts.size() != w.vert_count * 3u) return false;
    if (!guards::WallSourceStillLoaded(base, source, mapped)) return false;
    const uint32_t edges = p4 + w.edge_start * 12u, verts = p3 + w.vert_start * 12u;
    if (!mapped(edges, w.edge_count * 12u) || !mapped(verts, w.vert_count * 12u)) return false;
    for (uint32_t i = 0; i < w.edge_count; ++i) {
      DOA4_RB_ANNOUNCE(base + edges + i * 12u + 11u, 1u);
      base[edges + i * 12u + 11u] = on ? w.orig_mat11[i] : uint8_t(0);
    }
    static constexpr float kParked[3] = {9999.0f, -500.0f, 9999.0f};  // far outside every arena
    for (uint32_t i = 0; i < w.vert_count * 3u; ++i) {
      guards::WriteBeFloat(base, verts + i * 4u, on ? w.orig_verts[i] : kParked[i % 3u]);
    }
    w.off = !on;
    return true;
  }

  template <typename MappedFn>
  bool SetRim(uint8_t* base, bool on, MappedFn mapped) {
    if (base == nullptr || rim_p4 == 0u || rim.empty()) return false;
    if (!guards::WallSourceStillLoaded(base, rim_source, mapped)) {
      ForgetRim();
      return false;
    }
    if (on && !rim_off) return false;
    for (const RimEdge& e : rim) {
      const uint32_t at = rim_p4 + e.edge_idx * 12u;
      if (e.edge_idx >= rim_ne || !mapped(at, 12u)) continue;
      if (on) {
        DOA4_RB_ANNOUNCE(base + at, 12u);
        std::memcpy(base + at, e.orig_bytes, 12u);
        // The active collision class, which the game fills in when it takes over the walls.
        if (base[at + 11u] == 0u) {
          DOA4_RB_ANNOUNCE(base + at + 11u, 1u);
          base[at + 11u] = e.orig_bytes[7];
        }
      } else {
        DOA4_RB_ANNOUNCE(base + at, 12u);
        std::memset(base + at, 0, 12u);
      }
    }
    rim_off = !on;
    return true;
  }

  template <typename MappedFn>
  bool AllOn(uint8_t* base, MappedFn mapped) {
    bool wrote = Set(base, snowman, true, mapped);
    for (PropWall& w : crystals) wrote = Set(base, w, true, mapped) || wrote;
    return wrote;
  }

  template <typename MappedFn>
  bool PropMatchesGuest(const uint8_t* base, const PropWall& w, bool on, MappedFn mapped) const {
    if (base == nullptr || p3 == 0u || p4 == 0u || w.edge_count == 0u || w.edge_start + w.edge_count > ne) return true;
    if (w.orig_mat11.size() != w.edge_count || w.orig_verts.size() != w.vert_count * 3u) return true;
    if (!guards::WallSourceStillLoaded(base, source, mapped)) return true;
    const uint32_t edges = p4 + w.edge_start * 12u, verts = p3 + w.vert_start * 12u;
    if (!mapped(edges, w.edge_count * 12u) || !mapped(verts, w.vert_count * 12u)) return true;
    for (uint32_t i = 0; i < w.edge_count; ++i) {
      const uint8_t want = on ? w.orig_mat11[i] : uint8_t(0);
      if (base[edges + i * 12u + 11u] != want) return false;
    }
    static constexpr float kParked[3] = {9999.0f, -500.0f, 9999.0f};
    for (uint32_t i = 0; i < w.vert_count * 3u; ++i) {
      const float want = on ? w.orig_verts[i] : kParked[i % 3u];
      if (guards::ReadBeFloat(base, verts + i * 4u) != want) return false;
    }
    return true;
  }

  template <typename MappedFn>
  bool RimMatchesGuest(const uint8_t* base, bool on, MappedFn mapped) const {
    if (base == nullptr || rim_p4 == 0u || rim.empty()) return true;
    if (!guards::WallSourceStillLoaded(base, rim_source, mapped)) return true;
    for (const RimEdge& e : rim) {
      const uint32_t at = rim_p4 + e.edge_idx * 12u;
      if (e.edge_idx >= rim_ne || !mapped(at, 12u)) continue;
      if (on) {
        if (std::memcmp(base + at, e.orig_bytes, 11u) != 0) return false;
        const uint8_t want11 = e.orig_bytes[11] != 0u ? e.orig_bytes[11] : e.orig_bytes[7];
        if (base[at + 11u] != want11) return false;
      } else {
        static constexpr uint8_t kZero[12]{};
        if (std::memcmp(base + at, kZero, 12u) != 0) return false;
      }
    }
    return true;
  }

  // Re-syncs snowman, crystal, and cliff-rim walls against a rollback snapshot whenever host .off flags
  // or guest edge/vertex bytes disagree with the snapshot. Returns true if any guest bytes were written.
  template <typename MappedFn>
  bool SyncFromSnap(uint8_t* base, const RollbackSnap& snap, MappedFn mapped) {
    if (base == nullptr) return false;
    bool wrote = false;
    auto sync_prop = [&](PropWall& w, bool off) {
      const bool on = !off;
      const bool mismatch = (w.off != off) || !PropMatchesGuest(base, w, on, mapped);
      if (!mismatch) return;
      if (on) w.off = true;  // allow Set() to rewrite guest bytes when they drifted while w.off was false
      wrote = Set(base, w, on, mapped) || wrote;
    };
    sync_prop(snowman, snap.walls_snowman_off);
    for (size_t ci = 0; ci < 5u; ++ci) sync_prop(crystals[ci], snap.walls_crystal_off[ci]);
    const bool rim_on = !snap.walls_rim_off;
    if ((rim_off != snap.walls_rim_off) || !RimMatchesGuest(base, rim_on, mapped)) {
      if (rim_on) rim_off = true;
      wrote = SetRim(base, rim_on, mapped) || wrote;
    }
    return wrote;
  }

  void ForgetProps() {
    p3 = p4 = ne = 0u;
    source = {};
    snowman = PropWall{};
    for (PropWall& w : crystals) w = PropWall{};
  }
  void ForgetRim() {
    rim.clear();
    rim_p4 = rim_ne = 0u;
    rim_source = {};
    rim_off = false;
  }
};

struct StageSwap {
  // A stage slot: +0 state (kIdle, or 0 to 7 while it loads), +1 priority, +2 the stage asked for, +3 the stage loaded.
  static constexpr uint8_t kIdle = 0xFFu, kNone = 0xFFu;
  static constexpr uint32_t kSlots = 2u, kSlotSize = 12u;
  static constexpr uint16_t kNoFile = 0xFFFFu;

  StagePlaces at{};
  uint8_t stage = 0x17u;  // Tatami

  // ---- the two file ids of Tatami, read when the game starts, before anything is written ----
  bool valid = false;
  uint16_t tpr = 0u, dat = 0u;

  uint32_t FilesAt(uint32_t id) const { return at.files + id * 4u; }
  bool FilesAre(const uint8_t* base, uint16_t t, uint16_t d) const {
    return ReadBe16(base, FilesAt(stage)) == t && ReadBe16(base, FilesAt(stage) + 2u) == d;
  }
  bool SetFiles(uint8_t* base, uint16_t t, uint16_t d) {
    if (FilesAre(base, t, d)) return false;
    WriteBe16(base, FilesAt(stage), t);
    WriteBe16(base, FilesAt(stage) + 2u, d);
    return true;
  }

  // ---- the stage slots: which files each one was loaded from (kNoFile: Tatami's own, from before we looked) ----
  uint16_t slot_files[kSlots][2] = {{kNoFile, kNoFile}, {kNoFile, kNoFile}};

  uint32_t SlotAt(uint32_t s) const { return at.slots + s * kSlotSize; }
  bool SlotFilesMatch(const uint8_t* base, uint32_t s, uint32_t id) const {
    if (!valid || id != stage) return true;
    const bool own = slot_files[s][0] == kNoFile;
    return FilesAre(base, own ? tpr : slot_files[s][0], own ? dat : slot_files[s][1]);
  }
  // The slot holds, or is loading, one of our stages under Tatami's number.
  bool SlotIsOurs(const uint8_t* base, uint32_t s) const {
    const uint32_t st = SlotAt(s);
    if (!valid || slot_files[s][0] == kNoFile || (slot_files[s][0] == tpr && slot_files[s][1] == dat)) return false;
    return base[st + (base[st] == kIdle ? 3u : 2u)] == stage;
  }
  bool AnySlotIsOurs(const uint8_t* base) const { return SlotIsOurs(base, 0u) || SlotIsOurs(base, 1u); }

  // The game's search for a stage in the slots, except that Tatami's number counts only with the files it stands for now.
  int32_t FindSlot(uint8_t* base, uint32_t id, bool loading_too) const {
    id &= 0xFFu;
    for (uint32_t s = 0; s < kSlots; ++s) {
      const uint32_t st = SlotAt(s);
      if (base[st] == kIdle) {
        if (base[st + 3u] != id) continue;
        if (!SlotFilesMatch(base, s, id)) {
          DOA4_RB_ANNOUNCE(base + st + 2u, 1u);
          base[st + 2u] = kNone;
          continue;
        }
        return static_cast<int32_t>(s);
      }
      if (loading_too && base[st + 2u] == id) return static_cast<int32_t>(s);
    }
    return -1;
  }
  // Before each step of a slot's load: notes the files it takes. True when the load has already taken other files than
  // the ones it should have now; it must then be asked for again (the slot no longer names the stage).
  bool TrackLoad(uint8_t* base, uint32_t s, uint32_t stage_count) {
    if (s >= kSlots) return false;
    const uint32_t st = SlotAt(s);
    const uint32_t id = base[st + 2u];
    const uint8_t state = base[st];
    if (id >= stage_count) return false;
    const uint16_t t = ReadBe16(base, FilesAt(id)), d = ReadBe16(base, FilesAt(id) + 2u);
    if (state == 3u || state == 4u) {
      slot_files[s][0] = t;
      slot_files[s][1] = d;
    } else if (state >= 5u && state <= 7u && (slot_files[s][0] != t || slot_files[s][1] != d)) {
      DOA4_RB_ANNOUNCE(base + st + 2u, 1u);
      base[st + 2u] = kNone;
      return true;
    }
    return false;
  }
  // The stage the scene uses is one of ours, by what is loaded and not by what would be loaded next.
  template <typename MappedFn>
  bool OurStageLoaded(const uint8_t* base, MappedFn mapped) const {
    const uint32_t s = base[at.active_slot];
    if (!valid || s >= kSlots || base[at.slot_stage + s] != stage) return false;
    if (base[SlotAt(s)] != kIdle || base[SlotAt(s) + 3u] != stage) return false;
    const uint32_t data = guards::ReadBe32(base, at.slot_data + s * 4u);
    return data != 0u && mapped(data, 8u) && guards::ReadBe32(base, data + 4u) == guards::kD2ucMagic;
  }

  // ---- light and fog ----
  // Whether Tatami's rows hold our light now: our files are the ones to load, or ours is the stage the scene shows. The
  // stage's number and the address of its data do not say so, as the game leaves both when it empties the slots.
  template <typename MappedFn>
  bool LightIsOurs(const uint8_t* base, MappedFn mapped) const {
    return valid && (!FilesAre(base, tpr, dat) || OurStageLoaded(base, mapped));
  }
  bool rows_held = false;
  std::vector<uint8_t> own_env, own_world_env, own_fog;

  uint32_t EnvAt(uint32_t id) const { return at.env + id * at.env_size; }
  uint32_t WorldEnvAt(uint32_t id) const { return at.world_env + id * at.env_size; }
  uint32_t FogAt(uint32_t id) const { return at.fog + id * at.fog_size; }
  // Before our first write to Tatami's rows. The game itself writes to them while Tatami is shown.
  bool KeepRows(const uint8_t* base) {
    if (rows_held) return false;
    own_env.assign(base + EnvAt(stage), base + EnvAt(stage) + at.env_size);
    own_world_env.assign(base + WorldEnvAt(stage), base + WorldEnvAt(stage) + at.env_size);
    own_fog.assign(base + FogAt(stage), base + FogAt(stage) + at.fog_size);
    return rows_held = true;
  }
  bool PutRowsBack(uint8_t* base) {
    if (!rows_held) return false;
    DOA4_RB_ANNOUNCE(base + EnvAt(stage), own_env.size());
    std::memcpy(base + EnvAt(stage), own_env.data(), own_env.size());
    DOA4_RB_ANNOUNCE(base + WorldEnvAt(stage), own_world_env.size());
    std::memcpy(base + WorldEnvAt(stage), own_world_env.data(), own_world_env.size());
    DOA4_RB_ANNOUNCE(base + FogAt(stage), own_fog.size());
    std::memcpy(base + FogAt(stage), own_fog.data(), own_fog.size());
    rows_held = false;
    return true;
  }

  // ---- the function table of Tatami's two stage objects (Frozen Peaks' cliff) ----
  uint32_t own_table = 0u, cliff_table = 0u;

  uint32_t ObjectOf(const uint8_t* base, uint32_t s) const {
    return guards::ReadBe32(base, at.objects + (uint32_t(stage) * 2u + s) * 4u);
  }
  bool SetTable(uint8_t* base, bool cliff) {
    if (own_table == 0u || cliff_table == 0u) return false;
    bool wrote = false;
    for (uint32_t s = 0; s < kSlots; ++s) {
      const uint32_t obj = ObjectOf(base, s);
      if (obj == 0u || guards::ReadBe32(base, obj) != (cliff ? own_table : cliff_table)) continue;
      guards::WriteBe32(base, obj, cliff ? cliff_table : own_table);
      wrote = true;
    }
    return wrote;
  }

  // ---- the variant bytes ----
  bool slope_held = false;
  uint8_t own_slope[2] = {0u, 0u};

  void SlopeOn(uint8_t* base) {
    if (!slope_held) {
      own_slope[0] = base[at.slope_a];
      own_slope[1] = base[at.slope_b];
      slope_held = true;
    }
    DOA4_RB_ANNOUNCE(base + at.slope_a, 1u);
    base[at.slope_a] = 1u;
    DOA4_RB_ANNOUNCE(base + at.slope_b, 1u);
    base[at.slope_b] = 1u;
  }
  void SlopeOff(uint8_t* base) {
    DOA4_RB_ANNOUNCE(base + at.slope_a, 1u);
    base[at.slope_a] = 0u;
    DOA4_RB_ANNOUNCE(base + at.slope_b, 1u);
    base[at.slope_b] = 0u;
    slope_held = false;
  }
  bool PutSlopeBack(uint8_t* base) {
    if (!slope_held) return false;
    slope_held = false;
    if (base[at.slope_a] != 1u || base[at.slope_b] != 1u) return false;
    DOA4_RB_ANNOUNCE(base + at.slope_a, 1u);
    base[at.slope_a] = own_slope[0];
    DOA4_RB_ANNOUNCE(base + at.slope_b, 1u);
    base[at.slope_b] = own_slope[1];
    return own_slope[0] != 1u || own_slope[1] != 1u;
  }

  // ---- the Stage Select list ----
  struct List {
    uint32_t ptr = 0u, count = 0u, row = 0u;
    uint16_t entries = 0u;
    uint8_t shown = 0u;
  };
  uint32_t our_list = 0u;  // our copy of the rows, in the game's own memory
  bool list_held = false;
  List own_list{};
  uint32_t left_on = kNoRow;  // the row the cursor was on when the list was put back, when the game's list lacks it
  static constexpr uint32_t kNoRow = 0xFFFFFFFFu;

  bool ListIsOurs(const uint8_t* base) const { return our_list != 0u && guards::ReadBe32(base, at.list_ptr) == our_list; }
  // Before our first write to the list the game has just made.
  void KeepList(const uint8_t* base) {
    own_list = {guards::ReadBe32(base, at.list_ptr), guards::ReadBe32(base, at.list_count),
                guards::ReadBe32(base, at.list_row), ReadBe16(base, at.list_entries), base[at.list_shown]};
    list_held = true;
  }
  void ShowList(uint8_t* base, uint32_t count, uint16_t entries, uint8_t shown) {
    guards::WriteBe32(base, at.list_ptr, our_list);
    guards::WriteBe32(base, at.list_count, count);
    WriteBe16(base, at.list_entries, entries);
    DOA4_RB_ANNOUNCE(base + at.list_shown, 1u);
    base[at.list_shown] = shown;
    if (left_on < entries && guards::ReadBe32(base, at.list_row) == own_list.row) {
      guards::WriteBe32(base, at.list_row, left_on);
    }
    left_on = kNoRow;
  }
  bool PutListBack(uint8_t* base) {
    if (!list_held) return false;
    list_held = false;
    if (!ListIsOurs(base)) return false;  // the game has made its own list again
    guards::WriteBe32(base, at.list_ptr, own_list.ptr);
    guards::WriteBe32(base, at.list_count, own_list.count);
    WriteBe16(base, at.list_entries, own_list.entries);
    DOA4_RB_ANNOUNCE(base + at.list_shown, 1u);
    base[at.list_shown] = own_list.shown;
    const uint32_t row = guards::ReadBe32(base, at.list_row);
    left_on = kNoRow;
    if (row >= own_list.entries) {  // on one of our cards: the game would look for it behind the end of its own list
      left_on = row;
      guards::WriteBe32(base, at.list_row, own_list.row);
    }
    return true;
  }
};

// One step of a slot's load, in place of the game's own (sub_82401390). `again(id, priority)` is the game's request
// (sub_82401640), `step()` its own step, whose result says whether the slot still loads.
//
// The own step runs after a new request too, so that the result is always the game's: sub_823FBE18 puts the results of all
// slots together and writes them over the flag that the request has just set. A false there stops the queue, and the slot
// waits until something else is loaded.
template <typename AgainFn, typename StepFn>
uint64_t StepSlotLoad(uint8_t* base, StageSwap& s, uint32_t slot, uint32_t stage_count, AgainFn again, StepFn step) {
  if (slot < StageSwap::kSlots) {
    const uint8_t priority = base[s.SlotAt(slot) + 1u], id = base[s.SlotAt(slot) + 2u];
    if (s.TrackLoad(base, slot, stage_count)) again(id, priority);
  }
  return step();
}

struct PutBack {
  bool files = false, light = false, table = false, walls = false, buffers = false, slope = false, list = false;
  uint8_t slots_dropped = 0u;  // bit per slot: idle with one of our stages, so its next use loads again
  uint8_t slots_loading = 0u;  // bit per slot: still loading one of our stages; the load itself starts again
  bool Any() const {
    return files || light || table || walls || buffers || slope || list || slots_dropped != 0u;
  }
};

// Main thread only. Nothing is freed: a stage that is drawn or loaded keeps its memory until the game's own loader, which
// waits for the drawing to end, puts the next stage there.
//
// The slots. The game asks for a stage by its number and does nothing when the slot has that number already (sub_82401640),
// so a slot with our stage would be taken for Tatami. What happens depends on the slot's state:
//   idle, one of our stages    the number asked for is dropped, and the next request loads Tatami. That is safe at any
//                              time, also while drawn: only the request reads it in an idle slot. The number loaded stays, as
//                              the loader's clean-up and the drawing go by it. FindSlot no longer offers the slot.
//   loading one of our stages  nothing is written; TrackLoad sees the other files at the next step and has it start again.
//   anything else              not touched.
template <typename MappedFn>
PutBack PutTatamiBack(uint8_t* base, StageSwap& s, StageWalls& walls, VbufRing& ring, MappedFn mapped) {
  PutBack done;
  if (base == nullptr || !s.valid) return done;
  done.files = s.SetFiles(base, s.tpr, s.dat);
  done.light = s.PutRowsBack(base);
  done.table = s.SetTable(base, false);
  done.walls = walls.SetRim(base, true, mapped);
  done.walls = walls.AllOn(base, mapped) || done.walls;
  done.buffers = !ring.Empty();
  if (done.buffers) ring.Restore(base, mapped);
  done.slope = s.PutSlopeBack(base);
  done.list = s.PutListBack(base);
  for (uint32_t i = 0; i < StageSwap::kSlots; ++i) {
    if (!s.SlotIsOurs(base, i)) continue;
    const uint32_t st = s.SlotAt(i);
    if (base[st] != StageSwap::kIdle) {
      done.slots_loading |= static_cast<uint8_t>(1u << i);
    } else if (base[st + 2u] != StageSwap::kNone) {
      DOA4_RB_ANNOUNCE(base + st + 2u, 1u);
      base[st + 2u] = StageSwap::kNone;
      done.slots_dropped |= static_cast<uint8_t>(1u << i);
    }
  }
  return done;
}

// The "save this replay" offer after a fight. A replay names Tatami, so one of a fight on our stage would play back on
// Tatami, on this PC and on everybody else's. The game itself offers no replay when the byte at `rule` is kNoReplay, so it
// is that for the length of one call. A value the call itself left there stays.
inline constexpr uint8_t kNoReplay = 5u;
struct ReplayOffer {
  uint8_t before = 0u, during = 0u, after = 0u;
  bool changed_by_game = false;
};
template <typename CallFn>
ReplayOffer WithoutReplayOffer(uint8_t* base, uint32_t rule, bool our_stage, CallFn call) {
  ReplayOffer r;
  r.before = base[rule];
  if (our_stage) {
    DOA4_RB_ANNOUNCE(base + rule, 1u);
    base[rule] = kNoReplay;
  }
  r.during = base[rule];
  call();
  if (our_stage) {
    r.changed_by_game = base[rule] != kNoReplay;
    if (!r.changed_by_game) {
      DOA4_RB_ANNOUNCE(base + rule, 1u);
      base[rule] = r.before;
    }
  }
  r.after = base[rule];
  return r;
}

}  // namespace doa4::doa2u_stages
