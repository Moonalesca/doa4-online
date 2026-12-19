// Pure core implementation for DOA4 Online match & spectator chat. See doa4_online_chat.h.

#include "doa4_online_chat.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace doa4::online_chat {

namespace {

uint16_t ReadBe16(const uint8_t* p) { return uint16_t((uint16_t(p[0]) << 8) | uint16_t(p[1])); }

uint32_t ReadBe32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

uint64_t ReadBe64(const uint8_t* p) {
  uint64_t v = 0;
  for (int i = 0; i < 8; ++i) v = (v << 8) | uint64_t(p[i]);
  return v;
}

void WriteBe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v);
}

bool EqualsCaseInsensitive(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    const unsigned char ca = static_cast<unsigned char>(a[i]);
    const unsigned char cb = static_cast<unsigned char>(b[i]);
    const unsigned char la = (ca >= 'A' && ca <= 'Z') ? static_cast<unsigned char>(ca + 32) : ca;
    const unsigned char lb = (cb >= 'A' && cb <= 'Z') ? static_cast<unsigned char>(cb + 32) : cb;
    if (la != lb) return false;
  }
  return true;
}

bool IsMouseKeyName(std::string_view key) {
  return EqualsCaseInsensitive(key, "LMB") || EqualsCaseInsensitive(key, "RMB") ||
         EqualsCaseInsensitive(key, "MMB");
}

bool KeysMatch(const SameKeyFn& same_key, std::string_view a, std::string_view b) {
  if (a.empty() || b.empty()) return false;
  return same_key ? same_key(a, b) : EqualsCaseInsensitive(a, b);
}

// Decodes one UTF-8 codepoint starting at `pos`. Advances `pos` past the sequence.
// Invalid bytes are replaced with U+FFFD and advance by 1 byte.
uint32_t NextUtf8Codepoint(std::string_view s, size_t& pos) {
  const uint8_t b0 = static_cast<uint8_t>(s[pos]);
  if (b0 < 0x80u) {
    ++pos;
    return b0;
  }
  if ((b0 & 0xE0u) == 0xC0u && pos + 1 < s.size()) {
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1]);
    if ((b1 & 0xC0u) == 0x80u) {
      const uint32_t cp = ((uint32_t(b0 & 0x1Fu) << 6) | uint32_t(b1 & 0x3Fu));
      if (cp >= 0x80u) {
        pos += 2;
        return cp;
      }
    }
  } else if ((b0 & 0xF0u) == 0xE0u && pos + 2 < s.size()) {
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1]);
    const uint8_t b2 = static_cast<uint8_t>(s[pos + 2]);
    if ((b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u) {
      const uint32_t cp =
          (uint32_t(b0 & 0x0Fu) << 12) | (uint32_t(b1 & 0x3Fu) << 6) | uint32_t(b2 & 0x3Fu);
      if (cp >= 0x800u && !(cp >= 0xD800u && cp <= 0xDFFFu)) {
        pos += 3;
        return cp;
      }
    }
  } else if ((b0 & 0xF8u) == 0xF0u && pos + 3 < s.size()) {
    const uint8_t b1 = static_cast<uint8_t>(s[pos + 1]);
    const uint8_t b2 = static_cast<uint8_t>(s[pos + 2]);
    const uint8_t b3 = static_cast<uint8_t>(s[pos + 3]);
    if ((b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u && (b3 & 0xC0u) == 0x80u) {
      const uint32_t cp = (uint32_t(b0 & 0x07u) << 18) | (uint32_t(b1 & 0x3Fu) << 12) |
                          (uint32_t(b2 & 0x3Fu) << 6) | uint32_t(b3 & 0x3Fu);
      if (cp >= 0x10000u && cp <= 0x10FFFFu) {
        pos += 4;
        return cp;
      }
    }
  }
  ++pos;
  return 0xFFFDu;
}

void AppendUtf8(std::string& out, uint32_t cp) {
  if (cp <= 0x7Fu) {
    out.push_back(static_cast<char>(cp));
  } else if (cp <= 0x7FFu) {
    out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
    out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
  } else if (cp <= 0xFFFFu) {
    out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
    out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
    out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
  } else if (cp <= 0x10FFFFu) {
    out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
    out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
    out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
    out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
  }
}

bool ValidRingAddr(uint32_t addr) {
  return addr >= kRingBase && addr < kRingEnd && ((addr - kRingBase) % kRingEntrySize) == 0;
}

uint32_t StepRingBack(uint32_t addr) {
  if (addr < kRingBase + kRingEntrySize) return kRingEnd - kRingEntrySize;
  return addr - kRingEntrySize;
}

bool IsTrimAscii(unsigned char c) { return c <= 0x20u || c == 0x7Fu; }

}  // namespace

ChatPosition ParseChatPosition(std::string_view value) {
  return EqualsCaseInsensitive(value, "right") ? ChatPosition::kRight : ChatPosition::kLeft;
}

const char* ChatPositionValue(ChatPosition pos) { return pos == ChatPosition::kRight ? "right" : "left"; }

std::string DecodeBeUtf16ToUtf8(std::span<const uint8_t> bytes, size_t max_units) {
  const size_t avail_units = std::min(bytes.size() / 2u, max_units);
  std::string out;
  out.reserve(avail_units);
  for (size_t i = 0; i < avail_units; ++i) {
    const uint16_t u = ReadBe16(bytes.data() + i * 2u);
    if (u == 0u) break;
    if (u >= 0xD800u && u <= 0xDBFFu) {
      if (i + 1 < avail_units) {
        const uint16_t low = ReadBe16(bytes.data() + (i + 1) * 2u);
        if (low >= 0xDC00u && low <= 0xDFFFu) {
          const uint32_t cp = 0x10000u + ((uint32_t(u - 0xD800u) << 10) | uint32_t(low - 0xDC00u));
          AppendUtf8(out, cp);
          ++i;
          continue;
        }
      }
      AppendUtf8(out, 0xFFFDu);
    } else if (u >= 0xDC00u && u <= 0xDFFFu) {
      AppendUtf8(out, 0xFFFDu);
    } else {
      AppendUtf8(out, u);
    }
  }
  return out;
}

size_t CountUtf16Units(std::string_view utf8) {
  size_t units = 0;
  size_t pos = 0;
  while (pos < utf8.size()) {
    const uint32_t cp = NextUtf8Codepoint(utf8, pos);
    units += (cp >= 0x10000u) ? 2u : 1u;
  }
  return units;
}

std::string ClampUtf8ToUtf16Units(std::string_view utf8, size_t max_units) {
  std::string out;
  out.reserve(std::min(utf8.size(), max_units * 3u));
  size_t units = 0;
  size_t pos = 0;
  while (pos < utf8.size()) {
    const size_t start = pos;
    const uint32_t cp = NextUtf8Codepoint(utf8, pos);
    const size_t need = (cp >= 0x10000u) ? 2u : 1u;
    if (units + need > max_units) break;
    if (cp == 0xFFFDu && (pos - start == 1)) {
      AppendUtf8(out, cp);
    } else {
      out.append(utf8.substr(start, pos - start));
    }
    units += need;
  }
  return out;
}

std::string PrepareOutgoingMessage(std::string_view utf8) {
  size_t start = 0;
  size_t end = utf8.size();
  while (start < end && IsTrimAscii(static_cast<unsigned char>(utf8[start]))) ++start;
  while (end > start && IsTrimAscii(static_cast<unsigned char>(utf8[end - 1]))) --end;
  if (start >= end) return {};
  return ClampUtf8ToUtf16Units(utf8.substr(start, end - start), kMaxMessageUnits);
}

size_t EncodeUtf8ToBeUtf16(std::string_view utf8, uint8_t* out_be_bytes, size_t max_units) {
  if (!out_be_bytes) return 0;
  size_t units = 0;
  size_t pos = 0;
  while (pos < utf8.size()) {
    const uint32_t cp = NextUtf8Codepoint(utf8, pos);
    if (cp == 0u) continue;
    const size_t need = (cp >= 0x10000u) ? 2u : 1u;
    if (units + need > max_units) break;
    if (cp < 0x10000u) {
      WriteBe16(out_be_bytes + units * 2u, static_cast<uint16_t>(cp));
      ++units;
    } else {
      const uint32_t adj = cp - 0x10000u;
      const uint16_t hi = static_cast<uint16_t>(0xD800u + (adj >> 10));
      const uint16_t lo = static_cast<uint16_t>(0xDC00u + (adj & 0x3FFu));
      WriteBe16(out_be_bytes + units * 2u, hi);
      WriteBe16(out_be_bytes + (units + 1u) * 2u, lo);
      units += 2u;
    }
  }
  WriteBe16(out_be_bytes + units * 2u, 0u);
  return units;
}

std::vector<ChatMessage> ReadChatRing(std::span<const uint8_t> ring_bytes, uint32_t head_addr, uint32_t tail_addr) {
  std::vector<ChatMessage> newest_first;
  if (ring_bytes.size() < kRingBytes) return newest_first;
  if (!ValidRingAddr(head_addr) || !ValidRingAddr(tail_addr)) return newest_first;
  if (head_addr == tail_addr) return newest_first;

  uint32_t cur = head_addr;
  for (uint32_t count = 0; count < kMaxRingEntries && cur != tail_addr; ++count) {
    const size_t off = size_t(cur - kRingBase);
    const uint8_t* e = ring_bytes.data() + off;

    ChatMessage msg;
    msg.sender_xuid = ReadBe64(e + 0x00u);
    msg.type_and_channel = ReadBe16(e + 0x0Cu);
    msg.text = DecodeBeUtf16ToUtf8(std::span<const uint8_t>(e + 0x0Eu, 0x80u), kMaxMessageUnits);

    const char* raw_sender = reinterpret_cast<const char*>(e + 0x8Eu);
    size_t slen = 0;
    while (slen < kMaxSenderBytes && raw_sender[slen] != '\0') ++slen;
    msg.sender.assign(raw_sender, slen);

    if (!msg.text.empty() || !msg.sender.empty()) {
      newest_first.push_back(std::move(msg));
    }
    cur = StepRingBack(cur);
  }

  std::reverse(newest_first.begin(), newest_first.end());
  return newest_first;
}

ChatRollbackSnapshot CaptureRollbackSnapshot(
    const std::function<bool(uint32_t addr, uint8_t* out, uint32_t len)>& read_guest) {
  ChatRollbackSnapshot snap;
  if (!read_guest) return snap;
  if (!read_guest(kChatStateBase, snap.state.data(), kChatStateBytes)) return snap;
  snap.valid = true;

  constexpr size_t kOpPtrOffset = size_t(kVerifyOpPtrAddr - kChatStateBase);
  snap.op_addr = ReadBe32(snap.state.data() + kOpPtrOffset);
  if (snap.op_addr != 0u && read_guest(snap.op_addr, snap.op.data(), kVerifyOpBytes)) {
    snap.has_op = true;
    snap.res_addr[0] = ReadBe32(snap.op.data() + kVerifyResultOff0);
    snap.res_addr[1] = ReadBe32(snap.op.data() + kVerifyResultOff1);
    for (int i = 0; i < 2; ++i) {
      if (snap.res_addr[i] != 0u && read_guest(snap.res_addr[i], snap.res[i].data(), kVerifyResultBytes)) {
        snap.has_res[i] = true;
      }
    }
  }
  return snap;
}

void RestoreRollbackSnapshot(
    const ChatRollbackSnapshot& snap,
    const std::function<bool(uint32_t addr, const uint8_t* in, uint32_t len)>& write_guest) {
  if (!snap.valid || !write_guest) return;
  (void)write_guest(kChatStateBase, snap.state.data(), kChatStateBytes);
  if (snap.has_op && snap.op_addr != 0u) {
    (void)write_guest(snap.op_addr, snap.op.data(), kVerifyOpBytes);
    for (int i = 0; i < 2; ++i) {
      if (snap.has_res[i] && snap.res_addr[i] != 0u) {
        (void)write_guest(snap.res_addr[i], snap.res[i].data(), kVerifyResultBytes);
      }
    }
  }
}

bool HasFightPadInput(uint16_t buttons, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly, int16_t rx, int16_t ry) {
  if (buttons != 0u) return true;
  if (lt > kPadTriggerThreshold || rt > kPadTriggerThreshold) return true;
  const auto over = [](int16_t v) { return std::abs(int(v)) > int(kPadStickDeadzone); };
  return over(lx) || over(ly) || over(rx) || over(ry);
}

std::string ResolveOpenChatKey(std::string_view configured, bool mnk_mode) {
  if (configured.empty()) return mnk_mode ? "T" : "Return";
  if (EqualsCaseInsensitive(configured, "none")) return {};
  return std::string(configured);
}

std::string ResolveCloseChatKey(std::string_view configured) {
  if (configured.empty()) return "Escape";
  if (EqualsCaseInsensitive(configured, "none")) return {};
  return std::string(configured);
}

std::string OpenChatDisplayLabel(std::string_view configured, bool mnk_mode) {
  if (configured.empty()) return mnk_mode ? "T (Auto - Keyboard mode)" : "Return (Auto)";
  if (EqualsCaseInsensitive(configured, "none")) return "(none)";
  return std::string(configured);
}

bool IsAllowedCloseChatKey(std::string_view key_name) {
  static constexpr std::array<std::string_view, 23> kAllowed = {
      "Escape", "Tab",  "Pause",    "CapsLock",   "Insert",  "Delete",   "Home", "End",
      "PageUp", "PageDown", "ScrollLock", "PrintScreen",
      "F1",     "F2",   "F3",       "F4",         "F5",      "F6",       "F7",   "F8",
      "F9",     "F10",  "F11",
  };
  if (EqualsCaseInsensitive(key_name, "F12")) return true;
  for (std::string_view ok : kAllowed) {
    if (EqualsCaseInsensitive(key_name, ok)) return true;
  }
  return false;
}

KeyValidationResult ValidateOpenChatKey(std::string_view key, std::string_view resolved_close_key,
                                        std::span<const std::pair<std::string, std::string>> global_hotkeys,
                                        const SameKeyFn& same_key) {
  if (key.empty() || IsMouseKeyName(key)) {
    return {false, "Pick a keyboard key for Open chat."};
  }
  for (const auto& [label, hk_key] : global_hotkeys) {
    if (!hk_key.empty() && KeysMatch(same_key, hk_key, key)) {
      return {false, std::string(key) + " is bound to " + label + " in Hotkeys; clear or rebind it there first."};
    }
  }
  if (!resolved_close_key.empty() && KeysMatch(same_key, resolved_close_key, key)) {
    return {false, std::string(key) + " is already used by Close chat."};
  }
  return {true, {}};
}

KeyValidationResult ValidateCloseChatKey(std::string_view key, std::string_view resolved_open_key,
                                         const SameKeyFn& same_key) {
  if (key.empty() || IsMouseKeyName(key)) {
    return {false, "Pick a non-typing key (such as Esc, Tab, or F1-F12) for Close chat."};
  }
  if (EqualsCaseInsensitive(key, "Return") || EqualsCaseInsensitive(key, "NumpadEnter")) {
    return {false, "Enter is reserved for sending chat (or closing when empty)."};
  }
  if (!IsAllowedCloseChatKey(key)) {
    return {false, "Close chat requires a non-typing key (Esc, Tab, F1-F12, Ins/Del/Home/End/PgUp/PgDn/Pause)."};
  }
  if (!resolved_open_key.empty() && KeysMatch(same_key, resolved_open_key, key)) {
    return {false, std::string(key) + " is already used by Open chat."};
  }
  return {true, {}};
}

void ChatVisibilityState::Reset() {
  was_eligible_ = false;
  was_typing_ = false;
  was_active_fight_ = false;
  phase_ = Phase::kHidden;
  alpha_ = 0.0f;
  phase_start_ms_ = 0;
  fade_duration_ms_ = kIdleFadeOutMs;
  fade_start_alpha_ = 0.0f;
  hold_until_ms_ = 0;
  fighter_peek_ = false;
  fighter_close_ms_ = 0;
}

VisibilityOutput ChatVisibilityState::Step(const VisibilityInputs& in) {
  VisibilityOutput out;
  const bool eligible = in.in_room && (!in.in_lobby_scene || in.typing);
  out.eligible = eligible;

  if (!eligible) {
    last_seen_seq_ = in.latest_message_seq;
    Reset();
    return out;
  }

  const bool entered_eligible = !was_eligible_;
  const bool new_message = (!entered_eligible) && (in.latest_message_seq != last_seen_seq_);
  const bool closed_typing = was_typing_ && !in.typing;
  const bool entered_fight = !was_active_fight_ && in.in_active_fight;
  const bool left_fight = was_active_fight_ && !in.in_active_fight;

  was_eligible_ = true;
  was_typing_ = in.typing;
  was_active_fight_ = in.in_active_fight;
  last_seen_seq_ = in.latest_message_seq;

  auto start_fade_in = [&]() {
    if (alpha_ >= 0.999f) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
      return;
    }
    phase_ = Phase::kFadingIn;
    phase_start_ms_ = in.now_ms;
    fade_start_alpha_ = alpha_;
    fade_duration_ms_ = kFadeInMs;
  };

  auto start_fade_out = [&](int64_t duration_ms, int64_t start_ms) {
    if (alpha_ <= 0.001f) {
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
      return;
    }
    if (phase_ == Phase::kFadingOut && fade_duration_ms_ <= duration_ms) return;
    phase_ = Phase::kFadingOut;
    phase_start_ms_ = start_ms;
    fade_start_alpha_ = alpha_;
    fade_duration_ms_ = std::max<int64_t>(1, duration_ms);
  };

  // Typing or Always Show always snaps/keeps full opacity.
  if (in.typing) {
    fighter_peek_ = false;
    phase_ = Phase::kShown;
    alpha_ = 1.0f;
    out.visible = true;
    out.alpha = 1.0f;
    return out;
  }

  if (in.always_show) {
    fighter_peek_ = false;
    phase_ = Phase::kShown;
    alpha_ = 1.0f;
    out.visible = true;
    out.alpha = 1.0f;
    return out;
  }

  if (in.in_active_fight) {
    if (entered_fight && !closed_typing) {
      // Entering an active fight auto-hides passive chat.
      fighter_peek_ = false;
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
    }
    if (closed_typing) {
      fighter_peek_ = true;
      fighter_close_ms_ = in.now_ms;
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
    }
    if (fighter_peek_) {
      const int64_t since_close = in.now_ms - fighter_close_ms_;
      const bool in_grace = since_close < kFighterInputGraceMs;
      out.in_fighter_grace = in_grace;
      if (!in_grace && in.had_fight_input) {
        fighter_peek_ = false;
        start_fade_out(kFighterFadeOutMs, in.now_ms);
      } else if (!in_grace && since_close >= kFighterPeekHoldMs) {
        fighter_peek_ = false;
        start_fade_out(kFighterFadeOutMs, fighter_close_ms_ + kFighterPeekHoldMs);
      } else {
        out.fighter_peek_active = true;
      }
    }
  } else {
    // Spectating, character/stage select, or post-match.
    if (in.is_fighter && closed_typing) {
      // Fighter on character/stage select: enter peek so moving the cursor immediately auto-hides chat.
      fighter_peek_ = true;
      fighter_close_ms_ = in.now_ms;
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
    }
    if (!in.is_fighter) {
      fighter_peek_ = false;
    }
    if (fighter_peek_) {
      const int64_t since_close = in.now_ms - fighter_close_ms_;
      const bool in_grace = since_close < kFighterInputGraceMs;
      out.in_fighter_grace = in_grace;
      if (!in_grace && in.had_fight_input) {
        fighter_peek_ = false;
        start_fade_out(kFighterFadeOutMs, in.now_ms);
      } else if (!in_grace && since_close >= kFighterPeekHoldMs) {
        fighter_peek_ = false;
        start_fade_out(kFighterFadeOutMs, fighter_close_ms_ + kFighterPeekHoldMs);
      } else {
        out.fighter_peek_active = true;
      }
    } else {
      if ((entered_eligible && in.has_messages) || (left_fight && in.has_messages) || new_message || closed_typing ||
          in.had_scroll_activity) {
        hold_until_ms_ = in.now_ms + kSpectatorHoldMs;
        if (closed_typing || in.had_scroll_activity) {
          phase_ = Phase::kShown;
          alpha_ = 1.0f;
        } else {
          start_fade_in();
        }
      }
      if ((phase_ == Phase::kShown || phase_ == Phase::kFadingIn) && in.now_ms >= hold_until_ms_) {
        start_fade_out(kIdleFadeOutMs, hold_until_ms_);
      }
    }
  }

  // Advance active fade tweens.
  if (phase_ == Phase::kFadingIn) {
    const int64_t elapsed = std::max<int64_t>(0, in.now_ms - phase_start_ms_);
    const float t = std::clamp(float(elapsed) / float(std::max<int64_t>(1, fade_duration_ms_)), 0.0f, 1.0f);
    alpha_ = fade_start_alpha_ + (1.0f - fade_start_alpha_) * t;
    if (t >= 1.0f) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
    }
  } else if (phase_ == Phase::kFadingOut) {
    const int64_t elapsed = std::max<int64_t>(0, in.now_ms - phase_start_ms_);
    const float t = std::clamp(float(elapsed) / float(std::max<int64_t>(1, fade_duration_ms_)), 0.0f, 1.0f);
    alpha_ = fade_start_alpha_ * (1.0f - t);
    if (t >= 1.0f || alpha_ <= 0.001f) {
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
    }
  }

  out.alpha = alpha_;
  out.visible = (phase_ == Phase::kFadingIn || phase_ == Phase::kShown || alpha_ > 0.001f);
  return out;
}

ChatLayout ComputeChatLayout(float vp_x, float vp_y, float vp_w, float vp_h, ChatPosition pos) {
  ChatLayout l;
  if (vp_w <= 0.0f || vp_h <= 0.0f) return l;
  l.width = std::round(vp_w * 0.355f);
  l.max_height = std::round(vp_h * 0.34f);
  l.bottom_y = std::round(vp_y + vp_h * 0.825f);
  l.y = l.bottom_y - l.max_height;
  const float margin_x = std::round(vp_w * 0.022f);
  l.x = (pos == ChatPosition::kLeft) ? (vp_x + margin_x) : (vp_x + vp_w - margin_x - l.width);
  l.font_size = std::clamp(vp_h * (19.5f / 720.0f), 15.0f, 52.0f);
  l.header_font_size = std::clamp(vp_h * (14.0f / 720.0f), 11.0f, 36.0f);
  l.line_height = std::round(l.font_size * 1.28f);
  l.pad_x = std::round(std::clamp(vp_w * 0.010f, 10.0f, 26.0f));
  l.pad_y = std::round(std::clamp(vp_h * 0.011f, 7.0f, 20.0f));
  return l;
}

bool CanSubmitNativeChat(bool has_outgoing, uint32_t pending_flag, uint32_t verify_op_ptr) {
  return has_outgoing && pending_flag == 0u && verify_op_ptr != 0u;
}

void OpeningCharSuppressor::Disarm() {
  armed_ = false;
  match_any_printable_ = false;
  expected_lower_ = 0;
  armed_key_.clear();
  armed_at_ms_ = 0;
}

void OpeningCharSuppressor::Arm(std::string_view key_name, int64_t now_ms) {
  Disarm();
  if (key_name.empty()) return;

  // Single ASCII letter ("A".."Z") -> match case-insensitively.
  if (key_name.size() == 1u) {
    const unsigned char c = static_cast<unsigned char>(key_name[0]);
    if (c >= 'A' && c <= 'Z') {
      armed_ = true;
      expected_lower_ = static_cast<uint32_t>(c - 'A' + 'a');
      armed_key_ = std::string(key_name);
      armed_at_ms_ = now_ms;
      return;
    }
    if (c >= '0' && c <= '9') {
      // Digit keys can produce shifted layout-dependent symbols if Shift is held; match single next char.
      armed_ = true;
      match_any_printable_ = true;
      armed_key_ = std::string(key_name);
      armed_at_ms_ = now_ms;
      return;
    }
  }

  if (key_name == "Space") {
    armed_ = true;
    expected_lower_ = static_cast<uint32_t>(' ');
    armed_key_ = std::string(key_name);
    armed_at_ms_ = now_ms;
    return;
  }

  // Numpad printable digits ("Numpad0".."Numpad9").
  if (key_name.size() == 7u && key_name.substr(0, 6) == "Numpad" &&
      key_name[6] >= '0' && key_name[6] <= '9') {
    armed_ = true;
    expected_lower_ = static_cast<uint32_t>(key_name[6]);
    armed_key_ = std::string(key_name);
    armed_at_ms_ = now_ms;
    return;
  }

  // Printable punctuation / OEM / numpad operator keys (layout-dependent character).
  static constexpr std::array<std::string_view, 16> kPrintableOemKeys = {
      "Backtick", "Minus",      "Plus",         "Comma",        "Period",       "Semicolon",
      "Slash",    "Backslash",  "LBracket",     "RBracket",     "Quote",        "NumpadPlus",
      "NumpadMinus", "NumpadStar", "NumpadSlash", "NumpadPeriod",
  };
  for (std::string_view k : kPrintableOemKeys) {
    if (key_name == k) {
      armed_ = true;
      match_any_printable_ = true;
      armed_key_ = std::string(key_name);
      armed_at_ms_ = now_ms;
      return;
    }
  }
}

void OpeningCharSuppressor::OnKeyDown(std::string_view key_name, bool repeat) {
  if (!armed_) return;
  if (!repeat && key_name != armed_key_) {
    Disarm();
  }
}

bool OpeningCharSuppressor::ConsumeChar(uint32_t codepoint, int64_t now_ms) {
  if (!armed_) return false;
  const bool expired = (now_ms - armed_at_ms_) > kWindowMs || now_ms < armed_at_ms_;
  const bool match_any = match_any_printable_;
  const uint32_t expected = expected_lower_;
  Disarm();
  if (expired) return false;
  if (match_any) {
    return codepoint >= 0x20u && codepoint != 0x7Fu;
  }
  uint32_t lower = codepoint;
  if (lower >= 'A' && lower <= 'Z') lower = lower - 'A' + 'a';
  return lower == expected;
}

bool KeybindUsesArrow(std::string_view keybind_csv) {
  auto trim = [](std::string_view s) {
    while (!s.empty() && IsTrimAscii(static_cast<unsigned char>(s.front()))) s.remove_prefix(1);
    while (!s.empty() && IsTrimAscii(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
    return s;
  };
  size_t pos = 0;
  while (pos < keybind_csv.size()) {
    size_t comma = keybind_csv.find(',', pos);
    if (comma == std::string_view::npos) comma = keybind_csv.size();
    std::string_view token = trim(keybind_csv.substr(pos, comma - pos));
    if (const size_t plus = token.rfind('+'); plus != std::string_view::npos) {
      token = trim(token.substr(plus + 1));
    }
    if (EqualsCaseInsensitive(token, "Up") || EqualsCaseInsensitive(token, "Down")) {
      return true;
    }
    pos = comma + 1;
  }
  return false;
}

void SenderColorPalette::Reset() {
  for (std::string& owner : slot_owners_) owner.clear();
}

RgbColor SenderColorPalette::ColorFor(std::string_view sender) {
  // Curated 8-color high-contrast DOA4 arcade palette over dark midnight-slate glass.
  static constexpr std::array<RgbColor, kSlots> kPalette = {{
      {255, 232, 74},   // DOA4 Golden Yellow
      {108, 224, 255},  // Arcade Cyan
      {255, 138, 212},  // Sakura Pink
      {124, 242, 138},  // Mint Green
      {255, 172, 92},   // Warm Amber
      {184, 156, 255},  // Soft Lavender
      {255, 122, 122},  // Coral Red
      {116, 242, 216},  // Seafoam Teal
  }};
  if (sender.empty()) return kPalette[0];

  // Return existing slot if this player is already assigned in the current room.
  for (size_t i = 0; i < kSlots; ++i) {
    if (slot_owners_[i] == sender) return kPalette[i];
  }

  // FNV-1a preferred starting slot, linear-probing for the first unoccupied slot.
  uint32_t h = 2166136261u;
  for (unsigned char c : sender) {
    h ^= c;
    h *= 16777619u;
  }
  const size_t start = size_t(h) % kSlots;
  for (size_t offset = 0; offset < kSlots; ++offset) {
    const size_t idx = (start + offset) % kSlots;
    if (slot_owners_[idx].empty()) {
      slot_owners_[idx] = std::string(sender);
      return kPalette[idx];
    }
  }
  return kPalette[start];
}

}  // namespace doa4::online_chat
