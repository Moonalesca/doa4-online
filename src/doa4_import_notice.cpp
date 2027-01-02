// Start-up outdated imported costumes/stages notice. See doa4_import_notice.h.

#include "doa4_import_notice.h"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <system_error>
#include <vector>

namespace doa4::import_notice {

namespace {

constexpr size_t kMaxHeaderReadBytes = 4096;

bool IsAsciiSpace(char c) { return c == ' ' || c == '\t'; }

std::string_view TrimAscii(std::string_view s) {
  while (!s.empty() && IsAsciiSpace(s.front())) s.remove_prefix(1);
  while (!s.empty() && IsAsciiSpace(s.back())) s.remove_suffix(1);
  return s;
}

std::vector<std::string_view> SplitWords(std::string_view line) {
  std::vector<std::string_view> out;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && IsAsciiSpace(line[i])) ++i;
    const size_t start = i;
    while (i < line.size() && !IsAsciiSpace(line[i])) ++i;
    if (i > start) out.push_back(line.substr(start, i - start));
  }
  return out;
}

bool IsConverterWord(std::string_view s) {
  if (s.empty() || s.size() > 32) return false;
  for (unsigned char c : s) {
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
                    c == '.' || c == '_' || c == '-';
    if (!ok) return false;
  }
  return true;
}

}  // namespace

bool EnabledAtStart(bool enabled, bool session_relaunch, bool lobby, bool vanilla) {
  return enabled && !session_relaunch && lobby && !vanilla;
}

Outdated Evaluate(const Inputs& in) {
  Outdated out;
  if (in.check_doax2 && !in.suits_waiting && !in.expected_doax2_converter.empty()) {
    if (!in.suits_converter.empty() && in.suits_converter != in.expected_doax2_converter) {
      out.doax2_suits = true;
    }
    if (!in.accessories_converter.empty() && in.accessories_converter != in.expected_doax2_converter) {
      out.doax2_accessories = true;
    }
  }
  if (in.check_doa2u_and_doa3) {
    out.doa2u_costumes = in.doa2u_costumes_outdated;
    out.doa2u_stages = in.doa2u_stages_outdated;
    out.doa3_costumes = in.doa3_costumes_outdated;
  }
  return out;
}

std::string DisplayText(const Outdated& outdated) {
  if (!outdated.Any()) return {};
  std::vector<std::string_view> items;
  items.reserve(3);
  if (outdated.doax2_suits) {
    items.push_back("DOAX2 swimsuits");
  } else if (outdated.doax2_accessories) {
    items.push_back("DOAX2 accessories");
  }
  if (outdated.doa2u_costumes && outdated.doa2u_stages) {
    items.push_back("DOA2U costumes & stages");
  } else if (outdated.doa2u_costumes) {
    items.push_back("DOA2U costumes");
  } else if (outdated.doa2u_stages) {
    items.push_back("DOA2U stages");
  }
  if (outdated.doa3_costumes) {
    items.push_back("DOA3 costumes");
  }
  std::string out = "Re-import available: ";
  for (size_t i = 0; i < items.size(); ++i) {
    if (i > 0) out += ", ";
    out.append(items[i].data(), items[i].size());
  }
  return out;
}

std::string ReadAccessoriesConverter(const std::filesystem::path& user_data) {
  if (user_data.empty()) return {};
  const std::filesystem::path manifest = user_data / "doax2_accessories" / "manifest.txt";
  std::error_code ec;
  if (!std::filesystem::is_regular_file(manifest, ec) || ec) return {};
  std::ifstream in(manifest, std::ios::binary);
  if (!in) return {};
  std::string text(kMaxHeaderReadBytes + 1, '\0');
  in.read(text.data(), static_cast<std::streamsize>(text.size()));
  const std::streamsize got = in.gcount();
  if (got <= 0) return {};
  const bool truncated = static_cast<size_t>(got) > kMaxHeaderReadBytes;
  text.resize(truncated ? kMaxHeaderReadBytes : static_cast<size_t>(got));

  std::string_view view(text);
  if (view.size() >= 3 && static_cast<uint8_t>(view[0]) == 0xEF && static_cast<uint8_t>(view[1]) == 0xBB &&
      static_cast<uint8_t>(view[2]) == 0xBF) {
    view.remove_prefix(3);
  }

  bool saw_header = false;
  while (!view.empty()) {
    const size_t nl = view.find('\n');
    if (nl == std::string_view::npos && truncated) return {};  // refuse a torn final line straddling the read cap
    std::string_view line = (nl == std::string_view::npos) ? view : view.substr(0, nl);
    view.remove_prefix((nl == std::string_view::npos) ? view.size() : nl + 1);
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    const std::vector<std::string_view> words = SplitWords(line);
    if (words.empty() || words[0][0] == '#') continue;
    if (!saw_header) {
      if (words.size() != 2 || words[0] != "doax2-accessories" || words[1] != "1") return {};
      saw_header = true;
      continue;
    }
    if (words[0] == "converter" && words.size() == 2 && IsConverterWord(words[1])) {
      return std::string(words[1]);
    }
    return {};
  }
  return {};
}

std::optional<Outdated> ParseTestOverride(std::string_view value) {
  value = TrimAscii(value);
  if (value.empty()) return std::nullopt;
  Outdated out;
  bool saw_none = false;
  size_t count = 0;
  while (true) {
    const size_t comma = value.find(',');
    const std::string_view tok = TrimAscii((comma == std::string_view::npos) ? value : value.substr(0, comma));
    if (tok.empty()) return std::nullopt;
    ++count;
    if (tok == "none") {
      saw_none = true;
    } else if (tok == "all") {
      out.doax2_suits = true;
      out.doa2u_costumes = true;
      out.doa2u_stages = true;
      out.doa3_costumes = true;
    } else if (tok == "doax2" || tok == "doax2_suits") {
      out.doax2_suits = true;
    } else if (tok == "doax2_acc" || tok == "doax2_accessories") {
      out.doax2_accessories = true;
    } else if (tok == "doa2u_costumes") {
      out.doa2u_costumes = true;
    } else if (tok == "doa2u_stages") {
      out.doa2u_stages = true;
    } else if (tok == "doa3" || tok == "doa3_costumes") {
      out.doa3_costumes = true;
    } else {
      return std::nullopt;
    }
    if (comma == std::string_view::npos) break;
    value.remove_prefix(comma + 1);
  }
  if (saw_none && count > 1) return std::nullopt;
  return out;
}

}  // namespace doa4::import_notice
