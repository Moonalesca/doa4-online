// Host test of the retail online proof's gap list (src/retail/rp_gap_list.h; Task 5 round 5, R64, R65, R67).
// Standard library only. Arguments: generated/default/dead_or_alive_4_init.cpp, dead_or_alive_4_init.h, and the census's
// rows (tests/host/rp_gap_census.txt). The rules: the list is sorted with no address twice; each address lies in the
// code section and is 4-aligned; none is the start of a registered function (a row of init.cpp); the list equals the
// census rows marked "registered" and holds none marked "left-out". This pins the list to the census, not the census to
// the game: what pins the bodies is the comparison with the generator's output and the image (np_runs/rp/t5/r5).
#include "../../src/retail/rp_gap_list.h"

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      ++g_failures;                                               \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    }                                                             \
  } while (0)

static bool ReadAll(const char* path, std::string& out) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return false;
  std::ostringstream s;
  s << f.rdbuf();
  out = s.str();
  return true;
}

// The value of "#define NAME 0x...ull" in the header text, or 0.
static uint64_t Define(const std::string& text, const std::string& name) {
  const std::string key = "#define " + name + " ";
  const size_t at = text.find(key);
  if (at == std::string::npos) return 0;
  return std::stoull(text.substr(at + key.size()), nullptr, 16);
}

int main(int argc, char** argv) {
  using doa4::rp::live::kGapAddresses;
  // With no arguments (the Linux job's runner starts a test program in tests/host and passes none), the three files the
  // .bat names, relative to tests/host.
  const char* paths[3] = {"../../generated/default/dead_or_alive_4_init.cpp",
                          "../../generated/default/dead_or_alive_4_init.h", "rp_gap_census.txt"};
  if (argc == 4) {
    paths[0] = argv[1];
    paths[1] = argv[2];
    paths[2] = argv[3];
  } else if (argc != 1) {
    std::printf("usage: rp_gap_host_test [<init.cpp> <init.h> <census rows>]\n");
    return 2;
  }
  std::string init, header, census;
  CHECK(ReadAll(paths[0], init));
  CHECK(ReadAll(paths[1], header));
  CHECK(ReadAll(paths[2], census));

  // The registered starts: every row "{ 0xADDR, name }," of init.cpp's kPPCFuncMappings.
  std::set<uint32_t> starts;
  {
    std::istringstream in(init);
    std::string line;
    while (std::getline(in, line)) {
      const size_t at = line.find("{ 0x");
      if (at == std::string::npos || line.find("},") == std::string::npos) continue;
      starts.insert(uint32_t(std::stoul(line.substr(at + 2, 10), nullptr, 16)));
    }
  }
  CHECK(starts.size() == 23981u);  // v0.13.0 codegen (with GapFill): 23981 registered starts
  CHECK(starts.count(0x824B1E30u) == 1 && starts.count(0x824B1E60u) == 1);  // two known neighbours of a member

  // In v0.13.0, dead_or_alive_4_init.h includes dead_or_alive_4_pch.h which defines REX_CODE_BASE/SIZE.
  uint64_t base = Define(header, "REX_CODE_BASE");
  uint64_t size = Define(header, "REX_CODE_SIZE");
  if (base == 0 || size == 0) {
    std::string pch_path = paths[1];
    const size_t slash = pch_path.find_last_of("/\\");
    pch_path = (slash == std::string::npos ? std::string() : pch_path.substr(0, slash + 1)) + "dead_or_alive_4_pch.h";
    std::string pch;
    if (ReadAll(pch_path.c_str(), pch)) {
      base = Define(pch, "REX_CODE_BASE");
      size = Define(pch, "REX_CODE_SIZE");
    }
  }
  CHECK(base == 0x822F0000u && size == 0x874944u);

  // The census rows: "0xADDR 0xSIZE registered|left-out", '#' lines are comments.
  std::vector<uint32_t> registered;
  std::set<uint32_t> left_out;
  {
    std::istringstream in(census);
    std::string line;
    while (std::getline(in, line)) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      if (line.empty() || line[0] == '#') continue;
      std::istringstream f(line);
      std::string a, s, d;
      f >> a >> s >> d;
      const uint32_t addr = uint32_t(std::stoul(a, nullptr, 16));
      if (d == "registered") {
        registered.push_back(addr);
      } else {
        CHECK(d == "left-out");
        left_out.insert(addr);
      }
    }
  }
  CHECK(registered.size() == 18u && left_out.size() == 59u);  // the census's counts (census_table.txt)

  // Sorted, no address twice.
  for (size_t i = 1; i < kGapAddresses.size(); ++i) CHECK(kGapAddresses[i - 1] < kGapAddresses[i]);
  // In the code section, 4-aligned, covered by v0.13.0 GapFill (RegisterGap skips already-registered entries), not left out.
  for (uint32_t a : kGapAddresses) {
    CHECK(a >= base && a < base + size);
    CHECK((a & 3u) == 0);
    CHECK(starts.count(a) == 1);
    CHECK(left_out.count(a) == 0);
  }
  // Equal to the census's registered rows, in order.
  CHECK(kGapAddresses.size() == registered.size());
  for (size_t i = 0; i < kGapAddresses.size() && i < registered.size(); ++i) CHECK(kGapAddresses[i] == registered[i]);
  // The two FATALs seen in runs are on the list.
  bool e8b0 = false, b1e50 = false;
  for (uint32_t a : kGapAddresses) {
    e8b0 |= a == 0x8299E8B0u;
    b1e50 |= a == 0x824B1E50u;
  }
  CHECK(e8b0 && b1e50);
  CHECK(doa4::rp::live::kGapEntryLines == 3u);

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
