"""Turns the real-online wire vectors (server/testdata/wire_vectors.json, written by the Go server's wire package) into
tests/host/rpo_wire_vectors.inc, the table the game's C++ codec test (tests/host/rpo_wire_host_test.cpp) reads.

  py -3 -I tools/rpo_vectors_to_inc.py server/testdata/wire_vectors.json tests/host/rpo_wire_vectors.inc

Reads only the JSON file it is given and writes only the .inc file it is given (whole, LF line endings, only after the
whole text was built). The JSON may have CRLF or LF line endings (a Windows checkout can turn LF into CRLF): the output
is the same byte for byte.

Each message entry becomes one row {name, side, type, hex, fields, extra}: the entry's bytes as lower-case hex, its
"fields" (and "extra", empty when absent) as compact JSON text in the file's own key order (the wire order), so the
C++ test compares a decoded message with the Go side's field values, not with a second reading of WIRE.md.

The "handshake" entry is not a message body (WIRE.md, ledger R9): its hex is a whole framed PING (seq 1 from the
client). It is left out of the message rows and becomes two frame rows instead: its PING frame (key K) and its HELLO
frame (the zero mac, key empty). Its seeds and derived keys are Task 1's (rpo_crypto) test, not this table's.

The tool test test_rpo_wire_vectors_inc in tests/tools/test_np_tools.py checks that the .inc in the tree equals a
fresh generation, so the two sides cannot drift.
"""
import json
import re
import sys

HEX = re.compile(r"(?:[0-9a-f]{2})*")
CHUNK = 96  # characters of one string literal piece (adjacent literals are joined by the compiler)


class VectorError(Exception):
    pass


def c_string(text):
    """`text` (ASCII) as one or more adjacent C++ string literals, split every CHUNK characters of the source text."""
    if any(ord(c) < 0x20 or ord(c) > 0x7E for c in text):
        raise VectorError("text holds a byte outside 0x20-0x7E: %r" % text)
    if not text:
        return '""'
    pieces = []
    for i in range(0, len(text), CHUNK):
        part = text[i:i + CHUNK].replace("\\", "\\\\").replace('"', '\\"')
        pieces.append('"' + part + '"')
    return "\n        ".join(pieces)


def compact(value):
    return json.dumps(value, separators=(",", ":"), ensure_ascii=True)


def need_hex(entry, key, value):
    if not isinstance(value, str) or not HEX.fullmatch(value):
        raise VectorError("%s: %s is not lower-case hex" % (entry, key))
    return value


def need_int(entry, key, value, lo, hi):
    if not isinstance(value, int) or isinstance(value, bool) or not lo <= value <= hi:
        raise VectorError("%s: %s is not an integer in %d..%d" % (entry, key, lo, hi))
    return value


def generate(raw):
    """The .inc text (str, LF line endings) for the vector file's bytes `raw`."""
    text = raw.decode("utf-8-sig")
    entries = json.loads(text)  # CR and LF between tokens are both JSON whitespace
    if not isinstance(entries, list) or not entries:
        raise VectorError("the vector file is not a non-empty JSON array")
    names = set()
    messages, frames = [], []
    for e in entries:
        if not isinstance(e, dict) or not isinstance(e.get("name"), str) or not e["name"]:
            raise VectorError("an entry without a name")
        name = e["name"]
        if name in names:
            raise VectorError("%s: name repeated" % name)
        names.add(name)
        side = e.get("side")
        if side not in ("tcp", "udp"):
            raise VectorError("%s: side %r" % (name, side))
        typ = need_int(name, "type", e.get("type"), 0, 255)
        hx = need_hex(name, "hex", e.get("hex"))
        fields = e.get("fields")
        if not isinstance(fields, dict):
            raise VectorError("%s: fields is not an object" % name)
        if name == "handshake":
            f = fields
            k = need_hex(name, "K", f.get("K"))
            if len(k) != 64:
                raise VectorError("handshake: K is not 32 bytes")
            dirb = need_int(name, "ping_dir", f.get("ping_dir"), 0, 255)
            seq = need_int(name, "ping_seq", f.get("ping_seq"), 0, 0xFFFFFFFF)
            ping = need_hex(name, "ping_frame", f.get("ping_frame"))
            if ping != hx:
                raise VectorError("handshake: hex is not its ping_frame")
            frames.append(("handshake.ping_frame", dirb, seq, typ, k, "", ping))
            hello_body = need_hex(name, "hello_body", f.get("hello_body"))
            hello_frame = need_hex(name, "hello_frame", f.get("hello_frame"))
            # HELLO is type 1, the client's first frame (seq 1), sent before the key exists (the zero mac).
            frames.append(("handshake.hello_frame", dirb, 1, 1, "", hello_body, hello_frame))
            continue
        extra = e.get("extra")
        if extra is not None and not isinstance(extra, dict):
            raise VectorError("%s: extra is not an object" % name)
        messages.append((name, side, typ, hx, compact(fields), compact(extra) if extra is not None else ""))
    if not any(n == "handshake" for n in names):
        raise VectorError("no handshake entry")

    out = [
        "// Generated by tools/rpo_vectors_to_inc.py from server/testdata/wire_vectors.json: do not edit by hand.",
        "// Regenerate: py -3 -I tools/rpo_vectors_to_inc.py server/testdata/wire_vectors.json tests/host/rpo_wire_vectors.inc",
        "// tests/tools/test_np_tools.py (test_rpo_wire_vectors_inc) checks that this file equals a fresh generation.",
        "// The \"handshake\" entry is not a message body (its hex is a whole framed PING, WIRE.md, ledger R9): it is not a",
        "// message row; its PING frame (key K) and its HELLO frame (empty key: the zero mac) are the two frame rows.",
        "",
        "// {name, side, type, hex, fields (compact JSON, the file's key order), extra (compact JSON or empty)}",
        "static const MessageVector kMessageVectors[] = {",
    ]
    for name, side, typ, hx, fields, extra in messages:
        out.append("    {%s, %s, %d," % (c_string(name), c_string(side), typ))
        out.append("        %s," % c_string(hx))
        out.append("        %s," % c_string(fields))
        out.append("        %s}," % c_string(extra))
    out.append("};")
    out.append("")
    out.append("// {name, dir, seq, type, key hex (empty: the zero mac), body hex, frame hex}")
    out.append("static const FrameVector kFrameVectors[] = {")
    for name, dirb, seq, typ, key, body, frame in frames:
        out.append("    {%s, 0x%02X, %d, %d," % (c_string(name), dirb, seq, typ))
        out.append("        %s," % c_string(key))
        out.append("        %s," % c_string(body))
        out.append("        %s}," % c_string(frame))
    out.append("};")
    out.append("")
    return "\n".join(out)


def main(argv):
    if len(argv) != 3:
        print("usage: py -3 -I tools/rpo_vectors_to_inc.py <wire_vectors.json> <out .inc>", file=sys.stderr)
        return 2
    with open(argv[1], "rb") as f:
        raw = f.read()
    try:
        text = generate(raw)
    except (VectorError, ValueError) as e:
        print("rpo_vectors_to_inc: %s" % e, file=sys.stderr)
        return 1
    with open(argv[2], "wb") as f:
        f.write(text.encode("ascii"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
