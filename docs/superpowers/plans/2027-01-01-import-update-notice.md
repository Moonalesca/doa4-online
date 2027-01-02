# Start-Up Outdated Import Notice Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Show a local title-screen notice on startup whenever already-imported costumes or stages are out of date, sharing the `PRESS START`–copyright notice box cleanly with `"Update available: <a.b.c>"`.

**Architecture:** A new pure C++ module (`src/doa4_import_notice.h/.cpp`) owns gating (`EnabledAtStart`), outdated-item evaluation (`Evaluate`), accessory manifest converter reading (`ReadAccessoriesConverter`), display-string formatting (`DisplayText`), and the `DOA4_TEST_IMPORT_NOTICE` test seam parser (`ParseTestOverride`). `display::NoticeLayoutFor` gains multi-line vertical fitting and horizontal width fitting so 1-line and 2-line notice boxes never clip `PRESS START` or the copyright line; `overlay_paint::Content` and `NetOverlay` render either or both centered lines inside `##doa4_update_notice`; `dead_or_alive_4_app.h` evaluates outdated imports once after startup swaps (and refreshes if an import finishes on the title screen) while `doa4_cvars.cpp` and `doa4_menu.cpp` expose `doa4_import_update_notice`.

**Tech Stack:** C++23, ImGui (in `NetOverlay` / `MenuDialog`), ReXGlue cvars, standalone host tests (`clang-cl` + POSIX manifest).

**Spec:** `docs/superpowers/specs/2027-01-01-import-update-notice-design.md`

## Global Constraints

- Exact display prefix: `"Re-import available: "` with NO `(Esc -> Extras)` suffix.
- Item labels & grouping: `"DOAX2 swimsuits"` (suppresses separate `"DOAX2 accessories"` when both are outdated), `"DOAX2 accessories"` (only when swimsuits are current/absent and existing `doax2_accessories/manifest.txt` has an older converter), `"DOA2U costumes & stages"` (when both DOA2U items are outdated), `"DOA2U costumes"`, `"DOA2U stages"`, `"DOA3 costumes"`; joined by `", "`.
- Pure C++ in `doa4_import_notice.h/.cpp`, `doa4_display.h/.cpp`, and `doa4_overlay_paint.h` — no Windows headers outside `#ifdef _WIN32`, no MSVC-only calls, registered in `tests/host/posix_manifest.txt`.
- Runs on all platforms (Windows, Linux, macOS; DOA2U/DOA3 gated by `doa2u_import::kWindows`), including under RecompLauncher and dev builds; suppressed on session relaunches, non-lobby/session processes, vanilla mode, or when `doa4_import_update_notice` is false.
- Existing single-line `NoticeLayoutFor(display_h, font_px, pad_x, pad_y)` behavior must remain bit-for-bit identical.

## Review Focus

1. **Missing vs outdated accessories/stages**: absent `doax2_accessories/manifest.txt` or `Section::Stages::kNone` (e.g., player has DOA2U costumes without stages) must NEVER trigger a notice; only existing outdated imports trigger it.
2. **Finished import waiting for restart**: when a re-import already finished (`suits_waiting`, `section.costumes_wait`, `section.stages_wait`, or DOA3 `FindInUse(...).waits`), that source must not be flagged as outdated.
3. **2-line notice height at high DPI / low resolution**: at 480 display units high (720p @ 150% DPI) with 2 lines, the box must shrink proportionally so top and bottom edges stay within `[kNoticeBandTop + kNoticeMargin, kNoticeBandBottom - kNoticeMargin]`, and `FitNoticeScaleForWidth` must prevent horizontal overflow on narrow displays.
4. **Malformed/BOM/CRLF/oversized `doax2_accessories/manifest.txt`**: `ReadAccessoriesConverter` must handle UTF-8 BOM, CRLF, `#` comments, trailing spaces, wrong headers, invalid converter words, and missing/unreadable files cleanly without throwing or false-triggering.
5. **Cross-thread UI safety**: `OnTitleLaunch` posts the computed startup import notice to the UI thread (`PostToUI`) so `import_notice_text_` and `import_notice_shown_` are touched exclusively on the UI thread with no race against `PollUpdateNotice()`.

---

### Task 1: Pure `doa4_import_notice` Module & Host Tests

**Files:**
- Create: `src/doa4_import_notice.h`
- Create: `src/doa4_import_notice.cpp`
- Create: `tests/host/import_notice_host_test.cpp`
- Create: `tests/host/run_import_notice_test.bat`
- Modify: `tests/host/posix_manifest.txt`
- Modify: `CMakeLists.txt`

**Interfaces:**
- Produces (`namespace doa4::import_notice`):
  - `struct Outdated { bool doax2_suits, doax2_accessories, doa2u_costumes, doa2u_stages, doa3_costumes; bool Any() const; bool operator==(const Outdated&) const = default; };`
  - `struct Inputs { bool check_doax2, suits_waiting, check_doa2u_and_doa3, doa2u_costumes_outdated, doa2u_stages_outdated, doa3_costumes_outdated; std::string_view suits_converter, accessories_converter, expected_doax2_converter; };`
  - `bool EnabledAtStart(bool enabled, bool session_relaunch, bool lobby, bool vanilla);`
  - `Outdated Evaluate(const Inputs& in);`
  - `std::string DisplayText(const Outdated& outdated);`
  - `std::string ReadAccessoriesConverter(const std::filesystem::path& user_data);`
  - `std::optional<Outdated> ParseTestOverride(std::string_view value);`

- [ ] **Step 1: Write failing host test `tests/host/import_notice_host_test.cpp` and runner `tests/host/run_import_notice_test.bat`**
  - Cover `EnabledAtStart` (all 4 gates), `Evaluate` (each source individually, waiting suppression, platform flags, empty/matching converter, both suits & accessories outdated), `DisplayText` (all single items, DOAX2 suits+acc dedup, DOA2U costumes+stages grouping, multi-source combinations, exact spec strings without `(Esc -> Extras)`), `ReadAccessoriesConverter` (missing file, valid with BOM/CRLF/comments, wrong header, invalid converter chars, non-2-word converter line, missing converter line), and `ParseTestOverride` (`all`, `none`, comma-separated tokens, whitespace, unknown tokens -> `nullopt`).
  - Print `PASSED: <N> checks, 0 failures` / `FAILED: ...`.

- [ ] **Step 2: Run `run_import_notice_test.bat` to verify RED**
  - Run: `py -3 -I tools/run_host_tests.py --only import_notice`
  - Expected: compile failure (missing `src/doa4_import_notice.h` / `.cpp`).

- [ ] **Step 3: Implement `src/doa4_import_notice.h` and `src/doa4_import_notice.cpp`, register in `CMakeLists.txt` and `tests/host/posix_manifest.txt`**
  - Keep pure C++ (standard headers only, bounded read of 4096 bytes in `ReadAccessoriesConverter`).
  - Add `src/doa4_import_notice.cpp` to `DEADORALIVE4_HOST_SOURCES` in `CMakeLists.txt`.
  - Add `import_notice | tests/host/import_notice_host_test.cpp src/doa4_import_notice.cpp | -D_GLIBCXX_ASSERTIONS` in sorted position in `tests/host/posix_manifest.txt`.

- [ ] **Step 4: Run tests to verify GREEN**
  - Run: `py -3 -I tools/run_host_tests_posix.py --check-names` and `py -3 -I tools/run_host_tests.py --only import_notice`
  - Expected: `equal` and `import_notice: passed <N>`.

- [ ] **Step 5: Commit**
  - Commit `src/doa4_import_notice.*`, `tests/host/import_notice_host_test.cpp`, `tests/host/run_import_notice_test.bat`, `tests/host/posix_manifest.txt`, `CMakeLists.txt`.

---

### Task 2: Multi-Line Title Notice Layout, Paint Gate & `NetOverlay` Rendering

**Files:**
- Modify: `src/doa4_display.h`
- Modify: `src/doa4_display.cpp`
- Modify: `src/doa4_overlay_paint.h`
- Modify: `src/doa4_net_overlay.cpp`
- Test: `tests/host/display_host_test.cpp`
- Test: `tests/host/overlay_paint_host_test.cpp`

**Interfaces:**
- Produces:
  - `display::NoticeLayout`: adds `float line_gap = 0;`
  - `display::NoticeLayout NoticeLayoutFor(float display_h, float font_px, float pad_x, float pad_y, int lines = 1, float item_spacing_y = 0.0f);`
  - `float display::FitNoticeScaleForWidth(float font_scale, float widest_line_at_scale, float pad_x, float max_box_w);`
  - `overlay_paint::Content::import_notice` (`std::string`, `"" = none`)

- [ ] **Step 1: Add failing tests to `tests/host/display_host_test.cpp` and `tests/host/overlay_paint_host_test.cpp`**
  - In `display_host_test.cpp`: test `NoticeLayoutFor(..., 2, 4.0f)` at 1440p (unshrunk, `line_gap = 4.0f * 1.3f`), at 720p and 480p (shrunk proportionally so `2 * font_px * font_scale + line_gap + 2 * pad_y <= room`, centered inside band, ratios preserved), `lines <= 1` matches 1-line layout identically, and `FitNoticeScaleForWidth` (no-op when fits, shrinks cleanly when wider than `max_box_w`, handles zero/tiny inputs).
  - In `overlay_paint_host_test.cpp`: include `import_notice` in `TestEveryField` (clearing/changing `import_notice` triggers `NeedsPaint`).

- [ ] **Step 2: Run tests to verify RED**
  - Run: `py -3 -I tools/run_host_tests.py --only display overlay_paint`
  - Expected: compile failure (`line_gap` / 6-arg `NoticeLayoutFor` / `FitNoticeScaleForWidth` / `import_notice` missing).

- [ ] **Step 3: Implement layout math, paint-gate field, and `NetOverlay::OnDraw` rendering**
  - Update `NoticeLayout` / `NoticeLayoutFor` / `FitNoticeScaleForWidth` in `src/doa4_display.h/.cpp`.
  - Add `std::string import_notice;` to `overlay_paint::Content` in `src/doa4_overlay_paint.h`.
  - Update `src/doa4_net_overlay.cpp`: when `!content.notice.empty() || !content.import_notice.empty()`, compute `lines = (!content.notice.empty() ? 1 : 0) + (!content.import_notice.empty() ? 1 : 0)`, call `NoticeLayoutFor(io.DisplaySize.y, ImGui::GetFontSize(), style.WindowPadding.x, style.WindowPadding.y, lines, style.ItemSpacing.y)`, push `WindowPadding` (and `ItemSpacing` with `layout.line_gap` when `lines > 1`), fit scale horizontally via `FitNoticeScaleForWidth` against `io.DisplaySize.x * 0.94f`, and draw 1 line or 2 horizontally centered lines inside `##doa4_update_notice`.

- [ ] **Step 4: Run tests to verify GREEN**
  - Run: `py -3 -I tools/run_host_tests.py --only display overlay_paint`
  - Expected: both pass with 0 failures.

- [ ] **Step 5: Commit**
  - Commit `src/doa4_display.*`, `src/doa4_overlay_paint.h`, `src/doa4_net_overlay.cpp`, `tests/host/display_host_test.cpp`, `tests/host/overlay_paint_host_test.cpp`.

---

### Task 3: Startup Wiring, Title Lifecycle, Cvar & Esc Menu Toggle

**Files:**
- Modify: `src/doa4_cvars.cpp`
- Modify: `src/doa4_menu.h`
- Modify: `src/doa4_menu.cpp`
- Modify: `src/dead_or_alive_4_app.h`

**Interfaces:**
- Consumes: `doa4_import_notice.h`, `overlay_paint::Content::import_notice`.
- Produces:
  - Cvar `doa4_import_update_notice` (bool, default `true`).
  - `Esc -> Game -> General -> Start-up` checkbox `"Tell me about outdated costumes/stages at start-up"` (always visible, measured by `MenuDialog::WidestRow`).
  - `StartImportNotice()` called from `OnTitleLaunch` (all platforms, outside `#if !defined(__APPLE__)`) after `SetUpSuits` and `CompleteStageSwap`, posting result to UI thread via `PostToUI`.
  - `PollUpdateNotice()` drives `import_notice_shown_` on the same `TitleWatch` lifecycle as `update_notice_shown_`, refreshes if an import completes on the title screen, and `NetOverlayContent()` / `UpdateNetOverlay()` feed `c.import_notice` and keep `net_overlay_` alive while `import_notice_shown_`.

- [ ] **Step 1: Add `doa4_import_update_notice` cvar in `src/doa4_cvars.cpp`**
  - Define right beside `doa4_update_notice`: `REXCVAR_DEFINE_BOOL(doa4_import_update_notice, true, "DOA4", "Tell me about outdated costumes/stages at start-up");`

- [ ] **Step 2: Add checkbox & width measurement in `src/doa4_menu.h` and `src/doa4_menu.cpp`**
  - Add `kImportNoticeLabel = "Tell me about outdated costumes/stages at start-up"`.
  - Include `w.push_back(toggle(kImportNoticeLabel));` in `MenuDialog::WidestRow`.
  - Draw checkbox in `DrawGameTab` under `Start-up` right after `OnlineTab::DrawUpdateNoticeCheckbox`, saving via `SaveThenSet` when offline and `SetFlagByName` in a session, independent of `RecompLauncher`.

- [ ] **Step 3: Wire `StartImportNotice()`, `RefreshImportNotice()`, `PollUpdateNotice()`, `NetOverlayContent()`, and `UpdateNetOverlay()` in `src/dead_or_alive_4_app.h`**
  - Evaluate `DOA4_TEST_IMPORT_NOTICE` override (logged as `TEST SEAM`) or live local state across DOAX2 swimsuits/accessories, DOA2U costumes/stages (`ReadSection`), and DOA3 costumes (`ReimportNote` + `!FindInUse(kSwapGame)`).
  - Post startup state to UI thread via `PostToUI` (guarded by `!net_closing_`).
  - Drive `import_notice_shown_ = !import_notice_text_.empty() && !update_title_ended_ && w.DrawnNow(now);` in `PollUpdateNotice()`, logging show/hide transitions and calling `UpdateNetOverlay()`.
  - If `import_notice_enabled_ && !update_title_ended_` and any import flow completion counter advances (`suits_flow_->restart_needed()`, `doa2u_flow_->results()`, or `doa3_flow_` `kReady`), re-evaluate `RefreshImportNotice()` so the title notice clears/updates immediately.

- [ ] **Step 4: Build full `dead_or_alive_4` Release executable and run test suites**
  - Run CMake configure + build in `out/build/win-amd64-release` with `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-native-renderer-p3` and `REXGLUE_SKIP_CODEGEN=ON`.
  - Run `py -3 -I tools/run_host_tests_posix.py --check-names` and `py -3 -I tools/run_host_tests.py --only import_notice display overlay_paint update_notice suits_import_flow doa2u_import_flow doa3_import_flow online_view -j 4`, plus `tests/tools/test_release_tools.py` if present to verify manifest consistency.

- [ ] **Step 5: Commit**
  - Commit `src/doa4_cvars.cpp`, `src/doa4_menu.h`, `src/doa4_menu.cpp`, `src/dead_or_alive_4_app.h`.

---

### Task 4: Final Code Review & Verification

- [ ] **Step 1: Dispatch a fresh code-review subagent over the full branch diff (`native-renderer..HEAD`)**
- [ ] **Step 2: Address any findings, re-run verification tests & build, and confirm clean `git status`**
