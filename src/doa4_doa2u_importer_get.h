// The DOA2U importer downloaded on demand (spec 2026-11-30, section 4): what the release exe expects (the pin), the
// checks every zip entry passes before it is written, the marker the unpacked folder carries, and the one way the step
// deletes a folder. No miniz and no WinHTTP here: the unpack itself is doa4_doa2u_importer_unpack.cpp.

#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <set>
#include <string>
#include <string_view>

namespace doa4::doa2u_importer {

inline constexpr const char* kFolder = "doa2u";
inline constexpr const char* kOldFolder = "doa2u.old";
inline constexpr const char* kNewFolder = "doa2u_new";
inline constexpr const char* kDownloadFolder = "doa2u_download";
inline constexpr const char* kMarkerName = "importer.json";  // <exe>/doa2u/importer.json
// The importer's Python, relative to <exe>/doa2u (the flow's PythonExe is <exe>/doa2u/<this>).
inline constexpr const char* kPythonRel = "engine/_internal/python/python.exe";

struct Pin {
  std::string name;             // "DOA2U-importer-<content_id[0..12)>.zip"
  std::string sha256;           // 64 lower-case hex, of the zip file
  uint64_t zip_bytes = 0;
  uint64_t unpacked_bytes = 0;  // sum over every zip entry, the marker included (P6)
  uint32_t files = 0;           // every zip entry, the marker included (P6)
  std::string content_id;       // 64 lower-case hex
  int library_version = 0;
};

// "" when the entry may be written, else why (player-facing, short: "a link", "outside doa2u/", ...).
// seen_folded: the ASCII-lower-cased names seen so far (duplicates refused; the call inserts this one).
// Refused: not starting `doa2u/`; nothing after it; a backslash; a colon; a byte < 0x20; a leading `/`; an empty, `.`
// or `..` component; a component ending in `.` or space; a reserved device name component (CON, PRN, AUX, NUL,
// COM1-9, LPT1-9, with or without an extension, any case); a trailing `/` or is_directory; !supported or encrypted;
// a Unix symlink ((external_attr >> 16) & 0xF000 == 0xA000) or a reparse point (external_attr & 0x400); a folded
// duplicate. A null seen_folded skips the duplicate check.
std::string EntryProblem(std::string_view name, uint32_t external_attr, bool is_directory, bool supported,
                         bool encrypted, std::set<std::string>* seen_folded);

// What UnpackImporter (doa4_doa2u_importer_unpack.h) answers; declared here so the download step can take an unpack
// function without including miniz (R-PF2).
struct UnpackResult {
  enum class Outcome { kOk, kRefused, kCancelled } outcome = Outcome::kRefused;
  std::string detail;  // kRefused: "<entry name>: <why>" or "<why>" (the player text's parenthesis); "" otherwise
  std::string log;     // the system error, for the log only
};

struct Marker {
  std::string content_id;
  std::optional<int> library_version;
};
// <doa2u_folder>/importer.json. At most the first 4096 bytes; content_id must be 64 lower-case hex after "content_id"
// and a colon (spaces allowed), quoted; library_version as ReadLibraryVersion reads it. nullopt when absent,
// unreadable or no match.
std::optional<Marker> ReadMarker(const std::filesystem::path& doa2u_folder);

// Deletes `folder` bottom-up; a symlink or junction (Windows: FILE_ATTRIBUTE_REPARSE_POINT) is removed as a link,
// never entered. A missing folder is true. False with *error at the first failure (what is left stays).
bool RemoveTreeNoLinks(const std::filesystem::path& folder, std::string* error);

}  // namespace doa4::doa2u_importer
