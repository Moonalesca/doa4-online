// Host test for reading a player's custom_stages folder (src/doa4_doa2u_stage_files.h): damaged sounds and folders.
#include "../../src/doa4_doa2u_stage_files.h"

#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>

using namespace doa4::doa2u_stages;
namespace fs = std::filesystem;

static int checks = 0, failures = 0;
#define CHECK(c)                                          \
  do {                                                    \
    ++checks;                                             \
    if (!(c)) {                                           \
      ++failures;                                         \
      std::printf("FAILED line %d: %s\n", __LINE__, #c);  \
    }                                                     \
  } while (0)

namespace {

std::string Le(uint32_t v, int bytes) {
  std::string s;
  for (int i = 0; i < bytes; ++i) s += static_cast<char>((v >> (8 * i)) & 0xFFu);
  return s;
}
std::string Part(const char* id, const std::string& body, int64_t length = -1) {
  return id + Le(static_cast<uint32_t>(length < 0 ? int64_t(body.size()) : length), 4) + body;
}
std::string Format(uint32_t kind = 1, uint32_t channels = 1, uint32_t rate = 22050, uint32_t bits = 16) {
  return Le(kind, 2) + Le(channels, 2) + Le(rate, 4) + Le(rate * channels * 2u, 4) + Le(channels * 2u, 2) + Le(bits, 2);
}
std::string Wav(const std::string& parts) { return "RIFF" + Le(uint32_t(parts.size() + 4u), 4) + "WAVE" + parts; }
const std::string kSound = Le(1, 2) + Le(0xFFFEu, 2) + Le(300, 2) + Le(4, 2);

WavPcm out;
std::string Read(const std::string& file, uint64_t size) {
  std::istringstream in(file);
  return ReadWavPcm16(in, size, out);
}
std::string Read(const std::string& file) { return Read(file, file.size()); }

void GoodSounds() {
  CHECK(Read(Wav(Part("fmt ", Format()) + Part("data", kSound))).empty());
  CHECK(out.rate == 22050u && out.channels == 1u);
  CHECK((out.samples == std::vector<int16_t>{1, -2, 300, 4}));
  CHECK(Read(Wav(Part("fmt ", Format(1, 2, 44100)) + Part("data", kSound))).empty());
  CHECK(out.rate == 44100u && out.channels == 2u && out.samples.size() == 4u);
  // other parts before, between and behind; one of odd length has a filler byte; a longer format
  CHECK(Read(Wav(Part("LIST", "abc") + "x" + Part("fmt ", Format() + Le(0, 2)) + Part("fact", Le(4, 4)) +
                 Part("data", kSound) + Part("LIST", "tail"))).empty());
  CHECK(out.samples.size() == 4u);
  // the last part may lack its filler byte
  CHECK(Read(Wav(Part("fmt ", Format()) + Part("data", kSound + "z"))).empty());
  CHECK(out.samples.size() == 4u);
}

void LengthsBeyondTheFile() {
  const std::string longer = "a part of it is longer than the file";
  const std::string f = Part("fmt ", Format());
  // one byte more than there is, and the largest number: neither asks for the memory
  CHECK(Read(Wav(f + Part("data", kSound, 9))) == longer && out.samples.capacity() == 0u);
  CHECK(Read(Wav(f + Part("data", kSound, 0xFFFFFFFF))) == longer && out.samples.capacity() == 0u);
  CHECK(Read(Wav(Part("fmt ", Format(), 0xFFFFFFFF))) == longer);
  CHECK(Read(Wav(Part("fmt ", Format(), 17))) == longer);
  CHECK(Read(Wav(Part("LIST", "abcd", 0xFFFFFFFF) + f)) == longer);
  CHECK(Read(Wav(f + Part("data", kSound, 8))).empty());
}

void OtherDamage() {
  const std::string f = Part("fmt ", Format()), d = Part("data", kSound);
  const std::string no_wav = "it is no WAV file", no_sound = "it holds no sound";
  CHECK(Read("") == no_wav);
  CHECK(Read("RIFF") == no_wav);
  CHECK(Read("RIFX" + Le(4, 4) + "WAVE" + f + d) == no_wav);
  CHECK(Read("RIFF" + Le(4, 4) + "AVI " + f + d) == no_wav);
  CHECK(Read(Wav("")) == no_sound);
  CHECK(Read(Wav(f)) == no_sound);
  CHECK(Read(Wav(f + "dat")) == no_sound);
  CHECK(Read(Wav(f + Part("data", ""))) == no_sound);
  CHECK(Read(Wav(f + Part("data", "a"))) == no_sound);
  CHECK(Read(Wav(Part("fmt ", Format(1, 2)) + Part("data", "ab"))) == no_sound);  // half a pair
  CHECK(Read(Wav(d + f)) == "its format is missing");
  CHECK(Read(Wav(Part("fmt ", Format().substr(0, 15)) + d)) == "its format is cut off");
  const std::string other = "its format is not 16-bit PCM of one or two channels";
  for (const std::string& bad : {Format(3), Format(1, 0), Format(1, 3), Format(1, 1, 7999), Format(1, 1, 96001), Format(1, 1, 22050, 8)}) {
    CHECK(Read(Wav(Part("fmt ", bad) + d)) == other);
  }
  CHECK(Read(Wav(Part("fmt ", Format(1, 1, 8000)) + d)).empty());
  CHECK(Read(Wav(Part("fmt ", Format(1, 1, 96000)) + d)).empty());
  // a file that is shorter than it was a moment ago, and one of a size no sound has
  const std::string good = Wav(f + d);
  CHECK(Read(good.substr(0, good.size() - 4u), good.size()) == "it cannot be read" && out.samples.empty());
  CHECK(Read(good, kMostWavBytes + 1u) == "it is too large");
}

// A sound cut off at every byte: an answer each time, and never samples that are not there.
void CutAtEveryByte() {
  const std::string good = Wav(Part("LIST", "abc") + "x" + Part("fmt ", Format()) + Part("data", kSound));
  for (size_t n = 0; n < good.size(); ++n) {
    CHECK(!Read(good.substr(0, n)).empty());
    CHECK(out.samples.empty());
  }
  CHECK(Read(good).empty());
}

void Folders() {
  const fs::path dir = fs::temp_directory_path() / "doa4_doa2u_stage_files_test_data";
  std::error_code ec;
  fs::remove_all(dir, ec);
  fs::create_directories(dir / "b");
  fs::create_directories(dir / "a");
  std::ofstream(dir / "c.txt") << "x";
  std::set<std::string> seen;
  const auto note = [&](const fs::directory_entry& e) {
    seen.insert(e.path().filename().generic_string());
    return true;
  };
  CHECK(ForEachEntry(dir, note).empty());
  CHECK((seen == std::set<std::string>{"a", "b", "c.txt"}));
  int n = 0;
  CHECK(ForEachEntry(dir, [&](const fs::directory_entry&) { ++n; return false; }).empty());
  CHECK(n == 1);
  // a folder that is not there, and a file: a reason, no exception
  seen.clear();
  CHECK(ForEachEntry(dir / "none", note).starts_with("error "));
  CHECK(ForEachEntry(dir / "c.txt", note).starts_with("error "));
  CHECK(seen.empty());
  // a folder that goes away while it is read
  bool threw = false;
  try {
    ForEachEntry(dir, [&](const fs::directory_entry&) { fs::remove_all(dir, ec); return true; });
  } catch (...) {
    threw = true;
  }
  CHECK(!threw);
  fs::remove_all(dir, ec);
}

}  // namespace

int main() {
  GoodSounds();
  LengthsBeyondTheFile();
  OtherDamage();
  CutAtEveryByte();
  Folders();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
