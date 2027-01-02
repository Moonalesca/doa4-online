// Host test of the installed set of DOA2U stages (src/doa4_doa2u_stage_library.h): the manifest that the real command wrote,
// manifests that hold anything else, which stages and textures come out of a set for each kind of damage, and the folders
// of a self-built game. The sets are made here from short made-up files, below %TEMP%\doa4_doa2u_stage_library_test.
//
// With a user data folder that holds a real installed set in DOA4_TEST_STAGES_USER_DATA it is read too, with the time it took.
// Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#if defined(_WIN32)
#define _CRT_SECURE_NO_WARNINGS  // getenv
#endif

#include "../../src/doa4_doa2u_stage_library.h"
#include "../../src/doa4_gamefiles.h"
#include "../../src/doa4_utf8.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <functional>
#include <map>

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

namespace fs = std::filesystem;
using namespace doa4::doa2u_stages;
using Lines = std::vector<std::string>;

namespace {

// Written by `python -m doa2u_importer stages` on 2026-12-26 from a player's own games.
const std::string kReal =
    "version 1\n"
    "stages_version 1\n"
    "stage aquarium 1 d5c8d7c0324b5caa0961765025f5154128e1bb9d2037a00ca1629ddfee2ed88f\n"
    "stage frozen_peaks 1 d18096b3fc2abcdb2dc872724d7a12f516d7442a2ac2fcb38ee896a13aa1e3b5\n"
    "stage new_zack_island 1 59dd7e7cf3fe74c849f3194d2eed09214c18703d2d0836f7b47d1091e6910de9\n"
    "file aquarium.motion.bin 68276 3eca0d495b7cfbf967c29a4c9a81194042485662\n"
    "file aquarium.sfx_sea_arch_hit.wav 47884 f822bbfe8532b51104f82dc7fa03c8fb786ffd01\n"
    "file aquarium.sfx_sea_chain_hit.wav 141484 05b0d24c76dd8350ddadd7a499ce070c1ef76f3f\n"
    "file aquarium.sfx_sea_glass_hit.wav 31504 d682cab2723ae22491339b2b06e42126b8450e61\n"
    "file aquarium.stage.tp.pak 2616097 ff222539fd9c9d3dabc9aedd03e27cbdcf37afc1\n"
    "file aquarium.stage_dat.bin.pak 14134 aa6417970197900301a8d670334592f7626ad215\n"
    "file frozen_peaks.motion.bin 40302 9025f3096e5bbfc9620a752cff21e631c550de4e\n"
    "file frozen_peaks.sfx_crystal_shatter.wav 131344 f7cdff95ce358fff436b56171c2be46ba4b8c590\n"
    "file frozen_peaks.sfx_gl_ice_scrape.wav 25134 833e9bf4296e9e3aca116f5ecfe751d7427a0462\n"
    "file frozen_peaks.sfx_gl_snow_impact.wav 51134 44b504685bb02bbabeb31534e8f305d38db14867\n"
    "file frozen_peaks.sfx_gl_snow_step1.wav 25134 26568c6d7d83bca00a51c32644dc160d476dcf1c\n"
    "file frozen_peaks.sfx_gl_snow_step2.wav 19154 49ed55ae9352459ac9c8a04ba740696def02292a\n"
    "file frozen_peaks.sfx_gl_wind_blizzard.wav 401004 85345b4882ccfda99f9fe505667cb86742ed6dcc\n"
    "file frozen_peaks.sfx_gl_wind_cave.wav 187484 691b733f91b8e1161919f6907b8ffdc2989c5bdc\n"
    "file frozen_peaks.sfx_shard_bounce1.wav 72064 614555919fbb8335dfb9246c59c811278111336c\n"
    "file frozen_peaks.sfx_shard_bounce2.wav 25134 a0ae3560d5261602416b1514747f2ed0083f8291\n"
    "file frozen_peaks.sfx_snowman_break.wav 113404 f4cd92381c71b91336622d8f14f4f63f6d90db74\n"
    "file frozen_peaks.stage.tp.pak 4518734 9a957237c302c26a5ef2d66c8dd60c58074622c4\n"
    "file frozen_peaks.stage_dat.bin.pak 50098 6db0e2e31e55d591f2add319dd3a57a4517ba511\n"
    "file new_zack_island.motion.bin 332 01a36a04a7c1d973cb8fd2b93e4858f552add252\n"
    "file new_zack_island.sfx_bc_coco_bounce.wav 9404 956cbc88c7a4a4c592c6d32ef41ce77a5d733d03\n"
    "file new_zack_island.sfx_bc_coco_kick.wav 13044 7700687257e7ab873222fdaf047b8bed91804d0b\n"
    "file new_zack_island.sfx_bc_gull1.wav 36054 12751d0ed2dfcfa70d07705a573b3bbbcdcb6969\n"
    "file new_zack_island.sfx_bc_gull2.wav 39564 f694ac8aac69b8c4d344638fc5d47670a70aa7e9\n"
    "file new_zack_island.sfx_bc_palm_shake.wav 30724 320d34b76aaa6f6e0a007c45e30a5da8486c1b67\n"
    "file new_zack_island.sfx_bc_splash.wav 63614 be2d379a1cc8332695421a055aa03db762202cb4\n"
    "file new_zack_island.sfx_bc_surf_loop.wav 605324 c1ac79f84dadabc186fde83300dbf8a6049e5889\n"
    "file new_zack_island.sfx_bc_wave_swell.wav 117434 cd61d3ff8ec770bb94b4a90a051a0f3089c0b4d4\n"
    "file new_zack_island.stage.tp.pak 3214282 a8f2df6e39d8dc56d1080bc2b765520c55ad5894\n"
    "file new_zack_island.stage_dat.bin.pak 50464 0cdc8cbf0e80cd25094eb225cd4688e76ac9fe9c\n"
    ;

fs::path g_data;

void Same(int line, const Lines& got, const Lines& want) {
  ++g_checks;
  if (got == want) return;
  ++g_failures;
  std::printf("FAIL %s:%d: other lines\n", __FILE__, line);
  for (const std::string& s : want) std::printf("    want %s\n", s.c_str());
  for (const std::string& s : got) std::printf("    got  %s\n", s.c_str());
}
#define SAME(got, ...) Same(__LINE__, got, Lines __VA_ARGS__)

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

Lines Names(const StageSet& set) {
  Lines out;
  for (const StageFiles& s : set.stages) out.push_back(s.name);
  return out;
}
Lines Missing(const StageSet& set) { return ListedStages{Names(set)}.Missing(); }
Lines Files(const std::vector<fs::path>& paths) {
  Lines out;
  for (const fs::path& p : paths) out.push_back(doa4::Utf8(p.filename()));
  return out;
}

const std::string kPrint(64, '5');
const std::string kSha = "a9993e364706816aba3e25717850c26c9cd0d89d";  // SHA-1("abc"), the FIPS 180 example
const Lines kAll = {"frozen_peaks", "new_zack_island", "aquarium"};

// ---- manifest.txt ------------------------------------------------------------------------------------------------

void TestRealManifest() {
  std::printf("group the manifest of the real command\n");
  const StageManifest m = ReadStageManifest(kReal);
  CHECK(m.problems.empty());
  CHECK(m.stages_version == 1);
  CHECK(m.stages.size() == 3);
  if (m.stages.size() != 3) return;
  size_t files = 0;
  for (size_t i = 0; i < 3; ++i) {
    CHECK(m.stages[i].name == kAll[i]);
    CHECK(m.stages[i].stages_version == 1);
    CHECK(kReal.find("stage " + kAll[i] + " 1 " + m.stages[i].fingerprint + "\n") != std::string::npos);
    CHECK(m.stages[i].fingerprint.size() == 64);
    for (const auto& f : m.stages[i].files) {
      CHECK(f.name.starts_with(kAll[i] + "."));
      CHECK(kReal.find("\nfile " + f.name + " " + std::to_string(f.size) + " " + f.sha1 + "\n") != std::string::npos);
    }
    files += m.stages[i].files.size();
  }
  CHECK(files == 30);
  CHECK(m.stages[0].files.size() == 13 && m.stages[1].files.size() == 11 && m.stages[2].files.size() == 6);
}

void TestManifestLines() {
  std::printf("group lines that a manifest must not hold\n");
  const std::string head = "version 1\nstages_version 7\nstage aquarium 3 " + kPrint + "\n";
  const auto only = [&](const std::string& line) {  // the problem of line 4, "" when the line counts
    const StageManifest m = ReadStageManifest(head + line + "\n");
    CHECK(m.stages.size() == 1 && m.stages_version == 7);
    if (m.stages.size() == 1) CHECK(m.stages[0].files.size() == (m.problems.empty() ? 1u : 0u));
    return m.problems.empty() ? std::string() : m.problems.size() == 1 ? m.problems[0] : "more than one line";
  };
  const std::string tail = " 3 " + kSha, unknown = "Line 4 of manifest.txt is not used: it is not known";
  for (const char* good : {"stage.tp.pak", "stage_hd.tp.pak", "stage_dat.bin.pak", "motion.bin", "sfx_a.wav", "sfx_Sea_2.wav"}) {
    CHECK(only("file aquarium." + std::string(good) + tail).empty());
  }
  for (const char* bad :
       {"aquarium", "aquarium.", "aquarium.stage.tp", "aquarium.stage.tp.pak.", "aquarium.stage.tp.pak/x", "aquarium.motion.bin2",
        "aquarium.sfx_.wav", "aquarium.sfx_a.wav.exe", "aquarium.sfx_a.mp3", "aquarium.sfx_../../a.wav", "aquarium.sfx_a/b.wav",
        "aquarium.sfx_a\\b.wav", "aquarium.sfx_a:b.wav", "aquarium.sfx_a.b.wav", "aquarium.sfxa.wav", "aquarium.manifest.txt",
        "../aquarium.motion.bin", "C:aquarium.motion.bin", "/aquarium.motion.bin", "./aquarium.motion.bin", "x/aquarium.motion.bin",
        "xaquarium.motion.bin", "Aquarium.motion.bin", "aquarium2.motion.bin", "kyoto.motion.bin", ".motion.bin", "motion.bin",
        "aquarium\x01.motion.bin", "aquarium.sfx_\xC3\xA4.wav", "aquarium.MOTION.BIN"}) {
    const std::string why = only("file " + std::string(bad) + tail);
    CHECK(why == unknown);
    if (why != unknown) std::printf("    %s\n", bad);
  }
  const std::string f = "file aquarium.motion.bin ";
  for (const std::string& bad :
       Lines{f + "3", f + "3 " + kSha + " x", f + " 3 " + kSha, f + "3  " + kSha, f + "-3 " + kSha, f + "+3 " + kSha, f + "0x3 " + kSha,
        f + "3.0 " + kSha, f + "1234567890123 " + kSha, f + "3 " + kSha.substr(1), f + "3 " + kSha + "0",
        f + "3 A" + kSha.substr(1), f + "3 " + kSha + "\r", " " + f + "3 " + kSha, "FILE aquarium.motion.bin 3 " + kSha,
        std::string("part 1"), "version 1", "stages_version", std::string("stages_version 0"), std::string("stages_version -1"),
        std::string("stages_version 1234567890"), "stages_version 7 7", "stage kyoto 1 " + kPrint, "stage ../aquarium 1 " + kPrint,
        "stage new_zack_island 0 " + kPrint, "stage new_zack_island 1 " + kPrint.substr(1), "stage new_zack_island 1", std::string(5000, 'x'),
        std::string("\0file", 5)}) {
    CHECK(only(bad) == unknown);
    if (only(bad) != unknown) std::printf("    %s\n", bad.c_str());
  }
  // doubles: the first one counts
  const StageManifest m = ReadStageManifest(head + f + "3 " + kSha + "\n" + f + "4 " + kSha + "\nstage aquarium 9 " + std::string(64, '6') +
                                            "\nstages_version 8\n");
  SAME(m.problems, {"Line 5 of manifest.txt is not used: the file is there already", "Line 6 of manifest.txt is not used: the stage is there already",
                    "Line 7 of manifest.txt is not used: the version is there already"});
  CHECK(m.stages_version == 7 && m.stages.size() == 1 && m.stages[0].stages_version == 3 && m.stages[0].fingerprint == kPrint);
  CHECK(m.stages.size() == 1 && m.stages[0].files.size() == 1 && m.stages[0].files[0].size == 3);
  // another version, none, nothing: no stages and one line
  const std::string rest = head.substr(head.find('\n') + 1);
  for (const std::string& first : Lines{"version 2\n", "version 10\n", "version 1\r\n", "version 1 \n", "\nversion 1\n", ""}) {
    const StageManifest other = ReadStageManifest(first + rest);
    CHECK(other.stages.empty() && other.stages_version == 0);
    SAME(other.problems, {"manifest.txt is not one that this version of the game can read"});
  }
  SAME(ReadStageManifest("").problems, {"manifest.txt is empty"});
  // the order of the lines and of the stages in it does not matter, nor a missing last line end
  const StageManifest turned = ReadStageManifest("version 1\n" + f + "3 " + kSha + "\nstage new_zack_island 1 " + kPrint + "\nstage aquarium 1 " + kPrint +
                                                 "\nstage frozen_peaks 1 " + kPrint + "\nstages_version 1");
  CHECK(turned.problems.empty() && turned.stages_version == 1 && turned.stages.size() == 3);
  if (turned.stages.size() == 3) {
    CHECK(turned.stages[0].name == kAll[0] && turned.stages[1].name == kAll[1] && turned.stages[2].name == kAll[2]);
    CHECK(turned.stages[2].files.size() == 1);
  }
  SAME(ReadStageManifest("version 1\n" + f + "3 " + kSha + "\n").problems, {"manifest.txt has files of aquarium, but not the stage"});
  // rubbish gives a few lines, not thousands
  std::string rubbish = "version 1\n";
  for (int i = 0; i < 3000; ++i) rubbish += "x\n";
  const Lines few = ReadStageManifest(rubbish).problems;
  CHECK(few.size() == 6 && few.back() == "2995 more lines of manifest.txt are not used");
}

// ---- the installed set -------------------------------------------------------------------------------------------

struct MadeSet {
  std::map<std::string, std::string> files;  // on the disk
  std::map<std::string, std::string> listed;  // in the manifest
  std::string text;                           // the manifest, when it is not made from `listed`

  explicit MadeSet(bool upscaled = false) {
    for (const std::string& stage : kAll) {
      for (const char* file : {"motion.bin", "sfx_one.wav", "sfx_two.wav", "stage.tp.pak", "stage_dat.bin.pak"}) Add(stage + "." + file);
      if (upscaled) Add(stage + ".stage_hd.tp.pak");
    }
  }
  void Add(const std::string& name) { files[name] = listed[name] = "what is in " + name; }
  std::string Manifest() const {
    if (!text.empty()) return text;
    std::string out = "version 1\nstages_version 4\n";
    int version = 4;
    for (const char* stage : {"aquarium", "frozen_peaks", "new_zack_island"}) {
      out += "stage " + std::string(stage) + " " + std::to_string(version++) + " " + std::string(64, stage[0] == 'n' ? '1' : stage[0]) + "\n";
    }
    for (const auto& [name, data] : listed) {
      out += "file " + name + " " + std::to_string(data.size()) + " " + doa4::gamefiles::Sha1Hex(data.data(), data.size()) + "\n";
    }
    return out;
  }
  fs::path Write(const fs::path& name = "set") const {
    const fs::path ud = g_data / name;
    std::error_code ec;
    fs::remove_all(ud, ec);
    fs::create_directories(ud, ec);
    for (const auto& [file, data] : files) WriteAll(ud / "stages" / "doa2u" / file, data);
    WriteAll(ud / "stages" / "doa2u" / "manifest.txt", Manifest());
    return ud;
  }
};

// Each kind of damage to a file, and what the game says about it.
struct Harm {
  const char* what;
  std::function<void(std::string&)> change;  // empty: the file is gone
  std::string says;
};
std::vector<Harm> Harms(const std::string& file) {
  const std::string size = std::to_string(MadeSet().files.contains(file) ? MadeSet().files.at(file).size() : MadeSet(true).files.at(file).size());
  return {{"gone", nullptr, file + " is missing"},
          {"cut", [](std::string& s) { s.resize(4); }, file + " has 4 bytes, not " + size},
          {"one byte", [](std::string& s) { s.back() ^= 1; }, file + " does not hold what the import wrote"}};
}

void TestWholeSet() {
  std::printf("group a whole set\n");
  for (const StageTextures want : {StageTextures::kUpscaled, StageTextures::kOriginal}) {
    for (const bool has_upscaled : {false, true}) {
      const fs::path ud = MadeSet(has_upscaled).Write();
      const StageSet set = LoadStageSet(ud, want);
      SAME(set.problems, {});
      CHECK(Names(set) == kAll);
      CHECK(Missing(set).empty());
      CHECK(set.stages_version == 4);
      const bool upscaled = has_upscaled && want == StageTextures::kUpscaled;
      for (const StageFiles& s : set.stages) {
        const fs::path dir = ud / "stages" / "doa2u";
        CHECK(s.tp == dir / (s.name + (upscaled ? ".stage_hd.tp.pak" : ".stage.tp.pak")));
        CHECK(s.dat == dir / (s.name + ".stage_dat.bin.pak"));
        CHECK(s.motion == dir / (s.name + ".motion.bin"));
        CHECK((Files(s.sfx) == Lines{s.name + ".sfx_one.wav", s.name + ".sfx_two.wav"}));
        CHECK(s.upscaled == upscaled);
      }
      if (set.stages.size() != 3) continue;
      CHECK(set.stages[0].stages_version == 5 && set.stages[1].stages_version == 6 && set.stages[2].stages_version == 4);
      CHECK(set.stages[0].fingerprint == std::string(64, 'f') && set.stages[2].fingerprint == std::string(64, 'a'));
    }
  }
}

void TestUpscaledTextures() {
  std::printf("group the upscaled textures\n");
  const std::string hd = "frozen_peaks.stage_hd.tp.pak";
  for (const Harm& harm : Harms(hd)) {
    MadeSet made(true);
    if (harm.change) harm.change(made.files[hd]); else made.files.erase(hd);
    const fs::path ud = made.Write();
    const StageSet set = LoadStageSet(ud, StageTextures::kUpscaled);
    CHECK(Names(set) == kAll && Missing(set).empty());
    SAME(set.problems, {"The stage frozen_peaks has its original textures: " + harm.says});
    if (set.stages.size() != 3) continue;
    CHECK(!set.stages[0].upscaled && doa4::Utf8(set.stages[0].tp.filename()) == "frozen_peaks.stage.tp.pak");
    CHECK(set.stages[1].upscaled && set.stages[2].upscaled);  // the others keep theirs
    // with the original ones chosen it is not read, only its size is looked at
    const StageSet original = LoadStageSet(ud, StageTextures::kOriginal);
    CHECK(Names(original) == kAll);
    if (std::string(harm.what) == "one byte") {
      SAME(original.problems, {});
    } else {
      SAME(original.problems, {"A file of the stage frozen_peaks that is not in use now is damaged: " + harm.says});
    }
  }
  // there, but not in the manifest: it does not count, and there is nothing to say
  MadeSet made(true);
  made.listed.erase(hd);
  const StageSet set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
  CHECK(Names(set) == kAll && !set.stages[0].upscaled && set.stages[1].upscaled);
  SAME(set.problems, {});
}

void TestDamagedStage() {
  std::printf("group a stage that lost one of the files it needs\n");
  for (const std::string& stage : kAll) {
    Lines others = kAll;
    std::erase(others, stage);
    for (const char* form : {".stage_dat.bin.pak", ".motion.bin", ".stage.tp.pak"}) {
      const std::string file = stage + form;
      for (const Harm& harm : Harms(file)) {
        MadeSet made;
        if (harm.change) harm.change(made.files[file]); else made.files.erase(file);
        const StageSet set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
        CHECK(Names(set) == others);
        SAME(Missing(set), {stage});
        SAME(set.problems, {"The stage " + stage + " is left out: " + harm.says});
        CHECK(set.stages_version == 4);
      }
      MadeSet made;
      made.listed.erase(file);
      const StageSet set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
      CHECK(Names(set) == others);
      SAME(set.problems, {"The stage " + stage + " is left out: " + file + " is not in manifest.txt"});
    }
  }
  // the original textures are damaged, and the upscaled ones are good: the stage has those, unless the player wants the others
  const std::string tp = "aquarium.stage.tp.pak";
  for (const Harm& harm : Harms(tp)) {
    MadeSet made(true);
    if (harm.change) harm.change(made.files[tp]); else made.files.erase(tp);
    const fs::path ud = made.Write();
    const StageSet set = LoadStageSet(ud, StageTextures::kUpscaled);
    CHECK(Names(set) == kAll && set.stages[2].upscaled);
    if (std::string(harm.what) == "one byte") {  // only what is used is read
      SAME(set.problems, {});
    } else {
      SAME(set.problems, {"A file of the stage aquarium that is not in use now is damaged: " + harm.says});
    }
    const StageSet original = LoadStageSet(ud, StageTextures::kOriginal);
    SAME(Missing(original), {"aquarium"});
    SAME(original.problems, {"The stage aquarium is left out: " + harm.says});
  }
}

void TestDamagedSound() {
  std::printf("group a damaged sound\n");
  const std::string file = "new_zack_island.sfx_one.wav";
  for (const Harm& harm : Harms(file)) {
    MadeSet made;
    if (harm.change) harm.change(made.files[file]); else made.files.erase(file);
    const StageSet set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
    CHECK(Names(set) == kAll && Missing(set).empty());
    SAME(set.problems, {"A sound of the stage new_zack_island is left out: " + harm.says});
    if (set.stages.size() != 3) continue;
    SAME(Files(set.stages[1].sfx), {"new_zack_island.sfx_two.wav"});
    CHECK(set.stages[0].sfx.size() == 2 && set.stages[2].sfx.size() == 2);
  }
}

void TestNoSet() {
  std::printf("group no set, and one without a manifest that can be used\n");
  const fs::path none = g_data / "nothing here";
  const auto empty = [](const StageSet& set) { return set.stages.empty() && set.stages_version == 0; };
  StageSet set = LoadStageSet(none, StageTextures::kUpscaled);
  CHECK(empty(set) && set.problems.empty());
  CHECK(!fs::exists(none));  // and nothing is made
  fs::create_directories(none / "stages");
  fs::create_directories(none / "stages_work" / "doa2u.new");
  set = LoadStageSet(none, StageTextures::kUpscaled);
  CHECK(empty(set) && set.problems.empty());

  MadeSet made;
  fs::path ud = made.Write();
  const std::string path = doa4::Utf8(ud / "stages" / "doa2u" / "manifest.txt");
  fs::remove(ud / "stages" / "doa2u" / "manifest.txt");
  set = LoadStageSet(ud, StageTextures::kUpscaled);
  CHECK(empty(set));
  SAME(set.problems, {"There are no DOA2U stages: " + path + " is missing"});
  made.text = made.Manifest() + std::string(2u << 20, '\n');
  set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
  CHECK(empty(set));
  SAME(set.problems, {"There are no DOA2U stages: " + path + " is too large"});
  made.text = "version 2\n" + MadeSet().Manifest();
  set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
  CHECK(empty(set));
  SAME(set.problems, {"manifest.txt is not one that this version of the game can read"});
#if defined(_WIN32)
  // another program has a file open and lets nobody read it
  const auto held = [](const fs::path& file, const std::function<void()>& run) {
    const HANDLE h = CreateFileW(file.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    CHECK(h != INVALID_HANDLE_VALUE);
    run();
    CloseHandle(h);
  };
  ud = MadeSet().Write();
  held(ud / "stages" / "doa2u" / "manifest.txt", [&] {
    set = LoadStageSet(ud, StageTextures::kUpscaled);
    CHECK(empty(set));
    SAME(set.problems, {"There are no DOA2U stages: " + path + " cannot be read right now"});
  });
  held(ud / "stages" / "doa2u" / "aquarium.motion.bin", [&] {
    set = LoadStageSet(ud, StageTextures::kUpscaled);
    SAME(Missing(set), {"aquarium"});
    SAME(set.problems, {"The stage aquarium is left out: aquarium.motion.bin cannot be read right now"});
  });
  CHECK(Names(LoadStageSet(ud, StageTextures::kUpscaled)) == kAll);  // the next start has them again
#endif
}

// Two of the three stages were made, or a manifest leads somewhere else.
void TestPartOfASet() {
  std::printf("group a set of two stages, and lines that lead out of the folder\n");
  MadeSet made;
  std::erase_if(made.files, [](const auto& f) { return f.first.starts_with("new_zack_island"); });
  std::erase_if(made.listed, [](const auto& f) { return f.first.starts_with("new_zack_island"); });
  std::string text = made.Manifest();
  const size_t at = text.find("stage new_zack_island");
  text.erase(at, text.find('\n', at) + 1 - at);
  made.text = text;
  StageSet set = LoadStageSet(made.Write(), StageTextures::kUpscaled);
  CHECK((Names(set) == Lines{"frozen_peaks", "aquarium"}));
  SAME(Missing(set), {"new_zack_island"});
  SAME(set.problems, {});

  made = MadeSet();
  const std::string data = "outside";
  const fs::path ud = g_data / "set";
  made.text = made.Manifest() + "file ../../aquarium.sfx_out.wav 7 " + doa4::gamefiles::Sha1Hex(data.data(), data.size()) + "\nfile aquarium.sfx_/../../../x.wav 7 " +
              doa4::gamefiles::Sha1Hex(data.data(), data.size()) + "\n";
  made.Write();
  WriteAll(ud / "aquarium.sfx_out.wav", data);
  WriteAll(ud / "x.wav", data);
  set = LoadStageSet(ud, StageTextures::kUpscaled);
  CHECK(Names(set) == kAll);
  CHECK(set.stages.size() == 3 && set.stages[2].sfx.size() == 2);
  SAME(set.problems, {"Line 21 of manifest.txt is not used: it is not known", "Line 22 of manifest.txt is not used: it is not known"});
}

// A set goes the whole way: finished by the importer's names, put in place at the start, read.
void TestAfterTheSwap() {
  std::printf("group put in place and read, below a folder with blanks and other letters\n");
  const fs::path ud = MadeSet(true).Write(doa4::PathFromUtf8("Ka\xC5\x9Bumi \xE9\x9B\xAA \xC3\xA4 1"));
  fs::create_directories(ud / "stages_work");
  fs::rename(ud / "stages" / "doa2u", ud / "stages_work" / "doa2u.new");
  const std::string manifest = MadeSet(true).Manifest();
  WriteAll(ud / "stages_work" / "doa2u.ready", doa4::gamefiles::Sha1Hex(manifest.data(), manifest.size()) + "\n");
  CHECK(LoadStageSet(ud, StageTextures::kUpscaled).stages.empty());
  CHECK(doa4::doa2u_import::CompleteSwapAtStartFor(doa4::doa2u_import::kStageSwap, ud, nullptr, {}).empty());
  const StageSet set = LoadStageSet(ud, StageTextures::kUpscaled);
  CHECK(Names(set) == kAll);
  SAME(set.problems, {});
  CHECK(set.stages.size() == 3 && set.stages[0].upscaled && fs::exists(set.stages[0].tp) && set.stages[0].sfx.size() == 2);
  fs::remove(ud / "stages" / "doa2u" / "manifest.txt");
  const Lines why = LoadStageSet(ud, StageTextures::kUpscaled).problems;
  CHECK(why.size() == 1 && why[0].find("\xE9\x9B\xAA") != std::string::npos);
}

// ---- the folders of a self-built game, the setting, the sounds ----------------------------------------------------

void TestFolders() {
  std::printf("group the folders of custom_stages/slots\n");
  static constexpr const char* kSounds[] = {"sfx_a.wav", "sfx_b.wav"};
  const fs::path slots = g_data / "slots";
  CHECK(FolderStageSet(slots, kSounds).stages.empty() && FolderStageSet(slots, kSounds).problems.empty());
  const auto make = [&](const char* folder, std::initializer_list<const char*> files) {
    fs::create_directories(slots / folder);
    for (const char* file : files) WriteAll(slots / folder / file, file);
  };
  make("03_aquarium_sea", {"stage.tp.pak", "stage_dat.bin.pak", "motion.bin", "sfx_b.wav", "sfx_unknown.wav"});
  make("01_frozen_peaks", {"stage.tp", "stage_AQU.tp", "stage.tp.pak", "sAQU_dat.bin", "stage_dat.bin.pak", "sfx_b.wav", "sfx_a.wav"});
  make("02_new_zack_island_bc", {"stage_AQU.tp", "stage.tp.pak", "stage_dat.bin", "sAQU_dat.bin", "motion.bin"});
  make("04_no_data", {"stage.tp", "motion.bin"});
  make("05_no_textures", {"stage_dat.bin", "motion.bin"});
  make("06_folder_for_a_file", {"stage_dat.bin", "stage.tp/inside"});
  WriteAll(slots / "00_file", "a file");
  const StageSet set = FolderStageSet(slots, kSounds);
  SAME(set.problems, {});
  CHECK(set.stages_version == 0);
  CHECK((Names(set) == Lines{"01_frozen_peaks", "02_new_zack_island_bc", "03_aquarium_sea"}));
  if (set.stages.size() != 3) return;
  const StageFiles &a = set.stages[0], &b = set.stages[1], &c = set.stages[2];
  CHECK(a.tp == slots / "01_frozen_peaks" / "stage.tp" && a.dat == slots / "01_frozen_peaks" / "sAQU_dat.bin");
  CHECK(b.tp == slots / "02_new_zack_island_bc" / "stage_AQU.tp" && b.dat == slots / "02_new_zack_island_bc" / "stage_dat.bin");
  CHECK(c.tp == slots / "03_aquarium_sea" / "stage.tp.pak" && c.dat == slots / "03_aquarium_sea" / "stage_dat.bin.pak");
  CHECK(a.motion == slots / "01_frozen_peaks" / "motion.bin");  // it is not there: the one who reads it says so
  SAME(Files(a.sfx), {"sfx_a.wav", "sfx_b.wav"});
  CHECK(b.sfx.empty());
  SAME(Files(c.sfx), {"sfx_b.wav"});
  CHECK(!a.upscaled && a.stages_version == 0 && a.fingerprint.empty());
}

#if defined(_WIN32)
// NTFS takes names with half of a pair, which are no valid text.
void TestOddFolderName() {
  std::printf("group a folder name in custom_stages/slots that is no valid text\n");
  const fs::path slots = g_data / "odd slots", odd = slots / (std::wstring(L"x") + wchar_t(0xD800));
  const auto read = [&] {
    try {
      return FolderStageSet(slots, {});
    } catch (const std::exception&) {
      return StageSet{.problems = {"it threw"}};
    }
  };
  WriteAll(slots / "good" / "stage.tp", "x");
  WriteAll(slots / "good" / "stage_dat.bin", "x");
  CHECK(fs::create_directory(odd));
  SAME(read().problems, {});  // no stage in it, so it is not looked at
  SAME(Names(read()), {"good"});
  WriteAll(odd / "stage.tp", "x");
  SAME(read().problems, {});
  WriteAll(odd / "stage_dat.bin", "x");
  SAME(read().problems, {"A folder in " + doa4::Utf8(slots) + " is not used: its name cannot be read as text"});
  SAME(Names(read()), {"good"});
}
#endif

void TestListed() {
  std::printf("group what is listed, and what is missing\n");
  SAME(ListedStages{}.Missing(), {"frozen_peaks", "new_zack_island", "aquarium"});
  SAME((ListedStages{{"new_zack_island"}}.Missing()), {"frozen_peaks", "aquarium"});
  SAME((ListedStages{{"aquarium", "frozen_peaks", "new_zack_island"}}.Missing()), {});
  CHECK(!ListedStages{}.custom);
}

void TestSettingAndSounds() {
  std::printf("group the setting, and a sound by its name\n");
  const auto of = [](std::string_view text, StageTextures want, bool want_known) {
    bool known = !want_known;
    CHECK(StageTexturesOf(text, &known) == want);
    CHECK(known == want_known);
    CHECK(StageTexturesOf(text) == want);
  };
  of("upscaled", StageTextures::kUpscaled, true);
  of("original", StageTextures::kOriginal, true);
  for (const char* other : {"", "Original", "original ", "0", "hd"}) of(other, StageTextures::kUpscaled, false);

  StageFiles stage;
  stage.sfx = {fs::path("d.sfx_no.wav") / "aquarium.sfx_step1.wav", "x/sfx_step2.wav", "x/aquarium.sfx_one_step3.wav"};
  CHECK(SoundFile(stage, "sfx_step1.wav") == &stage.sfx[0]);
  CHECK(SoundFile(stage, "sfx_step2.wav") == &stage.sfx[1]);
  CHECK(SoundFile(stage, "sfx_no.wav") == nullptr);    // a folder's name
  CHECK(SoundFile(stage, "step3.wav") == nullptr);     // a part of a word
  CHECK(SoundFile(stage, "sfx_step3.wav") == nullptr);
}

void TimeRealSet() {
  const char* ud = std::getenv("DOA4_TEST_STAGES_USER_DATA");
  if (!ud || !*ud) return;
  std::printf("group a real set\n");
  for (int i = 0; i < 5; ++i) {
    const auto start = std::chrono::steady_clock::now();
    const StageSet set = LoadStageSet(doa4::PathFromUtf8(ud), StageTextures::kUpscaled);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    std::printf("  %zu stages in %.1f ms\n", set.stages.size(), ms);
    CHECK(Names(set) == kAll);
    SAME(set.problems, {});
  }
}

}  // namespace

int main() {
  TimeRealSet();  // first, so that its first line is the time of a set that nothing has read yet
  const auto now = std::chrono::system_clock::now().time_since_epoch().count();
  g_data = fs::temp_directory_path() / "doa4_doa2u_stage_library_test" / ("data-" + std::to_string(now));
  fs::create_directories(g_data);
  TestRealManifest();
  TestManifestLines();
  TestWholeSet();
  TestUpscaledTextures();
  TestDamagedStage();
  TestDamagedSound();
  TestNoSet();
  TestPartOfASet();
  TestAfterTheSwap();
  TestFolders();
#if defined(_WIN32)
  TestOddFolderName();
#endif
  TestListed();
  TestSettingAndSounds();
  std::error_code ec;
  if (g_failures == 0) fs::remove_all(g_data, ec);
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
