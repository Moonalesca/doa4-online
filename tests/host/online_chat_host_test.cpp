// Host unit tests for doa4_online_chat (pure core: UTF-8/BE UTF-16, ring decode,
// rollback snapshot preservation, keybind resolution/validation, visibility/auto-hide/fade,
// pad fight-input detection, and 16:9 HUD layout).

#include "../../src/doa4_online_chat.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                                             \
  do {                                                                                          \
    ++g_checks;                                                                                 \
    if (!(expr)) {                                                                              \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);                      \
      ++g_failures;                                                                             \
    }                                                                                           \
  } while (0)

#define CHECK_NEAR(a, b, eps)                                                                   \
  do {                                                                                          \
    ++g_checks;                                                                                 \
    const double _a = double(a);                                                                \
    const double _b = double(b);                                                                \
    if (std::fabs(_a - _b) > double(eps)) {                                                     \
      std::fprintf(stderr, "FAIL %s:%d: %s (got %.4f, expected %.4f)\n", __FILE__, __LINE__,    \
                   #a " ~= " #b, _a, _b);                                                       \
      ++g_failures;                                                                             \
    }                                                                                           \
  } while (0)

void PutBe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v);
}
void PutBe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t(v >> 16);
  p[2] = uint8_t(v >> 8);
  p[3] = uint8_t(v);
}
void PutBe64(uint8_t* p, uint64_t v) {
  for (int i = 0; i < 8; ++i) p[i] = uint8_t(v >> (56 - 8 * i));
}

void WriteRingEntry(std::array<uint8_t, doa4::online_chat::kRingBytes>& ring, size_t slot, uint64_t xuid,
                    uint16_t type_chan, const char* sender, const std::string& utf8_text) {
  uint8_t* e = ring.data() + slot * doa4::online_chat::kRingEntrySize;
  std::memset(e, 0, doa4::online_chat::kRingEntrySize);
  PutBe64(e + 0x00, xuid);
  PutBe32(e + 0x08, 0xF0u);
  PutBe16(e + 0x0C, type_chan);
  doa4::online_chat::EncodeUtf8ToBeUtf16(utf8_text, e + 0x0E, doa4::online_chat::kMaxMessageUnits);
  const size_t slen = std::min<size_t>(std::strlen(sender), doa4::online_chat::kMaxSenderBytes);
  std::memcpy(e + 0x8E, sender, slen);
  e[0x8E + slen] = '\0';
}

void TestUtf8Utf16RoundtripAndClamping() {
  namespace oc = doa4::online_chat;

  // ASCII roundtrip
  std::array<uint8_t, 128> buf{};
  const size_t n1 = oc::EncodeUtf8ToBeUtf16("Hello DOA4!", buf.data());
  CHECK(n1 == 11);
  CHECK(buf[0] == 0x00 && buf[1] == 'H');
  CHECK(buf[22] == 0x00 && buf[23] == 0x00);
  CHECK(oc::DecodeBeUtf16ToUtf8(buf) == "Hello DOA4!");

  // Japanese CJK roundtrip (3-byte UTF-8 -> 1 UTF-16 code unit each)
  const std::string jp = "\xE3\x81\x93\xE3\x82\x93\xE3\x81\xAB\xE3\x81\xA1\xE3\x81\xAF";  // こんにちは (5 chars)
  CHECK(oc::CountUtf16Units(jp) == 5);
  const size_t n2 = oc::EncodeUtf8ToBeUtf16(jp, buf.data());
  CHECK(n2 == 5);
  CHECK(oc::DecodeBeUtf16ToUtf8(buf) == jp);

  // 4-byte emoji (U+1F525 = 2 UTF-16 code units = surrogate pair) at boundary 62 + 2 = 64 > 63
  const std::string fire = "\xF0\x9F\x94\xA5";
  CHECK(oc::CountUtf16Units(fire) == 2);
  const std::string border = std::string(62, 'a') + fire;
  const std::string clamped = oc::ClampUtf8ToUtf16Units(border, 63);
  CHECK(clamped == std::string(62, 'a'));  // must not split surrogate pair
  CHECK(oc::CountUtf16Units(clamped) == 62);

  // 61 + emoji = 63 fits completely
  const std::string fits = std::string(61, 'b') + fire;
  const std::string clamped_fit = oc::ClampUtf8ToUtf16Units(fits, 63);
  CHECK(clamped_fit == fits);
  CHECK(oc::CountUtf16Units(clamped_fit) == 63);
  const size_t n3 = oc::EncodeUtf8ToBeUtf16(fits, buf.data());
  CHECK(n3 == 63);
  CHECK(buf[126] == 0x00 && buf[127] == 0x00);
  CHECK(oc::DecodeBeUtf16ToUtf8(buf) == fits);

  // PrepareOutgoingMessage: trims outer whitespace/control, rejects whitespace-only
  CHECK(oc::PrepareOutgoingMessage("").empty());
  CHECK(oc::PrepareOutgoingMessage("   \t\r\n  ").empty());
  CHECK(oc::PrepareOutgoingMessage("  gg wp! \n") == "gg wp!");
  CHECK(oc::PrepareOutgoingMessage("  " + std::string(70, 'x') + "  ") == std::string(63, 'x'));
}

void TestRingDecodeOrderWrapAndCorruptGuards() {
  namespace oc = doa4::online_chat;
  std::array<uint8_t, oc::kRingBytes> ring{};

  // Empty & uninitialized
  CHECK(oc::ReadChatRing(ring, 0u, oc::kRingBase).empty());
  CHECK(oc::ReadChatRing(ring, oc::kRingBase, oc::kRingBase).empty());

  // Corrupt / unaligned / out-of-range pointers must return empty without looping
  CHECK(oc::ReadChatRing(ring, oc::kRingBase - 0xA0u, oc::kRingBase).empty());
  CHECK(oc::ReadChatRing(ring, oc::kRingEnd, oc::kRingBase).empty());
  CHECK(oc::ReadChatRing(ring, oc::kRingBase + 4u, oc::kRingBase).empty());
  CHECK(oc::ReadChatRing(ring, oc::kRingBase + 0xA0u, oc::kRingBase + 3u).empty());

  // 3 messages (slots 1, 2, 3; tail = slot 0, head = slot 3)
  WriteRingEntry(ring, 1, 1001, 0, "Alice", "first");
  WriteRingEntry(ring, 2, 1002, 0, "Bob", "gg");
  WriteRingEntry(ring, 3, 1002, 0, "Bob", "gg");  // duplicate identical text
  const auto msgs = oc::ReadChatRing(ring, oc::kRingBase + 3u * oc::kRingEntrySize, oc::kRingBase);
  CHECK(msgs.size() == 3);
  CHECK(msgs[0].sender == "Alice" && msgs[0].text == "first");
  CHECK(msgs[1].sender == "Bob" && msgs[1].text == "gg");
  CHECK(msgs[2].sender == "Bob" && msgs[2].text == "gg");

  // Full wrap across kRingEnd: tail = slot 30, head = slot 1 -> slots 31, 0, 1 (3 entries)
  ring.fill(0);
  WriteRingEntry(ring, 31, 2001, 0, "P1", "wrap-1");
  WriteRingEntry(ring, 0, 2002, 0, "P2", "wrap-2");
  WriteRingEntry(ring, 1, 2003, 0, "P3", "wrap-3");
  const auto wrapped =
      oc::ReadChatRing(ring, oc::kRingBase + 1u * oc::kRingEntrySize, oc::kRingBase + 30u * oc::kRingEntrySize);
  CHECK(wrapped.size() == 3);
  CHECK(wrapped[0].sender == "P1" && wrapped[0].text == "wrap-1");
  CHECK(wrapped[1].sender == "P2" && wrapped[1].text == "wrap-2");
  CHECK(wrapped[2].sender == "P3" && wrapped[2].text == "wrap-3");

  // 31 entries (maximum non-empty ring when head != tail: tail=5, head=4)
  ring.fill(0);
  for (uint32_t i = 0; i < 31; ++i) {
    const uint32_t slot = (6u + i) % 32u;
    WriteRingEntry(ring, slot, 3000u + i, 0, "U", "m" + std::to_string(i));
  }
  const auto full =
      oc::ReadChatRing(ring, oc::kRingBase + 4u * oc::kRingEntrySize, oc::kRingBase + 5u * oc::kRingEntrySize);
  CHECK(full.size() == 31);
  CHECK(full.front().text == "m0");
  CHECK(full.back().text == "m30");
}

void TestRollbackSnapshotRoundtrip() {
  namespace oc = doa4::online_chat;
  std::map<uint32_t, std::vector<uint8_t>> mem;
  constexpr uint32_t kOpAddr = 0x83601000u;
  constexpr uint32_t kRes0Addr = 0x83601200u;
  constexpr uint32_t kRes1Addr = 0x83601220u;

  auto& state_buf = mem[oc::kChatStateBase];
  state_buf.assign(oc::kChatStateBytes, 0);
  // Populate a ring entry, head/tail, pending flag = 1, pending text, and op ptr
  std::array<uint8_t, oc::kRingBytes> ring{};
  WriteRingEntry(ring, 1, 0xCAFEBABEu, 0, "Kasumi", "nice combo");
  std::memcpy(state_buf.data(), ring.data(), oc::kRingBytes);
  PutBe32(state_buf.data() + (oc::kRingHeadAddr - oc::kChatStateBase), oc::kRingBase + oc::kRingEntrySize);
  PutBe32(state_buf.data() + (oc::kRingTailAddr - oc::kChatStateBase), oc::kRingBase);
  PutBe32(state_buf.data() + (oc::kPendingFlagAddr - oc::kChatStateBase), 1u);
  PutBe32(state_buf.data() + (oc::kVerifyOpPtrAddr - oc::kChatStateBase), kOpAddr);

  auto& op_buf = mem[kOpAddr];
  op_buf.assign(oc::kVerifyOpBytes, 0x5Au);
  PutBe32(op_buf.data() + oc::kVerifyResultOff0, kRes0Addr);
  PutBe32(op_buf.data() + oc::kVerifyResultOff1, kRes1Addr);
  mem[kRes0Addr].assign(oc::kVerifyResultBytes, 0xA1u);
  mem[kRes1Addr].assign(oc::kVerifyResultBytes, 0xB2u);

  const auto read_fn = [&](uint32_t addr, uint8_t* out, uint32_t len) -> bool {
    auto it = mem.find(addr);
    if (it == mem.end() || it->second.size() < len) return false;
    std::memcpy(out, it->second.data(), len);
    return true;
  };
  const auto write_fn = [&](uint32_t addr, const uint8_t* in, uint32_t len) -> bool {
    auto it = mem.find(addr);
    if (it == mem.end() || it->second.size() < len) return false;
    std::memcpy(it->second.data(), in, len);
    return true;
  };

  const oc::ChatRollbackSnapshot snap = oc::CaptureRollbackSnapshot(read_fn);
  CHECK(snap.valid);
  CHECK(snap.has_op && snap.op_addr == kOpAddr);
  CHECK(snap.has_res[0] && snap.res_addr[0] == kRes0Addr);
  CHECK(snap.has_res[1] && snap.res_addr[1] == kRes1Addr);

  // Simulate rollback rewinding all of those buffers to stale zeroes
  std::fill(mem[oc::kChatStateBase].begin(), mem[oc::kChatStateBase].end(), 0u);
  std::fill(mem[kOpAddr].begin(), mem[kOpAddr].end(), 0u);
  std::fill(mem[kRes0Addr].begin(), mem[kRes0Addr].end(), 0u);
  std::fill(mem[kRes1Addr].begin(), mem[kRes1Addr].end(), 0u);

  oc::RestoreRollbackSnapshot(snap, write_fn);

  // Verify exact restoration of ring, pending flag, op, and result buffers
  const uint32_t head = (uint32_t(mem[oc::kChatStateBase][0x1400]) << 24) |
                        (uint32_t(mem[oc::kChatStateBase][0x1401]) << 16) |
                        (uint32_t(mem[oc::kChatStateBase][0x1402]) << 8) |
                        uint32_t(mem[oc::kChatStateBase][0x1403]);
  const uint32_t pending = (uint32_t(mem[oc::kChatStateBase][0x1410]) << 24) |
                           (uint32_t(mem[oc::kChatStateBase][0x1411]) << 16) |
                           (uint32_t(mem[oc::kChatStateBase][0x1412]) << 8) |
                           uint32_t(mem[oc::kChatStateBase][0x1413]);
  CHECK(head == oc::kRingBase + oc::kRingEntrySize);
  CHECK(pending == 1u);
  CHECK(mem[kOpAddr][0] == 0x5Au);
  CHECK(mem[kRes0Addr][0] == 0xA1u);
  CHECK(mem[kRes1Addr][0] == 0xB2u);
  const auto restored_msgs = oc::ReadChatRing(
      std::span<const uint8_t>(mem[oc::kChatStateBase].data(), oc::kRingBytes), head, oc::kRingBase);
  CHECK(restored_msgs.size() == 1 && restored_msgs[0].sender == "Kasumi" &&
        restored_msgs[0].text == "nice combo");
}

void TestKeybindResolutionAndValidation() {
  namespace oc = doa4::online_chat;

  CHECK(oc::ResolveOpenChatKey("", false) == "Return");
  CHECK(oc::ResolveOpenChatKey("", true) == "T");
  CHECK(oc::ResolveOpenChatKey("F2", false) == "F2");
  CHECK(oc::ResolveOpenChatKey("F2", true) == "F2");
  CHECK(oc::ResolveOpenChatKey("none", false).empty());
  CHECK(oc::ResolveOpenChatKey("none", true).empty());

  CHECK(oc::ResolveCloseChatKey("") == "Escape");
  CHECK(oc::ResolveCloseChatKey("Escape") == "Escape");
  CHECK(oc::ResolveCloseChatKey("F2") == "F2");
  CHECK(oc::ResolveCloseChatKey("none").empty());

  CHECK(oc::OpenChatDisplayLabel("", false) == "Return (Auto)");
  CHECK(oc::OpenChatDisplayLabel("", true) == "T (Auto - Keyboard mode)");
  CHECK(oc::OpenChatDisplayLabel("F2", true) == "F2");
  CHECK(oc::OpenChatDisplayLabel("none", false) == "(none)");

  const std::vector<std::pair<std::string, std::string>> globals = {
      {"Open / close this menu", "Escape"},
      {"Fullscreen / windowed", "F11"},
      {"Take a photo", "F12"},
  };

  CHECK(!oc::ValidateOpenChatKey("LMB", "Escape", globals).ok);
  CHECK(!oc::ValidateOpenChatKey("Escape", "Escape", globals).ok);
  CHECK(!oc::ValidateOpenChatKey("F11", "Escape", globals).ok);
  CHECK(!oc::ValidateOpenChatKey("F2", "F2", globals).ok);
  CHECK(oc::ValidateOpenChatKey("Return", "Escape", globals).ok);
  CHECK(oc::ValidateOpenChatKey("T", "Escape", globals).ok);
  CHECK(oc::ValidateOpenChatKey("F2", "Escape", globals).ok);

  CHECK(oc::ValidateCloseChatKey("Escape", "Return").ok);
  CHECK(oc::ValidateCloseChatKey("Tab", "Return").ok);
  CHECK(oc::ValidateCloseChatKey("F2", "Return").ok);
  CHECK(oc::ValidateCloseChatKey("Pause", "Return").ok);
  CHECK(oc::ValidateCloseChatKey("End", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("Return", "T").ok);
  CHECK(!oc::ValidateCloseChatKey("NumpadEnter", "T").ok);
  CHECK(!oc::ValidateCloseChatKey("T", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("A", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("1", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("Space", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("Backspace", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("Left", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("LMB", "Return").ok);
  CHECK(!oc::ValidateCloseChatKey("F2", "F2").ok);

  CHECK(oc::ParseChatPosition("right") == oc::ChatPosition::kRight);
  CHECK(oc::ParseChatPosition("left") == oc::ChatPosition::kLeft);
  CHECK(oc::ParseChatPosition("invalid") == oc::ChatPosition::kLeft);
  CHECK(std::string(oc::ChatPositionValue(oc::ChatPosition::kLeft)) == "left");
  CHECK(std::string(oc::ChatPositionValue(oc::ChatPosition::kRight)) == "right");
}

void TestVisibilityFighterAutoHideAndGrace() {
  namespace oc = doa4::online_chat;
  oc::ChatVisibilityState vis;

  // Fighter in active fight, always_show = false: hidden initially
  oc::VisibilityInputs in;
  in.now_ms = 1000;
  in.in_room = true;
  in.in_lobby_scene = false;
  in.in_active_fight = true;
  in.always_show = false;
  in.typing = false;
  in.latest_message_seq = 1;
  in.has_messages = true;
  auto out = vis.Step(in);
  CHECK(out.eligible);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // Incoming message while fighting does NOT pop up chat
  in.now_ms = 2000;
  in.latest_message_seq = 2;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // Fighter presses Open Chat: pops up immediately at full opacity
  in.now_ms = 3000;
  in.typing = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Fighter closes/sends chat at t=4000 -> enters peek + 150ms release grace
  in.now_ms = 4000;
  in.typing = false;
  in.had_fight_input = true;  // release-key bounce during grace window must NOT hide
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.fighter_peek_active);
  CHECK(out.in_fighter_grace);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Still in grace at +100ms
  in.now_ms = 4100;
  in.had_fight_input = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.in_fighter_grace);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // After grace (+200ms), real fight input triggers 250ms fade-out
  in.now_ms = 4200;
  in.had_fight_input = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(!out.in_fighter_grace);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  in.now_ms = 4325;  // halfway through 250ms fade
  in.had_fight_input = false;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 0.5f, 0.02f);

  in.now_ms = 4450;  // fade complete
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // Fallback hold without fight input: holds 4000ms then fades out
  in.now_ms = 5000;
  in.typing = true;
  vis.Step(in);
  in.now_ms = 5500;
  in.typing = false;
  in.had_fight_input = false;
  out = vis.Step(in);
  CHECK(out.visible && out.fighter_peek_active);
  in.now_ms = 9400;  // 3900ms after close: still visible
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);
  in.now_ms = 9750;  // 4250ms after close (4000 hold + 250 fade): hidden
  out = vis.Step(in);
  CHECK(!out.visible);

  // always_show = true keeps chat at 1.0 even while fighting
  in.now_ms = 10000;
  in.always_show = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);
}

void TestVisibilitySpectatorIdleFadeAndWake() {
  namespace oc = doa4::online_chat;
  oc::ChatVisibilityState vis;

  // Enter non-lobby spectator screen with existing messages -> wakes & fades in over 150ms
  oc::VisibilityInputs in;
  in.now_ms = 1000;
  in.in_room = true;
  in.in_lobby_scene = false;
  in.in_active_fight = false;
  in.always_show = false;
  in.typing = false;
  in.latest_message_seq = 5;
  in.has_messages = true;
  auto out = vis.Step(in);
  CHECK(out.eligible);
  CHECK(out.visible);

  in.now_ms = 1150;  // fade-in complete
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // Still visible at 7900ms after wake (1000 + 7900 = 8900)
  in.now_ms = 8900;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // Halfway through 600ms idle fade-out (1000 + 8000 + 300 = 9300)
  in.now_ms = 9300;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 0.5f, 0.02f);

  // Fully faded at 9600
  in.now_ms = 9600;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // New message (even identical text -> seq increments) wakes chat back up
  in.now_ms = 12000;
  in.latest_message_seq = 6;
  out = vis.Step(in);
  CHECK(out.visible);
  in.now_ms = 12150;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // always_show = true never fades out on idle
  in.always_show = true;
  in.now_ms = 50000;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Leaving the room hides & resets immediately
  in.in_room = false;
  in.now_ms = 51000;
  out = vis.Step(in);
  CHECK(!out.eligible);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);
}

void TestFightPadInputThresholds() {
  namespace oc = doa4::online_chat;
  CHECK(!oc::HasFightPadInput(0, 0, 0, 0, 0, 0, 0));
  CHECK(!oc::HasFightPadInput(0, 30, 30, 8000, -8000, 8000, -8000));
  CHECK(!oc::HasFightPadInput(0x0400, 0, 0, 0, 0, 0, 0));  // Guide / Share / PS touchpad is never fight input
  CHECK(oc::HasFightPadInput(0x0400 | 0x1000, 0, 0, 0, 0, 0, 0));
  CHECK(oc::HasFightPadInput(0x1000, 0, 0, 0, 0, 0, 0));
  CHECK(oc::HasFightPadInput(0, 31, 0, 0, 0, 0, 0));
  CHECK(oc::HasFightPadInput(0, 0, 31, 0, 0, 0, 0));
  CHECK(oc::HasFightPadInput(0, 0, 0, 8001, 0, 0, 0));
  CHECK(oc::HasFightPadInput(0, 0, 0, 0, -8001, 0, 0));
  CHECK(oc::HasFightPadInput(0, 0, 0, 0, 0, 8001, 0));
  CHECK(oc::HasFightPadInput(0, 0, 0, 0, 0, 0, -8001));
}

void TestLayoutClearOfLifebarsAndPrompts() {
  namespace oc = doa4::online_chat;
  struct Case {
    float vx, vy, vw, vh;
  };
  const Case cases[] = {
      {0.0f, 0.0f, 1280.0f, 720.0f},
      {0.0f, 0.0f, 1920.0f, 1080.0f},
      {0.0f, 0.0f, 2560.0f, 1440.0f},
      {440.0f, 0.0f, 2560.0f, 1440.0f},  // 3440x1440 ultrawide letterboxed 16:9
  };
  for (const Case& c : cases) {
    const oc::ChatLayout left = oc::ComputeChatLayout(c.vx, c.vy, c.vw, c.vh, oc::ChatPosition::kLeft);
    const oc::ChatLayout right = oc::ComputeChatLayout(c.vx, c.vy, c.vw, c.vh, oc::ChatPosition::kRight);
    for (const oc::ChatLayout& l : {left, right}) {
      CHECK(l.y >= c.vy + c.vh * 0.45f);            // well below 1v1 & Tag lifebars (top 0..24%)
      CHECK(l.bottom_y <= c.vy + c.vh * 0.83f);     // clear of bottom-center ready-up bar (88%)
      CHECK(l.x >= c.vx);
      CHECK(l.x + l.width <= c.vx + c.vw + 0.01f);
      CHECK(l.font_size >= 18.0f);
    }
    CHECK(left.x + left.width < c.vx + c.vw * 0.50f);
    CHECK(right.x > c.vx + c.vw * 0.50f);

    // 3D Avatar Lobby top-left placement (always top-left regardless of match ChatPosition).
    const oc::ChatLayout lobby_tl = oc::ComputeChatLayout(c.vx, c.vy, c.vw, c.vh, oc::ChatPosition::kRight, true);
    CHECK(lobby_tl.x == left.x);
    CHECK(lobby_tl.y <= c.vy + c.vh * 0.05f);
    CHECK(lobby_tl.bottom_y <= c.vy + c.vh * 0.42f);
  }
}

void TestCharacterSelectAutoHideLobbyTypingAndArrowScroll() {
  namespace oc = doa4::online_chat;

  // 1. Character select (is_fighter = true, in_active_fight = false):
  //    Entering character select or receiving an opponent message must NOT force-open the full chat box;
  //    typing and closing enters peek -> moving cursor (had_fight_input) after 150ms grace auto-hides.
  oc::ChatVisibilityState vis;
  oc::VisibilityInputs in;
  in.now_ms = 500;
  in.in_room = true;
  in.in_lobby_scene = false;
  in.is_fighter = true;
  in.in_active_fight = false;
  in.always_show = false;
  in.typing = false;
  in.has_messages = true;
  in.latest_message_seq = 1;
  auto out = vis.Step(in);
  CHECK(!out.visible);  // entering character select must not force-open full chat box

  in.now_ms = 800;
  in.latest_message_seq = 2;  // opponent types during character select
  out = vis.Step(in);
  CHECK(!out.visible);  // opponent typing must NOT force-open full chat box (toast handles it)

  in.now_ms = 1000;
  in.typing = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Close chat at t=2000 -> enters peek with 150ms release grace
  in.now_ms = 2000;
  in.typing = false;
  in.had_fight_input = true;  // bounce during grace must not hide yet
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.fighter_peek_active);
  CHECK(out.in_fighter_grace);

  // Move cursor on character select after grace (+200ms) -> immediately starts fade-out
  in.now_ms = 2200;
  in.had_fight_input = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(!out.fighter_peek_active);

  in.now_ms = 2450;  // fade-out complete (250ms)
  in.had_fight_input = false;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // 2. 3D Avatar lobby (in_lobby_scene = true):
  //    Shown at top-left by default; pressing Back hides it, Enter opens typing, Back brings it back.
  in.now_ms = 3000;
  in.in_lobby_scene = true;
  in.is_fighter = false;
  in.typing = false;
  in.toggle_back = false;
  out = vis.Step(in);
  CHECK(out.eligible);
  CHECK(out.visible);
  CHECK(out.top_left);
  CHECK(out.pinned_open);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Back button hides custom chatbox in avatar lobby
  in.now_ms = 3100;
  in.toggle_back = true;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // Stays hidden on subsequent ticks
  in.now_ms = 3200;
  in.toggle_back = false;
  out = vis.Step(in);
  CHECK(!out.visible);

  // Pressing Enter opens typing at top-left even while hidden; closing returns to hidden
  in.now_ms = 3300;
  in.typing = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.top_left);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  in.now_ms = 3500;
  in.typing = false;
  out = vis.Step(in);
  CHECK(!out.visible);

  // Pressing Back again restores the top-left lobby chatbox
  in.now_ms = 3600;
  in.toggle_back = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.top_left);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // 2b. Guest Back button masking on online Character/Stage Select and Ready-Up screens (prevents Back acting as Kick/B).
  CHECK(oc::ShouldMaskGuestBackButton(true, false, true, false));          // online char/stage select -> MASK
  CHECK(oc::ShouldMaskGuestBackButton(true, false, false, false, true));   // online ready-up screen -> MASK
  CHECK(oc::ShouldMaskGuestBackButton(true, true, false, false, true));    // ready-up even if lobby frame recent -> MASK
  CHECK(!oc::ShouldMaskGuestBackButton(true, true, false, false));         // 3D avatar lobby -> do not mask
  CHECK(!oc::ShouldMaskGuestBackButton(true, false, true, true));          // active fight -> do not mask
  CHECK(!oc::ShouldMaskGuestBackButton(true, false, true, true, true));    // active fight overrides ready flag -> do not mask
  CHECK(!oc::ShouldMaskGuestBackButton(true, false, false, false));        // spectator -> do not mask
  CHECK(!oc::ShouldMaskGuestBackButton(false, false, true, false));        // offline -> do not mask
  CHECK(!oc::ShouldMaskGuestBackButton(false, false, false, false, true)); // offline ready flag -> do not mask

  // 3. Spectator scroll activity refreshes idle hold so chat doesn't fade while scrolling.
  oc::ChatVisibilityState spec;
  oc::VisibilityInputs sin;
  sin.now_ms = 1000;
  sin.in_room = true;
  sin.in_lobby_scene = false;
  sin.is_fighter = false;
  sin.in_active_fight = false;
  sin.has_messages = true;
  sin.latest_message_seq = 1;
  spec.Step(sin);
  sin.now_ms = 8000;  // 7s later: player presses Up/Down to scroll
  sin.had_scroll_activity = true;
  out = spec.Step(sin);
  CHECK(out.visible);
  sin.had_scroll_activity = false;
  sin.now_ms = 15000;  // 7s after scroll (14s after initial wake): still held visible!
  out = spec.Step(sin);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // 4. KeybindUsesArrow detects Up/Down bindings in CSV keybind strings
  CHECK(oc::KeybindUsesArrow("Up"));
  CHECK(oc::KeybindUsesArrow("Down"));
  CHECK(oc::KeybindUsesArrow("Shift+Up"));
  CHECK(oc::KeybindUsesArrow("W,Shift+Down"));
  CHECK(oc::KeybindUsesArrow("up"));
  CHECK(!oc::KeybindUsesArrow(""));
  CHECK(!oc::KeybindUsesArrow("W,S,A,D"));
  CHECK(!oc::KeybindUsesArrow("Left,Right"));
  CHECK(!oc::KeybindUsesArrow("PageUp,PageDown"));

  // 5. SenderColorPalette assigns distinct, stable colors for up to 8 distinct players in a lobby
  oc::SenderColorPalette pal;
  const char* players[8] = {"Kasumi", "Hayabusa", "Ayane", "Hitomi", "JannLee", "Bass", "Helena", "Tina"};
  oc::RgbColor cols[8];
  for (int i = 0; i < 8; ++i) {
    cols[i] = pal.ColorFor(players[i]);
    // Stable on repeat lookup
    const oc::RgbColor again = pal.ColorFor(players[i]);
    CHECK(again.r == cols[i].r && again.g == cols[i].g && again.b == cols[i].b);
    // Distinct from all earlier players in the room
    for (int j = 0; j < i; ++j) {
      CHECK(!(cols[i].r == cols[j].r && cols[i].g == cols[j].g && cols[i].b == cols[j].b));
    }
  }
  pal.Reset();
  const oc::RgbColor after_reset = pal.ColorFor("Kasumi");
  CHECK(after_reset.r == cols[0].r && after_reset.g == cols[0].g && after_reset.b == cols[0].b);
}

void TestSlurCensorAndBypassDetection() {
  namespace oc = doa4::online_chat;

  // Allowed words: "nigga" variants, normal profanity, normal conversation, and Scunthorpe words.
  const char* allowed[] = {
      "nigga",
      "niggas",
      "niggaz",
      "NIGGA",
      "my nigga gg",
      "shit",
      "fuck",
      "fucking",
      "slut",
      "bitch",
      "damn",
      "ass",
      "gg nice hold!",
      "raccoon",
      "cocoon",
      "tycoon",
      "spice",
      "spicy",
      "suspicious",
      "Pakistan",
      "Pakistani",
      "Japan",
      "Japanese",
      "bigger",
      "trigger",
      "night",
      "knight",
      "chinchilla",
      "of a guy",
      "a big gerbil",
      "classic",
      "button",
      "\xE3\x81\x93\xE3\x82\x93\xE3\x81\xAB\xE3\x81\xA1\xE3\x81\xAF",  // こんにちは
  };
  for (const char* s : allowed) {
    const std::string out = oc::CensorChatText(s);
    if (out != s) {
      std::fprintf(stderr, "FALSE POSITIVE: '%s' -> '%s'\n", s, out.c_str());
    }
    CHECK(out == s);
  }

  // Slurs and evasion attempts must be censored (contain '*').
  const char* censored[] = {
      "nigger",
      "niggers",
      "NIGGER",
      "N1GG3R",
      "n1gger",
      "nigg3r",
      "n!gg3r",
      "ni66er",
      "n.i.g.g.e.r",
      "n-i-g-g-e-r",
      "n_i_g_g_e_r",
      "n i g g e r",
      "niiiiggggeeeerrr",
      "dumbnigger",
      "nigggr",
      "n\xE2\x80\x8B" "igger",                                                // zero-width space U+200B
      "n\xD1\x96gg\xD0\xB5r",                                                 // Cyrillic і + е
      "n\xC3\xAFgg\xC3\xA9r",                                                 // accented ï + é
      "\xEF\xBD\x8E\xEF\xBD\x89\xEF\xBD\x87\xEF\xBD\x87\xEF\xBD\x85\xEF\xBD\x92",  // fullwidth nigger
      "faggot",
      "faggots",
      "f4gg0t",
      "f.a.g.g.o.t",
      "f a g g o t",
      "faaaaggggot",
      "fag",
      "fags",
      "f4g",
      "f a g",
      "f.a.g",
      "dyke",
      "dykes",
      "d y k e",
      "tranny",
      "trannies",
      "kike",
      "k1ke",
      "chink",
      "ch1nk",
      "spic",
      "sp1c",
      "gook",
      "g00k",
      "wetback",
      "beaner",
      "coon",
      "c00n",
      "darkie",
      "jigaboo",
      "porchmonkey",
      "raghead",
      "towelhead",
      "sandnigger",
      "zipperhead",
      "redskin",
      "paki",
      "pakis",
      "wop",
  };
  for (const char* s : censored) {
    const std::string out = oc::CensorChatText(s);
    if (out.find('*') == std::string::npos) {
      std::fprintf(stderr, "MISSED SLUR: '%s' -> '%s'\n", s, out.c_str());
    }
    CHECK(out.find('*') != std::string::npos);
  }

  // Preserves surrounding innocent words intact.
  CHECK(oc::CensorChatText("gg n1gg3r lol") == "gg ****** lol");
  CHECK(oc::CensorChatText("fuck you f4gg0t gg") == "fuck you ****** gg");
  CHECK(oc::PrepareOutgoingMessage("  gg n.i.g.g.e.r  ") == "gg ***********");
}

void TestFightOpponentToastBehavior() {
  namespace oc = doa4::online_chat;
  oc::FightToastState toast;

  std::vector<oc::ChatMessage> ring = {
      {0, 1, "Spectator3", "old lobby msg"},
      {0, 1, "Opponent2", "pre-fight msg"},
  };
  std::vector<std::string> opponents = {"Opponent2"};

  // Entering active fight at t=1000 with existing ring seq=2: pre-fight messages must NOT pop up.
  oc::FightToastInputs in;
  in.now_ms = 1000;
  in.active = true;
  in.message_seq = 2;
  in.messages = &ring;
  in.opponent_names = &opponents;
  auto out = toast.Step(in);
  CHECK(!out.visible);
  CHECK(out.messages.empty());

  // Spectator speaks during fight (seq=3): ignored by opponent toast.
  ring.push_back({0, 1, "Spectator3", "nice combo"});
  in.now_ms = 2000;
  in.message_seq = 3;
  out = toast.Step(in);
  CHECK(!out.visible);
  CHECK(out.messages.empty());

  // Opponent sends message #1 at t=3000 -> toast appears with ONLY opponent's new message.
  ring.push_back({0, 1, "Opponent2", "nice hold"});
  in.now_ms = 3000;
  in.message_seq = 4;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK(out.messages.size() == 1u);
  CHECK(out.messages[0].text == "nice hold");

  // Full opacity after 150ms fade-in.
  in.now_ms = 3150;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // Opponent sends message #2 and #3 at t=6500 (3.5s after msg #1) -> all 3 show, timer resets!
  ring.push_back({0, 1, "Opponent2", "wait"});
  ring.push_back({0, 1, "Opponent2", "rematch?"});
  in.now_ms = 6500;
  in.message_seq = 6;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK(out.messages.size() == 3u);
  CHECK(out.messages[0].text == "nice hold");
  CHECK(out.messages[1].text == "wait");
  CHECK(out.messages[2].text == "rematch?");

  // At t=10800 (4.3s after msg #3, 7.8s after msg #1): still fully visible because timer reset!
  in.now_ms = 10800;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  // At t=11300 (4500ms hold + 300ms into 600ms fade): halfway faded.
  in.now_ms = 11300;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 0.5f, 0.03f);

  // At t=11600 (fade complete): hidden and cleared.
  in.now_ms = 11600;
  out = toast.Step(in);
  CHECK(!out.visible);
  CHECK(out.messages.empty());

  // Sending 5 messages in one burst caps toast to 4 most recent messages.
  for (int i = 1; i <= 5; ++i) {
    ring.push_back({0, 1, "Opponent2", "burst " + std::to_string(i)});
  }
  in.now_ms = 13000;
  in.message_seq = 11;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK(out.messages.size() == 4u);
  CHECK(out.messages[0].text == "burst 2");
  CHECK(out.messages[3].text == "burst 5");

  // Deactivating (e.g. player opens full chat or fight ends) clears toast cleanly.
  in.now_ms = 13200;
  in.active = false;
  out = toast.Step(in);
  CHECK(!out.visible);
  CHECK(out.messages.empty());

  // On character/stage select (allow_all_senders = true), spectator messages ALSO pop up in the toast.
  in.now_ms = 14000;
  in.active = true;
  in.allow_all_senders = true;
  in.message_seq = 11;
  out = toast.Step(in);
  CHECK(!out.visible);

  ring.push_back({0, 1, "Spectator3", "pick random!"});
  in.now_ms = 14500;
  in.message_seq = 12;
  out = toast.Step(in);
  CHECK(out.visible);
  CHECK(out.messages.size() == 1u);
  CHECK(out.messages[0].sender == "Spectator3");
  CHECK(out.messages[0].text == "pick random!");
}

void TestBackDismissAndAlwaysHide() {
  namespace oc = doa4::online_chat;

  // 1. Back button (toggle_back) immediately hides visible passive spectator chat without waiting for fade.
  oc::ChatVisibilityState vis;
  oc::VisibilityInputs in;
  in.now_ms = 1000;
  in.in_room = true;
  in.in_lobby_scene = false;
  in.is_fighter = false;
  in.in_active_fight = false;
  in.has_messages = true;
  in.latest_message_seq = 1;
  vis.Step(in);
  in.now_ms = 1200;
  auto out = vis.Step(in);
  CHECK(out.visible);
  CHECK_NEAR(out.alpha, 1.0f, 0.01f);

  in.now_ms = 1300;
  in.toggle_back = true;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK(!out.pinned_open);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // 2. Pressing Back when hidden opens & pins chat (even during an active fight with fight inputs)
  //    until Back is pressed again to close it.
  in.now_ms = 2000;
  in.is_fighter = true;
  in.in_active_fight = true;
  in.toggle_back = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.pinned_open);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Stays open across long time and fight inputs while pinned.
  in.now_ms = 20000;
  in.toggle_back = false;
  in.had_fight_input = true;
  out = vis.Step(in);
  CHECK(out.visible);
  CHECK(out.pinned_open);
  CHECK_NEAR(out.alpha, 1.0f, 0.001f);

  // Pressing Back again closes it immediately.
  in.now_ms = 20500;
  in.toggle_back = true;
  in.had_fight_input = false;
  out = vis.Step(in);
  CHECK(!out.visible);
  CHECK(!out.pinned_open);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);

  // Subsequent new message for a spectator still wakes chat normally after dismiss.
  in.now_ms = 21000;
  in.is_fighter = false;
  in.in_active_fight = false;
  in.toggle_back = false;
  in.latest_message_seq = 2;
  out = vis.Step(in);
  CHECK(out.visible);

  // 3. Back button (dismiss_now) immediately hides opponent fight toast.
  oc::FightToastState toast;
  std::vector<oc::ChatMessage> ring = {{0, 1, "Opponent2", "hi"}};
  std::vector<std::string> opps = {"Opponent2"};
  oc::FightToastInputs tin;
  tin.now_ms = 1000;
  tin.active = true;
  tin.message_seq = 1;
  tin.messages = &ring;
  tin.opponent_names = &opps;
  toast.Step(tin);

  ring.push_back({0, 1, "Opponent2", "nice!"});
  tin.now_ms = 2000;
  tin.message_seq = 2;
  auto tout = toast.Step(tin);
  CHECK(tout.visible);

  tin.now_ms = 2200;
  tin.dismiss_now = true;
  tout = toast.Step(tin);
  CHECK(!tout.visible);
  CHECK(tout.messages.empty());

  // 4. always_hide suppresses chat completely (even if typing, always_show, or toggle_back is set).
  oc::VisibilityInputs hin;
  hin.now_ms = 5000;
  hin.in_room = true;
  hin.in_lobby_scene = false;
  hin.always_show = true;
  hin.always_hide = true;
  hin.typing = true;
  hin.toggle_back = true;
  hin.has_messages = true;
  hin.latest_message_seq = 3;
  out = vis.Step(hin);
  CHECK(!out.eligible);
  CHECK(!out.visible);
  CHECK_NEAR(out.alpha, 0.0f, 0.001f);
}

void TestOpeningCharSuppressorAndPasteGuard() {
  namespace oc = doa4::online_chat;

  // Printable letter key ('T' in mnk_mode): drops 't' or 'T' once, even across a frame boundary.
  oc::OpeningCharSuppressor sup;
  sup.Arm("T", 1000);
  CHECK(sup.ConsumeChar('t', 1033));    // frame boundary +33ms: caught and dropped once
  CHECK(!sup.ConsumeChar('t', 1040));   // second 't' passes through

  // Shift+T uppercase variant
  sup.Arm("T", 2000);
  CHECK(sup.ConsumeChar('T', 2010));
  CHECK(!sup.ConsumeChar('T', 2015));

  // Fast typing of a different letter right after 'T' must NOT be swallowed
  sup.Arm("T", 3000);
  CHECK(!sup.ConsumeChar('g', 3005));
  CHECK(!sup.ConsumeChar('t', 3010));   // already disarmed after non-matching char

  // Window expiry (250ms): if OS never emitted a kKeyChar, later 't' is NOT dropped
  sup.Arm("T", 4000);
  CHECK(!sup.ConsumeChar('t', 4300));

  // Non-printable keys (Return, F8, Tab) do NOT arm suppression
  sup.Arm("Return", 5000);
  CHECK(!sup.ConsumeChar('g', 5005));
  sup.Arm("F8", 5100);
  CHECK(!sup.ConsumeChar('g', 5105));

  // Punctuation / OEM key drops its single paired layout char, or disarms on another key-down
  sup.Arm("Backtick", 6000);
  CHECK(sup.ConsumeChar('`', 6010));
  CHECK(!sup.ConsumeChar('g', 6012));

  sup.Arm("Semicolon", 7000);
  sup.OnKeyDown("G", false);
  CHECK(!sup.ConsumeChar('g', 7005));

  // Disarm on close clears any pending suppression
  sup.Arm("T", 8000);
  sup.Disarm();
  CHECK(!sup.ConsumeChar('t', 8005));

  // Native chat send readiness requires outgoing message, pending == 0, AND non-null StringVerifyOp*
  CHECK(!oc::CanSubmitNativeChat(false, 0u, 0x82001000u));
  CHECK(!oc::CanSubmitNativeChat(true, 1u, 0x82001000u));
  CHECK(!oc::CanSubmitNativeChat(true, 0u, 0u));
  CHECK(oc::CanSubmitNativeChat(true, 0u, 0x82001000u));

  // Paste clamping: 100 ASCII chars and 80 Japanese chars clamp to exactly 63 UTF-16 units
  const std::string paste_ascii(100, 'a');
  const std::string clamped_ascii = oc::ClampUtf8ToUtf16Units(paste_ascii, oc::kMaxMessageUnits);
  CHECK(clamped_ascii.size() == 63u);
  CHECK(oc::CountUtf16Units(clamped_ascii) == 63u);

  std::string paste_jp;
  for (int i = 0; i < 80; ++i) paste_jp += "\xE3\x81\x82";  // 80 × 'あ' (240 UTF-8 bytes)
  const std::string clamped_jp = oc::ClampUtf8ToUtf16Units(paste_jp, oc::kMaxMessageUnits);
  CHECK(oc::CountUtf16Units(clamped_jp) == 63u);
  CHECK(clamped_jp.size() == 63u * 3u);
}

void TestChatInputOpenFlag() {
  namespace oc = doa4::online_chat;
  CHECK(!oc::IsChatInputOpen());
  oc::SetChatInputOpen(true);
  CHECK(oc::IsChatInputOpen());
  oc::SetChatInputOpen(false);
  CHECK(!oc::IsChatInputOpen());
}

}  // namespace

int main() {
  TestUtf8Utf16RoundtripAndClamping();
  TestRingDecodeOrderWrapAndCorruptGuards();
  TestRollbackSnapshotRoundtrip();
  TestKeybindResolutionAndValidation();
  TestVisibilityFighterAutoHideAndGrace();
  TestVisibilitySpectatorIdleFadeAndWake();
  TestFightPadInputThresholds();
  TestLayoutClearOfLifebarsAndPrompts();
  TestCharacterSelectAutoHideLobbyTypingAndArrowScroll();
  TestOpeningCharSuppressorAndPasteGuard();
  TestSlurCensorAndBypassDetection();
  TestFightOpponentToastBehavior();
  TestBackDismissAndAlwaysHide();
  TestChatInputOpenFlag();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
