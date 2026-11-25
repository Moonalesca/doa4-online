// The online session trace (F8 mark + session trace, part 1): a fixed ring of per-frame rows, the rule that decides
// which F8 presses go into which file, and the CSV text and file write. Nothing here is sent to the other PC, read by
// the game, or part of any hash: it cannot change sync.
//
// - Ring: kRows rows, storage allocated in the constructor; Push (once per frame hook, game thread) never allocates.
// - Marks: an F8 request taken at frame F marks the row of F and makes a file due at F + kAfter, holding the ring
//   (oldest first) as it stands after that frame's row; presses before then mark rows in the same file. At most
//   kMaxFiles such files a session; past that, presses still mark their row and one limit line is logged.
// - CSV: a fixed header line, '.' as the decimal point whatever the locale (integer text only, std::to_chars), LF line
//   ends, no BOM.
//
// Pure: standard headers only, no Windows or SDK header (tests/host/np_trace_host_test.cpp).

#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace doa4::np::trace {

inline constexpr uint32_t kRows = 720, kAfter = 120, kMaxFiles = 20;

struct Row {                       // one frame hook that reached step (8); all values as the hook saw them
  uint32_t frame = 0;
  uint32_t period_us = 0, det_us = 0, wait_us = 0, net_us = 0, pacer_us = 0, hook_us = 0, hash_us = 0;
  int32_t ahead_centi = 0;         // frames ahead x 100, rounded
  uint32_t ping_us = 0;
  uint32_t delay = 0, holds = 0, out_silence = 0, out_depth = 0;
  uint8_t fight_state = 0;
  uint16_t pad_buttons = 0; uint8_t pad_lt = 0, pad_rt = 0; int16_t pad_lx = 0, pad_ly = 0;
  uint16_t p0_buttons = 0, p1_buttons = 0;
  uint8_t mark = 0;
};

uint32_t ClampUs(double us);       // rounded to nearest; < 0 -> 0; > UINT32_MAX -> UINT32_MAX; NaN -> 0
int32_t Centi(double v);           // v x 100 rounded to nearest, clamped to int32; NaN -> 0

class Ring {                       // storage fixed in the constructor; Push never allocates
 public:
  explicit Ring(size_t capacity = kRows);
  void Push(const Row& row);       // overwrites the oldest when full
  std::vector<Row> Oldest() const; // oldest first; allocates (called only when a file is due)
  size_t size() const;

 private:
  std::vector<Row> rows_;
  size_t next_ = 0;                // the slot the next Push writes
  size_t count_ = 0;
};

struct Step { bool mark_row = false; bool write = false; uint32_t file_frame = 0; bool limit_line = false; };

class Marks {
 public:
  Step Next(uint32_t frame, bool requested);  // once per row, before the row is pushed
  bool TakePendingForEnd();                   // true if a mark was waiting; clears it (no later write)
  uint32_t files() const;                     // trace_f files decided so far

 private:
  bool pending_ = false;
  uint32_t pending_frame_ = 0;
  uint32_t due_ = 0;
  uint32_t files_ = 0;
  bool limit_said_ = false;
};

std::string Header();                              // the header line with its LF
void AppendRow(std::string& out, const Row& row);  // one line with its LF
std::string Csv(const std::vector<Row>& rows);     // Header() + every row
std::string FileName(uint32_t frame, bool at_end); // "trace_f<F>.csv" / "trace_end_f<F>.csv"
std::string SavedLine(const std::string& name, const std::vector<Row>& rows);
    // "trace saved: <name> (frames <first>-<last>, marks <count of mark==1>)"; no rows: "(frames none, marks 0)"
std::string WriteFile(const std::filesystem::path& path, const std::string& text);
    // "" on success; otherwise a one-line reason; never throws. Opens std::ofstream(path, std::ios::binary) with the
    // path object itself (never path.string(): players' folders can hold non-ASCII names); binary keeps LF on Windows.

}  // namespace doa4::np::trace
