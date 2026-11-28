// The DOA2U one-pick import's disc extract. See doa4_doa2u_import_disc.h.

#include "doa4_doa2u_import_disc.h"

#include <algorithm>
#include <fstream>
#include <optional>
#include <string_view>
#include <system_error>
#include <vector>

#include "doa4_utf8.h"

namespace doa4::doa2u_import {

namespace fs = std::filesystem;

namespace {

char Lower(char c) { return (c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c; }

std::string LowerCopy(std::string_view s) {
  std::string out(s);
  for (char& c : out) c = Lower(c);
  return out;
}

bool SameNoCase(std::string_view a, std::string_view b) { return LowerCopy(a) == LowerCopy(b); }

// The last '/'-separated part of a disc path, and the folder before it ("" for the root).
std::string_view BaseName(std::string_view path) {
  const size_t slash = path.rfind('/');
  return slash == std::string_view::npos ? path : path.substr(slash + 1);
}
std::string_view Folder(std::string_view path) {
  const size_t slash = path.rfind('/');
  return slash == std::string_view::npos ? std::string_view() : path.substr(0, slash);
}

// The folder's parts with case folded: the key of a depth-first walk sorted by name, a folder before what it holds.
std::vector<std::string> WalkKey(std::string_view folder) {
  std::vector<std::string> parts;
  size_t start = 0;
  while (!folder.empty() && start <= folder.size()) {
    const size_t slash = folder.find('/', start);
    parts.push_back(LowerCopy(folder.substr(start, slash == std::string_view::npos ? slash : slash - start)));
    if (slash == std::string_view::npos) break;
    start = slash + 1;
  }
  return parts;
}

// The "files by name" walk: every file entry whose own name is `name` (ASCII case ignored), at any depth.
std::vector<const xdvdfs::Entry*> FilesNamed(const xdvdfs::Volume& volume, std::string_view name) {
  std::vector<const xdvdfs::Entry*> out;
  for (const auto& e : volume.entries) {
    if (!e.folder && SameNoCase(BaseName(e.path), name)) out.push_back(&e);
  }
  return out;
}

// The file `name` directly in `folder` (ASCII case ignored), or null.
const xdvdfs::Entry* FileIn(const xdvdfs::Volume& volume, std::string_view folder, std::string_view name) {
  const std::string path = folder.empty() ? std::string(name) : std::string(folder) + "/" + std::string(name);
  return xdvdfs::FindFile(volume, path);
}

struct Planned {
  const xdvdfs::Entry* entry;
  std::string name;  // the name it gets in the target (the importer's spelling)
};

DiscResult Result(DiscResult::Outcome outcome, std::string detail) { return {outcome, std::move(detail)}; }

std::string ErrorText(const std::error_code& ec) { return ec ? " (" + ec.message() + ")" : std::string(); }

}  // namespace

DiscResult ExtractDoa2uFiles(const fs::path& image, const fs::path& target_dir, std::function<bool()> cancelled,
                             std::function<void(uint64_t, uint64_t)> progress, uint64_t chunk) {
  xdvdfs::FileSource source;
  if (!source.Open(image)) return Result(DiscResult::kReadError, Utf8(image) + ": the disc image cannot be opened");
  return ExtractDoa2uFilesFrom(source, Utf8(image), target_dir, std::move(cancelled), std::move(progress), chunk);
}

DiscResult ExtractDoa2uFilesFrom(xdvdfs::Source& source, const std::string& image_name, const fs::path& target_dir,
                                 std::function<bool()> cancelled, std::function<void(uint64_t, uint64_t)> progress,
                                 uint64_t chunk) {
  if (chunk == 0) chunk = kDiscChunk;
  xdvdfs::Error error = xdvdfs::Error::kNone;
  const std::optional<xdvdfs::Volume> volume = xdvdfs::ReadVolume(source, &error);
  if (!volume) {
    if (error == xdvdfs::Error::kNotXbox) return Result(DiscResult::kNotDoa2u, image_name + ": not an Xbox disc image");
    return Result(DiscResult::kReadError, image_name + ": the disc's file tables cannot be read (damaged)");
  }

  // The afs folder: of the folders holding datadvd.afs, the first in a depth-first walk sorted by name.
  const std::vector<const xdvdfs::Entry*> dvds = FilesNamed(*volume, "datadvd.afs");
  if (dvds.empty()) return Result(DiscResult::kNotDoa2u, image_name + ": no datadvd.afs on this disc");
  const xdvdfs::Entry* dvd = *std::min_element(dvds.begin(), dvds.end(), [](const auto* a, const auto* b) {
    return WalkKey(Folder(a->path)) < WalkKey(Folder(b->path));
  });
  const std::string folder(Folder(dvd->path));
  const std::string shown = folder.empty() ? std::string("the disc's root") : folder;

  std::vector<Planned> plan = {{dvd, "datadvd.afs"}};
  for (const char* name : {"datahdd.afs", "datahdd2.afs"}) {
    const xdvdfs::Entry* e = FileIn(*volume, folder, name);
    if (!e) return Result(DiscResult::kNotDoa2u, image_name + ": " + name + " is not beside datadvd.afs in " + shown);
    plan.push_back({e, name});
  }
  const xdvdfs::Entry* xbe = nullptr;
  std::string xbe_name;
  for (const std::string& where : {folder, std::string()}) {
    for (const char* name : {"DOA2.xbe", "default.xbe"}) {
      if (!xbe && (xbe = FileIn(*volume, where, name)) != nullptr) xbe_name = name;
    }
    if (xbe) break;
  }
  if (!xbe) {
    return Result(DiscResult::kNotDoa2u,
                  image_name + ": DOA2.xbe (or default.xbe) is in neither " + shown + " nor the disc's root");
  }
  plan.push_back({xbe, xbe_name});

  const fs::path out = target_dir / "DOA2";
  std::error_code ec;
  fs::create_directories(out, ec);
  if (ec || !fs::is_directory(out, ec)) {
    return Result(DiscResult::kNoWriteAccess, Utf8(out) + ": the folder cannot be made" + ErrorText(ec));
  }

  uint64_t total = 0, done = 0;
  for (const Planned& p : plan) total += p.entry->size;
  std::vector<char> buffer(size_t(std::min<uint64_t>(chunk, std::max<uint64_t>(total, 1))));  // no more than needed
  for (const Planned& p : plan) {
    const fs::path final_path = out / p.name;
    std::error_code size_ec;
    if (fs::is_regular_file(final_path, size_ec) && fs::file_size(final_path, size_ec) == p.entry->size && !size_ec) {
      done += p.entry->size;  // kept: a file already there at the disc file's size
      if (progress) progress(done, total);
      continue;
    }
    const fs::path part = out / (p.name + ".part");
    std::ofstream file(part, std::ios::binary | std::ios::trunc);
    if (!file) return Result(DiscResult::kNoWriteAccess, Utf8(part) + ": the file cannot be created");
    for (uint64_t at = 0; at < p.entry->size;) {
      if (cancelled && cancelled()) return Result(DiscResult::kCancelled, Utf8(final_path) + ": cancelled while copying");
      const size_t n = size_t(std::min<uint64_t>(buffer.size(), p.entry->size - at));
      if (!source.Read(p.entry->offset + at, buffer.data(), n)) {
        return Result(DiscResult::kReadError, image_name + ": " + p.entry->path + " cannot be read");
      }
      file.write(buffer.data(), std::streamsize(n));
      if (!file) return Result(DiscResult::kNoWriteAccess, Utf8(part) + ": the file cannot be written");
      at += n;
      done += n;
      if (progress) progress(done, total);
    }
    file.close();
    if (!file) return Result(DiscResult::kNoWriteAccess, Utf8(part) + ": the file cannot be written");
    if (p.entry->size == 0 && progress) progress(done, total);
    std::error_code rename_ec;
    fs::rename(part, final_path, rename_ec);
    if (rename_ec) {
      return Result(DiscResult::kNoWriteAccess,
                    Utf8(part) + ": cannot be renamed to " + p.name + ErrorText(rename_ec));
    }
  }
  return Result(DiscResult::kOk, Utf8(out));
}

}  // namespace doa4::doa2u_import
