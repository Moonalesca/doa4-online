package store

import (
	"bytes"
	"encoding/hex"
	"encoding/json"
	"errors"
	"os"
	"path/filepath"
	"strings"
	"sync"
	"testing"
	"time"
)

func fixedNow() time.Time { return time.Date(2026, 11, 24, 12, 0, 0, 0, time.UTC) }

// key returns a public key whose hex holds the letters a-f, so a writer that
// used upper-case hex differs from the rule (64 lower-case hex characters).
func key(start byte) (k [32]byte) {
	for i := range k {
		k[i] = start + byte(i)
	}
	return
}

var (
	kA = key(0xA0)
	kB = key(0xB0)
	kC = key(0xC0)
	kD = key(0xD0)
)

func hexOf(k [32]byte) string { return hex.EncodeToString(k[:]) }

func mustOpen(t *testing.T, dir string) *Store {
	t.Helper()
	s, err := Open(dir, fixedNow)
	if err != nil {
		t.Fatalf("Open(%s): %v", dir, err)
	}
	return s
}

func signIn(t *testing.T, s *Store, k [32]byte, name string) Player {
	t.Helper()
	p, err := s.SignIn(k, name)
	if err != nil {
		t.Fatalf("SignIn(%s.., %q): %v", hexOf(k)[:8], name, err)
	}
	return p
}

func wantPlayer(t *testing.T, got Player, number uint32, name string) {
	t.Helper()
	want := Player{Number: number, Xuid: 0x0009000000000000 + uint64(number), Name: name}
	if got != want {
		t.Errorf("player = %+v, want %+v", got, want)
	}
}

// readFile decodes players.json with numbers kept exact.
func readFile(t *testing.T, dir string) map[string]any {
	t.Helper()
	b, err := os.ReadFile(filepath.Join(dir, "players.json"))
	if err != nil {
		t.Fatalf("read players.json: %v", err)
	}
	d := json.NewDecoder(bytes.NewReader(b))
	d.UseNumber()
	var m map[string]any
	if err := d.Decode(&m); err != nil {
		t.Fatalf("players.json is not JSON: %v\n%s", err, b)
	}
	return m
}

func writeJSON(t *testing.T, path string, v any) {
	t.Helper()
	// Indented and unsorted-looking on purpose: the reader must not depend on
	// the writer's own layout.
	b, err := json.MarshalIndent(v, "", "    ")
	if err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(path, b, 0o600); err != nil {
		t.Fatal(err)
	}
}

// Three hops: open, change, reopen, change, reopen, compare. Every save after
// the first renames over an existing players.json (on Windows too).
func TestSignInNumbersAndReopen(t *testing.T) {
	dir := t.TempDir()

	s := mustOpen(t, dir)
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 1, "KASUMI")
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	wantPlayer(t, signIn(t, s, kA, "AYANE"), 1, "AYANE") // known key: 1, not 3; the name updated
	if err := s.Close(); err != nil {
		t.Fatalf("Close: %v", err)
	}
	if _, err := s.SignIn(kC, "X"); !errors.Is(err, ErrClosed) {
		t.Errorf("SignIn after Close = %v, want ErrClosed", err)
	}

	s = mustOpen(t, dir)
	wantPlayer(t, signIn(t, s, kA, "AYANE"), 1, "AYANE")
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI")
	if err := s.Close(); err != nil {
		t.Fatal(err)
	}

	s = mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI")
	wantPlayer(t, signIn(t, s, kA, "AYANE"), 1, "AYANE")
	wantPlayer(t, signIn(t, s, kD, "LEI"), 4, "LEI")

	if _, err := os.Stat(filepath.Join(dir, "players.json.tmp")); !os.IsNotExist(err) {
		t.Errorf("players.json.tmp left behind after a save: %v", err)
	}
}

func TestFileHoldsTwoTablesAndNoKeyInRecords(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	signIn(t, s, kB, "HAYATE")
	signIn(t, s, kA, "AYANE")
	s.Close()

	m := readFile(t, dir)
	keys, ok := m["keys"].(map[string]any)
	if !ok {
		t.Fatalf("players.json has no \"keys\" table: %v", m)
	}
	players, ok := m["players"].(map[string]any)
	if !ok {
		t.Fatalf("players.json has no \"players\" table: %v", m)
	}
	if len(keys) != 2 || len(players) != 2 {
		t.Errorf("tables hold %d keys and %d players, want 2 and 2", len(keys), len(players))
	}
	if got := keys[hexOf(kA)]; got != json.Number("1") {
		t.Errorf("keys[A] = %v, want 1 (keys: %v)", got, keys)
	}
	if got := keys[hexOf(kB)]; got != json.Number("2") {
		t.Errorf("keys[B] = %v, want 2", got)
	}
	rec, ok := players["1"].(map[string]any)
	if !ok {
		t.Fatalf("players[\"1\"] missing: %v", players)
	}
	if rec["number"] != json.Number("1") || rec["xuid"] != json.Number("2533274790395905") || rec["name"] != "AYANE" {
		t.Errorf("players[\"1\"] = %v, want number 1, xuid 2533274790395905 (0x0009000000000001), name AYANE", rec)
	}
	// No record holds a key, in any field, in either case.
	for num, r := range players {
		b, _ := json.Marshal(r)
		low := strings.ToLower(string(b))
		for _, k := range [][32]byte{kA, kB} {
			if strings.Contains(low, hexOf(k)) {
				t.Errorf("record %s holds a public key: %s", num, b)
			}
		}
		for _, f := range []string{"key", "pub", "pubkey"} {
			if _, has := r.(map[string]any)[f]; has {
				t.Errorf("record %s has a field %q", num, f)
			}
		}
	}
}

// The sign-in resolves through "keys": an edited entry moves the key.
func TestKeysTableDecidesTheNumber(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	signIn(t, s, kB, "HAYATE")
	s.Close()

	m := readFile(t, dir)
	m["keys"].(map[string]any)[hexOf(kA)] = 2
	writeJSON(t, filepath.Join(dir, "players.json"), m)

	s = mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 2, "KASUMI")
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI")
}

// Numbers whose low byte is 0 or 255 are never issued (WIRE.md W3).
func TestNumbersSkipLowByte0And255(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()
	for i := 1; i <= 254; i++ {
		var k [32]byte
		k[0], k[1] = byte(i), byte(i>>8)
		if p := signIn(t, s, k, "P"); p.Number != uint32(i) {
			t.Fatalf("sign-in %d got number %d, want %d", i, p.Number, i)
		}
	}
	if p := signIn(t, s, kA, "KASUMI"); p.Number != 257 {
		t.Errorf("after 254 the next number is %d, want 257 (255 and 256 skipped)", p.Number)
	}
	if p := signIn(t, s, kB, "HAYATE"); p.Number != 258 {
		t.Errorf("after 257 the next number is %d, want 258", p.Number)
	}
}

// The second skip window, and "never reissued": the file's last number counts,
// not the highest record (a removed record never frees its number).
func TestNumbersNeverReissuedAndSecondSkip(t *testing.T) {
	dir := t.TempDir()
	writeJSON(t, filepath.Join(dir, "players.json"), map[string]any{
		"last_number": 510,
		"keys":        map[string]any{hexOf(kA): 2},
		"players": map[string]any{
			"2": map[string]any{"number": 2, "xuid": 0x0009000000000002, "name": "KASUMI"},
		},
	})
	s := mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 513, "HAYATE") // 511 (0x1FF) and 512 (0x200) skipped
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 2, "KASUMI")
}

func TestOpenRefusesABrokenFileAndLeavesIt(t *testing.T) {
	cases := []struct {
		name    string
		content string
		needle  string // the field the error must name
	}{
		{"brace", "{", "players.json"},
		{"key to no record", `{"last_number":1,"keys":{"` + hexOf(kA) + `":2},"players":{"1":{"number":1,"xuid":2533274790395905,"name":"A"}}}`, "keys"},
		{"upper-case key", `{"last_number":1,"keys":{"` + strings.ToUpper(hexOf(kA)) + `":1},"players":{"1":{"number":1,"xuid":2533274790395905,"name":"A"}}}`, "keys"},
		{"record under another number", `{"last_number":2,"keys":{},"players":{"1":{"number":2,"xuid":2533274790395906,"name":"A"}}}`, "players"},
		{"wrong xuid", `{"last_number":1,"keys":{},"players":{"1":{"number":1,"xuid":5,"name":"A"}}}`, "xuid"},
		{"last below a record", `{"last_number":1,"keys":{},"players":{"2":{"number":2,"xuid":2533274790395906,"name":"A"}}}`, "last_number"},
		{"name too long", `{"last_number":1,"keys":{},"players":{"1":{"number":1,"xuid":2533274790395905,"name":"ABCDEFGHIJKLMNOP"}}}`, "name"},
		{"number with low byte 255", `{"last_number":255,"keys":{},"players":{"255":{"number":255,"xuid":2533274790396159,"name":"A"}}}`, "number"},
		{"two JSON values", `{"last_number":0,"keys":{},"players":{}}{}`, "more than one"},
		{"null record", `{"last_number":1,"keys":{},"players":{"1":null}}`, "null"},
		{"last above the limit", `{"last_number":16777215,"keys":{},"players":{}}`, "last_number"},
	}
	for _, c := range cases {
		t.Run(c.name, func(t *testing.T) {
			dir := t.TempDir()
			path := filepath.Join(dir, "players.json")
			if err := os.WriteFile(path, []byte(c.content), 0o600); err != nil {
				t.Fatal(err)
			}
			s, err := Open(dir, fixedNow)
			if err == nil {
				s.Close()
				t.Fatalf("Open accepted %s", c.content)
			}
			if !errors.Is(err, ErrCorrupt) || !strings.Contains(err.Error(), c.needle) {
				t.Errorf("Open error = %v, want ErrCorrupt naming %q", err, c.needle)
			}
			b, _ := os.ReadFile(path)
			if string(b) != c.content {
				t.Errorf("players.json changed to %q", b)
			}
			if _, err := os.Stat(path + ".tmp"); !os.IsNotExist(err) {
				t.Errorf("Open wrote players.json.tmp: %v", err)
			}
		})
	}
}

// A leftover players.json.tmp from a killed writer is never read.
func TestLeftoverTmpIgnored(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	s.Close()
	good, _ := os.ReadFile(filepath.Join(dir, "players.json"))

	// 1. A truncated tmp (the killed writer's half file).
	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.WriteFile(tmp, good[:len(good)/2], 0o600); err != nil {
		t.Fatal(err)
	}
	s = mustOpen(t, dir)
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 1, "KASUMI")
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	s.Close()

	// 2. A complete, valid tmp from another store: reading it instead of
	// players.json would make A unknown (a new number) and C known.
	other := t.TempDir()
	o := mustOpen(t, other)
	signIn(t, o, kC, "HITOMI")
	signIn(t, o, kD, "LEI")
	signIn(t, o, key(0x10), "BASS")
	o.Close()
	ob, _ := os.ReadFile(filepath.Join(other, "players.json"))
	if err := os.WriteFile(tmp, ob, 0o600); err != nil {
		t.Fatal(err)
	}
	s = mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 1, "KASUMI")
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI")
	if _, err := os.Stat(tmp); !os.IsNotExist(err) {
		t.Errorf("the save did not replace the leftover tmp: %v", err)
	}
}

// A failed save changes nothing in memory: no key is learned, no number is used.
func TestFailedSaveRollsBack(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()
	signIn(t, s, kA, "KASUMI")
	before, _ := os.ReadFile(filepath.Join(dir, "players.json"))

	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.Mkdir(tmp, 0o700); err != nil { // the temp file cannot be created
		t.Fatal(err)
	}
	if _, err := s.SignIn(kB, "HAYATE"); err == nil {
		t.Fatalf("SignIn saved through a directory")
	}
	if _, err := s.SignIn(kA, "AYANE"); err == nil {
		t.Fatalf("a name change saved through a directory")
	}
	after, _ := os.ReadFile(filepath.Join(dir, "players.json"))
	if !bytes.Equal(before, after) {
		t.Errorf("players.json changed by a failed save")
	}
	if err := os.Remove(tmp); err != nil {
		t.Fatal(err)
	}
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 2, "HITOMI") // 2 was not used up by the failure
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 3, "HAYATE") // B was not learned
	m := readFile(t, dir)
	if got := m["players"].(map[string]any)["1"].(map[string]any)["name"]; got != "KASUMI" {
		t.Errorf("record 1 name = %v, want KASUMI (the failed rename rolled back)", got)
	}
}

// A failure after the rename (the directory sync) is committed: memory keeps
// the change the file already holds, the call succeeds, the error is counted.
func TestSyncFailureAfterRenameIsCommitted(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	calls := 0
	s.syncDir = func(string) error { calls++; return errors.New("injected sync failure") }

	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE") // new key
	wantPlayer(t, signIn(t, s, kA, "AYANE"), 1, "AYANE")   // name change
	if n, err := s.SyncErrors(); n != 2 || calls != 2 || err == nil || !strings.Contains(err.Error(), "injected") {
		t.Errorf("SyncErrors = (%d, %v) after %d calls, want 2 and the injected error", n, err, calls)
	}
	// Memory agrees with the file: B is known (2, not a new 3), C gets 3.
	s.syncDir = func(string) error { return nil }
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI")
	s.Close()
	s = mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kA, "AYANE"), 1, "AYANE")
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	wantPlayer(t, signIn(t, s, kD, "LEI"), 4, "LEI")
	if rec := readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any); rec["name"] != "AYANE" {
		t.Errorf("record 1 name = %v, want AYANE", rec["name"])
	}
}

// Several goroutines signing in distinct keys get distinct numbers 1..N, and
// the file holds all of them.
func TestConcurrentSignIn(t *testing.T) {
	const workers, each = 8, 12
	dir := t.TempDir()
	s := mustOpen(t, dir)
	type got struct {
		k   [32]byte
		p   Player
		err error
	}
	out := make(chan got, workers*each)
	var wg sync.WaitGroup
	for w := 0; w < workers; w++ {
		wg.Add(1)
		go func(w int) {
			defer wg.Done()
			for i := 0; i < each; i++ {
				var k [32]byte
				k[0], k[1], k[2] = 0x5C, byte(w), byte(i)
				p, err := s.SignIn(k, "P")
				out <- got{k, p, err}
			}
		}(w)
	}
	wg.Wait()
	close(out)
	seen := map[uint32][32]byte{}
	byKey := map[[32]byte]uint32{}
	for g := range out {
		if g.err != nil {
			t.Fatalf("SignIn: %v", g.err)
		}
		if other, dup := seen[g.p.Number]; dup {
			t.Fatalf("number %d issued to two keys (%x.., %x..)", g.p.Number, other[:3], g.k[:3])
		}
		seen[g.p.Number] = g.k
		byKey[g.k] = g.p.Number
	}
	for n := uint32(1); n <= workers*each; n++ {
		if _, ok := seen[n]; !ok {
			t.Errorf("number %d not issued (want exactly 1..%d)", n, workers*each)
		}
	}
	s.Close()
	s = mustOpen(t, dir)
	defer s.Close()
	for k, n := range byKey {
		if p := signIn(t, s, k, "P"); p.Number != n {
			t.Fatalf("after reopen key %x.. is %d, want %d", k[:3], p.Number, n)
		}
	}
	keys := readFile(t, dir)["keys"].(map[string]any)
	if len(keys) != workers*each {
		t.Errorf("file holds %d keys, want %d", len(keys), workers*each)
	}
}

// W4: players stored, default 100000; a new key past the limit is ErrFull,
// a known key still signs in.
func TestStoreFull(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()
	if got := s.MaxPlayers(); got != 100000 {
		t.Errorf("default MaxPlayers = %d, want 100000 (WIRE.md W4)", got)
	}
	s.SetMaxPlayers(2)
	signIn(t, s, kA, "KASUMI")
	signIn(t, s, kB, "HAYATE")
	if _, err := s.SignIn(kC, "HITOMI"); !errors.Is(err, ErrFull) {
		t.Errorf("third key with MaxPlayers 2: %v, want ErrFull", err)
	}
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 1, "KASUMI")
}

// The last number (16,777,214, WIRE.md W3) is issued; after it a new key is
// ErrFull and a known key still signs in.
func TestNumbersRunOut(t *testing.T) {
	dir := t.TempDir()
	writeJSON(t, filepath.Join(dir, "players.json"), map[string]any{
		"last_number": 16777213,
		"keys":        map[string]any{},
		"players":     map[string]any{},
	})
	s := mustOpen(t, dir)
	defer s.Close()
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 16777214, "KASUMI")
	if _, err := s.SignIn(kB, "HAYATE"); !errors.Is(err, ErrFull) {
		t.Errorf("a new key after 16777214: %v, want ErrFull", err)
	}
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 16777214, "KASUMI")
}

func TestSignInRefusesANameTheWireCannotCarry(t *testing.T) {
	s := mustOpen(t, t.TempDir())
	defer s.Close()
	for _, n := range []string{"", "ABCDEFGHIJKLMNOP"} {
		if _, err := s.SignIn(kA, n); !errors.Is(err, ErrName) {
			t.Errorf("SignIn name %q: %v, want ErrName", n, err)
		}
	}
	wantPlayer(t, signIn(t, s, kA, "ABCDEFGHIJKLMNO"), 1, "ABCDEFGHIJKLMNO")
}

// The record's created time comes from the injected clock.
func TestCreatedFromInjectedClock(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	s.Close()
	rec := readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any)
	if rec["created"] != "2026-11-24T12:00:00Z" {
		t.Errorf("created = %v, want 2026-11-24T12:00:00Z", rec["created"])
	}
}
