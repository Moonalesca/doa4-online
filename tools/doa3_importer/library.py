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

# Kasumi's DOA3 costumes that are identical outfits with 3 hairstyles (Hair Down, Ponytail, Braided Ponytail).
# Condensing them into Format 2 `whole` rows puts the 3 hairstyles into the 2nd-level menu like DOA2U.
KASUMI_WHOLE_GROUPS = (
    ("kas00", (("kas00", "HAIR_DOWN"), ("kas02", "PONYTAIL"), ("kas03", "BRAIDED_PONYTAIL"))),
    ("kas01", (("kas01", "HAIR_DOWN"), ("kas04", "PONYTAIL"), ("kas05", "BRAIDED_PONYTAIL"))),
    ("kas06", (("kas06", "HAIR_DOWN"), ("kas07", "PONYTAIL"), ("kas08", "BRAIDED_PONYTAIL"))),
    ("kas11", (("kas11", "HAIR_DOWN"), ("kas12", "PONYTAIL"), ("kas13", "BRAIDED_PONYTAIL"))),
    ("kas14", (("kas14", "HAIR_DOWN"), ("kas15", "PONYTAIL"), ("kas16", "BRAIDED_PONYTAIL"))),
)


def condense_kasumi_whole_rows(manifest_path: str) -> bool:
    """Condense Kasumi's multi-hairstyle DOA3 whole outfits into Format 2 `whole` rows in manifest.txt."""
    with open(manifest_path, encoding="utf-8") as fh:
        lines = [ln.rstrip("\r\n") for ln in fh]

    # Map existing single-row Kasumi outfits: label -> (tpr, cat)
    outfits = {}
    i = 0
    while i < len(lines):
        w = lines[i].split()
        if len(w) == 5 and w[0] == "outfit" and w[1] == "5" and w[3] == "1" and w[4] == "none":
            if i + 1 < len(lines):
                bw = lines[i + 1].split()
                if len(bw) == 3 and bw[0] == "body":
                    outfits[w[2]] = (bw[1], bw[2])
        i += 1

    active_groups = []
    consumed = set()
    for base_label, variants in KASUMI_WHOLE_GROUPS:
        if all(lbl in outfits for lbl, _ in variants):
            active_groups.append((base_label, variants))
            for lbl, _ in variants:
                consumed.add(lbl)
    if not active_groups:
        return False

    whole_decls = []
    group_by_base = {}
    for base_label, variants in active_groups:
        row_ids = []
        for idx, (lbl, row_name) in enumerate(variants):
            tpr, cat = outfits[lbl]
            rid = f"{base_label}_h{idx}"
            whole_decls.append(f"whole 5 {rid} {tpr} {cat} {row_name}")
            row_ids.append(rid)
        group_by_base[base_label] = (row_ids, outfits[base_label])

    new_lines = []
    inserted_wholes = False
    i = 0
    while i < len(lines):
        w = lines[i].split()
        if not inserted_wholes and w and w[0] == "outfit":
            new_lines.extend(whole_decls)
            inserted_wholes = True
        if len(w) == 5 and w[0] == "outfit" and w[1] == "5" and w[2] in consumed:
            lbl = w[2]
            if lbl in group_by_base:
                row_ids, (base_tpr, base_cat) = group_by_base[lbl]
                new_lines.append(f"outfit 5 {lbl} 1 {','.join(row_ids)}")
                new_lines.append(f"body {base_tpr} {base_cat}")
            i += 2  # skip original outfit + body pair
            continue
        new_lines.append(lines[i])
        i += 1

    with open(manifest_path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(new_lines) + "\n")
    return True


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
        res = _doa2u_library.build(plans, out_dir, row_names=row_names, splits=splits, limits=limits,
                                   allow_part_eyes=True)
        manifest_path = os.path.join(out_dir, "manifest.txt")
        if os.path.isfile(manifest_path):
            condense_kasumi_whole_rows(manifest_path)
        return res
    except _doa2u.ImportRefused as exc:
        code = exc.code if exc.code in REFUSAL_CODES else OTHER
        raise ImportRefused(exc.path, getattr(exc, "reason", str(exc)), code=code) from exc
