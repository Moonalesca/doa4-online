"""DOA2U costume importer for DOA4 Online (DOA2U phase 2 plan, Part D). Standard library only.

Modules: aes128 (AES-128 block cipher), xex (XEX2 range reader), afs (one-entry AFS reader), sources (the DOA2U and DOA4
folder checks), templates (the nine template files derived from the player's own DOA4 copy). Shipped tables live in
data/ (pins.json, templates.json, xbe_spans.json): names, numbers, offsets, deltas and SHA-256 values only.
"""
import json
import os

DATA_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "data")

# The refusal codes of the `@refused <code> <text>` line (one-pick spec 4.3, plan-check S4): the game maps each to its
# outcome (kWrongDoa2u, kGameFilesDiffer, kNoSpace, kNoWriteAccess, kReadError; locked and other are kFailed).
# no-space: the game checks free space before Start (one-pick plan Task 5); Python gives it only for a disk that fills
# while the run writes (ENOSPC / winerror 112; the R6 amendment of Task 1 fix round 1).
# "locked": another run holds the lock. "no-lock": the lock could not be taken for another reason, such as a drive without file locks.
WRONG_DOA2U, DOA4_DIFFER, NO_SPACE, NO_WRITE, READ_ERROR, LOCKED, NO_LOCK, OTHER = (
    "wrong-doa2u", "doa4-files-differ", "no-space", "no-write", "read-error", "locked", "no-lock", "other")
REFUSAL_CODES = (WRONG_DOA2U, DOA4_DIFFER, NO_SPACE, NO_WRITE, READ_ERROR, LOCKED, NO_LOCK, OTHER)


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
