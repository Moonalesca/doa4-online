"""Text pin for the language live text's window-changed mark (rollback savestate core, T15f F8; R245 Minor 1, ledger
R256).

  py -3 -I tests/tools/test_rb_language_note.py

No host runner compiles src/doa4_language_hooks.cpp (run_language_test.bat and run_np_handoff_test.bat compile only
doa4_language.cpp), so the mark is pinned by text. On this checkout:
  (1) the file holds exactly one doa4::rb::NoteWindowChanged() call, and it is a code line (not a comment);
  (2) the call sits inside the body of OnFrame's `if (... ApplyLiveRequest(...))` block (no request, no call: the
      block runs only when ApplyLiveRequest returned a value), before the block's REXLOG_INFO line;
  (3) the call is inside an `#if defined(DOA4_ROLLBACK)` ... `#endif` pair (the plain exe never sees it; its object
      stays equal to BASE, which the A2 plain-object compare checks);
  (4) "rollback/rb_changed.h" is included, and only inside an `#if defined(DOA4_ROLLBACK)` pair.
Controls: each check is run on a copy of the real text with the thing it guards removed or moved, and must fail there
(the call removed, the guard removed, the call moved out of the if block, the include unguarded).
Prints "N checks, F failures" last; exits 1 on any failure.
"""

import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
PATH = os.path.join(ROOT, "src", "doa4_language_hooks.cpp")

CALL = "doa4::rb::NoteWindowChanged();"
INCLUDE = '#include "rollback/rb_changed.h"'
GUARD_OPEN = re.compile(r"^\s*#\s*if\s+defined\(DOA4_ROLLBACK\)\s*$")
ENDIF = re.compile(r"^\s*#\s*endif\b")
IF_OPEN = re.compile(r"^\s*#\s*if")

checks = 0
failures = 0


def check(name, ok):
    global checks, failures
    checks += 1
    if not ok:
        failures += 1
        print(f"FAIL {name}")


def guarded(lines, index):
    """True when line `index` lies inside an #if defined(DOA4_ROLLBACK) ... #endif pair (nesting followed)."""
    stack = []
    for i in range(index):
        line = lines[i]
        if IF_OPEN.match(line):
            stack.append(bool(GUARD_OPEN.match(line)))
        elif ENDIF.match(line) and stack:
            stack.pop()
    return any(stack)


def in_live_block(lines, index):
    """True when line `index` is inside the braces of the if whose condition calls ApplyLiveRequest, before its
    REXLOG_INFO line."""
    for i in range(index - 1, -1, -1):
        if "ApplyLiveRequest(" in lines[i] and re.match(r"^\s*if\s*\(", lines[i]) and lines[i].rstrip().endswith("{"):
            depth = 0
            for j in range(i, index + 1):
                depth += lines[j].count("{") - lines[j].count("}")
                if j > i and depth <= 0:
                    return False  # the block closed before the call
            later = [k for k in range(index + 1, len(lines)) if "[doa4][LANG] live text" in lines[k]]
            return depth >= 1 and bool(later)
    return False


def verdicts(text):
    """The four checks' results on one text: {name: bool}."""
    lines = text.splitlines()
    calls = [i for i, l in enumerate(lines) if CALL in l and not l.strip().startswith("//")]
    out = {}
    out["(1) one NoteWindowChanged call, in code"] = len(calls) == 1
    out["(2) the call inside the ApplyLiveRequest block"] = len(calls) == 1 and in_live_block(lines, calls[0])
    out["(3) the call inside #if defined(DOA4_ROLLBACK)"] = len(calls) == 1 and guarded(lines, calls[0])
    incs = [i for i, l in enumerate(lines) if l.strip() == INCLUDE]
    out["(4) rb_changed.h included, only under the guard"] = bool(incs) and all(guarded(lines, i) for i in incs)
    return out


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else PATH  # another copy of the file (the RED run on BASE's)
    text = open(path, "rb").read().decode("utf-8")
    real = verdicts(text)
    for name, ok in real.items():
        check("real tree: " + name, ok)

    lines = text.splitlines()
    call_i = next((i for i, l in enumerate(lines) if CALL in l and not l.strip().startswith("//")), None)
    check("precondition: the call line found", call_i is not None)
    if call_i is None:
        print(f"{checks} checks, {failures} failures")
        return 1

    def control(name, mutated, must_fail):
        got = verdicts("\n".join(mutated))
        check(f"control '{name}': {must_fail} fails", not got[must_fail])

    try:
        run_controls(lines, call_i, control)
    except (ValueError, StopIteration) as e:  # a text the controls cannot be built from (no guard, no include)
        check(f"precondition: the control texts could be built ({type(e).__name__})", False)
    print(f"{checks} checks, {failures} failures")
    return 0 if failures == 0 else 1


def run_controls(lines, call_i, control):
    # the call removed
    control("call removed", lines[:call_i] + lines[call_i + 1:], "(1) one NoteWindowChanged call, in code")
    # the guard around the call removed (its #if and #endif lines dropped)
    open_i = max(i for i in range(call_i) if GUARD_OPEN.match(lines[i]))
    end_i = min(i for i in range(call_i, len(lines)) if ENDIF.match(lines[i]))
    control("guard removed", lines[:open_i] + lines[open_i + 1:end_i] + lines[end_i + 1:],
            "(3) the call inside #if defined(DOA4_ROLLBACK)")
    # the call moved before the if block (still guarded: its own #if pair)
    if_i = max(i for i in range(call_i) if "ApplyLiveRequest(" in lines[i])
    rest = lines[:open_i] + lines[end_i + 1:]
    if_j = rest.index(lines[if_i])
    moved = rest[:if_j] + ["#if defined(DOA4_ROLLBACK)", "  " + CALL, "#endif"] + rest[if_j:]
    control("call moved before the if", moved, "(2) the call inside the ApplyLiveRequest block")
    # the include unguarded
    inc_i = next(i for i, l in enumerate(lines) if l.strip() == INCLUDE)
    unguarded = [l for i, l in enumerate(lines) if i not in (inc_i - 1, inc_i, inc_i + 1)]
    unguarded.insert(inc_i - 1, INCLUDE)
    check("precondition: the include's guard pair is the lines around it",
          GUARD_OPEN.match(lines[inc_i - 1]) is not None and ENDIF.match(lines[inc_i + 1]) is not None)
    control("include unguarded", unguarded, "(4) rb_changed.h included, only under the guard")


if __name__ == "__main__":
    sys.exit(main())
