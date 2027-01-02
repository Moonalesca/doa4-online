#!/bin/bash
# CPU, memory and loopback only. No public service or game data required.
set -euo pipefail
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
run_test() {
  local name="$1"
  shift
  clang++ -std=c++23 -O2 -Isrc "$@" -o "$tmp/$name"
  "$tmp/$name"
}
run_test fibers tests/macos/rollback_fibers.cpp src/rollback/rb_fiber.cpp src/rollback/rb_fiber_switch_macos.cpp
run_test platform -Iout/sdk-source/rexglue-sdk/include -DREX_PHYSICAL_OFFSET_IN_CODE=1 tests/macos/online_platform.cpp src/rollback/rb_judge_walk_win.cpp
sdk=out/sdk-source/rexglue-sdk
run_test mapping -DREX_SAVESTATE_STATIC -DREX_PHYSICAL_OFFSET_IN_CODE=1 -DREX_BUILDING_BASE \
  -I"$sdk/src" -I"$sdk/src/base" -I"$sdk/thirdparty/simde" -I"$sdk/thirdparty/spdlog/include" \
  -I"$sdk/include" tests/macos/rollback_mapping.cpp "$sdk"/src/base/savestate/savestate_{map,view}.cpp \
  "$sdk/src/base/memory_posix.cpp" "$sdk/tests/host/savestate_test_log_stub.cpp"
run_test rollback tests/host/rpo_rollback_host_test.cpp src/retail/rpo_rollback.cpp src/rollback/rb_sfx.cpp
run_test restart tests/host/np_restart_host_test.cpp src/net/np_restart.cpp src/net/np_handoff.cpp src/net/np_rules.cpp src/net/np_wire.cpp src/doa4_tweaks.cpp
# Fail promptly in restricted environments instead of waiting for the UDP watchdog.
python3 - <<'PYTHON'
import socket
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
    try:
        sock.bind(("127.0.0.1", 0))
    except OSError as error:
        raise SystemExit(f"UDP loopback unavailable ({error}). Transport tests did not run.")
PYTHON
run_test transport tests/host/np_transport_host_test.cpp src/net/np_transport.cpp src/net/np_wire.cpp src/net/np_rules.cpp
