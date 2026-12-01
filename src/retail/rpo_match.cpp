// Repeated inputs in DOA ONLINE room matches: the bundle codec (see rpo_match.h for the layouts and the rules).

#include "rpo_match.h"

namespace doa4::rpo::match {

namespace {

uint64_t ReadBE(std::span<const uint8_t> d, size_t at, int width) {
  uint64_t v = 0;
  for (int i = 0; i < width; ++i) v = (v << 8) | d[at + i];
  return v;
}

void PutBE16(Bytes& b, size_t v) {
  b.push_back(static_cast<uint8_t>(v >> 8));
  b.push_back(static_cast<uint8_t>(v));
}

}  // namespace

std::optional<InputInfo> ParseInput(std::span<const uint8_t> d) {
  if (d.size() < 53) return std::nullopt;
  if (d[2] != 9) return std::nullopt;
  if (ReadBE(d, 11, 2) != 0) return std::nullopt;
  const uint64_t len = ReadBE(d, 0, 2);
  if (len < 23 || (len - 23) % 28 != 0) return std::nullopt;
  const uint64_t count = (len - 23) / 28;
  // `count < 1` (and `len < 23` above) are redundant: count 0 means +0 = 23 and exactly 25 bytes, which the 53-byte
  // floor at the top already refuses. Kept as the stated rule; ParseInputRefusesCount0 documents it.
  if (count < 1 || count > 4) return std::nullopt;
  if (d.size() != len + 2) return std::nullopt;
  InputInfo info;
  info.match_id = ReadBE(d, 3, 8);
  info.sender = ReadBE(d, 13, 8);
  info.frame = static_cast<uint32_t>(ReadBE(d, 21, 4));
  if (info.frame & 0x80000000u) return std::nullopt;
  return info;
}

bool IsBundle(std::span<const uint8_t> d) { return d.size() >= 2 && ReadBE(d, 0, 2) == kBundleMagic; }

Bytes PackBundle(std::span<const uint8_t> primary, std::span<const Bytes> repeats_oldest_first) {
  if (repeats_oldest_first.empty()) return Bytes(primary.begin(), primary.end());
  Bytes b;
  PutBE16(b, kBundleMagic);
  b.push_back(kBundleVersion);
  b.push_back(static_cast<uint8_t>(1 + repeats_oldest_first.size()));
  PutBE16(b, primary.size());
  b.insert(b.end(), primary.begin(), primary.end());
  for (const Bytes& r : repeats_oldest_first) {
    PutBE16(b, r.size());
    b.insert(b.end(), r.begin(), r.end());
  }
  return b;
}

std::optional<Unpacked> UnpackBundle(std::span<const uint8_t> d) {
  if (d.size() < 4) return std::nullopt;
  if (ReadBE(d, 0, 2) != kBundleMagic) return std::nullopt;
  if (d[2] != kBundleVersion) return std::nullopt;
  const size_t n = d[3];
  if (n == 0) return std::nullopt;
  if (n > kMaxRepeats + 1) return std::nullopt;
  std::vector<std::span<const uint8_t>> pieces;
  size_t pos = 4;
  // The two overrun guards below (like the size checks above and in ParseInput and IsBundle) are memory-safety guards:
  // the host test pins them only through the hardened build (/D_MSVC_STL_HARDENING=1 in run_rpo_match_test.bat), which
  // traps on the out-of-range read a removed guard allows. Without that flag, removing one changes no test result (the
  // leftover-bytes check refuses the same fixtures), so dropping the flag silently unpins them.
  for (size_t i = 0; i < n; ++i) {
    if (d.size() - pos < 2) return std::nullopt;
    const size_t len = static_cast<size_t>(ReadBE(d, pos, 2));
    pos += 2;
    if (d.size() - pos < len) return std::nullopt;
    pieces.push_back(d.subspan(pos, len));
    pos += len;
  }
  if (pos != d.size()) return std::nullopt;
  const std::optional<InputInfo> primary = ParseInput(pieces[0]);
  if (!primary) return std::nullopt;
  Unpacked out;
  out.primary.assign(pieces[0].begin(), pieces[0].end());
  for (size_t i = 1; i < n; ++i) {
    const std::optional<InputInfo> rep = ParseInput(pieces[i]);
    if (!rep) return std::nullopt;
    if (rep->sender != primary->sender) return std::nullopt;
    if (rep->match_id != primary->match_id) return std::nullopt;
    out.repeats.emplace_back(pieces[i].begin(), pieces[i].end());
  }
  return out;
}

}  // namespace doa4::rpo::match
