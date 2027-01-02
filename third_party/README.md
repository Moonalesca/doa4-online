# third_party

Code taken from other projects and kept unmodified. Licence texts and credits: `THIRD_PARTY_NOTICES.md` at the
repository root.

Origin of everything here except `monocypher/`, `miniz/`, `opus/`, `zstd/` and `spirv-cross/`: the DOA2U recompilation's
netplay tree (https://github.com/parkerallan/doa2u-recomp, branch `netplay`), commit `6c35c7b`, folder `doa2u/third_party/`.
Each copy was checked byte for byte against that tree (`diff -r`). `monocypher/` came from the Monocypher 4.0.2 release
archive of monocypher.org, checked against the upstream git tag `4.0.2` (`monocypher/VERSION.txt`). `miniz/` comes from
miniz's own release zip instead (version, URL and the zip's SHA-256 in its row below). `opus/` comes from the official
Xiph.Org libopus 1.5.2 release tarball (`opus/VERSION.txt`). `zstd/` comes from the official Meta Zstandard 1.6.0 release
tarball (`zstd/VERSION.txt`). `spirv-cross/` comes unmodified from `KhronosGroup/SPIRV-Cross` tag `vulkan-sdk-1.4.370.0`,
commit `9386697ee5848b5244ebd39009568822a9d915bb` (`spirv-cross/VERSION.txt`).

| Folder | What | Licence | Upstream |
|---|---|---|---|
| `GekkoNet/` | lockstep input exchange (sessions, input delay, desync detection) | BSD 2-Clause, (c) 2024-2026 Jamie Meyer | https://github.com/HeatXD/GekkoNet |
| `GekkoNet/thirdparty/zpp/` | `zpp_bits`, the serialiser GekkoNet uses | MIT, (c) 2021 Eyal Z | https://github.com/eyalz800/zpp_bits |
| `miniupnpc/` | UPnP client, opens the host's UDP port on the router (version 2.3.3, `VERSION`) | BSD 3-Clause, (c) 2005-2025 Thomas Bernard | https://github.com/miniupnp/miniupnp |
| `monocypher/` | crypto of the real-online request side: Ed25519 (RFC 8032), X25519, SHA-512, HMAC-SHA-512 (version 4.0.2, `VERSION.txt`) | CC0 or BSD 2-Clause, (c) 2017-2023 Loup Vaillant and others | https://monocypher.org (from its release archive) |
| `miniz/` | zip reader, DOA2U importer download unpack | MIT, (c) 2013-2014 RAD Game Tools and Valve Software, (c) 2010-2014 Rich Geldreich and Tenacious Software LLC | https://github.com/richgel999/miniz, version 3.0.2: https://github.com/richgel999/miniz/releases/download/3.0.2/miniz-3.0.2.zip, zip SHA-256 `ada38db0b703a56d3dd6d57bf84a9c5d664921d870d8fea4db153979fb5332c5` |
| `opus/` | Opus 1.5.2 audio encoder & decoder for Jukebox imported music (`VERSION.txt`) | BSD 3-Clause, (c) 2001-2023 Xiph.Org, Skype Limited, Octasic, Jean-Marc Valin, Timothy B. Terriberry, CSIRO, Gregory Maxwell, Mark Borgerding, Erik de Castro Lopo, Mozilla, Amazon | https://downloads.xiph.org/releases/opus/opus-1.5.2.tar.gz, archive SHA-256 `65c1d2f78b9f2fb20082c38cbe47c951ad5839345876e46941612ee87f9a7ce1` |
| `zstd/` | Zstandard 1.6.0 lossless compressor & decompressor for packed imported costumes (`VERSION.txt`) | BSD 3-Clause, (c) Meta Platforms, Inc. and affiliates | https://github.com/meta/zstd/releases/download/v1.6.0/zstd-1.6.0.tar.gz, archive SHA-256 `2ba599ae2a257976278e7e71e998433a387bfd18aa7b78678229fd5d84f5e9b8` |
| `spirv-cross/` | SPIR-V to MSL 2.2 translation for `doa4_native` on macOS Metal (tag `vulkan-sdk-1.4.370.0`, `VERSION.txt`) | Apache License 2.0, (c) The Khronos Group Inc., Arm Limited, The Brenwill Workshop Ltd., Hans-Kristian Arntzen | https://github.com/KhronosGroup/SPIRV-Cross |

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
- `opus/`: unmodified `include/`, `src/`, `celt/`, `celt/x86/`, `silk/`, `silk/float/`, `silk/x86/`, `COPYING`,
  `AUTHORS`, `README`, and `package_version` from the 1.5.2 release archive (`opus/VERSION.txt`). Not copied: `dnn/`
  (optional VoIP deep-PLC/DRED neural weights, unused), `doc/`, `tests/`, `silk/fixed/`, ARM/MIPS sources, and demo
  programs. Built as static library `doa4_opus` (floating-point API, SSE/SSE2 enabled on x86_64).
- `zstd/`: unmodified `lib/zstd.h`, `lib/zstd_errors.h`, `lib/common/*.{c,h}`, `lib/compress/*.{c,h}`,
  `lib/decompress/*.{c,h}`, `LICENSE`, and `README.md` from the 1.6.0 release archive (`zstd/VERSION.txt`). Not copied:
  `.S` assembly, `dictBuilder/`, `legacy/`, `deprecated/`, `programs/`, `tests/`, `doc/`. Built as static library
  `doa4_zstd` (`ZSTD_DISABLE_ASM`, `ZSTD_LEGACY_SUPPORT=0`).
- `spirv-cross/`: the minimal unmodified core + GLSL + MSL subset (18 files: `GLSL.std.450.h`,
  `NonSemanticShaderDebugInfo100.h`, `spirv.hpp`, `spirv_common.hpp`, `spirv_cross_containers.hpp`,
  `spirv_cross_error_handling.hpp`, `spirv_cross.hpp`, `spirv_cross.cpp`, `spirv_parser.hpp`, `spirv_parser.cpp`,
  `spirv_cross_parsed_ir.hpp`, `spirv_cross_parsed_ir.cpp`, `spirv_cfg.hpp`, `spirv_cfg.cpp`, `spirv_glsl.hpp`,
  `spirv_glsl.cpp`, `spirv_msl.hpp`, `spirv_msl.cpp`), plus `LICENSE` and our `VERSION.txt` (upstream URL, tag,
  commit and SHA-256 hashes). Not copied: CLI, C-API, HLSL/CPP/Reflect/JSON backends, and test suites.

## How it is built

`CMakeLists.txt` defines the static libraries `gekkonet` (`GEKKONET_STATIC GEKKONET_NO_ASIO`, C++20), `miniupnpc`
(`MINIUPNP_STATICLIB`), `monocypher` (its two `.c` files, as C, also compiled directly by
`tests\host\run_rpo_crypto_test.bat`), `doa4_opus` (floating-point libopus with x86 SSE/SSE2 enabled on x86_64,
compiled by `tests\host\build_opus_host.bat` for host tests), `doa4_zstd` (portable C libzstd with
`ZSTD_DISABLE_ASM`, compiled by `tests\host\build_zstd_host.bat` for host tests), and `spirv_cross_msl` (C++17,
exceptions enabled, built from the six `.cpp` files in `spirv-cross/`), and links them into `dead_or_alive_4`
(and `doa4_opus` / `doa4_zstd` / `spirv_cross_msl` into `dead_or_alive_4_common`).

## Updating

Do not edit these files. To update, copy them again from the newer upstream or DOA2U commit, change the commit
above, and run `tests\host\run_np_gekko_test.bat`: it pins the GekkoNet behaviour the netplay session executor
relies on (event order, one input per frame, desync detection).
