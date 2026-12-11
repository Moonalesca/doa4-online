"""DOA3 Format 2 costume library builder.

Stdlib only. Reuses sibling `doa2u_importer.library` and `doa2u_importer.manifest2`, defaulting `row_names` to
`tools/doa3_importer/data/row_names.json` and translating `_doa2u.ImportRefused` to `doa3_importer.ImportRefused`.
"""
import json
import os

from . import DATA_DIR, ImportRefused, OTHER, REFUSAL_CODES

if __package__ and "." in __package__:
    from .. import doa2u_importer as _doa2u
    from ..doa2u_importer import library as _doa2u_library
else:
    import doa2u_importer as _doa2u
    from doa2u_importer import library as _doa2u_library

LIMITS = _doa2u_library.LIMITS
NO_COSTUMES = _doa2u_library.NO_COSTUMES


def build(plans, out_dir, *, row_names=None, splits=None, limits=None) -> dict:
    """Write Format 2 library `out_dir` (`manifest.txt` + copied runtime/pivot binaries) and validate it."""
    if row_names is None:
        row_path = os.path.join(DATA_DIR, "row_names.json")
        try:
            with open(row_path, encoding="utf-8") as fh:
                row_names = json.load(fh)
        except (OSError, ValueError) as exc:
            raise ImportRefused(row_path, f"could not read row names ({exc})") from exc
    try:
        return _doa2u_library.build(plans, out_dir, row_names=row_names, splits=splits, limits=limits,
                                    allow_part_eyes=True)
    except _doa2u.ImportRefused as exc:
        code = exc.code if exc.code in REFUSAL_CODES else OTHER
        raise ImportRefused(exc.path, getattr(exc, "reason", str(exc)), code=code) from exc
