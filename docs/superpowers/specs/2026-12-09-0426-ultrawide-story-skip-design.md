# 0.4.26 Track B Design: Ultrawide (21:9 / 32:9) & Skippable Story Endings

**Date:** 2026-12-09
**Branch:** `0.4.26` (worktree `C:\Users\fsop1\doa4\wt-0426`, following Track A at `e2e5e339`)
**Upstream Reference:** `dwreckgg/doa4-online#33` (`3dc577ff`, originally targeted at `0.4.0`)

## Goal

Bring ultrawide aspect ratio support (**21:9** and **32:9**) and **Skippable Story Endings on First Playthrough** onto `0.4.26`, adapted cleanly to the `0.4.25` SDK (`8677001d`), Track A's collapsible ESC menu, and `0.4.25`'s hitbox overlay.

## Scope

1. **Ultrawide (21:9 and 32:9):**
   - Port the Xenia Rev 1 "21:9 / 32:9 Ultrawide (All-in-One)" patches via `src/doa4_ultrawide.h`, `src/doa4_ultrawide.cpp`, `tools/make_ultrawide_copies.py`, `src/doa4_ultrawide_copies.cpp`, and `tests/tools/test_ultrawide_copies.py`.
   - New host-only cvar `doa4_aspect_ratio` (`"16:9"`, `"21:9"`, `"32:9"`, default `"16:9"`), latched once at startup in `DeadOrAlive4App::SetUpExtras()` for lobby processes; match processes always run `16:9`.
   - When a wide ratio is active, `DeadOrAlive4App::SetUpUltrawide()` patches `kCameraAspect` (`0x822BD124`, `READONLY_DATA`) before guest code runs and turns `present_letterbox` off in memory only (falling back cleanly to `16:9` via `FallBackTo16x9()` if `protect_` fails).
   - Sphere/frustum culling (`sub_8276B9D0`) returns `1` when ultrawide is active (pure rendering visibility check; no simulation/RNG state).
   - 11 ultrawide function copies keep 2D HUD/menus centred at 16:9 proportions while keeping full-width fades/transitions and adapting portraits, mode-3 sprites, reflections/effects, and palettized menu icons.
   - Chain `sub_823C1280` and `sub_823C15E8` from `src/doa4_suits_hooks.cpp` through `doa4::ultrawide::Call_sub_823C1280` / `Call_sub_823C15E8`.
2. **Skippable Story Endings on First Playthrough:**
   - New host-only cvar `doa4_skippable_endings` (`bool`, default `false`), read live in lobby processes (`doa4::story_skip::Active()`).
   - 12th function copy (`sub_824046D8`) clears `ctx.cr6.eq` before `0x82404860` (`beq cr6,0x82404900`) when active.
3. **`0.4.25` / `0.4.26` Adaptations (beyond PR #33):**
   - **SDK header/symbol migration:** Use `<rex/ppc/hook.h>`, `"doa4_sdk.h"`, and `kVectorMaskL` (renamed from `VectorMaskL` in `sdk-041`), and regenerate `src/doa4_ultrawide_copies.cpp` directly from `wt-0426/generated/default`.
   - **Menu integration:** Place `DrawAspectSettings()` inside `DrawVideoSettings()` (under Track A's collapsible `Video` header) and `kSkippableEndingsLabel` inside `DrawIntroSettings()` (under Track A's collapsible `General → Start-up` section); add null check on `host_.extras` for the restart warning; measure new rows in `WidestRow()`.
   - **Hitbox overlay ultrawide compatibility:** Add `hitboxes::ComputePresentViewport(display_w, display_h, game_aspect, letterbox)` in `src/doa4_hitboxes.h/.cpp` returning full display bounds when `!letterbox` and letterboxing when `letterbox`. Update `HitboxOverlayDialog::OnDraw()` to query `present_letterbox` (cached via change callback, matching `doa4_net_overlay.cpp`) so hitboxes/hurtboxes align accurately on 21:9/32:9 monitors instead of being squished into a 16:9 pillarbox.
   - **Host test coverage:** Add `tests/host/ultrawide_host_test.cpp` + `tests/host/run_ultrawide_test.bat` (registered in `tests/host/posix_manifest.txt`), add `ComputePresentViewport` cases to `tests/host/hitboxes_host_test.cpp`, and classify `doa4_aspect_ratio` + `doa4_skippable_endings` in `tests/host/np_handoff_host_test.cpp`.

## Out of Scope

- Ray tracing (deferred by user).
- Release version bump / `CHANGELOG.md` release entry / tagging / pushing (deferred until user tests in-game).
