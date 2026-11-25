// The costume library. See doa4_library.h.

#include "doa4_library.h"

#include <algorithm>
#include <charconv>
#include <iterator>
#include <string_view>

#include "doa4_costumes.h"
#include "doa4_gamefiles.h"
#include "doa4_suits.h"

namespace doa4::library {

namespace {

constexpr std::string_view kIdentityPrefix = "doa4-costume 1\n";

int LowerHexDigit(char ch) {
  if (ch >= '0' && ch <= '9') return ch - '0';
  if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
  return -1;
}

// The 20 raw bytes of a 40-digit lower-case hex SHA-1; false for any other text.
bool RawSha1(const std::string& hex, std::vector<uint8_t>* out) {
  if (hex.size() != 40) return false;
  for (size_t i = 0; i < 40; i += 2) {
    const int high = LowerHexDigit(hex[i]);
    const int low = LowerHexDigit(hex[i + 1]);
    if (high < 0 || low < 0) return false;
    out->push_back(uint8_t(high << 4 | low));
  }
  return true;
}

uint16_t Be16(const GuestBytes& guest, uint32_t address) {
  return uint16_t(guest.Read(address) << 8 | guest.Read(address + 1));
}

constexpr std::string_view kLegacyFolder = "doax2_suits";
constexpr uint64_t kCharacters = 25;  // D4: char 0-24

std::vector<std::string_view> Words(std::string_view line) {
  std::vector<std::string_view> out;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) ++i;
    const size_t start = i;
    while (i < line.size() && line[i] != ' ' && line[i] != '\t') ++i;
    if (i > start) out.push_back(line.substr(start, i - start));
  }
  return out;
}

// Plain decimal digits with a value in [0, max].
bool Number(std::string_view text, uint64_t max, uint64_t* out) {
  if (text.empty() || text.size() > 20) return false;
  for (char c : text) {
    if (c < '0' || c > '9') return false;
  }
  uint64_t value = 0;
  const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
  if (ec != std::errc() || end != text.data() + text.size() || value > max) return false;
  *out = value;
  return true;
}

bool Sha1Text(std::string_view text) {
  if (text.size() != 40) return false;
  for (char c : text) {
    if (LowerHexDigit(c) < 0) return false;
  }
  return true;
}

// D4's label: 1-32 of [A-Za-z0-9._-].
bool LabelText(std::string_view text) {
  if (text.empty() || text.size() > 32) return false;
  for (char c : text) {
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' ||
                    c == '_' || c == '-';
    if (!ok) return false;
  }
  return true;
}

std::string At(size_t line, const std::string& what) { return "line " + std::to_string(line) + ": " + what; }

std::string Quoted(std::string_view word) { return "'" + std::string(word) + "'"; }

}  // namespace

std::array<uint8_t, 20> Identity(const Costume& c) {
  std::vector<uint8_t> bytes(kIdentityPrefix.begin(), kIdentityPrefix.end());
  bytes.push_back(c.character);
  bytes.push_back(c.head);
  const File* files[] = {&c.body_tpr, c.body_cat ? &*c.body_cat : nullptr, c.part_tpr ? &*c.part_tpr : nullptr,
                         c.part_cat ? &*c.part_cat : nullptr};
  for (const File* file : files) {
    if (file && !RawSha1(file->sha1, &bytes)) return {};
  }
  const std::string digest = gamefiles::Sha1Hex(bytes.data(), bytes.size());
  std::vector<uint8_t> raw;
  std::array<uint8_t, 20> out{};
  if (!RawSha1(digest, &raw)) return out;
  std::copy(raw.begin(), raw.end(), out.begin());
  return out;
}

std::vector<HeadPair> RetailHeads(const GuestBytes& guest, uint32_t character,
                                  const std::function<bool(uint32_t file)>& is_placeholder) {
  std::vector<HeadPair> heads;
  const uint32_t count = costumes::RecordCount(guest, character);
  if (count == 0) return heads;
  const uint32_t block = guest.ReadBe32(costumes::kModelTable + 8 * character + 4);
  for (uint32_t m = 0; m < count; ++m) {
    const uint32_t record = block + 8 * m;
    const HeadPair pair{Be16(guest, record + 4), Be16(guest, record + 6)};
    if (pair == HeadPair(0xFFFF, 0xFFFF)) continue;
    if (is_placeholder && is_placeholder(Be16(guest, record))) continue;
    if (std::find(heads.begin(), heads.end(), pair) == heads.end()) heads.push_back(pair);
  }
  return heads;
}

ParseResult ParseLibraryManifest(std::string_view text) {
  if (text.size() >= 3 && uint8_t(text[0]) == 0xEF && uint8_t(text[1]) == 0xBB && uint8_t(text[2]) == 0xBF) {
    text.remove_prefix(3);
  }
  const auto fail = [](const std::string& why) {
    ParseResult failed;
    failed.error = why;
    return failed;
  };
  ParseResult result;
  bool header = false;
  size_t line_no = 0;
  while (!text.empty()) {
    const size_t nl = text.find('\n');
    std::string_view line = text.substr(0, nl);
    text.remove_prefix(nl == std::string_view::npos ? text.size() : nl + 1);
    ++line_no;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    const std::vector<std::string_view> w = Words(line);
    if (w.empty() || w[0][0] == '#') continue;
    if (!header) {
      if (w.size() != 2 || w[0] != "doa4-costumes" || w[1] != "1") {
        return fail(At(line_no, "not a doa4-costumes 1 manifest"));
      }
      header = true;
      continue;
    }
    if (w[0] != "costume") return fail(At(line_no, "unknown line " + Quoted(w[0])));
    if (w.size() != 10 && w.size() != 16) {
      return fail(At(line_no, "a costume line has 10 or 16 words, this one has " + std::to_string(w.size())));
    }
    Costume c;
    uint64_t v = 0;
    if (!Number(w[1], kCharacters - 1, &v)) return fail(At(line_no, "bad character " + Quoted(w[1])));
    c.character = uint8_t(v);
    if (w[2] == "own") {
      c.head = kOwnHead;
    } else if (Number(w[2], kOwnHead - 1, &v)) {
      c.head = uint8_t(v);
    } else {
      return fail(At(line_no, "bad head " + Quoted(w[2])));
    }
    const size_t words = c.head == kOwnHead ? 16 : 10;
    if (w.size() != words) {
      return fail(At(line_no, "a costume with head " + std::string(w[2]) + " has " + std::to_string(words) +
                                  " words, this one has " + std::to_string(w.size())));
    }
    if (!LabelText(w[3])) return fail(At(line_no, "bad label " + Quoted(w[3])));
    c.label = std::string(w[3]);
    File files[4];
    for (size_t k = 0; 4 + 3 * k < words; ++k) {
      const size_t at = 4 + 3 * k;
      if (!suits::SafeFileName(w[at])) return fail(At(line_no, "bad file name " + Quoted(w[at])));
      if (!Number(w[at + 1], UINT64_MAX, &v)) return fail(At(line_no, "bad size " + Quoted(w[at + 1])));
      if (!Sha1Text(w[at + 2])) return fail(At(line_no, "bad sha1 " + Quoted(w[at + 2])));
      files[k] = File{std::string(w[at]), v, std::string(w[at + 2])};
    }
    c.body_tpr = files[0];
    c.body_cat = files[1];
    if (c.head == kOwnHead) {
      c.part_tpr = files[2];
      c.part_cat = files[3];
    }
    result.costumes.push_back(std::move(c));
  }
  if (!header) return fail("empty manifest");
  return result;
}

ParseResult FromSuitsManifest(const suits::Manifest& m, const std::function<std::vector<HeadPair>(uint32_t)>& heads) {
  ParseResult result;
  for (const suits::Suit& s : m.suits) {
    Costume c;
    c.character = s.character;
    c.label = s.Label();
    c.source = std::string(kLegacyFolder);
    c.body_tpr = File{s.tpr.name, s.tpr.size, s.tpr.sha1};
    c.body_cat = File{s.cat.name, s.cat.size, s.cat.sha1};
    const std::vector<HeadPair> list = heads(s.character);
    if (s.part_tpr == suits::kNoPart && s.part_cat == suits::kNoPart) {
      if (!list.empty()) {
        return ParseResult{{}, c.label + ": names no head part, but she has " + std::to_string(list.size())};
      }
      c.head = 0;
    } else {
      const auto it = std::find(list.begin(), list.end(), HeadPair(s.part_tpr, s.part_cat));
      if (it == list.end() || it - list.begin() >= kOwnHead) {
        return ParseResult{{}, c.label + ": not one of her head parts"};
      }
      c.head = uint8_t(it - list.begin());
    }
    result.costumes.push_back(std::move(c));
  }
  return result;
}

namespace {

// C18: 22 and 23 share one BSS byte as their costume list.
std::string CheckCharacter(uint32_t character) {
  if (character == 22 || character == 23) return "character " + std::to_string(character) + " takes no costumes";
  return {};
}

}  // namespace

// A source folder's name as UTF-8 text, by a conversion that cannot fail or throw (path::u8string can throw on Windows
// for a name holding an unpaired UTF-16 surrogate, which NTFS allows). Windows: the UTF-16 name converted here, each
// unpaired surrogate becoming '?'. Elsewhere: the name's bytes as they are. Then each byte below 0x20 and 0x7F becomes
// '?', so a skip line carries no control byte. '?' is not a suits::SafeFileName character, so a name that needed any
// replacement is never a safe one.
std::string SourceName(const std::filesystem::path& name) {
  std::string out;
#if defined(_WIN32)
  const std::wstring& w = name.native();
  for (size_t i = 0; i < w.size(); ++i) {
    uint32_t c = uint16_t(w[i]);
    if (c >= 0xD800 && c <= 0xDBFF && i + 1 < w.size() && uint16_t(w[i + 1]) >= 0xDC00 && uint16_t(w[i + 1]) <= 0xDFFF) {
      c = 0x10000 + ((c - 0xD800) << 10) + (uint16_t(w[i + 1]) - 0xDC00);
      ++i;
    } else if (c >= 0xD800 && c <= 0xDFFF) {
      out += '?';
      continue;
    }
    if (c < 0x80) {
      out += char(c);
    } else if (c < 0x800) {
      out += char(0xC0 | c >> 6);
      out += char(0x80 | (c & 0x3F));
    } else if (c < 0x10000) {
      out += char(0xE0 | c >> 12);
      out += char(0x80 | (c >> 6 & 0x3F));
      out += char(0x80 | (c & 0x3F));
    } else {
      out += char(0xF0 | c >> 18);
      out += char(0x80 | (c >> 12 & 0x3F));
      out += char(0x80 | (c >> 6 & 0x3F));
      out += char(0x80 | (c & 0x3F));
    }
  }
#else
  out = name.native();
#endif
  for (char& ch : out) {
    if (uint8_t(ch) < 0x20 || uint8_t(ch) == 0x7F) ch = '?';
  }
  return out;
}

namespace {

// A source folder's manifest.txt as text; false with *why set when there is none or it cannot be read.
bool ReadManifest(const std::filesystem::path& folder, std::string* text, std::string* why) {
  const std::filesystem::path path = folder / "manifest.txt";
  std::error_code ec;
  if (std::filesystem::status(path, ec).type() == std::filesystem::file_type::not_found) {
    *why = "no manifest.txt";
    return false;
  }
  const uint64_t size = std::filesystem::file_size(path, ec);
  if (!ec && size > suits::kManifestLimit) {
    *why = "manifest.txt is over 1 MiB";
    return false;
  }
  if (!suits::ReadSmallFile(path, suits::kManifestLimit, text)) {
    *why = "manifest.txt is unreadable";
    return false;
  }
  return true;
}

// C45's checks in their order; "" and *out filled (identity set, files held) when every one passes.
std::string CheckCostume(const std::filesystem::path& folder, const Costume& costume,
                         const std::function<std::vector<HeadPair>(uint32_t)>& heads, Checked* out) {
  std::string why = CheckCharacter(costume.character);
  if (!why.empty()) return why;
  if (costume.head != kOwnHead) {
    const size_t count = heads(costume.character).size();
    if (costume.head >= count && !(costume.head == 0 && count == 0)) {
      return "head " + std::to_string(costume.head) + " is not one of her " + std::to_string(count) + " head parts";
    }
  }
  const File* files[4] = {&costume.body_tpr, costume.body_cat ? &*costume.body_cat : nullptr,
                          costume.part_tpr ? &*costume.part_tpr : nullptr,
                          costume.part_cat ? &*costume.part_cat : nullptr};
  for (const File* f : files) {
    if (f && f->size >= afs::kEntryLimit) return f->name + " is above " + std::to_string(afs::kEntryLimit - 1) + " bytes";
  }
  std::shared_ptr<const afs::Source>* held[4] = {&out->body_tpr, &out->body_cat, &out->part_tpr, &out->part_cat};
  for (size_t i = 0; i < 4; ++i) {
    const File* f = files[i];
    if (!f) continue;
    std::shared_ptr<const afs::Source> source = suits::OpenChecked(folder, suits::SuitFile{f->name, f->size, f->sha1}, &why);
    if (!source) return why;
    if (source->size() < suits::kPlaceholderSize) {
      return f->name + " is shorter than " + std::to_string(suits::kPlaceholderSize) + " bytes";
    }
    if (source->size() == suits::kPlaceholderSize) {
      // Refused also when the bytes cannot be read back: then they are not shown to be anything else.
      uint8_t bytes[suits::kPlaceholderSize];
      const bool read = source->Read(0, bytes, sizeof bytes);
      if (!read || std::all_of(std::begin(bytes), std::end(bytes), [](uint8_t b) { return b == suits::kPlaceholderByte; })) {
        return f->name + " is an empty slot's bytes";
      }
    }
    *held[i] = std::move(source);
  }
  out->costume = costume;
  out->costume.identity = Identity(costume);
  if (out->costume.identity == std::array<uint8_t, 20>{}) return "its identity could not be computed";
  return {};
}

}  // namespace

Loaded Load(const std::filesystem::path& user_data, const std::function<std::vector<HeadPair>(uint32_t)>& heads) {
  Loaded loaded;
  const auto check = [&](const std::filesystem::path& folder, const Costume& costume) {
    Checked checked;
    const std::string why = CheckCostume(folder, costume, heads, &checked);
    if (why.empty()) {
      loaded.costumes.push_back(std::move(checked));
    } else {
      loaded.skipped.push_back(costume.source + "/" + costume.label + ": " + why);
    }
  };
  std::error_code ec;

  // The legacy folder: its suits one by one, so a suit the mapping refuses leaves the others.
  const std::string legacy_name(kLegacyFolder);
  const std::filesystem::path legacy = user_data / legacy_name;
  if (std::filesystem::is_directory(legacy, ec)) {
    std::string text, why;
    if (ReadManifest(legacy, &text, &why)) {
      const suits::ParseResult parsed = suits::ParseManifest(text);
      if (!parsed.manifest) why = parsed.error;
      const std::vector<suits::Suit> none;
      for (const suits::Suit& s : parsed.manifest ? parsed.manifest->suits : none) {
        const std::string character = CheckCharacter(s.character);  // C45: the character before the head
        if (!character.empty()) {
          loaded.skipped.push_back(legacy_name + "/" + s.Label() + ": " + character);
          continue;
        }
        const ParseResult one = FromSuitsManifest(suits::Manifest{parsed.manifest->converter, {s}}, heads);
        if (!one.error.empty()) {
          loaded.skipped.push_back(legacy_name + "/" + one.error);
          continue;
        }
        check(legacy, one.costumes[0]);
      }
    }
    if (!why.empty()) loaded.skipped.push_back(legacy_name + ": " + why);
  }

  // The library sources, by the bytes of their UTF-8 names (char_traits<char> compares as unsigned char).
  const std::filesystem::path root = user_data / "costumes";
  if (!std::filesystem::is_directory(root, ec)) return loaded;
  std::vector<std::pair<std::string, std::filesystem::path>> sources;
  for (std::filesystem::directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    sources.emplace_back(SourceName(it->path().filename()), it->path());
  }
  std::sort(sources.begin(), sources.end());
  for (const auto& [name, folder] : sources) {
    std::string text, why;
    if (!std::filesystem::is_directory(folder, ec)) {
      why = "not a folder";
    } else if (!suits::SafeFileName(name)) {
      why = "unsafe folder name";
    } else if (ReadManifest(folder, &text, &why)) {
      const ParseResult parsed = ParseLibraryManifest(text);
      why = parsed.error;
      for (Costume costume : parsed.costumes) {
        costume.source = name;
        check(folder, costume);
      }
    }
    if (!why.empty()) loaded.skipped.push_back(name + ": " + why);
  }
  return loaded;
}

}  // namespace doa4::library
