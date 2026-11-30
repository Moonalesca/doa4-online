"""rp_compare.py: compares the two copies' rp_fight_hash.txt files of one retail DOA ONLINE proof run (Task 8, ruling R116).

  py -3 -I tools/rp_compare.py FILE1 FILE2

The file and every verdict are stated once, in notes/plans/2026-11-12-doa4-retail-online-proof/rp-fight-hash-format.md;
this tool implements that statement and adds nothing to it. In short: the files are read line by line (LF ends; a last
line without its LF is dropped and reported), every line is checked against the format, and the hashed frames both files
have are compared on <total> and every region hash, and the end lines both files have on winner, life and timer
(match-end lines on winner). The first stdout line is the verdict:

  in sync: ...                                     exit 0  every common frame and every end check equal
  instrument broken: ...                           exit 1  hashes equal, an end check differs
  state differs without changing the result: ...   exit 1  a frame differs, K >= 1 end checks, all equal
  first difference: ...                            exit 1  a frame differs, and K = 0 or an end check differs
  not judged: ...                                  exit 2  a malformed line, no hashed frames, region lists
                                                           differ, or no common hashed frame

A refusal (not exactly two arguments, a file that does not exist, is a folder or cannot be read) prints nothing on
stdout, one line on stderr starting "rp_compare: ", and exits 2. Stdout is ASCII with LF line ends on every platform.

The tool opens the two files for reading in binary mode and nothing else: it writes, creates and renames nothing.
"""
import os
import re
import sys

NAME = re.compile(r"[a-z0-9_]+\Z")
KEY = re.compile(r"[a-z0-9_]+\Z")
HEX = re.compile(r"[0-9a-f]{1,16}\Z")
NUMBER = re.compile(r"[0-9]+\Z")


class Refusal(Exception):
    pass


class Malformed(Exception):
    pass


class Hashes:
    """One file, read: its region names, its h lines by (match, frame), its end checks, its counts."""

    def __init__(self):
        self.regions = None      # the regions line's names, a tuple
        self.h = {}              # (match, frame) -> (total, hash, ...) as text
        self.last = None         # the last h line's (match, frame)
        self.ends = {}           # (match, round) -> (winner, life, timer) as text
        self.match_ends = {}     # match -> winner as text
        self.end_lines = 0       # end and match-end lines
        self.incomplete = False  # the file did not end with LF


def read(path):
    """The file's bytes; a Refusal when it does not exist, is a folder or anything else that is not a file, or cannot be read."""
    if os.path.isdir(path):
        raise Refusal(f"{path}: is a folder")
    if not os.path.lexists(path):
        raise Refusal(f"{path}: does not exist")
    if not os.path.isfile(path):
        raise Refusal(f"{path}: is not a file")
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError as e:
        raise Refusal(f"{path}: cannot be read: {e.strerror or e}")


def number(token, what, low):
    if not NUMBER.match(token):
        raise Malformed(f"{what} {token!r} is not a decimal integer")
    value = int(token)
    if value < low:
        raise Malformed(f"{what} {value} is below {low}")
    return value


def key_values(tokens):
    """The <key>=<value> tokens as a dict; Malformed for a token of another shape or a key that occurs twice."""
    out = {}
    for token in tokens:
        key, eq, value = token.partition("=")
        if not eq or not KEY.match(key) or not value:
            raise Malformed(f"{token!r} is not a <key>=<value> token")
        if key in out:
            raise Malformed(f"key {key!r} occurs twice")
        out[key] = value
    return out


def need(values, keys, kind):
    for key in keys:
        if key not in values:
            raise Malformed(f"{kind} line without {key}")


def take(p, n, raw):
    """Check one complete line (without its LF), line number n, and add what it holds to p."""
    if b"\r" in raw:
        raise Malformed("a CR byte")
    text = raw.decode("latin-1")
    tokens = text.split(" ")
    word = tokens[0]
    if n == 1 and word != "regions":
        raise Malformed("the first line is not the regions line")
    if word == "raw":
        return  # for people: skipped whole, whatever follows the word
    if not text:
        raise Malformed("an empty line")
    if "" in tokens:
        raise Malformed("tokens not separated by exactly one space")
    if word == "regions":
        if n != 1:
            raise Malformed("a second regions line")
        names = tokens[1:]
        if not names:
            raise Malformed("no region names")
        for name in names:
            if not NAME.match(name) or name == "total":
                raise Malformed(f"region name {name!r}")
        p.regions = tuple(names)
    elif word == "h":
        if len(tokens) < 3:
            raise Malformed("an h line without match and frame")
        pair = (number(tokens[1], "match", 1), number(tokens[2], "frame", 0))
        rest = tokens[3:]
        cut = next((i for i, t in enumerate(rest) if "=" in t), len(rest))
        hashes = rest[:cut]
        if len(hashes) != 1 + len(p.regions):
            raise Malformed(f"{len(hashes)} hash tokens (<total> and {len(p.regions)} region hashes wanted)")
        for token in hashes:
            if not HEX.match(token):
                raise Malformed(f"hash {token!r} is not 1 to 16 lowercase hex digits")
        key_values(rest[cut:])
        if p.last is not None and pair <= p.last:
            raise Malformed(f"(match, frame) {pair} is not above the previous h line's {p.last}")
        p.last = pair
        p.h[pair] = tuple(hashes)
    elif word == "end":
        if len(tokens) < 3:
            raise Malformed("an end line without match and round")
        pair = (number(tokens[1], "match", 1), number(tokens[2], "round", 1))
        values = key_values(tokens[3:])
        need(values, ("winner", "life", "timer"), "an end")
        if pair in p.ends:
            raise Malformed(f"a second end line for match {pair[0]} round {pair[1]}")
        p.ends[pair] = (values["winner"], values["life"], values["timer"])
        p.end_lines += 1
    elif word == "match-end":
        if len(tokens) < 2:
            raise Malformed("a match-end line without match")
        match = number(tokens[1], "match", 1)
        values = key_values(tokens[2:])
        need(values, ("winner",), "a match-end")
        if match in p.match_ends:
            raise Malformed(f"a second match-end line for match {match}")
        p.match_ends[match] = values["winner"]
        p.end_lines += 1
    else:
        raise Malformed(f"unknown line kind {word!r}")


def parse(data):
    """(Hashes, None) for a well-formed file; (None, (line number, what is wrong)) for the first malformed line."""
    p = Hashes()
    lines = data.split(b"\n")
    if lines[-1] != b"":
        p.incomplete = True  # the text after the last LF is dropped, whatever it holds
    for n, raw in enumerate(lines[:-1], 1):
        try:
            take(p, n, raw)
        except Malformed as e:
            return None, (n, str(e))
    return p, None


def end_checks(one, two):
    """[(label, equal)] in the order: by match, then the match's end lines by round, then its match-end."""
    matches = sorted({m for m, _ in one.ends} | {m for m, _ in two.ends} | set(one.match_ends) | set(two.match_ends))
    out = []
    for m in matches:
        for r in sorted(r for (mm, r) in one.ends if mm == m and (mm, r) in two.ends):
            out.append((f"match {m} round {r}", one.ends[(m, r)] == two.ends[(m, r)]))
        if m in one.match_ends and m in two.match_ends:
            out.append((f"match {m} match-end", one.match_ends[m] == two.match_ends[m]))
    return out


def compare(one, two):
    """(stdout lines, exit code) for two well-formed files (rows 3 to 9 of the format's table)."""
    if not one.h or not two.h:
        return ["not judged: no hashed frames"], 2
    if one.regions != two.regions:
        return ["not judged: region lists differ"], 2
    common = sorted(set(one.h) & set(two.h))
    if not common:
        return ["not judged: no common hashed frames"], 2
    checks = end_checks(one, two)
    k = len(checks)
    end_differs = next((label for label, equal in checks if not equal), None)
    first = next((pair for pair in common if one.h[pair] != two.h[pair]), None)
    lines = []
    if first is None:
        if end_differs is None:
            line = f"in sync: {len(common)} frames in {len({m for m, _ in common})} matches, end checks {k} of {k} equal"
            if len(common) != len(one.h) or len(common) != len(two.h):
                line += f" (common frames only: file 1 has {len(one.h)}, file 2 has {len(two.h)})"
            lines.append(line)
            code = 0
        else:
            lines.append(f"instrument broken: hashes equal, end check differs at {end_differs}")
            code = 1
    else:
        m, f = first
        a, b = one.h[first], two.h[first]
        col = next((i for i in range(1, len(a)) if a[i] != b[i]), 0)
        name = one.regions[col - 1] if col else "total"
        where = f"first difference: match {m} frame {f} region {name}"
        if k >= 1 and end_differs is None:
            lines.append(f"state differs without changing the result: {where}; end checks {k} of {k} equal")
        else:
            lines.append(where)
        after = [pair for pair in common if pair[0] == m and pair[1] >= f]
        d = sum(1 for pair in after if one.h[pair][col] != two.h[pair][col])
        lines.append(f"region {name} differs on {d} of the {len(after)} common frames of match {m} from frame {f} on")
        code = 1
    for i, p in ((1, one), (2, two)):
        lines.append(f"file {i}: {len(p.h)} hashed frames in {len({m for m, _ in p.h})} matches, {p.end_lines} end lines")
    for i, p in ((1, one), (2, two)):
        if p.incomplete:
            lines.append(f"file {i}: incomplete last line dropped")
    return lines, code


def run(args):
    if len(args) != 2:
        raise Refusal(f"takes two files (FILE1 FILE2), got {len(args)} argument{'' if len(args) == 1 else 's'}")
    datas = [read(path) for path in args]
    parsed = []
    for i, data in enumerate(datas, 1):
        p, bad = parse(data)
        if bad:
            return [f"not judged: file {i} line {bad[0]}: {bad[1]}"], 2
        parsed.append(p)
    return compare(*parsed)


def main(argv):
    try:
        lines, code = run(argv)
    except Refusal as e:
        sys.stderr.write(f"rp_compare: {e}\n")
        return 2
    sys.stdout.buffer.write("".join(line + "\n" for line in lines).encode("ascii", "backslashreplace"))
    sys.stdout.flush()
    return code


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
