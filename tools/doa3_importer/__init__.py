"""DOA3 costume importer for DOA4 Online. Standard library only."""
import json
import os

DATA_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "data")

WRONG_DOA3, DOA4_DIFFER, NO_SPACE, NO_WRITE, READ_ERROR, LOCKED, OTHER = (
    "wrong-doa3", "doa4-files-differ", "no-space", "no-write", "read-error", "locked", "other")
REFUSAL_CODES = (WRONG_DOA3, DOA4_DIFFER, NO_SPACE, NO_WRITE, READ_ERROR, LOCKED, OTHER)


class ImportRefused(Exception):
    """The importer refuses its input. `path` names the file or folder, `reason` says why, `code` is one of
    REFUSAL_CODES (default "other"), set at the raise site."""

    def __init__(self, path, reason, code=OTHER):
        if code not in REFUSAL_CODES:
            raise ValueError("unknown refusal code %r" % (code,))
        super().__init__("%s: %s" % (path, reason))
        self.path = str(path)
        self.reason = reason
        self.code = code


def load_data(name):
    """One of the shipped JSON tables under data/."""
    with open(os.path.join(DATA_DIR, name), encoding="utf-8") as f:
        return json.load(f)
