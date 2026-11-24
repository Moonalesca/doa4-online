// Real online, milestone 1: the identity file and the name rules. See rpo_identity.h.
#include "rpo_identity.h"

#include <fstream>
#include <optional>
#include <system_error>

#include "rpo_addr.h"

namespace doa4::rpo {

namespace {

namespace fs = std::filesystem;

constexpr size_t kMaxName = 15;

fs::path TempOf(const fs::path& file) {
  fs::path t = file;
  t += ".tmp";
  return t;
}

int HexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

std::optional<crypto::Key32> ParseSeed(std::string_view v) {
  crypto::Key32 k{};
  if (v.size() != k.size() * 2) return std::nullopt;
  for (size_t i = 0; i < k.size(); ++i) {
    const int hi = HexDigit(v[2 * i]);
    const int lo = HexDigit(v[2 * i + 1]);
    if (hi < 0 || lo < 0) return std::nullopt;
    k[i] = uint8_t((hi << 4) | lo);
  }
  return k;
}

// 1 to 10 decimal digits, then 0 or a ValidNumber.
std::optional<uint32_t> ParseNumber(std::string_view v) {
  if (v.empty() || v.size() > 10) return std::nullopt;
  uint64_t n = 0;
  for (char c : v) {
    if (c < '0' || c > '9') return std::nullopt;
    n = n * 10 + uint64_t(c - '0');
  }
  if (n > 0xFFFFFFFFull) return std::nullopt;
  const uint32_t v32 = uint32_t(n);
  if (v32 != 0 && !ValidNumber(v32)) return std::nullopt;
  return v32;
}

std::optional<Identity> Parse(std::string_view text) {
  std::optional<std::string_view> v, seed, name, number;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string_view::npos) end = text.size();
    std::string_view line = text.substr(at, end - at);
    at = end + 1;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    if (line.empty()) continue;
    const size_t eq = line.find('=');
    if (eq == std::string_view::npos) return std::nullopt;
    const std::string_view key = line.substr(0, eq);
    const std::string_view value = line.substr(eq + 1);
    std::optional<std::string_view>* slot = nullptr;
    if (key == "v") slot = &v;
    else if (key == "seed") slot = &seed;
    else if (key == "name") slot = &name;
    else if (key == "number") slot = &number;
    else return std::nullopt;  // a key it does not know
    if (slot->has_value()) return std::nullopt;  // a key given twice
    *slot = value;
  }
  if (!v || !seed || !name || !number) return std::nullopt;
  if (*v != "1") return std::nullopt;
  const std::optional<crypto::Key32> k = ParseSeed(*seed);
  if (!k) return std::nullopt;
  const std::optional<uint32_t> n = ParseNumber(*number);
  if (!n) return std::nullopt;
  Identity id;
  id.seed = *k;
  id.name = SanitiseName(*name);
  id.number = *n;
  return id;
}

std::string Format(const Identity& id) {
  static const char kHex[] = "0123456789abcdef";
  std::string s = "v=1\nseed=";
  for (uint8_t b : id.seed) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  s += "\nname=";
  s += id.name;
  s += "\nnumber=";
  s += std::to_string(id.number);
  s += "\n";
  return s;
}

// "PLAYER" plus 4 decimal digits from OsRandom (bytes 250-255 are skipped, so every digit is equally likely).
std::optional<std::string> NewName() {
  std::string name = "PLAYER";
  for (int round = 0; round < 8 && name.size() < 10; ++round) {
    std::array<uint8_t, 16> r{};
    if (!crypto::OsRandom(r)) return std::nullopt;
    for (uint8_t b : r) {
      if (name.size() == 10) break;
      if (b < 250) name += char('0' + b % 10);
    }
  }
  if (name.size() != 10) return std::nullopt;
  return name;
}

}  // namespace

bool ValidName(std::string_view name) {
  if (name.empty() || name.size() > kMaxName) return false;
  for (char c : name) {
    const bool upper = c >= 'A' && c <= 'Z';
    const bool digit = c >= '0' && c <= '9';
    if (!upper && !digit) return false;
  }
  return true;
}

std::string SanitiseName(std::string_view name) {
  std::string out;
  for (char c : name) {
    if (out.size() == kMaxName) break;
    if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');  // upper-case first (ruling PR-9a)
    const bool upper = c >= 'A' && c <= 'Z';
    const bool digit = c >= '0' && c <= '9';
    if (upper || digit) out += c;
  }
  if (out.empty()) return "PLAYER";
  return out;
}

bool SaveIdentity(const fs::path& file, const Identity& identity) {
  if (!ValidName(identity.name)) return false;
  if (identity.number != 0 && !ValidNumber(identity.number)) return false;
  const std::string text = Format(identity);
  const fs::path tmp = TempOf(file);
  std::error_code ec;
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out.write(text.data(), std::streamsize(text.size()));
    out.flush();
    if (!out.good()) {
      out.close();
      fs::remove(tmp, ec);
      return false;
    }
  }
  fs::rename(tmp, file, ec);
  if (ec) {
    std::error_code ignored;
    fs::remove(tmp, ignored);
    return false;
  }
  return true;
}

Identity LoadOrCreateIdentity(const fs::path& file, IdentityError* error) {
  IdentityError local = IdentityError::kNone;
  IdentityError& err = error ? *error : local;
  std::error_code ec;
  const fs::file_status st = fs::status(file, ec);
  if (st.type() == fs::file_type::not_found) {
    Identity id;
    const fs::path dir = file.parent_path();
    if (!dir.empty()) {
      fs::create_directories(dir, ec);
      if (ec) {
        err = IdentityError::kCannotCreate;
        return {};
      }
    }
    const std::optional<std::string> name = NewName();
    if (!name || !crypto::OsRandom(id.seed)) {
      err = IdentityError::kCannotCreate;
      return {};
    }
    id.name = *name;
    if (!SaveIdentity(file, id)) {
      err = IdentityError::kCannotCreate;
      return {};
    }
    err = IdentityError::kNone;
    return id;
  }
  // From here on the file exists (or its state cannot be told): it is never written.
  if (ec || st.type() != fs::file_type::regular) {
    err = IdentityError::kUnreadable;
    return {};
  }
  std::ifstream in(file, std::ios::binary);
  if (!in.is_open()) {
    err = IdentityError::kUnreadable;
    return {};
  }
  std::string text(kIdentityMaxBytes + 1, '\0');
  in.read(text.data(), std::streamsize(text.size()));
  if (in.bad()) {
    err = IdentityError::kUnreadable;
    return {};
  }
  text.resize(size_t(in.gcount()));
  if (text.size() > kIdentityMaxBytes) {
    err = IdentityError::kMalformed;
    return {};
  }
  const std::optional<Identity> id = Parse(text);
  if (!id) {
    err = IdentityError::kMalformed;
    return {};
  }
  err = IdentityError::kNone;
  return *id;
}

}  // namespace doa4::rpo
