// The DOA2U importer download: the pure parts and the step itself (spec 2026-11-30, section 4). See
// doa4_doa2u_importer_get.h.

#include "doa4_doa2u_importer_get.h"

#include <chrono>
#include <exception>
#include <fstream>
#include <system_error>
#include <thread>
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
#else
#include <cerrno>
#include <cstdlib>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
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

// A superscript one, two or three (U+00B9, U+00B2, U+00B3) in UTF-8: Windows names devices COM1-3 and LPT1-3 with
// them too.
bool IsSuperscriptDigit(std::string_view s) {
  if (s.size() != 2 || static_cast<unsigned char>(s[0]) != 0xC2) return false;
  const unsigned char c = static_cast<unsigned char>(s[1]);
  return c == 0xB9 || c == 0xB2 || c == 0xB3;
}

// CON, PRN, AUX, NUL, COM0-9, LPT0-9 and COM/LPT with a superscript 1-3, any case, with or without an extension (the
// part before the first dot). Trailing spaces of that part do not count: Windows strips them ("CON .txt" is CON).
bool IsReservedDeviceName(std::string_view part) {
  std::string base = AsciiLower(part.substr(0, part.find('.')));
  while (!base.empty() && base.back() == ' ') base.pop_back();
  if (base == "con" || base == "prn" || base == "aux" || base == "nul") return true;
  if (base.size() < 4 || (base.compare(0, 3, "com") != 0 && base.compare(0, 3, "lpt") != 0)) return false;
  const std::string_view number = std::string_view(base).substr(3);
  return (number.size() == 1 && number[0] >= '0' && number[0] <= '9') || IsSuperscriptDigit(number);
}

void SetError(std::string* error, const fs::path& path, const std::error_code& ec) {
  if (error) *error = Utf8(path) + ": " + ec.message();
}

// True when `path` is a link to be removed, never entered: on Windows a name-surrogate reparse point (a symlink, a
// junction: IsReparseTagNameSurrogate on the tag FindFirstFileW reports in dwReserved0); elsewhere a symlink. Other
// reparse points (a cloud placeholder, for example) are files and folders like any other.
bool IsLink(const fs::path& path, const fs::file_status& st) {
#ifdef _WIN32
  WIN32_FIND_DATAW data;
  const HANDLE find = FindFirstFileW(path.c_str(), &data);
  if (find != INVALID_HANDLE_VALUE) {
    FindClose(find);
    return (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 && IsReparseTagNameSurrogate(data.dwReserved0);
  }
  // FindFirstFileW cannot read it (a drive root, for example): then every reparse point counts as a link.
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

// ---- The download step's helpers ----------------------------------------------------------------------------------

constexpr const char* kUnexpected = "an unexpected error";                 // P16, D6
constexpr const char* kDamaged = "the download was damaged";               // spec 4.4
constexpr const char* kNotWritten = "the download could not be written";

std::string The(const Package& package, const char* rest) { return "the " + std::string(package.noun) + rest; }

// "the importer lock could not be created (error <n>)" (final review Minor 5), for GetPackage and CleanUpAtStart.
std::string LockNotCreatedText(const Package& package, unsigned long error) {
  return The(package, " lock could not be created (error ") + std::to_string(error) + ")";
}

// D10: a failed rename is tried again up to 10 times, 200 ms apart (a scanner holding a freshly written file).
constexpr int kRenameRetries = 10;
constexpr std::chrono::milliseconds kRenameWait{200};

bool Present(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}

bool AbsoluteFolder(const fs::path& p) { return !p.empty() && p.is_absolute(); }

void AddLog(std::string* log, const std::string& line) {
  if (!log) return;
  if (!log->empty()) *log += "; ";
  *log += line;
}

std::string RenameText(const fs::path& from, const fs::path& to, const std::error_code& ec) {
  return "renaming " + Utf8(from) + " to " + Utf8(to) + ": " + ec.message();
}

// fs::rename, retried (D10). Stops early when `from` is gone (nothing a wait can fix).
bool RenameRetrying(const fs::path& from, const fs::path& to, std::error_code& ec) {
  for (int retry = 0;; ++retry) {
    ec.clear();
    fs::rename(from, to, ec);
    if (!ec) return true;
    if (retry == kRenameRetries || !Present(from)) return false;
    std::this_thread::sleep_for(kRenameWait);
  }
}

// The flow's FormatMB rule (doa4_doa2u_import_flow.cpp): ceil(bytes / 2^20), "<n> MB".
std::string FormatMB(uint64_t bytes) {
  const uint64_t mb = (bytes >> 20) + ((bytes & ((uint64_t(1) << 20) - 1)) ? 1 : 0);
  return std::to_string(mb) + " MB";
}

#ifdef _WIN32
// The exe folder's identity (D4 as amended, ruling T2-I1): the final path of a handle to the folder
// (GetFinalPathNameByHandleW: 8.3 names, subst drives and junctions resolved), lower-cased over full Unicode
// (LCMapStringEx, invariant locale), without a trailing separator, as UTF-8. When the folder cannot be opened, the
// path as given goes through the same folding.
std::string FolderIdentity(const fs::path& exe_folder) {
  std::wstring text = exe_folder.wstring();
  const HANDLE folder = CreateFileW(exe_folder.c_str(), FILE_READ_ATTRIBUTES,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                    FILE_FLAG_BACKUP_SEMANTICS, nullptr);
  if (folder != INVALID_HANDLE_VALUE) {
    const DWORD flags = FILE_NAME_NORMALIZED | VOLUME_NAME_DOS;
    const DWORD size = GetFinalPathNameByHandleW(folder, nullptr, 0, flags);
    if (size > 0) {
      std::wstring final_path(size, L'\0');
      const DWORD got = GetFinalPathNameByHandleW(folder, final_path.data(), size, flags);
      if (got > 0 && got < size) {
        final_path.resize(got);
        text = final_path;
      }
    }
    CloseHandle(folder);
  }
  if (!text.empty()) {
    const int n = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, text.data(), int(text.size()), nullptr, 0,
                                nullptr, nullptr, 0);
    if (n > 0) {
      std::wstring lower(size_t(n), L'\0');
      if (LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, text.data(), int(text.size()), lower.data(), n,
                        nullptr, nullptr, 0) == n) {
        text = lower;
      }
    }
  }
  while (text.size() > 1 && (text.back() == L'\\' || text.back() == L'/')) text.pop_back();
  return Utf8(fs::path(text));
}

// D4's mutex name: "Local\" + lock_name + 16 lower hex of FNV-1a 64 over FolderIdentity(exe folder).
std::wstring LockName(const Package& package, const fs::path& exe_folder) {
  uint64_t hash = 14695981039346656037ull;
  for (const char c : FolderIdentity(exe_folder)) {
    hash ^= static_cast<unsigned char>(c);
    hash *= 1099511628211ull;
  }
  static constexpr char kHex[] = "0123456789abcdef";
  std::wstring name = L"Local\\" + std::wstring(package.lock_name.begin(), package.lock_name.end());
  for (int shift = 60; shift >= 0; shift -= 4) name += wchar_t(kHex[(hash >> shift) & 0xF]);
  return name;
}
#endif

// kCancelled and kUnpackFailed results (an unpack failure carries the unpack's own cause, set by the caller).
GetResult Failed(GetResult::Outcome outcome, std::string detail, std::string log) {
  return GetResult{outcome, std::move(detail), std::move(log)};
}
// Every kDownloadFailed result: the cause picks the player text's advice (text fix T1), never read from the detail.
GetResult DownloadFailed(FailCause cause, std::string detail, std::string log) {
  GetResult r{GetResult::Outcome::kDownloadFailed, std::move(detail), std::move(log)};
  r.cause = cause;
  return r;
}

// Text fix N4: GetImporter's early kOk leaves Start's doa2u_download behind; remove it only when it is an empty real
// folder (fs::remove cannot remove a folder that holds anything; a link or a file of that name is not touched). A
// failure is logged, never thrown.
void RemoveEmptyDownloadFolder(const Package& package, const fs::path& exe, std::string* log) {
  const std::string name = DownloadFolder(package);
  const fs::path folder = exe / name;
  std::error_code ec;
  if (fs::symlink_status(folder, ec).type() != fs::file_type::directory) return;
  fs::remove(folder, ec);
  if (ec) AddLog(log, "left " + name + " for the next start: " + ec.message());
}

// Spec 4.3 steps 1-5, with the folder lock held. *clean_up = false when the outcome must leave the work folders as
// they are (the D5 repair failed: the old importer is in doa2u.old).
GetResult Steps(const Package& package, const fs::path& exe, const Pin& pin, const GetDeps& deps,
                const std::function<bool()>& cancelled, const std::function<void(const GetProgress&)>& progress,
                int swap_fail_at, bool* clean_up) {
  using O = GetResult::Outcome;
  using Step = GetProgress::Step;
  const auto is_cancelled = [&] { return cancelled && cancelled(); };
  const fs::path current = exe / package.folder, old = exe / OldFolder(package);

  // R-PF5: a swap whose rename back failed (D5) left the old importer in doa2u.old; put it back before anything else,
  // so step 0 of this swap cannot delete it.
  if (!Present(current) && Present(old)) {
    std::error_code ec;
    if (!RenameRetrying(old, current, ec)) {
      *clean_up = false;
      return Failed(O::kUnpackFailed, InUseText(package),
                    "putting " + OldFolder(package) + " back before the download, " + RenameText(old, current, ec));
    }
  }

  // Final review Minor 2: Start's Decide ran before the lock; another copy from this folder may have put the pin's
  // importer in place since (or this copy's own repair above did). Read again under the lock: then nothing is
  // requested and nothing is touched but an empty doa2u_download (N4); downloaded stays false (N1a).
  if (Decide(package, exe, pin) == Need::kUse) {
    // worded per text fix N1b: also printed after this copy's own R-PF5 repair, so it names no other copy
    GetResult current{O::kOk, "", "the current " + std::string(package.noun) + " is already in place: nothing downloaded"};
    RemoveEmptyDownloadFolder(package, exe, &current.log);
    return current;
  }

  // Step 1: the GET, into <exe>/doa2u_download/<name>.part, capped at zip_bytes.
  const fs::path folder = exe / DownloadFolder(package);
  const fs::path part = folder / PathFromUtf8(pin.name + ".part");
  const std::string url = DownloadUrl(deps.repo, deps.tag, pin);
  std::error_code ec;
  fs::create_directories(folder, ec);
  if (ec) return DownloadFailed(FailCause::kUnexpected, kUnexpected, "creating " + Utf8(folder) + ": " + ec.message());
  uint64_t got = 0, shown = 0;
  bool too_long = false, stopped = false, write_failed = false, ok = false;
  std::string error;
  {
    std::ofstream out(part, std::ios::binary | std::ios::trunc);
    if (!out) return DownloadFailed(FailCause::kNotWritten, kNotWritten, "cannot create " + Utf8(part));
    const updater::Sink sink = [&](const char* data, size_t n) {
      if (is_cancelled()) {
        stopped = true;
        return false;
      }
      if (n > pin.zip_bytes - got) {  // the chunk that would pass zip_bytes is never written
        too_long = true;
        return false;
      }
      out.write(data, std::streamsize(n));
      if (!out) {
        write_failed = true;
        return false;
      }
      got += n;
      if (progress && (got >> 20) > (shown >> 20)) {
        shown = got;
        progress(GetProgress{Step::kDownload, got, pin.zip_bytes});
      }
      return true;
    };
    ok = deps.get(url, false, sink, &error);
    out.close();
    if (ok && !out) {
      write_failed = true;
      ok = false;
    }
  }
  if (!ok) {
    if (stopped || is_cancelled()) return Failed(O::kCancelled, "", error);
    if (too_long) {
      return DownloadFailed(FailCause::kNetwork, kDamaged,
                            "the download passed the pin's " + std::to_string(pin.zip_bytes) + " bytes");
    }
    if (write_failed) return DownloadFailed(FailCause::kNotWritten, kNotWritten, "writing " + Utf8(part) + " failed");
    if (error == "HTTP 404") {
      return DownloadFailed(FailCause::kNoFileYet, "this release has no " + std::string(package.noun) + " file yet",
                            error + " for " + url);  // P9
    }
    if (error.empty()) {
      return DownloadFailed(FailCause::kUnexpected, kUnexpected, "the GET failed without an error text: " + url);
    }
    return DownloadFailed(FailCause::kNetwork, error, error + " for " + url);
  }
  if (progress && shown != got) progress(GetProgress{Step::kDownload, got, pin.zip_bytes});

  // Step 2: size and SHA-256.
  std::error_code size_ec;
  const uintmax_t size = fs::file_size(part, size_ec);
  if (size_ec || size != pin.zip_bytes || got != pin.zip_bytes) {
    return DownloadFailed(FailCause::kNetwork, kDamaged,
                  "the download is " + std::to_string(got) + " bytes (" +
                      (size_ec ? size_ec.message() : std::to_string(size) + " on disk") + "), the pin says " +
                      std::to_string(pin.zip_bytes));
  }
  std::string sha_error;
  const std::string sha = deps.sha256(part, &sha_error);
  if (sha.size() != 64 || sha != pin.sha256) {
    return DownloadFailed(FailCause::kNetwork, kDamaged,
                  sha.empty() ? "the SHA-256 could not be read: " + sha_error
                              : "SHA-256 " + sha + ", the pin says " + pin.sha256);
  }

  // Steps 3-4: the unpack, into exactly <exe>/doa2u_new.
  if (is_cancelled()) return Failed(O::kCancelled, "", "");
  const UnpackResult unpacked =
      deps.unpack(part, exe / NewFolder(package), pin, cancelled, [&progress](uint32_t done, uint32_t total) {
        if (progress) progress(GetProgress{Step::kUnpack, done, total});
      });
  if (unpacked.outcome == UnpackResult::Outcome::kRefused) {
    GetResult refused = Failed(O::kUnpackFailed, unpacked.detail, unpacked.log);
    refused.cause = unpacked.cause;  // T2: kPathTooLong reaches the flow's text
    return refused;
  }
  if (unpacked.outcome == UnpackResult::Outcome::kCancelled) return Failed(O::kCancelled, "", unpacked.log);

  // Step 5: the swap (not cancellable once started), then the clean-up; a file still in use is left for the start-up
  // clean-up and only logged.
  if (is_cancelled()) return Failed(O::kCancelled, "", "");
  std::string swap_log;
  const std::string swap = SwapIn(package, exe, &swap_log, swap_fail_at);
  if (!swap.empty()) return Failed(O::kUnpackFailed, swap, swap_log);
  GetResult done{O::kOk, "", ""};
  done.downloaded = true;  // N1a
  for (const std::string& name : {OldFolder(package), NewFolder(package), DownloadFolder(package)}) {
    std::string remove_error;
    if (!RemoveWorkFolder(package, exe, name, &remove_error)) {
      AddLog(&done.log, "left " + name + " for the next start: " + remove_error);
    }
  }
  return done;
}

}  // namespace

std::string OldFolder(const Package& package) { return std::string(package.folder) + ".old"; }
std::string NewFolder(const Package& package) { return std::string(package.folder) + "_new"; }
std::string DownloadFolder(const Package& package) { return std::string(package.folder) + "_download"; }
std::string InUseText(const Package& package) { return The(package, " folder is in use"); }

// make_preferred: required_file's '/' become '\' on Windows, so the native string (the flow passes the same path to
// CreateProcessW) holds no '/', which a "\\?\" exe folder would read as part of a name (T3-m1).
fs::path RequiredFile(const Package& package, const fs::path& exe_folder) {
  return (exe_folder / package.folder / PathFromUtf8(package.required_file)).make_preferred();
}

std::string EntryProblem(std::string_view name, uint32_t external_attr, bool is_directory, bool supported,
                         bool encrypted, std::set<std::string>* seen_folded) {
  return EntryProblem(kImporterPackage, name, external_attr, is_directory, supported, encrypted, seen_folded);
}

std::string EntryProblem(const Package& package, std::string_view name, uint32_t external_attr, bool is_directory,
                         bool supported, bool encrypted, std::set<std::string>* seen_folded) {
  if (((external_attr >> 16) & 0xF000) == 0xA000 || (external_attr & 0x400)) return "a link";
  if (encrypted) return "an encrypted entry";
  if (!supported) return "an unsupported compression";
  for (const char c : name) {
    if (static_cast<unsigned char>(c) < 0x20) return "a control character";
  }
  if (name.find('\\') != std::string_view::npos) return "a backslash";
  if (name.find(':') != std::string_view::npos) return "a colon";
  if (!name.empty() && name.front() == '/') return "an absolute path";
  const std::string prefix = std::string(package.folder) + "/";
  if (name.substr(0, prefix.size()) != prefix) return "outside " + prefix;
  const std::string_view rest = name.substr(prefix.size());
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

std::optional<Marker> ReadMarker(const fs::path& doa2u_folder) { return ReadMarker(kImporterPackage, doa2u_folder); }

std::optional<Marker> ReadMarker(const Package& package, const fs::path& package_folder) {
  std::ifstream in(package_folder / package.marker, std::ios::binary);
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

// ---- The download step -----------------------------------------------------------------------------------------------

Need Decide(const fs::path& exe_folder, const std::optional<Pin>& pin) { return Decide(kImporterPackage, exe_folder, pin); }

Need Decide(const Package& package, const fs::path& exe_folder, const std::optional<Pin>& pin) {
  std::error_code ec;
  const bool usable = fs::is_regular_file(fs::status(RequiredFile(package, exe_folder), ec));
  if (!pin) return usable ? Need::kUse : Need::kMissing;
  const std::optional<Marker> marker = ReadMarker(package, exe_folder / package.folder);
  return (marker && marker->content_id == pin->content_id && usable) ? Need::kUse : Need::kDownload;
}

std::string DownloadNote(const fs::path& exe_folder, const std::optional<Pin>& pin) {
  if (!pin || Decide(exe_folder, pin) != Need::kDownload) return "";
  return "The first import downloads the DOA2U importer from GitHub (about " + FormatMB(pin->zip_bytes) + ", about " +
         FormatMB(pin->unpacked_bytes) + " on disk).";
}

std::string DownloadUrl(std::string_view repo, std::string_view tag, const Pin& pin) {
  return "https://github.com/" + std::string(repo) + "/releases/download/" + std::string(tag) + "/" + pin.name;
}

bool SameDrive(const fs::path& a, const fs::path& b) {
  const std::string ra = AsciiLower(Utf8(a.root_name())), rb = AsciiLower(Utf8(b.root_name()));
  return !ra.empty() && ra == rb;
}

bool RemoveWorkFolder(const fs::path& exe_folder, std::string_view name, std::string* error) {
  return RemoveWorkFolder(kImporterPackage, exe_folder, name, error);
}

bool RemoveWorkFolder(const Package& package, const fs::path& exe_folder, std::string_view name, std::string* error) {
  if (name != OldFolder(package) && name != NewFolder(package) && name != DownloadFolder(package)) {
    if (error) *error = "not a work folder: \"" + std::string(name) + "\"";
    return false;
  }
  if (!AbsoluteFolder(exe_folder)) {
    if (error) *error = "the game folder is not an absolute path: \"" + Utf8(exe_folder) + "\"";
    return false;
  }
  return RemoveTreeNoLinks(exe_folder / PathFromUtf8(name), error);
}

std::string SwapIn(const fs::path& exe_folder, std::string* log, int fail_at) {
  return SwapIn(kImporterPackage, exe_folder, log, fail_at);
}

// The comments name the importer's folders.
std::string SwapIn(const Package& package, const fs::path& exe_folder, std::string* log, int fail_at) {
  const std::string name(package.folder), old_name = OldFolder(package), in_use = InUseText(package);
  const std::string incoming_name = NewFolder(package) + "/" + name;
  const fs::path current = exe_folder / name, old = exe_folder / old_name;
  const fs::path incoming = exe_folder / NewFolder(package) / name;

  // Step 0: a leftover doa2u.old goes first (P8); failing that, the swap is refused. Never when doa2u is missing: then
  // doa2u.old is the only importer (a D5 state; ruling T2-I2).
  if (fail_at == 0) {
    AddLog(log, "swap step 0 (remove " + old_name + "): failed by the test");
    return in_use;
  }
  if (!Present(current) && Present(old)) {
    AddLog(log, "swap step 0: " + name + " is missing and " + old_name + " holds the old " + std::string(package.noun) +
                    ", so it is not removed");
    return in_use;
  }
  std::string error;
  if (!RemoveWorkFolder(package, exe_folder, old_name, &error)) {
    AddLog(log, "swap step 0, removing the leftover " + old_name + ": " + error);
    return in_use;
  }

  // Step 1: doa2u -> doa2u.old (skipped when there is no doa2u: the first download).
  if (fail_at == 1) {
    AddLog(log, "swap step 1 (" + name + " -> " + old_name + "): failed by the test");
    return in_use;
  }
  const bool had_current = Present(current);
  std::error_code ec;
  if (had_current && !RenameRetrying(current, old, ec)) {
    AddLog(log, "swap step 1, " + RenameText(current, old, ec));
    return in_use;
  }

  // Step 2: doa2u_new/doa2u -> doa2u; on failure doa2u.old goes back.
  if (fail_at == 2 || fail_at == 3) {
    AddLog(log, "swap step 2 (" + incoming_name + " -> " + name + "): failed by the test");
  } else if (RenameRetrying(incoming, current, ec)) {
    return "";
  } else {
    AddLog(log, "swap step 2, " + RenameText(incoming, current, ec));
  }
  if (had_current) {
    const std::string put_back = "the next start puts the old " + std::string(package.noun) + " back";
    if (fail_at == 3) {
      AddLog(log, "renaming " + old_name + " back (failed by the test): " + put_back);
    } else if (!RenameRetrying(old, current, ec)) {
      AddLog(log, "renaming " + old_name + " back, " + RenameText(old, current, ec) + ": " + put_back);
    }
  }
  return in_use;
}

std::vector<std::string> CleanUpAtStart(const fs::path& exe_folder) { return CleanUpAtStart(kImporterPackage, exe_folder); }

std::vector<std::string> CleanUpAtStart(const Package& package, const fs::path& exe_folder) {
  try {
    const FolderLock lock(package, exe_folder);
    if (!lock.held()) {  // FF-C4: a lock not created is not a lock held by another copy
      if (lock.create_error() != 0) return {LockNotCreatedText(package, lock.create_error()) + ": nothing cleaned"};
      return {"another copy of the game holds the " + std::string(package.noun) + " lock: nothing cleaned"};
    }
    if (!AbsoluteFolder(exe_folder)) return {"the game folder is not an absolute path: nothing cleaned"};
    std::vector<std::string> notes;
    const std::string old_name = OldFolder(package);
    const fs::path current = exe_folder / package.folder, old = exe_folder / old_name;
    if (!Present(current) && Present(old)) {
      std::error_code ec;
      if (RenameRetrying(old, current, ec)) {
        notes.push_back("renamed " + old_name + " back to " + std::string(package.folder) +
                        " (a download had stopped between its renames)");
      } else {
        notes.push_back("could not put " + old_name + " back: " + RenameText(old, current, ec));
      }
    }
    const auto remove = [&](const std::string& name) {
      if (!Present(exe_folder / name)) return;
      std::string error;
      if (RemoveWorkFolder(package, exe_folder, name, &error)) {
        notes.push_back("removed " + name);
      } else {
        notes.push_back("could not remove " + name + ": " + error);
      }
    };
    if (Present(current)) remove(old_name);  // never the only one
    remove(NewFolder(package));
    remove(DownloadFolder(package));
    return notes;
  } catch (const std::exception& e) {
    return {The(package, " clean-up stopped: ") + e.what()};
  } catch (...) {
    return {The(package, " clean-up stopped: unknown exception")};
  }
}

#ifdef _WIN32
FolderLock::FolderLock(const Package& package, const fs::path& exe_folder) {
  const HANDLE mutex = CreateMutexW(nullptr, FALSE, LockName(package, exe_folder).c_str());
  if (!mutex) {
    // final review Minor 5: a lock not created is not a lock held elsewhere; GetImporter's log says which
    create_error_ = GetLastError();
    return;
  }
  const DWORD wait = WaitForSingleObject(mutex, 0);
  if (wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED) {
    handle_ = mutex;
    held_ = true;
  } else {
    CloseHandle(mutex);
  }
}

FolderLock::~FolderLock() {
  if (!handle_) return;
  if (held_) ReleaseMutex(static_cast<HANDLE>(handle_));
  CloseHandle(static_cast<HANDLE>(handle_));
}
#else
namespace {
bool EnsurePrivateLockDir(const fs::path& dir, unsigned long* err_out) {
  const std::string p = Utf8(dir);
  if (::mkdir(p.c_str(), 0700) != 0 && errno != EEXIST) {
    *err_out = static_cast<unsigned long>(errno);
    return false;
  }
  struct stat st {};
  if (::lstat(p.c_str(), &st) != 0) {
    *err_out = static_cast<unsigned long>(errno);
    return false;
  }
  if (!S_ISDIR(st.st_mode) || st.st_uid != ::geteuid() || (st.st_mode & 0777) != 0700) {
    *err_out = static_cast<unsigned long>(EACCES);
    return false;
  }
  return true;
}

bool PosixLockPath(const Package& package, const fs::path& exe_folder, std::string* out_path, unsigned long* err_out) {
  std::error_code ec;
  fs::path canon = fs::weakly_canonical(exe_folder, ec);
  std::string id = Utf8((ec || canon.empty()) ? exe_folder : canon);
  while (id.size() > 1 && id.back() == '/') id.pop_back();
  uint64_t hash = 14695981039346656037ull;
  for (const char c : id) {
    hash ^= static_cast<unsigned char>(c);
    hash *= 1099511628211ull;
  }
  static constexpr char kHex[] = "0123456789abcdef";
  std::string name(package.lock_name);
  for (int shift = 60; shift >= 0; shift -= 4) name += kHex[(hash >> shift) & 0xF];
  name += ".lock";

  // Place lock files inside a private 0700 per-user directory (never directly in world-writable /tmp)
  // to prevent symlink-follow or cross-user DoS attacks while keeping exe_folder untouched.
  fs::path lock_dir;
  if (const char* xdg = std::getenv("XDG_RUNTIME_DIR"); xdg != nullptr && xdg[0] != '\0') {
    fs::path cand = fs::path(xdg) / "doa4-locks";
    unsigned long xdg_err = 0;
    if (EnsurePrivateLockDir(cand, &xdg_err)) {
      lock_dir = cand;
    }
  }
  if (lock_dir.empty()) {
    fs::path tmp = fs::temp_directory_path(ec);
    if (ec || tmp.empty()) tmp = "/tmp";
    lock_dir = tmp / ("doa4-locks-" + std::to_string(static_cast<unsigned long>(::geteuid())));
    if (!EnsurePrivateLockDir(lock_dir, err_out)) return false;
  }
  *out_path = Utf8(lock_dir / name);
  return true;
}
}  // namespace

FolderLock::FolderLock(const Package& package, const fs::path& exe_folder) {
  std::string p;
  if (!PosixLockPath(package, exe_folder, &p, &create_error_)) return;
  const int fd = ::open(p.c_str(), O_CREAT | O_RDWR | O_CLOEXEC | O_NOFOLLOW, 0600);
  if (fd < 0) {
    create_error_ = static_cast<unsigned long>(errno);
    return;
  }
  if (::flock(fd, LOCK_EX | LOCK_NB) == 0) {
    handle_ = reinterpret_cast<void*>(static_cast<intptr_t>(fd + 1));
    held_ = true;
  } else {
    if (errno != EWOULDBLOCK && errno != EAGAIN) {
      create_error_ = static_cast<unsigned long>(errno);
    }
    ::close(fd);
  }
}

FolderLock::~FolderLock() {
  if (!handle_) return;
  const int fd = static_cast<int>(reinterpret_cast<intptr_t>(handle_)) - 1;
  if (fd >= 0) ::close(fd);
  handle_ = nullptr;
}
#endif

FolderLock::FolderLock(const fs::path& exe_folder) : FolderLock(kImporterPackage, exe_folder) {}
bool FolderLock::held() const { return held_; }
unsigned long FolderLock::create_error() const { return create_error_; }

GetResult GetImporter(const fs::path& exe_folder, const Pin& pin, const GetDeps& deps,
                      const std::function<bool()>& cancelled, const std::function<void(const GetProgress&)>& progress,
                      int swap_fail_at) {
  return GetPackage(kImporterPackage, exe_folder, pin, deps, cancelled, progress, swap_fail_at);
}

GetResult GetPackage(const Package& package, const fs::path& exe_folder, const Pin& pin, const GetDeps& deps,
                     const std::function<bool()>& cancelled, const std::function<void(const GetProgress&)>& progress,
                     int swap_fail_at) {
  using O = GetResult::Outcome;
  try {
    if (!AbsoluteFolder(exe_folder)) {
      return DownloadFailed(FailCause::kUnexpected, kUnexpected,
                            "the game folder is not an absolute path: " + Utf8(exe_folder));
    }
    const FolderLock lock(package, exe_folder);
    if (!lock.held()) {
      // Review M3: a lock that could not be created is not held by another copy; the player is not told to wait for
      // one (class unexpected, with its manual route). The system error stays in the log (final review Minor 5).
      if (lock.create_error() != 0) {
        return DownloadFailed(FailCause::kUnexpected, kUnexpected, LockNotCreatedText(package, lock.create_error()));
      }
      return DownloadFailed(FailCause::kOtherCopy, "another copy of the game is downloading the " + std::string(package.noun),
                            The(package, " lock is held: nothing touched"));  // D4
    }
    // From here on the lock is held: a failure removes doa2u_new and doa2u_download (R-PF4: never before).
    GetResult result;
    bool clean_up = true;
    try {
      result = Steps(package, exe_folder, pin, deps, cancelled, progress, swap_fail_at, &clean_up);
    } catch (const std::exception& e) {
      result = DownloadFailed(FailCause::kUnexpected, kUnexpected, std::string("exception: ") + e.what());
    } catch (...) {
      result = DownloadFailed(FailCause::kUnexpected, kUnexpected, "unknown exception");
    }
    if (result.outcome != O::kOk && clean_up) {
      for (const std::string& name : {NewFolder(package), DownloadFolder(package)}) {
        std::string error;
        if (!RemoveWorkFolder(package, exe_folder, name, &error)) AddLog(&result.log, "removing " + name + ": " + error);
      }
    }
    return result;
  } catch (const std::exception& e) {
    return DownloadFailed(FailCause::kUnexpected, kUnexpected, std::string("exception: ") + e.what());
  } catch (...) {
    return DownloadFailed(FailCause::kUnexpected, kUnexpected, "unknown exception");
  }
}

}  // namespace doa4::doa2u_importer
