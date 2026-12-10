// Unpacks a verified Windows release zip (DOA4-<tag>-Windows-x64.zip) into the updater's staging folder with miniz.
// Only flat top-level SHA256SUMS.txt and ValidUpdateFileName (.exe/.dll) entries are extracted; docs and metadata
// (README-netplay.txt, THIRD_PARTY_NOTICES.md, recomplauncher.json) are skipped. miniz is used through its reader
// callbacks only (MINIZ_NO_STDIO) so wide std::filesystem paths work outside ASCII on Windows.

#include "doa4_updater.h"

#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <string_view>
#include <system_error>

#include "miniz.h"

#ifndef MINIZ_NO_STDIO
#error "build miniz and this file with MINIZ_NO_STDIO: the unpack opens its files itself, through wide paths"
#endif
#ifndef MINIZ_NO_TIME
#error "build miniz and this file with MINIZ_NO_TIME: the same defines must be used on both sides"
#endif

namespace fs = std::filesystem;

namespace doa4::updater {

namespace {

constexpr mz_uint kMaxArchiveEntries = 256;
constexpr uint64_t kMaxUnpackedBytes = uint64_t(1024) << 20;  // 1 GiB cap across all extracted release binaries

std::string LowerAscii(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (char ch : s) out += (ch >= 'A' && ch <= 'Z') ? char(ch - 'A' + 'a') : ch;
  return out;
}

size_t ReadAt(void* opaque, mz_uint64 file_ofs, void* buf, size_t n) {
  auto* in = static_cast<std::ifstream*>(opaque);
  in->clear();
  in->seekg(std::streamoff(file_ofs));
  if (!*in) return 0;
  in->read(static_cast<char*>(buf), std::streamsize(n));
  return size_t(in->gcount());
}

struct EntrySink {
  std::ofstream* out = nullptr;
  uint64_t* total = nullptr;
  uint64_t total_limit = 0;
  uint64_t entry_limit = 0;
  uint64_t written = 0;
  bool cancelled = false;
  bool over = false;
  bool write_failed = false;
};

size_t WriteAt(void* opaque, mz_uint64 file_ofs, const void* buf, size_t n) {
  auto* s = static_cast<EntrySink*>(opaque);
  if (Cancelling()) {
    s->cancelled = true;
    return 0;
  }
  if (file_ofs != s->written) {
    s->write_failed = true;
    return 0;
  }
  if (n > s->entry_limit - s->written || n > s->total_limit - *s->total) {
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

bool IsUnixSymlink(mz_uint32 external_attr) {
  const mz_uint32 mode = (external_attr >> 16) & 0170000u;
  return mode == 0120000u;
}

}  // namespace

bool ExtractWindowsZip(const fs::path& archive_path, const fs::path& dest_dir, std::string* error) {
  auto fail = [&](std::string msg) {
    if (error) *error = std::move(msg);
    return false;
  };
  try {
    std::ifstream in(archive_path, std::ios::binary);
    if (!in) return fail("cannot open archive");
    in.seekg(0, std::ios::end);
    const std::streamoff size = in.tellg();
    if (size <= 0) return fail("archive is empty or unreadable");

    mz_zip_archive archive;
    std::memset(&archive, 0, sizeof(archive));
    archive.m_pRead = ReadAt;
    archive.m_pIO_opaque = &in;
    if (!mz_zip_reader_init(&archive, mz_uint64(size), 0)) return fail("not a readable zip (" + MinizError(&archive) + ")");
    const ReaderEnd end{&archive};

    const mz_uint count = mz_zip_reader_get_num_files(&archive);
    if (count == 0) return fail("archive is empty");
    if (count > kMaxArchiveEntries)
      return fail("archive has too many entries (" + std::to_string(count) + ")");

    std::set<std::string> seen_lower;
    uint64_t total = 0;
    bool got_sums = false;
    for (mz_uint i = 0; i < count; ++i) {
      if (Cancelling()) return fail("the game is closing");

      mz_zip_archive_file_stat st;
      if (!mz_zip_reader_file_stat(&archive, i, &st)) return fail(MinizError(&archive));
      const mz_uint len = mz_zip_reader_get_filename(&archive, i, nullptr, 0);
      if (len <= 1) return fail("archive contains an empty entry name");
      std::string name(len, '\0');
      mz_zip_reader_get_filename(&archive, i, name.data(), len);
      name.resize(len - 1);

      const bool is_sums = (name == kSumsName);
      const bool is_bin = !is_sums && ValidUpdateFileName(name);
      if (!is_sums && !is_bin) continue;  // skip release docs (README-netplay.txt, THIRD_PARTY_NOTICES.md, recomplauncher.json)

      if (st.m_is_directory != 0) return fail(name + " is a directory entry");
      if (IsUnixSymlink(st.m_external_attr)) return fail(name + " is a symlink entry");
      if (st.m_is_encrypted != 0) return fail(name + " is encrypted");
      if (st.m_is_supported == 0) return fail(name + " uses unsupported zip compression");
      if (!seen_lower.insert(LowerAscii(name)).second) return fail(name + " appears twice in archive");

      const uint64_t entry_limit = is_sums ? kMaxSumsBytes : kMaxFileBytes;
      if (st.m_uncomp_size > entry_limit || st.m_uncomp_size > kMaxUnpackedBytes - total)
        return fail(name + " exceeds unpacked size limit");

      const fs::path out_path = dest_dir / name;
      std::error_code ec;
      if (fs::exists(fs::symlink_status(out_path, ec))) return fail(name + " already exists in unpack folder");

      std::ofstream out(out_path, std::ios::binary | std::ios::trunc);
      if (!out) return fail("cannot create " + name);

      EntrySink sink;
      sink.out = &out;
      sink.total = &total;
      sink.total_limit = kMaxUnpackedBytes;
      sink.entry_limit = entry_limit;
      const bool ok = mz_zip_reader_extract_to_callback(&archive, i, WriteAt, &sink, 0) != 0;
      out.flush();
      const bool out_ok = out.good();
      out.close();
      if (sink.cancelled) return fail("the game is closing");
      if (!ok) {
        if (sink.over) return fail(name + " exceeds unpacked size limit");
        if (sink.write_failed) return fail("cannot write " + name);
        return fail("damaged entry " + name + " (" + MinizError(&archive) + ")");
      }
      if (!out_ok || !out) return fail("cannot flush " + name);
      if (is_sums) got_sums = true;
    }

    if (!got_sums) return fail("archive is missing " + std::string(kSumsName));
    return true;
  } catch (const std::exception& e) {
    return fail(e.what());
  } catch (...) {
    return fail("unexpected unpack error");
  }
}

}  // namespace doa4::updater
