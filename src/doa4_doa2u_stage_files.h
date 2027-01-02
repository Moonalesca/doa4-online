// Reading what lies in a player's custom_stages folder when the game starts. Nothing here throws for what a file or a
// folder holds: the start of the game must not depend on it. No game or SDK types, so the host test
// (tests/host/doa2u_stage_files_host_test.cpp) runs the same code as the game.
#pragma once

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <istream>
#include <string>
#include <system_error>
#include <vector>

namespace doa4::doa2u_stages {

// Calls each(entry) for what the folder holds until it answers false. A folder that cannot be read to its end gives the
// entries before that, and the reason in the answer; an empty answer is a whole folder.
template <typename EachFn>
std::string ForEachEntry(const std::filesystem::path& dir, EachFn each) {
  std::error_code ec;
  std::filesystem::directory_iterator it(dir, ec);
  for (const std::filesystem::directory_iterator end; !ec && it != end; it.increment(ec)) {
    if (!each(*it)) return {};
  }
  return ec ? "error " + std::to_string(ec.value()) : std::string();
}

struct WavPcm {
  std::vector<int16_t> samples;  // both channels in turn
  uint32_t rate = 0u;
  uint16_t channels = 0u;
};

inline constexpr uint64_t kMostWavBytes = 64ull << 20;  // the longest real sound has a few MB

// A sound of 16-bit samples, one or two channels. `size` is what the file really has: no length in the file is believed
// beyond it, so a damaged one asks for no memory. Empty when it is read, else what is wrong.
inline std::string ReadWavPcm16(std::istream& f, uint64_t size, WavPcm& out) {
  out = {};
  if (size > kMostWavBytes) return "it is too large";
  char head[12];
  if (size < sizeof(head) || !f.read(head, sizeof(head)) || std::memcmp(head, "RIFF", 4) != 0 ||
      std::memcmp(head + 8, "WAVE", 4) != 0) {
    return "it is no WAV file";
  }
  bool have_format = false;
  uint64_t left = size - sizeof(head);
  while (left >= 8u) {
    char id[4];
    uint32_t length = 0u;
    if (!f.read(id, 4) || !f.read(reinterpret_cast<char*>(&length), 4)) return "it cannot be read";
    left -= 8u;
    if (length > left) return "a part of it is longer than the file";
    const uint64_t with_pad = uint64_t(length) + (length & 1u);
    if (std::memcmp(id, "fmt ", 4) == 0) {
      uint8_t v[16];
      if (length < sizeof(v) || !f.read(reinterpret_cast<char*>(v), sizeof(v))) return "its format is cut off";
      uint16_t kind = 0u, bits = 0u;
      std::memcpy(&kind, v + 0, 2);
      std::memcpy(&out.channels, v + 2, 2);
      std::memcpy(&out.rate, v + 4, 4);
      std::memcpy(&bits, v + 14, 2);
      if (kind != 1u || bits != 16u || (out.channels != 1u && out.channels != 2u) || out.rate < 8000u || out.rate > 96000u) {
        return "its format is not 16-bit PCM of one or two channels";
      }
      have_format = true;
      f.seekg(static_cast<std::streamoff>(with_pad - sizeof(v)), std::ios::cur);
    } else if (std::memcmp(id, "data", 4) == 0) {
      if (!have_format) return "its format is missing";
      if (length < 2u * out.channels) return "it holds no sound";
      out.samples.resize(length / 2u);
      if (!f.read(reinterpret_cast<char*>(out.samples.data()), static_cast<std::streamsize>(out.samples.size() * 2u))) {
        out.samples.clear();
        return "it cannot be read";
      }
      return {};
    } else {
      f.seekg(static_cast<std::streamoff>(with_pad), std::ios::cur);
    }
    left -= with_pad < left ? with_pad : left;
  }
  return "it holds no sound";
}

}  // namespace doa4::doa2u_stages
