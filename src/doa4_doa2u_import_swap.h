// The DOA2U one-pick import's swap at start (one-pick spec 4.5, plan Task 4). The importer's --from-game mode stops at
// N + M (it never renames C, which the running game holds open); the game's next start puts N in place here, in the
// lobby process, outside a session, before InstallLobbyCostumes opens C. Same meaning as importer.py's swap (step 10)
// and its leftover rule for M; this module shares no code with the Python, so the host test pins each row.
//
// The DOA3 import's swap (doa4_doa3_import_swap.h) is this code with "doa3" for "doa2u" in every name.
// The DOA2U stages' (kStageSwap; tools/doa2u_importer/stages/run.py makes the set) is this code with "stages" for
// "costumes" in every name and text, before doa2u_stages::Install opens the set. After a good swap it also removes every
// old set from stages_old but one: the set that was in use until then, or without one the newest. An old set is a folder
// with a name that the swap or the importer gives and with nothing in it but files that a set can have, so one that is
// half removed still counts, and a folder that holds anything else of the player's stays whole. Nothing is removed through
// a link. CountCostumes, CountInstalled and LibrarySize are about the lines of a costume library and mean nothing for a
// set of stages.
//
// Names (importer.py's docstring, step 3 and step 10), under <ud> = user_data:
//   N = <ud>/costumes_work/doa2u.new        the finished library, not yet in place
//   M = <ud>/costumes_work/doa2u.ready      the marker: SHA-1 hex of N/manifest.txt + LF
//   F = <ud>/costumes_work/doa2u.finished   an earlier import's finished library, not yet in place, set aside by the
//                                           game (SetFinishedAside) before it starts another import, whose leftover
//                                           rule would move N to costumes_old
//   FM = <ud>/costumes_work/doa2u.finished.ready   F's marker, as M is N's
//   C = <ud>/costumes/doa2u                 the library the game loads
//   the archive = <ud>/costumes_old/doa2u-<stamp>[-n], <stamp> local time YYYYMMDD-HHMMSS, -1, -2, ... on a clash
//
// | State                                   | Action                                                                  |
// | N with M matching, its files whole      | costumes/ and costumes_old/ made when absent; C, if any, to the archive; |
// |                                         | N renamed to C; M removed                                               |
// | N with M matching, a file damaged       | N to costumes_old/doa2u.new-<stamp>[-n], then M removed; a text for the |
// |                                         | player, this once (again at the next start when N cannot be moved)      |
// |  and there is no C and no F, or a       | put in place all the same, with a text: the game leaves out only the    |
// |  damaged one                            | outfits whose files are bad (library::Load). An F as well               |
// | N with M matching, a file that is there | nothing moved, no F put in place; a text for the player; the next start |
// |  and cannot be read now, C              | looks again: C is the better one until then                             |
// | the same without C                      | a whole F is put in place and N stays for the next start, with a text;  |
// |                                         | without one N is put in place all the same, with a text                 |
// | N put in place, and there is an F       | first F to costumes_old/doa2u.new-<stamp>[-n], then FM removed: N is    |
// |                                         | newer (an F that cannot be moved only loses FM)                         |
// | no N to put in place (none, unfinished  | F, when FM matches it and its files are whole, is put in place as N     |
// |  or damaged), F                         | would be; a damaged F, or one that cannot be read now, as such an N.    |
// |                                         | Without C, an FM that cannot be read now counts as matching             |
// | M without N; FM without F               | the marker removed                                                      |
// | N without a matching M                  | left alone (logged): the next import's leftover rule handles it         |
// | anything else                           | nothing                                                                 |
// "M matching" is importer.py's rule, byte for byte: M's first 200 bytes, up to the first LF, equal the lowercase hex
// SHA-1 of N/manifest.txt (no LF at all counts as the whole 200 bytes); a missing manifest.txt never matches.
// "Files whole" is LibraryProblem: M proves only the manifest, and a power cut soon after an import can leave the other
// files short or filled with zeros. "Damaged" is a file that is missing or has the wrong size or content, never one that
// cannot be read now. It reads the whole new library once, at the start after an import: about 1.2 s for
// 671 MB in the file cache on a busy PC (measured 2026-12-23), more from a slow disk.
// A non-folder N or C, or a folder M, moves nothing and returns a text naming the path. A failed rename keeps the state
// as it was: when N cannot be renamed to C after C went to the archive, the archive is moved back to C, and when that
// fails too the text says where C now is. Nothing else is touched: not doa2u.ready.tmp* files, not costumes_old's
// contents, nothing outside the four names. Renames never replace an existing path.

#pragma once

#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "doa4_doa2u_stage_names.h"

namespace doa4::doa2u_import {

// A rename that never replaces: false and *why (an OS error text) when `to` exists or the move fails.
using RenameFn = std::function<bool(const std::filesystem::path& from, const std::filesystem::path& to, std::string* why)>;

// Whose costumes or stages: the folder names' first part, and the name in the texts.
struct SwapGame {
  const char* id;
  const char* title;
  const char* root = "costumes";  // the folders: <root>, <root>_work and <root>_old
  const char* noun = "costumes";  // what the texts call them
  const char* unfinished = "moves it to costumes_old";  // what the next import does with an unfinished library
  const char* whole = "library";  // what the texts call one finished import
  // Whether a file of this name can be in one. When given, a good swap removes all but one old one from <root>_old.
  bool (*old_file)(std::string_view name) = nullptr;
  // CompleteSwapAtStartFor's text names a folder without where it is, and the log gets the whole text.
  bool short_names = false;
};
inline constexpr SwapGame kSwapGame = {"doa2u", "DOA2U"};
inline constexpr SwapGame kStageSwap = {"doa2u", "DOA2U", "stages", "stages", "removes it", "set of stages",
                                        doa2u_stages::IsSetFile, true};

struct SwapSeams {
  RenameFn rename;                     // empty: RenameNoReplace
  std::function<std::string()> stamp;  // empty: LocalStamp
};

// "" on success or when there is nothing to do, else a text for the player (UTF-8, the Extras note): what went wrong, or
// that the library put in place is damaged. log gets one line per
// action or decision (may be empty).
std::string CompleteSwapAtStart(const std::filesystem::path& user_data, std::function<void(const std::string&)> log);
std::string CompleteSwapAtStart(const std::filesystem::path& user_data, std::function<void(const std::string&)> log,
                                const SwapSeams& seams);
std::string CompleteSwapAtStartFor(const SwapGame& game, const std::filesystem::path& user_data,
                                   std::function<void(const std::string&)> log, const SwapSeams& seams);

// Called by the import flow just before it starts the importer: a finished library that waits for the next start (N with
// M matching) becomes F and FM, so an import that is then cancelled or fails does not cost it. FM is written before N is
// renamed and M is removed last, so a crash between any two steps leaves a state the table above puts in place. An F
// already there is older and goes to costumes_old/doa2u.new-<stamp>[-n], unless N is not whole and F is not damaged: then
// N is not set aside. "" when done or when there is nothing to set aside, else why not (N, M, F and FM are then as they
// were: an F that was moved before N could not be renamed is moved back).
std::string SetFinishedAside(const SwapGame& game, const std::filesystem::path& user_data,
                             std::function<void(const std::string&)> log, const SwapSeams& seams = {});

// What a library offers in the costume menu.
struct LibrarySize {
  bool Less(const LibrarySize& other) const {
    return other.unread || costumes < other.costumes || looks < other.looks;
  }
  int costumes = 0;  // the `outfit` lines of its manifest.txt (format 2) or its `costume` lines (format 1)
  int looks = 0;     // an outfit's underwear choices times its hairstyle rows (doa4_library.h), 1 for a `costume` line
  bool unread = false;  // CountInstalled: its manifest.txt cannot be read now, so nothing is known to be better
};

// CountCostumes of the library the game has at its next start when no newer import is finished by then: F when FM
// matches it and it is not damaged, else C. nullopt when C is damaged (logged): it is no reason to refuse an import that
// would repair it. A file that cannot be read now (kUnread) is not damage. Reads the library (LibraryProblem), so this
// can take a second or two.
std::optional<LibrarySize> CountInstalled(const SwapGame& game, const std::filesystem::path& user_data,
                                          std::function<void(const std::string&)> log = nullptr);

enum class LibraryState {
  kWhole,
  kDamaged,  // a file is not there, or its size or content is wrong
  kUnread    // a file is there and cannot be opened or read now (a virus scanner or another program holds it)
};
// Whether `path` is there as a file: kDamaged only when the system says that it is not, kUnread when it cannot tell. kWhole
// does not say that it can be read.
LibraryState FileThere(const std::filesystem::path& path);
// The file, open for reading. A folder is not open: Linux would open one, and then every read of it fails, that of an
// istreambuf_iterator with an exception.
std::ifstream OpenFile(const std::filesystem::path& path);
// The bytes of a file, at most `most`: a longer file is cut off there, and kWhole all the same. kDamaged: it is not there. kUnread:
// it is there and cannot be read right now; so is one with a read error in the middle. A file is read whatever it is by now, so
// without `most` it is this much, far above any manifest, report or marker, and a few hundred times less than a PC's memory.
inline constexpr uint64_t kReadNowMost = uint64_t(64) << 20;
struct FileText {
  LibraryState state = LibraryState::kDamaged;
  std::string bytes;
};
FileText ReadNow(const std::filesystem::path& path, uint64_t most = kReadNowMost);
// A library folder against its own manifest.txt: every file a `file <name> <size> <sha1>` line names is there at that
// size (all sizes first), then has that SHA-1. "" when they do, else the first file that does not and why. Lines it does
// not understand are not checked, so a manifest without `file` lines (format 1) passes. *checked, when given: the
// number of files checked. *state, when given: what kind of problem it is.
// `cancelled`, when given, is asked before each file: true ends the check with "the check was stopped" and kUnread.
// `unread`, when given: a file that cannot be read now does not end the check, so that a damaged one after it is found. With
// no damaged one the answer is about the first unreadable one, and *unread is its name (else "").
std::string LibraryProblem(const std::filesystem::path& folder, int* checked = nullptr, LibraryState* state = nullptr,
                           const std::function<bool()>& cancelled = {}, std::string* unread = nullptr);

// One file of a library against its `file` line. SizeProblem only asks for its size, ContentProblem reads it. "" or what is
// wrong, and *state then what kind of problem it is, as LibraryProblem has them.
struct LibraryFile {
  std::string name, sha1;
  uint64_t size = 0;
};
// A manifest's `file <name> <size> <sha1>` line, as doa4_library.cpp's FileLine takes it; nullopt for any other line.
std::optional<LibraryFile> ReadFileLine(const std::string& line);
std::string SizeProblem(const std::filesystem::path& folder, const LibraryFile& file, LibraryState* state = nullptr);
std::string ContentProblem(const std::filesystem::path& folder, const LibraryFile& file, LibraryState* state = nullptr);

// importer.py's M check (leftovers, step 3): see above.
bool MarkerMatches(const std::filesystem::path& marker, const std::filesystem::path& new_folder);

// How much a library folder's manifest.txt lists. nullopt when it has no manifest.txt that can be read.
std::optional<LibrarySize> CountCostumes(const std::filesystem::path& folder);

// importer.py's free_name(folder, base): <folder>/<base>, or the first of <base>-1, <base>-2, ... that does not exist.
std::filesystem::path FreeName(const std::filesystem::path& folder, const std::string& base);

// "%Y%m%d-%H%M%S" of `t`, and of the local time now.
std::string FormatStamp(const std::tm& t);
std::string LocalStamp();

// The retry matches X2's RenameRetrying (doa4_suitconv_job.cpp): a move refused as blocked (Windows ERROR_ACCESS_DENIED
// or ERROR_SHARING_VIOLATION: a scanner or indexer holding a file for a moment) is tried again, 10 tries in all, the wait
// after try k being k * 22 ms (990 ms in all). Any other error, the last blocked one, and every POSIX error fail at once.
inline constexpr int kRenameTries = 10;
inline constexpr int kRenameBackoffMs = 22;
bool RenameNoReplace(const std::filesystem::path& from, const std::filesystem::path& to, std::string* why);

// One move that never replaces: true, or false with *os_error (GetLastError on Windows, errno elsewhere).
using RawMoveFn = std::function<bool(const std::filesystem::path& from, const std::filesystem::path& to, int* os_error)>;
bool RawMove(const std::filesystem::path& from, const std::filesystem::path& to, int* os_error);
// RenameNoReplace with the single move given (the retry's test seam); RenameNoReplace is this with RawMove.
bool RenameNoReplaceWith(const RawMoveFn& raw, const std::filesystem::path& from, const std::filesystem::path& to,
                         std::string* why);

}  // namespace doa4::doa2u_import
