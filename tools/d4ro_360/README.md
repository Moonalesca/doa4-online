# DOA4 Crossplay Step 3 — Standalone Xbox 360 Rev 1 Plugin (`d4ro_360`)

Standalone no-DashLaunch Xbox 360 title plugin for **PC ↔ Xbox 360 crossplay** over DOA4 Online (D4RO protocol 3 + D4RM UDP relay, delay-based lockstep, all 17 retail stages online, host migration, unranked match attestation, and live `0xFFB4` desync detection).

> **Important:** Load this plugin **alone** via a patched Rev 1 `default.xex` (`544307D1`, SHA-1 `af8011945037b37c98fb8a78d5a4e844dd56c33f`) with **`doa4mods` NOT loaded** so gameplay stays 100% vanilla retail.

## What's Included

- **Portable strict C89 core (host-verified live against `d4ro-server.exe`):**
  - `d4ro_types.h` — endian-neutral C89 types and LE/BE helpers
  - `d4ro_config.{h,c}` — baked production defaults (`doa4online.duckdns.org:7400` + Ed25519 pubkey, `360-rev1-1`), optional `d4ro_360.ini` override parser, gamertag sanitizer, refusal reconnect backoff
  - `d4ro_crypto.{h,c}` — Ed25519 / X25519 / SHA-512 / HMAC-SHA-512 over strict-C89 vendored Monocypher 4.0.2
  - `d4ro_wire.{h,c}` — D4RO protocol-3 TCP framing/codec (including `ROOM_CLAIM`, `MATCH_START`, `MATCH_RESULT`), D4RM UDP v1 relay codec, `10.x.x.x`/`XNADDR` address mapping, same-SID `0x0C` host-migration decision helper, and Tag stage open/close window helper
  - `d4ro_match_guard.{h,c}` — `0xFFB1` input bundle unpacker, `0xFFB2`/`0xFFB3` drop, console `LegalStart`/`LegalReady` guard (rejects PC delay markers `> 10`), and `0xFFB4` live fight-state hash (`XXH3_64bits` scalar + `XXH64` BE/LE self-test)
  - `d4ro_proto.{h,c}` — zero-malloc D4RO/D4RM client state machine (handshake, room ops, host-migration `ROOM_CLAIM` retry/fallback, match attestation, 20 s TCP keepalive `PING`, relay probes, `PRE_PROBE -> PRE_PONG`, heartbeat, `0xFFB4` desync watch)
- **Xbox 360 Rev 1 integration:**
  - `d4ro_360_net.c` — `xam.xex` caller-2 + `XNET_STARTUP_BYPASS_SECURITY` + `setsockopt 0x5801` TCP/UDP sockets, DNS (`XNetDnsLookup` + `1.1.1.1` fallback), optional `d4ro_360.ini` loader, console profile Gamertag reader (`XamUserGetName`), persistent `d4ro_identity.bin`, `d4ro_360.log`, refusal toast/backoff UX
  - `d4ro_360_hooks.c` — 16-byte import-thunk detours on DOA4 Rev 1 (`XamUser*`, `XNotify*`, `XMsg*` `0xFB`/`0xFC`, virtual `NetDll_*` game socket & live-RTT `XNetQos*`), host-migration hooks (`0x8242CCD0`, `0x8242D1B0` -> `0x8244B248`), unranked match-attestation hooks (`0x823E95E0`, `0x823E98D8`), all-17-retail-stages hooks (`0x82537458`, `0x82524490`, `0x82524540`, `0x82537350`, `0x82523A38`), frame hook (`0x824F4498`), and `sub_82334C60` `0xFFB4` fight-hash hook
  - `d4ro_360_main.c` — `DllMain`, Rev 1 check, startup `XXH64` self-test log, profile Gamertag auto-read, core-4 worker thread
  - `third_party/` — strict-C89 Monocypher 4.0.2, PPCBE-fixed xxHash, and `xdk_compat/stdint.h` shim for VS2010 XDK
- **Build & test scripts:**
  - `build_d4ro_360.cmd` + `xex_title.xml` — builds `d4ro_360.xex` under the Xbox 360 XDK (all plain C89 `/TC`)
  - `run_d4ro_360_interop_test.bat` + `d4ro_host_interop_test.c` — PC host verification suite (strict Clang `-std=c89 -pedantic-errors` + MSVC `/TC` + PPCBE `XXH64` parity + live interop against real `d4ro-server.exe`)

## Building `d4ro_360.xex` (Xbox 360 XDK)

1. Open an **Xbox 360 XDK Command Prompt** (`%XEDK%` set).
2. `cd` into this folder and run:
   ```cmd
   build_d4ro_360.cmd
   ```
3. Copy `d4ro_360.xex` into your Rev 1 DOA4 game folder (`D:\`) alongside your patched `default.xex`. `d4ro_360.ini` is optional (built-in defaults connect to `doa4online.duckdns.org:7400` and auto-read your console profile Gamertag).

## Running PC ↔ Xbox 360 Crossplay

1. **Xbox 360:** boot DOA4 Rev 1 with `d4ro_360.xex` beside `default.xex` (no `.ini` needed for production; drop a partial `d4ro_360.ini` from `d4ro_360.ini.example` only to override server/port/key/gamertag). Sign in to your Xbox 360 profile before entering **DOA ONLINE** (or keep auto-sign-in enabled) so your real console profile Gamertag is picked up automatically instead of the `Xbox360Player` fallback. Wait for `"DOA4 Online ready! Player #<N>"`, then enter **DOA ONLINE** via the normal menus.
2. **PC (universal Option 1 build):**
   - To **host** from PC: in Create Lobby, set **Xbox 360 Crossplay** to **ON** (locks Alpha-152 & DOA2U Stages off, forces delay-based lockstep, suppresses custom outfits, and switches PC vector math to bit-exact Xbox 360 mode while in the room).
   - To **join** a 360-hosted room: open Search / Quick Match and join the room (the lobby rules card displays `Xbox 360 Crossplay (Delay)` and PC automatically switches to bit-exact mode on entry, switching back to fast rollback mode on exit).
3. **Live sync & settlement:** both sides exchange `0xFFB4` fight-state hashes every 30 ticks (0.5 s) and attest `MATCH_START`/`MATCH_RESULT` for unranked Zack Cash settlement. Check `d4ro_360.log` on the console if anything fails to connect or drifts.
