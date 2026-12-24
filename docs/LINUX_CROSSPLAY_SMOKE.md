# Linux Release & Windows↔Linux Cross-Play Smoke Test Checklist

Run this checklist on the first draft release containing `DOA4-<tag>-Linux-x64.tar.gz` before publishing it:

## 1. Archive & Runtime Verification (Linux x86-64)
1. Download `DOA4-<tag>-Linux-x64.tar.gz` and `SHA256SUMS-linux.txt` into an empty directory.
2. Verify the download checksum:
   ```bash
   sha256sum -c SHA256SUMS-linux.txt
   ```
3. Extract and verify internal checksums and shared libraries:
   ```bash
   tar -xzf DOA4-<tag>-Linux-x64.tar.gz
   sha256sum -c SHA256SUMS.txt
   ldd ./dead_or_alive_4 | grep "not found"   # must print nothing
   ```
4. Test on a target distro (Ubuntu 22.04+, Debian 12+, SteamOS / Steam Deck, Fedora, or Arch).

## 2. Launch & Basic Gameplay
1. Run `./dead_or_alive_4`.
2. Point the first-run setup screen to your extracted Dead or Alive 4 (USA, Europe) (Rev 1) folder (or `.iso`).
3. Confirm Vulkan renders cleanly, audio plays, and controller/keyboard inputs respond.

## 3. DOA ONLINE Cross-Play (Linux ↔ Windows)
1. Launch the matching `DOA4-<tag>-Windows-x64.zip` build on Windows and `./dead_or_alive_4` on Linux.
2. Enter **DOA ONLINE** on both machines; confirm both connect to the server with matching `kBuildId`.
3. Create a room on Windows and join from Linux (then repeat hosting on Linux and joining from Windows).
4. Play at least one full 2-round match; confirm **0 desyncs**.

## 4. Direct Netplay Cross-Play (Linux ↔ Windows)
1. Open **Esc → Online** on both machines.
2. Host on Windows and Join from Linux using the host code; confirm the handshake succeeds (no `kBuild` refusal) and logs show the matching release-identity `build id`.
3. Play a full 2-round match; confirm **0 desyncs**.
4. Repeat hosting on Linux and joining from Windows.
