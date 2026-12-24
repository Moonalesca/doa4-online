# Online Match & Spectator Chat Design

**Date:** 2026-12-18
**Base branch:** `fork/main` (`dbe7c760`)
**Feature branch / worktree:** `feat/online-match-chat` (`C:\Users\fsop1\doa4\wt-online-chat`)

## 1. Intent & Why

Dead or Alive 4's native Xbox 360 online lobbies already include a text chat log and text entry, but players can only read and type messages while standing in the 3D avatar lobby (`ui_RoomChatLobbyScene`). The moment players enter character select, fight a match, spectate a match, or reach the post-match screen, chat goes dark and unreachable until they return to the 3D lobby.

This feature extends DOA4 Online's lobby chat across every non-lobby room screen (character select, stage select, active fights, spectating, and post-match) while sharing the **exact same single chat log** with the native 3D lobby screen. Players can talk continuously throughout a lobby session—reacting while spectating, chatting during select/post-match, or firing off a quick message mid-match—with a HUD that looks and feels like an authentic Xbox 360 DOA4 UI element rather than a debug overlay.

## 2. Goals, Non-Goals & Anti-Goals

### Goals
- **One chat log per lobby:** Messages sent in the 3D lobby appear in the match/spectator overlay, and messages sent from the overlay appear in the 3D lobby and on every peer's screen in the room.
- **Chat across all non-lobby room screens:** Active in character/stage select, active matches, full-screen spectating, and post-match screens whenever the player is in a DOA ONLINE room.
- **Unobtrusive fighter default:** Auto-hidden for active fighters during a fight so it never distracts or obscures gameplay. Pressing the Open Chat key pops up the recent log alongside the input bar; once closed/sent, resuming fight inputs immediately auto-hides it again.
- **Idle-fading spectator/menu default:** While spectating or on character select / post-match, the log wakes on new messages or opening chat and smoothly fades out when idle.
- **Online tab options:**
  - **Always show online chat** (checkbox, off by default): keeps the chat log visible continuously—never auto-hiding during fights and never fading out on idle while spectating/selecting.
  - **Chat position** (`Left` / `Right`, default `Left`): places the chat panel on the chosen side of the 16:9 game picture, clear of 1v1 and Tag lifebars, the top-center ping/delay match box, and the bottom-center post-match ready-up bar.
- **Strict input isolation while typing:** While the chat input box is open, no controller buttons/sticks or game keyboard inputs reach the game until chat input closes.
- **Ergonomic, rebindable controls:**
  - Open Chat defaults to **Enter** (`Return`), automatically using **T** when Keyboard-as-controller (`mnk_mode`) is enabled (unless the player explicitly saved a custom bind).
  - Pressing Enter (or the Open Chat key) submits the message; pressing Enter on an empty input closes chat without sending.
  - Close/Cancel Chat defaults to **Esc** (`Escape`), closing chat without opening the ESC menu.
  - Both binds are customizable (and resettable) in the **Controls** tab of the ESC menu.
- **DOA4-authentic visual presentation:** Translucent dark-slate smoked glass, brushed silver-white bevel borders, crisp sans-serif typography (with Japanese glyph support), and DOA4's exact native chat colors (golden-yellow gamertags + white message text with subtle drop shadow) scaled cleanly to the 16:9 game picture.

### Non-Goals
- Adding chat to Private Match 1v1 Netplay (`np_session`, which has no Xbox Live room or chat ring).
- Adding chat to offline modes or replacing DOA4's native 3D lobby chat screen (`ui_RoomChatLobbyScene`).
- Extending message length beyond DOA4's native 63-character UTF-16 limit or modifying the relay/lobby server protocol.
- Voice chat, emotes, muting/moderation UI, or cross-lobby chat.

### Anti-Goals (Failure Conditions)
- **Duplicate/split chat logs** where messages sent mid-match don't appear in the 3D lobby or vice versa.
- **Leaked inputs:** Pressing buttons on a controller or typing letters (`WASD`, `Space`, `J/K/L`, etc.) while chat input is open must never trigger moves, menu selections, or pause the game—and closing chat must not leak the closing key press into the game on the next frame.
- **Esc-menu collision:** Pressing `Esc` while typing must close chat, not pop open the ESC menu; pressing `Esc` when not typing must continue to open the ESC menu normally.
- **Lifebar / HUD overlap:** Chat must never overlap 1v1 or Tag lifebars, round pips, the top-center match box, or the bottom-center ready-up prompt at any resolution, DPI, or letterbox setting.
- **Rollback desync or stutter:** Reading/sending chat must never touch rollback-saved state or stall the fight simulation.

## 3. Constraints

- **Native DOA4 chat ring (`0x833FA968..0x833FBD67`):**
  - Fixed 32-entry ring buffer, `0xA0` bytes per entry (`0x1400` bytes total). Head pointer at `0x833FBD68` (`u32` BE, `0` when uninitialized), tail sentinel at `0x833FBD6C` (`u32` BE).
  - Entry layout: `+0x00 u64 senderXuid`, `+0x08 u32 bubbleTimer`, `+0x0C u16 typeAndChannel`, `+0x0E uint16_t text[64]` (BE UTF-16, max 63 code units + NUL), `+0x8E char senderName[16]` (ASCII/UTF-8, max 15 bytes + NUL).
  - Cleared only on room reset/leave (`sub_8243C240` / `sub_82449A48`); persists across lobby ↔ select ↔ fight ↔ spectate ↔ post-match.
  - `net_FrameStep` (`0x82449EA8`) and `net_RoomFrameTick` (`0x8243C2C8`) run every frame while in a room, dispatching incoming packet `0x16` to `chat_OnPkt22_Receive` (`0x82430A68`) and polling/sending queued chat via `chat_SendQueuedMessage` (`0x82430BE0`).
  - `rpo::match::GameMayTake` (`rpo_match.cpp`) already allows packet type `0x16` unconditionally, and `rp_live.cpp` already completes `XStringVerify` and frees its workspace block.
  - **Rollback safety:** `src/rollback/rb_data_owners.inc` includes `{0x83303D88, 0x83579C28}`, which spans the entire chat ring, head/tail pointers, pending `XStringVerify` flag (`DAT_833FBD78`), pending text buffer (`DAT_833FBD7E`), and `StringVerifyOp*` (`DAT_833FBE00`). Therefore `src/retail/rpo_rollback_runtime.cpp` **must** snapshot and restore the chat block (`0x833FA968..0x833FBE08`, `0x14A0` bytes) plus the heap-allocated `StringVerifyOp` (`*DAT_833FBE00`, `0x50` bytes and its two `0x0E`-byte result buffers at `+0x44`/`+0x48` when mapped) across `LoadRpoCut`—using the exact same `Capture*`/`Restore*` pattern as `CaptureRoomKeepalive` / `RestoreRoomKeepalive` (leaving core `rb_list.cpp` untouched). Outgoing `chat_SubmitMessage` calls are also gated out of rollback resimulation frames.
- **SDK Exclusive Input (`rexglue-sdk` v0.13):**
  - `ImGuiHost::HasExclusiveDialog()` is re-evaluated only inside `NotifyDialogsChanged()` (when dialogs are added or removed), NOT polled when an already-attached dialog mutates a boolean.
  - Therefore, exclusive input blocking **must** be controlled by attaching an exclusive dialog (`WantsExclusiveInput() == true`) when typing starts and detaching it when typing ends.
  - `DeadOrAlive4App::IsXamDialogOpen()` infers a XAM modal from `u->IsExclusiveInputActive() && !menu_open_ && !setup_open_ && !u->IsAnyOverlayVisible()`; it must also exclude `!chat_typing_` so typing isn't misclassified as a XAM dialog.
  - On closing chat input, call `hid->HoldKeysDownNow()` (same as closing `MenuDialog`) so a held closing key (`Return` / `T` / `Escape`) cannot leak into `mnk_mode` on the next frame.
- **Cross-platform:** Must build and work cleanly on both Windows and Linux (font fallback list for both platforms, no Win32-only dependencies in core/overlay code).

## 4. Approaches Considered

### Approach A (Selected): Native Chat Ring Bridge + Dedicated ImGui `ChatOverlay` + Pure State Module
- Hook `chat_OnPkt22_Receive` (`sub_82430A68`) to snapshot the native chat ring and bump a monotonic sequence counter on every incoming/local-echo message; submit typed messages from a small host send queue by calling `chat_SubmitMessage` (`sub_8243D228`) on the main guest thread when `DAT_833fbd78 == 0`.
- Render the log and input bar via a dedicated DOA4-styled ImGui overlay (`doa4_chat_overlay`), using a second lightweight exclusive-input dialog attached only while typing so `ImGuiHost::NotifyDialogsChanged()` reliably blocks/unblocks controller and keyboard inputs.
- Put all state transitions, fade timers, smart `mnk_mode` keybind resolution, UTF-8↔UTF-16 conversion, and layout geometry in a pure host-tested module (`doa4_online_chat`).
- **Trade-offs:** Follows DOA4's native 63-char per-message limit so messages are 100% identical in the 3D lobby and with every peer; zero server changes; rollback-safe; crisp vector/TTF rendering at any resolution/DPI.

### Approach B (Rejected): Native Guest Renderer (`chat_DrawLogLines` `0x824D0418`) + ImGui Input Bar
- Invoke DOA4's own `chat_DrawLogLines` during match/spectate HUD passes and only draw the typing bar in ImGui.
- **Why rejected:** `chat_DrawLogLines` mutates global UI text-clipping state (`0x8309A1F8..0x8309A2B8`, `0x830369E6`), assumes 3D lobby font/virtual-screen state is loaded, cannot smoothly fade or cleanly mirror left/right without colliding with fight HUD, and risks touching guest UI globals near rollback frames.

### Approach C (Rejected): Custom Sideband Carrier Packet (`0xFFB3`) Mirrored into Native Ring
- Transmit longer chat strings over a custom `rpo_carrier` packet and mirror truncated copies into `0x833FA968`.
- **Why rejected:** Splits the wire protocol, breaks visibility for unpatched peers, and causes truncated mismatches between the overlay log and the 3D lobby log.

## 5. Detailed Design

### 5.1 Native Chat Bridge (`src/retail/rpo_chat_hooks.h/.cpp`)

**Guest addresses & functions (DOA4 retail XEX):**
- `0x833FA968`: Chat ring base (`32 × 0xA0` = `0x1400` bytes; end `0x833FBD68`).
- `0x833FBD68`: `u32` BE ring head guest pointer (newest entry; `0` = uninitialized).
- `0x833FBD6C`: `u32` BE ring tail sentinel guest pointer (`head == tail` => empty).
- `0x833FBD78`: `u32` BE pending `XStringVerify` flag (`0` = idle, `1` = send in flight).
- `sub_82430A68` (`chat_OnPkt22_Receive`): Receives both remote type `0x16` packets and local echoes from `chat_SendQueuedMessage`.
- `sub_8243D228` (`chat_SubmitMessage(ushort* utf16_be, uint16_t type_and_channel)`): Queues a message for `XStringVerify` and room broadcast. Pass `type_and_channel = 0` (normal 63-char room chat).
- `sub_824B2150` (`ui_RoomChatLobbyScene`): Runs every frame while the player is on the 3D avatar lobby screen.

**State detection (updated once per guest frame in `OnFrameTop` / `rp::OnFrame`):**
- `in_room`: `rpo::live::InRoom()` AND `DAT_833fbd68 != 0`.
- `in_lobby_scene`: True if `sub_824B2150` ran during the current or previous guest frame (tracked via a monotonic frame counter stamped by a thin `REX_HOOK_RAW(sub_824B2150)` wrapper, avoiding any stale-flag bugs on abrupt transitions).
- `is_fighter`: True when the local player is a participant in an active match: `netmatch` (`0x830C1CB0`) has `state == 3` and `rpo::match::FindLocal(v, local_id).in_match == true`.
- `in_active_fight`: True when `is_fighter` is true AND the fight scene is actively running (i.e., `base[kFightScene] != 0` / `kFightStateByte (0x830ACF85) == 2` or `3` — active round or KO/round-end — rather than character/stage select or post-match).
  - *Builder note:* Verify during implementation whether `base[rpo::match::kFightScene]` (used by `rpo_delay_hooks.cpp:151`) or `kFightStateByte` (`0x830ACF85`) best covers the full fight from intro through KO without triggering on character select or post-match.
- **Overlay active condition:** `in_room && !in_lobby_scene`.

**Reading the ring:**
- Hook `sub_82430A68`: call original first, then if `in_room`, walk backwards from `DAT_833fbd68` to `DAT_833fbd6c` (wrapping across `[0x833FA968, 0x833FBD68)` in `0xA0` steps, capped at 32 entries), decode each entry's `+0x8E` sender name (up to 15 bytes) and `+0x0E` BE UTF-16 message (up to 63 code units) into UTF-8, and publish the snapshot (oldest-to-newest) plus an incremented `uint64_t message_seq` under a mutex.
- Also sync/clear the snapshot in `OnFrameTop` if `!in_room` or if `DAT_833fbd68 == 0` or `DAT_833fbd68 == DAT_833fbd6c` (room left/reset).

- **Sending messages:**
  - UI thread pushes a UTF-8 string (trimmed; non-empty) into a mutex-guarded host send queue (max 8 pending messages).
  - On the main guest frame tick (only on live frames—never during rollback resimulation—when `in_room` and `DAT_833fbd78 == 0`), pop the front message, convert UTF-8 → BE UTF-16 (clamped to 63 UTF-16 code units + NUL), write it onto guest stack scratch below `ctx.r1` (preserving 16-byte alignment and back-chain, saving/restoring `PPCContext` and `fpscr` exactly like `rpo_ready_hooks.cpp` / `rpo_match_hooks.cpp`), and call `sub_8243D228(scratch_ptr, 0)`.
  - `net_RoomFrameTick` → `chat_SendQueuedMessage` picks it up on the same/next frame, completes `XStringVerify`, broadcasts type `0x16` to the entire room, and calls `chat_OnPkt22_Receive` locally so it immediately appears in both the overlay and the 3D lobby log.

**Rollback preservation (`src/retail/rpo_rollback_runtime.cpp`) *(designer call)*:**
- Right before `LoadRpoCut` (next to `CaptureRoomKeepalive`), capture:
  1. `0x833FA968..0x833FBE08` (`0x14A0` bytes: ring entries, head/tail/read pointers, `DAT_833FBD78`, `DAT_833FBD7C`, `DAT_833FBD7E`, `DAT_833FBE00`).
  2. If `DAT_833FBE00` is a valid mapped guest pointer: the `0x50`-byte `StringVerifyOp` block and, if non-null/mapped, the two `0x0E`-byte result buffers referenced at `op + 0x44` and `op + 0x48`.
- Immediately after a successful `LoadRpoCut` (next to `RestoreRoomKeepalive`), restore those bytes so rollback never erases received chat messages, never drops an in-flight `XStringVerify` (`1 -> 0`), and never double-broadcasts an already-sent message (`0 -> 1`).

### 5.2 Visibility, Auto-Hide & Fade State Machine (`src/doa4_online_chat.h/.cpp`)

Pure, host-tested logic (no SDK, no ImGui). Inputs per UI frame: `now_ms`, `in_room`, `in_lobby_scene`, `in_active_fight`, `always_show`, `typing`, `latest_message_seq`, `had_fight_input`.

**Rules:**
1. **Not eligible (`!in_room || in_lobby_scene`):**
   - Force `typing = false`, alpha = `0.0`, overlay hidden.
2. **While `typing == true`:**
   - Chat log + input bar are immediately visible at full opacity (`alpha = 1.0`), even for an active fighter whose chat was previously hidden.
3. **When `always_show == true` (Online tab toggle ON):**
   - Chat log stays visible at full opacity (`alpha = 1.0`) in all non-lobby room states (fights, spectating, character select, post-match). Never auto-hides or fades out on idle.
4. **When `always_show == false` (default) AND `in_active_fight == true` (active fighter in a fight):**
   - **Default state:** Hidden (`alpha = 0.0`). Incoming messages from spectators/opponent do **not** pop up the chat log mid-fight (so fighters aren't distracted).
   - **After closing/sending chat input:** The log stays briefly visible (linger window, e.g. `4000 ms` idle fallback) **until** the fighter enters any fight input (`had_fight_input == true` — any pad button, trigger > threshold, or stick outside deadzone on local pad slot 0, which covers both controller and `mnk_mode`), at which point it immediately begins a quick smooth fade-out (`~250 ms`) back to hidden (`0.0`).
5. **When `always_show == false` (default) AND `in_active_fight == false` (spectating, character/stage select, post-match):**
   - **Wake triggers:** Entering a non-lobby screen with existing messages, receiving a new message (`latest_message_seq` advanced), or closing chat input resets the idle timer and fades in (`~150 ms`) to `alpha = 1.0`.
   - **Idle fade:** After `8000 ms` with no new messages and not typing, smoothly fades out over `~600 ms` to `0.0`.
   - *(Designer call for timing constants: 8 s spectator idle hold, 4 s post-close fighter fallback hold, 150 ms fade-in, 250 ms fighter-input hide fade, 600 ms idle fade-out — all tunable constants in `doa4_online_chat.h`.)*

**Detecting fighter inputs (`had_fight_input`):**
- Polled only when `in_active_fight && !typing && !always_show && fighter_peek_active`.
- Reads local pad 0 via `Input()->GetState(0)` (after exclusive input has been released and `HoldKeysDownNow()` has settled, ignoring the first `~150 ms` grace window right after closing chat so releasing Enter/Esc doesn't count as a fight input). Any non-zero `buttons`, `left_trigger > 30`, `right_trigger > 30`, or `|thumb| > 8000` triggers immediate auto-hide.

### 5.3 Keybinds & Input Blocking

**Two context-sensitive chat keybinds (stored as DOA4 cvars in `dead_or_alive_4.toml`):**
- `doa4_chat_open_key` (string, default `""` = Auto):
  - When `""` (Auto): resolves to **`"T"`** if `mnk_mode` is `true`, and **`"Return"`** if `mnk_mode` is `false`.
  - When explicitly set by the player (e.g. `"Y"`, `"F2"`, `"Return"`): always uses the player's chosen key regardless of `mnk_mode`.
  - Setting to `""` (or Reset) restores Auto behavior. (Clear button sets `"none"` / unbinds.)
- `doa4_chat_close_key` (string, default `"Escape"`):
  - Closes chat input without sending while typing.
  - Because it is only active while typing, `Escape` continues to open/close the ESC menu whenever chat input is closed.

**Validation & conflict rules *(designer call)*:**
- **Mouse buttons (`LMB`/`RMB`/`MMB`)** are refused for both chat binds (keys only, same as Hotkeys and Free Camera).
- **`Open chat` vs `hotkeys::kHotkeys`:** Refuses any key currently held by a global hotkey in `hotkeys::kHotkeys` (same rule as Free Camera in `doa4_menu.cpp`), so a player cannot accidentally shadow the ESC menu (`Escape`), fullscreen (`F11`), photo (`F12`), etc. Neither default (`Return` or `T`) is in `hotkeys::kHotkeys`.
- **`Close chat` key restrictions:** Allows non-text control/function keys (such as `Escape`, `Tab`, `F1`–`F12`, `Insert`, `Delete`, `Home`, `End`, `PageUp`, `PageDown`, `Pause`)—including keys bound in `hotkeys::kHotkeys` (so default `Escape` works)—and **refuses** `Return`/`NumpadEnter` (reserved for submit/empty-close) as well as printable character keys (`A`–`Z`, `0`–`9`, `Space`, punctuation) and editing keys (`Backspace`, arrow keys) so typing is never broken.
- **Distinctness:** `Open chat` and `Close chat` cannot be bound to the same key (rejected with a clear status note).
- **Runtime precedence in `DeadOrAlive4App::OnInputEvent`:**
  1. When chat input is **OPEN**: `Close chat` key is intercepted first (closing chat without firing `bind_doa4_menu` or other global hotkeys); `Return`/`NumpadEnter` submits (or closes if empty); all other keys go solely to `ImGui::InputText` (and global hotkeys are gated by `IsTypingText()`).
  2. When chat input is **CLOSED**: global hotkeys (`hotkeys::kHotkeys`) keep normal precedence; when eligible (`in_room && !in_lobby_scene` and no menu/setup/overlay/XAM dialog open), pressing the resolved `Open chat` key marks `e.handled = true` and opens chat input (preventing `mnk_mode` from seeing the key).

**Why context-sensitive (separate from `hotkeys::kHotkeys`):**
- `hotkeys::kHotkeys` enforces strict global uniqueness across all Hotkeys + Keyboard-as-controller rows. Making chat binds a dedicated section (just like Free Camera's `doa4_freecam_key_binds`) allows `Return` (when not using keyboard-as-controller) and `Escape` (only while typing) to work as defaults without colliding with `bind_doa4_menu` or `keybind_start`.

**Key behavior when `in_room && !in_lobby_scene` (and ESC menu / setup / SDK overlays / XAM dialogs are closed):**
- **When chat input is CLOSED:**
  - Pressing the resolved Open Chat key (`Return`, or `T` when `mnk_mode` is on, or custom bind) on non-repeat `kKeyDown`:
    - Marks the input event `e.handled = true`.
    - Opens chat typing mode, focuses the input box, clears any stale buffer, and attaches `ChatInputGuardDialog` (`WantsExclusiveInput() == true`).
    - All controller buttons/sticks and keyboard-as-controller inputs are immediately blocked from reaching the game.
- **When chat input is OPEN:**
  - `WantsExclusiveInput() == true` blocks all controller and keyboard inputs from reaching the game (`XamInputGetState` sees neutral pad).
  - Global DOA4 hotkeys are suppressed by `IsTypingText()` (`io.WantTextInput == true`), and `OnInputEvent` intercepts the Close Chat key (default `Escape`) **before** `bind_doa4_menu` can fire, closing chat input instead of opening the ESC menu.
  - Pressing **Enter** (`Return` or `NumpadEnter`):
    - If the input contains non-whitespace text: queues the message for `chat_SubmitMessage` (up to 63 UTF-16 code units), clears the input, and closes typing mode.
    - If the input is empty (or whitespace-only): closes typing mode without sending anything.
  - Pressing the **Close Chat key** (default `Escape`): discards the draft text and closes typing mode without sending.
  - On closing typing mode: calls `hid->HoldKeysDownNow()` and detaches `ChatInputGuardDialog` so game input resumes cleanly with no leaked key press.
  - **Safety auto-close:** If the player leaves the room, returns to the 3D lobby, loses window focus, or the ESC menu is opened programmatically (e.g. controller Guide button — wait: Guide button is blocked while typing because `WantsExclusiveInput()` is true, and if the window minimizes/closes, typing auto-closes cleanly).

### 5.4 ESC Menu Integration

1. **Online Tab (`src/doa4_online_tab.cpp`, `src/doa4_online_view.h`):**
   - Add an **"Online chat"** section (shown under DOA ONLINE mode, alongside the existing online settings):
     - Checkbox: **"Always show online chat"** (`doa4_chat_always_show`, default `false`). Help caption: *"Keep lobby chat visible during matches and prevent idle fade while spectating."*
     - Radio buttons on one line: **Chat position:** `Left` / `Right` (`doa4_chat_position`, `"left"` or `"right"`, default `"left"`).
   - Both settings apply immediately in memory (and save to `dead_or_alive_4.toml` when not session-locked, matching `netplay_match_box`'s exact pattern).
   - Include both rows in `OnlineTab::WidestRow()` so menu auto-sizing never clips them.

2. **Controls Tab (`src/doa4_menu.cpp`):**
   - Add a new collapsible section **"Online Chat"** (between Free Camera and Hotkeys, or right after Keyboard, following Free Camera's exact table + listen + Clear + Reset pattern):
     - Table with two rows:
       - **Open chat**: shows `"Return (Auto)"` / `"T (Auto — Keyboard mode)"` when on Auto, or the explicit key name / `"(none)"`. Click to rebind via key listen; **Clear** button unbinds (`"none"`).
       - **Close chat**: shows `"Escape"` (or custom key / `"(none)"`). Click to rebind; **Clear** button unbinds.
     - **Reset Online Chat keys** button: resets Open Chat back to Auto (`""`) and Close Chat back to `"Escape"`.
     - Brief disabled helper note explaining: *"Press Enter while typing to send (or close if empty). Default Open key switches to T when Keyboard-as-controller is enabled."*

### 5.5 DOA4-Authentic Visual Design & Layout (`src/doa4_chat_overlay.h/.cpp`)

To make the chat UI feel native to Dead or Alive 4 (2005/2006 Xbox 360 Team Ninja HUD):

- **Typography (`AddChatFont` in `OnConfigureFonts`):**
  - Load a clean, semi-bold / regular geometric sans-serif system TTF into ImGui's font atlas at startup (same pattern as `AddCostumeBadgeFont` in `doa4_costume_filter_overlay.cpp`):
    - Windows: `segoeui.ttf` / `arial.ttf` (+ `msgothic.ttc` merged for Japanese gamertags & chat messages).
    - Linux: `LiberationSans-Regular.ttf` / `DejaVuSans.ttf` (+ CJK fallback if present).
  - Baked at crisp resolution (e.g. 24–28 px) and scaled proportionally to the 16:9 viewport height (`vp.height * 16.0f / 720.0f` for log lines, clamped nicely for legibility at 720p, 1080p, 1440p, 4K).
- **Color Palette & Chrome (matching DOA4's native lobby chat `0x824D0418` + metallic HUD plates):**
  - **Outer panel:** Translucent dark midnight-slate smoked glass (`rgba(10, 14, 22, 0.72 * alpha)` top → `rgba(6, 9, 15, 0.80 * alpha)` bottom, drawn via `AddRectFilledMultiColor`) with subtle soft drop shadow (`+2px` offset, `rgba(0, 0, 0, 0.45 * alpha)`).
  - **Metallic bevel frame:** Crisp `1px` dark outer edge (`rgba(18, 24, 34, 0.92 * alpha)`) + `1px` inner brushed-silver highlight along the top and side edges (`rgba(210, 224, 242, 0.45 * alpha)` top, `rgba(120, 136, 158, 0.28 * alpha)` bottom), sharp `0–2px` corners (Xbox 360 DOA4 uses sleek crisp rectangles, not bubbly modern rounded cards).
  - **Subtle header accent bar (shown when typing, or very faint 2px silver-ice top rule when passive):** Slim metallic dark-steel strip (`ONLINE CHAT` in small tracked uppercase silver-white + subtle key hint `ENTER SEND · ESC CLOSE` on the right when typing).
  - **Message lines (matching DOA4's `chat_DrawLogLines`):**
    - Every glyph drawn with a crisp `1px` dark drop shadow (`rgba(0, 0, 0, 0.85 * alpha)`) so text remains effortless to read even over bright stages like Kyoto or Savanna.
    - **Sender name + `:`**: DOA4's signature warm golden-yellow (`#FFE84A` / `rgb(255, 232, 74)`).
    - **Message text**: Crisp white (`#F6F8FC` / `rgb(246, 248, 252)`), word-wrapped cleanly inside the panel width.
    - Displays the most recent messages (up to ~7–8 visible wrapped lines, auto-scrolled to the newest message at the bottom; mouse-wheel scrollable while typing).
  - **Input bar (visible ONLY when typing):**
    - Integrated seamlessly at the bottom of the chat panel, separated by a thin `1px` brushed-silver divider rule.
    - Dark recessed field (`rgba(4, 7, 12, 0.88)`) with a subtle cool-blue/silver focus border (`rgba(160, 205, 255, 0.75)`), clean prompt chevron `>`, inline `ImGui::InputText` capped at 63 characters (UTF-16 code units), and a discreet right-aligned character counter (`0/63`, tinting warm amber near the cap).
- **Screen Positioning (guaranteed clear of lifebars & HUD):**
  - Anchored inside the 16:9 game picture returned by `hitboxes::ComputePresentViewport(io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f, present_letterbox)` — matching how `NetOverlay` and `CostumeFilterOverlayDialog` stay aligned on ultrawide and letterboxed displays.
  - **Horizontal placement:**
    - `Left`: `x = vp.x + vp.width * 0.022f`
    - `Right`: `x = vp.x + vp.width * (1.0f - 0.022f) - panel_w`
    - Panel width: `vp.width * 0.31f` (about `396 px` at 1280×720 — roomy enough for readable chat without crossing the screen centerline or colliding with center prompts).
  - **Vertical placement:**
    - Bottom-anchored at `bottom_y = vp.y + vp.height * 0.815f`, growing upward to a maximum height of `vp.height * 0.30f` (top at `~51.5%` of picture height).
    - **Why this band (`51.5% .. 81.5%`):**
      - 1v1 and Tag lifebars, character names, round pips, timer, and top-center ping/delay match box occupy the top `0% .. 24%` of the frame.
      - Combo/counter callouts live around `24% .. 48%`.
      - Post-match ready-up bar sits at bottom-center `88%` (`NetOverlay` line 137), and lobby/select button prompts sit along `86% .. 95%`.
      - Anchoring the chat panel in the lower-left or lower-right `51.5% .. 81.5%` band keeps it completely clear of lifebars, combo counters, and bottom prompts in every mode (1v1, Tag, Character Select, Spectating, Post-Match).

## 6. Architecture & File Map

| File | Responsibility |
|---|---|
| `src/doa4_online_chat.h` / `.cpp` | Pure, host-tested core: chat message struct, UTF-8 ↔ BE UTF-16 conversion (63-unit cap), visibility/auto-hide/fade state machine, smart `mnk_mode` Open/Close key resolution, 16:9 left/right layout geometry. |
| `src/retail/rpo_chat_hooks.h` / `.cpp` | Guest hooks: `sub_82430A68` (`chat_OnPkt22_Receive`) ring snapshot + `message_seq` bump, `sub_824B2150` (`ui_RoomChatLobbyScene`) frame stamp, frame-top room/fight/role polling, and queued `sub_8243D228` (`chat_SubmitMessage`) submission on live main guest frames. |
| `src/retail/rpo_rollback_runtime.cpp` | Snapshot/restore native chat ring + `XStringVerify` state (`0x833FA968..0x833FBE08` + `*DAT_833FBE00` op & result buffers) across `LoadRpoCut`, matching `CaptureRoomKeepalive` / `RestoreRoomKeepalive`. |
| `src/doa4_chat_overlay.h` / `.cpp` | DOA4-styled ImGui overlay (`ChatOverlayDialog`, passive `WantsExclusiveInput() == false`), `ChatInputGuardDialog` (`WantsExclusiveInput() == true`, attached only while typing), and `AddChatFont()`. |
| `src/doa4_cvars.cpp` | Define `doa4_chat_always_show` (bool, `false`), `doa4_chat_position` (string, `"left"`), `doa4_chat_open_key` (string, `""`), `doa4_chat_close_key` (string, `"Escape"`). |
| `src/doa4_online_tab.cpp` | Add "Online chat" section (Always show checkbox + Left/Right radios) and update `WidestRow()`. |
| `src/doa4_menu.h` / `.cpp` | Add "Online Chat" collapsible section in Controls tab with Open/Close keybind listen, Clear, and Reset. |
| `src/dead_or_alive_4_app.h` | Register `AddChatFont()`, wire `ChatOverlayDialog` + `ChatInputGuardDialog` lifecycle, intercept Open/Close chat keys in `OnInputEvent()`, exclude `!chat_typing_` from `IsXamDialogOpen()`, poll pad 0 for fighter input auto-hide, call `hid->HoldKeysDownNow()` on chat close. |
| `CMakeLists.txt` | Register new source files and host unit test target. |
| `tests/host/online_chat_host_test.cpp` | Comprehensive host unit tests for UTF-8↔UTF-16 clamping, ring snapshot ordering/wrap, visibility/auto-hide/fade state machine, `mnk_mode` keybind resolution, and left/right layout bounds across aspect ratios. |

## 7. What's Left to the Builder

- Exact guest fight-scene predicate check (`base[kFightScene]` vs `kFightStateByte` `0x830ACF85` vs `g_fight_MatchStartedFlag`) verified against the live codebase so Character Select, Fight, Spectating, and Post-Match classify cleanly with zero flicker.
- Exact `ImGui::InputText` focus-on-open plumbing (`SetKeyboardFocusHere`, preserving cursor, preventing the opening key character like `'t'` from being typed into the newly focused box on the same frame!).
- Exact `CMakeLists.txt` wiring and host test invocation matching existing `tests/host/*_host_test.cpp` targets.
- Verifying Linux build compatibility (font paths, no Win32 headers in shared files).
