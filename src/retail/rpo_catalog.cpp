// DOA ONLINE custom costumes: binary v2 Costume Catalog codec and remote-pick resolution engine (rpo_catalog.h).
// Standard library only.
#include "rpo_catalog.h"

#include <algorithm>
#include <cstddef>

namespace doa4::rpo::catalog {

namespace {

bool ValidateEntry(const CatalogEntry& e) {
  if (e.character >= kCharCount) return false;
  if (e.costume_index >= 255 || e.first_model >= 255) return false;
  if (e.default_row > 15u) return false;
  if (static_cast<uint8_t>(e.category) > 3u) return false;
  switch (e.kind) {
    case EntryKind::kRetailAddition:
      return e.category == EntryCategory::kDoa2u && e.underwear == 1 && e.rows == 1 && e.default_row == 0 &&
             e.retail_model < 255;
    case EntryKind::kCustomAppended:
      if (e.underwear < 1 || e.underwear > 4) return false;
      if (e.rows < 1 || e.rows > 16) return false;
      if (e.default_row >= e.rows) return false;
      return uint32_t(e.first_model) + uint32_t(e.underwear) * uint32_t(e.rows) <= 255u;
    case EntryKind::kCustomReplaced:
      return e.underwear == 1 && e.rows == 1 && e.default_row == 0;
  }
  return false;
}

ResolvedPick ResolveEntry(const LocalIndex& local, uint8_t character, const CatalogEntry& entry, uint8_t variant) {
  const ResolvedPick fill_in{local.facts.retail_first_model[character], true, true};
  if (entry.kind == EntryKind::kRetailAddition) {
    if (character == kHelenaChar && !local.facts.helena_opera_copies) return fill_in;
    if (character == kKokoroChar && !local.facts.kokoro_kimonos_copies) return fill_in;
    if (entry.retail_model >= 255) return fill_in;
    const uint32_t records = local.facts.image_records[character];
    if (records == 0 || uint32_t(entry.retail_model) < records) {
      return {entry.retail_model, true, false};
    }
    return fill_in;
  }
  if (entry.kind == EntryKind::kCustomAppended || entry.kind == EntryKind::kCustomReplaced) {
    const auto& table = local.by_identity[character];
    const auto it = table.find(entry.identity);
    if (it != table.end()) {
      const uint32_t max_variants = uint32_t(it->second.underwear) * uint32_t(it->second.rows);
      if (uint32_t(variant) < max_variants && uint32_t(it->second.first_model) + uint32_t(variant) < 255u) {
        return {uint8_t(it->second.first_model + variant), true, false};
      }
    }
    return fill_in;
  }
  return fill_in;
}

}  // namespace

std::vector<uint8_t> Encode(const Catalog& cat) {
  std::array<std::vector<const CatalogEntry*>, kCharCount> groups;
  for (const CatalogEntry& e : cat.entries) {
    if (!ValidateEntry(e)) return {};
    groups[e.character].push_back(&e);
  }

  size_t total_bytes = 3;
  uint8_t char_count = 0;
  for (uint8_t c = 0; c < kCharCount; ++c) {
    const auto& group = groups[c];
    if (group.empty()) continue;
    if (group.size() > 255) return {};
    ++char_count;
    total_bytes += 2;

    std::array<bool, 255> used_costumes{};
    std::array<bool, 255> used_models{};
    for (const CatalogEntry* e : group) {
      if (used_costumes[e->costume_index]) return {};
      used_costumes[e->costume_index] = true;

      const uint32_t span = uint32_t(e->underwear) * uint32_t(e->rows);
      for (uint32_t m = e->first_model; m < uint32_t(e->first_model) + span; ++m) {
        if (used_models[m]) return {};
        used_models[m] = true;
      }

      total_bytes += (e->kind == EntryKind::kRetailAddition) ? size_t(6) : size_t(25);
      if (total_bytes > kMaxCatalogBytes) return {};
    }
  }

  if (total_bytes > kMaxCatalogBytes) return {};

  std::vector<uint8_t> out;
  out.reserve(total_bytes);
  out.push_back(kCatalogVersion);
  out.push_back(cat.random_select_accessories ? kFlagRandomSelectAccessories : uint8_t(0));
  out.push_back(char_count);

  for (uint8_t c = 0; c < kCharCount; ++c) {
    const auto& group = groups[c];
    if (group.empty()) continue;
    out.push_back(c);
    out.push_back(uint8_t(group.size()));
    for (const CatalogEntry* e : group) {
      const uint8_t cat_bits =
          (e->kind == EntryKind::kRetailAddition) ? uint8_t(0) : static_cast<uint8_t>(e->category);
      const uint8_t packed_kind =
          uint8_t(static_cast<uint8_t>(e->kind) | uint8_t(cat_bits << 2) | uint8_t(e->default_row << 4));
      out.push_back(packed_kind);
      out.push_back(e->costume_index);
      out.push_back(e->first_model);
      out.push_back(e->underwear);
      out.push_back(e->rows);
      if (e->kind == EntryKind::kRetailAddition) {
        out.push_back(e->retail_model);
      } else {
        out.insert(out.end(), e->identity.begin(), e->identity.end());
      }
    }
  }

  return out;
}

std::optional<Catalog> Decode(std::span<const uint8_t> bytes) {
  if (bytes.size() < 3 || bytes.size() > kMaxCatalogBytes) return std::nullopt;

  size_t pos = 0;
  const uint8_t version = bytes[pos++];
  if (version != kCatalogVersion) return std::nullopt;

  const uint8_t flags = bytes[pos++];
  if ((flags & ~kFlagRandomSelectAccessories) != 0u) return std::nullopt;

  const uint8_t char_count = bytes[pos++];
  if (char_count > kCharCount) return std::nullopt;

  Catalog out;
  out.random_select_accessories = (flags & kFlagRandomSelectAccessories) != 0u;
  int prev_char = -1;
  for (uint8_t g = 0; g < char_count; ++g) {
    if (bytes.size() - pos < 2) return std::nullopt;
    const uint8_t char_id = bytes[pos++];
    const uint8_t entry_count = bytes[pos++];
    if (char_id >= kCharCount || int(char_id) <= prev_char || entry_count == 0) return std::nullopt;
    prev_char = int(char_id);

    std::array<bool, 255> used_costumes{};
    std::array<bool, 255> used_models{};
    for (uint8_t i = 0; i < entry_count; ++i) {
      if (bytes.size() - pos < 5) return std::nullopt;
      const uint8_t packed_kind = bytes[pos++];
      const uint8_t raw_kind = packed_kind & 0x03u;
      const uint8_t raw_cat = uint8_t((packed_kind >> 2) & 0x03u);
      const uint8_t default_row = uint8_t((packed_kind >> 4) & 0x0Fu);
      if (raw_kind > 2) return std::nullopt;
      if (raw_kind == 0 && raw_cat != 0) return std::nullopt;

      CatalogEntry e;
      e.character = char_id;
      e.kind = static_cast<EntryKind>(raw_kind);
      e.category = static_cast<EntryCategory>(raw_cat);
      e.default_row = default_row;
      e.costume_index = bytes[pos++];
      e.first_model = bytes[pos++];
      e.underwear = bytes[pos++];
      e.rows = bytes[pos++];

      if (e.kind == EntryKind::kRetailAddition) {
        if (bytes.size() - pos < 1) return std::nullopt;
        e.retail_model = bytes[pos++];
      } else {
        if (bytes.size() - pos < 20) return std::nullopt;
        std::copy_n(bytes.begin() + std::ptrdiff_t(pos), 20, e.identity.begin());
        pos += 20;
      }

      if (!ValidateEntry(e)) return std::nullopt;
      if (used_costumes[e.costume_index]) return std::nullopt;
      used_costumes[e.costume_index] = true;

      const uint32_t span = uint32_t(e.underwear) * uint32_t(e.rows);
      for (uint32_t m = e.first_model; m < uint32_t(e.first_model) + span; ++m) {
        if (used_models[m]) return std::nullopt;
        used_models[m] = true;
      }

      out.entries.push_back(e);
    }
  }

  if (pos != bytes.size()) return std::nullopt;
  return out;
}

LocalIndex BuildLocalIndex(const Catalog& local_cat, const LocalStartupFacts& facts) {
  LocalIndex idx;
  idx.catalog = local_cat;
  idx.facts = facts;
  for (const CatalogEntry& e : local_cat.entries) {
    if (e.character >= kCharCount) continue;
    if (e.kind == EntryKind::kCustomAppended || e.kind == EntryKind::kCustomReplaced) {
      if (e.underwear < 1 || e.rows < 1) continue;
      if (uint32_t(e.first_model) + uint32_t(e.underwear) * uint32_t(e.rows) > 255u) continue;
      const uint8_t default_row = e.default_row < e.rows ? e.default_row : uint8_t(0);
      idx.by_identity[e.character].try_emplace(e.identity,
                                               LocalCustomTarget{e.first_model, e.underwear, e.rows, default_row});
    }
  }
  return idx;
}

PeerLookup FindByModel(const Catalog& peer_cat, uint8_t character, uint8_t sender_model) {
  if (character >= kCharCount || sender_model == 255) return {};
  for (const CatalogEntry& e : peer_cat.entries) {
    if (e.character != character) continue;
    const uint32_t span = uint32_t(e.underwear) * uint32_t(e.rows);
    if (span == 0) continue;
    if (uint32_t(sender_model) >= uint32_t(e.first_model) &&
        uint32_t(sender_model) < uint32_t(e.first_model) + span) {
      return {&e, uint8_t(sender_model - e.first_model)};
    }
  }
  return {};
}

const CatalogEntry* FindByCostume(const Catalog& peer_cat, uint8_t character, uint8_t sender_costume) {
  if (character >= kCharCount || sender_costume == 255) return nullptr;
  for (const CatalogEntry& e : peer_cat.entries) {
    if (e.character == character && e.costume_index == sender_costume) return &e;
  }
  return nullptr;
}

ResolvedPick ResolveRemoteModel(const LocalIndex& local, const Catalog* peer_cat, uint8_t character,
                                uint8_t sender_model) {
  if (character >= kCharCount || sender_model == 255) return {sender_model, false, false};
  if (peer_cat != nullptr) {
    const PeerLookup hit = FindByModel(*peer_cat, character, sender_model);
    if (hit.entry != nullptr) {
      return ResolveEntry(local, character, *hit.entry, hit.variant);
    }
  }
  const uint32_t records = local.facts.image_records[character];
  if (records != 0 && uint32_t(sender_model) < records) {
    return {sender_model, false, false};
  }
  return {local.facts.retail_first_model[character], true, true};
}

std::optional<ResolvedPick> ResolveRemoteCostume(const LocalIndex& local, const Catalog* peer_cat, uint8_t character,
                                                 uint8_t sender_costume, uint8_t variant) {
  if (character >= kCharCount || sender_costume == 255) return std::nullopt;
  if (peer_cat != nullptr) {
    const CatalogEntry* entry = FindByCostume(*peer_cat, character, sender_costume);
    if (entry != nullptr) {
      return ResolveEntry(local, character, *entry, variant);
    }
  }
  if (sender_costume >= local.facts.retail_max[character]) {
    return ResolvedPick{local.facts.retail_first_model[character], true, true};
  }
  // Remote peer picked a vanilla retail slot that THIS PC overwrote with kCustomReplaced: bypass the locally mutated
  // guest list table and return the unmodified image retail model directly (is_non_retail = false).
  if (const CatalogEntry* local_entry = FindByCostume(local.catalog, character, sender_costume);
      local_entry != nullptr && local_entry->kind == EntryKind::kCustomReplaced &&
      sender_costume < kMaxRetailCostumes) {
    const uint8_t retail_model = local.facts.retail_models[character][sender_costume];
    if (retail_model != 255u) {
      return ResolvedPick{retail_model, false, false};
    }
  }
  return std::nullopt;
}

uint8_t TotalCountFor(const Catalog* cat, uint8_t character, uint8_t retail_max) {
  if (cat == nullptr || character >= kCharCount) return retail_max;
  uint32_t added = 0;
  uint32_t highest = retail_max;
  for (const CatalogEntry& e : cat->entries) {
    if (e.character != character) continue;
    if (e.kind == EntryKind::kRetailAddition || e.kind == EntryKind::kCustomAppended) {
      ++added;
      if (e.costume_index < 255) {
        highest = std::max<uint32_t>(highest, uint32_t(e.costume_index) + 1u);
      }
    }
  }
  const uint32_t total = std::max<uint32_t>(uint32_t(retail_max) + added, highest);
  return uint8_t(std::min<uint32_t>(total, 255u));
}

bool HasAnyOutfits(const Catalog& cat) {
  for (const CatalogEntry& e : cat.entries) {
    if (e.rows > 1 || e.underwear > 1) return true;
  }
  return false;
}

bool HasAnyMultiCategory(const Catalog& cat, std::span<const uint8_t> retail_max) {
  for (uint8_t c = 0; c < kCharCount; ++c) {
    const uint8_t rmax = c < retail_max.size() ? retail_max[c] : uint8_t(0);
    const uint8_t total = TotalCountFor(&cat, c, rmax);
    if (total <= 1u) continue;
    // Map slot -> category index: 0=DOA4, 1=DOA2U, 2=DOA3, 3=DOAX2, 4=CUSTOM.
    std::array<uint8_t, 255> slot_cat{};
    for (const CatalogEntry& e : cat.entries) {
      if (e.character != c || e.costume_index >= total) continue;
      if (e.kind == EntryKind::kRetailAddition) {
        slot_cat[e.costume_index] = 0u;
      } else {
        slot_cat[e.costume_index] = uint8_t(1u + static_cast<uint8_t>(e.category));
      }
    }
    uint8_t seen_mask = 0u;
    int distinct = 0;
    for (uint8_t i = 0; i < total; ++i) {
      const uint8_t bit = uint8_t(1u << slot_cat[i]);
      if ((seen_mask & bit) == 0u) {
        seen_mask |= bit;
        if (++distinct >= 2) return true;
      }
    }
  }
  return false;
}

bool MatchNeedsCustomSync(std::span<const ResolvedPick> active_fighters) {
  for (const ResolvedPick& pick : active_fighters) {
    if (pick.is_non_retail) return true;
  }
  return false;
}

}  // namespace doa4::rpo::catalog
