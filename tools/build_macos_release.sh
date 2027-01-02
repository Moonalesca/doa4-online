#!/bin/bash
# Clean GitHub-hosted Apple Silicon builder. Generated sources must have
# already been supplied through an authorized pinned checkout.
set -euo pipefail
cd "$(dirname "$0")/.."
[[ "$(uname -m)" == arm64 ]]
test -f generated/default/sources.cmake

export HOMEBREW_NO_AUTO_UPDATE=1
brew install cmake ninja directx-headers
xcodebuild -version
clang++ --version
df -h .
sdk="$PWD/out/sdk-source"
mkdir -p "$sdk"
checkout_pin() {
    local url="$1" rev="$2" dir="$3"
    [[ "$rev" =~ ^[a-f0-9]{40}$ ]]
    git init "$dir"
    git -C "$dir" remote add origin "$url"
    git -C "$dir" fetch --depth 1 origin "$rev"
    git -C "$dir" checkout --detach FETCH_HEAD
    [[ "$(git -C "$dir" rev-parse HEAD)" == "$rev" ]]
}
checkout_pin "$(sed -n 's/^repo=//p' netplay_sdk.txt | tr -d '[:space:]')" "$(sed -n 's/^commit=//p' netplay_sdk.txt | tr -d '[:space:]')" "$sdk/rexglue-sdk"
git -C "$sdk/rexglue-sdk" submodule update --init --recursive --depth 1
git -C "$sdk/rexglue-sdk" apply "$PWD/patches/rexglue-b4fd1327-macos-metal.patch"
checkout_pin https://github.com/xenios-jp/metal-shader-converter.git 2bbd3665b0143c1f18043ddd9a20de77ba65e834 "$sdk/metal-shader-converter"

# Build only the native DXIL conversion target, without SPIR-V or LLVM tools (reusing cache when restored).
if [[ ! -f "$sdk/DirectXShaderCompiler/build_dxilconv_macos/lib/libdxilconv.dylib" ]]; then
    checkout_pin https://github.com/xenios-jp/DirectXShaderCompiler.git 664855f893862e9b01ec25891ce1eed3eca1cde5 "$sdk/DirectXShaderCompiler"
    cmake -S "$sdk/DirectXShaderCompiler" -B "$sdk/DirectXShaderCompiler/build_dxilconv_macos" -G Ninja \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3 \
        -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_STANDARD=17 \
        "-DCMAKE_CXX_FLAGS=-stdlib=libc++ -Wno-deprecated-declarations -Wno-deprecated" \
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DD3D12_macOS_INCLUDE_DIR="$(brew --prefix directx-headers)/include" \
        -DLLVM_TARGETS_TO_BUILD=None -DLLVM_EXPERIMENTAL_TARGETS_TO_BUILD= -DLLVM_DEFAULT_TARGET_TRIPLE=arm64-apple-darwin \
        -DLLVM_ENABLE_THREADS=ON -DLLVM_ENABLE_PIC=ON -DBUILD_SHARED_LIBS=OFF -DLLVM_OPTIMIZED_TABLEGEN=ON \
        -DLLVM_USE_INTEL_JITEVENTS=OFF -DLLVM_ENABLE_ZLIB=ON -DLLVM_ENABLE_LIBXML2=OFF \
        -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_EXAMPLES=OFF -DLLVM_INCLUDE_DOCS=OFF -DCLANG_INCLUDE_TESTS=OFF \
        -DCLANG_BUILD_EXAMPLES=OFF -DHLSL_INCLUDE_TESTS=OFF -DENABLE_SPIRV_CODEGEN=OFF -DXE_DXILCONV_NO_SPIRV=ON \
        -DSPIRV_BUILD_TESTS=OFF -DCLANG_ENABLE_STATIC_ANALYZER=OFF -DCLANG_ENABLE_ARCMT=OFF \
        -DLLVM_ENABLE_BINDINGS=OFF -DLLVM_ENABLE_EH=ON -DLLVM_ENABLE_RTTI=ON
    cmake --build "$sdk/DirectXShaderCompiler/build_dxilconv_macos" --target dxilconv -j 2
else
    echo "Reusing cached libdxilconv.dylib"
fi

# Pass the official release identity defines so macOS matches Windows/Linux cross-play build IDs.
sdk_commit="$(sed -n 's/^commit=//p' netplay_sdk.txt | tr -d '[:space:]')"
cmake_release_args=(
    -DDOA4_RELEASE_REPO="${GITHUB_REPOSITORY:-Dwreckgg/doa4-online}"
    -DDOA4_RELEASE_CHANNEL=alpha
    -DDOA4_RPO_RELEASE=ON
    -DDOA4_RPO_TEST_BUILD=OFF
)
if [[ -n "${DOA4_RELEASE_TAG:-}" ]]; then
    cmake_release_args+=(-DDOA4_RELEASE_TAG="$DOA4_RELEASE_TAG")
fi
if [[ -n "${GITHUB_SHA:-}" ]]; then
    cmake_release_args+=(-DDOA4_RELEASE_PORT_COMMIT="$GITHUB_SHA")
fi
if [[ -n "$sdk_commit" ]]; then
    cmake_release_args+=(-DDOA4_RELEASE_SDK_COMMIT="$sdk_commit")
fi
cmake --preset mac-arm64-metal "${cmake_release_args[@]}"
cmake --build --preset mac-arm64-metal --target dead_or_alive_4 -j 2
