// The installed set of DOA2U stages. See doa4_doa2u_stage_library.h.

#include "doa4_doa2u_stage_library.h"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <optional>
#include <system_error>
#include <utility>

#include "doa4_doa2u_stage_files.h"
#include "doa4_utf8.h"

namespace doa4::doa2u_stages {

namespace fs = std::filesystem;
using doa2u_import::LibraryFile;

namespace {

constexpr uint64_t kMostManifestBytes = 1u << 20;  // a real one has less than 3000
constexpr size_t kMostLineProblems = 5;            // so that a file of anything else does not fill the log

// Every blank separates: two in a row give an empty word, which matches nothing.
std::vector<std::string_view> Words(std::string_view line) {
  std::vector<std::string_view> out;
  for (size_t at; (at = line.find(' ')) != line.npos; line.remove_prefix(at + 1)) out.push_back(line.substr(0, at));
  out.push_back(line);
  return out;
}

template <typename T>
bool ReadNumber(std::string_view word, size_t most_digits, T& out) {
  if (word.empty() || word.size() > most_digits || word.find_first_not_of("0123456789") != word.npos) return false;
  return std::from_chars(word.data(), word.data() + word.size(), out).ec == std::errc();
}

bool IsHex(std::string_view word, size_t digits) {
  return word.size() == digits && word.find_first_not_of("0123456789abcdef") == word.npos;
}

const LibraryFile* FileOf(const StageManifest::Stage& stage, std::string_view file) {
  for (const LibraryFile& f : stage.files) {
    if (std::string_view(f.name).substr(stage.name.size() + 1) == file) return &f;
  }
  return nullptr;
}

// What is wrong with a file that will be used, or "".
std::string UseProblem(const fs::path& dir, const LibraryFile& file) {
  const std::string why = doa2u_import::SizeProblem(dir, file);
  return why.empty() ? doa2u_import::ContentProblem(dir, file) : why;
}

std::optional<StageFiles> CheckStage(const fs::path& dir, const StageManifest::Stage& stage, StageTextures want,
                                     std::vector<std::string>& problems) {
  StageFiles out{.name = stage.name, .stages_version = stage.stages_version, .fingerprint = stage.fingerprint};
  const auto left_out = [&](const std::string& why) {
    problems.push_back("The stage " + stage.name + " is left out: " + why);
    return std::nullopt;
  };
  const LibraryFile *textures = FileOf(stage, kTextures), *upscaled = FileOf(stage, kUpscaledTextures);
  const LibraryFile *data = FileOf(stage, kData), *motion = FileOf(stage, kMotion);
  for (const auto& [file, form] : {std::pair{data, kData}, {motion, kMotion}, {textures, kTextures}}) {
    if (!file) return left_out(stage.name + "." + std::string(form) + " is not in manifest.txt");
  }
  for (const LibraryFile* file : {data, motion}) {
    if (const std::string why = UseProblem(dir, *file); !why.empty()) return left_out(why);
  }
  if (upscaled && want == StageTextures::kUpscaled) {
    const std::string why = UseProblem(dir, *upscaled);
    out.upscaled = why.empty();
    if (!why.empty()) problems.push_back("The stage " + stage.name + " has its original textures: " + why);
  }
  const LibraryFile* other = out.upscaled ? textures : want == StageTextures::kOriginal ? upscaled : nullptr;
  if (other) {
    if (const std::string why = doa2u_import::SizeProblem(dir, *other); !why.empty()) {
      problems.push_back("A file of the stage " + stage.name + " that is not in use now is damaged: " + why);
    }
  }
  if (!out.upscaled) {
    if (const std::string why = UseProblem(dir, *textures); !why.empty()) return left_out(why);
  }
  for (const LibraryFile& file : stage.files) {
    if (!file.name.ends_with(".wav")) continue;
    if (const std::string why = UseProblem(dir, file); !why.empty()) {
      problems.push_back("A sound of the stage " + stage.name + " is left out: " + why);
    } else {
      out.sfx.push_back(dir / file.name);
    }
  }
  out.tp = dir / (out.upscaled ? upscaled : textures)->name;
  out.dat = dir / data->name;
  out.motion = dir / motion->name;
  return out;
}

}  // namespace

std::vector<std::string> ListedStages::Missing() const {
  std::vector<std::string> out;
  for (const std::string_view name : kStageNames) {
    if (std::find(names.begin(), names.end(), name) == names.end()) out.emplace_back(name);
  }
  return out;
}

StageTextures StageTexturesOf(std::string_view setting, bool* known) {
  if (known) *known = setting == "upscaled" || setting == "original";
  return setting == "original" ? StageTextures::kOriginal : StageTextures::kUpscaled;
}

StageManifest ReadStageManifest(std::string_view text) {
  StageManifest out;
  std::array<StageManifest::Stage, kStageNames.size()> stages;  // a name: its line was there
  size_t bad = 0, number = 0;
  while (!text.empty()) {
    const size_t end = std::min(text.find('\n'), text.size());
    const std::string_view line = text.substr(0, end);
    text.remove_prefix(std::min(end + 1, text.size()));
    if (++number == 1) {
      if (line == "version 1") continue;
      out.problems.push_back("manifest.txt is not one that this version of the game can read");
      return out;
    }
    if (line.empty()) continue;
    const std::vector<std::string_view> w = Words(line);
    std::string why = "it is not known";
    if (int version = 0; w.size() == 2 && w[0] == "stages_version" && ReadNumber(w[1], 9, version) && version > 0) {
      if (out.stages_version == 0) {
        out.stages_version = version;
        continue;
      }
      why = "the version is there already";
    } else if (w.size() == 4 && w[0] == "stage" && ReadNumber(w[2], 9, version) && version > 0 && IsHex(w[3], 64)) {
      const auto at = std::find(kStageNames.begin(), kStageNames.end(), w[1]);
      if (at != kStageNames.end()) {
        StageManifest::Stage& stage = stages[size_t(at - kStageNames.begin())];
        if (stage.name.empty()) {
          stage.name = w[1];
          stage.stages_version = version;
          stage.fingerprint = w[3];
          continue;
        }
        why = "the stage is there already";
      }
    } else if (LibraryFile file; w.size() == 4 && w[0] == "file" && ReadNumber(w[2], 12, file.size) && IsHex(w[3], 40)) {
      if (const std::optional<size_t> at = StageOfFile(w[1])) {
        std::vector<LibraryFile>& files = stages[*at].files;
        file.name = w[1];
        file.sha1 = w[3];
        if (std::none_of(files.begin(), files.end(), [&](const LibraryFile& f) { return f.name == file.name; })) {
          files.push_back(std::move(file));
          continue;
        }
        why = "the file is there already";
      }
    }
    // never the line itself: it may hold anything
    if (++bad <= kMostLineProblems) out.problems.push_back("Line " + std::to_string(number) + " of manifest.txt is not used: " + why);
  }
  if (number == 0) out.problems.push_back("manifest.txt is empty");
  if (bad > kMostLineProblems) {
    out.problems.push_back(std::to_string(bad - kMostLineProblems) + " more lines of manifest.txt are not used");
  }
  for (size_t i = 0; i < stages.size(); ++i) {
    if (!stages[i].name.empty()) {
      out.stages.push_back(std::move(stages[i]));
    } else if (!stages[i].files.empty()) {
      out.problems.push_back("manifest.txt has files of " + std::string(kStageNames[i]) + ", but not the stage");
    }
  }
  return out;
}

StageSet LoadStageSet(const fs::path& user_data, StageTextures want) {
  StageSet out;
  const fs::path dir = user_data / "stages" / "doa2u", path = dir / "manifest.txt";
  std::error_code ec;
  if (fs::status(dir, ec).type() == fs::file_type::not_found) return out;
  const auto unread = [&](const std::string& why) {
    out.problems.push_back("There are no DOA2U stages: " + Utf8(path) + why);
    return out;
  };
  const uint64_t size = fs::file_size(path, ec);
  if (ec == std::errc::no_such_file_or_directory) return unread(" is missing");
  if (ec) return unread(" cannot be read right now");
  if (size > kMostManifestBytes) return unread(" is too large");
  std::string text(size_t(size), '\0');
  std::ifstream in(path, std::ios::binary);
  if (!in || (size != 0 && !in.read(text.data(), std::streamsize(size)))) return unread(" cannot be read right now");

  StageManifest manifest = ReadStageManifest(text);
  out.problems = std::move(manifest.problems);
  out.stages_version = manifest.stages_version;
  for (const StageManifest::Stage& stage : manifest.stages) {
    if (std::optional<StageFiles> files = CheckStage(dir, stage, want, out.problems)) {
      out.stages.push_back(std::move(*files));
    }
  }
  return out;
}

StageSet FolderStageSet(const fs::path& slots, std::span<const char* const> sounds) {
  StageSet out;
  std::error_code ec;
  if (!fs::is_directory(slots, ec)) return out;
  std::vector<fs::path> folders;
  const std::string why = ForEachEntry(slots, [&](const fs::directory_entry& entry) {
    std::error_code dir_ec;
    if (entry.is_directory(dir_ec)) folders.push_back(entry.path());
    return true;
  });
  if (!why.empty()) out.problems.push_back(Utf8(slots) + " could not be read to its end: " + why);
  std::sort(folders.begin(), folders.end());
  for (const fs::path& dir : folders) {
    // as it is under either name (a fresh converter run wins), else packed
    const auto first_of = [&](std::initializer_list<const char*> names) {
      for (const char* name : names) {
        if (fs::is_regular_file(dir / name, ec)) return dir / name;
      }
      return fs::path();
    };
    StageFiles stage{.tp = first_of({"stage.tp", "stage_AQU.tp", "stage.tp.pak"}),
                     .dat = first_of({"stage_dat.bin", "sAQU_dat.bin", "stage_dat.bin.pak"}),
                     .motion = dir / "motion.bin"};
    if (stage.tp.empty() || stage.dat.empty()) continue;
    std::optional<std::string> name = TryUtf8(dir.filename());
    if (!name) {
      out.problems.push_back("A folder in " + Utf8(slots) + " is not used: its name cannot be read as text");
      continue;
    }
    stage.name = std::move(*name);
    for (const char* sound : sounds) {
      if (fs::is_regular_file(dir / sound, ec)) stage.sfx.push_back(dir / sound);
    }
    out.stages.push_back(std::move(stage));
  }
  return out;
}

const fs::path* SoundFile(const StageFiles& stage, std::string_view sound) {
  for (const fs::path& path : stage.sfx) {
    const std::string name = Utf8(path.filename());
    if (name == sound || (name.size() > sound.size() && name.ends_with(sound) && name[name.size() - sound.size() - 1] == '.')) {
      return &path;
    }
  }
  return nullptr;
}

}  // namespace doa4::doa2u_stages
