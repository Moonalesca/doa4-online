#!/bin/bash
set -eu
cd "$(dirname "$0")/../.."
sdk="$PWD/out/sdk-source/rexglue-sdk"
build="$PWD/out/build/mac-arm64-metal"
mkdir -p out/macos-check
clang++ -fblocks -std=c++23 -O2 -DNDEBUG -DREX_PHYSICAL_OFFSET_IN_CODE=1 \
  -I"$sdk/include" -I"$sdk/src" -I"$build/rexglue-sdk/include" \
  -I"$sdk/thirdparty" -I"$sdk/thirdparty/simde" \
  tests/macos/tiled_publish.cpp -o out/macos-check/tiled_publish
exec out/macos-check/tiled_publish
