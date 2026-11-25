// The online session trace (see np_trace.h for the contract). Pure: standard headers only.

#include "np_trace.h"

#include <charconv>
#include <cmath>
#include <fstream>
#include <limits>

namespace doa4::np::trace {
namespace {

void AppendUnsigned(std::string& out, uint64_t v) {
  char buf[24];
  const auto r = std::to_chars(buf, buf + sizeof buf, v);
  out.append(buf, r.ptr);
}

void AppendSigned(std::string& out, int64_t v) {
  char buf[24];
  const auto r = std::to_chars(buf, buf + sizeof buf, v);
  out.append(buf, r.ptr);
}

// `v` / 10^digits with exactly `digits` decimals ("0.040" for 40 and 3), from integers only: no float formatting, so
// the decimal point is '.' whatever the locale.
void AppendFixed(std::string& out, uint64_t v, uint64_t scale, int digits) {
  AppendUnsigned(out, v / scale);
  out += '.';
  char buf[24];
  const auto r = std::to_chars(buf, buf + sizeof buf, v % scale);
  out.append(size_t(digits) - size_t(r.ptr - buf), '0');
  out.append(buf, r.ptr);
}

void AppendMs(std::string& out, uint32_t us) { AppendFixed(out, us, 1000, 3); }

void AppendCenti(std::string& out, int32_t centi) {
  const int64_t v = centi;
  if (v < 0) out += '-';
  AppendFixed(out, uint64_t(v < 0 ? -v : v), 100, 2);
}

void AppendHex(std::string& out, uint32_t v, int digits) {
  static constexpr char kDigits[] = "0123456789ABCDEF";
  for (int i = digits - 1; i >= 0; --i) out += kDigits[(v >> (4 * i)) & 0xF];
}

}  // namespace

uint32_t ClampUs(double us) {
  if (!(us > 0.0)) return 0;  // negative, zero and NaN
  if (us >= double(std::numeric_limits<uint32_t>::max())) return std::numeric_limits<uint32_t>::max();
  return uint32_t(std::llround(us));
}

int32_t Centi(double v) {
  const double c = v * 100.0;
  if (std::isnan(c)) return 0;
  if (c >= double(std::numeric_limits<int32_t>::max())) return std::numeric_limits<int32_t>::max();
  if (c <= double(std::numeric_limits<int32_t>::min())) return std::numeric_limits<int32_t>::min();
  return int32_t(std::llround(c));
}

Ring::Ring(size_t capacity) : rows_(capacity) {}

void Ring::Push(const Row& row) {
  if (rows_.empty()) return;
  rows_[next_] = row;
  if (++next_ == rows_.size()) next_ = 0;
  if (count_ < rows_.size()) ++count_;
}

std::vector<Row> Ring::Oldest() const {
  std::vector<Row> out;
  if (count_ == 0) return out;
  out.reserve(count_);
  size_t i = (next_ + rows_.size() - count_) % rows_.size();  // the oldest row's slot
  for (size_t n = 0; n < count_; ++n) {
    out.push_back(rows_[i]);
    if (++i == rows_.size()) i = 0;
  }
  return out;
}

size_t Ring::size() const { return count_; }

Step Marks::Next(uint32_t frame, bool requested) {
  Step s;
  if (requested) {
    s.mark_row = true;
    if (!pending_) {
      if (files_ >= kMaxFiles) {
        s.limit_line = !limit_said_;
        limit_said_ = true;
      } else {
        pending_ = true;
        pending_frame_ = frame;
        due_ = frame + kAfter;
      }
    }
  }
  if (pending_ && frame >= due_) {
    s.write = true;
    s.file_frame = pending_frame_;
    ++files_;
    pending_ = false;
  }
  return s;
}

bool Marks::TakePendingForEnd() {
  const bool was = pending_;
  pending_ = false;
  return was;
}

uint32_t Marks::files() const { return files_; }

std::string Header() {
  return "frame,period_ms,det_ms,wait_ms,net_ms,pacer_ms,hook_ms,hash_ms,ahead,ping_ms,delay,holds,out_silence,"
         "out_depth,fight_state,pad_buttons,pad_lt,pad_rt,pad_lx,pad_ly,p0_buttons,p1_buttons,mark\n";
}

void AppendRow(std::string& out, const Row& row) {
  AppendUnsigned(out, row.frame);
  for (uint32_t us : {row.period_us, row.det_us, row.wait_us, row.net_us, row.pacer_us, row.hook_us, row.hash_us}) {
    out += ',';
    AppendMs(out, us);
  }
  out += ',';
  AppendCenti(out, row.ahead_centi);
  out += ',';
  AppendMs(out, row.ping_us);
  for (uint32_t v : {row.delay, row.holds, row.out_silence, row.out_depth}) {
    out += ',';
    AppendUnsigned(out, v);
  }
  out += ',';
  AppendHex(out, row.fight_state, 2);
  out += ',';
  AppendHex(out, row.pad_buttons, 4);
  out += ',';
  AppendUnsigned(out, row.pad_lt);
  out += ',';
  AppendUnsigned(out, row.pad_rt);
  out += ',';
  AppendSigned(out, row.pad_lx);
  out += ',';
  AppendSigned(out, row.pad_ly);
  out += ',';
  AppendHex(out, row.p0_buttons, 4);
  out += ',';
  AppendHex(out, row.p1_buttons, 4);
  out += ',';
  AppendUnsigned(out, row.mark);
  out += '\n';
}

std::string Csv(const std::vector<Row>& rows) {
  std::string out = Header();
  out.reserve(out.size() + rows.size() * 128);
  for (const Row& r : rows) AppendRow(out, r);
  return out;
}

std::string FileName(uint32_t frame, bool at_end) {
  std::string out = at_end ? "trace_end_f" : "trace_f";
  AppendUnsigned(out, frame);
  out += ".csv";
  return out;
}

std::string SavedLine(const std::string& name, const std::vector<Row>& rows) {
  std::string out = "trace saved: " + name + " (frames ";
  if (rows.empty()) return out + "none, marks 0)";
  size_t marks = 0;
  for (const Row& r : rows)
    if (r.mark == 1) ++marks;
  AppendUnsigned(out, rows.front().frame);
  out += '-';
  AppendUnsigned(out, rows.back().frame);
  out += ", marks ";
  AppendUnsigned(out, marks);
  out += ')';
  return out;
}

std::string WriteFile(const std::filesystem::path& path, const std::string& text) {
  try {
    std::ofstream f(path, std::ios::binary);
    if (!f) return "cannot open the file for writing";
    f.write(text.data(), std::streamsize(text.size()));
    f.close();
    if (!f) return "the write failed";
    return "";
  } catch (...) {
    return "the write failed (exception)";
  }
}

}  // namespace doa4::np::trace
