// The DOA2U importer download: the pure parts (spec 2026-11-30, section 4). See doa4_doa2u_importer_get.h.

#include "doa4_doa2u_importer_get.h"

#include <fstream>
#include <system_error>
#include <vector>

#include "doa4_utf8.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace doa4::doa2u_importer {

namespace {

char AsciiLower(char c) { return (c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c; }

std::string AsciiLower(std::string_view s) {
  std::string out(s);
  for (char& c : out) c = AsciiLower(c);
  return out;
}

// CON, PRN, AUX, NUL, COM1-9, LPT1-9, any case, with or without an extension (the part before the first dot).
bool IsReservedDeviceName(std::string_view part) {
  const std::string base = AsciiLower(part.substr(0, part.find('.')));
  if (base == "con" || base == "prn" || base == "aux" || base == "nul") return true;
  return base.size() == 4 && (base.compare(0, 3, "com") == 0 || base.compare(0, 3, "lpt") == 0) && base[3] >= '1' &&
         base[3] <= '9';
}

void SetError(std::string* error, const fs::path& path, const std::error_code& ec) {
  if (error) *error = Utf8(path) + ": " + ec.message();
}

// True when `path` is a link to be removed, never entered: on Windows any reparse point (a symlink or a junction),
// elsewhere a symlink.
bool IsLink(const fs::path& path, const fs::file_status& st) {
#ifdef _WIN32
  const DWORD attrs = GetFileAttributesW(path.c_str());
  if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_REPARSE_POINT)) return true;
#endif
  return fs::is_symlink(st);
}

// Removes the link itself (the folder or file it points at is not touched).
bool RemoveLink(const fs::path& path, std::string* error) {
#ifdef _WIN32
  const DWORD attrs = GetFileAttributesW(path.c_str());
  const bool ok = (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY))
                      ? RemoveDirectoryW(path.c_str()) != 0
                      : DeleteFileW(path.c_str()) != 0;
  if (!ok) SetError(error, path, std::error_code(int(GetLastError()), std::system_category()));
  return ok;
#else
  std::error_code ec;
  fs::remove(path, ec);
  if (ec) SetError(error, path, ec);
  return !ec;
#endif
}

}  // namespace

std::string EntryProblem(std::string_view name, uint32_t external_attr, bool is_directory, bool supported,
                         bool encrypted, std::set<std::string>* seen_folded) {
  if (((external_attr >> 16) & 0xF000) == 0xA000 || (external_attr & 0x400)) return "a link";
  if (encrypted) return "an encrypted entry";
  if (!supported) return "an unsupported compression";
  for (const char c : name) {
    if (static_cast<unsigned char>(c) < 0x20) return "a control character";
  }
  if (name.find('\\') != std::string_view::npos) return "a backslash";
  if (name.find(':') != std::string_view::npos) return "a colon";
  if (!name.empty() && name.front() == '/') return "an absolute path";
  static constexpr std::string_view kPrefix = "doa2u/";
  if (name.substr(0, kPrefix.size()) != kPrefix) return "outside doa2u/";
  const std::string_view rest = name.substr(kPrefix.size());
  if (rest.empty()) return "an empty name";
  if (is_directory || rest.back() == '/') return "a folder entry";
  size_t start = 0;
  while (true) {
    const size_t end = rest.find('/', start);
    const std::string_view part = rest.substr(start, end == std::string_view::npos ? std::string_view::npos : end - start);
    if (part.empty()) return "an empty part";
    if (part == ".") return "a . part";
    if (part == "..") return "a .. part";
    if (part.back() == '.' || part.back() == ' ') return "a part ending in a dot or space";
    if (IsReservedDeviceName(part)) return "a reserved name";
    if (end == std::string_view::npos) break;
    start = end + 1;
  }
  if (seen_folded && !seen_folded->insert(AsciiLower(name)).second) return "a duplicate name";
  return "";
}

std::optional<Marker> ReadMarker(const fs::path& doa2u_folder) {
  std::ifstream in(doa2u_folder / kMarkerName, std::ios::binary);
  if (!in) return std::nullopt;
  std::string text(4096, '\0');
  in.read(text.data(), std::streamsize(text.size()));
  text.resize(size_t(in.gcount()));
  const auto spaces = [&](size_t& i) {
    while (i < text.size() && (text[i] == ' ' || text[i] == '\t')) ++i;
  };

  static constexpr std::string_view kIdKey = "\"content_id\"";
  size_t i = text.find(kIdKey);
  if (i == std::string::npos) return std::nullopt;
  i += kIdKey.size();
  spaces(i);
  if (i >= text.size() || text[i] != ':') return std::nullopt;
  ++i;
  spaces(i);
  if (i >= text.size() || text[i] != '"') return std::nullopt;
  ++i;
  if (i + 64 >= text.size()) return std::nullopt;  // 64 hex digits and the closing quote must be inside the window
  Marker m;
  for (size_t k = 0; k < 64; ++k) {
    const char c = text[i + k];
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return std::nullopt;
  }
  if (text[i + 64] != '"') return std::nullopt;
  m.content_id = text.substr(i, 64);

  // library_version exactly as the flow's ReadLibraryVersion reads it (doa4_doa2u_import_flow.cpp).
  static constexpr std::string_view kLvKey = "\"library_version\"";
  size_t j = text.find(kLvKey);
  if (j != std::string::npos) {
    j += kLvKey.size();
    spaces(j);
    if (j < text.size() && text[j] == ':') {
      ++j;
      spaces(j);
      const size_t start = j;
      while (j < text.size() && text[j] >= '0' && text[j] <= '9') ++j;
      const size_t digits = j - start;
      if (digits != 0 && digits <= 9) m.library_version = std::stoi(text.substr(start, digits));
    }
  }
  return m;
}

bool RemoveTreeNoLinks(const fs::path& folder, std::string* error) {
  std::error_code ec;
  const fs::file_status st = fs::symlink_status(folder, ec);
  if (ec && st.type() != fs::file_type::not_found) {
    SetError(error, folder, ec);
    return false;
  }
  if (!fs::exists(st)) return true;
  if (IsLink(folder, st)) return RemoveLink(folder, error);
  if (fs::is_directory(st)) {
    std::vector<fs::path> children;
    for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) children.push_back(it->path());
    if (ec) {
      SetError(error, folder, ec);
      return false;
    }
    for (const fs::path& child : children) {
      if (!RemoveTreeNoLinks(child, error)) return false;
    }
  }
  fs::remove(folder, ec);
  if (ec) {
    SetError(error, folder, ec);
    return false;
  }
  return true;
}

}  // namespace doa4::doa2u_importer
