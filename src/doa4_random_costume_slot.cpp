// Pure per-character RANDOM costume slot & variant policy module. See doa4_random_costume_slot.h.

#include "doa4_random_costume_slot.h"

#include <algorithm>
#include <string_view>

#include "doa4_random_costume.h"

namespace doa4::random_costume_slot {

namespace {

inline constexpr int kCharCount = 25;

// The nine return addresses of sub_82525200's calls to sub_82525848 (recomp.19.cpp:35861-36142):
// A (r5=0), X (r5=1), Lei Fang Y+held (r5=8,9,4,5,6,7), and Y (r5=2) / Start (r5=3).
inline constexpr std::array<uint32_t, 9> kConfirmSites{
    0x8252533Cu, 0x82525370u, 0x825253D0u, 0x82525410u, 0x82525440u,
    0x82525474u, 0x825254A8u, 0x825254D8u, 0x8252550Cu,
};

std::array<std::vector<std::pair<int, PartsPolicy>>, kCharCount> g_local_policies;

bool IsConfirmSite(uint32_t lr) {
  return std::find(kConfirmSites.begin(), kConfirmSites.end(), lr) != kConfirmSites.end();
}

char AsciiLower(char c) {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

std::string_view Basename(std::string_view path) {
  const size_t slash = path.find_last_of("/\\");
  return slash == std::string_view::npos ? path : path.substr(slash + 1);
}

bool StartsWithLabelDashCaseInsensitive(std::string_view filename, std::string_view label) {
  if (label.empty() || filename.size() <= label.size()) return false;
  for (size_t i = 0; i < label.size(); ++i) {
    if (AsciiLower(filename[i]) != AsciiLower(label[i])) return false;
  }
  return filename[label.size()] == '-';
}

template <size_t N>
RetailHairstyles FilterVariants(const std::array<uint8_t, N>& candidates, uint8_t var_count) {
  RetailHairstyles out;
  for (uint8_t v : candidates) {
    if (v < var_count && out.count < out.variants.size()) {
      out.variants[out.count++] = v;
    }
  }
  if (out.count == 0) {
    out.variants[0] = 0;
    out.count = 1;
  }
  return out;
}

}  // namespace

uint32_t ListCountWithRandom(uint32_t actual_count) {
  if (actual_count == 0) return 0;
  return std::min(actual_count, kMaxRealCostumes) + 1u;
}

uint32_t ActualCountFromList(uint32_t list_count) {
  return list_count >= 2u ? list_count - 1u : list_count;
}

bool IsRandomCursor(uint32_t costume, uint32_t list_count) {
  return list_count >= 2u && costume == list_count - 1u;
}

uint8_t UnderwearButtonFromConfirm(uint32_t lr, int r5) {
  if (r5 >= 0 && r5 <= 3) return static_cast<uint8_t>(r5);
  if (r5 >= 4 && r5 <= 9 && IsConfirmSite(lr)) return 2u;
  return 0u;
}

PartsPolicy PolicyFromOutfit(const library::Outfit& outfit) {
  const uint8_t u = static_cast<uint8_t>(std::clamp(outfit.underwear, 1, library::kMaxUnderwear));
  if (outfit.parts.size() <= 1) {
    return PartsPolicy{PartsKind::kNone, 1, u, 0};
  }
  const uint8_t rows = static_cast<uint8_t>(std::min<size_t>(outfit.parts.size(), 255));
  if (outfit.character == library::kLeon) {
    for (size_t i = 0; i < rows; ++i) {
      const library::PartRef& p = outfit.parts[i];
      if (p.kind == library::PartRef::Kind::kPart &&
          StartsWithLabelDashCaseInsensitive(Basename(p.files.tpr.name), outfit.label)) {
        return PartsPolicy{PartsKind::kAccessory, rows, u, static_cast<uint8_t>(i)};
      }
    }
    uint8_t none_row = 0;
    for (size_t i = 0; i < rows; ++i) {
      if (outfit.parts[i].kind == library::PartRef::Kind::kNone) {
        none_row = static_cast<uint8_t>(i);
        break;
      }
    }
    return PartsPolicy{PartsKind::kAccessory, rows, u, none_row};
  }
  return PartsPolicy{PartsKind::kHairstyle, rows, u, 0};
}

PartsPolicy PolicyFromRemoteCatalogEntry(uint8_t character, uint8_t underwear, uint8_t rows, uint8_t default_row) {
  const uint8_t u = underwear >= 1 ? underwear : uint8_t(1);
  if (rows <= 1) {
    return PartsPolicy{PartsKind::kNone, 1, u, 0};
  }
  if (character == static_cast<uint8_t>(library::kLeon)) {
    return PartsPolicy{PartsKind::kAccessory, rows, u, default_row < rows ? default_row : uint8_t(0)};
  }
  return PartsPolicy{PartsKind::kHairstyle, rows, u, 0};
}

void SetLocalPolicies(int character, std::vector<std::pair<int, PartsPolicy>> by_first_model) {
  if (character < 0 || character >= kCharCount) return;
  g_local_policies[size_t(character)] = std::move(by_first_model);
}

void ClearLocalPolicies() {
  for (auto& entries : g_local_policies) entries.clear();
}

std::optional<PartsPolicy> LocalPolicyOf(int character, int first_model) {
  if (character < 0 || character >= kCharCount) return std::nullopt;
  for (const auto& [model, policy] : g_local_policies[size_t(character)]) {
    if (model == first_model) return policy;
  }
  return std::nullopt;
}

RetailHairstyles RetailHairstyleVariants(uint8_t character, uint8_t costume, uint8_t var_count) {
  RetailHairstyles single;
  single.variants[0] = 0;
  single.count = 1;
  if (var_count <= 1) return single;

  // Verified against retail DOA4 default.xex kCostumeTablesRange / kCostumeRecordsRange / chrthree.afs:
  // Only 4 characters have var[c][cos] > 1 in retail DOA4:
  // - Kasumi (5), cos 0..6 (var=4): 4 distinct hair head parts (kasAA/kasCA/kasDA/kasBA) on identical bodies.
  // - Lei Fang (12), cos 0..6 (var=10):
  //   - cos 0, 1, 3, 4: 9 distinct hair/ribbon looks {0, 1, 2, 4, 5, 6, 7, 8, 9} (v=3 duplicates v=0).
  //   - cos 2, 5, 6: 2 distinct hairstyles {0, 1} (v=3 duplicates v=0; v=2, 4..9 duplicate v=1).
  // - Lisa (15), cos 0..4 (var=4): La Mariposa masks / glasses toggle (NOT hairstyle) -> {0}.
  // - Hitomi (21), cos 7 (var=4): kor07/kor06 body + glasses/accessory toggle with identical korAA.tpr -> {0}.
  if (character == 5 && costume < 7) {
    static constexpr std::array<uint8_t, 4> kKasumi{0, 1, 2, 3};
    return FilterVariants(kKasumi, var_count);
  }
  if (character == 12 && costume < 7) {
    if (costume == 0 || costume == 1 || costume == 3 || costume == 4) {
      static constexpr std::array<uint8_t, 9> kLeiFull{0, 1, 2, 4, 5, 6, 7, 8, 9};
      return FilterVariants(kLeiFull, var_count);
    }
    static constexpr std::array<uint8_t, 2> kLeiTwo{0, 1};
    return FilterVariants(kLeiTwo, var_count);
  }
  return single;
}

RollResult RollRandomCostumeAndVariant(const RollInput& in, const std::function<CostumeMeta(uint8_t)>& lookup_meta,
                                       const std::function<uint32_t()>& draw31) {
  if (in.actual_count == 0) return RollResult{0, 0};
  const uint32_t pool = std::min(in.actual_count, kMaxRealCostumes);

  uint8_t costume = static_cast<uint8_t>(random_costume::UniformBelow(pool, draw31));
  if (in.avoid_costume && *in.avoid_costume == costume && pool > 1) {
    costume = static_cast<uint8_t>((uint32_t(costume) + 1u) % pool);
  }

  const CostumeMeta meta = lookup_meta ? lookup_meta(costume) : CostumeMeta{};
  uint8_t variant = 0;

  if (meta.doa2u.has_value()) {
    const PartsPolicy& p = *meta.doa2u;
    const uint8_t u_count = p.underwear >= 1 ? p.underwear : uint8_t(1);
    const uint8_t r_count = p.rows >= 1 ? p.rows : uint8_t(1);
    const uint8_t u = in.underwear_button < u_count ? in.underwear_button : uint8_t(0);
    uint8_t row = 0;
    if (r_count > 1 && p.kind == PartsKind::kHairstyle) {
      row = static_cast<uint8_t>(random_costume::UniformBelow(r_count, draw31));
    } else {
      row = p.default_row < r_count ? p.default_row : uint8_t(0);
    }
    variant = static_cast<uint8_t>(uint32_t(row) * uint32_t(u_count) + uint32_t(u));
  } else if (costume < in.retail_max) {
    const RetailHairstyles hs = RetailHairstyleVariants(in.character, costume, meta.retail_var_count);
    if (hs.count > 1) {
      const uint32_t pick = random_costume::UniformBelow(hs.count, draw31);
      variant = hs.variants[pick];
    }
  }

  return RollResult{costume, variant};
}

}  // namespace doa4::random_costume_slot
