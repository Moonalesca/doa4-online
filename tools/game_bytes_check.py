"""The game-bytes check (DOA2U one-pick plan Task 6; spec 4.9 and 11.5; plan-check S1, S2; rulings OP-SDD12, OP-SDD13):
proves that no file of a doa2u/ tree equals or contains bytes of the player's game files, before the tree is staged.

  py -3 -I tools/game_bytes_check.py --tree <doa2u folder> --game <file or folder> [--game ...] --out <report.json>

The game side is every file named by --game, and every file under a --game folder (never above it; a symbolic link
or junction under a folder is skipped and named, one given as --game is an error). Every game file is opened
read-only. Standard library only.

Two searches, per packaged file:
- Whole file: the SHA-256 of every packaged file of 1 byte or more against every game file and every entry of every
  game *.afs (read with tools/doa2u_importer/afs.py; only entries and files of a packaged file's size are hashed).
- Contained bytes: every 64-byte chunk of every game file at offsets 0, 64, 128, ... (raw bytes: archives are read as
  files, so entry boundaries do not matter), plus the file's last 64 bytes when its size is not a multiple of 64, is
  put in a Bloom filter (2^33 bits = 1 GiB, 3 probes by double hashing) under the hash int.from_bytes(chunk) % P,
  P = 2^61 - 1. Then a window of 64 bytes slides by 1 byte over every packaged file of 64 bytes or more, its hash
  rolled in base 256. Any copy of 127 bytes or more covers one whole aligned game chunk, so it is found at every
  offset on both sides. A window whose probes are all set is a candidate; a second pass over the game side compares
  each candidate's hash, then its SHA-256, with every game chunk, so a filter or hash coincidence never refuses.
- Low-information chunks are never indexed, slid into candidates or confirmed, on either side (low_info(); OP-SDD13,
  OP-SDD17 deviations): a 64-byte chunk that repeats with a period of 1, 2, 4 or 8 bytes, or whose most frequent byte
  fills 48 or more of its bytes (zero padding, sparse fill), which carries no game content. The report counts the
  skips per reason and side. An empty packaged file has no bytes and is not compared.
- Each packaged file is read once: that read is hashed for the listing and the whole-file search, and slid.

Adjacent confirmed windows merge into runs (packaged offset, length, game file, game offset). A packaged file at one
of the eight ALLOW_LIST paths (the editor authors' own builds and data, OP-SDD12) is reported with its run count and
matched byte total; a hit in any other file refuses. run_count and matched_bytes are lower bounds: each confirmed
window keeps its first MATCHES_KEPT game places, so a run can split where its continuation was not kept. The report
(--out, JSON, never overwritten) lists every tree file as (path, size, sha256), which release_stage.py --doa2u
compares with the tree it stages.

Exit 0 = pass, 1 = refused (a hit outside the allow-list), 2 = a usage or read error, or any other error with its
traceback (no report written).
--filter-bits-log2 and --prime are for tests only.
"""
import argparse
import ctypes
import hashlib
import json
import math
import os
import struct
import sys
import time
import traceback

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
from doa2u_importer import afs  # noqa: E402

PRIME = (1 << 61) - 1
CHUNK = 64
FILTER_BITS_LOG2 = 33
PROBES = 3
RUN_CAP = 50
MATCHES_KEPT = 4       # game places kept per confirmed window (all are counted)
BLOCK = CHUNK << 20    # game files are read 64 MiB at a time, a multiple of CHUNK
ALLOW_LIST = tuple("engine/_internal/" + p for p in (
    "native/doa4_costume_probe.exe", "native/doa4_costume_probe_rev1.exe",
    "native/doa4_resource_binding_probe.exe", "native/doa4_resource_binding_probe_rev1.exe",
    "native/rexruntime.dll", "native/rexgpu-xenos.dll", "data/rig.json", "data/source-inventory.json"))


class UsageError(Exception):
    pass


LOW_INFO_MAJORITY = 48  # OP-SDD17: a 64-byte chunk whose most frequent byte fills this many bytes is skipped
# >= LOW_INFO_MAJORITY equal bytes leave at most 64 - LOW_INFO_MAJORITY others, each breaking at most 2 of the 63
# neighbour pairs, so at least this many neighbour pairs are equal: a cheap necessary condition before the count
_EQUAL_PAIRS_MIN = 63 - 2 * (CHUNK - LOW_INFO_MAJORITY)


def low_info(c):
    """Why a 64-byte chunk is low-information, or None (OP-SDD13, OP-SDD17): "period" when it repeats with a period of
    1, 2, 4 or 8 bytes (period 8 covers 1, 2 and 4, which divide it); "majority" when its most frequent byte value
    fills at least LOW_INFO_MAJORITY bytes (then at most 16 bytes differ from the fill, under the 127-byte copy the
    check is built to find). The one rule for the game index, the packaged candidates and the confirm pass."""
    if c == c[:8] * 8:
        return "period"
    a = int.from_bytes(c, "big")
    if (a ^ (a >> 8)).to_bytes(CHUNK, "big").count(0) >= _EQUAL_PAIRS_MIN:
        if max(c.count(v) for v in set(c)) >= LOW_INFO_MAJORITY:
            return "majority"
    return None


def chunk_hash(c, prime=PRIME):
    return int.from_bytes(c, "big") % prime


def probe_bits(h, mask, probes):
    step = (h >> 29) | 1
    return [(h + i * step) & mask for i in range(probes)]


def slide(data, bits, mask, probes, prime, on_hit):
    """Call on_hit(pos, h) for every 64-byte window of data whose probes are all set in bits, with
    h = int.from_bytes(data[pos:pos + 64], "big") % prime, rolled: h' = h * 256 - out * 256^64 + in (mod prime)."""
    if len(data) < CHUNK:
        return
    w = pow(256, CHUNK, prime)

    def rest(h):  # probes 2.. of probe_bits, the bits the game index set (the first is h & mask, tested inline)
        for j in probe_bits(h, mask, probes)[1:]:
            if not bits[j >> 3] >> (j & 7) & 1:
                return False
        return True

    h = int.from_bytes(data[:CHUNK], "big") % prime
    j = h & mask
    if bits[j >> 3] >> (j & 7) & 1 and rest(h):
        on_hit(0, h)
    for pos, (o, i) in enumerate(zip(data, memoryview(data)[CHUNK:]), 1):
        h = (h * 256 - o * w + i) % prime
        j = h & mask
        if bits[j >> 3] >> (j & 7) & 1 and (probes == 1 or rest(h)):
            on_hit(pos, h)


def game_chunks(path):
    """(offset, chunk) of every aligned 64-byte chunk, then the last 64 bytes when the size is not a multiple of 64;
    also feeds a SHA-256 of the whole file. Returns (generator, hasher); the hash is complete once the generator ends."""
    sha = hashlib.sha256()

    def gen():
        with open(path, "rb") as f:
            base = 0
            tail = b""
            while True:
                block = f.read(BLOCK)
                if not block:
                    break
                sha.update(block)
                n = len(block) - len(block) % CHUNK
                for off in range(0, n, CHUNK):
                    yield base + off, block[off:off + CHUNK]
                tail = block[-CHUNK:] if len(block) >= CHUNK else (tail + block)[-CHUNK:]
                base += len(block)
            if base % CHUNK and base > CHUNK:
                yield base - CHUNK, tail

    return gen(), sha


def peak_mb():
    if os.name != "nt":
        return "n/a"

    class PMC(ctypes.Structure):
        _fields_ = [("cb", ctypes.c_ulong), ("PageFaultCount", ctypes.c_ulong)] + [
            (n, ctypes.c_size_t) for n in ("PeakWorkingSetSize", "WorkingSetSize", "QuotaPeakPagedPoolUsage",
                                           "QuotaPagedPoolUsage", "QuotaPeakNonPagedPoolUsage",
                                           "QuotaNonPagedPoolUsage", "PagefileUsage", "PeakPagefileUsage")]

    try:
        k32 = ctypes.WinDLL("kernel32")
        k32.GetCurrentProcess.restype = ctypes.c_void_p
        k32.K32GetProcessMemoryInfo.argtypes = [ctypes.c_void_p, ctypes.POINTER(PMC), ctypes.c_ulong]
        pmc = PMC()
        pmc.cb = ctypes.sizeof(PMC)
        if not k32.K32GetProcessMemoryInfo(k32.GetCurrentProcess(), ctypes.byref(pmc), pmc.cb):
            return "n/a"
        return f"{pmc.PeakWorkingSetSize / (1 << 20):.0f}"
    except (OSError, AttributeError):
        return "n/a"


def is_link(path):
    return os.path.islink(path) or (hasattr(os.path, "isjunction") and os.path.isjunction(path))


def walk(top, links):
    """Sorted '/' relative paths of the files under top. A link found is appended to links (None: a link is an error)."""
    found = []
    stack = [""]
    while stack:
        rel = stack.pop()
        with os.scandir(os.path.join(top, rel) if rel else top) as it:
            entries = sorted(it, key=lambda e: e.name)
        for e in entries:
            r = f"{rel}/{e.name}" if rel else e.name
            if e.is_symlink() or (hasattr(e, "is_junction") and e.is_junction()):
                if links is None:
                    raise UsageError(f"{os.path.join(top, r)}: a link in the tree (never followed, never staged)")
                links.append(os.path.normpath(os.path.join(top, r)))
            elif e.is_dir(follow_symlinks=False):
                stack.append(r)
            elif e.is_file(follow_symlinks=False):
                found.append(r)
    return sorted(found, key=lambda r: r.encode("utf-8"))


def game_files(paths, links):
    out = []
    for p in paths:
        if is_link(p):
            raise UsageError(f"{p}: a link given as game input is never followed")
        if os.path.isfile(p):
            out.append(os.path.normpath(p))
        elif os.path.isdir(p):
            out += [os.path.normpath(os.path.join(p, *r.split("/"))) for r in walk(p, links)]
        else:
            raise UsageError(f"{p}: no such game file or folder")
    if not out:
        raise UsageError("no game file given (--game)")
    if len(set(os.path.normcase(p) for p in out)) != len(out):
        raise UsageError("a game file is given twice")
    return out


def afs_table(path):
    """[(index, size)] of a game *.afs, or [] when it is not an AFS (the magic is checked)."""
    afs.read_table(path)  # an unreadable file fails here, as in the importer
    with open(path, "rb") as f:
        head = f.read(8)
        if len(head) < 8 or head[:4] != b"AFS\0":
            return []
        count = min(struct.unpack_from("<I", head, 4)[0], afs.TABLE_CAP)
        table = f.read(8 * count)
    return [(i, struct.unpack_from("<II", table, 8 * i)[1]) for i in range(len(table) // 8)]


class Check:
    def __init__(self, tree, games, bits_log2, prime):
        self.t0 = time.perf_counter()
        self.tree = os.path.normpath(tree)
        self.prime = prime
        self.mask = (1 << bits_log2) - 1
        self.bits_log2 = bits_log2
        self.bits = bytearray(max(1, 1 << max(0, bits_log2 - 3)))
        self.links = []
        if is_link(tree) or not os.path.isdir(tree):
            raise UsageError(f"{tree}: not a folder (or a link)")
        self.rels = walk(tree, None)
        self.games = game_files(games, self.links)
        self.stats = {"filter_bits_log2": bits_log2, "probes": PROBES, "prime": prime, "low_info_majority":
                      LOW_INFO_MAJORITY, "game_files": len(self.games), "game_bytes": 0, "game_chunks_indexed": 0,
                      "game_low_info_period": 0, "game_low_info_majority": 0, "packaged_files": len(self.rels),
                      "packaged_bytes": 0, "packaged_positions": 0, "candidates": 0, "packaged_low_info_period": 0,
                      "packaged_low_info_majority": 0, "confirmed_windows": 0}

    def say(self, what):
        print(f"{what}  {time.perf_counter() - self.t0:.1f}s  peak {peak_mb()} MB", flush=True)

    def run(self):
        st = self.stats
        # the tree's sizes now (the listed size and SHA-256 come later, from the one read that is also slid)
        stat_sizes = [os.path.getsize(os.path.join(self.tree, *rel.split("/"))) for rel in self.rels]
        sizes = {s for s in stat_sizes if s}
        st["packaged_positions"] = sum(max(0, s - CHUNK + 1) for s in stat_sizes)
        game_digests = {}  # sha256 hex -> [game file names and AFS entries "<file>#<index>"] of a packaged size

        # pass 1: index the game side, hash whole game files and the AFS entries of a packaged size
        self.game_report = []
        bits, mask, prime = self.bits, self.mask, self.prime
        for gi, g in enumerate(self.games):
            gen, sha = game_chunks(g)
            for _off, c in gen:
                why = low_info(c)
                if why:
                    st["game_low_info_" + why] += 1
                    continue
                for j in probe_bits(chunk_hash(c, prime), mask, PROBES):
                    bits[j >> 3] |= 1 << (j & 7)
                st["game_chunks_indexed"] += 1
            size = os.path.getsize(g)
            st["game_bytes"] += size
            game_digests.setdefault(sha.hexdigest(), []).append(g)
            self.game_report.append({"path": g, "size": size, "sha256": sha.hexdigest()})
            if g.lower().endswith(".afs"):
                for idx, esize in afs_table(g):
                    if esize in sizes:
                        try:
                            digest = hashlib.sha256(afs.read_entry(g, idx)).hexdigest()
                            game_digests.setdefault(digest, []).append(f"{g}#{idx}")
                        except afs.ImportRefused as e:
                            print(f"note: {e} (entry not compared)", flush=True)
            self.say(f"game {gi + 1}/{len(self.games)} indexed {g} {size} bytes")
        n = st["game_chunks_indexed"]
        m = mask + 1
        rate = (1 - math.exp(-PROBES * n / m)) ** PROBES if n else 0.0
        st["expected_false_candidates"] = round(rate * st["packaged_positions"], 1)
        self.say(f"filter: {n} chunks in 2^{self.bits_log2} bits, {PROBES} probes: expected false candidates "
                 f"{st['expected_false_candidates']} over {st['packaged_positions']} positions")

        # pass 2: read each packaged file once; that one read gives its listed size and SHA-256 and is what is slid
        cand = {}  # h -> [(file index, pos, sha256 digest)]
        self.files = []
        self.whole = {}  # file index -> [game names]
        for fi, rel in enumerate(self.rels):
            with open(os.path.join(self.tree, *rel.split("/")), "rb") as f:
                data = f.read()
            if len(data) != stat_sizes[fi]:
                raise UsageError(f"{rel}: changed size during the check ({stat_sizes[fi]} then {len(data)} bytes)")
            digest = hashlib.sha256(data).hexdigest()
            self.files.append({"path": rel, "size": len(data), "sha256": digest})
            st["packaged_bytes"] += len(data)
            if data and digest in game_digests:  # an empty file holds no bytes and is not compared
                self.whole[fi] = list(game_digests[digest])
            if len(data) < CHUNK:
                continue

            def on_hit(pos, h, data=data, fi=fi):
                st["candidates"] += 1
                w = data[pos:pos + CHUNK]
                why = low_info(w)
                if why:
                    st["packaged_low_info_" + why] += 1
                    return
                cand.setdefault(h, []).append((fi, pos, hashlib.sha256(w).digest()))

            slide(data, bits, mask, PROBES, prime, on_hit)
            self.say(f"packaged {fi + 1}/{len(self.rels)} slid {rel} {len(data)} bytes, candidates {st['candidates']}")
        self.bits = bits = None  # 1 GiB back before the confirm pass

        # pass 3: confirm each candidate against the game side, by hash then SHA-256
        self.matches = {}  # (file index, pos) -> [count, [(game index, offset)]]
        if cand:
            for gi, g in enumerate(self.games):
                gen, _sha = game_chunks(g)
                for off, c in gen:
                    h = chunk_hash(c, prime)
                    if h in cand and not low_info(c):
                        d = hashlib.sha256(c).digest()
                        for fi, pos, dg in cand[h]:
                            if dg == d:
                                rec = self.matches.setdefault((fi, pos), [0, []])
                                rec[0] += 1
                                if len(rec[1]) < MATCHES_KEPT:
                                    rec[1].append((gi, off))
                self.say(f"confirm {gi + 1}/{len(self.games)} {g}, confirmed windows {len(self.matches)}")
        st["confirmed_windows"] = len(self.matches)
        return self.report()

    def report(self):
        per_file = {}
        for (fi, pos), (_count, places) in sorted(self.matches.items()):
            per_file.setdefault(fi, []).append((pos, places))
        refused, allowed = [], []
        for fi, e in enumerate(self.files):
            runs = []
            covered = 0
            last_end = -1
            for pos, places in per_file.get(fi, []):
                # bytes matched: the union of the confirmed windows
                covered += CHUNK - max(0, min(CHUNK, last_end - pos))
                last_end = max(last_end, pos + CHUNK)
                cur = runs[-1] if runs else None
                cont = None
                if cur is not None and pos <= cur["offset"] + cur["length"]:
                    for gi, off in places:
                        if gi == cur["_g"] and off - cur["game_offset"] == pos - cur["offset"]:
                            cont = True
                            break
                if cont:
                    cur["length"] = pos + CHUNK - cur["offset"]
                else:
                    gi, off = places[0]
                    runs.append({"offset": pos, "length": CHUNK, "game": self.games[gi], "game_offset": off, "_g": gi})
            for r in runs:
                del r["_g"]
            whole = self.whole.get(fi, [])
            entry = {"path": e["path"], "whole_file": whole, "run_count": len(runs), "matched_bytes": covered,
                     "runs": runs[:RUN_CAP]}
            if e["path"] in ALLOW_LIST:
                allowed.append(entry)
            elif whole or runs:
                refused.append(entry)
        self.stats["seconds"] = round(time.perf_counter() - self.t0, 1)
        self.stats["peak_working_set_mb"] = peak_mb()
        notes = ("run_count and matched_bytes are lower bounds: each confirmed window keeps its first "
                 f"{MATCHES_KEPT} game places, so a run can split where its continuation was not kept")
        return {"verdict": "refused" if refused else "pass", "notes": notes, "tree": self.tree, "files": self.files,
                "refused": refused, "allow_listed": allowed, "game": self.game_report,
                "game_links_skipped": self.links, "stats": self.stats}


def main(argv=None):
    ap = argparse.ArgumentParser(description="Proves no file of a doa2u/ tree equals or contains game bytes.")
    ap.add_argument("--tree", required=True, help="the doa2u folder (tools/doa2u_stage.py's output)")
    ap.add_argument("--game", action="append", default=[], help="a game file or folder (read-only); repeat")
    ap.add_argument("--out", required=True, help="the JSON report (must not exist)")
    ap.add_argument("--filter-bits-log2", type=int, default=FILTER_BITS_LOG2, help="tests only")
    ap.add_argument("--prime", type=int, default=PRIME, help="tests only")
    a = ap.parse_args(argv)
    try:
        if os.path.exists(a.out):
            raise UsageError(f"{a.out}: the report already exists (a fresh path each run)")
        if not 0 <= a.filter_bits_log2 <= 36 or a.prime < 2:
            raise UsageError("--filter-bits-log2 must be 0..36 and --prime at least 2")
        rep = Check(a.tree, a.game, a.filter_bits_log2, a.prime).run()
    except (UsageError, OSError) as e:
        print(f"game_bytes_check: error: {e}", flush=True)
        return 2
    except Exception:  # never exit 1 (the refused code) on a fault of the check itself
        traceback.print_exc(file=sys.stdout)
        print("game_bytes_check: error: the check stopped on the exception above (no report written)", flush=True)
        return 2
    tmp = a.out + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        json.dump(rep, f, indent=1, ensure_ascii=False)
        f.write("\n")
    os.replace(tmp, a.out)
    for e in rep["allow_listed"]:
        print(f"allow-listed {e['path']}: {e['run_count']} runs, {e['matched_bytes']} bytes matched, "
              f"{len(e['whole_file'])} whole-file", flush=True)
    for e in rep["refused"]:
        print(f"REFUSED {e['path']}: {e['run_count']} runs, {e['matched_bytes']} bytes matched, "
              f"whole-file {e['whole_file'][:3]}", flush=True)
    for p in rep["game_links_skipped"]:
        print(f"skipped link (not followed): {p}", flush=True)
    print(f"game_bytes_check: {rep['verdict']} ({len(rep['refused'])} refused, stats {rep['stats']})", flush=True)
    return 1 if rep["refused"] else 0


if __name__ == "__main__":
    sys.exit(main())
