#!/bin/bash
set -euo pipefail
root="$(cd "$(dirname "$0")" && pwd -P)"
# Match the runtime selected by tools/run_macos.sh, including relative overrides.
runtime="${DOA4_MAC_BUILD_DIR:-$root/out/build/mac-arm64-metal}"
if [[ -d "$runtime" ]]; then
    runtime="$(CDPATH= cd -- "$runtime" && pwd -L)"
fi

# Approve only the executable, its bundled dylibs, and the startup script.
# Never recursively remove quarantine from game data, saves, or other files.
shopt -s nullglob
files=("$runtime/dead_or_alive_4" "$runtime"/*.dylib "$root/tools/run_macos.sh")
quarantined=()
for file in "${files[@]}"; do
    if [[ -f "$file" && ! -L "$file" ]] &&
       /usr/bin/xattr -p com.apple.quarantine "$file" >/dev/null 2>&1; then
        quarantined+=("$file")
    fi
done

if (( ${#quarantined[@]} > 0 )); then
    # Do not approve files reached through linked directories.
    for directory in "$runtime" "$root/tools"; do
        [[ -d "$directory" && "$(cd "$directory" && pwd -P)" == "$directory" ]] ||
            { echo "Unexpected linked release directory: $directory" >&2; exit 1; }
    done
    for file in "${quarantined[@]}"; do
        case "$file" in
            *.dylib|*/dead_or_alive_4)
                /usr/bin/codesign --verify --strict "$file" || exit 1 ;;
        esac
    done
    echo "DOA4 macOS first-time setup"
    echo "macOS has marked the downloaded game files for approval."
    echo "Game build: $runtime"
    echo "For a trusted DOA4 release, this clears the download quarantine only."
    echo "Your Mac's security settings stay the same."
    read -r -p "Approve this copy and play? (yes/no) " answer
    case "$answer" in
        y|Y|yes|YES|Yes) ;;
        *) echo "Setup cancelled."; exit 0 ;;
    esac
    for file in "${quarantined[@]}"; do
        /usr/bin/xattr -d com.apple.quarantine "$file"
    done
fi

exec "$root/tools/run_macos.sh" "$@"
