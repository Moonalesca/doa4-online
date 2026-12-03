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

// The server's rule is ValidName (plan Global Constraints): 1-15 bytes, each
// A-Z a-z 0-9 or space, the first byte a letter or a digit, the last byte not a
// space, no two spaces in a row. Case is kept.
func TestValidNameRule(t *testing.T) {
	for _, s := range []string{
		"Dwreck",
		"Dw Test 1",
		"a",
		"A1 B2 C3 D4 E5F", // 15 bytes
		"1PLAYER",
		"7 Up",
		// refused by the old A-Z/0-9 rule (TestCheckRefuses rows until the
		// gamertag rule), legal now
		"kasumi",
		"AB C",
		"KASUMi",
	} {
		if err := Check(s); err != nil {
			t.Errorf("Check(%q) = %v, want nil", s, err)
		}
	}
	cases := []struct {
		s    string
		want error
	}{
		{" Dw", ErrChar},        // a space first
		{"Dw ", ErrChar},        // a space last
		{"Dw  Test", ErrChar},   // two spaces in a row
		{" ", ErrChar},          // a space alone
		{"Dw-1", ErrChar},       // punctuation
		{"Dw\tX", ErrChar},      // a tab is not a space
		{"Dw\xc3\xa9", ErrChar}, // "Dwé": UTF-8 bytes, neither in range
		// the bytes just outside the new ranges
		{"A\x60", ErrChar},              // just below a
		{"A\x7b", ErrChar},              // just above z
		{"A\x21", ErrChar},              // just above space
		{"A\x1f", ErrChar},              // just below space
		{"ABCDEFGHIJKLMNOP", ErrLength}, // 16 bytes
		{"", ErrEmpty},
	}
	for _, c := range cases {
		if err := Check(c.s); !errors.Is(err, c.want) {
			t.Errorf("Check(%q) = %v, want %v", c.s, err, c.want)
		}
	}
}

// Every name the old rule accepted (A-Z/0-9, 1-15 bytes) is still accepted, so
// no saved name stops working.
func TestValidNameAcceptsEveryOldName(t *testing.T) {
	var old []byte
	for b := byte('A'); b <= 'Z'; b++ {
		old = append(old, b)
	}
	for b := byte('0'); b <= '9'; b++ {
		old = append(old, b)
	}
	if len(old) != 36 {
		t.Fatalf("built %d one-byte names, want 36", len(old))
	}
	for _, b := range old {
		if err := Check(string(b)); err != nil && !errors.Is(err, ErrBlocked) {
			t.Errorf("Check(%q) = %v, want nil or ErrBlocked", string(b), err)
		}
	}
	for _, s := range []string{"PLAYER1234", "KASUMI", "123456789012345"} {
		if err := Check(s); err != nil {
			t.Errorf("Check(%q) = %v, want nil", s, err)
		}
	}
}

// The list is matched against the name with spaces removed and letters
// upper-cased, so a listed word is refused whatever its case or spacing.
func TestBlockedThroughSpacesAndCase(t *testing.T) {
	list := Blocked()
	if len(list) == 0 {
		t.Fatal("blocked list is empty")
	}
	w := list[0]
	lower := strings.ToLower(w)
	mixed := []byte(lower)
	for i := 0; i < len(mixed); i += 2 {
		mixed[i] = w[i]
	}
	forms := []string{lower, string(mixed)}
	if len(w) >= 2 {
		forms = append(forms, w[:1]+" "+w[1:])
	}
	// Each form differs from the listed entry, so a whole-name lookup of the
	// raw name cannot be what refuses it.
	for _, s := range forms {
		if s == w {
			t.Fatalf("form %q equals the listed entry %q: the test would be vacuous", s, w)
		}
		if err := Check(s); !errors.Is(err, ErrBlocked) {
			t.Errorf("Check(%q) = %v, want ErrBlocked (listed %q)", s, err, w)
		}
	}
}

// blocked.txt entries keep the old A-Z/0-9 shape: an entry holding a space can
// never be what a folded name is compared to, so it is a mistake in the list.
func TestParseListKeepsOldShape(t *testing.T) {
	for _, s := range []string{"ab c\n", "A B\n"} {
		_, err := parseList(s)
		if err == nil {
			t.Errorf("parseList(%q) accepted an entry holding a space", s)
			continue
		}
		if !strings.Contains(err.Error(), "line 1") || !errors.Is(err, ErrChar) {
			t.Errorf("parseList(%q) = %v, want ErrChar naming line 1", s, err)
		}
	}
	got, err := parseList("abc\n")
	if err != nil {
		t.Fatalf("parseList(%q): %v", "abc\n", err)
	}
	if strings.Join(got, ",") != "ABC" {
		t.Errorf("parseList(%q) = %v, want [ABC]", "abc\n", got)
	}
}
