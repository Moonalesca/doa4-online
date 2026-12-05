"""Isolated editor-route bootstrap (issue #30): runs the DOA4 Character Editor's worker under the bundled Python with
every grandchild step process spawned by engine.zip's tools.doa2u_resources.cli also isolated (-X utf8 -E -s -B),
without modifying the third-party engine files.

Without -E, CPython 3.12 on Windows queries HKCU/HKLM\\Software\\Python\\PythonCore\\3.12\\PythonPath and prepends any
system Python 3.12's Lib/DLLs ahead of the bundled DLLs folder, causing mismatched _ctypes.pyd loads on `import ctypes`.
"""
import importlib
import importlib.util
import os
import sys

REFUSED_EXIT = 3
PIVOT_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "pivot_worker.py")


def _pivot():
    spec = importlib.util.spec_from_file_location("doa2u_pivot_worker", PIVOT_WORKER)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def main():
    pivot = _pivot()
    try:
        pivot._bootstrap()
    except pivot.PivotRefused as e:
        print("editor: refused: %s" % e, file=sys.stderr, flush=True)
        return REFUSED_EXIT
    cli = importlib.import_module("tools.doa2u_resources.cli")
    pivot.isolate_cli(cli)
    importlib.import_module("tools.character_editor_app.worker").main()
    return 0


if __name__ == "__main__":
    sys.exit(main())
