// Custom Xbox 360 profile motto pure core (doa4_motto.h). Standard library only.
#include "doa4_motto.h"

#include <algorithm>
#include <mutex>

namespace doa4::motto {

namespace {

// Decodes one UTF-8 code point starting at `s[pos]`, advancing `pos`. Returns false on malformed UTF-8, overlong
// sequences, UTF-16 surrogate code points, or values > U+10FFFF.
bool NextUtf8CodePoint(std::string_view s, size_t& pos, uint32_t& cp) {
  if (pos >= s.size()) return false;
  const uint8_t b0 = static_cast<uint8_t>(s[pos]);
  if (b0 < 0x80u) {
    cp = b0;
    ++pos;
    return true;
  }
  if ((b0 & 0xE0u) == 0xC0u) {
    if (pos + 2u > s.size()) return false;
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1u]);
    if ((b1 & 0xC0u) != 0x80u) return false;
    const uint32_t v = ((uint32_t(b0 & 0x1Fu) << 6) | uint32_t(b1 & 0x3Fu));
    if (v < 0x80u) return false;  // overlong
    cp = v;
    pos += 2u;
    return true;
  }
  if ((b0 & 0xF0u) == 0xE0u) {
    if (pos + 3u > s.size()) return false;
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1u]);
    const uint8_t b2 = static_cast<uint8_t>(s[pos + 2u]);
    if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u) return false;
    const uint32_t v =
        ((uint32_t(b0 & 0x0Fu) << 12) | (uint32_t(b1 & 0x3Fu) << 6) | uint32_t(b2 & 0x3Fu));
    if (v < 0x800u || (v >= 0xD800u && v <= 0xDFFFu)) return false;  // overlong or surrogate
    cp = v;
    pos += 3u;
    return true;
  }
  if ((b0 & 0xF8u) == 0xF0u) {
    if (pos + 4u > s.size()) return false;
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1u]);
    const uint8_t b2 = static_cast<uint8_t>(s[pos + 2u]);
    const uint8_t b3 = static_cast<uint8_t>(s[pos + 3u]);
    if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u || (b3 & 0xC0u) != 0x80u) return false;
    const uint32_t v = ((uint32_t(b0 & 0x07u) << 18) | (uint32_t(b1 & 0x3Fu) << 12) |
                        (uint32_t(b2 & 0x3Fu) << 6) | uint32_t(b3 & 0x3Fu));
    if (v < 0x10000u || v > 0x10FFFFu) return false;
    cp = v;
    pos += 4u;
    return true;
  }
  return false;
}

std::mutex g_motto_mu;
std::string g_local_motto;

}  // namespace

bool IsValidMotto(std::string_view utf8) {
  size_t pos = 0;
  size_t units = 0;
  while (pos < utf8.size()) {
    uint32_t cp = 0;
    if (!NextUtf8CodePoint(utf8, pos, cp)) return false;
    if (cp < 0x20u || cp == 0x7Fu) return false;  // forbid ASCII control chars / newlines
    if (cp > 0xFFFFu) return false;               // DOA4 glyph lookup table is BMP-only (uint16_t)
    ++units;
    if (units > kMaxMottoCodeUnits) return false;
  }
  return true;
}

void EncodeMottoUtf16Be(std::string_view utf8, std::span<uint8_t, kMottoUtf16BufBytes> out) {
  std::fill(out.begin(), out.end(), uint8_t(0));
  if (utf8.empty() || !IsValidMotto(utf8)) return;
  size_t pos = 0;
  size_t unit = 0;
  while (pos < utf8.size() && unit < kMaxMottoCodeUnits) {
    uint32_t cp = 0;
    if (!NextUtf8CodePoint(utf8, pos, cp)) {
      std::fill(out.begin(), out.end(), uint8_t(0));
      return;
    }
    const uint16_t u16 = static_cast<uint16_t>(cp);
    out[unit * 2u] = static_cast<uint8_t>(u16 >> 8);
    out[unit * 2u + 1u] = static_cast<uint8_t>(u16 & 0xFFu);
    ++unit;
  }
}

void SetLocalMotto(std::string_view utf8) {
  std::lock_guard<std::mutex> lock(g_motto_mu);
  if (IsValidMotto(utf8)) {
    g_local_motto.assign(utf8);
  } else {
    g_local_motto.clear();
  }
}

std::string GetLocalMotto() {
  std::lock_guard<std::mutex> lock(g_motto_mu);
  return g_local_motto;
}

}  // namespace doa4::motto
