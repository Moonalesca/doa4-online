// Package names holds the player-name rule of the real-online server
// (design 7.4): A-Z and 0-9, 1 to 15 characters, not in a short built-in list.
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
	ErrChar    = errors.New("names: a character outside A-Z and 0-9")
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
// are skipped, entries are upper-cased and must pass the character rule
// (an entry no name can match is a mistake in the list).
func parseList(s string) ([]string, error) {
	var out []string
	for i, line := range strings.Split(s, "\n") {
		w := strings.ToUpper(strings.TrimSpace(line))
		if w == "" || strings.HasPrefix(w, "#") {
			continue
		}
		if err := shape(w); err != nil {
			return nil, fmt.Errorf("names: blocked.txt line %d: %w", i+1, err)
		}
		out = append(out, w)
	}
	return out, nil
}

// shape checks the length and the characters.
func shape(s string) error {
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

// Check returns nil for an allowed name, otherwise one of ErrEmpty, ErrLength,
// ErrChar, ErrBlocked. The list is matched against the whole name.
func Check(s string) error {
	if err := shape(s); err != nil {
		return err
	}
	if blocked[s] {
		return ErrBlocked
	}
	return nil
}

// Blocked returns the built-in list (for tests and the server's start line).
func Blocked() []string {
	list, _ := parseList(blockedFile)
	return list
}
