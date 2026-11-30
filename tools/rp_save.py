"""rp_save.py: a read-only reader of one DOA4 save record (ups.dat), for the retail DOA ONLINE proof (Task 6, ruling R72).

  py -3 -I tools/rp_save.py money FILE    the unsigned 32-bit big-endian value at file offset 0x108E4, in decimal
  py -3 -I tools/rp_save.py id FILE       "xuid <the 8 bytes at offset 0 as 16 upper-case hex digits>" and
                                          'name "<the UTF-16BE name from offset 8>"' (up to its first zero unit, at most 16
                                          units; a unit outside 0x20-0x7E, the double quote and the backslash are printed
                                          as \\uXXXX)
  py -3 -I tools/rp_save.py diff OLD NEW  one line "0x<first offset, upper-case hex> <length>" per maximal run of differing
                                          bytes over the shorter file's length, in ascending order, then
                                          "size <OLD's length> <NEW's length>" when the lengths differ; "equal" when no
                                          byte differs and the lengths are equal

The layout: ups.dat is a raw dump of one profile record, file offset = 0x7968 + the offset in the record
(notes/research/unlock_findings.md lines 31 to 33); the record starts with an 8-byte id and the profile name in UTF-16BE at
offset 8. The money offset 0x108E4 holds 10000 in the harness save (np_phase0/ud_pristine). The 16-unit bound of the name
is the proof's (a gamertag's 15 characters and its end), not a measured field size.

Exit 0 when the command did its work (diff too, whatever it found). A refusal (no command, an unknown command, a wrong
number of files, a file that does not exist or is a folder, a file too short for the command) prints nothing on stdout,
one line on stderr starting "rp_save: ", and exits 2.

The tool opens the files it is given for reading in binary mode and nothing else: it never writes, creates or renames
anything, and it never walks a folder. It has no guard of its own against a path in the user's save (R72): the caller
gives it only files under the proof's own folders.
"""
import os
import sys

MONEY_AT = 0x108E4
NAME_AT = 8
NAME_UNITS = 16
ID_LENGTH = NAME_AT + 2 * NAME_UNITS  # 40
COMMANDS = {"money": 1, "id": 1, "diff": 2}


class Refusal(Exception):
    pass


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


def need(data, length, path, command):
    if len(data) < length:
        raise Refusal(f"{path}: {len(data)} bytes, {command} needs at least {length} (0x{length:X})")


def money(path):
    data = read(path)
    need(data, MONEY_AT + 4, path, "money")
    return [str(int.from_bytes(data[MONEY_AT:MONEY_AT + 4], "big", signed=False))]


def name_text(data):
    out = []
    for i in range(NAME_UNITS):
        unit = int.from_bytes(data[NAME_AT + 2 * i:NAME_AT + 2 * i + 2], "big")
        if unit == 0:
            break
        if 0x20 <= unit <= 0x7E and unit not in (0x22, 0x5C):
            out.append(chr(unit))
        else:
            out.append(f"\\u{unit:04X}")
    return "".join(out)


def ident(path):
    data = read(path)
    need(data, ID_LENGTH, path, "id")
    return [f"xuid {data[0:8].hex().upper()}", f'name "{name_text(data)}"']


def diff(old_path, new_path):
    old = read(old_path)
    new = read(new_path)
    lines = []
    start = None
    for i in range(min(len(old), len(new))):
        if old[i] != new[i]:
            if start is None:
                start = i
        elif start is not None:
            lines.append(f"0x{start:X} {i - start}")
            start = None
    if start is not None:
        lines.append(f"0x{start:X} {min(len(old), len(new)) - start}")
    if len(old) != len(new):
        lines.append(f"size {len(old)} {len(new)}")
    return lines or ["equal"]


def run(args):
    if not args:
        raise Refusal("no command (money FILE, id FILE or diff OLD NEW)")
    command, files = args[0], args[1:]
    if command not in COMMANDS:
        raise Refusal(f"unknown command {command!r} (money FILE, id FILE or diff OLD NEW)")
    if len(files) != COMMANDS[command]:
        raise Refusal(f"{command} takes {COMMANDS[command]} file{'s' if COMMANDS[command] > 1 else ''}, got {len(files)}")
    if command == "money":
        return money(files[0])
    if command == "id":
        return ident(files[0])
    return diff(files[0], files[1])


def main(argv):
    try:
        lines = run(argv)
    except Refusal as e:
        sys.stderr.write(f"rp_save: {e}\n")
        return 2
    sys.stdout.write("".join(line + "\n" for line in lines))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
