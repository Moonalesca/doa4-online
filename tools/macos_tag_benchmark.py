#!/usr/bin/env python3
"""Local CPU Tag Battle regression: two Alpha-led teams on The Crash Club.

Uses the offline benchmark's disposable save, stage/roster/phase checks and
performance reporting. No match rules are changed unless explicitly requested
with --long-match; Tag's stock clock is 99 seconds.
"""
import sys
sys.dont_write_bytecode = True
from macos_offline_benchmark import main

if __name__ == "__main__":
    sys.argv[1:] = ["--cpu-tag", "--stage", "crash-club", *sys.argv[1:]]
    main()
