// The retail online proof's meeting store (Task 7 round 1, ruling R80): the files two copies of the game share in one
// folder (the copy's DOA4_RP_DIR) to find each other and to keep stats. Standard library only: the host test
// (tests/host/rp_meet_host_test.cpp) builds rp_meet.cpp alone. Nothing here knows what a session's, a player's or a
// view's fields mean: a record is a plain set of keys and values.
//
// On disk (the plan's three kinds of file and no other), under the folder the Store is opened on:
//   players/<id>.txt          a player's record
//   sessions/<session id>.txt a session's record and its QoS data
//   stats/<id>/<view>.txt     one stats view of one player
// An id (player or session) is a 64-bit value written as 16 uppercase hex digits, a view a 32-bit value written as 8
// uppercase hex digits. A reader takes only a name of exactly that form (compared byte for byte with the name the
// folder lists, so on a case-insensitive file system a lowercase name is not read either), and only a regular file.
//
// A file is `key=value` lines, each ended by one LF, no other bytes; the first `=` of a line ends the key. A key is 1 to
// 32 characters of a-z, 0-9 and _; a value is 0 to 8192 characters from 0x20 to 0x7E. A record is at most 64 keys,
// each once. An empty file is an empty record. Keys that begin with _ are the store's own: a caller's record holding
// one is refused, and no reader hands one out. The store's own keys are, in a session's file only:
//   _session=1        the session's record was put (PutSession); without it the file holds QoS data only and the
//                     session is not found
//   _qos=<hex>        the QoS data, uppercase hex, 2 digits a byte (at most 4096 bytes, so at most 8192 digits);
//                     `_qos=` is 0 bytes, no `_qos` line is no QoS data
// A file that breaks any of these rules (a line without `=`, a key outside the rule, a key twice, a byte outside the
// rule, no final LF, more than 64 keys of the caller's, any other _ key, a bad _session or _qos value, more than 1 MiB)
// is "none" for every reader, whole, never in part; the store says why through the sink, one line per file read.
// A file whose read fails after it was opened (Task 2b fix round 1: the bytes read differ from the size the opened
// stream gives, e.g. a byte-range lock held by another handle) is unreadable, never parsed in part: none for a reader
// (StatsMiss::kUnreadable for ReadStats), and a put that reads first (PutSession, PutQos, WriteStats) fails without
// writing, as for an open that is refused. The read itself is not tried again (only a refused open is, by the rule
// below).
//
// A write is two steps: the whole new content goes into a temporary file in the final file's folder, named
//   <final name>.<16 uppercase hex, random per Store>-<decimal count>.tmp   (e.g. 0009000000000001.txt.5A...C3-7.tmp)
// then that file is renamed over the final name (std::filesystem::rename).
//
// THE RETRY RULE (round 3a, reviews I1, m1, m5). A refused rename (on Windows, a reader elsewhere holds the final file
// open), a refused removal in RemoveSession, and a refused open of a file a reader has seen listed (another copy's
// rename replacing it, or another handle holding it) are tried again: at most kRenameTries tries, about
// kRenameSpacingMs apart, none after kRenameBudgetMs from the first, the last at the budget; so a call whose every try
// is refused takes at least kRenameBudgetMs and returns soon after it. Then a put fails with a reason (the temporary
// file removed, the old final file left as it was) and a read is "none" with a sink line. Only a failure that can pass
// is tried again: for a rename or a removal, the Windows codes ERROR_ACCESS_DENIED, ERROR_SHARING_VIOLATION and
// ERROR_LOCK_VIOLATION when the target is not a folder (rp_meet.cpp Transient); for an open, a file that is still a
// regular file. Anything else (a folder in place of the file, the temporary file or its folder gone, a file removed
// since it was listed) returns at once after its one try. The store's folder itself is never created: a missing
// folder, or a file in its place, fails every put. The folders under it (players, sessions, stats/<id>) are created
// when first written.
//
// THREADS AND BLOCKING. One Store may be called from several threads at once: every method takes the Store's own
// mutex for its whole call, retries included (a read-modify-write such as WriteStats' merge is one step for the
// threads of this process). EVERY METHOD DOES FILE I/O and may block: each file it opens or replaces up to about
// kRenameBudgetMs (20 ms) on top of its I/O while another process holds that file (a put that reads first: twice; a
// listing: once per file it reads). It must not be called while the stand-in's own mutex is held (plan, Interfaces:
// "never hold it across a blocking call"). The sink and the test hooks are called with the Store's mutex held: they
// must not call back into the same Store.
//
// NOT PROMISED: two processes writing the same final file at the same moment. The later rename wins whole; a merge into
// a stats view (and a combined write's sum, Task 11 cols round), and PutSession/PutQos keeping the other's part of a
// session file, can overwrite the other writer's update.
// Each copy writes its own player record and its own sessions. A temporary file left by a process that died between
// the two steps stays in the folder (readers never take it).
//
// No method throws: every failure is a result (a Status or Removed with ok false and a reason) or "none" (no value),
// and the reason of a file found malformed or unreadable goes to the sink.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace doa4::rp::meet {

inline constexpr size_t kMaxKeys = 64;
inline constexpr size_t kMaxKeyLength = 32;
inline constexpr size_t kMaxValueLength = 8192;
inline constexpr size_t kMaxQosBytes = 4096;
inline constexpr uint64_t kMaxFileBytes = 1u << 20;  // 1 MiB
// The retry rule (round 3a): one more try than the budget has milliseconds, so that the budget, not the count, ends a
// call whose every try is refused (each wait is at least kRenameSpacingMs): such a call takes at least the budget.
inline constexpr int kRenameTries = 21;
inline constexpr int kRenameSpacingMs = 1;
inline constexpr int kRenameBudgetMs = 20;

using Record = std::map<std::string, std::string>;               // key -> value, each key once
using Filter = std::vector<std::pair<std::string, std::string>>;  // key and value pairs, all must be held
using Sink = std::function<void(std::string_view line)>;          // one line of text, no LF

// A put's result: ok, or not ok with a reason (one line). Nothing was written when not ok.
struct Status {
  bool ok = false;
  std::string reason;
};
// RemoveSession's result: ok when no session file is left (also when there was none); existed says whether a session
// record (one PutSession put) was there.
struct Removed {
  bool ok = false;
  bool existed = false;
  std::string reason;
};
// Why Store::ReadStats gave no record (Task 11 fix round, R148 (1)): kNone it gave one; kEmpty DOA4_RP_STATS=empty (no
// file is read); kNoFile the view has no file; kMalformed its file does not parse; kUnreadable its file could not be
// read (or the read failed with an exception; the store's sink has the line).
enum class StatsMiss { kNone, kEmpty, kNoFile, kMalformed, kUnreadable };

// Store::WriteStats' combine (Task 11 cols round): what a written value becomes, given the value the view's file holds
// for its key. `why` says whether there is an old value (kHeld, then `old` is it) or why not (kNoFile: the view has no
// file; kNoKey: the file does not hold the key; kMalformedFile: the file does not parse and is replaced whole; `old` is
// then empty). It is called with the Store's mutex held, once per key of the record, in key order, after the old file
// is read and before the new one is written: the read, the combine and the write are one step for the threads of this
// process. It must not call back into the same Store.
enum class OldValue { kHeld, kNoFile, kNoKey, kMalformedFile };
using Combine =
    std::function<std::string(const std::string& key, const std::string& written, OldValue why, const std::string& old)>;

// One record of a listing.
struct Entry {
  uint64_t id = 0;
  Record record;
  bool operator==(const Entry&) const = default;
};

// For the host test only: called inside a put between its two steps, after the temporary file is written and closed
// and before the first rename (before_rename), after each refused rename, or refused removal in RemoveSession, with
// its 1-based number (after_failed_rename), and after each refused open of a file a reader reads (after_failed_open,
// round 3a). Empty in the game.
struct TestHooks {
  std::function<void(const std::filesystem::path& temp, const std::filesystem::path& final_file)> before_rename;
  std::function<void(int attempt)> after_failed_rename;
  std::function<void(int attempt)> after_failed_open;
};

class Store {
 public:
  // `folder` is the copy's DOA4_RP_DIR. With `stats_empty` (DOA4_RP_STATS=empty) ReadStats answers none for every
  // view while WriteStats still writes. `sink` receives one line per malformed or unreadable file; it may be empty.
  Store(std::filesystem::path folder, bool stats_empty, Sink sink = {});
  Store(const Store&) = delete;
  Store& operator=(const Store&) = delete;

  // players/<id>.txt. Put replaces the record whole.
  Status PutPlayer(uint64_t id, const Record& record);
  std::optional<Record> GetPlayer(uint64_t id);  // none: no such file, or it is malformed or unreadable
  std::vector<Entry> Players();                  // every readable player record, ascending by id; empty when none

  // sessions/<session id>.txt. PutSession replaces the record whole and keeps the session's QoS data.
  Status PutSession(uint64_t id, const Record& record);
  std::optional<Record> GetSession(uint64_t id);  // none: no record was put (QoS data only), no file, malformed
  // Every session whose record holds every pair of `filter` with an equal value (a key it lacks does not match; the
  // empty filter matches all), ascending by session id. Sessions with QoS data only are never returned.
  std::vector<Entry> FindSessions(const Filter& filter);
  Removed RemoveSession(uint64_t id);  // removes the record and the QoS data with it
  // The look-around fix round (B1): removes, by RemoveSession, every session FindSessions lists whose record holds
  // "host" equal to `index` in decimal (the key rp_session.cpp SessionRecord writes), and returns how many it removed.
  // A session it cannot remove is not counted, and RemoveSession's reason goes to the sink, one line per session; nor
  // is one whose file is gone between the listing and its removal (another copy removed it). It holds no lock between
  // the listing and the removals (each takes the Store's mutex for its own call).
  int RemoveSessionsOfHost(uint32_t index);
  // QoS data of at most kMaxQosBytes bytes, kept in the session's file (before or after PutSession, either order).
  Status PutQos(uint64_t id, std::span<const uint8_t> data);
  // none: no QoS data for this id (not the same as 0 bytes), or the file is malformed.
  std::optional<std::vector<uint8_t>> GetQos(uint64_t id);

  // stats/<id>/<view>.txt. WriteStats merges into the view: the record's keys take its values, a key the record does
  // not carry keeps its value (R80); a merge that would hold more than kMaxKeys keys fails. A view file that does not
  // parse (one malformed line voids it, rp_meet.cpp ReadFile) is replaced whole by the record: then, when
  // `replaced_malformed` is not null, it is set true (false on every other path), so the write's log line can say so.
  // With `combine` (Task 11 cols round) each key takes combine(key, value, ...) in place of the record's value; a
  // combined record that breaks the record rules fails with nothing written.
  Status WriteStats(uint64_t id, uint32_t view, const Record& record, bool* replaced_malformed = nullptr,
                    const Combine& combine = {});
  // none: stats_empty, no view, malformed, unreadable; when `miss` is not null it is set to which (kNone with a record).
  std::optional<Record> ReadStats(uint64_t id, uint32_t view, StatsMiss* miss = nullptr);

  void SetTestHooks(TestHooks hooks);

 private:
  struct Read;
  enum class Kind { kPlayer, kSession, kStats };
  Read ReadFile(const std::filesystem::path& dir, const std::string& name, Kind kind, const std::string& label);
  Status WriteFile(const std::filesystem::path& dir, const std::string& name, const std::string& content,
                   const std::string& label);
  std::vector<Entry> List(const std::filesystem::path& dir, Kind kind, const Filter* filter);
  void Report(const std::string& line);

  std::filesystem::path root_;
  bool stats_empty_ = false;
  Sink sink_;
  std::mutex mu_;
  TestHooks hooks_;
  std::string tag_;
  uint64_t count_ = 0;
};

}  // namespace doa4::rp::meet
