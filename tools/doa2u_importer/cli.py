"""The DOA2U importer's command line (DOA2U phase 2 plan, Task 13c; ledger Q13.7-Q13.9, Q13c.1, Q13c.3). Standard library
only; our code (MIT).

    python -m doa2u_importer import --user-data P --engine P --game P --doa2u P [--cache P] [--expected P]

run with the folder that holds the doa2u_importer package (wt-d2u2/tools) on sys.path: the launcher's form is
`cd /d <tools> && python.exe -E -s -B -m doa2u_importer import ...` (s5_check B1: not -I, which keeps the cwd off
sys.path). Exit codes: 0 done; 1 refused or failed (the refusal printed, nothing swapped); 2 usage (argparse's own).

--from-game (run by DOA4 itself, one-pick spec 4.3): no DOA4 process check, no rename round trip, the templates derived
first, and the run stops once N and M are written: exit 0 then means ready (the game's next start puts the library in
place). --progress prints the `@` lines of importer's docstring on stdout, UTF-8, one whole line each.
"""
import argparse
import os
import sys

from . import DATA_DIR, ImportRefused, importer

DEFAULT_EXPECTED = os.path.join(DATA_DIR, "expected_outputs.json")   # the package's data/, never the cwd (s5 N9)


def parser():
    p = argparse.ArgumentParser(prog="python -m doa2u_importer",
                                description="Import every DOA2U costume into <user data>/costumes/doa2u.")
    sub = p.add_subparsers(dest="command", required=True, metavar="import")
    imp = sub.add_parser("import", help="convert, plan and write the DOA2U library (about 25 minutes)",
                         description="Convert every DOA2U recipe with the DOA4 Character Editor's engine, plan the "
                                     "outfits and swap the new library into <user data>/costumes/doa2u.")
    imp.add_argument("--user-data", required=True, help="the DOA4 user data folder (it must exist)")
    imp.add_argument("--engine", required=True, help="the DOA4 Character Editor folder (holds _internal)")
    imp.add_argument("--game", required=True, help="the DOA4 folder holding default.xex and chrtwo.afs")
    imp.add_argument("--doa2u", required=True, help="the DOA2U folder holding datadvd.afs (or its DOA2 subfolder)")
    imp.add_argument("--cache", default=None,
                     help="the conversion cache (default <user data>/costumes_work/doa2u-cache)")
    imp.add_argument("--expected", default=DEFAULT_EXPECTED,
                     help="the expected-hash list (default: the package's data/expected_outputs.json; absent = no "
                          "known copy)")
    imp.add_argument("--from-game", action="store_true",
                     help="run from DOA4 itself: stop once the new library and its ready marker are written")
    imp.add_argument("--progress", action="store_true", help="print the machine-readable @ lines on stdout")
    imp.add_argument("--probe-exe", default=None,
                     help="path to dead_or_alive_4[.exe] for headless --costume-probe-server")
    return p


def main(argv=None) -> int:
    """Run the command line; returns the exit code (argparse's usage errors and --help included)."""
    try:
        args = parser().parse_args(sys.argv[1:] if argv is None else argv)
    except SystemExit as e:
        return e.code if isinstance(e.code, int) else 2
    modes = {}   # without the flags run_import gets exactly today's keywords (spec 4.3)
    if args.from_game:
        modes["from_game"] = True
    if args.progress:
        modes["progress"] = importer.emit
    prev_probe = os.environ.get("DOA4_COSTUME_PROBE_EXE")
    if args.probe_exe:
        os.environ["DOA4_COSTUME_PROBE_EXE"] = os.path.abspath(args.probe_exe)
    try:
        importer.run_import(args.user_data, engine_dir=args.engine, game_dir=args.game, doa2u_dir=args.doa2u,
                            cache=args.cache, expected=args.expected, **modes)
    except ImportRefused as e:
        print("import refused: %s" % e, file=sys.stderr)
        return 1
    finally:
        if args.probe_exe:
            if prev_probe is None:
                os.environ.pop("DOA4_COSTUME_PROBE_EXE", None)
            else:
                os.environ["DOA4_COSTUME_PROBE_EXE"] = prev_probe
    return 0
