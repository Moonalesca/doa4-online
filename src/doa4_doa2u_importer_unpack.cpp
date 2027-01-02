// Unpacks the downloaded DOA2U importer zip with miniz (spec 2026-11-30, 4.3 steps 3-4). See
// doa4_doa2u_importer_unpack.h. miniz is used through its reader callbacks only: its file functions open narrow
// fopen paths, so they are compiled out (MINIZ_NO_STDIO) and their use is a compile error here.

#include "doa4_doa2u_importer_unpack.h"

#include <cstring>
#include <exception>
#include <fstream>
#include <set>
#include <string>
#include <system_error>
#include <unordered_set>

#include "doa4_utf8.h"
#include "miniz.h"

#ifndef MINIZ_NO_STDIO
#error "build miniz and this file with MINIZ_NO_STDIO: the unpack opens its files itself, through wide paths"
#endif
// MINIZ_NO_TIME (ruling P4): the unpack never reads or sets file times, so miniz's time code stays out. In miniz 3.0.2
// it does not change mz_zip_archive_file_stat's layout (a padding field of the same size replaces m_time); the check
// keeps this file and the library on the same defines.
#ifndef MINIZ_NO_TIME
#error "build miniz and this file with MINIZ_NO_TIME (ruling P4: no file times; the same defines on both sides)"
#endif

namespace fs = std::filesystem;

namespace doa4::doa2u_importer {

namespace {

// miniz's m_pRead over the zip's std::ifstream.
size_t ReadAt(void* opaque, mz_uint64 file_ofs, void* buf, size_t n) {
  auto* in = static_cast<std::ifstream*>(opaque);
  in->clear();
  in->seekg(std::streamoff(file_ofs));
  if (!*in) return 0;
  in->read(static_cast<char*>(buf), std::streamsize(n));
  return size_t(in->gcount());
}

// One entry's write: the callback miniz calls with the entry's bytes in order.
struct EntrySink {
  std::ofstream* out = nullptr;
  const std::function<bool()>* cancelled = nullptr;
  uint64_t* total = nullptr;  // bytes written so far over every entry; never above `limit`
  uint64_t limit = 0;         // pin.unpacked_bytes
  uint64_t written = 0;       // this entry's bytes
  bool cancel = false;
  bool over = false;
  bool write_failed = false;
};

size_t WriteAt(void* opaque, mz_uint64 file_ofs, const void* buf, size_t n) {
  auto* s = static_cast<EntrySink*>(opaque);
  if (*s->cancelled && (*s->cancelled)()) {
    s->cancel = true;
    return 0;
  }
  if (file_ofs != s->written) {
    s->write_failed = true;
    return 0;
  }
  if (n > s->limit - *s->total) {
    s->over = true;
    return 0;
  }
  s->out->write(static_cast<const char*>(buf), std::streamsize(n));
  if (!*s->out) {
    s->write_failed = true;
    return 0;
  }
  s->written += n;
  *s->total += n;
  return n;
}

struct ReaderEnd {
  mz_zip_archive* zip;
  ~ReaderEnd() { mz_zip_reader_end(zip); }
};

std::string MinizError(mz_zip_archive* zip) {
  const char* text = mz_zip_get_error_string(mz_zip_get_last_error(zip));
  return std::string("miniz: ") + (text ? text : "unknown error");
}

bool IsValidUtf8(std::string_view s) {
  for (size_t i = 0; i < s.size();) {
    const unsigned char c = static_cast<unsigned char>(s[i]);
    if (c < 0x80u) {
      ++i;
      continue;
    }
    size_t len = 0;
    uint32_t cp = 0;
    if ((c & 0xE0u) == 0xC0u) {
      len = 2; cp = c & 0x1Fu;
    } else if ((c & 0xF0u) == 0xE0u) {
      len = 3; cp = c & 0x0Fu;
    } else if ((c & 0xF8u) == 0xF0u) {
      len = 4; cp = c & 0x07u;
    } else {
      return false;
    }
    if (i + len > s.size()) return false;
    for (size_t j = 1; j < len; ++j) {
      const unsigned char b = static_cast<unsigned char>(s[i + j]);
      if ((b & 0xC0u) != 0x80u) return false;
      cp = (cp << 6) | (b & 0x3Fu);
    }
    if ((len == 2 && cp < 0x80u) || (len == 3 && (cp < 0x800u || (cp >= 0xD800u && cp <= 0xDFFFu))) ||
        (len == 4 && (cp < 0x10000u || cp > 0x10FFFFu))) {
      return false;
    }
    i += len;
  }
  return true;
}

constexpr const char* kNotAZip = "the file is not a readable zip";

// Final review Minor 3. The game declares no long-path support, so Windows refuses a file path of kMaxPath UTF-16 units
// or more (MAX_PATH counts the terminating NUL) and a folder path of kMaxFolderPath or more (MAX_PATH - 12) unless the
// path carries the "\\?\" prefix. A deep game folder then fails every unpack the same way; the detail names that cause
// instead of the bare "could not be written". folder_failed: creating out_path's folder reported an error. log: the
// system's reason. Text fix T2: the player detail carries no number; the cause is typed (kPathTooLong) and the log
// names the path's length N beside the path (the log already names it), so the flow's log line has both.
constexpr size_t kMaxPath = 260;
constexpr size_t kMaxFolderPath = 248;
UnpackResult NotWritten(const std::string& name, const fs::path& out_path, bool folder_failed, std::string log) {
#ifdef _WIN32
  const std::wstring& text = out_path.native();
  const bool prefixed = text.size() >= 4 && text[0] == L'\\' && text[1] == L'\\' && text[2] == L'?' && text[3] == L'\\';
  const size_t folder_length = out_path.parent_path().native().size();
  const bool file_too_long = text.size() >= kMaxPath;
  const bool folder_too_long = folder_failed && folder_length >= kMaxFolderPath;
  if (!prefixed && (file_too_long || folder_too_long)) {
    // review M4: the log names the length that decided (the file's, else its folder's)
    const std::string length = file_too_long ? "the path is " + std::to_string(text.size()) + " characters"
                                             : "its folder is " + std::to_string(folder_length) + " characters";
    UnpackResult r{UnpackResult::Outcome::kRefused, "the game folder's path is too long",
                   std::move(log) + "; " + length +
                       ", too long for Windows without long-path support (a file path must stay under " +
                       std::to_string(kMaxPath) + ", its folder under " + std::to_string(kMaxFolderPath) + ")"};
    r.cause = FailCause::kPathTooLong;
    return r;
  }
#else
  (void)out_path;
  (void)folder_failed;
#endif
  return UnpackResult{UnpackResult::Outcome::kRefused, name + ": could not be written", std::move(log)};
}

UnpackResult Unpack(const Package& package, const fs::path& zip, const fs::path& target_dir, const Pin& pin,
                    const std::function<bool()>& cancelled, const std::function<void(uint32_t, uint32_t)>& progress) {
  using Outcome = UnpackResult::Outcome;
  const auto refused = [](std::string detail, std::string log) {
    return UnpackResult{Outcome::kRefused, std::move(detail), std::move(log)};
  };

  std::string error;
  if (!RemoveTreeNoLinks(target_dir, &error)) return refused("the old unpack folder could not be removed", error);

  std::ifstream in(zip, std::ios::binary);
  if (!in) return refused(kNotAZip, "cannot open " + Utf8(zip));
  in.seekg(0, std::ios::end);
  const std::streamoff size = in.tellg();
  if (size <= 0) return refused(kNotAZip, "cannot read the size of " + Utf8(zip));

  mz_zip_archive archive;
  std::memset(&archive, 0, sizeof(archive));
  archive.m_pRead = ReadAt;
  archive.m_pIO_opaque = &in;
  if (!mz_zip_reader_init(&archive, mz_uint64(size), 0)) return refused(kNotAZip, MinizError(&archive));
  const ReaderEnd end{&archive};

  const mz_uint count = mz_zip_reader_get_num_files(&archive);
  if (count != pin.files) {
    return refused("the file count is wrong",
                   "the zip has " + std::to_string(count) + " entries, the pin " + std::to_string(pin.files));
  }

  std::set<std::string> seen;
  std::unordered_set<std::string> created_dirs;
  uint64_t total = 0;
  uint32_t done = 0;
  for (mz_uint i = 0; i < count; ++i) {
    if (cancelled && cancelled()) return UnpackResult{Outcome::kCancelled, "", ""};

    mz_zip_archive_file_stat st;
    if (!mz_zip_reader_file_stat(&archive, i, &st)) return refused(kNotAZip, MinizError(&archive));
    const mz_uint len = mz_zip_reader_get_filename(&archive, i, nullptr, 0);
    if (len == 0) return refused(kNotAZip, MinizError(&archive));
    std::string name(len, '\0');
    mz_zip_reader_get_filename(&archive, i, name.data(), len);
    name.resize(len - 1);

    const std::string why = EntryProblem(package, name, st.m_external_attr, st.m_is_directory != 0,
                                         st.m_is_supported != 0, st.m_is_encrypted != 0, &seen);
    if (!why.empty()) return refused(name + ": " + why, "");
    if (st.m_uncomp_size > pin.unpacked_bytes - total) {
      return refused(name + ": more data than expected",
                     "entry " + std::to_string(st.m_uncomp_size) + " bytes after " + std::to_string(total) +
                         " of the pin's " + std::to_string(pin.unpacked_bytes));
    }

    if (!IsValidUtf8(name)) {
      return refused(name + ": could not be written", "the name is not valid UTF-8");
    }
    fs::path out_path;
    try {
      // make_preferred (final review Minor 1, T3-m1's rule): the name's '/' become '\' on Windows, so the native string
      // holds no '/', which a "\\?\" game folder would read as part of a name.
      out_path = (target_dir / PathFromUtf8(name)).make_preferred();
    } catch (const std::exception& e) {
      return refused(name + ": could not be written", std::string("the name is not a path: ") + e.what());
    }
    std::error_code ec;
    const fs::path parent_dir = out_path.parent_path();
    const std::string parent_key = Utf8(parent_dir);
    if (created_dirs.find(parent_key) == created_dirs.end()) {
      fs::create_directories(parent_dir, ec);
      if (!ec) created_dirs.insert(parent_key);
    }
    // The target starts empty and EntryProblem refuses ASCII case duplicates, so a file already there is a name the
    // file system folds onto an earlier entry's (a case pair outside ASCII, a short 8.3 name): never overwritten.
    std::error_code exists_ec;
    if (fs::exists(fs::symlink_status(out_path, exists_ec))) {
      return refused(name + ": a duplicate name", Utf8(out_path) + " already exists");
    }
    std::ofstream out(out_path, std::ios::binary | std::ios::trunc);
    if (!out) {
      return NotWritten(name, out_path, bool(ec),
                        "cannot create " + Utf8(out_path) + (ec ? ": " + ec.message() : std::string()));
    }

    EntrySink sink;
    sink.out = &out;
    sink.cancelled = &cancelled;
    sink.total = &total;
    sink.limit = pin.unpacked_bytes;
    const bool ok = mz_zip_reader_extract_to_callback(&archive, i, WriteAt, &sink, 0) != 0;
    out.close();
    if (sink.cancel) return UnpackResult{Outcome::kCancelled, "", ""};
    if (!ok) {
      if (sink.over) return refused(name + ": more data than expected", "the entry's data passed the pin's total");
      if (sink.write_failed) {
        return NotWritten(name, out_path, false, "a write to " + Utf8(out_path) + " failed");
      }
      return refused(name + ": damaged", MinizError(&archive));
    }
    if (!out) return NotWritten(name, out_path, false, "closing " + Utf8(out_path) + " failed");
#ifndef _WIN32
    const uint32_t unix_mode = (st.m_external_attr >> 16) & 0xFFFFu;
    if ((unix_mode & 0111u) != 0) {
      std::error_code perm_ec;
      fs::permissions(out_path, fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec,
                      fs::perm_options::add, perm_ec);
    }
#endif

    ++done;
    if (progress) progress(done, pin.files);
  }

  if (total != pin.unpacked_bytes) {
    return refused("the unpacked size is wrong",
                   std::to_string(total) + " bytes unpacked, the pin says " + std::to_string(pin.unpacked_bytes));
  }
  const std::optional<Marker> marker = ReadMarker(package, target_dir / package.folder);
  if (!marker || marker->content_id != pin.content_id) {
    return refused("the " + std::string(package.marker) + " marker does not match",
                   marker ? "marker content_id " + marker->content_id : std::string("no readable marker"));
  }
  const fs::path required = RequiredFile(package, target_dir);
  std::error_code ec;
  if (!fs::is_regular_file(fs::symlink_status(required, ec))) {
    return refused(std::string(package.required_name) + " is missing", Utf8(required) + " is not a regular file");
  }
#ifndef _WIN32
  fs::permissions(required, fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec,
                  fs::perm_options::add, ec);
#endif
  return UnpackResult{Outcome::kOk, "", ""};
}

}  // namespace

UnpackResult UnpackImporter(const fs::path& zip, const fs::path& target_dir, const Pin& pin,
                            const std::function<bool()>& cancelled,
                            const std::function<void(uint32_t, uint32_t)>& progress) {
  return UnpackPackage(kImporterPackage, zip, target_dir, pin, cancelled, progress);
}

UnpackResult UnpackPackage(const Package& package, const fs::path& zip, const fs::path& target_dir, const Pin& pin,
                           const std::function<bool()>& cancelled,
                           const std::function<void(uint32_t, uint32_t)>& progress) {
  UnpackResult result;
  try {
    result = Unpack(package, zip, target_dir, pin, cancelled, progress);
  } catch (const std::exception& e) {
    result = UnpackResult{UnpackResult::Outcome::kRefused, "an unexpected error", e.what()};
  } catch (...) {
    result = UnpackResult{UnpackResult::Outcome::kRefused, "an unexpected error", "unknown exception"};
  }
  if (result.outcome != UnpackResult::Outcome::kOk) {
    std::string error;
    if (!RemoveTreeNoLinks(target_dir, &error)) {
      result.log += (result.log.empty() ? "" : "; ") + std::string("removing the unpack folder: ") + error;
    }
  }
  return result;
}

}  // namespace doa4::doa2u_importer
