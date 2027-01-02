"""The DOA2U importer's command line (DOA2U phase 2 plan, Task 13c; ledger Q13.7-Q13.9, Q13c.1, Q13c.3). Standard library
only; our code (MIT).

    python -m doa2u_importer import --user-data P --engine P --game P --doa2u P [--cache P] [--expected P]

run with the folder that holds the doa2u_importer package (wt-d2u2/tools) on sys.path: the launcher's form is
`cd /d <tools> && python.exe -E -s -B -m doa2u_importer import ...` (s5_check B1: not -I, which keeps the cwd off
sys.path). Exit codes: 0 done; 1 refused or failed (the refusal printed, nothing swapped); 2 usage (argparse's own).

--from-game (run by DOA4 itself, one-pick spec 4.3): no DOA4 process check, no rename round trip, the templates derived
first, and the run stops once N and M are written: exit 0 then means ready (the game's next start puts the library in
place). --progress prints the `@` lines of importer's docstring on stdout, UTF-8, one whole line each.

    python -m doa2u_importer stages --user-data P --game P (--doa2u P | --from-kept) [--from-game] [--progress]

makes the three DOA2U stages; stages/run.py describes it. The exit codes are the same. It needs numpy and Pillow.

    python -m doa2u_importer upscale --user-data P --game P --tool P [--from-game] [--progress]

has their pictures upscaled by an outside program; stages/upscale.py describes it. The same goes for it.
"""
import argparse
import os
import sys

from . import DATA_DIR, ImportRefused, importer
from .stages import FAILED, StagesRefused

DEFAULT_EXPECTED = os.path.join(DATA_DIR, "expected_outputs.json")   # the package's data/, never the cwd (s5 N9)


def parser():
    p = argparse.ArgumentParser(prog="python -m doa2u_importer",
                                description="Import every DOA2U costume into <user data>/costumes/doa2u, or make the "
                                            "DOA2U stages.")
    sub = p.add_subparsers(dest="command", required=True, metavar="import|stages|upscale")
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
    stages = sub.add_parser("stages", help="make the three DOA2U stages (some seconds)",
                            description="Make Frozen Peaks, New Zack Island and the Aquarium with DOA2U's own pictures and "
                                        "leave them in <user data>/stages_work for the game's next start.")
    stages.add_argument("--user-data", required=True, help="the DOA4 user data folder (it must exist)")
    stages.add_argument("--game", required=True, help="the DOA4 folder holding stg.afs")
    source = stages.add_mutually_exclusive_group(required=True)
    source.add_argument("--doa2u", help="the DOA2U folder holding datadvd.afs (or its DOA2 subfolder)")
    source.add_argument("--from-kept", action="store_true", help="use the DOA2U files that an earlier run kept")
    stages.add_argument("--from-game", action="store_true",
                        help="run from DOA4 itself (changes nothing: the stages always wait for the next start)")
    stages.add_argument("--progress", action="store_true", help="print the machine-readable @ lines on stdout")
    stages.add_argument("--write-expected", metavar="FILE",
                        help="for developers: write the list of expected files to FILE instead of making the stages")
    upscale = sub.add_parser("upscale", help="have the pictures of the stages upscaled (minutes, by the graphics chip)",
                             description="Have an outside program make the pictures of the three stages four times as wide and "
                                         "high, from the DOA2U files that the command stages kept, and add them to the newest set of "
                                         "stages, for the game's next start. It goes on where an earlier run was stopped.")
    upscale.add_argument("--user-data", required=True, help="the DOA4 user data folder (it must exist)")
    upscale.add_argument("--game", required=True, help="the DOA4 folder holding stg.afs")
    upscale.add_argument("--tool", required=True, help="the program realesrgan-ncnn-vulkan, with its models folder beside it")
    upscale.add_argument("--from-game", action="store_true", help="run from DOA4 itself (changes nothing)")
    upscale.add_argument("--progress", action="store_true", help="print the machine-readable @ lines on stdout")
    return p


def _stages(args, progress):
    from .stages import run
    run.run_stages(args.user_data, game_dir=args.game, doa2u_dir=args.doa2u, from_kept=args.from_kept,
                   from_game=args.from_game, write_expected=args.write_expected, progress=progress)


def _upscale(args, progress):
    os.environ["OPENBLAS_NUM_THREADS"] = "1"    # numpy looks at it when it is loaded; its buffers for 16 threads are 500 MB
    from .stages import upscale
    upscale.run_upscale(args.user_data, game_dir=args.game, tool=args.tool, from_game=args.from_game, progress=progress)


def run_stage_command(args) -> int:
    """The commands about the stages. Their code loads numpy and Pillow, which the costume import does without."""
    command, refused = (_stages, "stages") if args.command == "stages" else (_upscale, "upscaling")
    try:
        try:
            command(args, importer.emit if args.progress else None)
        except ImportError as e:
            refusal = StagesRefused(FAILED, "the importer is not whole (%s)" % importer._one_line(e))
            if args.progress:
                importer.emit("@refused %s %s" % (refusal.code, refusal.text))
                importer.emit("@result failed -")
            raise refusal from e
    except StagesRefused as e:
        print("%s refused: %s" % (refused, e), file=sys.stderr)
        return 1
    return 0


def main(argv=None) -> int:
    """Run the command line; returns the exit code (argparse's usage errors and --help included)."""
    try:
        args = parser().parse_args(sys.argv[1:] if argv is None else argv)
    except SystemExit as e:
        return e.code if isinstance(e.code, int) else 2
    if args.command != "import":
        return run_stage_command(args)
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
