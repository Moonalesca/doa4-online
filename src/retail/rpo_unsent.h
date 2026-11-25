// Real online, milestone 1: the unsent stats writes file (plan Task 16a, ruling R126; design 7.7 "The game keeps unsent
// writes in a small file under the user folder and retries until acked, across restarts").
//
// The file is <UserData()>/online/unsent_stats.bin (rpo_live.h UnsentFile; the caller builds the path; nothing here
// builds a path from a value read from the file or the network). It is a list of records, oldest first, each:
//   u32 length (little-endian, kMinBody .. wire::kMaxFrameBody), the STATS_WRITE body (WIRE.md W1 type 30),
//   u32 = the low 32 bits of XXH3_64bits(body) (little-endian).
// Load reads the file and stops at the first record that is short, has a length outside those bounds or fails its
// check, and at kMaxRecords whole records; when it stopped before the end of the file, the file is rewritten to hold only
// the whole records before that point. A missing file is 0 records (nothing is made). Load first removes the leftover temp
// files of the file's own rewrites (<file name>.<16 lowercase hex>.tmp in the same folder; no other name), then reads the
// file itself: an interrupted rewrite leaves the old file whole. A file that exists but cannot be read (held by another
// program, a sync client, a second copy) is "could not tell", never "empty" (fix round 1, F1, ruling R134): Load gives 0
// records (logged, counted unreadable) and from then on every Append and Acked first tries to read the file again; while
// it still cannot be read NOTHING is written to it (the list lives in memory and is still sent); the first time it can,
// its records are taken in once, before this run's (a record both hold kept once; at most kMaxRecords: this run's newest
// past the cap are dropped, counted full and named in one log line, fix round 2 H2), and the whole file is rewritten. A write_id the server already applied answers 1 when sent again: a record kept twice stays harmless.
// Append adds a record at the end of the list and of the file (one record appended in place and flushed to the disk; a
// torn append is Load's cut case); it refuses (false, counted) a body outside kMinBody .. kMaxFrameBody and the 257th
// record (the list holds at most kMaxRecords; counted "full", logged; that write is never sent, D18).
// Acked removes the oldest record whose body starts with the write_id and rewrites the whole file.
// Every whole-file rewrite goes through rpo_identity.h ReplaceFileBytes (a temp file of its own and a rename). A failed
// file write keeps the list in memory as it now is (its records are still sent), is logged and counted, and makes the next
// change rewrite the whole file instead of appending (so a record is never appended behind a file that does not hold the
// list: after a failed repair a torn record would hide it). On Windows a read-only file is a failed rewrite: the old file
// stays, and an acked record may come back at the next run (the server answers it 1).
//
// Threads: Load runs before Client::Start (rpo_live.cpp AtPostSetup, no other thread yet); after Start only the client's
// thread calls Append, Acked and All (rpo_client.h StatsOutbox). No lock.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

#include "rpo_client.h"

namespace doa4::rpo {

class Unsent : public StatsOutbox {
 public:
  static constexpr size_t kMaxRecords = 256;
  static constexpr size_t kMinBody = 25;  // the smallest STATS_WRITE body: write_id[16], u64 xuid, u8 n_views 0

  struct Counters {
    uint32_t full = 0;            // Append refused: kMaxRecords held
    uint32_t bad_bodies = 0;      // Append refused: a body outside kMinBody .. wire::kMaxFrameBody
    uint32_t write_failures = 0;  // an append or a rewrite that failed (the list kept)
    uint32_t cut = 0;             // Loads that stopped before the end of the file
    uint32_t unknown_acks = 0;    // Acked of a write_id no record has
    uint32_t unreadable = 0;      // Loads of a file that exists and could not be read
  };

  explicit Unsent(std::filesystem::path file, Log log = {});

  size_t Load();
  bool Append(std::span<const uint8_t> body) override;
  void Acked(std::span<const uint8_t, 16> write_id) override;
  std::vector<std::vector<uint8_t>> All() const override;
  Counters counters() const { return counters_; }

 private:
  enum class Read { kMissing, kRead, kUnreadable };
  Read ReadRecords(std::vector<std::vector<uint8_t>>* out, uintmax_t* trailing) const;
  bool Adopt();    // F1: false while the file that Load could not read still cannot be read
  bool Rewrite();  // the whole list through ReplaceFileBytes; false (logged, counted) on failure
  void Say(const std::string& line) const;

  std::filesystem::path file_;
  Log log_;
  std::vector<std::vector<uint8_t>> records_;
  bool file_matches_ = true;  // the file holds exactly records_ (false after a failed write)
  bool unread_ = false;       // F1: the file exists and Load could not read it; never written while so
  Counters counters_;
};

}  // namespace doa4::rpo
