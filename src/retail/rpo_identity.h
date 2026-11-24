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
// - a missing file is created (its folder too): seed from crypto::OsRandom, name "PLAYER" plus 4 digits from OsRandom,
//   number 0; *error = kNone. If the folder, the randomness or the write fails: kCannotCreate.
// - a file that exists but cannot be read (not a regular file, cannot be opened or read): kUnreadable.
// - a file that does not parse: kMalformed. The reader accepts LF and CR LF line ends and skips empty lines. Malformed:
//   a line without '=', a key other than v / seed / name / number, a key given twice, a missing key, v other than 1,
//   a seed that is not exactly 64 hex digits (either case), a number that is not 1 to 10 decimal digits or is neither
//   0 nor a ValidNumber (rpo_addr.h), a file over kIdentityMaxBytes.
// - in each error case the file is NEVER written and an empty Identity is returned: the mode does not start.
// - the name read from the file passes SanitiseName (a hand-edited "kasumi!" loads as "KASUMI"); the file is not
//   rewritten by a load.
// - a leftover temp file (<file>.tmp, from an interrupted SaveIdentity) is never read.
//
// SaveIdentity writes <file>.tmp beside the file and renames it over the file. It refuses (false, nothing written) an
// Identity that a load would not give back unchanged: a name that fails ValidName, a number neither 0 nor ValidNumber.
//
// ValidName: 1 to 15 bytes, each A-Z or 0-9 (no case folding). SanitiseName: upper-cases a-z first, then drops every
// byte outside A-Z / 0-9, then cuts at 15; "PLAYER" when nothing is left (so "kas umi" and "kasumi!" give "KASUMI",
// "ab-c" gives "ABC").
//
// No function keeps state; the file functions touch only the given path and its .tmp sibling (and the folder).
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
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
bool SaveIdentity(const std::filesystem::path& file, const Identity& identity);

bool ValidName(std::string_view name);
std::string SanitiseName(std::string_view name);

}  // namespace doa4::rpo
