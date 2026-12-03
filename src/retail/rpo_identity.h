// Real online, milestone 1: the player's identity file and the name rules.
//
// The file is <UserData()>/online/identity (the caller builds that path; nothing here builds a path from a value read
// from the file or the network). Text, one "key=value" per line, written with LF:
//   v=1
//   seed=<64 hex digits: the Ed25519 seed (rpo::crypto)>
//   name=<the player's name>
//   number=<decimal player number; 0 = never signed in>
//
// LoadOrCreateIdentity:
// - a missing file (fs::symlink_status not_found: a link, even a dangling one, counts as existing) is created (its
//   folder too): seed from crypto::OsRandom, name "PLAYER" plus 4 digits from OsRandom, number 0; *error = kNone. If
//   the folder, the randomness or the write fails: kCannotCreate. The new file is committed WITHOUT replacing: if
//   another process created the file after the check, ours is dropped and the file that now exists is loaded. The
//   commit is a hard link on POSIX (a no-replace move on Windows). Where the folder has no hard links (link() fails
//   with EPERM, ENOTSUP, EOPNOTSUPP, ENOSYS or EXDEV: FAT, exFAT, some FUSE or SMB mounts) it falls back to
//   renameat2(RENAME_NOREPLACE) where the system has it, else to a rename checked by symlink_status first (a narrow
//   window remains there: a file created between the check and the rename is replaced).
// - a file that exists but cannot be read (a link whose target is missing or not a regular file, not a regular file,
//   cannot be opened or read): kUnreadable. The file is read and closed before it is parsed.
// - a file that does not parse: kMalformed. The reader accepts LF and CR LF line ends and skips empty lines. Malformed:
//   a line without '=', a key other than v / seed / name / number, a key given twice, a missing key, v other than 1,
//   a seed that is not exactly 64 hex digits (either case), a number that is not 1 to 10 decimal digits or is neither
//   0 nor a ValidNumber (rpo_addr.h), a file over kIdentityMaxBytes.
// - in each error case the file is NEVER written and an empty Identity is returned: the mode does not start.
// - the name read from the file passes SanitiseName (a hand-edited "kasumi!" loads as "kasumi"); the file is not
//   rewritten by a load.
// - a leftover temp file (<file>.<16 hex>.tmp from an interrupted save, or the older <file>.tmp) is never read and
//   never removed (it may be another process's save in flight).
//
// SaveIdentity writes a temp file of its own beside the file, <file>.<16 hex from OsRandom>.tmp, created exclusively
// (never shared with another save), flushes it to the disk (FlushFileBuffers on Windows, fsync on POSIX) and then
// renames it over the file (POSIX: then fsyncs the folder). Any failure before the rename removes the temp file and
// leaves the old file as it was; SaveIdentity then returns false. It refuses (false, nothing written) an Identity that
// a load would not give back unchanged: a name that fails ValidName, a number neither 0 nor ValidNumber.
//
// The name rules (the Xbox 360 gamertag rule; server limits plan Task 9; the server's names.Check accepts the same
// shape; the server's blocked list, matched against the folded name, is applied at sign-in and can still refuse a
// ValidName):
// - TypedName (what a player may type): 1 to 15 bytes, each A-Z, a-z, 0-9 or space; the first byte a letter; the last
//   byte not a space; no two spaces in a row. Case is kept, never folded.
// - ValidName (a stored name: SaveIdentity's check): the same, except that the first byte may also be a digit (never a
//   space). Every A-Z / 0-9 name of 1 to 15 bytes (the older rule) is a ValidName.
// - SanitiseName, in this order: (1) keep the bytes A-Z, a-z, 0-9 and space, drop every other byte (case kept); (2)
//   fold each run of spaces to one; (3) drop a leading and a trailing space; (4) cut to 15 bytes; (5) drop a trailing
//   space again; (6) "PLAYER" when empty. So "kasumi!" gives "kasumi", "ab-c" gives "abc", "  Dw   Test  " gives
//   "Dw Test". Invariant: ValidName(SanitiseName(x)) for every x, and SanitiseName of its own result changes nothing.
//
// No function keeps state (except the test seam below); the file functions touch only the given path, their own temp
// sibling and the folder.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "rpo_crypto.h"

namespace doa4::rpo {

inline constexpr size_t kIdentityMaxBytes = 4096;

struct Identity {
  crypto::Key32 seed{};
  std::string name;
  uint32_t number = 0;  // 0 = never signed in
  bool operator==(const Identity&) const = default;
};

enum class IdentityError { kNone, kUnreadable, kMalformed, kCannotCreate };

Identity LoadOrCreateIdentity(const std::filesystem::path& file, IdentityError* error);
// Task 17 (ruling R169): LoadOrCreateIdentity's reading half, which never creates or writes anything. A file that
// exists and loads: its Identity (the name SanitiseName'd), *error = kNone. Otherwise std::nullopt with *error =
// kUnreadable (a MISSING file included, and every case LoadOrCreateIdentity calls kUnreadable) or kMalformed (as
// LoadOrCreateIdentity). `error` may be null.
std::optional<Identity> ReadIdentity(const std::filesystem::path& file, IdentityError* error);
bool SaveIdentity(const std::filesystem::path& file, const Identity& identity);

bool TypedName(std::string_view name);
bool ValidName(std::string_view name);
std::string SanitiseName(std::string_view name);

// Task 16a (ruling R126): replaces `file` with `bytes` the way SaveIdentity does (a temp file of its own beside it,
// <file>.<16 hex from OsRandom>.tmp, created exclusively and flushed to the disk, then renamed over the file; POSIX:
// then the folder is fsynced). Any failure before the rename removes the temp file and leaves the old file as it was;
// it then returns false. On Windows a read-only `file` is not replaced (false). Used by rpo_unsent.cpp.
bool ReplaceFileBytes(const std::filesystem::path& file, std::string_view bytes);

// TEST SEAM (tests/host/rpo_identity_host_test.cpp and rpo_unsent_host_test.cpp only; production never sets it). Every
// save, the creation's included, and every ReplaceFileBytes, calls the hook at kSynced (the temp file is written and flushed to the disk, still open) and at
// kBeforeCommit (the temp file is closed; the rename or the no-replace commit is next). A hook returning false makes
// that step fail as the OS call would (the save removes its temp file and fails). Set it only while no save runs.
namespace detail {
enum class SaveStage { kSynced, kBeforeCommit };
using SaveHook = std::function<bool(SaveStage stage, const std::filesystem::path& tmp, const std::filesystem::path& file)>;
void SetSaveHookForTest(SaveHook hook);
// The creation's no-replace commit (see LoadOrCreateIdentity): the hook runs in place of its first step (POSIX: link();
// Windows: the no-replace move). nullopt: the real step runs. A value: the step does NOT run and reports that errno
// value: EEXIST = the file exists; EPERM, ENOTSUP, EOPNOTSUPP, ENOSYS, EXDEV = no hard links here, so the fallback
// runs; any other = failure. Set it only while no save runs.
using LinkHook = std::function<std::optional<int>(const std::filesystem::path& tmp, const std::filesystem::path& file)>;
void SetLinkHookForTest(LinkHook hook);
}  // namespace detail

}  // namespace doa4::rpo
