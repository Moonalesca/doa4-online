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
  std::string clamped = ClampUtf8ToUtf16Units(utf8.substr(start, end - start), kMaxMessageUnits);
  return CensorChatText(clamped);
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
  constexpr uint16_t kGuideBit = 0x0400u;
  if ((buttons & ~kGuideBit) != 0u) return true;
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
  was_in_lobby_ = false;
  phase_ = Phase::kHidden;
  alpha_ = 0.0f;
  phase_start_ms_ = 0;
  fade_duration_ms_ = kIdleFadeOutMs;
  fade_start_alpha_ = 0.0f;
  hold_until_ms_ = 0;
  fighter_peek_ = false;
  fighter_close_ms_ = 0;
  back_pinned_ = false;
  lobby_hidden_ = false;
}

VisibilityOutput ChatVisibilityState::Step(const VisibilityInputs& in) {
  VisibilityOutput out;
  const bool eligible = !in.always_hide && in.in_room;
  out.eligible = eligible;

  if (!eligible) {
    last_seen_seq_ = in.latest_message_seq;
    Reset();
    return out;
  }

  // 3D Avatar Lobby: custom chatbox sits in the top-left by default; Back hides/shows it;
  // Enter opens typing even if hidden; native 3D chat bubbles continue working normally.
  if (in.in_lobby_scene) {
    if (!was_in_lobby_) {
      lobby_hidden_ = false;
      back_pinned_ = false;
      fighter_peek_ = false;
    }
    was_eligible_ = true;
    was_in_lobby_ = true;
    was_typing_ = in.typing;
    was_active_fight_ = false;
    last_seen_seq_ = in.latest_message_seq;
    out.top_left = true;
    if (in.typing) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
      out.visible = true;
      out.alpha = 1.0f;
      return out;
    }
    if (in.toggle_back) {
      lobby_hidden_ = !lobby_hidden_;
    }
    if (!lobby_hidden_) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
      out.visible = true;
      out.pinned_open = true;
      out.alpha = 1.0f;
    } else {
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
      out.visible = false;
      out.alpha = 0.0f;
    }
    return out;
  }

  const bool left_lobby = was_in_lobby_;
  if (left_lobby) {
    was_in_lobby_ = false;
    lobby_hidden_ = false;
    back_pinned_ = false;
    fighter_peek_ = false;
    phase_ = Phase::kHidden;
    alpha_ = 0.0f;
  }

  const bool entered_eligible = !was_eligible_ || left_lobby;
  const bool new_message = (!entered_eligible) && (in.latest_message_seq != last_seen_seq_);
  const bool closed_typing = was_typing_ && !in.typing;
  const bool fighter_mode = in.in_active_fight || in.is_fighter;
  const bool entered_fight = !was_active_fight_ && fighter_mode;
  const bool left_fight = was_active_fight_ && !fighter_mode;

  was_eligible_ = true;
  was_typing_ = in.typing;
  was_active_fight_ = fighter_mode;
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
    back_pinned_ = false;
    phase_ = Phase::kShown;
    alpha_ = 1.0f;
    out.visible = true;
    out.alpha = 1.0f;
    return out;
  }

  if (in.always_show) {
    fighter_peek_ = false;
    back_pinned_ = false;
    phase_ = Phase::kShown;
    alpha_ = 1.0f;
    out.visible = true;
    out.alpha = 1.0f;
    return out;
  }

  // Back button acts as a toggle: if visible (pinned, peek, or passive), hide immediately;
  // if hidden, open and pin the chat log until Back is pressed again.
  if (in.toggle_back) {
    const bool currently_visible =
        back_pinned_ || phase_ == Phase::kFadingIn || phase_ == Phase::kShown || alpha_ > 0.001f;
    if (currently_visible) {
      back_pinned_ = false;
      fighter_peek_ = false;
      hold_until_ms_ = 0;
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
      out.visible = false;
      out.alpha = 0.0f;
      return out;
    } else {
      back_pinned_ = true;
      fighter_peek_ = false;
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
      out.visible = true;
      out.pinned_open = true;
      out.alpha = 1.0f;
      return out;
    }
  }

  if (back_pinned_) {
    phase_ = Phase::kShown;
    alpha_ = 1.0f;
    out.visible = true;
    out.pinned_open = true;
    out.alpha = 1.0f;
    return out;
  }

  if (fighter_mode) {
    // Active fighters (character/stage select and fights): full chat box stays auto-hidden on entry
    // and on incoming messages (opponent messages display as a lightweight toast instead).
    if (entered_fight && !closed_typing) {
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
    // Spectating or post-match.
    fighter_peek_ = false;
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

ChatLayout ComputeChatLayout(float vp_x, float vp_y, float vp_w, float vp_h, ChatPosition pos, bool top_left) {
  ChatLayout l;
  if (vp_w <= 0.0f || vp_h <= 0.0f) return l;
  l.width = std::round(vp_w * 0.355f);
  l.max_height = std::round(vp_h * 0.34f);
  const float margin_x = std::round(vp_w * 0.022f);
  if (top_left) {
    l.x = vp_x + margin_x;
    l.y = std::round(vp_y + vp_h * 0.03f);
    l.bottom_y = l.y + l.max_height;
  } else {
    l.bottom_y = std::round(vp_y + vp_h * 0.825f);
    l.y = l.bottom_y - l.max_height;
    l.x = (pos == ChatPosition::kLeft) ? (vp_x + margin_x) : (vp_x + vp_w - margin_x - l.width);
  }
  l.font_size = std::clamp(vp_h * (19.5f / 720.0f), 15.0f, 52.0f);
  l.header_font_size = std::clamp(vp_h * (14.0f / 720.0f), 11.0f, 36.0f);
  l.line_height = std::round(l.font_size * 1.28f);
  l.pad_x = std::round(std::clamp(vp_w * 0.010f, 10.0f, 26.0f));
  l.pad_y = std::round(std::clamp(vp_h * 0.011f, 7.0f, 20.0f));
  return l;
}

bool ShouldMaskGuestBackButton(bool in_room, bool in_lobby_scene, bool is_fighter, bool in_active_fight,
                               bool in_ready_screen) {
  return in_room && !in_active_fight && ((!in_lobby_scene && is_fighter) || in_ready_screen);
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

namespace {

bool IsZeroWidthOrCombining(uint32_t cp) {
  if (cp == 0x00ADu || cp == 0x034Fu || cp == 0x061Cu || cp == 0x2060u || cp == 0xFEFFu) return true;
  if (cp >= 0x200Bu && cp <= 0x200Fu) return true;
  if (cp >= 0x0300u && cp <= 0x036Fu) return true;  // combining diacritical marks
  return false;
}

// Maps ASCII, leetspeak, fullwidth ASCII, common accented Latin, and Cyrillic/Greek homoglyphs
// to lowercase ASCII 'a'..'z', or 0 if not a letter/leet glyph.
char FoldSlurGlyph(uint32_t cp, bool allow_excl_as_i) {
  // Fullwidth ASCII U+FF01..U+FF5E -> 0x21..0x7E.
  if (cp >= 0xFF01u && cp <= 0xFF5Eu) {
    cp = cp - 0xFF01u + 0x21u;
  }
  if (cp >= 'A' && cp <= 'Z') return static_cast<char>(cp - 'A' + 'a');
  if (cp >= 'a' && cp <= 'z') return static_cast<char>(cp);

  // Common leetspeak digits & symbols.
  switch (cp) {
    case '0': return 'o';
    case '1': return 'i';
    case '3': return 'e';
    case '4': return 'a';
    case '5': return 's';
    case '6': return 'g';
    case '7': return 't';
    case '8': return 'b';
    case '9': return 'g';
    case '@': return 'a';
    case '$': return 's';
    case '!':
    case '|': return allow_excl_as_i ? 'i' : 0;
    default: break;
  }

  // Accented Latin & Turkish dotless i / Polish l.
  switch (cp) {
    case 0x00C0u: case 0x00C1u: case 0x00C2u: case 0x00C3u: case 0x00C4u: case 0x00C5u:
    case 0x00E0u: case 0x00E1u: case 0x00E2u: case 0x00E3u: case 0x00E4u: case 0x00E5u:
      return 'a';
    case 0x00C7u: case 0x00E7u:
      return 'c';
    case 0x00C8u: case 0x00C9u: case 0x00CAu: case 0x00CBu:
    case 0x00E8u: case 0x00E9u: case 0x00EAu: case 0x00EBu:
      return 'e';
    case 0x00CCu: case 0x00CDu: case 0x00CEu: case 0x00CFu:
    case 0x00ECu: case 0x00EDu: case 0x00EEu: case 0x00EFu:
    case 0x0130u: case 0x0131u:
      return 'i';
    case 0x00D1u: case 0x00F1u:
      return 'n';
    case 0x00D2u: case 0x00D3u: case 0x00D4u: case 0x00D5u: case 0x00D6u: case 0x00D8u:
    case 0x00F2u: case 0x00F3u: case 0x00F4u: case 0x00F5u: case 0x00F6u: case 0x00F8u:
      return 'o';
    case 0x00D9u: case 0x00DAu: case 0x00DBu: case 0x00DCu:
    case 0x00F9u: case 0x00FAu: case 0x00FBu: case 0x00FCu:
      return 'u';
    case 0x00DDu: case 0x00FDu: case 0x00FFu:
      return 'y';
    case 0x011Eu: case 0x011Fu:
      return 'g';
    case 0x0141u: case 0x0142u:
      return 'l';
    case 0x0160u: case 0x0161u:
      return 's';
    case 0x017Du: case 0x017Eu:
      return 'z';
    default: break;
  }

  // Cyrillic & Greek homoglyphs commonly used to evade filters.
  switch (cp) {
    case 0x0410u: case 0x0430u: case 0x0391u: case 0x03B1u: return 'a';  // А/а, Α/α
    case 0x0412u: case 0x0392u: return 'b';                              // В, Β
    case 0x0421u: case 0x0441u: return 'c';                              // С/с
    case 0x0415u: case 0x0435u: case 0x0395u: case 0x03B5u: return 'e';  // Е/е, Ε/ε
    case 0x041Du: case 0x0397u: return 'h';                              // Н, Η
    case 0x0406u: case 0x0456u: case 0x0407u: case 0x0457u:
    case 0x0399u: case 0x03B9u: return 'i';                              // І/і, Ї/ї, Ι/ι
    case 0x0408u: case 0x0458u: return 'j';                              // Ј/ј
    case 0x041Au: case 0x043Au: case 0x039Au: case 0x03BAu: return 'k';  // К/к, Κ/κ
    case 0x041Cu: case 0x039Cu: return 'm';                              // М, Μ
    case 0x041Eu: case 0x043Eu: case 0x039Fu: case 0x03BFu: return 'o';  // О/о, Ο/ο
    case 0x0420u: case 0x0440u: case 0x03A1u: case 0x03C1u: return 'p';  // Р/р, Ρ/ρ
    case 0x0405u: case 0x0455u: return 's';                              // Ѕ/ѕ
    case 0x0422u: case 0x0442u: case 0x03A4u: case 0x03C4u: return 't';  // Т/т, Τ/τ
    case 0x0425u: case 0x0445u: case 0x03A7u: case 0x03C7u: return 'x';  // Х/х, Χ/χ
    case 0x0423u: case 0x0443u: case 0x03A5u: case 0x03C5u: return 'y';  // У/у, Υ/υ
    case 0x0413u: case 0x0433u: return 'r';                              // Г/г (visual r evasion)
    default: return 0;
  }
}

struct CpInfo {
  size_t byte_start = 0;
  size_t byte_end = 0;
  uint32_t cp = 0;
  char norm = 0;
  bool is_space = false;
  bool zero_width = false;
};

struct SlurRule {
  std::string_view pattern;  // collapsed-repeat lowercase form (e.g. "niger" matches nigger/niiiiggggeeeer)
  bool require_double_g_or_hard_r = false;  // for "niger" rule: ensure hard-R & not single-g "niger" country
  bool allow_substring = false;             // true: unambiguous long slurs can match inside a token (e.g. dumbnigger)
};

// Collapsed-repeat helper: collapses consecutive identical chars ("niiiiggggeeeer" -> "niger").
struct NormUnit {
  char ch = 0;
  size_t first_cp = 0;
  size_t last_cp = 0;
  size_t repeat_count = 0;
  bool starts_space_token = false;
  bool ends_space_token = false;
};

// Checks if `units[pos..pos+len)` matches a hard-R N-word (including stretched letters / nigggr),
// while NEVER matching "nigga"/"niggas"/"niggaz" or single-g "niger"/"nigeria".
bool MatchesHardRNWord(const std::vector<NormUnit>& units, size_t pos, size_t& out_end) {
  // Match n + i + g(>=2) + e + r (+ optional s)   OR   n + i + g(>=2) + r (+ optional s)
  if (pos + 4 > units.size()) return false;
  if (units[pos].ch != 'n' || units[pos + 1].ch != 'i' || units[pos + 2].ch != 'g') return false;
  if (units[pos + 2].repeat_count < 2u) return false;
  // Form 1: n + i + gg+ + e+ + r+ (+ s?)
  if (pos + 5 <= units.size() && units[pos + 3].ch == 'e' && units[pos + 4].ch == 'r') {
    out_end = pos + 5;
    if (out_end < units.size() && units[out_end].ch == 's' && units[out_end].ends_space_token) {
      ++out_end;
    }
    return true;
  }
  // Form 2 (vowel-dropped bypass "niggr" / "nigggr"): must end at token boundary.
  if (units[pos + 3].ch == 'r') {
    size_t end = pos + 4;
    if (end < units.size() && units[end].ch == 's') ++end;
    if (units[pos].starts_space_token && units[end - 1].ends_space_token) {
      out_end = end;
      return true;
    }
  }
  return false;
}

}  // namespace

std::string CensorChatText(std::string_view utf8) {
  if (utf8.empty()) return {};

  // 1. Decode UTF-8 into codepoint table.
  std::vector<CpInfo> cps;
  cps.reserve(utf8.size());
  size_t pos = 0;
  while (pos < utf8.size()) {
    const size_t start = pos;
    const uint32_t cp = NextUtf8Codepoint(utf8, pos);
    CpInfo info;
    info.byte_start = start;
    info.byte_end = pos;
    info.cp = cp;
    info.is_space = (cp == ' ' || cp == '\t' || cp == '\r' || cp == '\n' || cp == 0x3000u);
    info.zero_width = IsZeroWidthOrCombining(cp);
    cps.push_back(info);
  }

  // First pass: fold glyphs (allowing '!'/'|' as 'i' only when followed by another letter/leet glyph
  // in the same token, so trailing punctuation like "gg!" stays punctuation).
  for (size_t i = 0; i < cps.size(); ++i) {
    if (cps[i].is_space || cps[i].zero_width) continue;
    bool allow_excl = false;
    if (cps[i].cp == '!' || cps[i].cp == '|') {
      for (size_t j = i + 1; j < cps.size(); ++j) {
        if (cps[j].is_space) break;
        if (cps[j].zero_width) continue;
        allow_excl = (FoldSlurGlyph(cps[j].cp, false) != 0);
        break;
      }
    }
    cps[i].norm = FoldSlurGlyph(cps[i].cp, allow_excl);
  }

  // Mark which original codepoints belong to censored spans.
  std::vector<bool> mask(cps.size(), false);
  auto mask_cp_range = [&](size_t first_cp, size_t last_cp) {
    for (size_t k = first_cp; k <= last_cp && k < mask.size(); ++k) {
      mask[k] = true;
    }
  };

  // Unambiguous long slurs (collapsed-repeat forms; safe as substrings within a token).
  static constexpr std::array<std::string_view, 22> kSubstringSlurs = {
      "fagot",       "fagots",      "fagoty",     "wetback",     "wetbacks",   "beaner",
      "beaners",     "jigabo",      "jigabos",    "porchmonkey", "porchmonkeys",
      "sandniger",   "sandnigers",  "raghead",    "ragheads",    "towelhead",  "towelheads",
      "ziperhead",   "ziperheads",  "trany",      "tranies",     "darkie",
  };
  // Whole-token slurs (collapsed-repeat forms; require token boundaries to avoid Scunthorpe false positives).
  static constexpr std::array<std::string_view, 27> kWholeTokenSlurs = {
      "fag",     "fags",    "fagy",    "dyke",    "dykes",   "kike",    "kikes",
      "chink",   "chinks",  "chinky",  "spic",    "spics",   "spick",   "spicks",
      "gok",     "goks",    "con",     "cons",    "paki",    "pakis",   "wop",
      "wops",    "redskin", "redskins","darkies", "darky",   "niger",
  };

  // Helper to scan a NormUnit vector with a flag indicating whether cross-space matches require
  // whole-token boundaries (always true for the cross-space stream!).
  auto scan_units = [&](const std::vector<NormUnit>& units, bool cross_space_mode) {
    for (size_t i = 0; i < units.size(); ++i) {
      // 1. Hard-R N-word rule (requires >=2 'g's, matches nigger/niggers/niiiiggggeeeer/niggr,
      //    never matches nigga/niggas/niggaz or single-g country name).
      size_t hard_r_end = 0;
      if (MatchesHardRNWord(units, i, hard_r_end)) {
        const bool boundary_ok =
            !cross_space_mode || (units[i].starts_space_token && units[hard_r_end - 1].ends_space_token);
        if (boundary_ok) {
          mask_cp_range(units[i].first_cp, units[hard_r_end - 1].last_cp);
          continue;
        }
      }

      // 2. Unambiguous long slurs (substring allowed within one token; token-bounded across spaces).
      for (std::string_view pat : kSubstringSlurs) {
        if (i + pat.size() > units.size()) continue;
        bool ok = true;
        for (size_t k = 0; k < pat.size(); ++k) {
          if (units[i + k].ch != pat[k]) {
            ok = false;
            break;
          }
        }
        if (!ok) continue;
        // Guard "fagot" -> require at least 2 'g's if matched as substring (so "fagot" still catches faggot/f4gg0t
        // AND single-g "fagot" only at whole-token boundaries).
        if ((pat == "fagot" || pat == "fagots" || pat == "fagoty") && units[i + 2].repeat_count < 2u) {
          if (!(units[i].starts_space_token && units[i + pat.size() - 1].ends_space_token)) continue;
        }
        if ((pat == "trany" || pat == "tranies") && units[i + 3].repeat_count < 2u) {
          continue;  // require double 'n' ("tranny"/"trannies"), not single 'n'
        }
        if ((pat == "ziperhead" || pat == "ziperheads") && units[i + 2].repeat_count < 2u) {
          continue;
        }
        if ((pat == "sandniger" || pat == "sandnigers") && units[i + 6].repeat_count < 2u) {
          continue;
        }
        const bool boundary_ok =
            !cross_space_mode || (units[i].starts_space_token && units[i + pat.size() - 1].ends_space_token);
        if (boundary_ok) {
          mask_cp_range(units[i].first_cp, units[i + pat.size() - 1].last_cp);
        }
      }

      // 3. Whole-token slurs (must start and end on a space-delimited token boundary).
      if (!units[i].starts_space_token) continue;
      for (std::string_view pat : kWholeTokenSlurs) {
        if (i + pat.size() > units.size()) continue;
        if (!units[i + pat.size() - 1].ends_space_token) continue;
        bool ok = true;
        for (size_t k = 0; k < pat.size(); ++k) {
          if (units[i + k].ch != pat[k]) {
            ok = false;
            break;
          }
        }
        if (!ok) continue;
        // Require double vowel for "gook"/"gooks" and "coon"/"coons" (avoid matching "gok" or "con"/"cons"!).
        if ((pat == "gok" || pat == "goks") && units[i + 1].repeat_count < 2u) continue;
        if ((pat == "con" || pat == "cons") && units[i + 1].repeat_count < 2u) continue;
        // "niger" whole-token rule requires double 'g' (already caught by Hard-R rule above, skip single-g country).
        if (pat == "niger" && units[i + 2].repeat_count < 2u) continue;
        mask_cp_range(units[i].first_cp, units[i + pat.size() - 1].last_cp);
      }
    }
  };

  // Pass A: per space-delimited token (strips inline punctuation like n.i.g.g.e.r / f-a-g-g-o-t).
  {
    size_t tok_start = 0;
    while (tok_start < cps.size()) {
      while (tok_start < cps.size() && cps[tok_start].is_space) ++tok_start;
      size_t tok_end = tok_start;
      while (tok_end < cps.size() && !cps[tok_end].is_space) ++tok_end;
      if (tok_start < tok_end) {
        std::vector<NormUnit> units;
        for (size_t k = tok_start; k < tok_end; ++k) {
          if (cps[k].norm == 0) continue;
          if (!units.empty() && units.back().ch == cps[k].norm) {
            units.back().last_cp = k;
            ++units.back().repeat_count;
          } else {
            NormUnit u;
            u.ch = cps[k].norm;
            u.first_cp = k;
            u.last_cp = k;
            u.repeat_count = 1;
            units.push_back(u);
          }
        }
        if (!units.empty()) {
          units.front().starts_space_token = true;
          units.back().ends_space_token = true;
          scan_units(units, /*cross_space_mode=*/false);
        }
      }
      tok_start = tok_end;
    }
  }

  // Pass B: cross-space stream (catches "n i g g e r", "f a g", "d y k e", "f a g g o t"),
  // strictly requiring token boundaries at BOTH start and end so phrases like "of a guy" never false-positive.
  {
    std::vector<NormUnit> units;
    size_t tok_start = 0;
    while (tok_start < cps.size()) {
      while (tok_start < cps.size() && cps[tok_start].is_space) ++tok_start;
      size_t tok_end = tok_start;
      while (tok_end < cps.size() && !cps[tok_end].is_space) ++tok_end;
      if (tok_start < tok_end) {
        const size_t before_size = units.size();
        for (size_t k = tok_start; k < tok_end; ++k) {
          if (cps[k].norm == 0) continue;
          if (!units.empty() && units.back().ch == cps[k].norm) {
            units.back().last_cp = k;
            ++units.back().repeat_count;
          } else {
            NormUnit u;
            u.ch = cps[k].norm;
            u.first_cp = k;
            u.last_cp = k;
            u.repeat_count = 1;
            units.push_back(u);
          }
        }
        if (units.size() > before_size) {
          units[before_size].starts_space_token = true;
          units.back().ends_space_token = true;
        } else if (!units.empty() && before_size > 0) {
          // Repeated letter continued from previous space-separated token (e.g. "n i g g e r": second 'g').
          units.back().ends_space_token = true;
        }
      }
      tok_start = tok_end;
    }
    if (!units.empty()) {
      scan_units(units, /*cross_space_mode=*/true);
    }
  }

  // Reconstruct output, replacing masked non-space codepoints with '*' (preserving UTF-8 outside masked spans).
  std::string out;
  out.reserve(utf8.size());
  for (size_t i = 0; i < cps.size(); ++i) {
    if (mask[i]) {
      if (!cps[i].zero_width) {
        out.push_back('*');
      }
    } else {
      out.append(utf8.substr(cps[i].byte_start, cps[i].byte_end - cps[i].byte_start));
    }
  }
  return out;
}

void FightToastState::Reset() {
  was_active_ = false;
  phase_ = Phase::kHidden;
  alpha_ = 0.0f;
  phase_start_ms_ = 0;
  fade_start_alpha_ = 0.0f;
  hold_until_ms_ = 0;
  toast_messages_.clear();
}

FightToastOutput FightToastState::Step(const FightToastInputs& in) {
  FightToastOutput out;
  if (!in.active || !in.messages) {
    last_seen_seq_ = in.message_seq;
    Reset();
    return out;
  }

  if (!was_active_) {
    was_active_ = true;
    last_seen_seq_ = in.message_seq;
    return out;
  }

  auto is_opponent = [&](const ChatMessage& m) -> bool {
    if (in.allow_all_senders) return true;
    if (m.sender_xuid != 0u && in.opponent_xuids) {
      for (uint64_t xuid : *in.opponent_xuids) {
        if (xuid != 0u && xuid == m.sender_xuid) return true;
      }
    }
    if (!m.sender.empty() && in.opponent_names) {
      for (const std::string& name : *in.opponent_names) {
        if (!name.empty() && EqualsCaseInsensitive(m.sender, name)) return true;
      }
    }
    return false;
  };

  bool got_opponent_msg = false;
  if (in.message_seq > last_seen_seq_) {
    const uint64_t delta = in.message_seq - last_seen_seq_;
    const size_t total = in.messages->size();
    const size_t count = static_cast<size_t>(std::min<uint64_t>(delta, total));
    for (size_t i = total - count; i < total; ++i) {
      const ChatMessage& m = (*in.messages)[i];
      if (is_opponent(m)) {
        toast_messages_.push_back(m);
        if (toast_messages_.size() > kMaxFightToastMessages) {
          toast_messages_.erase(toast_messages_.begin());
        }
        got_opponent_msg = true;
      }
    }
  }
  last_seen_seq_ = in.message_seq;

  if (got_opponent_msg) {
    hold_until_ms_ = in.now_ms + kFightToastHoldMs;
    if (alpha_ >= 0.999f) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
    } else {
      phase_ = Phase::kFadingIn;
      phase_start_ms_ = in.now_ms;
      fade_start_alpha_ = alpha_;
    }
  }

  if (in.dismiss_now) {
    phase_ = Phase::kHidden;
    alpha_ = 0.0f;
    hold_until_ms_ = 0;
    toast_messages_.clear();
    return out;
  }

  if ((phase_ == Phase::kShown || phase_ == Phase::kFadingIn) && in.now_ms >= hold_until_ms_) {
    phase_ = Phase::kFadingOut;
    phase_start_ms_ = hold_until_ms_;
    fade_start_alpha_ = alpha_;
  }

  if (phase_ == Phase::kFadingIn) {
    const int64_t elapsed = std::max<int64_t>(0, in.now_ms - phase_start_ms_);
    const float t = std::clamp(float(elapsed) / float(kFadeInMs), 0.0f, 1.0f);
    alpha_ = fade_start_alpha_ + (1.0f - fade_start_alpha_) * t;
    if (t >= 1.0f) {
      phase_ = Phase::kShown;
      alpha_ = 1.0f;
    }
  } else if (phase_ == Phase::kFadingOut) {
    const int64_t elapsed = std::max<int64_t>(0, in.now_ms - phase_start_ms_);
    const float t = std::clamp(float(elapsed) / float(kIdleFadeOutMs), 0.0f, 1.0f);
    alpha_ = fade_start_alpha_ * (1.0f - t);
    if (t >= 1.0f || alpha_ <= 0.001f) {
      phase_ = Phase::kHidden;
      alpha_ = 0.0f;
      toast_messages_.clear();
    }
  }

  out.alpha = alpha_;
  out.visible = !toast_messages_.empty() &&
                (phase_ == Phase::kFadingIn || phase_ == Phase::kShown || alpha_ > 0.001f);
  if (out.visible) {
    out.messages = toast_messages_;
  }
  return out;
}

}  // namespace doa4::online_chat
