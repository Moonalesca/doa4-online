# DOA4 Online Release Checklist

Run these steps **in order** for every release (`0.4.x`). Order matters because `doa2u_importer_pin.txt`, `doa2u_upscaler_pin.txt`, `tools/doa2u_importer/data/expected_stages.json` and `netplay_sdk.txt` feed directly into the PGO source ID (`tools/pgo_source_id.py`).

---

## 1. Finalize Code, Version, SDK Pin, & Changelog

- [ ] Bump `DOA4_NETPLAY_VERSION` in `CMakeLists.txt`.
- [ ] Pin the SDK commit in `netplay_sdk.txt` (`repo=https://github.com/Dwreckgg/rexglue-sdk`, `commit=<40-hex>`).
- [ ] Update `CHANGELOG.md` under `## <x.y.z> (YYYY-MM-DD)`:
  - Use ASCII hyphens (`-` / `--`), not Unicode dashes.
  - Verify extraction cleanly with:
    ```powershell
    py -3 -I tools/changelog_section.py <x.y.z>
    ```
- [ ] If any DOA3 converter logic or `conversion_version` changed, verify `tools/doa3_importer/data/version.json` and `tools/doa3_importer/data/expected_outputs.json` are refreshed from verified outputs (stale `expected_outputs.json` causes `ok-differs` double-conversion on every costume during cold imports).
- [ ] Run automated verification suites:
  - Port Python release tests: `py -3 -m unittest tests/tools/test_release_tools.py`
  - Port host C++ tests (Windows & WSL)
  - SDK tests (`run_unlocked_test.bat` on Windows & g++ test build in WSL)
- [ ] Run the DOA2U stage tests with the importer's Python and both games. Started one by one they skip whatever has no games, numpy or Pillow to look at; this call counts that as a failure:
  ```powershell
  & "<game folder>\doa2u\_internal\python\python.exe" -B tests/tools/run_stage_tests.py --doa2u "<DOA2U folder>" --doa4 "<DOA4 folder>" --log <log.txt>
  ```

---

## 2. Package Windows & Linux Importer Assets (BEFORE PGO!)

> **Critical:** `doa2u_importer_pin.txt` is inside `tools/pgo_source_id.py`'s `ID_PATHS`. Always build, verify, and commit both importer pins **before** running PGO — changing pins afterward invalidates `pgo/source.txt` and `pgo/source-linux.txt`.

### Windows importer asset (`DOA2U-importer-<12hex>.zip`)
- [ ] Stage, scan, and package:
  ```powershell
  py -3 -I tools/doa2u_stage.py --platform windows --editor <editor_dir> --out <stage_win>
  py -3 -I tools/game_bytes_check.py <stage_win> --out <check_win.json>
  py -3 -I tools/doa2u_asset.py --platform windows --doa2u <stage_win> --doa2u-check <check_win.json> --out <asset_win>
  Copy-Item <asset_win>/doa2u_importer_pin.txt doa2u_importer_pin.txt
  ```

### Linux importer asset (`DOA2U-importer-linux-<12hex>.zip`)
- [ ] Prepare a clean standalone CPython 3.12 (`astral-sh/python-build-standalone`, `install_only_stripped`) with **exact pinned wheels**:
  ```bash
  numpy==1.26.3 pillow==10.2.0 unicorn==2.1.4 networkx==3.2.1
  ```
  *(Do NOT upgrade to NumPy 2.x — NEP 50 changes float32/float scalar promotion and introduces 1-ULP `.tpr` diffs.)*
- [ ] Dereference/remove all symlinks (`doa2u_stage.py` refuses symlinks) and strip unused binaries/tests (e.g., `libpython3.12.so*`, `audioop*.so`, `test/`).
- [ ] If upstream Linux binary hashes changed, update `tools/doa2u_third_party.py`, `tools/doa2u_third_party.json`, and the `file_pins` count in `tests/tools/test_release_tools.py` (re-run `test_release_tools.py`).
- [ ] Stage, scan, and package from Windows (sets POSIX `0755` zip attributes OS-independently and avoids Windows-worktree `.git` path issues in WSL):
  ```powershell
  py -3 -I tools/doa2u_stage.py --platform linux --editor <editor_dir> --linux-python <linux_python_dir> --out <stage_linux>
  py -3 -I tools/game_bytes_check.py <stage_linux> --out <check_linux.json>
  py -3 -I tools/doa2u_asset.py --platform linux --doa2u <stage_linux> --doa2u-check <check_linux.json> --out <asset_linux>
  Copy-Item <asset_linux>/doa2u_importer_pin_linux.txt doa2u_importer_pin_linux.txt
  ```
- [ ] Smoke-test the Linux zip in WSL by unzipping into `/tmp`, verifying `-rwxr-xr-x` on `bin/python3`, and running an isolated import check (`import numpy, PIL, unicorn, networkx`) confirming `1.26.3 10.2.0 2.1.4 3.2.1`.

### Validate & commit pins
- [ ] Verify both pins and confirm zip SHA-256 matches each pin file:
  ```powershell
  py -3 -I tools/doa2u_asset.py --check-pin doa2u_importer_pin.txt
  py -3 -I tools/doa2u_asset.py --check-pin doa2u_importer_pin_linux.txt
  Get-FileHash <asset_win>/DOA2U-importer-*.zip, <asset_linux>/DOA2U-importer-linux-*.zip -Algorithm SHA256
  ```
- [ ] Look into both packages: the importer in them must be the one of this commit. It must print `ok` twice; an old package has a good pin all the same.
  ```powershell
  py -3 -I tools/release_assets_check.py --packages <asset_win> <asset_linux>
  ```
- [ ] Commit `doa2u_importer_pin.txt`, `doa2u_importer_pin_linux.txt`, and any `tools/doa2u_third_party.*` / test updates.

### Upscaler assets (`DOA2U-upscaler-<12hex>.zip`, `DOA2U-upscaler-linux-<12hex>.zip`)
- [ ] They change only when `tools/doa2u_upscaler_asset.py`'s lists or `tools/doa2u_upscaler_licenses/` change. Otherwise the same two files go up with every release: take them from the previous release, or make them again from the official archives (the tool names them and refuses any other file; it downloads nothing):
  ```powershell
  py -3 -I tools/doa2u_upscaler_asset.py --platform windows --archive <dir>/realesrgan-ncnn-vulkan-20220424-windows.zip --out <upscaler_win>
  py -3 -I tools/doa2u_upscaler_asset.py --platform linux --archive <dir>/realesrgan-ncnn-vulkan-20220424-ubuntu.zip --out <upscaler_linux>
  ```
- [ ] Verify both pins and confirm each zip's SHA-256 matches its pin file. `doa2u_upscaler_pin.txt` is in `ID_PATHS` too: copy and commit changed pins **before** PGO.
  ```powershell
  py -3 -I tools/doa2u_upscaler_asset.py --platform windows --check-pin doa2u_upscaler_pin.txt
  py -3 -I tools/doa2u_upscaler_asset.py --platform linux --check-pin doa2u_upscaler_pin_linux.txt
  Get-FileHash <upscaler_win>/DOA2U-upscaler-*.zip, <upscaler_linux>/DOA2U-upscaler-linux-*.zip -Algorithm SHA256
  ```

---

## 3. Rebuild & Commit Windows and Linux LLVM 23 PGO Profiles

- [ ] Ensure working tree is clean across `pgo_source_id.ID_PATHS` and `netplay_sdk.txt` matches the local SDK worktree `HEAD`.
- [ ] **Windows PGO:** Run `tools/pgo_recipe.py` (LLVM 23.1.4, parallel fights with `--jobs 4`) to generate `pgo/doa4.profdata` and `pgo/source.txt`.
- [ ] **Linux PGO (WSL):**
  - Clone/checkout the exact port commit and SDK commit inside the Linux filesystem (e.g. `/tmp/pgo_linux_<ver>/wt` and `/tmp/pgo_linux_<ver>/sdk`).
  - **Symlink `/tmp/pgo_linux_<ver>/xex -> /mnt/c/Users/fsop1/doa4/xex`** (`tools/np_run.py` auto-derives `--game_data_root` from `../xex/DOA4` relative to `--worktree`; without this symlink, headless training stalls at the missing-files prompt).
  - Run `python3 -I tools/pgo_recipe.py --platform linux --jobs 4 ...` (Clang 23).
  - Copy `pgo/doa4-linux.profdata` and `pgo/source-linux.txt` back to the Windows worktree.
- [ ] Commit `pgo/doa4.profdata`, `pgo/source.txt`, `pgo/doa4-linux.profdata`, and `pgo/source-linux.txt`.
- [ ] Verify BOTH PGO profiles pass source-ID checks against `netplay_sdk.txt`:
  ```powershell
  py -3 -I tools/pgo_source_id.py check --sdk-from pin --platform windows
  py -3 -I tools/pgo_source_id.py check --sdk-from pin --platform linux
  ```
  Both must print `pgo: use ...` and exit `0`.
- [ ] *(Note: editing `CHANGELOG.md` or `docs/` after this step is safe because neither is in `ID_PATHS`; editing anything in `src/`, `CMakeLists.txt`, `netplay_sdk.txt`, `doa2u_importer_pin.txt`, `doa2u_upscaler_pin.txt`, or `tools/doa2u_importer/data/expected_stages.json` WILL invalidate PGO.)*

---

## 4. Register Build on DOA ONLINE Server (`d4ro`)

- [ ] Before publishing, register `<x.y.z>` in `/opt/d4ro/d4ro.json` on `134.199.251.114` (keeping the previous build active until `<x.y.z>` is verified live):
  - SSH using `$env:USERPROFILE\.ssh\d4ro_ed25519` as `root@134.199.251.114`.
  - Back up `/opt/d4ro/d4ro.json` to `/opt/d4ro/d4ro.json.bak-<ver>`.
  - Append `{"id": "<x.y.z>", "refuse_text": ""}` to `builds` (preserving file ownership/mode, atomic replace).
  - Restart and verify: `systemctl restart d4ro && sleep 1 && systemctl is-active d4ro && journalctl -u d4ro -n 5 --no-pager`.

---

## 5. Push SDK & Port to GitHub to Trigger Release CI

- [ ] **Push SDK first** (so CI's `git fetch` of the commit pinned in `netplay_sdk.txt` succeeds):
  - Check fast-forward status on `fork` (`Dwreckgg/rexglue-sdk`); never force-push.
  - Push the pinned SDK branch/commit to `fork`.
- [ ] **Push Port to `fork` `main`** (`dwreckgg/doa4-online`):
  - Confirm `git log HEAD..fork/main` is empty (clean fast-forward).
  - `git push fork HEAD:main` — triggers `.github/workflows/netplay-release.yml`.
- [ ] Monitor `netplay-release.yml` until all Windows and Linux build + draft-release jobs pass (`gh run list` / `gh run watch <run-id> --exit-status`).

---

## 6. Upload Importer & Upscaler Assets & Publish Release

- [ ] Confirm draft release `alpha-v<x.y.z>` was created by CI (`gh release view alpha-v<x.y.z> --repo Dwreckgg/doa4-online`).
- [ ] Upload **both** pre-built, verified importer archives to the draft release:
  ```powershell
  gh release upload alpha-v<x.y.z> `
    "<asset_win>\DOA2U-importer-<12hex>.zip" `
    "<asset_linux>\DOA2U-importer-linux-<12hex>.zip" `
    --repo Dwreckgg/doa4-online
  ```
- [ ] Upload **both** upscaler archives to the same draft, on the user's word. The game asks its own release for the file its pin names, so a release published without them tells the player that it has no upscaler file yet and keeps the original textures.
  ```powershell
  gh release upload alpha-v<x.y.z> `
    "<upscaler_win>\DOA2U-upscaler-<12hex>.zip" `
    "<upscaler_linux>\DOA2U-upscaler-linux-<12hex>.zip" `
    --repo Dwreckgg/doa4-online
  ```
- [ ] Verify all expected assets are attached to `alpha-v<x.y.z>`:
  - Windows release `.zip` + `SHA256SUMS`
  - Linux release `.tar.gz` + `SHA256SUMS`
  - `DOA2U-importer-<12hex>.zip` (matches `doa2u_importer_pin.txt`)
  - `DOA2U-importer-linux-<12hex>.zip` (matches `doa2u_importer_pin_linux.txt`)
  - `DOA2U-upscaler-<12hex>.zip` (matches `doa2u_upscaler_pin.txt`)
  - `DOA2U-upscaler-linux-<12hex>.zip` (matches `doa2u_upscaler_pin_linux.txt`)
- [ ] Compare the four importer and upscaler files of the draft with their pins (names, sizes, SHA-256), and the importer in the two importer files with this commit's. It only reads (it downloads those two); it must print `ok` four times. Run it on the release's own commit, since it compares with the commit checked out, not with changes beside it:
  ```powershell
  py -3 -I tools/release_assets_check.py alpha-v<x.y.z>
  ```
- [ ] Spot-check the release title and body notes (`CHANGELOG.md` section).
- [ ] Publish the release:
  ```powershell
  gh release edit alpha-v<x.y.z> --draft=false --repo Dwreckgg/doa4-online
  ```

---

## 7. Post-Release (When Ready)

- [ ] Confirm players can connect to DOA ONLINE on `<x.y.z>` and download both importer zips cleanly.
- [ ] Only when ready/requested, retire the previous build in `/opt/d4ro/d4ro.json` (set `refuse_text` or remove old build per policy) and restart `d4ro`.
