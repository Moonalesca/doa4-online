#!/bin/bash
set -eu
cd "$(dirname "$0")/../.."
sdk="$PWD/out/sdk-source/rexglue-sdk"
build="$PWD/out/build/mac-arm64-metal"
mkdir -p out/macos-check
clang++ -std=c++23 -O2 -DREX_PHYSICAL_OFFSET_IN_CODE=1 \
  -I"$sdk/include" -I"$sdk/src" -I"$build/rexglue-sdk/include" \
  -I"$sdk/thirdparty" -I"$sdk/thirdparty/simde" \
  tests/macos/overlap_publication.cpp -o out/macos-check/overlap_publication
exec out/macos-check/overlap_publication
