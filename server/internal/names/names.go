// Package names holds the player-name rule of the real-online server, the
// Xbox 360 gamertag rule (server limits design 5.5): 1 to 15 bytes, each A-Z,
// a-z, 0-9 or a space, the first byte a letter or a digit, the last byte not a
// space, no two spaces in a row; case is kept. A name is refused when its
// folded form is on a short built-in list, or when its normalized skeleton
// contains a blocked substring.
package names

import (
	_ "embed"
	"errors"
	"fmt"
	"strings"
)

// MaxLen is the longest name (the game's 16-byte field, WIRE.md str15).
const MaxLen = 15

var (
	ErrEmpty   = errors.New("names: empty")
	ErrLength  = errors.New("names: longer than 15 characters")
	ErrChar    = errors.New("names: a character outside A-Z, a-z, 0-9 and single spaces, or a space at the start or end")
	ErrBlocked = errors.New("names: on the refused list")
)

//go:embed blocked.txt
var blockedFile string

var blocked = mustParse(blockedFile)

func mustParse(s string) map[string]bool {
	list, err := parseList(s)
	if err != nil {
		panic(err)
	}
	m := make(map[string]bool, len(list))
	for _, w := range list {
		m[w] = true
	}
	return m
}

// parseList reads one name per line; blank lines and lines starting with #
// are skipped, entries are upper-cased and must be 1-15 bytes of A-Z and 0-9
// (blockedShape): a name is compared to the list folded, so an entry holding
// a space or another byte could never match and is a mistake in the list.
func parseList(s string) ([]string, error) {
	var out []string
	for i, line := range strings.Split(s, "\n") {
		w := strings.ToUpper(strings.TrimSpace(line))
		if w == "" || strings.HasPrefix(w, "#") {
			continue
		}
		if err := blockedShape(w); err != nil {
			return nil, fmt.Errorf("names: blocked.txt line %d: %w", i+1, err)
		}
		out = append(out, w)
	}
	return out, nil
}

// blockedShape checks a list entry: 1-15 bytes, A-Z and 0-9 only.
func blockedShape(s string) error {
	if len(s) == 0 {
		return ErrEmpty
	}
	if len(s) > MaxLen {
		return ErrLength
	}
	for i := 0; i < len(s); i++ {
		c := s[i]
		if !(c >= 'A' && c <= 'Z') && !(c >= '0' && c <= '9') {
			return ErrChar
		}
	}
	return nil
}

// shape checks a name against the gamertag rule, byte by byte: the length,
// then each byte A-Z, a-z, 0-9 or a space, the first byte not a space (a
// letter or a digit: every stored A-Z/0-9 name stays valid; the letter-first
// rule is enforced where the name is typed), the last byte not a space, and no
// two spaces in a row.
func shape(s string) error {
	if len(s) == 0 {
		return ErrEmpty
	}
	if len(s) > MaxLen {
		return ErrLength
	}
	for i := 0; i < len(s); i++ {
		c := s[i]
		if c == ' ' {
			if i == 0 || i == len(s)-1 || s[i-1] == ' ' {
				return ErrChar
			}
			continue
		}
		if !(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9') {
			return ErrChar
		}
	}
	return nil
}

// fold returns s with every space removed and a-z upper-cased: the form the
// blocked list is matched against.
func fold(s string) string {
	b := make([]byte, 0, len(s))
	for i := 0; i < len(s); i++ {
		c := s[i]
		if c == ' ' {
			continue
		}
		if c >= 'a' && c <= 'z' {
			c -= 'a' - 'A'
		}
		b = append(b, c)
	}
	return string(b)
}

// lookalike maps each digit to the letter it is used for; digits with no
// letter use (2) stay as they are.
var lookalike = map[byte]byte{
	'0': 'O', '1': 'I', '3': 'E', '4': 'A', '5': 'S',
	'6': 'G', '7': 'T', '8': 'B', '9': 'G',
}

var lookalikeA = map[byte]byte{
	'4': 'A',
}

func dedup(s string) string {
	out := make([]byte, 0, len(s))
	for i := 0; i < len(s); i++ {
		if len(out) > 0 && out[len(out)-1] == s[i] {
			continue
		}
		out = append(out, s[i])
	}
	return string(out)
}

// skeleton returns the folded name with optional digit lookalikes turned into
// letters, consecutive duplicates collapsed before and after turning PH into F
// (so "PHHGT" becomes "FGT" and "PH4GG 0T" becomes "FAGOT").
func skeleton(s string, digits map[byte]byte) string {
	f := []byte(fold(s))
	if digits != nil {
		for i, c := range f {
			if l, ok := digits[c]; ok {
				f[i] = l
			}
		}
	}
	t := strings.ReplaceAll(dedup(string(f)), "PH", "F")
	return dedup(t)
}

// Anywhere substring rules (user's rule, 2026-12-04: no spelling or work-around
// of the F-word slur, short form included). Shorter patterns use narrower digit
// mapping so fighting-game tags like "KOF 97", "SF6 Top", and "FIFA 6" are not
// turned into "FGT" or "FAG" by 6/9->G and 7->T.
var (
	anywherePlain = []string{"FGT"}
	anywhereShort = []string{"FAG"}
	anywhereFull  = []string{
		"FAGOT", "FGOT", "FHAG", "TOGAF",
		"FOGOT", "FUGOT", "FEGOT", "FIGOT", "FAQOT",
	}
)

func matchesAnywhere(s string) bool {
	plain := skeleton(s, nil)
	for _, w := range anywherePlain {
		if strings.Contains(plain, w) {
			return true
		}
	}
	short := skeleton(s, lookalikeA)
	for _, w := range anywhereShort {
		if strings.Contains(short, w) {
			return true
		}
	}
	full := skeleton(s, lookalike)
	for _, w := range anywhereFull {
		if strings.Contains(full, w) {
			return true
		}
	}
	return false
}

// Check returns nil for an allowed name, otherwise one of ErrEmpty, ErrLength,
// ErrChar, ErrBlocked. The list is matched against the whole name folded
// (spaces removed, letters upper-cased), so "b a d", "Bad" and "B AD" all hit
// an entry "BAD", while a longer name holding a listed word does not. The
// anywhere pieces are matched inside the name's skeleton.
func Check(s string) error {
	if err := shape(s); err != nil {
		return err
	}
	if blocked[fold(s)] {
		return ErrBlocked
	}
	if matchesAnywhere(s) {
		return ErrBlocked
	}
	return nil
}

// Blocked returns the built-in list (only the names package's tests call it).
func Blocked() []string {
	list, _ := parseList(blockedFile)
	return list
}
