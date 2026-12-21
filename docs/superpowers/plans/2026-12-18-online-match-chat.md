# Online Match & Spectator Chat Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Extend DOA4 Online's native lobby chat across character/stage select, active fights, full-screen spectating, and post-match screens—sharing the single native room chat ring—with a DOA4-authentic HUD, fighter auto-hide, spectator idle fade, Online tab options, and rebindable context-sensitive Controls tab keys.

**Architecture:** A pure host-tested module (`doa4_online_chat`) owns UTF-8↔BE UTF-16 encoding, ring decoding, visibility/auto-hide/fade state transitions, keybind resolution/validation, and 16:9 HUD layout. Guest hooks (`rpo_chat_hooks` + `rpo_rollback_runtime`) snapshot DOA4's native chat ring (`0x833FA968`), submit queued messages via `sub_8243D228` on live main-thread frames, and preserve chat/`XStringVerify` state across rollback cuts. A DOA4-styled ImGui overlay (`doa4_chat_overlay`) renders the smoked-glass log and typing bar, using a separate `ChatInputGuardDialog` (`WantsExclusiveInput() == true`) attached only while typing so the SDK blocks controller and keyboard inputs reliably.

**Tech Stack:** C++23 (`clang-cl` on Windows / `clang++-20` on Linux), ReXGlue v0.13 SDK (`rex::ui`, `rex::hid`, `rex::ppc`), Dear ImGui, CMake + Ninja, standalone `clang-cl` host tests (`tests/host/run_*_test.bat` + `tests/host/posix_manifest.txt`).

**Spec:** `docs/superpowers/specs/2026-12-18-online-match-chat-design.md`

## Global Constraints

- **Base & worktree:** Implement on branch `feat/online-match-chat` in `C:\Users\fsop1\doa4\wt-online-chat` (branched from `fork/main` `dbe7c760`).
- **One lobby log:** All reads/writes go through DOA4's native room chat ring (`0x833FA968..0x833FBD67`, 32 entries × `0xA0`, head `0x833FBD68`, tail `0x833FBD6C`, pending flag `0x833FBD78`, `XStringVerify` op ptr `0x833FBE00`) and `sub_8243D228` (`type_and_channel = 0`, 63 UTF-16 code units max). No server or wire protocol changes.
- **Rollback safety:** `src/retail/rpo_rollback_runtime.cpp` must snapshot and restore `0x833FA968..0x833FBE08` (`0x14A0` bytes) plus `*DAT_833FBE00` (`0x50` bytes and its two `0x0E`-byte result buffers at `+0x44`/`+0x48` when mapped) across `LoadRpoCut`, without modifying `src/rollback/rb_list.cpp`. Outgoing `sub_8243D228` calls run only on live main-thread frames (`!rpo_rb_skip`).
- **SDK exclusive input:** `ImGuiHost::HasExclusiveDialog()` updates only on dialog attach/detach (`NotifyDialogsChanged()`). Attach `ChatInputGuardDialog` (`WantsExclusiveInput() == true`) when typing opens and detach it when typing closes; exclude `!chat_typing_` from `DeadOrAlive4App::IsXamDialogOpen()`; call `hid->HoldKeysDownNow()` on chat close.
- **Cross-platform:** Pure modules and overlay code must compile cleanly on Windows and Linux (no unguarded Win32 headers or `_`-prefixed MSVC-only calls); update `tests/host/posix_manifest.txt` in exact lockstep with `tests/host/run_online_chat_test.bat`.
- **DOA4 visual fidelity:** Smoked dark-slate translucent glass, crisp brushed-silver bevel borders, sans-serif TTF font with Japanese glyph merge, golden-yellow (`#FFE84A`) gamertags + crisp white (`#F6F8FC`) text with 1px dark drop shadow, anchored in the 16:9 present viewport's lower-left or lower-right (`51.5%..81.5%` height, `31%` width, `2.2%` side margin).

## Review Focus

1. **Opening key char leakage (`'t'` in `mnk_mode`):** Pressing `T` (or another printable Open Chat key) must open an empty input box without inserting `'t'` into the draft buffer on the opening frame → pinned by `online_chat_host_test` (opening-frame char suppression state) and `ChatOverlayDialog` input callback.
2. **Rollback mid-send / mid-receive (`0x833FA968..0x833FBE08` + `*DAT_833FBE00`):** A rollback cut while a chat message arrived or `XStringVerify` is pending (`DAT_833FBD78 == 1`) must preserve the ring, pointers, pending buffer, and verify-op memory intact → pinned by `online_chat_host_test` rollback snapshot round-trip test.
3. **UTF-8 / UTF-16 63-unit clamping with multi-byte & surrogate pairs:** Japanese CJK (1 UTF-16 unit each) and 4-byte emoji (2 UTF-16 units) must clamp at ≤63 UTF-16 units without emitting an unpaired high surrogate or overflowing the 64-unit buffer → pinned by `online_chat_host_test`.
4. **Ring wraparound, repeated identical text, and corrupt pointers:** 32+ messages wrapping past `0x833FBD68`, duplicate `"gg"` messages from the same player, and out-of-range/unaligned head/tail pointers must never loop infinitely, drop ordering, or fail to wake idle spectators → pinned by `online_chat_host_test`.
5. **Fighter release-key grace window & stick deadzone:** Within `150 ms` of closing chat (and for stick drift `<= 8000` or triggers `<= 30`), fighter chat must stay in its post-close peek state; once a real fight input arrives after `150 ms`, it must immediately start the `250 ms` fade-out → pinned by `online_chat_host_test`.

---

### Task 1: Pure Online Chat Core & Host Unit Tests

**Files:**
- Create: `src/doa4_online_chat.h`
- Create: `src/doa4_online_chat.cpp`
- Create: `tests/host/online_chat_host_test.cpp`
- Create: `tests/host/run_online_chat_test.bat`
- Modify: `tests/host/posix_manifest.txt` (add `online_chat` entry in alphabetical order)

**Interfaces:**
- Consumes: standard C++23 library only (no SDK, no ImGui, no Win32 headers).
- Produces (`namespace doa4::online_chat`):
  - Constants: `kRingBase = 0x833FA968u`, `kRingEnd = 0x833FBD68u`, `kRingBytes = 0x1400u`, `kRingEntrySize = 0xA0u`, `kMaxRingEntries = 32u`, `kChatStateBase = 0x833FA968u`, `kChatStateBytes = 0x14A0u`, `kRingHeadAddr = 0x833FBD68u`, `kRingTailAddr = 0x833FBD6Cu`, `kPendingFlagAddr = 0x833FBD78u`, `kVerifyOpPtrAddr = 0x833FBE00u`, `kVerifyOpBytes = 0x50u`, `kVerifyResultOff0 = 0x44u`, `kVerifyResultOff1 = 0x48u`, `kVerifyResultBytes = 0x0Eu`, `kMaxMessageUnits = 63u`, `kMaxSenderBytes = 15u`, `kSpectatorHoldMs = 8000`, `kFighterPeekHoldMs = 4000`, `kFighterInputGraceMs = 150`, `kFadeInMs = 150`, `kFighterFadeOutMs = 250`, `kIdleFadeOutMs = 600`, `kPadTriggerThreshold = 30`, `kPadStickDeadzone = 8000`.
  - Types & functions:
    - `struct ChatMessage { uint64_t sender_xuid = 0; uint16_t type_and_channel = 0; std::string sender; std::string text; };`
    - `enum class ChatPosition : uint8_t { kLeft = 0, kRight = 1 };`
    - `ChatPosition ParseChatPosition(std::string_view value);` (`"right"` → `kRight`, else `kLeft`)
    - `const char* ChatPositionValue(ChatPosition pos);` (`"left"` / `"right"`)
    - `std::string DecodeBeUtf16ToUtf8(std::span<const uint8_t> bytes, size_t max_units = kMaxMessageUnits);`
    - `size_t CountUtf16Units(std::string_view utf8);`
    - `std::string ClampUtf8ToUtf16Units(std::string_view utf8, size_t max_units = kMaxMessageUnits);`
    - `std::string PrepareOutgoingMessage(std::string_view utf8);` (trims leading/trailing ASCII whitespace/control chars; returns `""` if empty; clamps to `kMaxMessageUnits` UTF-16 code units without splitting UTF-8 sequences or surrogate pairs)
    - `size_t EncodeUtf8ToBeUtf16(std::string_view utf8, uint8_t* out_be_bytes, size_t max_units = kMaxMessageUnits);` (writes big-endian UTF-16 + NUL terminator into `out_be_bytes` of size `(max_units + 1) * 2`; returns code units written excluding NUL)
    - `std::vector<ChatMessage> ReadChatRing(std::span<const uint8_t> ring_bytes, uint32_t head_addr, uint32_t tail_addr);` (returns oldest-to-newest; safe on `head_addr == 0`, `head_addr == tail_addr`, out-of-range, unaligned, or full 32-entry wrap)
    - `struct ChatRollbackSnapshot { bool valid = false; std::array<uint8_t, kChatStateBytes> state{}; uint32_t op_addr = 0; bool has_op = false; std::array<uint8_t, kVerifyOpBytes> op{}; uint32_t res_addr[2] = {0, 0}; bool has_res[2] = {false, false}; std::array<uint8_t, kVerifyResultBytes> res[2]{}; };`
    - `ChatRollbackSnapshot CaptureRollbackSnapshot(const std::function<bool(uint32_t, uint8_t*, uint32_t)>& read_guest);`
    - `void RestoreRollbackSnapshot(const ChatRollbackSnapshot& snap, const std::function<bool(uint32_t, const uint8_t*, uint32_t)>& write_guest);`
    - `bool HasFightPadInput(uint16_t buttons, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly, int16_t rx, int16_t ry);`
    - `std::string ResolveOpenChatKey(std::string_view configured, bool mnk_mode);`
    - `std::string ResolveCloseChatKey(std::string_view configured);`
    - `std::string OpenChatDisplayLabel(std::string_view configured, bool mnk_mode);`
    - `bool IsAllowedCloseChatKey(std::string_view key_name);`
    - `struct KeyValidationResult { bool ok = false; std::string error; };`
    - `using SameKeyFn = std::function<bool(std::string_view, std::string_view)>;`
    - `KeyValidationResult ValidateOpenChatKey(std::string_view key, std::string_view resolved_close_key, std::span<const std::pair<std::string, std::string>> global_hotkeys, const SameKeyFn& same_key = {});`
    - `KeyValidationResult ValidateCloseChatKey(std::string_view key, std::string_view resolved_open_key, const SameKeyFn& same_key = {});`
    - `struct VisibilityInputs { int64_t now_ms = 0; bool in_room = false; bool in_lobby_scene = false; bool in_active_fight = false; bool always_show = false; bool typing = false; uint64_t latest_message_seq = 0; bool has_messages = false; bool had_fight_input = false; };`
    - `struct VisibilityOutput { bool eligible = false; bool visible = false; float alpha = 0.0f; bool fighter_peek_active = false; bool in_fighter_grace = false; };`
    - `class ChatVisibilityState { public: void Reset(); VisibilityOutput Step(const VisibilityInputs& in); };`
    - `struct ChatLayout { float x = 0; float y = 0; float width = 0; float max_height = 0; float bottom_y = 0; float font_size = 0; float header_font_size = 0; float line_height = 0; float pad_x = 0; float pad_y = 0; };`
    - `ChatLayout ComputeChatLayout(float vp_x, float vp_y, float vp_w, float vp_h, ChatPosition pos);`

- [ ] **Step 1: Write the failing host test (`tests/host/online_chat_host_test.cpp`) and runner (`tests/host/run_online_chat_test.bat`)**

  Cover all behaviors + Review Focus items 1–5:
  - `test_utf8_utf16_roundtrip_and_clamping`: ASCII, Japanese UTF-8 (`"こんにちは"`), 4-byte emoji (`"🔥"` = 2 UTF-16 units) at boundary 62+emoji → clamps to 62 units (no unpaired high surrogate), NUL-terminated, `PrepareOutgoingMessage("   \t\r\n  ")` returns `""`, trims outer whitespace.
  - `test_ring_decode_order_wrap_and_corrupt_guards`: empty (`head == 0`, `head == tail`), 3 messages oldest-to-newest, full 32-entry wrap across `0x833FBD68`, duplicate `"gg"` from same sender, out-of-range/unaligned head or tail returns empty without looping.
  - `test_rollback_snapshot_roundtrip`: captures `0x833FA968..0x833FBE08` + `*DAT_833FBE00` (`0x50` B) + two `0x0E`-byte result buffers into a fake guest RAM map, corrupts/rewinds RAM, restores, asserts exact byte equality including `DAT_833FBD78 == 1` and ring entries.
  - `test_keybind_resolution_and_validation`:
    - `ResolveOpenChatKey("", false) == "Return"`, `ResolveOpenChatKey("", true) == "T"`, `ResolveOpenChatKey("F2", true) == "F2"`, `ResolveOpenChatKey("none", false) == ""`.
    - `OpenChatDisplayLabel("", false) == "Return (Auto)"`, `OpenChatDisplayLabel("", true) == "T (Auto — Keyboard mode)"`, `OpenChatDisplayLabel("none", false) == "(none)"`.
    - `ValidateOpenChatKey`: rejects `"LMB"`, rejects `"Escape"` when in `global_hotkeys`, rejects `"F11"` when in `global_hotkeys`, rejects matching `close_key`, accepts `"Return"`, `"T"`, `"F2"`.
    - `ValidateCloseChatKey`: allows `"Escape"`, `"Tab"`, `"F2"`, `"Pause"`, `"End"`; rejects `"Return"`, `"NumpadEnter"`, `"T"`, `"A"`, `"1"`, `"Space"`, `"Backspace"`, `"Left"`, `"LMB"`, and matching `open_key`.
  - `test_visibility_fighter_auto_hide_and_grace`:
    - Fighter with `always_show = false`: hidden by default; incoming message does NOT pop up chat; `typing = true` snaps to `alpha = 1.0`; closing typing enters `fighter_peek_active = true`; within `150 ms` (`in_fighter_grace = true`), `had_fight_input = true` does NOT hide; at `200 ms`, `had_fight_input = true` starts `250 ms` fade-out reaching `0.0` at `450 ms`; without fight input, holds `4000 ms` then fades out; `always_show = true` stays `1.0` continuously.
  - `test_visibility_spectator_idle_fade_and_wake`:
    - Spectator (`in_active_fight = false`, `always_show = false`): wakes on entering non-lobby with `has_messages = true`, fades in over `150 ms`, holds `8000 ms`, fades out over `600 ms` to `0.0`; new message (`latest_message_seq` bump, even for identical text) wakes back to `1.0`; `always_show = true` never fades out; returning to 3D lobby (`in_lobby_scene = true`) or leaving room (`in_room = false`) resets immediately to `visible = false`, `alpha = 0.0`.
  - `test_fight_pad_input_thresholds`: buttons non-zero → true; trigger `30` → false, `31` → true; stick `±8000` → false, `±8001` → true; neutral → false.
  - `test_layout_clear_of_lifebars_and_prompts`: verify at `1280×720`, `1920×1080`, `2560×1440`, and letterboxed `3440×1440` that both `kLeft` and `kRight` panels satisfy: `y >= vp_y + vp_h * 0.50f` (well below `24%` 1v1/Tag lifebars), `bottom_y <= vp_y + vp_h * 0.83f` (above `88%` ready-up bar), `x >= vp_x`, `x + width <= vp_x + vp_w`, and `kLeft` stays left of center while `kRight` stays right of center.

- [ ] **Step 2: Run test to verify it fails before implementation**

  Run: `cmd /c tests\host\run_online_chat_test.bat`
  Expected: BUILD FAILED (`doa4_online_chat.h` / `.cpp` not found).

- [ ] **Step 3: Implement `src/doa4_online_chat.h` and `src/doa4_online_chat.cpp`**

  Implement every interface listed above cleanly with zero SDK/ImGui/Win32 includes.
  - `IsAllowedCloseChatKey`: allowlist of non-text keys matching ReXGlue's `VirtualKeyToString` names (`"Escape"`, `"Tab"`, `"Pause"`, `"CapsLock"`, `"Insert"`, `"Delete"`, `"Home"`, `"End"`, `"PageUp"`, `"PageDown"`, `"F1"`–`"F12"`, `"ScrollLock"`, `"PrintScreen"`).
  - `CaptureRollbackSnapshot` / `RestoreRollbackSnapshot`: use `read_guest` / `write_guest` callbacks (allowing both live guest RAM access with `DOA4_RB_ANNOUNCE` and pure host-test verification with a fake memory map). Read `op_addr = BE32(state[0x1498..0x149B])` (`0x833FBE00 - 0x833FA968 = 0x1498`), and if non-zero, attempt to read `kVerifyOpBytes`, then `res_addr[0] = BE32(op[0x44..0x47])` and `res_addr[1] = BE32(op[0x48..0x4B])`.
  - `ComputeChatLayout`: `width = vp_w * 0.31f`, `max_height = vp_h * 0.30f`, `bottom_y = vp_y + vp_h * 0.815f`, `y = bottom_y - max_height`, `margin_x = vp_w * 0.022f`, `x = (pos == kLeft) ? (vp_x + margin_x) : (vp_x + vp_w - margin_x - width)`, `font_size = std::clamp(vp_h * (16.5f / 720.0f), 13.0f, 44.0f)`, `header_font_size = std::clamp(vp_h * (12.0f / 720.0f), 10.0f, 30.0f)`.

- [ ] **Step 4: Add `online_chat` line to `tests/host/posix_manifest.txt` and run host tests**

  Add in alphabetical order (right before `online_item_block`):
  `online_chat | tests/host/online_chat_host_test.cpp src/doa4_online_chat.cpp | -D_GLIBCXX_ASSERTIONS`

  Run: `cmd /c tests\host\run_online_chat_test.bat`
  Expected: PASS (exit code 0, all assertions green).
  Run: `python -m pytest tests/tools/test_release_tools.py -k posix_manifest` (or `python -m unittest` if pytest unavailable) to verify `posix_manifest.txt` matches `run_online_chat_test.bat`.

- [ ] **Step 5: Commit**

  ```powershell
  git -C C:\Users\fsop1\doa4\wt-online-chat add src/doa4_online_chat.h src/doa4_online_chat.cpp tests/host/online_chat_host_test.cpp tests/host/run_online_chat_test.bat tests/host/posix_manifest.txt
  git -C C:\Users\fsop1\doa4\wt-online-chat commit -m "feat(chat): add pure online chat core, visibility state machine, and host tests"
  ```

---

### Task 2: Native Chat Guest Hooks & Rollback Preservation

**Files:**
- Create: `src/retail/rpo_chat_hooks.h`
- Create: `src/retail/rpo_chat_hooks.cpp`
- Modify: `src/retail/rpo_rollback_runtime.cpp` (preserve chat state + verify-op across `LoadRpoCut`)
- Modify: `src/net/np_session.cpp` (call `doa4::rpo::chat::OnFrame(ctx, base)` inside `if (!rpo_rb_skip)` in `REX_HOOK_RAW(sub_824F4498)`)
- Modify: `CMakeLists.txt` (add `src/doa4_online_chat.cpp` and `src/retail/rpo_chat_hooks.cpp`)

**Interfaces:**
- Consumes: `doa4::online_chat::*` (Task 1), `doa4::rpo::live::InRoom()`, `doa4::rpo::match::ReadNetmatch`, `doa4::rpo::match::FindLocal`, `doa4::rpo::match::LocalIdAt`, `doa4::unlocked_fps::kSceneStateAddr`, `doa4::unlocked_fps::kSceneFight`, `doa4::sdk::IsGuestMapped`.
- Produces (`namespace doa4::rpo::chat`):
  - `struct LiveSnapshot { bool in_room = false; bool in_lobby_scene = false; bool is_fighter = false; bool in_active_fight = false; uint64_t message_seq = 0; std::vector<doa4::online_chat::ChatMessage> messages; };`
  - `LiveSnapshot Snapshot();` (thread-safe copy for UI thread)
  - `bool QueueOutgoingMessage(std::string_view utf8);` (thread-safe; returns false if empty after `PrepareOutgoingMessage` or queue full at 8)
  - `void OnFrame(::PPCContext& ctx, uint8_t* base);` (called on live main guest thread frames only)
  - `doa4::online_chat::ChatRollbackSnapshot CaptureForRollback(const uint8_t* base);`
  - `void RestoreAfterRollback(uint8_t* base, const doa4::online_chat::ChatRollbackSnapshot& snap);`

- [ ] **Step 1: Create `src/retail/rpo_chat_hooks.h` and `src/retail/rpo_chat_hooks.cpp`**

  - Declare externs: `REX_EXTERN(__imp__sub_82430A68);`, `REX_EXTERN(__imp__sub_824B2150);`, `REX_EXTERN(sub_8243D228);` (via `generated/default/dead_or_alive_4_funcs.h` or `REX_EXTERN`).
  - `REX_HOOK_RAW(sub_824B2150)` (`ui_RoomChatLobbyScene`): store current monotonic `g_frame_counter` into `g_last_lobby_frame`, then call `__imp__sub_824B2150(ctx, base)`.
  - `REX_HOOK_RAW(sub_82430A68)` (`chat_OnPkt22_Receive`): call `__imp__sub_82430A68(ctx, base)`, then if `doa4::rpo::live::InRoom()` and `head_addr != 0`, snapshot ring via `ReadChatRing(std::span<const uint8_t>(base + kRingBase, kRingBytes), head_addr, tail_addr)`, increment `message_seq`, and publish under `g_chat_mu`.
  - `OnFrame(PPCContext& ctx, uint8_t* base)`:
    - Increment `g_frame_counter`.
    - Compute `in_room = doa4::rpo::live::InRoom() && head_addr != 0`.
    - If `!in_room`: clear published messages, reset `in_room`/`in_lobby_scene`/`is_fighter`/`in_active_fight`, clear outgoing queue, return.
    - Compute `in_lobby_scene = (frame - g_last_lobby_frame.load()) <= 1`.
    - Read `netmatch` (`0x830C1CB0`) and `local_id` (`LocalIdAt`), set `is_fighter = (v.state == 3 && FindLocal(v, local_id).in_match)` and `in_active_fight = is_fighter && base[doa4::unlocked_fps::kSceneStateAddr] == doa4::unlocked_fps::kSceneFight`.
    - If guest ring became empty (`head_addr == tail_addr`) while our snapshot had messages (room reset), clear messages; if our snapshot is empty while guest ring is non-empty (e.g. joined mid-session), sync snapshot without falsely re-bumping `message_seq` if unchanged.
    - Drain at most 1 queued outgoing message when `Load32(base, kPendingFlagAddr) == 0`:
      - Pop front UTF-8 string, encode via `EncodeUtf8ToBeUtf16` into 128-byte buffer.
      - Save `PPCContext` + `fpscr` (matching `rpo_ready_hooks.cpp` / `rpo_match_hooks.cpp`), allocate 256 bytes of 16-byte-aligned guest stack below `ctx.r1` (`sp = (ctx.r1.u32 - 256u) & ~15u`), write back-chain at `sp`, copy the 128-byte BE UTF-16 string to `sp + 0x40` (with `DOA4_RB_ANNOUNCE`), set `ctx.r1.u64 = sp`, `ctx.r3.u64 = sp + 0x40`, `ctx.r4.u64 = 0`, call `sub_8243D228(ctx, base)`, and restore `ctx` + `fpscr`.
  - `CaptureForRollback(base)` / `RestoreAfterRollback(base, snap)`: delegate to `doa4::online_chat::CaptureRollbackSnapshot` / `RestoreRollbackSnapshot`, checking `doa4::sdk::IsGuestMapped(addr, len, write)` before touching `*DAT_833FBE00` or its result buffers, and calling `DOA4_RB_ANNOUNCE(base + addr, len)` before each write in `RestoreAfterRollback`.

- [ ] **Step 2: Wire rollback preservation in `src/retail/rpo_rollback_runtime.cpp` and live frame tick in `src/net/np_session.cpp`**

  - In `src/retail/rpo_rollback_runtime.cpp` around lines 577–583:
    - Before `LoadRpoCut`: `const auto chat_snap = doa4::rpo::chat::CaptureForRollback(base);`
    - After `lr == doa4::rb::RbLoad::kOk`: `doa4::rpo::chat::RestoreAfterRollback(base, chat_snap);`
  - In `src/net/np_session.cpp` around line 3642 (inside `if (!rpo_rb_skip)`):
    - Call `doa4::rpo::chat::OnFrame(ctx, base);` right after `doa4::rp::OnFrame(base);`.
  - Add `src/doa4_online_chat.cpp` and `src/retail/rpo_chat_hooks.cpp` to `CMakeLists.txt` (alongside `src/retail/rpo_ready_hooks.cpp`).

- [ ] **Step 3: Verify existing host tests still pass and commit**

  Run: `cmd /c tests\host\run_online_chat_test.bat` and `cmd /c tests\host\run_rpo_rollback_test.bat`
  Expected: Both PASS.

  ```powershell
  git -C C:\Users\fsop1\doa4\wt-online-chat add src/retail/rpo_chat_hooks.h src/retail/rpo_chat_hooks.cpp src/retail/rpo_rollback_runtime.cpp src/net/np_session.cpp CMakeLists.txt
  git -C C:\Users\fsop1\doa4\wt-online-chat commit -m "feat(chat): hook native DOA4 lobby chat ring and preserve state across rollbacks"
  ```

---

### Task 3: DOA4-Authentic Chat Overlay, Exclusive Input Guard & Cvars

**Files:**
- Modify: `src/doa4_cvars.cpp` (define 4 chat cvars)
- Create: `src/doa4_chat_overlay.h`
- Create: `src/doa4_chat_overlay.cpp`
- Modify: `CMakeLists.txt` (add `src/doa4_chat_overlay.cpp`)

**Interfaces:**
- Consumes: `doa4::online_chat::*` (Task 1), `doa4::hitboxes::ComputePresentViewport`, `doa4::ui::ImGuiDialog`.
- Produces:
  - Cvars in `src/doa4_cvars.cpp`:
    - `doa4_chat_always_show` (`bool`, `false`)
    - `doa4_chat_position` (`string`, `"left"`)
    - `doa4_chat_open_key` (`string`, `""`)
    - `doa4_chat_close_key` (`string`, `"Escape"`)
  - `void doa4::AddChatFont(ImFontAtlas* atlas);`
  - `class doa4::ChatInputGuardDialog : public doa4::ui::ImGuiDialog` (`WantsExclusiveInput() const override { return true; }`, empty `OnDraw`)
  - `struct doa4::ChatOverlayState { bool visible = false; float alpha = 0.0f; bool typing = false; online_chat::ChatPosition position = online_chat::ChatPosition::kLeft; std::string open_key_label; std::string close_key_label; uint64_t message_seq = 0; std::vector<online_chat::ChatMessage> messages; };`
  - `class doa4::ChatOverlayDialog : public doa4::ui::ImGuiDialog`:
    - Constructor takes `(rex::ui::IUISystem* ui, std::function<ChatOverlayState()> poll, std::function<void(std::string)> on_submit, std::function<void()> on_close)`.
    - `bool WantsExclusiveInput() const override { return false; }`
    - `void BeginTyping();` (clears draft buffer, arms `focus_next_frame_ = true`, sets `drop_opening_char_ = true` so the key that opened chat—e.g. `'t'`—is dropped on the opening frame)
    - `void EndTyping();` (clears draft buffer & focus flags)

- [ ] **Step 1: Add the 4 chat cvars to `src/doa4_cvars.cpp`**

  Define `doa4_chat_always_show` (`false`), `doa4_chat_position` (`"left"`), `doa4_chat_open_key` (`""`), and `doa4_chat_close_key` (`"Escape"`) in category `"DOA4"`.

- [ ] **Step 2: Implement `src/doa4_chat_overlay.h` and `src/doa4_chat_overlay.cpp`**

  - `AddChatFont(ImFontAtlas* atlas)`: load clean geometric sans-serif TTF (`C:\Windows\Fonts\segoeui.ttf`, fallback `arial.ttf` on Windows; `LiberationSans-Regular.ttf` / `DejaVuSans.ttf` on Linux) at `26.0f` px with `OversampleH = 2, OversampleV = 2`, plus merge `C:\Windows\Fonts\msgothic.ttc` with `GetGlyphRangesJapanese()` if present on Windows (and Noto Sans CJK on Linux if present).
  - `ChatOverlayDialog::OnDraw(ImGuiIO& io)`:
    - Poll `ChatOverlayState`; if `!st.visible || st.alpha <= 0.01f`, return.
    - Compute 16:9 viewport via `hitboxes::ComputePresentViewport(io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f, present_letterbox)` and layout via `online_chat::ComputeChatLayout(vp.x, vp.y, vp.width, vp.height, st.position)`.
    - **DOA4 Xbox 360 smoked-glass chrome (drawn via `ImDrawList` inside the window):**
      - Subtle drop shadow (`+2px`, `rgba(0,0,0,0.45 * a)`).
      - Vertical dark midnight-slate glass gradient (`rgba(10, 14, 22, 0.72 * a)` → `rgba(6, 9, 15, 0.80 * a)`).
      - Crisp `1px` outer dark border (`rgba(18, 24, 34, 0.92 * a)`) + `1px` inner brushed-silver bevel highlight (`rgba(210, 224, 242, 0.45 * a)` top/sides, `rgba(120, 136, 158, 0.28 * a)` bottom), `0px` rounding.
      - When `st.typing`: slim metallic dark-steel header strip (`ONLINE CHAT` left-aligned in tracked uppercase silver-white, subtle hint `ENTER SEND · <CLOSE> CLOSE` right-aligned). When passive: thin `2px` cool silver-ice top accent rule only.
    - **Message log (`ImGui::BeginChild("##doa4_chat_log", ...)`):**
      - For each message in `st.messages`, render `Sender:` in DOA4 golden-yellow (`#FFE84A`) followed by wrapped message body in crisp white (`#F6F8FC`), each drawn with a `1px` dark drop shadow (`rgba(0,0,0,0.85 * a)`).
      - Auto-scroll to bottom whenever `st.message_seq` changes or `st.typing` transitions on (allowing manual scroll-up while typing).
      - When `!st.typing`, use `ImGuiWindowFlags_NoInputs` so mouse/focus never catches on the passive log.
    - **Typing input bar (only when `st.typing`):**
      - Thin `1px` brushed-silver divider rule above the recessed dark input row (`rgba(4, 7, 12, 0.88)` with cool silver-blue focus border `rgba(160, 205, 255, 0.75)`).
      - `>` chevron, `ImGui::InputText("##doa4_chat_input", draft_, sizeof(draft_), ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCharFilter, CharFilterCallback, this)` where `CharFilterCallback`:
        - Drops the opening-frame character if `drop_opening_char_` is still armed on the same frame as `BeginTyping()` (Review Focus #1).
        - Enforces the 63 UTF-16 code-unit cap (`CountUtf16Units(draft_) + utf16_units_of(EventChar) <= 63`).
      - Right-aligned `N/63` counter (muted silver, turning warm amber at `>= 55`).
      - On `EnterReturnsTrue`: call `PrepareOutgoingMessage(draft_)`; if non-empty, call `on_submit(msg)`; always clear `draft_` and call `on_close()`.
  - Add `src/doa4_chat_overlay.cpp` to `CMakeLists.txt`.

- [ ] **Step 3: Commit**

  ```powershell
  git -C C:\Users\fsop1\doa4\wt-online-chat add src/doa4_cvars.cpp src/doa4_chat_overlay.h src/doa4_chat_overlay.cpp CMakeLists.txt
  git -C C:\Users\fsop1\doa4\wt-online-chat commit -m "feat(chat): add DOA4-styled chat overlay, exclusive input guard, and cvars"
  ```

---

### Task 4: ESC Menu Settings (Online Tab & Controls Tab)

**Files:**
- Modify: `src/doa4_online_tab.cpp` (add "Online chat" section + update `WidestRow`)
- Modify: `src/doa4_menu.h` (add `Listen::kChatOpenKey`, `Listen::kChatCloseKey`, `DrawOnlineChatSection()`)
- Modify: `src/doa4_menu.cpp` (draw "Online Chat" section in Controls tab, handle listen/validation/save/clear/reset in `OnInputEvent` and `WidestRow`)

**Interfaces:**
- Consumes: `doa4::online_chat::{ParseChatPosition, ChatPositionValue, ResolveOpenChatKey, ResolveCloseChatKey, OpenChatDisplayLabel, ValidateOpenChatKey, ValidateCloseChatKey}`, cvars from Task 3.
- Produces: Live ESC menu UI persisting `doa4_chat_always_show`, `doa4_chat_position`, `doa4_chat_open_key`, and `doa4_chat_close_key` to `dead_or_alive_4.toml`.

- [ ] **Step 1: Add "Online chat" settings to `src/doa4_online_tab.cpp`**

  - Inside `OnlineTab::Draw`, gated by `rpo::live::NameFieldShown(rpo::live::Started())` (same DOA ONLINE gate as Gamertag & delay notes), add `ImGui::SeparatorText("Online chat")`:
    - Checkbox `"Always show online chat"` bound to `doa4_chat_always_show` (writes via `rex::cvar::SetFlagByName` if `in.in_session`, else `save_then_set("doa4_chat_always_show", ..., false)`).
    - Disabled caption: `"Keep lobby chat visible during matches and prevent idle fade while spectating."` (wrapped).
    - `"Chat position"` label + `SameLine()` `RadioButton("Left", pos == kLeft)` + `SameLine()` `RadioButton("Right", pos == kRight)` bound to `doa4_chat_position` (quoted string save via `save_then_set("doa4_chat_position", ..., true)` or in-memory during session).
  - Update `OnlineTab::WidestRow()` inside the same `rpo::live::NameFieldShown(rpo::live::Started())` block to measure the checkbox row and position radio row.

- [ ] **Step 2: Add "Online Chat" keybinds section to Controls tab in `src/doa4_menu.h` and `src/doa4_menu.cpp`**

  - Add `kChatOpenKey, kChatCloseKey` to `enum class Listen` in `src/doa4_menu.h` and declare `void DrawOnlineChatSection();`.
  - In `MenuDialog::DrawControlsTab()` (`src/doa4_menu.cpp`), add `if (ImGui::CollapsingHeader("Online Chat", ImGuiTreeNodeFlags_DefaultOpen)) { DrawOnlineChatSection(); ImGui::Spacing(); } else if (listen_ == Listen::kChatOpenKey || listen_ == Listen::kChatCloseKey) { listen_ = Listen::kNone; }` right before `"Hotkeys"`.
  - In `DrawOnlineChatSection()`:
    - Two-column table (`Action`, `Key`) with `ImGuiItemFlags_NoNav` on listen buttons (matching Free Camera / Hotkeys):
      - Row 1 (`Open chat`): button displays `kHotkeyListenText` when listening else `online_chat::OpenChatDisplayLabel(configured, mnk_mode)`; `SameLine()` `Clear` button sets `"none"` via `SetAndSave("doa4_chat_open_key", "none", true)`.
      - Row 2 (`Close chat`): button displays `kHotkeyListenText` when listening else `(resolved.empty() ? "(none)" : resolved)`; `SameLine()` `"Esc"` shortcut button sets `"Escape"` via `SetAndSave("doa4_chat_close_key", "Escape", true)` (mirroring Free Camera's `"L3+R3"` shortcut since `Escape` cancels listen mode); `SameLine()` `Clear` button sets `"none"`.
    - `"Reset Online Chat keys"` button resets `doa4_chat_open_key` to `""` (Auto) and `doa4_chat_close_key` to `"Escape"`.
    - Wrapped disabled note: `"Press Enter while typing to send (or close if empty). Default Open key switches to T when Keyboard-as-controller is enabled."`
  - In `MenuDialog::OnInputEvent(rex::InputEvent& e)`:
    - Handle `listen_ == Listen::kChatOpenKey`: call `online_chat::ValidateOpenChatKey(name, resolved_close, global_hotkeys, same_key)` → on failure set `status_ = res.error`, on success clear `status_` and `SetAndSave("doa4_chat_open_key", name, true)`.
    - Handle `listen_ == Listen::kChatCloseKey`: call `online_chat::ValidateCloseChatKey(name, resolved_open, same_key)` → on failure set `status_ = res.error`, on success clear `status_` and `SetAndSave("doa4_chat_close_key", name, true)`.
    - On `kButtonDown` while `listen_ == Listen::kChatOpenKey || listen_ == Listen::kChatCloseKey`: cancel listen (`listen_ = Listen::kNone`).

- [ ] **Step 3: Commit**

  ```powershell
  git -C C:\Users\fsop1\doa4\wt-online-chat add src/doa4_online_tab.cpp src/doa4_menu.h src/doa4_menu.cpp
  git -C C:\Users\fsop1\doa4\wt-online-chat commit -m "feat(chat): add Online Chat settings to Online and Controls ESC menu tabs"
  ```

---

### Task 5: App Integration, Key Interception & Full Verification

**Files:**
- Modify: `src/dead_or_alive_4_app.h`

**Interfaces:**
- Consumes: `doa4::AddChatFont`, `doa4::ChatOverlayDialog`, `doa4::ChatInputGuardDialog`, `doa4::rpo::chat::{Snapshot, QueueOutgoingMessage}`, `doa4::online_chat::*`.
- Produces: End-to-end live feature wired into `DeadOrAlive4App` lifecycle, input event chain, and `UiTick()`.

- [ ] **Step 1: Wire font, overlays, exclusive input guard, `IsXamDialogOpen`, focus-loss close, and `UiTick` in `src/dead_or_alive_4_app.h`**

  - Add members to `DeadOrAlive4App`:
    - `ManagedDialog<doa4::ChatOverlayDialog> chat_overlay_;`
    - `ManagedDialog<doa4::ChatInputGuardDialog> chat_input_guard_;`
    - `std::atomic<bool> chat_typing_{false};`
    - `doa4::online_chat::ChatVisibilityState chat_vis_;`
    - `doa4::ChatOverlayState chat_overlay_state_;`
  - In `SetUpUiAndHotkeys()`: call `doa4::AddChatFont(&ui->GetFonts());` right next to `doa4::AddCostumeBadgeFont(&ui->GetFonts());`.
  - In `IsTypingText()`: return `true` immediately when `chat_typing_.load(std::memory_order_acquire)` is set (in addition to `WantTextInput`), so global hotkeys remain blocked even if the player clicks the chat log scrollbar while typing.
  - In `IsXamDialogOpen()`: add `&& !chat_typing_.load(std::memory_order_acquire)` so typing is not treated as a XAM modal.
  - In `OnUIEvent()`: on focus loss (`!ui->IsFocused()`), `kMinimized`, or `kClosing`, call `CloseOnlineChatTyping()`.
  - Add helpers `OpenOnlineChatTyping()` and `CloseOnlineChatTyping()`:
    - `OpenOnlineChatTyping()`: sets `chat_typing_ = true`, ensures `chat_overlay_` is attached (calling `chat_overlay_->BeginTyping()`), attaches `chat_input_guard_` (`WantsExclusiveInput() == true`).
    - `CloseOnlineChatTyping()`: if `!chat_typing_` return; sets `chat_typing_ = false`, calls `chat_overlay_->EndTyping()` if attached, calls `hid->HoldKeysDownNow()` if `HidControl()` is non-null, and resets `chat_input_guard_`.
  - In `OnInputEvent(rex::InputEvent& e)`:
    - **Before** other handlers when `chat_typing_.load(std::memory_order_acquire)`:
      - On `kKeyDown`, resolve `close_key = online_chat::ResolveCloseChatKey(rex::cvar::Query<std::string>("doa4_chat_close_key"))`; if `!close_key.empty() && is_event_key(close_key)`: mark `e.handled = true`, call `CloseOnlineChatTyping()`, return! (Prevents `Escape` from reaching `bind_doa4_menu`.)
    - When `!chat_typing_` and `!typing` and `!menu_open_` and `!setup_open_` and `!IsXamDialogOpen()` and `ui && !ui->IsAnyOverlayVisible()`:
      - On non-repeat `kKeyDown`, check `chat_overlay_state_.eligible` (or `snap.in_room && !snap.in_lobby_scene`): resolve `open_key = online_chat::ResolveOpenChatKey(rex::cvar::Query<std::string>("doa4_chat_open_key"), CachedMnkMode())`; if `!open_key.empty() && is_event_key(open_key)`: mark `e.handled = true`, call `OpenOnlineChatTyping()`, return!
  - In `UiTick()`: call `SyncOnlineChat()`:
    - Fetch `snap = doa4::rpo::chat::Snapshot()`.
    - If `chat_typing_` and (`!snap.in_room || snap.in_lobby_scene || menu_open_ || setup_open_`): call `CloseOnlineChatTyping()`.
    - Determine `had_fight_input`: if `snap.in_active_fight && !chat_typing_ && last_fighter_peek_active_` and `Input()` is available, read `Input()->GetState(0)` and evaluate `online_chat::HasFightPadInput(...)`.
    - Step `chat_vis_.Step(inputs)` with `SteadyNowMs()`, `doa4_chat_always_show`, `chat_typing_`, `snap`, `had_fight_input`.
    - Update `chat_overlay_state_` (messages, `message_seq`, `visible`, `alpha`, `typing`, `position`, open/close key display labels).
    - Attach `chat_overlay_` when `out.visible || chat_typing_`; detach (`chat_overlay_.Reset()`) when `!out.visible && !chat_typing_` (keeping direct GPU presents whenever idle/out-of-room).
  - In `OnStop()`: call `CloseOnlineChatTyping()` and `chat_overlay_.Reset()`.

- [ ] **Step 2: Full Windows build and test suite verification**

  - Run host tests:
    - `cmd /c tests\host\run_online_chat_test.bat`
    - `cmd /c tests\host\run_hotkeys_test.bat`
    - `cmd /c tests\host\run_online_view_test.bat`
    - `cmd /c tests\host\run_rpo_rollback_test.bat`
    - `python -m unittest discover -s tests/tools -p "test_release_tools.py"` (or `pytest tests/tools/test_release_tools.py`)
  - Build the game executable (`cmake --preset win-amd64-rpo-release` or `win-amd64-release` depending on local `REXSDK_DIR` setup, then `cmake --build --preset ...`) and confirm zero compiler/linker errors!

- [ ] **Step 3: Commit**

  ```powershell
  git -C C:\Users\fsop1\doa4\wt-online-chat add src/dead_or_alive_4_app.h
  git -C C:\Users\fsop1\doa4\wt-online-chat commit -m "feat(chat): integrate online match chat overlay, keybinds, and input guard into app"
  ```
