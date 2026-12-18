"""DOA3 CLI entry point (`python -m doa3_importer import ...`).

Stdlib only. Exit codes: 0 success / `--from-game` ready, 1 refused/failed, 2 argparse usage error.
"""
import argparse
import os
import sys

from . import DATA_DIR, ImportRefused, importer

DEFAULT_EXPECTED = os.path.join(DATA_DIR, "expected_outputs.json")


def parser():
    p = argparse.ArgumentParser(
        prog="python -m doa3_importer",
        description="Import every playable DOA3 costume into <user data>/costumes/doa3.",
    )
    sub = p.add_subparsers(dest="command", required=True, metavar="import")
    imp = sub.add_parser(
        "import",
        help="convert, plan, and write the DOA3 library",
        description="Convert all 91 DOA3 costume recipes with the DOA4 Character Editor engine and build the Format 2 library.",
    )
    imp.add_argument("--user-data", required=True, help="the DOA4 user data folder (must exist)")
    imp.add_argument("--engine", required=True, help="the DOA4 Character Editor folder (holds _internal)")
    imp.add_argument("--game", required=True, help="the DOA4 folder holding default.xex and chrtwo.afs")
    imp.add_argument("--doa3", required=True, help="the DOA3 folder holding Default.xbe and loadfile.afs")
    imp.add_argument("--cache", default=None, help="the conversion cache (default <user data>/costumes_work/doa3-cache)")
    imp.add_argument(
        "--expected",
        default=DEFAULT_EXPECTED,
        help="the expected-hash JSON (default data/expected_outputs.json; '-' disables comparison)",
    )
    imp.add_argument(
        "--from-game",
        action="store_true",
        help="run from DOA4 itself: derive templates, write costumes_work/doa3.new and doa3.ready, sweep cache",
    )
    imp.add_argument("--progress", action="store_true", help="print machine-readable @ lines on stdout")
    imp.add_argument("--probe-exe", default=None, help="path to dead_or_alive_4[.exe] for headless --costume-probe-server")
    return p


def main(argv=None) -> int:
    """Parse CLI arguments and run `importer.run_import`."""
    try:
        args = parser().parse_args(sys.argv[1:] if argv is None else argv)
    except SystemExit as exc:
        return exc.code if isinstance(exc.code, int) else 2
    modes = {}
    if args.from_game:
        modes["from_game"] = True
    if args.progress:
        modes["progress"] = importer.emit
    prev_probe = os.environ.get("DOA4_COSTUME_PROBE_EXE")
    if args.probe_exe:
        os.environ["DOA4_COSTUME_PROBE_EXE"] = os.path.abspath(args.probe_exe)
    try:
        importer.run_import(
            args.user_data,
            engine_dir=args.engine,
            game_dir=args.game,
            doa3_dir=args.doa3,
            cache=args.cache,
            expected=args.expected,
            **modes,
        )
    except ImportRefused as exc:
        print(f"import refused: {exc}", file=sys.stderr)
        return 1
    finally:
        if args.probe_exe:
            if prev_probe is None:
                os.environ.pop("DOA4_COSTUME_PROBE_EXE", None)
            else:
                os.environ["DOA4_COSTUME_PROBE_EXE"] = prev_probe
    return 0
