package names

import (
	"errors"
	"strings"
	"testing"
)

func TestCheckAccepts(t *testing.T) {
	for _, s := range []string{
		"KASUMI",
		"A",
		"ABCDEFGHIJKLMNO", // 15 characters, the longest allowed
		"Z", "0", "9",     // the edges of both ranges
		"AYANE2",
	} {
		if err := Check(s); err != nil {
			t.Errorf("Check(%q) = %v, want nil", s, err)
		}
	}
}

func TestCheckRefuses(t *testing.T) {
	cases := []struct {
		s    string
		want error
	}{
		{"", ErrEmpty},
		{"ABCDEFGHIJKLMNOP", ErrLength}, // 16 characters
		{"kasumi", ErrChar},
		{"AB C", ErrChar},
		{"KASUMi", ErrChar},
		// the bytes just outside A-Z and 0-9
		{"@", ErrChar}, {"[", ErrChar}, {"/", ErrChar}, {":", ErrChar},
		{"A\x00", ErrChar},
		{"\xc3\x84", ErrChar}, // a UTF-8 letter: two bytes, neither in range
	}
	for _, c := range cases {
		if err := Check(c.s); !errors.Is(err, c.want) {
			t.Errorf("Check(%q) = %v, want %v", c.s, err, c.want)
		}
	}
}

// The length rule counts bytes: 15 bytes of a refused character still fail on
// the character, 16 bytes of an allowed one fail on the length.
func TestCheckLengthBeforeList(t *testing.T) {
	if err := Check(strings.Repeat("A", 16)); !errors.Is(err, ErrLength) {
		t.Errorf("16 x A: %v, want ErrLength", err)
	}
	if err := Check(strings.Repeat("A", 15)); err != nil {
		t.Errorf("15 x A: %v, want nil", err)
	}
}

func TestBlockedList(t *testing.T) {
	list := Blocked()
	if len(list) < 5 {
		t.Fatalf("blocked list has %d entries, want the short built-in list (at least 5)", len(list))
	}
	for _, w := range list {
		if err := Check(w); !errors.Is(err, ErrBlocked) {
			t.Errorf("Check(%q) = %v, want ErrBlocked", w, err)
		}
		// The list is matched whole, not as a part of a longer name, so
		// an innocent name holding a listed word is not refused.
		if len(w) < 15 {
			if err := Check(w + "Q"); err != nil {
				t.Errorf("Check(%q) = %v, want nil (whole-name match only)", w+"Q", err)
			}
		}
	}
}

func TestBlockedFileParsing(t *testing.T) {
	got, err := parseList("# comment\r\nFOO\r\n\r\n  BAR  \nbaz\n")
	if err != nil {
		t.Fatalf("parseList: %v", err)
	}
	want := []string{"FOO", "BAR", "BAZ"}
	if strings.Join(got, ",") != strings.Join(want, ",") {
		t.Errorf("parseList = %v, want %v", got, want)
	}
	if _, err := parseList("FOO BAR\n"); err == nil {
		t.Errorf("parseList accepted an entry no name can match")
	}
}
