# The costume library (offline games)

DOA4 Online can list extra costumes for a character, up to 255 in all, beside her own. They come from
folders in the game's user data folder (the folder that holds your saves). Each folder is a *source*;
a text file in it, `manifest.txt`, names the costumes and their files.

The library is used in offline games only. An online session, a netplay recording and a replay keep the
costumes of the normal release.

## Where the files go

```
<user data>/
  doax2_suits/          the DOAX2 swimsuit import (Esc menu, Extras, "Import DOAX2 swimsuits..."); read first
  costumes/
    my_costumes/        a source: any folder name of A-Z a-z 0-9 . _ - (no spaces)
      manifest.txt
      body.tpr
      body.cat
      ...
    more_costumes/
      manifest.txt
      ...
```

Sources are read in this order: `doax2_suits` first, then the folders under `costumes` sorted by name
(byte order, so `B` comes before `a`). Inside a source, costumes keep the manifest's order. A character's
select list shows her own costumes, then the colour costumes, then the library costumes in that order.

A folder under `costumes` with no `manifest.txt` is skipped (the log names it). The game reads the
library once, at start: restart the game after changing it.

## manifest.txt

```
doa4-costumes 1
# a comment
costume <character> <head> <label> <tpr file> <size> <sha1> <cat file> <size> <sha1>
costume <character> own <label> <tpr file> <size> <sha1> <cat file> <size> <sha1> <head tpr file> <size> <sha1> <head cat file> <size> <sha1>
```

- The first line that is not blank and not a comment is `doa4-costumes 1`.
- Words are separated by spaces or tabs. Blank lines and lines starting with `#` are skipped. LF or CRLF
  line ends; a UTF-8 BOM is accepted. The file is at most 1 MiB.
- `character`: the character number, 0 to 24 (the game's character ids). 22 and 23 take no costumes.
- `head`: which head the costume is drawn with. A number picks one of the character's own head parts, in
  the order they first appear among her own costumes (0 is the head of her first costume). A character
  with no separate head parts takes `0`. `own` means the costume brings its own head: then the line has
  four more fields, the head's tpr and cat files.
- `label`: 1 to 32 characters of `A-Z a-z 0-9 . _ -`. It is used in the log only.
- Each file: its name (1 to 64 characters of `A-Z a-z 0-9 . _ -`, not starting with `.`; a plain name
  inside the source folder), its size in bytes, and its SHA-1 as 40 lower-case hex digits. A file whose
  size or SHA-1 differs from the line is refused.

## Format 2 (DOA2U outfits)

A source whose manifest starts with `doa4-costumes 2` holds outfits: DOA2U costumes with one body per underwear and a
second list of head parts (hairstyles, or Leon's glasses). The DOA2U importer writes it; it is not meant to be written
by hand. Words, comments, blank lines, the BOM, line ends and the 1 MiB cap are as in format 1.

```
doa4-costumes 2
file <name> <size> <sha1>
part <character> <part-id> <tpr file> <cat file> <row-name>
outfit <character> <label> <U> <parts>
body <tpr file> <cat file>
body default
package <model tpr file> <role>=<file> [<role>=<file> ...]
```

- `file`: every file the other lines name, declared once, before the first line that names it, with its size and
  SHA-1 (names, sizes and SHA-1s as in format 1). Other lines name files by name only.
- `part`: a head part of one character (0 to 24), shared by every outfit of the source that names it. `part-id`
  follows the label rules and is not `none`; one id per character (two characters may each have a part of the same
  id). `row-name`: 1 to 24 characters of `A-Z 0-9 _`, the row's name in the second list (`_` is drawn as a space).
  A part line comes before the outfits that name it.
- `outfit`: `label` as in format 1; `U` = 1 to 4 underwear bodies; `parts` = a comma list of 1 to 16 entries with no
  spaces, each one of: a `part-id` of the outfit's character in this source, `none` (no part: the body is drawn
  whole; its row is named `NO_GLASSES` for Leon, character 8, and `ORIGINAL` for anyone else), or `retail:<n>` (a
  number of the character's own head parts as format 1's `head`, 0 to 254; its row has no name yet). R = the list's
  length.
- `body`: exactly U body lines follow their outfit line, with no other line between (comments and blank lines aside),
  in underwear order: A, X, Y, Start. `body default` repeats body 0 (so it cannot be the first one).
- `package`: the DOA2U runtime files of one model, the model being the tpr of a `body` or `part` line of this source
  (the line may come anywhere after its `file` lines). Roles: `surface` (required), `arm-roll`, `chains`,
  `head-chains`, `grids`, `accessories`, `materials`, `eyes`, each at most once. One package per model file.
- Records: an outfit has U x R looks; look `v = r * U + u` is body `u` with row `r`'s part. With R = 1 the confirm
  buttons give `u` directly.

### Format 2 skips and refusals

Any line that breaks the grammar skips the whole source, with the line number (`[doa4][LIBRARY] skipped <source>:
line N: ...`). The texts after `line N: `:

| Text | When |
|---|---|
| `a file line has 4 words, this one has N` | |
| `bad file name '<x>'`, `bad size '<x>'`, `bad sha1 '<x>'` | as format 1 |
| `file '<name>' is declared twice (first on line M)` | a second `file` line for one name, even an equal one |
| `file '<name>' has no file line` | a name used before (or without) its `file` line |
| `a part line has 6 words, this one has N` | |
| `bad character '<x>'` | not 0 to 24 |
| `bad part id '<x>'`, `part id 'none' is reserved` | |
| `bad row name '<x>'` | |
| `part '<id>' of character C is declared twice (first on line M)` | |
| `an outfit line has 5 words, this one has N` | |
| `bad label '<x>'`, `bad underwear count '<x>'` | label rules; U not 1 to 4 |
| `bad parts list '<list>'` | an empty entry (`a,,b`, a trailing comma) |
| `a parts list has 1 to 16 entries, this one has N` | |
| `bad retail head 'retail:<x>'` | not 0 to 254 |
| `'<id>' is not a part of character C in this source` | no `part` line of that character with that id before the outfit |
| `outfit '<label>' needs U body lines, it has K` | named at the outfit's line: another line came, or the text ended, before its U bodies |
| `a body line that no outfit asked for` | a body line with no outfit before it, or past U |
| `a body line has 3 words, or 2 for body default; this one has N` | |
| `body default cannot be the first body` | |
| `a package line has at least 3 words, this one has N` | |
| `file '<model>' already has a package (line M)` | a second package for one model file |
| `bad package entry '<x>'` | not `<role>=<file>` |
| `unknown package role '<x>'`, `package role '<x>' named twice` | |
| `a package needs a surface file` | |
| `package model '<x>' is not the tpr of a body or part line` | checked when the text ends, at the package's line |
| `unknown line '<x>'` | any other first word (`costume` too) |

An outfit that passes the grammar is then checked at start, like a format 1 costume, and refused whole by its first
failing check (`[doa4][LIBRARY] refused <source>/<label>: ...`): `character 22 takes no costumes`, `retail:N is not
one of her K head parts`, a body or part file above the size limit, missing, of another size or SHA-1, shorter than 16
bytes or an empty slot's bytes (format 1's texts), then a package file missing or of another size or SHA-1. Each file
of a source is checked once: a bad file shared by several outfits refuses each of them with the same reason.

### Outfit identity

Two outfits with the same files and choices are the same costume. Their identity is the SHA-1 of this text (ASCII, an
LF after every line, numbers in decimal, each sha1 as the file's 40 lower-case hex digits):

```
doa4-outfit-2
character <c>
underwear <U>
rows <R>
body <tpr sha1> <cat sha1>                                    (U lines, in body order; body default = body 0's)
row <tpr sha1> <cat sha1>  |  row none  |  row retail:<n>     (R lines, in row order)
package <role>=<sha1> <role>=<sha1> ...  |  package -         (one line per model: each body in body order, then
                                                               each part row in row order; roles sorted by name)
```

Labels, file names and sizes are not part of it.

### Test cases

`tests/data/library_manifest_cases/` holds format 2 manifests with their expected results (its `README.md` defines
the verdict files). The game's host test and the importer's checks both read it, so both sides agree on what a
manifest means.

## Limits

- One file is at most 134,215,680 bytes (65535 x 2048).
- A character holds at most 255 costumes, counting her own costumes, the Extras boxes, the colour costumes
  and the library together. The game also numbers each costume's model with one byte, so a character whose
  own costumes already use extra model records reaches that limit a few costumes earlier. A costume past a
  limit is refused by name; the ones before it stay.
- A costume that is already listed (same character, same head and the same file contents, whatever its
  name or label) is listed once: the first one stays.
- The costume select list shows 15 rows and scrolls; each row is numbered (COS. 1 to COS. 255).

## Reading the log

The game's log is in the `logs` folder beside the game. Library lines start with `[doa4][LIBRARY]`. At
start the game writes how many costumes it listed:

```
[doa4][LIBRARY] 41 costumes listed (7 colour slots, 34 library; 34 loaded, 0 skipped, 0 refused)
```

A source that cannot be read at all is **skipped**, with the reason:

```
[doa4][LIBRARY] skipped my_costumes: line 3: a costume line has 10 or 16 words, this one has 9
[doa4][LIBRARY] skipped my_costumes: manifest.txt is over 1 MiB
[doa4][LIBRARY] skipped old_costumes: no manifest.txt
[doa4][LIBRARY] skipped my costumes: unsafe folder name
```

One costume that fails a check is **refused** by its source and label; the source's other costumes still
load:

```
[doa4][LIBRARY] refused my_costumes/red_dress: body.tpr is shorter than 16 bytes
[doa4][LIBRARY] refused my_costumes/red_dress: head 9 is not one of her 4 head parts
[doa4][LIBRARY] refused my_costumes/red_dress_2: the same costume as my_costumes/red_dress
[doa4][LIBRARY] my_costumes/blue_dress refused: too many costumes (at most 255); not added
```

Other reasons a costume is refused: a character that takes no costumes ("character 22 takes no
costumes"), a missing file ("body.tpr is missing or in use"), a size that differs from its line
("body.tpr is 1000 bytes, the manifest says 2048"), a SHA-1 that differs ("body.tpr does not match its
checksum"), a file above the size limit, and a file whose bytes are an empty costume slot's ("body.tpr is
an empty slot's bytes").

Each listed costume then gets a line with its place in the list and the file numbers the game uses for it:

```
[doa4][LIBRARY] k 0: my_costumes/red_dress charId 0x5 head 0 files 1640-1643
```
