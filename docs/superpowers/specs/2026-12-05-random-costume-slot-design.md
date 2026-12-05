# Per-Character Random Costume Slot & Fight Again Rematch Re-Roll — Design Spec

**Date:** 2026-12-05
**Target Branch:** `random-costume-slot` (branched off `release-0.4.0` @ `89d9cfc`, shipping together with Project 1 in `0.4.0`)
**Status:** Ready for Approval

---

## 1. Intent & Why

Players who want to choose a specific fighter (rather than rolling a completely random character) currently have no way to get a surprise outfit — especially now that characters can have 20–50+ costumes combining retail outfits, colour branch costumes, DOAX2 swimsuits, and DOA2U imports. Adding a **Random Costume** option at the end of every character's costume list lets a player pick their main fighter, get a fresh random look every match, and keep getting new looks automatically when pressing **Fight Again** in Versus rematches (matching how the Random Character slot works).

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Universal Random Costume slot:** Append one extra `RANDOM` entry at the end of every character's costume list everywhere a costume list appears:
  - All offline modes sharing the main character select screen (`sub_82528190` / `sub_82525200` / `sub_82525848`): Versus (Single & Tag), Time Attack, Survival, Team Battle, Sparring/Training, Watch, etc.
  - All DOA ONLINE room modes (`DOA4_RP=online`): main select (Winner Stays, Tag, Survival, Kumite, Team Battle, Tournament) **and** the in-room quick "Change Character" picker (`sub_8253A8D8` / `sub_8253A160`).
- **Full costume pool:** Roll uniformly across all of that character's real available costumes (`0 .. actual_count - 1`: retail + enabled Extras + local installed colour/DOAX2/DOA2U/library costumes). Never roll the `RANDOM` row itself.
- **Hairstyles rolled randomly (DOA2U + retail DOA4):**
  - On DOA2U outfits with hairstyle parts rows (Kasumi `charId 5`, Lei Fang `charId 12`, or any non-Leon format 2 outfit with `R > 1` rows), select a hairstyle row uniformly at random (`0 .. R - 1`).
  - On retail DOA4 costumes whose `var[c][cos] > 1` represents **hairstyles** (e.g., Kasumi, Lei Fang's Y+held hairstyles, Kokoro, Hitomi, etc. — exact verified XEX table in §5.1), select a hairstyle variant uniformly at random.
- **Accessories/glasses NEVER randomly added:**
  - On DOA2U Leon (`charId 8`, `none, g1, g2, g3`), equip glasses **only** if the rolled costume originally wore them in retail DOA2U (`leo03` → `g1`, `leo04` → `g2`, `leo06` → `g3`); all other Leon outfits (`leo00`, `leo01`, `leo02`, `leo05`, etc.) select `none`. Never roll glasses at random.
  - Even in DOA ONLINE shared select when Host does **not** have DOA2U installed while a Joiner (and/or Spectator) does, Leon's original glasses (`default_row`) are preserved via the client-side opaque `rpo_catalog` blob so Host puts the exact canonical model into Packet 23 for Host, Joiner, and Spectators alike.
  - On retail DOA4 costumes whose `var[c][cos] > 1` represents glasses, hats, masks, or other accessories (not hairstyles), stay on variant `0` (default retail look).
- **Underwear button respected (DOA2U `U > 1`):** Pressing `A` (0), `X` (1), `Y` (2), or `Start` (3) to confirm `RANDOM` carries that underwear choice into the rolled DOA2U costume (`u = button < U ? button : 0`), just like pressing A/X/Y/Start on a normal costume.
- **No spoiler on main select:** Hovering `RANDOM` previews COS. 1 (no flicker, no DOA2U second list). Confirming `RANDOM` in main select locks in `RANDOM` without spoiling the rolled outfit on screen; the actual costume + hairstyle rolls when the match starts (`sub_82523120`).
- **Rematch behavior matching vanilla Random Character:**
  - **Offline Versus (Single & Tag):** Choosing **Fight Again** instead of returning to character select re-rolls a brand new costume + hairstyle (preserving the player's original confirm-button underwear preference), matching Random Character.
  - **DOA ONLINE:** Rolls whenever a player selects `RANDOM` in shared select (Host runs `sub_82523120` on select exit and broadcasts Packet 23) or Mode 3 / in-room quick picker; a staying winner in Winner Stays / Survival / Kumite keeps their rolled outfit until they pick again, matching vanilla Random Character online.
- **Shipped together with Project 1 in `0.4.0`:** Zero `d4ro` Go server or `kProto = 2` wire changes; dev/test `kBuildId` bumped `"m1-dev3"` → `"m1-dev4"` so dev builds never mix with pre-Project-2 dev builds, while release `0.4.0` ships both projects together.

### Non-Goals
- Auto-re-rolling a staying winner's costume between consecutive DOA ONLINE room matches without re-entering character select.
- Changing how the **Random Character** (`?`) grid cell itself picks characters (other than ensuring its costume roll excludes the extra `RANDOM` row).
- Adding a UI filter to include/exclude individual costumes from the random pool.
- Changing direct-netplay `0.3.8` legacy match processes (`session == true`).

### Anti-Goals (Failure Conditions)
- Random Character ever rolling the extra `RANDOM` row index and reading past `var[c]` or `list[c]`.
- Leon getting random sunglasses on outfits that didn't wear them in DOA2U, or losing his original glasses on `leo03`/`leo04`/`leo06` (including when Joiner has DOA2U and Host does not).
- A DOA ONLINE shared-select cursor desync or `MatchCustomSync` split across Host, Joiner, and Spectators.
- Out-of-bounds reads of `var[c][actual_count]` or `list[c]` when hovering or confirming `RANDOM`.
- Characters with `255` real costumes overflowing `uint8_t` count to `0` when adding `+1`.

---

## 3. Approaches Considered

### Approach A (Selected): Native `+1` Count Row + `0xFE` Committed Sentinel
Raise each character's selectable costume count (`kCountCopy[p][c]` in main select and `picker + kCountOffset` in the in-room quick picker) by `+1` so `RANDOM` sits at `index == actual_count` (clamping `actual_count <= 254` so `actual_count + 1 <= 255` fits in `uint8_t`).
- **Pros:** DOA4's native D-pad wrap, 20/5 repeat timing, 15-row scroll window (`select_window::First`/`End`), and DOA ONLINE shared-select lockstep all work automatically with zero custom cursor math. Committing sentinel `0xFE` into `0x831030BC` (with pressed confirm button `0..3` in `0x8310321C`) integrates directly into `sub_82523120`, giving automatic offline Versus Fight Again re-rolls and clean Host-side Packet 23 generation in DOA ONLINE shared select.
- **Trade-off:** Every reader of `kCountCopy` (Random Character's costume roll, duplicate-costume checks, `CheckRowsAtDrawer`) must use `actual_count = count - 1` so none treats the `RANDOM` row as a real costume.

### Approach B (Rejected): Sideband Virtual Row (Unchanged `kCountCopy`)
Leave `kCountCopy` at `actual_count` and intercept Up/Down inputs in both `sub_82525200` and `sub_825399A8` to track a virtual `on_random` cursor state per player.
- **Why rejected:** Duplicates DOA4's repeat/wrap input state machine and 15-row scroll window math across two separate pickers, risking subtle cursor-wrap desyncs in DOA ONLINE shared select.

---

## 4. Constraints

- **Server & Wire Protocol:** Zero changes to `d4ro` Go server or `rpo_wire` (`kProto = 2`, `CATALOG_SET` type 21, `MEMBER_CATALOG` type 53 unchanged). Only the client-side opaque catalog payload (`rpo_catalog`) packs `default_row` (4 bits) inside each entry's existing `flags_and_kind` byte (no extra bytes on the wire!) and dev `kBuildId` bumps `"m1-dev3"` → `"m1-dev4"`.
- **Single-byte tables:** `kCountCopy[p][c]` and `0x831030BC[slot]` are `uint8_t`. Real costumes are bounded to `actual_count <= 254` (`0..253`), reserving index `actual_count` (`<= 254`) as the live cursor index for `RANDOM`, `0xFE` (`254`) as the committed sentinel in `0x831030BC`, and `0xFF` (`255`) untouched as DOA4's existing empty/OOB marker.
- **Guest memory preservation:** `0x831030BC` (`costume`) and `0x8310321C` (`variant`) MUST retain `0xFE` and `underwear_button` after `sub_82523120` returns, so repeated offline **Fight Again** calls (`sub_824043D0` → `sub_8253E440` → `sub_82523120`) re-roll fresh costumes indefinitely without mutating saved selection state.
- **Testability:** All rolling, variant selection, Leon original-glasses lookup, retail hairstyle classification, catalog `default_row` encoding, and duplicate-avoidance logic must live in pure standard-library C++ (no `rex/` headers) covered by Windows and POSIX host tests.
- **No regressions to `test_code_copies.py` / `test_doa2u_copies.py`:** `doa4_select_drawer.cpp`'s `CopyOf_sub_82528190` must keep its 3-marker-line contract intact (all `"RANDOM"` drawing happens inside `DrawRow` / `Begin`, not by modifying extra lines of the generated copy).

---

## 5. Detailed Design

### 5.1 Pure Rolling & Variant Policy Module (`src/doa4_random_costume_slot.h/.cpp`)

Define pure helpers (no `rex/` headers):

1. **Constants & Count Conversion:**
   - `kMaxRealCostumes = 254` (`0..253` real costumes; `254` = `0xFE` committed sentinel; `255` = `0xFF` empty/OOB).
   - `kRandomCostumeSentinel = 0xFE`.
   - `ListCountWithRandom(uint32_t actual_count)`: returns `0` if `actual_count == 0`, else `std::min(actual_count, 254u) + 1u` (`<= 255`).
   - `ActualCountFromList(uint32_t list_count)`: returns `list_count > 1 ? list_count - 1 : list_count` (`0` → `0`, `1` → `1`, `N+1` → `N`).
   - `IsRandomCursor(uint32_t costume, uint32_t list_count)`: `list_count >= 2 && costume == list_count - 1`.

2. **DOA2U Parts Metadata Registry (`PartsPolicy`) & Client Catalog `default_row`:**
   - For each installed format 2 outfit `(character, first_model)` with `U > 1 || R > 1`, compute:
     - `enum class PartsKind : uint8_t { kHairstyle, kAccessory };`
     - `uint8_t default_row = 0;` (`0..15`, always `< rows`)
     - `uint8_t rows = 1;`
     - `uint8_t underwear = 1;`
   - **Classification rule (from `doa4_library.h` `Outfit`):**
     - If `character == library::kLeon` (`8`): `kind = kAccessory`. Scan `outfit.parts` for a `PartRef::Kind::kPart` row whose `part.files.tpr` filename starts with `outfit.label + "-"` (e.g., `leo03` matches `leo03-ed.tpr` → row index of `g1`; `leo04` matches `leo04-ed.tpr` → row index of `g2`; `leo06` matches `leo06-ed.tpr` → row index of `g3`). If found, `default_row` = that row index; else `default_row` = index of the `kNone` row (`0`).
     - For any other character with `R > 1` (Kasumi `5`, Lei Fang `12`, or future format 2 hairstyle outfits): `kind = kHairstyle`, `default_row = 0`.
   - **Client-side `rpo::catalog` `default_row` packing (zero `d4ro` server changes):**
     - Add `uint8_t default_row = 0;` to `rpo::catalog::Entry` (`src/retail/rpo_catalog.h`).
     - In `rpo_catalog.cpp` `Encode`/`Decode`, pack `default_row` (`0..15`, validated `< rows`) into the upper 4 bits of the existing `kind` byte (`uint8_t byte = uint8_t(kind) | (default_row << 4)`), keeping `kCatalogVersion = 1` (or bump to `2` if preferred — note `kind` is only `0..2`, bits `2..3` stay `0` and validated `0`, `default_row < rows` validated on decode, zero extra wire bytes, and `d4ro` treats catalog bytes as opaque). *Builder call: bump `kCatalogVersion` to `2` or validate `bits 2..3 == 0 && (byte >> 4) < rows` cleanly so malformed inputs are rejected either way — bumping `kCatalogVersion = 2` is cleanest since dev `kBuildId` already bumps to `"m1-dev4"` and `0.4.0` ships both together.*
     - Consequence: When Host runs `sub_82523120` for a DOA2U Joiner's `RANDOM` pick on Leon, **even if Host has zero DOA2U files**, Host reads `entry.default_row` directly from Joiner's `MemberCatalogCopy`, computes `variant = entry.default_row * U + u`, and writes the exact canonical `leo03+g1` / `leo04+g2` / `leo06+g3` model into Packet 23 (`room+254..261`). Both Joiner AND any DOA2U Spectator render Leon's original glasses, while non-DOA2U Host/Spectators render COS 1 fill-in!

3. **Retail DOA4 Hairstyle Classification Table (`RetailHairstyleVariants(uint8_t character, uint8_t costume, uint8_t var_count)`):**
   - **Builder recon requirement (Task 1):** Inspect the live retail XEX `kVarTable` / `kListTable` / `kCostumeRecords` (`tests/host/doa4_test_image.h` + `xex/DOA4/default.xex`) for all 25 characters to enumerate EVERY retail `(character, costume)` where `var[c][cos] > 1`, and classify each as:
     - **Hairstyle variants** (characters/costumes whose extra variants are hairstyles — e.g., Kasumi, Lei Fang's Y+held hairstyles, Kokoro, Hitomi, etc.): return the hairstyle variant indices to roll uniformly from.
     - **Accessory/glasses/hat/mask/underwear-only retail variants** (e.g., Leon, Tina, Zack, Bayman, etc.): return `{0}` (stay on variant `0`, never randomly add accessories).

4. **Unified Roll Function (`RollRandomCostumeAndVariant`):**
   - Inputs:
     - `character` (`0..24`)
     - `actual_count` (`1..254`, number of real costumes for the slot's owner)
     - `underwear_button` (`0..3` from pressed A/X/Y/Start)
     - `avoid_costume` (`std::optional<uint8_t>` — mirror-match duplicate avoidance when `actual_count > 1`)
     - `lookup_policy(costume)` → returns `{is_doa2u, PartsPolicy}` (for local OR remote owner's costume) and `retail_var_count`
     - `draw31()` → uniform 31-bit RNG draw
   - Steps:
     1. Roll `costume = UniformBelow(actual_count, draw31)`.
     2. If `avoid_costume && *avoid_costume == costume && actual_count > 1`: bump `costume = (costume + 1) % actual_count` (deterministic, zero extra RNG draw).
     3. Determine `variant`:
        - If DOA2U outfit (`U > 1 || R > 1`):
          - `u = (underwear_button < U) ? underwear_button : 0`
          - If `R > 1 && kind == kHairstyle`: `row = UniformBelow(R, draw31)`
          - Else: `row = (default_row < R) ? default_row : 0` (equips original glasses on `leo03`/`leo04`/`leo06` and `none` on other Leon outfits)
          - `variant = row * U + u`
        - Else if retail costume (`costume < retail_max[character]`):
          - Query `RetailHairstyleVariants(character, costume, retail_var_count)`.
          - If hairstyle count `> 1`: `variant = hairstyles[UniformBelow(hairstyles.size(), draw31)]`.
          - Else: `variant = 0`.
        - Else (colour slot, DOAX2 swimsuit, format 1 library costume):
          - `variant = 0`.
   - Returns `{costume, variant}`.

### 5.2 Where `+1` Count Is Applied & Where `actual_count` Is Preserved

1. **Main Character Select (`kCountCopy` in `src/doa4_suits_hooks.cpp`):**
   - Applied at BOTH writers of `kCountCopy` (`sub_82525E80` and `sub_82523C18`) across BOTH offline mode (`WriteCountRow`) and DOA ONLINE rooms (`WriteRoomRow` / `WriteFixedGridRow`), skipping only legacy `0.3.8` direct-netplay sessions (`session == true`).
   - For every character `c` with `actual > 0`, store `ListCountWithRandom(actual)` (`min(actual, 254) + 1`) into `kCountCopy[slot][c]`.
   - **Call-site guards (every reader of `kCountCopy` expecting real costumes):**
     - `sub_825211D0` (`kDrawReturn` costume shuffle bag for Random Character): use `ActualCountFromList` so Random Character rolls strictly over `0 .. actual - 1`.
     - `CheckRowsAtDrawer`: compare against `ListCountWithRandom(...)` so debug trace doesn't false-alarm.
     - Audit every other reader of `kCountCopy` (`0x83102B00`) in `recomp.19.cpp` during Task 1 recon so zero readers mistake index `actual` for a real costume.
2. **In-Room Quick Picker (`sub_82539538` / `sub_8253A590` in `src/doa4_suits_hooks.cpp` & `src/doa4_quick_picker.{h,cpp}`):**
   - `FinalizeEnterCostumeStep` writes `ListCountWithRandom(actual_count)` into `picker + kCountOffset`.
   - `InitialCostume`: only considers real costumes `0 .. actual_count - 1` when restoring `prev_saved_cos` / bumping duplicates (never starts the cursor on `RANDOM` accidentally).
   - `sub_8253A590` (quick picker's Random Character button): continues rolling strictly over `0 .. actual_count - 1`.

### 5.3 Hover, Confirm, Match Start, and Fight Again Flows

1. **Main Select — Hovering `RANDOM`:**
   - `sub_82525200` (DOA2U hook in `src/doa4_doa2u_hooks.cpp`): when cursor `costume == list_count - 1` (`IsRandomCursor`), `DimsForPlayer` returns `std::nullopt`, so pressing A/X/Y/Start NEVER opens a DOA2U second list and passes straight to vanilla's confirm call (`sub_82525848`).
   - `sub_82526B78` at `kPreviewLookup` (`0x82526D90`): when `IsRandomCursor(costume, list_count)`, substitute `costume = 0, variant = 0` so the 3D fighter preview cleanly shows COS. 1 with zero OOB table reads.

2. **Main Select — Confirming `RANDOM` (`sub_82525848`):**
   - Detect `IsRandomCursor(cursor_costume, kCountCopy[player][character])`.
   - Decode `underwear_button` (`0..3`) from the confirm call's `lr` / `r5` (`A=0, X=1, Y=2, Start=3`; Lei Fang Y+held `r5` values `4..9` map to `2`).
   - **Standard & DOA ONLINE Shared Select path** (all offline modes + Winner Stays + Tag):
     - Temporarily set `select_struct[112 + character] = 0` before calling `__imp__sub_82525848(ctx, base)` (avoiding any OOB `var[char][actual_count]` read and keeping the post-confirm box preview on COS. 1 with no spoiler).
     - After `__imp__sub_82525848`:
       - Restore `select_struct[112 + character] = uint8_t(list_count - 1)`.
       - Write `base[0x831030BC + team * 15 + slot_idx] = kRandomCostumeSentinel` (`0xFE`).
       - Write `base[0x8310321C + team * 15 + slot_idx] = uint8_t(underwear_button)`.
   - **DOA ONLINE Mode 3 path** (`sub_82525848` Mode 3 commit → `sub_82437F48`, used by Survival, Kumite, Team Battle, Tournament):
     - Roll `{rolled_costume, rolled_variant}` immediately via `RollRandomCostumeAndVariant` (using `HostDraw31` and local room catalog).
     - Temporarily set `select_struct[112 + character] = rolled_costume` and `ctx.r5 = rolled_variant`, call `__imp__sub_82525848`, then restore `select_struct[112 + character] = uint8_t(list_count - 1)`.

3. **Match Start & Offline Versus Fight Again Rematch (`sub_82523120` hook in `src/doa4_suits_hooks.cpp`):**
   - Runs in **both** offline mode (all modes + Fight Again via `sub_824043D0` / `sub_8253E440` → `sub_82523120`) AND DOA ONLINE shared select (where **Host** runs `sub_8253E440(0)` → `sub_82523120` and broadcasts Packet 23 `room+254..261` to Joiners & Spectators; `MatchCustomSync` stays strictly gated on `gate::InRoom()`).
   - Before calling `__imp__sub_82523120(ctx, base)`:
     - Read team slot counts (`team 0`, `team 1`) from the game's committed slot counters (same byte array `sub_82523120` reads at `recomp.19.cpp:31023-31027`).
     - First pass: collect non-`0xFE` committed `(char, costume)` per slot (so mirror-match avoidance knows what the other player locked in).
     - Second pass (in deterministic `(team, idx)` order): for each slot where `base[0x831030BC + slot] == 0xFE`:
       - Record `{slot, saved_button = base[0x8310321C + slot]}` for restoration after `__imp__sub_82523120`.
       - Determine `actual_count` and `lookup_policy`:
         - Offline: from local `kCountCopy` (`ActualCountFromList`) + local DOA2U `PartsPolicy` registry + live `var[c]`.
         - DOA ONLINE shared select (Host): from the slot owner's catalog (`SharedSelectSlotOwner` → `local_cat` or `MemberCatalogCopy`, falling back to `RetailMax`) + `PartsPolicy` / `entry.default_row`!
       - Determine RNG source:
         - DOA ONLINE shared select (Host): `gate::HostDraw31`.
         - Offline: `gate::HostDraw31` (or DOA4's gameplay MT `sub_82334D50(kMainMt)` — *Builder note: verify offline Fight Again advances RNG cleanly every rematch without repeating!*).
       - Call `RollRandomCostumeAndVariant(...)` → `{rolled_costume, rolled_variant}`.
       - Temporarily write `base[0x831030BC + slot] = rolled_costume` and `base[0x8310321C + slot] = rolled_variant`, and record `(char, rolled_costume)` for mirror-match avoidance on subsequent slots.
   - Call `__imp__sub_82523120(ctx, base)` — all downstream code (output arrays, `sub_82526B78` at `lr == 0x825231DC`, Project 1's `ResolveRemoteCostume`, Host Packet 23 `tls_shared_owner_models`, and `MatchNeedsCustomSync`) executes on genuine `(rolled_costume, rolled_variant)`.
   - Immediately after `__imp__sub_82523120` returns: restore `base[0x831030BC + slot] = 0xFE` and `base[0x8310321C + slot] = saved_button` for every saved slot.
   - **Offline Versus Fight Again (Single & Tag):** Verify in Task 1 that `sub_824043D0` (`.9.cpp:67189`) and `sub_8253E440(1)` (`.20.cpp:18164`) BOTH re-enter `sub_82523120` on Fight Again (Single and Tag!) with `0x831030BC` intact, so every Fight Again automatically rolls a brand new costume + hairstyle per `0xFE` slot (including independently for each Tag partner!).
   - **Clearing on new select:** When returning to character select, DOA4 naturally overwrites `0x831030BC` and `0x8310321C` when new characters/costumes are committed.

4. **In-Room Quick Picker (`sub_825399A8` / `sub_82539DF0` / `sub_8253A160`):**
   - `sub_825399A8`: while cursor is on `RANDOM` (`costume == list_count - 1`), `cursor_dims = nullptr` (no DOA2U second list opens); Left/Right wraps smoothly across `COS. 1 .. COS. N .. RANDOM`; pressing A/X/Y/Start records `underwear_button` and proceeds to `sub_82539DF0`.
   - `sub_82539DF0`: if `IsRandomCursor(costume, list_count)` (and `!is_random` character), roll `{rolled_costume, rolled_variant}` via `RollRandomCostumeAndVariant` (using `HostDraw31`, avoiding the opponent's active costume via `IsQuickPickerDuplicateCostume` if `actual_count > 1`), write `rolled_costume` to `picker + kCostumeOffset` and `rolled_variant` to `picker + kVariantOffset`, and let `__imp__sub_82539DF0` commit cleanly into the Mode 3 room roster.

### 5.4 Rendering the `"RANDOM"` Row

1. **Main Character Select (`doa4_select_drawer.cpp` & `doa4_suits_labels.{h,cpp}`):**
   - **My call (subject to visual verification):** Render the `RANDOM` row (`costume == count - 1` when `!window.list`) using the existing blank button plate (`record 204`, preserving the exact 103×32 button silhouette, highlight scale `1.0`/`0.8`, and highlight alpha `255`/`127`) overlaid with centered `"RANDOM"` text via `sub_823BB568` (or a composed sheet-6 `"RANDOM"` cell if `sub_823BB568` has any z-order/alpha mismatch inside `sub_82528190`).
   - `CopyOf_sub_82528190` keeps its exact 3 marker lines (`Begin`, loop end, `DrawRow`), preserving `test_code_copies.py`.
   - Ensure `InstallSelectWindow` runs unconditionally for lobby processes (even with zero custom costumes installed) so vanilla offline/online players also get the `"RANDOM"` row label cleanly.

2. **In-Room Quick Picker (`sub_8253A160`):**
   - When `!g_qp_state.doa2u.open && IsRandomCursor(costume, count)`, call `DrawQuickPickerText(ctx, base, picker, "RANDOM")` to render `< RANDOM >` centered between `<` and `>`.

### 5.5 Edge Cases & Dev Build Bump
- **Dev build ID bump:** Bump `src/retail/rpo_config.h` dev `kBuildId` from `"m1-dev3"` to `"m1-dev4"` (and update `tools/rp_pair.py`, `tools/rpo_probe.py`, and tests referencing `"m1-dev3"`), keeping `CMakeLists.txt` `DOA4_NETPLAY_VERSION` at `"0.4.0"` and `kProto = 2` unchanged.
- **Save-locked characters offline:** `kCountCopy[slot][c]` holds the player's unlocked count `U_c` (+ installed custom costumes). Raising by `+1` appends `RANDOM` after unlocked costumes; rolling `0 .. U_c - 1` never leaks locked offline costumes.
- **Single-costume character (`actual_count == 1`):** `ListCountWithRandom(1) == 2` (`COS. 1` + `RANDOM`); picking `RANDOM` safely rolls `0` (COS. 1) + hairstyle if applicable.
- **Random Character (`?`) interaction:** Random Character's costume roll (`sub_825211D0` at `kDrawReturn`, `sub_82523638`, `sub_8253A590`) uses `ActualCountFromList` so it strictly rolls real costumes `0 .. actual_count - 1` and never lands on the `RANDOM` row.

---

## 6. Verification Plan

1. **Host Tests (Windows + POSIX manifest):**
   - Pure unit tests for `ListCountWithRandom`, `ActualCountFromList`, `IsRandomCursor`, `254`-costume saturation cap, `rpo_catalog` `default_row` round-trip & bounds validation, and `RollRandomCostumeAndVariant`:
     - Uniform distribution across `0 .. actual_count - 1` (never rolling `actual_count` / `0xFE`).
     - Kasumi & Lei Fang DOA2U hairstyles rolled uniformly across `0 .. R - 1`.
     - Leon DOA2U: `leo03` → `g1`, `leo04` → `g2`, `leo06` → `g3`; `leo00`/`leo01`/`leo02`/`leo05` → `none` across 1000+ draws, including when a non-DOA2U Host rolls from Joiner's `rpo::catalog::Catalog`.
     - Retail DOA4 hairstyle costumes roll across verified hairstyle variants; retail glasses/hat/accessory costumes stay on variant `0`.
     - DOA2U underwear respects confirm button `0..3` clamped to `0` when `button >= U`.
     - Mirror-match `avoid_costume` bumps deterministically without extra RNG draw when `actual_count > 1`, stays `0` when `actual_count == 1`.
   - Extend `rpo_catalog_host_test.cpp`, `quick_picker_host_test.cpp`, `select_window_host_test.cpp`, `rpo_costume_gate_host_test.cpp`, `doa2u_select_host_test.cpp`, and `random_costume_host_test.cpp`.
   - Full `run_host_tests.py` (all 144 runners against `sdk-r040`), `go -C server test -count=1 ./...`, and all 440 Python tests (`test_code_copies.py`, `test_doa2u_copies.py`, `test_release_tools.py`).
2. **Live Verification:**
   - **Offline Versus (Single & Tag):** Visually verify `"RANDOM"` row at the end of the costume list (both short list and >15-costume scrolling list), hover shows COS. 1 cleanly, confirm locks in without spoiler, fight loads a rolled costume + hairstyle (Kasumi/Lei Fang) or original glasses only on `leo03`/`leo04`/`leo06` (Leon), and choosing **Fight Again** rolls a NEW costume across multiple consecutive rematches!
   - **DOA ONLINE Pair Verification (`rp_pair.py` + `rp_fight_hash.txt`):**
     - Mixed Single (Winner Stays) & Tag: Holder picks `RANDOM` on Kasumi and Leon vs non-DOA2U Host (verifying Leon `leo03`/`leo04`/`leo06` glasses preserved via catalog `default_row` and 100% matching fight hashes across every round frame).
     - In-room quick picker (`sub_8253A8D8`): visually verify `< RANDOM >` centered between arrows, confirm rolls custom costume + hairstyle/Leon look cleanly, and fight hashes match.

---

## 7. Open Items Explicitly Left to the Builder
- Enumerate the exact retail DOA4 `(character, costume)` hairstyle vs accessory variant table by inspecting the real XEX `kVarTable` / `kListTable` / `kCostumeRecords` in Task 1.
- Verify offline Versus Fight Again entry points (`sub_824043D0` at `.9.cpp:67189` and `sub_8253E440(1)` at `.20.cpp:18164`) for both Single and Tag Versus, plus offline RNG source (`HostDraw31` vs `sub_82334D50(kMainMt)`), so Fight Again advances RNG cleanly every rematch.
- Verify whether main select `"RANDOM"` renders sharpest via blank plate (`record 204`) + `sub_823BB568` or a composed sheet-6 sprite cell in `doa4_suits_labels`.
