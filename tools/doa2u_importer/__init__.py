"""DOA2U costume importer for DOA4 Online (DOA2U phase 2 plan, Part D). Standard library only.

Modules: aes128 (AES-128 block cipher), xex (XEX2 range reader), afs (one-entry AFS reader), sources (the DOA2U and DOA4
folder checks), templates (the nine template files derived from the player's own DOA4 copy). Shipped tables live in
data/ (pins.json, templates.json, xbe_spans.json): names, numbers, offsets, deltas and SHA-256 values only.
"""
import json
import os

DATA_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "data")


class ImportRefused(Exception):
    """The importer refuses its input. `path` names the file or folder, `reason` says why."""

    def __init__(self, path, reason):
        super().__init__("%s: %s" % (path, reason))
        self.path = str(path)
        self.reason = reason


def load_data(name):
    """One of the shipped JSON tables under data/."""
    with open(os.path.join(DATA_DIR, name), encoding="utf-8") as f:
        return json.load(f)
