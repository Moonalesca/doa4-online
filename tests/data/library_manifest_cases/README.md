# Library manifest cases

Shared test cases for the costume library's `manifest.txt` parser (`src/doa4_library.cpp`,
`ParseLibraryManifest`; the grammar is in `docs/COSTUME_LIBRARY.md`). Read by the host test
`tests/host/library_host_test.cpp` and by the DOA2U importer's Python checks, so the game and the importer agree
on what a manifest means. Names, sizes and SHA-1s in the cases are made up; no case holds a real game file's hash.

## Files

Each case `<name>` is two files:

- `<name>.manifest.txt`: the manifest text, given to the parser as it is (bytes).
- `<name>.verdict.txt`: the expected result.

Every `.manifest.txt` has its `.verdict.txt` and every `.verdict.txt` its `.manifest.txt`. Besides the cases the
folder holds only this `README.md` and `.gitattributes` (LF on every checkout; `v2_forms.manifest.txt`, which tests
a BOM, CRLF and tabs, is kept byte for byte).

## The verdict format

Plain text, UTF-8 (in practice ASCII), LF line ends. Blank lines and lines starting with `#` are comments. Every
other line is `key=value`: the key runs to the first `=`, the value is the rest of the line (it may hold `=`).
The lines are the parse result written out in the order below; a checker builds the same lines from its own parse
and compares them in order (all of them, or the keys it covers; a key it compares must have exactly this value).

A manifest the parser refuses (the source is skipped):

```
result=skipped
skip_line=<N>        the line number in the error (1-based, every line counted, comments and blank ones too); 0 when
                     the error names no line ("empty manifest")
error=<text>         the parser's error exactly, e.g. "line 7: file 'k1-body.tpr' is declared twice (first on line 2)"
```

A manifest the parser accepts:

```
result=ok
files=<n>                         the distinct files the result names (bodies, parts, package models and role files)
file.<k>=<name> <size> <sha1>     k = 0..n-1, sorted by name (byte order); a name resolved to two different
                                  (size, sha1) pairs would show as two lines
parts=<n>                         every part line, in line order
part.<i>=<character> <id> <tpr> <cat> <row-name>
part.<i>.package=<role>=<file> ...   the part's package roles sorted by role name, or - for none
outfits=<n>                       every outfit, in line order
outfit.<i>=<character> <label> <U> <R>
outfit.<i>.body.<u>=<tpr> <cat>   u = 0..U-1 (body default is written as body 0's files)
outfit.<i>.row.<r>=part <id> <tpr> <cat> <row-name> | none <row-name> | retail <n>
                                  r = 0..R-1 in the list's order; a retail row has no row name
outfit.<i>.record.<v>=body <u> row <r>   v = 0..U*R-1: the look of record v (v = r * U + u)
outfit.<i>.package.<m>=<model> <role>=<file> ... | <model> -
                                  one per model: the bodies in body order, then each part row in row order
outfit.<i>.identity=<40 hex>      the outfit's identity (docs/COSTUME_LIBRARY.md, Format 2), as lower-case hex
```

Format 1 inputs are tested by the host test's own groups (parse, legacy, load); this folder holds format 2 cases.
