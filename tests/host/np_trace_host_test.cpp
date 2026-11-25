// Host test for src/net/np_trace.cpp (the online session trace: the per-frame ring, the F8 mark rule and the CSV text
// and file write). Built and run by run_np_trace_test.bat; "np_trace_host_test.exe -v" prints each group before it
// runs.
//
// Every expected text here is typed from the task brief (the header line, the row line, the file names and the saved
// line), not produced by the module. The row fixture's values separate the likeliest wrong formats: 0x1010 reads 4112
// in decimal, 0x0A reads 0a in lower case and 10 in decimal, 0x0010 reads 10 unpadded, -25 centi reads 0.25 when the sign
// is lost with the zero whole part, or 0.-25 when the sign stays on the fraction. The locale group sets a comma-decimal locale and shows printf obeys it,
// so the row text is shown not to come from printf's float formatting.

#include "../../src/net/np_trace.h"

#include <algorithm>
#include <clocale>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <new>
#include <string>
#include <system_error>
#include <vector>

using namespace doa4::np;

// A counting global allocator: every operator new in this program goes through it (push_never_allocates).
static long long g_allocs = 0;
void* operator new(std::size_t n) {
  ++g_allocs;
  if (void* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

static int g_checks = 0;
static int g_failures = 0;
static bool g_verbose = false;
static const char* g_group = "";
#define CHECK(...)                                                                        \
  do {                                                                                    \
    ++g_checks;                                                                           \
    if (!(__VA_ARGS__)) {                                                                 \
      std::printf("FAIL %s:%d [%s]: %s\n", __FILE__, __LINE__, g_group, #__VA_ARGS__);    \
      std::fflush(stdout);                                                                \
      ++g_failures;                                                                       \
    }                                                                                     \
  } while (0)

static void Group(const char* name) {
  g_group = name;
  if (g_verbose) {
    std::printf("group %s\n", name);
    std::fflush(stdout);
  }
}

constexpr char kHeader[] =
    "frame,period_ms,det_ms,wait_ms,net_ms,pacer_ms,hook_ms,hash_ms,ahead,ping_ms,delay,holds,out_silence,out_depth,"
    "fight_state,pad_buttons,pad_lt,pad_rt,pad_lx,pad_ly,p0_buttons,p1_buttons,mark";
constexpr char kFixtureLine[] =
    "1234,16.667,1.500,0.250,0.040,0.000,0.812,0.095,-0.25,31.250,2,1,3,2048,0A,1010,255,0,-32768,32767,0010,8000,1\n";
// Column indexes in kHeader.
constexpr size_t kColPeriod = 1, kColAhead = 8;

static trace::Row FixtureRow() {
  trace::Row r;
  r.frame = 1234;
  r.period_us = 16667;
  r.det_us = 1500;
  r.wait_us = 250;
  r.net_us = 40;
  r.pacer_us = 0;
  r.hook_us = 812;
  r.hash_us = 95;
  r.ahead_centi = -25;
  r.ping_us = 31250;
  r.delay = 2;
  r.holds = 1;
  r.out_silence = 3;
  r.out_depth = 2048;
  r.fight_state = 0x0A;
  r.pad_buttons = 0x1010;
  r.pad_lt = 255;
  r.pad_rt = 0;
  r.pad_lx = -32768;
  r.pad_ly = 32767;
  r.p0_buttons = 0x0010;
  r.p1_buttons = 0x8000;
  r.mark = 1;
  return r;
}

static trace::Row RowAt(uint32_t frame, uint8_t mark = 0) {
  trace::Row r;
  r.frame = frame;
  r.mark = mark;
  return r;
}

static std::string Line(const trace::Row& r) {
  std::string s;
  trace::AppendRow(s, r);
  return s;
}

// The text of column `index` in a CSV line ("<missing>" when the line has fewer columns); never throws.
static std::string Field(const std::string& line, size_t index) {
  size_t start = 0;
  for (size_t i = 0; i < index; ++i) {
    const size_t comma = line.find(',', start);
    if (comma == std::string::npos) return "<missing>";
    start = comma + 1;
  }
  const size_t end = line.find_first_of(",\n", start);
  return line.substr(start, end == std::string::npos ? std::string::npos : end - start);
}

// True when rows hold frames first, first + 1, ... in order (true for no rows: callers check the size too).
static bool AscendingFrom(const std::vector<trace::Row>& rows, uint32_t first) {
  for (size_t i = 0; i < rows.size(); ++i)
    if (rows[i].frame != first + i) return false;
  return true;
}

static bool Quiet(const trace::Step& s) { return !s.mark_row && !s.write && !s.limit_line; }

static void TestText() {
  Group("header_is_fixed");
  CHECK(trace::Header() == std::string(kHeader) + "\n");

  Group("row_text_is_exact");
  CHECK(Line(FixtureRow()) == kFixtureLine);
  {
    std::string out = "x";  // AppendRow appends; it does not replace
    trace::AppendRow(out, FixtureRow());
    CHECK(out == std::string("x") + kFixtureLine);
  }

  Group("fixed_point_edges");
  {
    trace::Row r;
    r.ahead_centi = -5;
    CHECK(Field(Line(r), kColAhead) == "-0.05");
    r.ahead_centi = 0;
    CHECK(Field(Line(r), kColAhead) == "0.00");
    r.ahead_centi = 100;
    CHECK(Field(Line(r), kColAhead) == "1.00");
    r.period_us = 4294967295u;
    CHECK(Field(Line(r), kColPeriod) == "4294967.295");
  }

  Group("clamps");
  CHECK(trace::ClampUs(-3.0) == 0);
  CHECK(trace::ClampUs(1.6) == 2);
  CHECK(trace::ClampUs(1e12) == 4294967295u);
  CHECK(trace::ClampUs(std::numeric_limits<double>::quiet_NaN()) == 0);
  CHECK(trace::ClampUs(4294967294.0) == 4294967294u);  // the accept side of the upper clamp
  CHECK(trace::Centi(-0.254) == -25);
  CHECK(trace::Centi(2.506) == 251);
  CHECK(trace::Centi(1e10) == std::numeric_limits<int32_t>::max());
  CHECK(trace::Centi(-1e10) == std::numeric_limits<int32_t>::min());
  CHECK(trace::Centi(std::numeric_limits<double>::quiet_NaN()) == 0);
}

static void TestLocale() {
  Group("locale_does_not_change_text");
  const char* set = std::setlocale(LC_ALL, "de-DE");
  if (set == nullptr) set = std::setlocale(LC_ALL, "de_DE.UTF-8");
  if (set == nullptr) {
    std::printf("locale check: no comma locale on this PC\n");
#ifdef _WIN32
    CHECK(set != nullptr);
#endif
    return;
  }
  char buf[16] = {};
  std::snprintf(buf, sizeof buf, "%.1f", 1.5);
  const std::string line = Line(FixtureRow());
  std::setlocale(LC_ALL, "C");
  CHECK(std::strcmp(buf, "1,5") == 0);  // the locale really moves printf's decimal point
  CHECK(line == kFixtureLine);
}

static void TestRing() {
  Group("ring_partial_and_wrap");
  {
    trace::Ring r;
    CHECK(r.Oldest().size() == 0);
    CHECK(r.size() == 0);
    for (uint32_t f = 0; f < 5; ++f) r.Push(RowAt(f));
    const std::vector<trace::Row> rows = r.Oldest();
    CHECK(r.size() == 5);
    CHECK(rows.size() == 5 && AscendingFrom(rows, 0));
  }
  {
    trace::Ring r;  // the default capacity is kRows = 720
    for (uint32_t f = 0; f <= 724; ++f) r.Push(RowAt(f));
    const std::vector<trace::Row> rows = r.Oldest();
    CHECK(r.size() == 720);
    CHECK(rows.size() == 720);
    CHECK(rows.size() == 720 && rows.front().frame == 5);
    CHECK(rows.size() == 720 && rows.back().frame == 724);
    CHECK(rows.size() == 720 && AscendingFrom(rows, 5));
  }
  {
    trace::Ring r(3);  // a small capacity wraps the same way
    for (uint32_t f = 0; f <= 6; ++f) r.Push(RowAt(f));
    const std::vector<trace::Row> rows = r.Oldest();
    CHECK(r.size() == 3 && rows.size() == 3 && AscendingFrom(rows, 4));
  }
  {
    trace::Ring r(0);  // no storage: Push keeps nothing and does not write past the end
    r.Push(RowAt(1));
    CHECK(r.size() == 0 && r.Oldest().empty());
  }

  Group("push_never_allocates");
  {
    trace::Ring r;
    for (uint32_t f = 0; f < trace::kRows; ++f) r.Push(RowAt(f));
    CHECK(r.size() == 720);  // precondition: full before the counted loop
    const long long before = g_allocs;
    for (uint32_t f = 0; f < 2000; ++f) r.Push(RowAt(1000 + f));
    const long long during = g_allocs - before;
    CHECK(during == 0);
    // Positive controls: the counter sees an explicit call (through a volatile, so it cannot be elided) and the one
    // member that allocates, Oldest().
    const long long c0 = g_allocs;
    void* volatile p = ::operator new(16);
    ::operator delete(p);
    CHECK(g_allocs - c0 == 1);
    const long long c1 = g_allocs;
    const std::vector<trace::Row> rows = r.Oldest();
    CHECK(g_allocs - c1 >= 1);
    CHECK(rows.size() == 720 && rows.back().frame == 2999);
  }
}

static void TestMarks() {
  Group("presses_join_one_file");
  {
    trace::Marks m;
    trace::Step s = m.Next(100, true);
    CHECK(s.mark_row && !s.write && !s.limit_line);
    bool quiet = true;
    for (uint32_t f = 101; f <= 149; ++f)
      if (!Quiet(m.Next(f, false))) quiet = false;
    CHECK(quiet);
    s = m.Next(150, true);
    CHECK(s.mark_row && !s.write && !s.limit_line);
    bool no_write = true;
    for (uint32_t f = 151; f <= 219; ++f)
      if (m.Next(f, false).write) no_write = false;
    CHECK(no_write);
    CHECK(m.files() == 0);
    s = m.Next(220, false);
    CHECK(s.write && s.file_frame == 100 && !s.mark_row && !s.limit_line);
    no_write = true;
    for (uint32_t f = 221; f <= 400; ++f)
      if (m.Next(f, false).write) no_write = false;
    CHECK(no_write);
    CHECK(m.files() == 1);
  }

  Group("press_at_due_frame_joins");
  {
    trace::Marks m;
    m.Next(100, true);
    for (uint32_t f = 101; f <= 219; ++f) m.Next(f, false);
    trace::Step s = m.Next(220, true);
    CHECK(s.mark_row && s.write && s.file_frame == 100);
    s = m.Next(221, true);
    CHECK(s.mark_row && !s.write);
    bool no_write = true;
    for (uint32_t f = 222; f <= 340; ++f)
      if (m.Next(f, false).write) no_write = false;
    CHECK(no_write);
    s = m.Next(341, false);
    CHECK(s.write && s.file_frame == 221);
    CHECK(m.files() == 2);
  }

  Group("limit_after_twenty_files");
  {
    trace::Marks m;
    int writes = 0;
    bool steps_ok = true;
    for (uint32_t k = 0; k < 20; ++k) {
      const trace::Step a = m.Next(k * 200, true);
      const trace::Step b = m.Next(k * 200 + 120, false);
      if (!a.mark_row || a.write || a.limit_line) steps_ok = false;
      if (b.write) {
        ++writes;
        if (b.file_frame != k * 200) steps_ok = false;
      }
    }
    CHECK(writes == 20);  // the 20th file is still accepted
    CHECK(steps_ok);
    CHECK(m.files() == 20);
    trace::Step s = m.Next(5000, true);
    CHECK(s.mark_row && s.limit_line && !s.write);
    bool no_write = true;
    for (uint32_t f = 5120; f <= 5200; ++f)
      if (m.Next(f, false).write) no_write = false;
    CHECK(no_write);
    s = m.Next(5300, true);
    CHECK(s.mark_row && !s.limit_line && !s.write);  // the limit line is said once
    CHECK(m.files() == 20);
  }

  Group("pending_mark_goes_to_end_file");
  {
    trace::Marks m;
    m.Next(100, true);
    m.Next(150, false);
    CHECK(m.TakePendingForEnd());
    CHECK(!m.Next(220, false).write);
    CHECK(!m.TakePendingForEnd());
  }
}

static void TestFiles() {
  Group("csv_whole_and_lf_only");
  {
    const std::vector<trace::Row> rows = {RowAt(7), FixtureRow(), RowAt(9, 1)};
    const std::string csv = trace::Csv(rows);
    std::string expect = trace::Header();
    for (const trace::Row& r : rows) trace::AppendRow(expect, r);
    CHECK(!csv.empty() && csv == expect);
    CHECK(std::count(csv.begin(), csv.end(), '\n') == 4);
    CHECK(csv.find('\r') == std::string::npos);
    CHECK(!csv.empty() && csv.back() == '\n');
    CHECK(csv.rfind("frame,", 0) == 0);  // no BOM before the header
  }

  Group("names_and_saved_line");
  {
    CHECK(trace::FileName(900, false) == "trace_f900.csv");
    CHECK(trace::FileName(1234, true) == "trace_end_f1234.csv");
    std::vector<trace::Row> rows;
    for (uint32_t f = 301; f <= 1020; ++f) rows.push_back(RowAt(f, (f == 900 || f == 950) ? 1 : 0));
    CHECK(rows.size() == 720);
    CHECK(trace::SavedLine("trace_f900.csv", rows) == "trace saved: trace_f900.csv (frames 301-1020, marks 2)");
    CHECK(trace::SavedLine("trace_end_f5.csv", {}) == "trace saved: trace_end_f5.csv (frames none, marks 0)");
  }

  Group("write_failure_returns_text");
  {
    std::error_code ec;
    const std::filesystem::path tmp = std::filesystem::temp_directory_path(ec);
    CHECK(!ec && !tmp.empty());
    const std::filesystem::path ok_path = tmp / "np_trace_ok.csv";
    const std::string text = trace::Csv({RowAt(1), RowAt(2, 1)});
    CHECK(text.find('\n') != std::string::npos);  // precondition: a text-mode write would change it
    CHECK(trace::WriteFile(ok_path, text).empty());
    std::string back;
    {
      std::ifstream f(ok_path, std::ios::binary);
      back.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    }
    CHECK(!back.empty() && back == text);
    std::filesystem::remove(ok_path, ec);  // only the file this test wrote
    CHECK(!ec);

    const std::filesystem::path bad = tmp / "np_trace_no_such_dir" / "x.csv";
    CHECK(!std::filesystem::exists(bad.parent_path(), ec));  // precondition: the folder is really missing
    std::string reason;
    bool threw = false;
    try {
      reason = trace::WriteFile(bad, text);
    } catch (...) {
      threw = true;
    }
    CHECK(!threw);
    CHECK(!reason.empty() && reason.find('\n') == std::string::npos);
  }
}

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i)
    if (std::strcmp(argv[i], "-v") == 0) g_verbose = true;
  TestText();
  TestLocale();
  TestRing();
  TestMarks();
  TestFiles();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
