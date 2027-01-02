// Host test of the DOA2U stages' swap at start: src/doa4_doa2u_import_swap.h with kStageSwap.
//
// What the swap does in each state is pinned for the costumes by doa2u_import_swap_host_test.cpp. Here every state is
// started twice, once as costumes and once as stages, and the two must end the same but for the names: folders, texts, log
// lines, and what a second start does. Then what only the stages have: their exact texts, a damaged new set beside a whole
// finished one, the one old set that a good swap keeps, and what counts as an old set. In every row the other kind has
// finished imports waiting in its own folders, and those stay as they are.
//
// Each row's user data is its own folder below %TEMP%\doa4_doa2u_swap_kinds_test. Prints "PASSED: N checks, 0 failures"
// (or FAILED) as its last line.

#include "../../src/doa4_doa2u_import_swap.h"
#include "../../src/doa4_doa3_import_swap.h"
#include "../../src/doa4_gamefiles.h"  // Sha1Hex, for the markers and manifests made here
#include "../../src/doa4_utf8.h"
#include "fs_retry.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <system_error>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace imp = doa4::doa2u_import;
namespace fs = std::filesystem;

namespace {

fs::path g_data;
const std::string kStamp = "20261128-130000";

bool Has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

std::string Replaced(std::string text, const std::string& from, const std::string& to) {
  for (size_t at = 0; (at = text.find(from, at)) != std::string::npos; at += to.size()) text.replace(at, from.size(), to);
  return text;
}

void WriteAll(const fs::path& p, const std::string& data) {
  std::error_code ec;
  fs::create_directories(p.parent_path(), ec);
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(data.data(), std::streamsize(data.size()));
  if (!out) {
    ++g_failures;
    std::printf("FAIL could not write %s\n", doa4::Utf8(p).c_str());
  }
}

std::string ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  return in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : "<missing>";
}

using Tree = std::map<std::string, std::string>;
// Every path below `root` with a file's bytes, or "<dir>".
Tree Snap(const fs::path& root) {
  Tree out;
  std::error_code ec;
  for (auto it = fs::recursive_directory_iterator(root, ec); !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
    out[doa4::Utf8Generic(it->path().lexically_relative(root))] = it->is_directory(ec) ? std::string("<dir>") : ReadAll(it->path());
  }
  return out;
}
// The part of a tree whose first folder is <root>, <root>_work or <root>_old, or with `others` the rest.
Tree Part(const Tree& tree, const std::string& root, bool others = false) {
  Tree out;
  for (const auto& [name, bytes] : tree) {
    const std::string top = name.substr(0, name.find('/'));
    if ((top == root || top == root + "_work" || top == root + "_old") != others) out[name] = bytes;
  }
  return out;
}

fs::path Row(const fs::path& name) {
  std::error_code ec;
  fs::remove_all(g_data / name, ec);
  fs::create_directories(g_data / name, ec);
  return g_data / name;
}

struct Places {
  fs::path ud, N, M, F, FM, C, old;
  Places(const fs::path& u, const std::string& root, const std::string& id = "doa2u")
      : ud(u),
        N(u / (root + "_work") / (id + ".new")),
        M(u / (root + "_work") / (id + ".ready")),
        F(u / (root + "_work") / (id + ".finished")),
        FM(u / (root + "_work") / (id + ".finished.ready")),
        C(u / root / id),
        old(u / (root + "_old")) {}
};

std::string Sha(const std::string& s) { return doa4::gamefiles::Sha1Hex(s.data(), s.size()); }

// A set of stages as the importer writes it, with short files. `which` is in every file, to tell the sets apart.
std::string SetFile(const std::string& which) { return "the data of " + which; }
std::string SetManifest(const std::string& which) {
  const std::string tail = " " + std::to_string(SetFile(which).size()) + " " + Sha(SetFile(which)) + "\n";
  return "version 1\nstages_version 1\nstage aquarium 1 " + std::string(64, 'a') + "\nfile aquarium.motion.bin" + tail +
         "file aquarium.stage.tp.pak" + tail + "file aquarium.stage_dat.bin.pak" + tail;
}
void MakeSet(const fs::path& folder, const std::string& which) {
  for (const char* name : {"aquarium.motion.bin", "aquarium.stage.tp.pak", "aquarium.stage_dat.bin.pak"}) {
    WriteAll(folder / name, SetFile(which));
  }
  WriteAll(folder / "manifest.txt", SetManifest(which));
}
void MakeMarker(const fs::path& marker, const std::string& which) { WriteAll(marker, Sha(SetManifest(which)) + "\n"); }
void Damage(const fs::path& folder, const std::string& which) {  // the same size, zeros
  WriteAll(folder / "aquarium.stage.tp.pak", std::string(SetFile(which).size(), '\0'));
}

struct Log {
  std::vector<std::string> lines;
  std::function<void(const std::string&)> Fn() {
    return [this](const std::string& l) { lines.push_back(l); };
  }
  bool Any(const std::string& part) const {
    for (const auto& l : lines)
      if (Has(l, part)) return true;
    return false;
  }
};

imp::SwapSeams Fixed() {
  imp::SwapSeams s;
  s.stamp = [] { return kStamp; };
  return s;
}

// ---- every state, as costumes and as stages ----------------------------------------------------------------------

enum class New { kNone, kFile, kWhole, kDamaged, kShortOfAFile, kUnfinished };
enum class Mark { kNone, kGood, kWrong, kFolder };
enum class Set { kNone, kWhole, kDamaged };
enum class Used { kNone, kFolder, kFile };

struct State {
  New n;
  Mark m;
  Set f;
  Mark fm;
  Used c;
};

void Make(const Places& p, const State& s) {
  if (s.n == New::kFile) WriteAll(p.N, "a file");
  if (s.n == New::kUnfinished) WriteAll(p.N / "aquarium.motion.bin", SetFile("new"));
  if (s.n == New::kWhole || s.n == New::kDamaged || s.n == New::kShortOfAFile) MakeSet(p.N, "new");
  if (s.n == New::kDamaged) Damage(p.N, "new");
  if (s.n == New::kShortOfAFile) CHECK(Removed(p.N / "aquarium.motion.bin"));
  const auto mark = [](const fs::path& at, Mark m, const std::string& which) {
    if (m == Mark::kGood) MakeMarker(at, which);
    if (m == Mark::kWrong) MakeMarker(at, "something else");
    if (m == Mark::kFolder) WriteAll(at / "inside", "a file in a folder");
  };
  mark(p.M, s.m, "new");
  if (s.f != Set::kNone) MakeSet(p.F, "finished");
  if (s.f == Set::kDamaged) Damage(p.F, "finished");
  mark(p.FM, s.fm, "finished");
  if (s.c == Used::kFolder) MakeSet(p.C, "used");
  if (s.c == Used::kFile) WriteAll(p.C, "a file");
}

// Two finished imports and one in use, for the kind that is not started. A swap that took the wrong folders would move them.
void MakeOthers(const fs::path& ud, const std::string& root) {
  for (const char* id : {"doa2u", "doa3"}) {
    const Places p(ud, root, id);
    Make(p, {New::kWhole, Mark::kGood, Set::kWhole, Mark::kGood, Used::kFolder});
    WriteAll(p.old / (std::string(id) + "-20200101-000000") / "manifest.txt", "old");
    WriteAll(p.old / (std::string(id) + "-20210101-000000") / "manifest.txt", "older one");
  }
}

struct Outcome {
  std::vector<std::string> said;  // the player's texts, and every log line behind "log: "
  Tree tree;                      // of its own folders
  int renames = 0;
  int good = 0;               // starts that put a whole set in place
  std::set<std::string> old;  // what those starts may leave of the earlier sets, and what came later
  std::set<std::string> all;  // every earlier set there ever was
};

// The names in <root>_old in order of age, by the stamps: the one that was in use is newer than one that waited then.
std::set<std::string> OldNames(const Places& p) {
  std::set<std::string> out;
  std::error_code ec;
  for (fs::directory_iterator it(p.old, ec), end; !ec && it != end; it.increment(ec)) out.insert(doa4::Utf8(it->path().filename()));
  return out;
}

// Sets aside when asked, then two starts, each at its own time. The rename number `fails` is refused (-1: none).
Outcome Start(const imp::SwapGame& game, const fs::path& ud, const State& s, bool set_aside, int fails) {
  Outcome out;
  const std::string root = game.root, other = root == "stages" ? "costumes" : "stages";
  const Places p(ud, root, game.id);
  std::error_code ec;
  if (!fs::exists(ud, ec)) MakeOthers(ud, other);
  for (const char* end : {"", "_work", "_old"}) fs::remove_all(ud / (root + end), ec);
  Make(p, s);
  const Tree others = Part(Snap(ud), root, true);
  CHECK(others.size() > 20);
  std::string stamp = "20261128-120000";
  imp::SwapSeams seams;
  seams.stamp = [&] { return stamp; };
  seams.rename = [&](const fs::path& from, const fs::path& to, std::string* why) {
    if (out.renames++ == fails) {
      *why = "held";
      return false;
    }
    return imp::RenameNoReplace(from, to, why);
  };
  Log log;
  if (set_aside) out.said.push_back(imp::SetFinishedAside(game, ud, log.Fn(), seams));
  for (int start = 0; start < 2; ++start) {
    stamp = start == 0 ? "20261128-130000" : "20261128-140000";
    const std::string before = ReadAll(p.C / "manifest.txt");
    std::string text = imp::CompleteSwapAtStartFor(game, ud, log.Fn(), seams);
    if (game.short_names && !text.empty()) {  // the log's last line is the same text with its folders. From here on it stands for it
      CHECK(!Has(text, doa4::Utf8(ud)) && !log.lines.empty());
      if (!log.lines.empty()) {
        std::string names = log.lines.back();
        for (const fs::path& folder : {p.old, p.N.parent_path(), p.C.parent_path(), ud}) names = Replaced(names, doa4::Utf8(folder / ""), "");
        CHECK(names == text);
        text = log.lines.back();
        log.lines.pop_back();
      }
    }
    out.said.push_back(text);
    const std::string after = ReadAll(p.C / "manifest.txt");
    const std::set<std::string> now = OldNames(p);
    for (const std::string& name : now) {
      if (out.all.insert(name).second) out.old.insert(name);
    }
    if (after != before && after != "<missing>" && imp::LibraryProblem(p.C).empty()) {
      ++out.good;
      // the one that was in use until this start, else the only one there can be here
      if (const std::string used = "doa2u-" + stamp; now.contains(used)) {
        out.old = {used};
      } else {
        CHECK(out.old.size() <= 1);
      }
    }
  }
  for (const std::string& line : log.lines) out.said.push_back("log: " + line);
  for (std::string& line : out.said) {
    line = Replaced(line, doa4::Utf8(ud), "<ud>");
    // the time that a check took
    if (const size_t at = line.find("(checked in "); at != std::string::npos) line = line.substr(0, at) + "(checked)";
  }
  out.tree = Part(Snap(ud), root);
  CHECK(Part(Snap(ud), root, true) == others);
  return out;
}

const char kPruned[] = " removed (only the newest earlier set is kept)";

void TestEveryState() {
  std::printf("group every state, as costumes and as stages\n");
  const std::vector<std::pair<New, Mark>> news = {
      {New::kNone, Mark::kNone},       {New::kNone, Mark::kGood},    {New::kNone, Mark::kFolder},
      {New::kFile, Mark::kNone},       {New::kWhole, Mark::kGood},   {New::kWhole, Mark::kWrong},
      {New::kWhole, Mark::kNone},      {New::kDamaged, Mark::kGood}, {New::kShortOfAFile, Mark::kGood},
      {New::kUnfinished, Mark::kGood}};
  const std::vector<std::pair<Set, Mark>> finished = {{Set::kNone, Mark::kNone},   {Set::kNone, Mark::kGood},
                                                      {Set::kWhole, Mark::kGood},  {Set::kDamaged, Mark::kGood},
                                                      {Set::kWhole, Mark::kWrong}, {Set::kWhole, Mark::kNone}};
  int runs = 0, good = 0, spoke = 0, pruned = 0;
  std::map<std::string, int> texts;
  for (const auto& [n, m] : news) {
    for (const auto& [f, fm] : finished) {
      for (const Used c : {Used::kNone, Used::kFolder, Used::kFile}) {
        for (const bool aside : {false, true}) {
          if (aside && (n != New::kWhole && n != New::kDamaged)) continue;
          const State s{n, m, f, fm, c};
          for (int fails = -1, renames = 0; fails < renames; ++fails) {
            const Outcome a = Start(imp::kSwapGame, g_data / "a", s, aside, fails);
            const Outcome b = Start(imp::kStageSwap, g_data / "b", s, aside, fails);
            if (fails < 0) renames = a.renames;
            ++runs;
            // the costumes' outcome in the stages' words
            std::vector<std::string> want;
            for (const std::string& line : a.said) {
              want.push_back(Replaced(Replaced(Replaced(line, "moves it to costumes_old", "removes it"), "costumes", "stages"),
                                      "library", "set of stages"));
            }
            Tree tree;
            for (const auto& [name, bytes] : a.tree) tree[Replaced(name, "costumes", "stages")] = bytes;
            // but a good swap leaves one earlier set
            int gone = 0;
            for (const std::string& name : a.all) {
              if (a.old.contains(name)) continue;
              const std::string path = "stages_old/" + name;
              std::erase_if(tree, [&](const auto& e) { return e.first == path || e.first.starts_with(path + "/"); });
              ++gone;
            }
            std::vector<std::string> said;
            int prune_lines = 0;
            for (const std::string& line : b.said) {
              if (line.ends_with(kPruned)) {
                ++prune_lines;
              } else {
                said.push_back(line);
              }
            }
            const bool same = said == want && b.tree == tree && prune_lines == gone && a.renames == b.renames && a.good == b.good;
            CHECK(same);
            if (!same) {
              std::printf("  state n=%d m=%d f=%d fm=%d c=%d aside=%d fails=%d\n", int(n), int(m), int(f), int(fm), int(c),
                          int(aside), fails);
              for (size_t i = 0; i < want.size() || i < said.size(); ++i) {
                if (i < want.size() && i < said.size() && want[i] == said[i]) continue;
                std::printf("    want %s\n    got  %s\n", i < want.size() ? want[i].c_str() : "-", i < said.size() ? said[i].c_str() : "-");
              }
            }
            bool named = true;
            for (const std::string& line : b.said) {
              named = named && !Has(line, "ostume") && !Has(line, "library") && (line.empty() || Has(line, "stages"));
              if (!line.empty() && !line.starts_with("log: ")) ++texts[line];
            }
            CHECK(named);
            good += b.good;
            pruned += gone > 0;
            spoke += !b.said[0].empty();
          }
        }
      }
    }
  }
  std::printf("  %d runs, %d good swaps, %d with a text at once, %zu different texts, %d kept one old set\n", runs, good, spoke,
              texts.size(), pruned);
  CHECK(runs > 300 && good > 30 && spoke > 100 && texts.size() > 12 && pruned > 3);
}

// ---- the stages' own rows ----------------------------------------------------------------------------------------

std::string Swap(const Places& p, Log* log = nullptr) {
  return imp::CompleteSwapAtStartFor(imp::kStageSwap, p.ud, log ? log->Fn() : nullptr, Fixed());
}

void TestTexts() {
  std::printf("group the stages' texts, word for word\n");
  const std::string damaged = "aquarium.stage.tp.pak does not hold what the import wrote";
  {
    const Places p(Row("damaged"), "stages");  // the marker is right: it speaks for the manifest only
    Make(p, {New::kDamaged, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder});
    const Tree used = Snap(p.C);
    CHECK(imp::MarkerMatches(p.M, p.N));
    CHECK(Swap(p) == "The new DOA2U stages are damaged (" + damaged + ") and were not put in place; the previous ones stay in "
                     "use. Import them again");
    CHECK(Snap(p.C) == used && !fs::exists(p.N) && !fs::exists(p.M));
    CHECK(fs::exists(p.old / ("doa2u.new-" + kStamp) / "manifest.txt"));
    CHECK(Swap(p).empty());  // said once
  }
  {
    const Places p(Row("damaged alone"), "stages");  // better than nothing: the game leaves out only what is damaged
    Make(p, {New::kDamaged, Mark::kGood, Set::kNone, Mark::kNone, Used::kNone});
    CHECK(Swap(p) == "The new DOA2U stages are in place, but a file is damaged (" + damaged + "), so some of them are left out. "
                     "Import them again");
    CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("new"));
  }
  {
    const Places p(Row("no folder"), "stages");
    Make(p, {New::kFile, Mark::kNone, Set::kNone, Mark::kNone, Used::kNone});
    // on the screen the folder's name, in the log where it is
    const std::string text = " is not a folder; the DOA2U stages were not put in place (move it away and start again)";
    Log log;
    CHECK(Swap(p, &log) == "doa2u.new" + text);
    CHECK(log.lines == std::vector<std::string>{doa4::Utf8(p.N) + text});
  }
  {
    const Places p(Row("unfinished"), "stages");
    Make(p, {New::kUnfinished, Mark::kNone, Set::kNone, Mark::kNone, Used::kNone});
    Log log;
    CHECK(Swap(p, &log).empty());
    CHECK(log.lines == std::vector<std::string>{doa4::Utf8(p.N) + " left alone: it has no marker (an unfinished import; the next "
                                                                  "DOA2U import removes it)"});
  }
  {
    const Places p(Row("not back"), "stages");  // neither the new set nor the one that was in use can be moved to its place
    Make(p, {New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder});
    Log log;
    imp::SwapSeams seams = Fixed();
    seams.rename = [&](const fs::path& from, const fs::path& to, std::string* why) {
      *why = "held";
      return from == p.C && imp::RenameNoReplace(from, to, why);
    };
    const std::string archive = doa4::Utf8(p.old / ("doa2u-" + kStamp));
    CHECK(imp::CompleteSwapAtStartFor(imp::kStageSwap, p.ud, log.Fn(), seams) ==
          "doa2u.new could not be renamed to doa2u (held); and the previous DOA2U set of stages could not be moved back (held): it is now "
          "in doa2u-" + kStamp + ". The game tries again at its next start");
    CHECK(log.Any(doa4::Utf8(p.N) + " could not be renamed to " + doa4::Utf8(p.C) + " (held); and the previous DOA2U set of stages could "
                  "not be moved back (held): it is now in " + archive));
    CHECK(log.Any(doa4::Utf8(p.C) + " moved to " + archive + " (the previous DOA2U set of stages)"));
  }
}

void TestNoFolderOnTheScreen() {
  std::printf("group a folder that cannot be made\n");
  const Places p(Row("no old folder"), "stages");
  Make(p, {New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder});
  CHECK(FsRetried(p.old, [&](std::error_code& ec) { fs::remove_all(p.old, ec); }));
  WriteAll(p.old, "a file in its place");
  Log log;
  CHECK(Swap(p, &log) == "stages_old could not be made; the DOA2U stages were not put in place");
  CHECK(log.Any(doa4::Utf8(p.old) + " could not be made"));
}

// Found open in the review of Task 4c: the newest set is damaged behind a good marker, and an earlier finished one waits.
void TestDamagedNewBesideFinished() {
  std::printf("group a damaged new set beside a whole finished one\n");
  for (const bool used : {true, false}) {
    const Places p(Row(used ? "beside used" : "beside alone"), "stages");
    Make(p, {New::kDamaged, Mark::kGood, Set::kWhole, Mark::kGood, used ? Used::kFolder : Used::kNone});
    Log log;
    CHECK(Has(Swap(p, &log), "The new DOA2U stages are damaged (aquarium.stage.tp.pak "));
    CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("finished"));
    CHECK(imp::LibraryProblem(p.C).empty());
    CHECK(!fs::exists(p.N) && !fs::exists(p.M) && !fs::exists(p.F) && !fs::exists(p.FM));
    CHECK(log.Any("doa2u.new is damaged: "));
    CHECK(Swap(p).empty());
  }
}

// ---- the one old set that is kept --------------------------------------------------------------------------------

std::vector<std::string> Names(const fs::path& folder) {
  std::vector<std::string> out;
  std::error_code ec;
  for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) out.push_back(doa4::Utf8(it->path().filename()));
  std::sort(out.begin(), out.end());
  return out;
}

void MakeOld(const Places& p, std::initializer_list<const char*> names) {
  for (const char* name : names) MakeSet(p.old / name, name);
}

void TestOneOldSet() {
  std::printf("group a good swap keeps one old set\n");
  using V = std::vector<std::string>;
  const State fresh{New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kNone};
  const State again{New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder};
  {
    const Places p(Row("old used"), "stages");  // the one that was in use stays, though the clock was ahead before
    Make(p, again);
    MakeOld(p, {"doa2u-20250101-000000", "doa2u-20250101-000000-1", "doa2u.new-20250202-000000", "doa2u-20991231-235959"});
    Log log;
    CHECK(Swap(p, &log).empty());
    CHECK(Names(p.old) == V{"doa2u-" + kStamp});
    CHECK(ReadAll(p.old / ("doa2u-" + kStamp) / "manifest.txt") == SetManifest("used"));
    CHECK(log.Any(doa4::Utf8(p.old / "doa2u.new-20250202-000000") + kPruned));
  }
  {
    const Places p(Row("old names"), "stages");  // only what this swap names itself
    Make(p, again);
    const V foreign = {"doa2u",       "doa2u-",           "doa2u-2025",           "doa2u-20250101-000000-",  "doa2u-20250101-000000-x",
                       "doa2u-copy",  "doa2u-my stages",  "doa2u.old-20250101-000000", "doa3-20250101-000000", "x-doa2u-20250101-000000",
                       "doa2u-2025010a-000000", "doa2u-20250101-000000 (2)",
                       "doa2u-20250101-000000-1 copy", "mine2-20250101-000000"};
    for (const std::string& name : foreign) MakeSet(p.old / name, "foreign");
    WriteAll(p.old / "doa2u-20250303-000000", "a file");
    MakeOld(p, {"doa2u-20250101-000000"});
    CHECK(Swap(p).empty());
    V want = foreign;
    want.push_back("doa2u-" + kStamp);
    want.push_back("doa2u-20250303-000000");
    std::sort(want.begin(), want.end());
    CHECK(Names(p.old) == want);
  }
  const auto kept_without_one_in_use = [&](const char* row, std::initializer_list<const char*> names) {
    const Places p(Row(row), "stages");
    Make(p, fresh);
    MakeOld(p, names);
    CHECK(Swap(p).empty());
    return Names(p.old);
  };
  CHECK((kept_without_one_in_use("old newest", {"doa2u-20250101-000000", "doa2u-20250102-000000", "doa2u-20241231-235959"}) ==
         V{"doa2u-20250102-000000"}));
  CHECK((kept_without_one_in_use("old number", {"doa2u-20250101-000000", "doa2u-20250101-000000-2", "doa2u-20250101-000000-10"}) ==
         V{"doa2u-20250101-000000-10"}));
  CHECK((kept_without_one_in_use("old tie", {"doa2u.new-20250101-000000-3", "doa2u-20250101-000000"}) == V{"doa2u-20250101-000000"}));
  CHECK((kept_without_one_in_use("old waited", {"doa2u.new-20250102-000000", "doa2u-20250101-000000"}) == V{"doa2u.new-20250102-000000"}));
  CHECK(kept_without_one_in_use("old none", {}).empty());
  // no good swap, nothing removed
  const V both = {"doa2u-20250101-000000", "doa2u-20250102-000000"};
  const auto all_there = [&](const char* row, const State& s, const imp::SwapSeams& seams, bool text) {
    const Places p(Row(row), "stages");
    Make(p, s);
    MakeOld(p, {"doa2u-20250101-000000", "doa2u-20250102-000000"});
    CHECK(imp::CompleteSwapAtStartFor(imp::kStageSwap, p.ud, nullptr, seams).empty() != text);
    const V now = Names(p.old);
    return std::includes(now.begin(), now.end(), both.begin(), both.end());
  };
  imp::SwapSeams held = Fixed();
  held.rename = [](const fs::path&, const fs::path&, std::string* why) {
    *why = "held";
    return false;
  };
  CHECK(all_there("old held", again, held, true));
  CHECK(all_there("old damaged", {New::kDamaged, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder}, Fixed(), true));
  CHECK(all_there("old damaged alone", {New::kDamaged, Mark::kGood, Set::kNone, Mark::kNone, Used::kNone}, Fixed(), true));
  CHECK(all_there("old nothing", {New::kNone, Mark::kNone, Set::kNone, Mark::kNone, Used::kFolder}, Fixed(), false));
  // the costumes keep them all
  for (const imp::SwapGame& game : {imp::kSwapGame, doa4::doa3_import::kSwapGame}) {
    const std::string id = game.id;
    const Places p(Row("old costumes"), "costumes", id);
    Make(p, again);
    for (const char* stamp : {"-20250101-000000", "-20250102-000000", ".new-20250102-000000"}) MakeSet(p.old / (id + stamp), "old");
    CHECK(imp::CompleteSwapAtStartFor(game, p.ud, nullptr, Fixed()).empty());
    CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("new"));
    CHECK(Names(p.old).size() == 4);
  }
  // one that cannot be removed is no reason to say anything to the player
  {
    const Places p(Row("old stuck"), "stages");
    Make(p, again);
    MakeOld(p, {"doa2u-20250101-000000"});
#if defined(_WIN32)
    std::ifstream open(p.old / "doa2u-20250101-000000" / "manifest.txt", std::ios::binary);
    CHECK(bool(open));
#endif
    Log log;
    CHECK(Swap(p, &log).empty());
    CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("new"));
#if defined(_WIN32)
    CHECK(log.Any("doa2u-20250101-000000 could not be removed ("));
    CHECK(fs::exists(p.old / "doa2u-20250101-000000" / "manifest.txt"));
#endif
  }
}

// ---- what counts as an old set -----------------------------------------------------------------------------------

bool LinkFolder(const fs::path& link, const fs::path& target) {
  std::error_code ec;
  fs::create_directories(link.parent_path(), ec);
#if defined(_WIN32)
  _wsystem((L"cmd /d /c mklink /J \"" + link.wstring() + L"\" \"" + target.wstring() + L"\" >nul").c_str());
#else
  fs::create_directory_symlink(target, link, ec);
#endif
  const fs::file_type type = fs::symlink_status(link, ec).type();
  return !ec && type != fs::file_type::directory && type != fs::file_type::not_found && fs::equivalent(link, target, ec);
}

// A name that the file system takes and that is no valid text.
fs::path OddName(const std::string& start) {
#if defined(_WIN32)
  return std::wstring(start.begin(), start.end()) + wchar_t(0xD800);
#else
  return start + "\xFF";
#endif
}

void TestWhatIsAnOldSet() {
  std::printf("group what counts as an old set\n");
  using V = std::vector<std::string>;
  const State fresh{New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kNone};
  const State again{New::kWhole, Mark::kGood, Set::kNone, Mark::kNone, Used::kFolder};
  const std::string name = "doa2u-20250101-000000", used = "doa2u-" + kStamp;
  // Starts with one folder in stages_old that `make` fills. Whether all of it is still there; the answer is one or the other.
  const auto stays = [&](const char* row, const std::function<void(const fs::path&)>& make) {
    const Places p(Row(row), "stages");
    Make(p, again);
    fs::create_directories(p.old / name);
    make(p.old / name);
    const Tree before = Snap(p.old / name);
    Log log;
    CHECK(Swap(p, &log).empty());
    CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("new"));
    CHECK(fs::exists(p.old / used / "manifest.txt"));
    const bool there = fs::exists(p.old / name);
    CHECK(Snap(p.old / name) == (there ? before : Tree()));
    CHECK(log.Any(name + " left alone (") == there);
    CHECK(log.Any(name + kPruned) != there);
    return there;
  };
  // what an earlier removal did not finish is still one of ours
  CHECK(!stays("a set", [](const fs::path& f) { MakeSet(f, "old"); }));
  CHECK(!stays("half a set", [](const fs::path& f) { WriteAll(f / "aquarium.stage_dat.bin.pak", "x"); }));
  CHECK(!stays("a manifest", [](const fs::path& f) { WriteAll(f / "manifest.txt", "x"); }));
  CHECK(!stays("an empty folder", [](const fs::path&) {}));
  CHECK(!stays("every form", [](const fs::path& f) {
    for (const char* file : {"frozen_peaks.stage_hd.tp.pak", "new_zack_island.sfx_bc_gull1.wav", "aquarium.motion.bin"}) WriteAll(f / file, "x");
  }));
  // and nothing else is
  CHECK(stays("costumes", [](const fs::path& f) {
    WriteAll(f / "manifest.txt", "version 2\noutfit\n");
    WriteAll(f / "doa2u_kasumi_01.tpk", "a costume");
  }));
  for (const char* file : {"0 my notes.txt", "zz my notes.txt", "aquarium.notes.txt", "stage.tp.pak", "old.stage.tp.pak", "manifest.txt.bak"}) {
    CHECK(stays("one more file", [&](const fs::path& f) {
      MakeSet(f, "old");
      WriteAll(f / file, "mine");
    }));
  }
  for (const char* folder : {"my folder", "frozen_peaks.motion.bin"}) {
    CHECK(stays("a folder in it", [&](const fs::path& f) {
      MakeSet(f, "old");
      fs::create_directory(f / folder);
    }));
  }
  {
    const fs::path outside = Row("outside");
    WriteAll(outside / "manifest.txt", "mine");
    CHECK(stays("a link in it", [&](const fs::path& f) {
      MakeSet(f, "old");
      CHECK(LinkFolder(f / "frozen_peaks.motion.bin", outside));
    }));
    const Places p(Row("a link"), "stages");  // as an old set
    Make(p, again);
    CHECK(LinkFolder(p.old / name, outside));
    CHECK(Swap(p).empty());
    CHECK((Names(p.old) == V{name, used}));
    CHECK(ReadAll(outside / "manifest.txt") == "mine");
  }
  {
    const Places p(Row("the old folder is a link"), "stages");
    const fs::path outside = Row("the costumes' old folder");
    for (const char* set : {"doa2u-20250101-000000", "doa2u-20250102-000000"}) MakeSet(outside / set, set);
    Make(p, again);
    CHECK(LinkFolder(p.old, outside));
    CHECK(Swap(p).empty());
    CHECK((Names(outside) == V{"doa2u-20250101-000000", "doa2u-20250102-000000", used}));
  }
  // what does not count is not kept instead of a set
  {
    const Places p(Row("newest is not ours"), "stages");
    Make(p, fresh);
    MakeOld(p, {"doa2u-20250101-000000", "doa2u-20250102-000000", "doa2u-20250303-000000"});
    WriteAll(p.old / "doa2u-20250303-000000" / "mine.txt", "mine");
    CHECK(Swap(p).empty());
    CHECK((Names(p.old) == V{"doa2u-20250102-000000", "doa2u-20250303-000000"}));
  }
  {
    const Places p(Row("used is not ours"), "stages");
    Make(p, again);
    WriteAll(p.C / "mine.txt", "mine");
    MakeOld(p, {"doa2u-20250101-000000", "doa2u-20250102-000000"});
    CHECK(Swap(p).empty());
    CHECK((Names(p.old) == V{"doa2u-20250102-000000", used}));
    CHECK(ReadAll(p.old / used / "mine.txt") == "mine");
  }
  // names that are no valid text
  {
    const Places p(Row("odd names"), "stages");
    Make(p, again);
    MakeOld(p, {name.c_str(), "doa2u-20250102-000000"});
    const fs::path odd = p.old / OddName(name), inside = p.old / name / OddName("mine");
    fs::create_directories(odd);
    WriteAll(inside, "mine");
    bool threw = false;
    std::string text;
    try {
      text = Swap(p);
    } catch (const std::exception&) {
      threw = true;
    }
    CHECK(!threw && text.empty());
    CHECK(fs::exists(odd) && fs::exists(inside) && fs::exists(p.old / name / "manifest.txt"));
    CHECK(!fs::exists(p.old / "doa2u-20250102-000000"));
  }
  // a file that comes while the sets are being removed
  {
    const Places p(Row("a late file"), "stages");
    Make(p, again);
    MakeOld(p, {"doa2u-20250101-000000", "doa2u-20250102-000000"});
    fs::path late;
    std::vector<std::string> lines;
    CHECK(imp::CompleteSwapAtStartFor(imp::kStageSwap, p.ud, [&](const std::string& line) {
      lines.push_back(line);
      if (!line.ends_with(kPruned) || !late.empty()) return;
      for (const char* set : {"doa2u-20250101-000000", "doa2u-20250102-000000"}) {
        if (fs::exists(p.old / set)) late = p.old / set / "mine.txt";
      }
      CHECK(!late.empty());
      WriteAll(late, "mine");
    }, Fixed()).empty());
    CHECK(!late.empty() && ReadAll(late) == "mine");
    CHECK(!lines.empty() && Has(lines.back(), doa4::Utf8(late.parent_path()) + " could not be removed ("));
  }
#if defined(_WIN32)
  // a file that another program holds: the rest goes at a later swap
  {
    const Places p(Row("half way"), "stages");
    Make(p, again);
    MakeOld(p, {name.c_str()});
    Log log;
    {
      std::ifstream open(p.old / name / "aquarium.stage_dat.bin.pak", std::ios::binary);
      CHECK(bool(open));
      CHECK(Swap(p, &log).empty());
    }
    // the held file's own reason, not that the folder is not empty
    CHECK(log.Any(name + " could not be removed (" + std::system_category().message(ERROR_SHARING_VIOLATION) + ")"));
    CHECK((Names(p.old / name) == V{"aquarium.stage_dat.bin.pak", "manifest.txt"} ||
           Names(p.old / name) == V{"aquarium.stage_dat.bin.pak"}));
    MakeSet(p.N, "newer");
    MakeMarker(p.M, "newer");
    imp::SwapSeams later;
    later.stamp = [] { return std::string("20261129-130000"); };
    CHECK(imp::CompleteSwapAtStartFor(imp::kStageSwap, p.ud, nullptr, later).empty());
    CHECK((Names(p.old) == V{"doa2u-20261129-130000"}));
  }
#endif
}

// A folder name with blanks and letters that no code page holds together.
void TestFolderNames() {
  std::printf("group user data below a folder with blanks and other letters\n");
  const Places p(Row(doa4::PathFromUtf8("Ka\xC5\x9Bumi \xE9\x9B\xAA \xC3\xA4 1")), "stages");
  Make(p, {New::kWhole, Mark::kGood, Set::kWhole, Mark::kGood, Used::kFolder});
  Log log;
  CHECK(Swap(p, &log).empty());
  CHECK(ReadAll(p.C / "manifest.txt") == SetManifest("new"));
  CHECK((Names(p.old) == std::vector<std::string>{"doa2u-" + kStamp}));
  CHECK(log.Any("\xE9\x9B\xAA"));
}

}  // namespace

int main() {
  // The names above the user data hold neither "stage" nor "costume": the checks look for those words in the lines.
  const auto now = std::chrono::system_clock::now().time_since_epoch().count();
  g_data = fs::temp_directory_path() / "doa4_doa2u_swap_kinds_test" / ("data-" + std::to_string(now));
  fs::create_directories(g_data);
  TestTexts();
  TestNoFolderOnTheScreen();
  TestDamagedNewBesideFinished();
  TestOneOldSet();
  TestWhatIsAnOldSet();
  TestFolderNames();
  TestEveryState();
  std::error_code ec;
  if (g_failures == 0) fs::remove_all(g_data, ec);
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
