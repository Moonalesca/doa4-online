"""The nine template files the editor engine reads from its data/ folder, derived from the player's own DOA4 copy.

model-template.tpr = chrtwo.afs entry 116 (both profiles). The eight native-*.bin are read from default.xex's image
(xex.read_ranges) at the profile's address and rebased: each relocation (offset, delta) replaces the big-endian u32 at
that offset with (word + delta) & 0xFFFFFFFF, delta = editor value minus image value. Words not in the list never move.

Profiles (data/templates.json, per file):
- 'rev1' (DOA4 Rev 1): the addresses and relocations measured against the Rev 1 image (Task 10 Step 0).
- 'retail' (the 'DOA4 original' pin): the address each file name spells, no relocations. UNVERIFIED: no original
  DOA4 image was available to check it; a mismatch there says so in the refusal.

All nine are built in memory and their SHA-256 values checked against the editor's shipped files before anything is
written; any mismatch writes nothing.
"""
import hashlib
import os
import struct

from . import DOA4_DIFFER, NO_WRITE, OTHER, ImportRefused, load_data
from . import afs as afs_reader
from . import sources
from . import xex as xex_reader


def rebase(data, relocations):
    out = bytearray(data)
    for off, delta in relocations:
        word = struct.unpack_from(">I", out, off)[0]
        struct.pack_into(">I", out, off, (word + delta) & 0xFFFFFFFF)
    return bytes(out)


def build_templates(game, template_map):
    """[(name, bytes)] in the map's order, for the profile check_doa4 identified."""
    files = template_map["files"]
    natives = [f for f in files if "profiles" in f]
    ranges = [(f["profiles"][game["key"]]["address"], f["size"]) for f in natives]
    native_bytes = dict(zip((f["name"] for f in natives), xex_reader.read_ranges(game["xex"], ranges)))
    out = []
    for f in files:
        if "profiles" in f:
            data = rebase(native_bytes[f["name"]], f["profiles"][game["key"]]["relocations"])
        else:   # fix round 1 (Important 1): chrtwo.afs is not pinned, so its refusals say the DOA4 files differ
            try:
                data = afs_reader.read_entry(game["afs"], f["afs"]["entry"], max_size=f["size"])
            except ImportRefused as e:
                raise ImportRefused(e.path, e.reason, code=DOA4_DIFFER) from e
        out.append((f["name"], data))
    return out


def derive_templates(doa4_dir, data_dir, pins=None, template_map=None):
    """Write the nine template files into data_dir; returns their names. ImportRefused on any check that fails."""
    game = sources.check_doa4(doa4_dir, pins)
    if template_map is None:
        template_map = load_data("templates.json")
    built = build_templates(game, template_map)
    expected = {f["name"]: f["sha256"] for f in template_map["files"]}
    differ = [name for name, data in built if hashlib.sha256(data).hexdigest() != expected[name]]
    if differ:
        reason = ("the derived template files differ from the editor's for profile %s (%s): %s"
                  % (game["key"], game["label"], ", ".join(differ)))
        if not game["templates_verified"]:
            reason += " (this profile's addresses are unverified: no %s image was available to check them)" % game["label"]
        # N7: on an unverified profile the player's DOA4 files are the likeliest cause. On a verified one the xex pin
        # proved the natives' bytes, but not chrtwo.afs (check_doa4 only tests that it exists; fix round 1, Important
        # 1): a differing AFS-sourced file is the player's DOA4 files too. Only natives alone differing are ours.
        from_afs = {g["name"] for g in template_map["files"] if "profiles" not in g}
        ours = game["templates_verified"] and not from_afs & set(differ)
        raise ImportRefused(game["xex"], reason, code=OTHER if ours else DOA4_DIFFER)
    os.makedirs(data_dir, exist_ok=True)
    # OP-SDD39 (final review B m4): a run killed between a temp write and its rename leaves <name>.tmp<its pid>
    # (game-derived bytes) beside the templates; no later run has its pid, so every <template name>.tmp* is removed here,
    # before this run writes. A removal that fails is left (reuse.engine_fingerprint ignores *.tmp* files).
    prefixes = tuple(name.lower() + ".tmp" for name, _data in built)
    for entry in os.listdir(data_dir):
        if entry.lower().startswith(prefixes) and os.path.isfile(os.path.join(data_dir, entry)):
            try:
                os.remove(os.path.join(data_dir, entry))
            except OSError:
                pass
    written = []
    for name, data in built:
        target = os.path.join(data_dir, name)
        temp = target + ".tmp%d" % os.getpid()
        try:
            with open(temp, "wb") as f:
                f.write(data)
            os.replace(temp, target)
        except OSError as e:
            if os.path.exists(temp):
                os.remove(temp)
            raise ImportRefused(target, "could not be written (%s); already replaced: %s (the next run rewrites them)"
                                % (e, ", ".join(written) or "none"), code=NO_WRITE)
        written.append(name)
    return written
