# third_party

Code taken from other projects and kept unmodified. Licence texts and credits: `THIRD_PARTY_NOTICES.md` at the
repository root.

Origin of everything here except `monocypher/` and `miniz/`: the DOA2U recompilation's netplay tree
(https://github.com/parkerallan/doa2u-recomp, branch `netplay`), commit `6c35c7b`, folder `doa2u/third_party/`. Each
copy was checked byte for byte against that tree (`diff -r`). `monocypher/` came from the Monocypher 4.0.2 release
archive of monocypher.org, checked against the upstream git tag `4.0.2` (`monocypher/VERSION.txt`). `miniz/` comes
from miniz's own release zip instead (version, URL and the zip's SHA-256 in its row below).

| Folder | What | Licence | Upstream |
|---|---|---|---|
| `GekkoNet/` | lockstep input exchange (sessions, input delay, desync detection) | BSD 2-Clause, (c) 2024-2026 Jamie Meyer | https://github.com/HeatXD/GekkoNet |
| `GekkoNet/thirdparty/zpp/` | `zpp_bits`, the serialiser GekkoNet uses | MIT, (c) 2021 Eyal Z | https://github.com/eyalz800/zpp_bits |
| `miniupnpc/` | UPnP client, opens the host's UDP port on the router (version 2.3.3, `VERSION`) | BSD 3-Clause, (c) 2005-2025 Thomas Bernard | https://github.com/miniupnp/miniupnp |
| `monocypher/` | crypto of the real-online request side: Ed25519 (RFC 8032), X25519, SHA-512, HMAC-SHA-512 (version 4.0.2, `VERSION.txt`) | CC0 or BSD 2-Clause, (c) 2017-2023 Loup Vaillant and others | https://monocypher.org (from its release archive) |
| `miniz/` | zip reader, DOA2U importer download unpack | MIT, (c) 2013-2014 RAD Game Tools and Valve Software, (c) 2010-2014 Rich Geldreich and Tenacious Software LLC | https://github.com/richgel999/miniz, version 3.0.2: https://github.com/richgel999/miniz/releases/download/3.0.2/miniz-3.0.2.zip, zip SHA-256 `ada38db0b703a56d3dd6d57bf84a9c5d664921d870d8fea4db153979fb5332c5` |

## What was copied

- `GekkoNet/`: `LICENSE`, `README.md`, `include/**`, `src/*.cpp`, `thirdparty/zpp/**`. Not copied:
  `thirdparty/asio` (the library's own UDP adapter). Only `src/gekkonet.cpp` (lines 137-259) and
  `include/gekkonet.h` (lines 252-261) mention it, both inside `#ifndef GEKKONET_NO_ASIO`; the build defines
  `GEKKONET_NO_ASIO`, and the port's own transport carries the packets through a `GekkoNetAdapter`.
- `miniupnpc/`: the whole folder. Only the 14 sources listed in `CMakeLists.txt` are built (the list of
  DOA2U's `src/online/CMakeLists.txt`). The other 11 `.c` files in `miniupnpc/src` are not needed: ten are
  command-line tools and test programs with their own `main` (`upnpc.c`, `listdevices.c`, `minihttptestserver.c`,
  `minixmlvalid.c`, and the six `test*.c`), and `miniupnpcmodule.c` is the Python module.
- `monocypher/`: `src/monocypher.c`, `src/monocypher.h`, `src/optional/monocypher-ed25519.c`,
  `src/optional/monocypher-ed25519.h` and `LICENCE.md` of the archive, side by side in one folder, plus our
  `VERSION.txt` (source, hashes, the tag comparison).
- `miniz/`: `miniz.c`, `miniz.h` and `LICENSE`, byte for byte from the 3.0.2 release zip above (not from the DOA2U
  tree). Not copied: the zip's `examples/`, `ChangeLog.md` and `readme.md`. It is built with `MINIZ_NO_STDIO` and
  `MINIZ_NO_TIME` (the game reads and writes files itself, through wide paths); the unpack host test
  (`tests\host\run_doa2u_importer_unpack_test.bat`) also uses its zip writer to make fixtures.

## How it is built

`CMakeLists.txt` defines the static libraries `gekkonet` (`GEKKONET_STATIC GEKKONET_NO_ASIO`, C++20) and
`miniupnpc` (`MINIUPNP_STATICLIB`) and links both into `dead_or_alive_4`; and `monocypher` (its two `.c` files, as C),
linked into `dead_or_alive_4` too and compiled directly by `tests\host\run_rpo_crypto_test.bat`.

## Updating

Do not edit these files. To update, copy them again from the newer upstream or DOA2U commit, change the commit
above, and run `tests\host\run_np_gekko_test.bat`: it pins the GekkoNet behaviour the netplay session executor
relies on (event order, one input per frame, desync detection).
