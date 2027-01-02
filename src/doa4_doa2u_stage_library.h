// Which files the DOA2U stages come from: the installed set <ud>/stages/doa2u, which `stages` of tools/doa2u_importer makes
// and the swap at start (doa4_doa2u_import_swap.h, kStageSwap) puts in place, or the folders of custom_stages/slots of a
// self-built game. No game or SDK types, so the host test (tests/host/doa2u_stage_library_host_test.cpp) runs the same code
// as the game.
//
// manifest.txt of a set (written by stages/run.py, words separated by one blank, lines by LF):
//   version 1
//   stages_version <n>
//   stage <name> <stages_version> <fingerprint>     SHA-256 of stage_dat.bin and motion.bin, one after the other
//   file <name> <size> <sha1>
// The files of a stage: <stage>.stage.tp.pak, <stage>.stage_hd.tp.pak (upscaled textures), <stage>.stage_dat.bin.pak,
// <stage>.motion.bin and <stage>.sfx_*.wav. Nothing in a manifest is trusted: a name counts only when it is one of these for
// one of the three stages, so no line can lead out of the folder.
#pragma once

#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_doa2u_import_swap.h"
#include "doa4_doa2u_stage_names.h"

namespace doa4::doa2u_stages {

enum class StageTextures { kUpscaled, kOriginal };
// The setting doa4_doa2u_stage_textures. Anything but "upscaled" and "original" counts as upscaled, with *known false.
StageTextures StageTexturesOf(std::string_view setting, bool* known = nullptr);

struct StageFiles {
  std::string name;
  std::filesystem::path tp, dat, motion;
  std::vector<std::filesystem::path> sfx;
  bool upscaled = false;    // tp holds the upscaled textures
  int stages_version = 0;   // 0: from custom_stages
  std::string fingerprint;  // empty: from custom_stages
};

struct StageSet {
  std::vector<StageFiles> stages;     // in the order of the stage list
  std::vector<std::string> problems;  // UTF-8, one line each
  int stages_version = 0;             // of the set, 0 without one
};

// What Install (doa4_doa2u_stages.h) really put into the stage list.
struct ListedStages {
  std::vector<std::string> Missing() const;  // the stages of kStageNames that are not in names
  std::vector<std::string> names;            // in the order of the stage list
  bool custom = false;  // the folders of custom_stages/slots were used, not the set; names are then the folders' names
};

struct StageManifest {
  struct Stage {
    std::string name;
    int stages_version = 0;
    std::string fingerprint;
    std::vector<doa2u_import::LibraryFile> files;
  };
  std::vector<Stage> stages;  // in the order of the stage list
  std::vector<std::string> problems;
  int stages_version = 0;
};
StageManifest ReadStageManifest(std::string_view text);

// The installed set. Checks the size of every listed file and the SHA-1 of those that will be used. A stage without its
// data, motion or textures is left out; without its upscaled textures it has the original ones; a bad sound is left out
// alone. No set at all is no problem.
StageSet LoadStageSet(const std::filesystem::path& user_data, StageTextures want);

// The folders of custom_stages/slots with both stage files, in the order of their names. Nothing is checked here.
// A folder whose name is no valid text is not used and gives a problem. `sounds`: the names of the sounds that the game knows.
StageSet FolderStageSet(const std::filesystem::path& slots, std::span<const char* const> sounds);

// The stage's file for a sound of the game (sfx_....wav), or null.
const std::filesystem::path* SoundFile(const StageFiles& stage, std::string_view sound);

}  // namespace doa4::doa2u_stages
