// Pure core for DOA4 Online match & spectator chat (no SDK, no ImGui, no Win32 headers).
// Owns native chat ring decoding, UTF-8 <-> BE UTF-16 encoding (63-unit cap), rollback snapshot
// capture/restore helpers, context-sensitive keybind resolution/validation, visibility/auto-hide/fade
// state machine, pad fight-input threshold check, and 16:9 HUD layout.
// Host-tested by tests/host/online_chat_host_test.cpp.
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace doa4::online_chat {

// DOA4 retail XEX native room chat ring and XStringVerify state addresses.
inline constexpr uint32_t kRingBase = 0x833FA968u;
inline constexpr uint32_t kRingEnd = 0x833FBD68u;
inline constexpr uint32_t kRingBytes = 0x1400u;        // 32 * 0xA0
inline constexpr uint32_t kRingEntrySize = 0xA0u;
inline constexpr uint32_t kMaxRingEntries = 32u;

inline constexpr uint32_t kChatStateBase = 0x833FA968u;
inline constexpr uint32_t kChatStateBytes = 0x14A0u;   // 0x833FA968 .. 0x833FBE08
inline constexpr uint32_t kRingHeadAddr = 0x833FBD68u;
inline constexpr uint32_t kRingTailAddr = 0x833FBD6Cu;
inline constexpr uint32_t kPendingFlagAddr = 0x833FBD78u;
inline constexpr uint32_t kVerifyOpPtrAddr = 0x833FBE00u;
inline constexpr uint32_t kVerifyOpBytes = 0x50u;
inline constexpr uint32_t kVerifyResultOff0 = 0x44u;
inline constexpr uint32_t kVerifyResultOff1 = 0x48u;
inline constexpr uint32_t kVerifyResultBytes = 0x0Eu;

inline constexpr size_t kMaxMessageUnits = 63u;        // native 0x40 UTF-16 buffer incl. NUL
inline constexpr size_t kMaxSenderBytes = 15u;         // native 0x10 char buffer incl. NUL

// Visibility / fade timing constants (milliseconds).
inline constexpr int64_t kSpectatorHoldMs = 8000;
inline constexpr int64_t kFighterPeekHoldMs = 4000;
inline constexpr int64_t kFighterInputGraceMs = 150;
inline constexpr int64_t kFightToastHoldMs = 4500;
inline constexpr size_t kMaxFightToastMessages = 4u;
inline constexpr int64_t kFadeInMs = 150;
inline constexpr int64_t kFighterFadeOutMs = 250;
inline constexpr int64_t kIdleFadeOutMs = 600;

// Pad input thresholds for fighter auto-hide after closing chat.
inline constexpr uint8_t kPadTriggerThreshold = 30;
inline constexpr int16_t kPadStickDeadzone = 8000;

struct ChatMessage {
  uint64_t sender_xuid = 0;
  uint16_t type_and_channel = 0;
  std::string sender;
  std::string text;
};

enum class ChatPosition : uint8_t {
  kLeft = 0,
  kRight = 1,
};

ChatPosition ParseChatPosition(std::string_view value);
const char* ChatPositionValue(ChatPosition pos);

// UTF-8 <-> big-endian UTF-16 helpers (clamped safely to UTF-16 code units without splitting surrogates).
std::string DecodeBeUtf16ToUtf8(std::span<const uint8_t> bytes, size_t max_units = kMaxMessageUnits);
size_t CountUtf16Units(std::string_view utf8);
std::string ClampUtf8ToUtf16Units(std::string_view utf8, size_t max_units = kMaxMessageUnits);
std::string PrepareOutgoingMessage(std::string_view utf8);
// Writes BE UTF-16 + NUL terminator into `out_be_bytes` (must hold at least (max_units + 1) * 2 bytes).
// Returns number of UTF-16 code units written, excluding the trailing NUL.
size_t EncodeUtf8ToBeUtf16(std::string_view utf8, uint8_t* out_be_bytes, size_t max_units = kMaxMessageUnits);

// Decodes DOA4's native 32-entry chat ring (0x833FA968..0x833FBD67) oldest-to-newest.
// Safe against null, unaligned, or out-of-range head/tail pointers.
std::vector<ChatMessage> ReadChatRing(std::span<const uint8_t> ring_bytes, uint32_t head_addr, uint32_t tail_addr);

// Rollback preservation snapshot for 0x833FA968..0x833FBE08 plus *DAT_833FBE00 and its two result buffers.
struct ChatRollbackSnapshot {
  bool valid = false;
  std::array<uint8_t, kChatStateBytes> state{};
  uint32_t op_addr = 0;
  bool has_op = false;
  std::array<uint8_t, kVerifyOpBytes> op{};
  uint32_t res_addr[2] = {0, 0};
  bool has_res[2] = {false, false};
  std::array<uint8_t, kVerifyResultBytes> res[2]{};
};

ChatRollbackSnapshot CaptureRollbackSnapshot(
    const std::function<bool(uint32_t addr, uint8_t* out, uint32_t len)>& read_guest);
void RestoreRollbackSnapshot(
    const ChatRollbackSnapshot& snap,
    const std::function<bool(uint32_t addr, const uint8_t* in, uint32_t len)>& write_guest);

// True if local pad slot 0 has any active button (excluding Guide 0x0400), trigger > 30, or stick axis > 8000.
bool HasFightPadInput(uint16_t buttons, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly, int16_t rx, int16_t ry);

// Context-sensitive Open / Close chat keybind helpers.
// `configured`: "" = Auto ("T" if mnk_mode else "Return"), "none" = unbound, else explicit key name.
std::string ResolveOpenChatKey(std::string_view configured, bool mnk_mode);
// `configured`: "" = default ("Escape"), "none" = unbound, else explicit key name.
std::string ResolveCloseChatKey(std::string_view configured);
std::string OpenChatDisplayLabel(std::string_view configured, bool mnk_mode);
bool IsAllowedCloseChatKey(std::string_view key_name);

struct KeyValidationResult {
  bool ok = false;
  std::string error;
};

using SameKeyFn = std::function<bool(std::string_view, std::string_view)>;

KeyValidationResult ValidateOpenChatKey(std::string_view key, std::string_view resolved_close_key,
                                        std::span<const std::pair<std::string, std::string>> global_hotkeys,
                                        const SameKeyFn& same_key = {});
KeyValidationResult ValidateCloseChatKey(std::string_view key, std::string_view resolved_open_key,
                                         const SameKeyFn& same_key = {});

// Visibility, fighter auto-hide, and spectator idle-fade state machine.
struct VisibilityInputs {
  int64_t now_ms = 0;
  bool in_room = false;
  bool in_lobby_scene = false;
  bool is_fighter = false;
  bool in_active_fight = false;
  bool always_show = false;
  bool always_hide = false;
  bool typing = false;
  uint64_t latest_message_seq = 0;
  bool has_messages = false;
  bool had_fight_input = false;
  bool had_scroll_activity = false;
  bool toggle_back = false;
};

struct VisibilityOutput {
  bool eligible = false;
  bool visible = false;
  float alpha = 0.0f;
  bool fighter_peek_active = false;
  bool in_fighter_grace = false;
  bool pinned_open = false;
  bool top_left = false;
};

class ChatVisibilityState {
 public:
  void Reset();
  VisibilityOutput Step(const VisibilityInputs& in);

 private:
  enum class Phase : uint8_t {
    kHidden = 0,
    kFadingIn,
    kShown,
    kFadingOut,
  };

  bool was_eligible_ = false;
  bool was_typing_ = false;
  bool was_active_fight_ = false;
  bool was_in_lobby_ = false;
  uint64_t last_seen_seq_ = 0;

  Phase phase_ = Phase::kHidden;
  float alpha_ = 0.0f;
  int64_t phase_start_ms_ = 0;
  int64_t fade_duration_ms_ = kIdleFadeOutMs;
  float fade_start_alpha_ = 0.0f;

  // Non-fight wake hold tracking.
  int64_t hold_until_ms_ = 0;

  // Fighter post-close peek tracking.
  bool fighter_peek_ = false;
  int64_t fighter_close_ms_ = 0;

  // Back button toggle pin (stays open until Back is pressed again), and 3D lobby hide toggle.
  bool back_pinned_ = false;
  bool lobby_hidden_ = false;
};

// 16:9 game picture HUD placement (lower-left or lower-right, clear of lifebars & ready-up bar).
struct ChatLayout {
  float x = 0.0f;
  float y = 0.0f;
  float width = 0.0f;
  float max_height = 0.0f;
  float bottom_y = 0.0f;
  float font_size = 0.0f;
  float header_font_size = 0.0f;
  float line_height = 0.0f;
  float pad_x = 0.0f;
  float pad_y = 0.0f;
};

ChatLayout ComputeChatLayout(float vp_x, float vp_y, float vp_w, float vp_h, ChatPosition pos, bool top_left = false);

// True on online Character/Stage Select and pre-match Ready-Up screens where Xbox Back (0x0020)
// must be masked from DOA4's guest pad read so pressing Back to toggle chat does not also act as
// Kick / B (Cancel / Back to Lobby).
bool ShouldMaskGuestBackButton(bool in_room, bool in_lobby_scene, bool is_fighter, bool in_active_fight,
                               bool in_ready_screen = false);

// True only when an outgoing message can safely be submitted to sub_8243D228
// (no XStringVerify in flight and DAT_833FBE00 StringVerifyOp* is non-null).
bool CanSubmitNativeChat(bool has_outgoing, uint32_t pending_flag, uint32_t verify_op_ptr);

// Suppresses the single paired kKeyChar emitted by a printable Open chat key (e.g. 't' in
// Keyboard-as-controller mode) without dropping fast subsequent typing or leaking across frames.
class OpeningCharSuppressor {
 public:
  static constexpr int64_t kWindowMs = 250;

  void Arm(std::string_view key_name, int64_t now_ms);
  void OnKeyDown(std::string_view key_name, bool repeat);
  bool ConsumeChar(uint32_t codepoint, int64_t now_ms);
  void Disarm();

 private:
  bool armed_ = false;
  bool match_any_printable_ = false;
  uint32_t expected_lower_ = 0;
  std::string armed_key_;
  int64_t armed_at_ms_ = 0;
};

// Returns true if any comma-separated binding in `keybind_csv` binds the Up or Down arrow key
// (bare "Up"/"Down" or modifier chord ending in "+Up"/"Down", case-insensitive).
bool KeybindUsesArrow(std::string_view keybind_csv);

// Per-lobby player username color assignment (guarantees distinct readable colors for up to 8
// players in the same room and stays stable as older messages roll off the 31-entry ring).
struct RgbColor {
  uint8_t r = 255;
  uint8_t g = 232;
  uint8_t b = 74;
};

class SenderColorPalette {
 public:
  void Reset();
  RgbColor ColorFor(std::string_view sender);

 private:
  static constexpr size_t kSlots = 8;
  std::array<std::string, kSlots> slot_owners_;
};

// Censors severe racial & homophobic slurs (including leetspeak, homoglyphs, zero-width chars,
// repeated letters, and spaced/punctuated bypasses) while allowing ordinary profanity and "nigga".
std::string CensorChatText(std::string_view utf8);

// Lightweight in-fight opponent message toast (shows only newly arrived opponent messages during
// an active fight when full chat is hidden, resetting its hold timer on each consecutive message).
struct FightToastInputs {
  int64_t now_ms = 0;
  bool active = false;
  bool allow_all_senders = false;  // true on character/stage select (shows spectators + opponents)
  bool dismiss_now = false;
  uint64_t message_seq = 0;
  const std::vector<ChatMessage>* messages = nullptr;
  const std::vector<uint64_t>* opponent_xuids = nullptr;
  const std::vector<std::string>* opponent_names = nullptr;
};

struct FightToastOutput {
  bool visible = false;
  float alpha = 0.0f;
  std::vector<ChatMessage> messages;
};

class FightToastState {
 public:
  void Reset();
  FightToastOutput Step(const FightToastInputs& in);

 private:
  enum class Phase : uint8_t {
    kHidden = 0,
    kFadingIn,
    kShown,
    kFadingOut,
  };

  bool was_active_ = false;
  uint64_t last_seen_seq_ = 0;
  Phase phase_ = Phase::kHidden;
  float alpha_ = 0.0f;
  int64_t phase_start_ms_ = 0;
  float fade_start_alpha_ = 0.0f;
  int64_t hold_until_ms_ = 0;
  std::vector<ChatMessage> toast_messages_;
};

// Thread-safe atomic flag tracking whether the online chat text input bar is currently open.
// Written on the UI thread by ChatOverlayDialog; read lock-free on guest threads.
namespace detail {
inline std::atomic<bool> g_chat_input_open{false};
}  // namespace detail

inline bool IsChatInputOpen() {
  return detail::g_chat_input_open.load(std::memory_order_acquire);
}

inline void SetChatInputOpen(bool open) {
  detail::g_chat_input_open.store(open, std::memory_order_release);
}

}  // namespace doa4::online_chat
