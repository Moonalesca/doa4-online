package store

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"reflect"
	"strings"
	"sync"
	"testing"
	"time"

	"d4ro/internal/wire"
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

// Numbers is how many numbers validNumber admits, counted over 0 to
// MaxNumber+1 (ruling SL-T8c).
func TestNumbersCountsValidNumbers(t *testing.T) {
	n := 0
	for v := uint32(0); v <= MaxNumber+1; v++ {
		if validNumber(v) {
			n++
		}
	}
	if n != Numbers {
		t.Errorf("validNumber admits %d numbers, Numbers is %d", n, Numbers)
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
		// Task 5's fields: stats and applied write ids.
		{"stats view with no props", rec1(`"stats":{"16":{}}`), "no props"},
		{"stats view null", rec1(`"stats":{"16":null}`), "no props"},
		{"stats prop type 4", rec1(`"stats":{"16":{"3":{"type":4,"raw":"0500000000000000"}}}`), "type 4"},
		{"stats prop type 0", rec1(`"stats":{"16":{"3":{"type":0,"raw":"0500000000000000"}}}`), "type 0"},
		{"stats int32 high bytes", rec1(`"stats":{"16":{"3":{"type":1,"raw":"0500000001000000"}}}`), "high bytes"},
		{"stats raw upper-case", rec1(`"stats":{"16":{"3":{"type":2,"raw":"0A00000000000000"}}}`), "raw"},
		{"stats raw short", rec1(`"stats":{"16":{"3":{"type":2,"raw":"0a000000000000"}}}`), "raw"},
		{"stats view id not a number", rec1(`"stats":{"x":{"3":{"type":2,"raw":"0a00000000000000"}}}`), "players.json"},
		{"stats prop id above u16", rec1(`"stats":{"16":{"65536":{"type":2,"raw":"0a00000000000000"}}}`), "players.json"},
		{"stats view of 65 props", rec1(`"stats":{"16":` + propsJSON(65) + `}`), "65 props"},
		{"stats of 256 views", rec1(`"stats":` + viewsJSON(256)), "256 views"},
		{"stats of 5351 props", rec1(`"stats":` + manyPropsJSON(5351)), "5351 props"},
		{"applied id not hex", rec1(`"applied":["zz` + strings.Repeat("0", 30) + `"]`), "applied"},
		{"applied id upper-case", rec1(`"applied":["AA` + strings.Repeat("0", 30) + `"]`), "applied"},
		{"applied id of 15 bytes", rec1(`"applied":["` + strings.Repeat("0", 30) + `"]`), "applied"},
		{"applied ids repeated", rec1(`"applied":["` + appliedHex(1) + `","` + appliedHex(1) + `"]`), "applied"},
		{"applied 513 ids", rec1(`"applied":` + appliedJSON(513)), "applied"},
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

// rec1 is a valid file of one player whose record also holds extra.
func rec1(extra string) string {
	return `{"last_number":1,"keys":{},"players":{"1":{"number":1,"xuid":2533274790395905,"name":"A",` + extra + `}}}`
}

func propsJSON(n int) string {
	var b strings.Builder
	b.WriteString("{")
	for i := 1; i <= n; i++ {
		if i > 1 {
			b.WriteString(",")
		}
		fmt.Fprintf(&b, `"%d":{"type":2,"raw":"0100000000000000"}`, i)
	}
	return b.String() + "}"
}

func viewsJSON(n int) string {
	var b strings.Builder
	b.WriteString("{")
	for i := 1; i <= n; i++ {
		if i > 1 {
			b.WriteString(",")
		}
		fmt.Fprintf(&b, `"%d":{"1":{"type":2,"raw":"0100000000000000"}}`, i)
	}
	return b.String() + "}"
}

// manyPropsJSON is views of 64 props (the last one fewer) holding total props.
func manyPropsJSON(total int) string {
	var b strings.Builder
	b.WriteString("{")
	for v := 1; total > 0; v++ {
		n := min(total, 64)
		total -= n
		if v > 1 {
			b.WriteString(",")
		}
		fmt.Fprintf(&b, `"%d":%s`, v, propsJSON(n))
	}
	return b.String() + "}"
}

func appliedHex(i int) string { return fmt.Sprintf("%032x", i) }

func appliedJSON(n int) string {
	var b strings.Builder
	b.WriteString("[")
	for i := 1; i <= n; i++ {
		if i > 1 {
			b.WriteString(",")
		}
		b.WriteString(`"` + appliedHex(i) + `"`)
	}
	return b.String() + "]"
}

// The accept edges of the new rules: 64 props, 255 views, 512 ids, and a file
// holding all of them opens.
func TestOpenAcceptsStatsAtTheirLimits(t *testing.T) {
	for _, c := range []string{
		rec1(`"stats":{"16":` + propsJSON(64) + `}`),
		rec1(`"stats":` + viewsJSON(255)),
		rec1(`"applied":` + appliedJSON(512)),
		rec1(`"stats":` + manyPropsJSON(5350)),
		rec1(`"stats":{"16":{"3":{"type":1,"raw":"fbffffff00000000"},"4":{"type":3,"raw":"000000000000f8ff"}}},"applied":[]`),
	} {
		dir := t.TempDir()
		if err := os.WriteFile(filepath.Join(dir, "players.json"), []byte(c), 0o600); err != nil {
			t.Fatal(err)
		}
		s, err := Open(dir, fixedNow)
		if err != nil {
			t.Errorf("Open refused a file at the limits: %v\n%.200s", err, c)
			continue
		}
		s.Close()
	}
}

func i64Prop(pid uint16, op uint8, v int64) wire.Prop {
	p := wire.Prop{PropId: pid, Op: op, Type: 2}
	binary.LittleEndian.PutUint64(p.Raw[:], uint64(v))
	return p
}

// A file written by Task 3's code (testdata/task3_players.json, made by
// signing in kA then kB with the code at 993af1c) loads, takes stats, and
// reopens with them.
func TestTask3FileLoads(t *testing.T) {
	src, err := os.ReadFile(filepath.Join("testdata", "task3_players.json"))
	if err != nil {
		t.Fatal(err)
	}
	if bytes.Contains(src, []byte("stats")) || bytes.Contains(src, []byte("applied")) {
		t.Fatalf("the fixture already holds the new fields: it is not Task 3's format")
	}
	dir := t.TempDir()
	if err := os.WriteFile(filepath.Join(dir, "players.json"), src, 0o600); err != nil {
		t.Fatal(err)
	}
	s := mustOpen(t, dir)
	wantPlayer(t, signIn(t, s, kA, "KASUMI"), 1, "KASUMI")
	wantPlayer(t, signIn(t, s, kB, "HAYATE"), 2, "HAYATE")
	if vs, err := s.AllViews(XuidBase + 1); len(vs) != 0 || err != nil {
		t.Errorf("a Task 3 record has views (%+v, %v)", vs, err)
	}
	w := wire.StatsWrite{WriteId: [16]byte{1}, Xuid: XuidBase + 2, Views: []wire.View{{ViewId: 16, Props: []wire.Prop{i64Prop(3, 1, 10)}}}}
	if st, err := s.ApplyWrite(2, w); st != 0 || err != nil {
		t.Fatalf("ApplyWrite on a Task 3 record: (%d, %v)", st, err)
	}
	s.Close()

	s = mustOpen(t, dir)
	defer s.Close()
	want := []wire.View{{ViewId: 16, Props: []wire.Prop{i64Prop(3, 0, 10)}}}
	if got, err := s.AllViews(XuidBase + 2); !reflect.DeepEqual(got, want) || err != nil {
		t.Errorf("after reopen AllViews(2) = (%+v, %v), want %+v", got, err, want)
	}
	if st, err := s.ApplyWrite(2, w); st != 1 || err != nil {
		t.Errorf("the id after reopen: (%d, %v), want 1", st, err)
	}
	wantPlayer(t, signIn(t, s, kC, "HITOMI"), 3, "HITOMI") // last_number kept
	// The record of player 1 (no stats) keeps Task 3's fields only.
	rec := readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any)
	if _, has := rec["stats"]; has {
		t.Errorf("a record without stats writes \"stats\": %v", rec)
	}
	if _, has := rec["applied"]; has {
		t.Errorf("a record without writes writes \"applied\": %v", rec)
	}
}

// The file form of the new fields: stats as view -> prop -> {type, raw hex},
// applied as lower-case hex ids, oldest first.
func TestStatsFileForm(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	signIn(t, s, kA, "KASUMI")
	for i, v := range []int64{-2, 12} {
		w := wire.StatsWrite{WriteId: [16]byte{0xAB, byte(i)}, Xuid: XuidBase + 1, Views: []wire.View{{ViewId: 16, Props: []wire.Prop{i64Prop(3, 1, v)}}}}
		if st, err := s.ApplyWrite(1, w); st != 0 || err != nil {
			t.Fatalf("write %d: (%d, %v)", i, st, err)
		}
	}
	s.Close()
	rec := readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any)
	b, _ := json.Marshal(rec["stats"])
	if got, want := string(b), `{"16":{"3":{"raw":"0a00000000000000","type":2}}}`; got != want {
		t.Errorf("stats = %s, want %s", got, want)
	}
	b, _ = json.Marshal(rec["applied"])
	if got, want := string(b), `["ab000000000000000000000000000000","ab010000000000000000000000000000"]`; got != want {
		t.Errorf("applied = %s, want %s", got, want)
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

// Known says whether a key already has a player (the keys table SignIn reads,
// ruling SL-T3a); Players counts the records. A key whose SignIn made no
// player (store full, failed save) is not Known. A closed store: Known false,
// Players the count it held (SL-T3b).
func TestKnownAndPlayers(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	if s.Known(kA) {
		t.Errorf("new store: Known(kA) = true, want false")
	}
	if got := s.Players(); got != 0 {
		t.Errorf("new store: Players = %d, want 0", got)
	}

	signIn(t, s, kA, "A")
	if !s.Known(kA) {
		t.Errorf("after SignIn(kA): Known(kA) = false, want true")
	}
	if s.Known(kB) {
		t.Errorf("after SignIn(kA): Known(kB) = true, want false")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("after SignIn(kA): Players = %d, want 1", got)
	}

	// A renaming sign-in of a known key makes no new player.
	wantPlayer(t, signIn(t, s, kA, "AA"), 1, "AA")
	if !s.Known(kA) {
		t.Errorf("after renaming kA: Known(kA) = false, want true")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("after renaming kA: Players = %d, want 1", got)
	}

	// Store full: kB's SignIn makes no player, so kB is not Known.
	s.SetMaxPlayers(1)
	if _, err := s.SignIn(kB, "B"); !errors.Is(err, ErrFull) {
		t.Fatalf("SignIn(kB) with MaxPlayers 1 holding kA: %v, want ErrFull", err)
	}
	if s.Known(kB) {
		t.Errorf("after ErrFull: Known(kB) = true, want false")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("after ErrFull: Players = %d, want 1", got)
	}
	s.SetMaxPlayers(DefaultMaxPlayers)

	// A failed save: kC's SignIn makes no player, so kC is not Known.
	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.Mkdir(tmp, 0o700); err != nil { // the temp file cannot be created
		t.Fatal(err)
	}
	if _, err := s.SignIn(kC, "C"); err == nil {
		t.Fatalf("SignIn(kC) saved through a directory")
	}
	if s.Known(kC) {
		t.Errorf("after a failed save: Known(kC) = true, want false")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("after a failed save: Players = %d, want 1", got)
	}
	if err := os.Remove(tmp); err != nil {
		t.Fatal(err)
	}

	// Closed: Known false, Players the count it held.
	if err := s.Close(); err != nil {
		t.Fatal(err)
	}
	if s.Known(kA) {
		t.Errorf("closed store: Known(kA) = true, want false")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("closed store: Players = %d, want 1", got)
	}

	// Reopened from its folder: the file holds kA's player.
	s = mustOpen(t, dir)
	defer s.Close()
	if !s.Known(kA) {
		t.Errorf("reopened: Known(kA) = false, want true")
	}
	if s.Known(kB) {
		t.Errorf("reopened: Known(kB) = true, want false")
	}
	if got := s.Players(); got != 1 {
		t.Errorf("reopened: Players = %d, want 1", got)
	}
}

func TestClaimedPromosLegacyFileLoadsCleanly(t *testing.T) {
	src, err := os.ReadFile(filepath.Join("testdata", "task3_players.json"))
	if err != nil {
		t.Fatal(err)
	}
	if bytes.Contains(src, []byte("claimed_promos")) {
		t.Fatalf("fixture already holds claimed_promos")
	}
	dir := t.TempDir()
	if err := os.WriteFile(filepath.Join(dir, "players.json"), src, 0o600); err != nil {
		t.Fatal(err)
	}
	s := mustOpen(t, dir)
	defer s.Close()

	got, err := s.ClaimedPromos(1)
	if err != nil {
		t.Fatalf("ClaimedPromos(1): %v", err)
	}
	if len(got) != 0 {
		t.Errorf("ClaimedPromos(1) = %v, want empty", got)
	}
}

func TestClaimPromoPersistsAcrossReopen(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	p := signIn(t, s, kA, "KASUMI")

	// Empty claimed_promos is omitted from players.json.
	rec := readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any)
	if _, has := rec["claimed_promos"]; has {
		t.Errorf("record without claims wrote \"claimed_promos\": %v", rec)
	}

	if err := s.ClaimPromo(p.Number, "holiday-2026:popup"); err != nil {
		t.Fatalf("ClaimPromo: %v", err)
	}
	got, err := s.ClaimedPromos(p.Number)
	if err != nil {
		t.Fatalf("ClaimedPromos: %v", err)
	}
	want := []string{"holiday-2026:popup"}
	if !reflect.DeepEqual(got, want) {
		t.Errorf("ClaimedPromos = %v, want %v", got, want)
	}
	if err := s.Close(); err != nil {
		t.Fatal(err)
	}

	rec = readFile(t, dir)["players"].(map[string]any)["1"].(map[string]any)
	b, _ := json.Marshal(rec["claimed_promos"])
	if string(b) != `["holiday-2026:popup"]` {
		t.Errorf("players.json claimed_promos = %s, want [\"holiday-2026:popup\"]", b)
	}

	s = mustOpen(t, dir)
	defer s.Close()
	got, err = s.ClaimedPromos(p.Number)
	if err != nil {
		t.Fatalf("ClaimedPromos after reopen: %v", err)
	}
	if !reflect.DeepEqual(got, want) {
		t.Errorf("ClaimedPromos after reopen = %v, want %v", got, want)
	}
}

func TestClaimPromoIdempotentAndNoDiskWrite(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()
	p := signIn(t, s, kA, "KASUMI")

	if err := s.ClaimPromo(p.Number, "holiday-2026:popup"); err != nil {
		t.Fatalf("first ClaimPromo: %v", err)
	}

	// Block any disk write by occupying players.json.tmp with a directory and
	// counting syncDir calls.
	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.Mkdir(tmp, 0o700); err != nil {
		t.Fatal(err)
	}
	defer os.Remove(tmp)
	syncCalls := 0
	s.syncDir = func(string) error { syncCalls++; return nil }

	if err := s.ClaimPromo(p.Number, "holiday-2026:popup"); err != nil {
		t.Fatalf("duplicate ClaimPromo returned error: %v", err)
	}
	if syncCalls != 0 {
		t.Errorf("duplicate ClaimPromo wrote to disk (%d sync calls)", syncCalls)
	}
	got, err := s.ClaimedPromos(p.Number)
	if err != nil {
		t.Fatalf("ClaimedPromos: %v", err)
	}
	want := []string{"holiday-2026:popup"}
	if !reflect.DeepEqual(got, want) {
		t.Errorf("ClaimedPromos = %v, want %v", got, want)
	}
}

func TestClaimedPromosReturnsDefensiveCopy(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()
	p := signIn(t, s, kA, "KASUMI")

	if err := s.ClaimPromo(p.Number, "holiday-2026:popup"); err != nil {
		t.Fatalf("ClaimPromo: %v", err)
	}
	got, err := s.ClaimedPromos(p.Number)
	if err != nil {
		t.Fatalf("ClaimedPromos: %v", err)
	}
	got[0] = "mutated"
	_ = append(got, "extra")

	got2, err := s.ClaimedPromos(p.Number)
	if err != nil {
		t.Fatalf("ClaimedPromos second call: %v", err)
	}
	want := []string{"holiday-2026:popup"}
	if !reflect.DeepEqual(got2, want) {
		t.Errorf("store state mutated through returned slice: got %v, want %v", got2, want)
	}
}

func TestClaimedPromosAndClaimPromoErrors(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	p := signIn(t, s, kA, "KASUMI")

	if _, err := s.ClaimedPromos(999); !errors.Is(err, ErrNotFound) {
		t.Errorf("ClaimedPromos(999) = %v, want ErrNotFound", err)
	}
	if err := s.ClaimPromo(999, "holiday-2026:popup"); !errors.Is(err, ErrNotFound) {
		t.Errorf("ClaimPromo(999, key) = %v, want ErrNotFound", err)
	}
	if err := s.ClaimPromo(p.Number, ""); !errors.Is(err, ErrPromoKey) {
		t.Errorf("ClaimPromo(p, \"\") = %v, want ErrPromoKey", err)
	}

	// Failed save rolls back in-memory state.
	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.Mkdir(tmp, 0o700); err != nil {
		t.Fatal(err)
	}
	if err := s.ClaimPromo(p.Number, "rollback-me"); err == nil {
		t.Fatalf("ClaimPromo saved through a directory")
	}
	if err := os.Remove(tmp); err != nil {
		t.Fatal(err)
	}
	if got, err := s.ClaimedPromos(p.Number); err != nil || len(got) != 0 {
		t.Errorf("after failed save ClaimedPromos = (%v, %v), want empty", got, err)
	}

	// Closed store returns ErrClosed.
	if err := s.Close(); err != nil {
		t.Fatal(err)
	}
	if _, err := s.ClaimedPromos(p.Number); !errors.Is(err, ErrClosed) {
		t.Errorf("ClaimedPromos after Close = %v, want ErrClosed", err)
	}
	if err := s.ClaimPromo(p.Number, "holiday-2026:popup"); !errors.Is(err, ErrClosed) {
		t.Errorf("ClaimPromo after Close = %v, want ErrClosed", err)
	}
}

func TestBoardExclusionsAndBlockedNames(t *testing.T) {
	dir := t.TempDir()
	s := mustOpen(t, dir)
	defer s.Close()

	p1 := signIn(t, s, kA, "Tears")
	p2 := signIn(t, s, kB, "MoistHoleFaggot")
	p3 := signIn(t, s, kC, "KASUMI")
	p4 := signIn(t, s, kD, "HAYATE")

	writeRating := func(p Player, wid byte, rating int64) {
		t.Helper()
		w := wire.StatsWrite{
			WriteId: [16]byte{wid},
			Xuid:    p.Xuid,
			Views:   []wire.View{{ViewId: 16, Props: []wire.Prop{i64Prop(3, 0, rating)}}},
		}
		if st, err := s.ApplyWrite(p.Number, w); st != 0 || err != nil {
			t.Fatalf("ApplyWrite(%s): (%d, %v)", p.Name, st, err)
		}
	}
	writeRating(p1, 1, 9999)
	writeRating(p2, 2, 5000)
	writeRating(p3, 3, 2000)
	writeRating(p4, 4, 1000)

	// Blocked names are automatically omitted from Board even with no explicit exclusions.
	page, err := s.Board(16, 3, 0, 1, 0, 10)
	if err != nil {
		t.Fatalf("Board: %v", err)
	}
	if page.Total != 3 || len(page.Rows) != 3 {
		t.Fatalf("auto-filter blocked name: total=%d rows=%d, want 3", page.Total, len(page.Rows))
	}
	if page.Rows[0].Name != "Tears" || page.Rows[1].Name != "KASUMI" || page.Rows[2].Name != "HAYATE" {
		t.Fatalf("auto-filter order = %+v", page.Rows)
	}

	// Excluding by name (case-insensitive) removes Tears and keeps ranks contiguous.
	s.SetBoardExclusions(nil, []string{"tears"})
	page, err = s.Board(16, 3, 0, 1, 0, 10)
	if err != nil {
		t.Fatalf("Board after name exclusion: %v", err)
	}
	if page.Total != 2 || len(page.Rows) != 2 ||
		page.Rows[0].Rank != 1 || page.Rows[0].Name != "KASUMI" ||
		page.Rows[1].Rank != 2 || page.Rows[1].Name != "HAYATE" {
		t.Fatalf("after name exclusion: total=%d rows=%+v", page.Total, page.Rows)
	}
	// Mode 1 (around own xuid) for an excluded player returns empty rows with total=2.
	ownPage, err := s.Board(16, 3, 1, 0, p1.Xuid, 10)
	if err != nil {
		t.Fatalf("Board mode 1 excluded: %v", err)
	}
	if ownPage.Total != 2 || len(ownPage.Rows) != 0 {
		t.Errorf("mode 1 for excluded player = total %d rows %d, want total 2 rows 0", ownPage.Total, len(ownPage.Rows))
	}

	// Excluding by player number survives a gamertag rename.
	s.SetBoardExclusions([]uint32{p1.Number}, nil)
	signIn(t, s, kA, "RenamedTears")
	page, err = s.Board(16, 3, 0, 1, 0, 10)
	if err != nil {
		t.Fatalf("Board after number exclusion + rename: %v", err)
	}
	if page.Total != 2 || len(page.Rows) != 2 || page.Rows[0].Name != "KASUMI" || page.Rows[1].Name != "HAYATE" {
		t.Fatalf("after number exclusion + rename: total=%d rows=%+v", page.Total, page.Rows)
	}
}
