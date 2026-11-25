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
