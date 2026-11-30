package stats_test

// The store's stats methods (ApplyWrite, ReadViews, AllViews, Board) and the
// rules in package stats. Statuses are WIRE.md W1's literals: 0 done,
// 1 already done, 2 refused.

import (
	"encoding/binary"
	"errors"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"reflect"
	"strings"
	"sync"
	"testing"
	"time"

	"d4ro/internal/stats"
	"d4ro/internal/store"
	"d4ro/internal/wire"
)

func fixedNow() time.Time { return time.Date(2026, 11, 24, 12, 0, 0, 0, time.UTC) }

func open(t *testing.T, dir string) *store.Store {
	t.Helper()
	s, err := store.Open(dir, fixedNow)
	if err != nil {
		t.Fatalf("Open: %v", err)
	}
	return s
}

// players signs in n keys in order (numbers 1..n) with the given names.
func players(t *testing.T, s *store.Store, names ...string) []store.Player {
	t.Helper()
	var ps []store.Player
	for i, n := range names {
		var k [32]byte
		k[0], k[1] = 0x77, byte(i+1)
		p, err := s.SignIn(k, n)
		if err != nil {
			t.Fatalf("SignIn %s: %v", n, err)
		}
		if p.Number != uint32(i+1) {
			t.Fatalf("%s got number %d, want %d", n, p.Number, i+1)
		}
		ps = append(ps, p)
	}
	return ps
}

func xuidOf(n uint32) uint64 { return 0x0009000000000000 + uint64(n) }

func id(n int) (w [16]byte) {
	binary.LittleEndian.PutUint64(w[:], uint64(n))
	w[15] = 0xA5 // never all zero
	return
}

func pI32(pid uint16, op uint8, v int32) wire.Prop {
	p := wire.Prop{PropId: pid, Op: op, Type: 1}
	binary.LittleEndian.PutUint32(p.Raw[:4], uint32(v))
	return p
}

func pI64(pid uint16, op uint8, v int64) wire.Prop {
	p := wire.Prop{PropId: pid, Op: op, Type: 2}
	binary.LittleEndian.PutUint64(p.Raw[:], uint64(v))
	return p
}

func pF64(pid uint16, op uint8, v float64) wire.Prop {
	p := wire.Prop{PropId: pid, Op: op, Type: 3}
	binary.LittleEndian.PutUint64(p.Raw[:], math.Float64bits(v))
	return p
}

func view(vid uint32, ps ...wire.Prop) wire.View { return wire.View{ViewId: vid, Props: ps} }

// statusError is what apply reports for a call that returned an error: not a
// WIRE.md status, so every wantStatus of a decided outcome fails on it.
const statusError = 255

// apply calls ApplyWrite and folds a non-nil error into statusError.
func apply(s *store.Store, writer uint32, w wire.StatsWrite) uint8 {
	st, err := s.ApplyWrite(writer, w)
	if err != nil {
		return statusError
	}
	return st
}

func write(s *store.Store, writer uint32, wid int, views ...wire.View) uint8 {
	return apply(s, writer, wire.StatsWrite{WriteId: id(wid), Xuid: xuidOf(writer), Views: views})
}

// all, readViews and board call the store's reads on an open store; any
// error fails the test.
func all(t *testing.T, s *store.Store, xuid uint64) []wire.View {
	t.Helper()
	vs, err := s.AllViews(xuid)
	if err != nil {
		t.Fatalf("AllViews: %v", err)
	}
	return vs
}

func readViews(t *testing.T, s *store.Store, xuid uint64, ids []uint32) []wire.View {
	t.Helper()
	vs, err := s.ReadViews(xuid, ids)
	if err != nil {
		t.Fatalf("ReadViews: %v", err)
	}
	return vs
}

func board(t *testing.T, s *store.Store, view uint32, rating uint16, mode uint8, start uint32, xuid uint64, rows int) wire.BoardPage {
	t.Helper()
	p, err := s.Board(view, rating, mode, start, xuid, rows)
	if err != nil {
		t.Fatalf("Board: %v", err)
	}
	return p
}

func wantStatus(t *testing.T, what string, got, want uint8) {
	t.Helper()
	if got != want {
		t.Errorf("%s: status %d, want %d", what, got, want)
	}
}

// get returns one stored prop as STATS_READ shows it.
func get(t *testing.T, s *store.Store, xuid uint64, vid uint32, pid uint16) (wire.Prop, bool) {
	t.Helper()
	vs := readViews(t, s, xuid, []uint32{vid})
	if len(vs) != 1 || vs[0].ViewId != vid {
		t.Fatalf("ReadViews(%d) = %+v, want one view %d", vid, vs, vid)
	}
	for _, p := range vs[0].Props {
		if p.PropId == pid {
			return p, true
		}
	}
	return wire.Prop{}, false
}

func wantI64(t *testing.T, s *store.Store, xuid uint64, vid uint32, pid uint16, want int64) {
	t.Helper()
	p, ok := get(t, s, xuid, vid, pid)
	if !ok {
		t.Errorf("view %d prop %d missing, want %d", vid, pid, want)
		return
	}
	if got := int64(binary.LittleEndian.Uint64(p.Raw[:])); p.Type != 2 || got != want {
		t.Errorf("view %d prop %d = type %d value %d, want type 2 value %d", vid, pid, p.Type, got, want)
	}
}

const vA, vB = 0x10, 0x22

// Two sum writes of 5 with different ids give 10.
func TestSumWithTwoIdsAdds(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	wantStatus(t, "first", write(s, 1, 1, view(vA, pI64(3, 1, 5))), 0)
	wantStatus(t, "second", write(s, 1, 2, view(vA, pI64(3, 1, 5))), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 10)
}

// The same id twice gives 5 and status 1; after a reopen the third send of
// that id is still 1 and the value still 5: the applied id was saved in the
// same file write as the value.
func TestRepeatedIdAppliesOnceAcrossReopen(t *testing.T) {
	dir := t.TempDir()
	s := open(t, dir)
	players(t, s, "KASUMI")
	wantStatus(t, "first", write(s, 1, 7, view(vA, pI64(3, 1, 5))), 0)
	wantStatus(t, "repeat", write(s, 1, 7, view(vA, pI64(3, 1, 5))), 1)
	wantI64(t, s, xuidOf(1), vA, 3, 5)
	s.Close()

	s = open(t, dir)
	defer s.Close()
	wantI64(t, s, xuidOf(1), vA, 3, 5)
	wantStatus(t, "after reopen", write(s, 1, 7, view(vA, pI64(3, 1, 5))), 1)
	wantI64(t, s, xuidOf(1), vA, 3, 5)
	wantStatus(t, "a new id after reopen", write(s, 1, 8, view(vA, pI64(3, 1, 5))), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 10)
}

// WIRE.md W4: the last 512 ids are remembered. After 512 the first is still
// known; the 513th makes the 1st forgettable and nothing else.
func TestLast512IdsRemembered(t *testing.T) {
	dir := t.TempDir()
	s := open(t, dir)
	defer s.Close()
	players(t, s, "KASUMI")
	for i := 1; i <= 512; i++ {
		if st := write(s, 1, i, view(vA, pI64(3, 1, 1))); st != 0 {
			t.Fatalf("id %d: status %d", i, st)
		}
	}
	wantStatus(t, "id 1 after 512 ids (still in the window)", write(s, 1, 1, view(vA, pI64(3, 1, 1))), 1)
	wantI64(t, s, xuidOf(1), vA, 3, 512)
	wantStatus(t, "id 513", write(s, 1, 513, view(vA, pI64(3, 1, 1))), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 513)
	s.Close()
	s = open(t, dir) // the window survives a reopen
	defer s.Close()
	for i := 2; i <= 513; i++ {
		if st := write(s, 1, i, view(vA, pI64(3, 1, 1))); st != 1 {
			t.Fatalf("id %d after 513 ids: status %d, want 1 (still remembered)", i, st)
		}
	}
	wantI64(t, s, xuidOf(1), vA, 3, 513)
	wantStatus(t, "id 1 after 513 ids", write(s, 1, 1, view(vA, pI64(3, 1, 1))), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 514)
}

// A write whose second PROP overflows changes neither PROP (status 2), and
// its id is not remembered.
func TestOverflowRefusesTheWholeWrite(t *testing.T) {
	cases := []struct {
		name  string
		views []wire.View
	}{
		{"int64 up, one view", []wire.View{view(vA, pI64(1, 1, 1), pI64(2, 1, 1))}},
		{"int64 up, second view", []wire.View{view(vA, pI64(1, 1, 1)), view(vB, pI64(2, 1, 1))}},
		{"int64 down", []wire.View{view(vA, pI64(1, 1, 1), pI64(4, 1, -1))}},
		{"int32 up", []wire.View{view(vA, pI64(1, 1, 1), pI32(5, 1, 1))}},
		{"int32 down", []wire.View{view(vA, pI64(1, 1, 1), pI32(6, 1, -1))}},
	}
	for _, c := range cases {
		t.Run(c.name, func(t *testing.T) {
			dir := t.TempDir()
			s := open(t, dir)
			defer s.Close()
			players(t, s, "KASUMI")
			wantStatus(t, "setup", write(s, 1, 1,
				view(vA, pI64(1, 0, 100), pI64(2, 0, math.MaxInt64), pI64(4, 0, math.MinInt64),
					pI32(5, 0, math.MaxInt32), pI32(6, 0, math.MinInt32)),
				view(vB, pI64(2, 0, math.MaxInt64))), 0)
			before := all(t, s, xuidOf(1))
			wantStatus(t, "overflowing write", write(s, 1, 2, c.views...), 2)
			if after := all(t, s, xuidOf(1)); !reflect.DeepEqual(before, after) {
				t.Errorf("a refused write changed the stats:\nbefore %+v\nafter  %+v", before, after)
			}
			s.Close()
			s = open(t, dir)
			if after := all(t, s, xuidOf(1)); !reflect.DeepEqual(before, after) {
				t.Errorf("after reopen the stats differ:\nbefore %+v\nafter  %+v", before, after)
			}
			// The refused id was not remembered: a good write with it applies.
			wantStatus(t, "the refused id, now a good write", write(s, 1, 2, view(vA, pI64(1, 1, 1))), 0)
			wantI64(t, s, xuidOf(1), vA, 1, 101)
		})
	}
}

// The last value that fits is accepted (the accept edge of each overflow rule).
func TestSumUpToTheLimitIsAccepted(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	wantStatus(t, "setup", write(s, 1, 1, view(vA, pI64(1, 0, math.MaxInt64-1), pI64(2, 0, math.MinInt64+1),
		pI32(3, 0, math.MaxInt32-1), pI32(4, 0, math.MinInt32+1))), 0)
	wantStatus(t, "to the limits", write(s, 1, 2, view(vA, pI64(1, 1, 1), pI64(2, 1, -1), pI32(3, 1, 1), pI32(4, 1, -1))), 0)
	want := []wire.View{view(vA, pI64(1, 0, math.MaxInt64), pI64(2, 0, math.MinInt64), pI32(3, 0, math.MaxInt32), pI32(4, 0, math.MinInt32))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("AllViews = %+v, want %+v", got, want)
	}
}

// A set after a sum replaces type and value; a sum on a double adds as a
// double; a sum of another type than the stored one is refused.
func TestSetReplacesAndDoubleSums(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	wantStatus(t, "sum", write(s, 1, 1, view(vA, pI64(3, 1, 5))), 0)
	wantStatus(t, "sum", write(s, 1, 2, view(vA, pI64(3, 1, 5))), 0)
	wantStatus(t, "set", write(s, 1, 3, view(vA, pF64(3, 0, 2.5))), 0)
	want := []wire.View{view(vA, pF64(3, 0, 2.5))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after the set: %+v, want %+v (type 3, 2.5)", got, want)
	}
	wantStatus(t, "double sum", write(s, 1, 4, view(vA, pF64(3, 1, 1.25))), 0)
	want = []wire.View{view(vA, pF64(3, 0, 3.75))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after the double sum: %+v, want %+v (3.75)", got, want)
	}
	wantStatus(t, "int sum onto a double", write(s, 1, 5, view(vA, pI64(3, 1, 1))), 2)
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after the refused sum: %+v, want %+v", got, want)
	}
	// R32: a prop named twice in one VIEW counts once, by its last copy and
	// that copy's op (the proof's store and xsession). Stored first: 1=10,
	// 2=20, 3=30. Then sum 2, sum 3 (last copy: 13; both copies would give 15);
	// set 7, sum 1 (21; in turn 8); sum 5, set 4 (4).
	wantStatus(t, "store 10, 20, 30", write(s, 1, 6, view(vB, pI32(1, 0, 10), pI32(2, 0, 20), pI32(3, 0, 30))), 0)
	wantStatus(t, "copies in one view", write(s, 1, 7, view(vB, pI32(1, 1, 2), pI32(1, 1, 3), pI32(2, 0, 7), pI32(2, 1, 1), pI32(3, 1, 5), pI32(3, 0, 4))), 0)
	want = []wire.View{view(vA, pF64(3, 0, 3.75)), view(vB, pI32(1, 0, 13), pI32(2, 0, 21), pI32(3, 0, 4))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after one view's copies: %+v, want %+v (the last copy of each)", got, want)
	}
	// An earlier copy is still checked: a bad one refuses the whole write.
	wantStatus(t, "a bad earlier copy", write(s, 1, 8, view(vB, wire.Prop{PropId: 1, Op: 2, Type: 1}, pI32(1, 1, 1))), 2)
	// Two VIEWs of one view id in one write apply in turn.
	wantStatus(t, "two VIEWs of one id", write(s, 1, 9, view(vB, pI32(1, 1, 1)), view(vB, pI32(1, 1, 1))), 0)
	want = []wire.View{view(vA, pF64(3, 0, 3.75)), view(vB, pI32(1, 0, 15), pI32(2, 0, 21), pI32(3, 0, 4))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after two VIEWs of one id: %+v, want %+v (prop 1 + 2)", got, want)
	}
}

// D8: a write naming another player's xuid is refused whole and its id is not
// remembered.
func TestWriteForAnotherPlayerRefused(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI", "HAYATE")
	w := wire.StatsWrite{WriteId: id(9), Xuid: xuidOf(2), Views: []wire.View{view(vA, pI64(3, 1, 5))}}
	wantStatus(t, "1 writes 2's xuid", apply(s, 1, w), 2)
	for _, n := range []uint32{1, 2} {
		if vs := all(t, s, xuidOf(n)); len(vs) != 0 {
			t.Errorf("player %d holds %+v after a refused write", n, vs)
		}
	}
	// A number with no record cannot write either, even its own xuid.
	w3 := wire.StatsWrite{WriteId: id(9), Xuid: xuidOf(3), Views: w.Views}
	wantStatus(t, "3 (no record) writes its own xuid", apply(s, 3, w3), 2)
	// The id was not remembered: the same id for 1's own xuid applies.
	w.Xuid = xuidOf(1)
	wantStatus(t, "the same id, own xuid", apply(s, 1, w), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 5)
	if vs := all(t, s, xuidOf(2)); len(vs) != 0 {
		t.Errorf("player 2 holds %+v", vs)
	}
	// Ids are per player: 2 may use id 9 too.
	w2 := wire.StatsWrite{WriteId: id(9), Xuid: xuidOf(2), Views: w.Views}
	wantStatus(t, "2 with the same id", apply(s, 2, w2), 0)
	wantI64(t, s, xuidOf(2), vA, 3, 5)
}

// Bad PROPs (op, type, int32 high bytes) refuse the whole write.
func TestBadPropRefused(t *testing.T) {
	high := pI32(2, 0, 1)
	high.Raw[4] = 1
	cases := []struct {
		name   string
		p      wire.Prop
		reason string
	}{
		{"op 2", wire.Prop{PropId: 2, Op: 2, Type: 2}, "op 2"},
		{"type 0", wire.Prop{PropId: 2, Op: 0, Type: 0}, "type 0"},
		{"type 4", wire.Prop{PropId: 2, Op: 0, Type: 4}, "type 4"},
		{"int32 high bytes", high, "high bytes"},
	}
	for _, c := range cases {
		t.Run(c.name, func(t *testing.T) {
			s := open(t, t.TempDir())
			defer s.Close()
			players(t, s, "KASUMI")
			wantStatus(t, c.name, write(s, 1, 1, view(vA, pI64(1, 1, 4), c.p)), 2)
			if vs := all(t, s, xuidOf(1)); len(vs) != 0 {
				t.Errorf("stats after a refused write: %+v", vs)
			}
			// The rule that refused it is the one named.
			_, err := stats.Apply(nil, []wire.View{view(vA, pI64(1, 1, 4), c.p)})
			if !errors.Is(err, stats.ErrRefused) || !strings.Contains(err.Error(), c.reason) {
				t.Errorf("Apply error = %v, want ErrRefused naming %q", err, c.reason)
			}
		})
	}
}

// 64 props a view and 255 views a player fit every reply; one more is refused
// whole.
func TestViewAndPropLimits(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	var ps []wire.Prop
	for i := 1; i <= 63; i++ {
		ps = append(ps, pI32(uint16(i), 0, int32(i)))
	}
	wantStatus(t, "63 props", write(s, 1, 1, view(vA, ps...)), 0)
	wantStatus(t, "the 64th prop", write(s, 1, 2, view(vA, pI32(64, 0, 64))), 0)
	wantStatus(t, "a 65th prop", write(s, 1, 3, view(vA, pI32(65, 0, 65), pI32(1, 0, -1))), 2)
	got := all(t, s, xuidOf(1))
	if len(got) != 1 || len(got[0].Props) != 64 {
		t.Fatalf("after the refused 65th: %d views", len(got))
	}
	if p := got[0].Props[0]; p.PropId != 1 || binary.LittleEndian.Uint32(p.Raw[:4]) != 1 {
		t.Errorf("prop 1 = %+v, want 1 (the refused write changed nothing)", p)
	}
	wantStatus(t, "a set of an existing prop at 64", write(s, 1, 4, view(vA, pI32(64, 0, 640))), 0)

	var vs []wire.View
	for v := uint32(1000); v < 1000+253; v++ {
		vs = append(vs, view(v, pI32(1, 0, 1)))
	}
	wantStatus(t, "253 more views (254)", write(s, 1, 5, vs...), 0)
	wantStatus(t, "the 255th view", write(s, 1, 6, view(5000, pI32(1, 0, 1))), 0)
	wantStatus(t, "a 256th view", write(s, 1, 7, view(5001, pI32(1, 0, 1)), view(vA, pI32(1, 0, -1))), 2)
	if n := len(all(t, s, xuidOf(1))); n != 255 {
		t.Errorf("AllViews holds %d views, want 255", n)
	}
	if p, _ := get(t, s, xuidOf(1), vA, 1); binary.LittleEndian.Uint32(p.Raw[:4]) != 1 {
		t.Errorf("prop 1 changed by the refused 256th view")
	}
	// A view with 0 props is "no row": it changes nothing and adds no view.
	wantStatus(t, "an empty view", write(s, 1, 8, view(5002)), 0)
	if n := len(all(t, s, xuidOf(1))); n != 255 {
		t.Errorf("an empty view added a view: %d", n)
	}
	// Every reply built from these stats marshals (no bound passed).
	_ = wire.Stats{Req: 1, Views: all(t, s, xuidOf(1))}.Marshal()
}

// A player holds at most 5350 props in all, so WELCOME (all views) and STATS
// (any 255 distinct ids) always fit one frame. 5350 = (65514 - 33 - 5*255) / 12:
// a frame body is at most 65535 - 21 (WIRE.md W1: type 1, seq 4, mac 16), a
// WELCOME without views 33 bytes (number 4, xuid 8, ticket 16, port 2,
// heartbeat 1, n_views 1, n_boards 1), a VIEW 5 bytes and a PROP 12.
func TestPlayerPropLimitKeepsRepliesInOneFrame(t *testing.T) {
	if stats.MaxPlayerProps != 5350 {
		t.Errorf("MaxPlayerProps = %d, want 5350", stats.MaxPlayerProps)
	}
	// The constant still matches the wire: 65514 body, 33-byte empty WELCOME.
	if wire.MaxFrameBody != 65514 || len(wire.Welcome{}.Marshal()) != 33 {
		t.Errorf("frame body %d, empty WELCOME %d bytes: MaxPlayerProps must be re-derived", wire.MaxFrameBody, len(wire.Welcome{}.Marshal()))
	}
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	// 255 views holding 5350 props: 80 x 64, then 20, 19, 19, then 172 x 1.
	sizes := []int{}
	for i := 0; i < 80; i++ {
		sizes = append(sizes, 64)
	}
	sizes = append(sizes, 20, 19, 19)
	for i := 0; i < 172; i++ {
		sizes = append(sizes, 1)
	}
	var vs []wire.View
	total := 0
	for i, n := range sizes {
		v := wire.View{ViewId: uint32(100 + i)}
		for p := 1; p <= n; p++ {
			v.Props = append(v.Props, pI32(uint16(p), 0, int32(p)))
		}
		total += n
		vs = append(vs, v)
	}
	if len(vs) != 255 || total != 5350 {
		t.Fatalf("fixture: %d views %d props, want 255 and 5350", len(vs), total)
	}
	wantStatus(t, "255 views, 5350 props", write(s, 1, 1, vs...), 0)
	stored := all(t, s, xuidOf(1))
	// The worst WELCOME (255 views, 5350 props) fits the frame body.
	welcome := wire.Welcome{Number: 1, Xuid: xuidOf(1), Views: stored}.Marshal()
	if len(stored) != 255 || len(welcome) != 65508 || len(welcome) > wire.MaxFrameBody {
		t.Errorf("WELCOME: %d views, %d bytes, want 255 and 65508 (at most %d)", len(stored), len(welcome), wire.MaxFrameBody)
	}
	// The worst STATS (255 distinct stored ids, 5350 props) fits too.
	every := make([]uint32, 255)
	for i := range every {
		every[i] = uint32(100 + i)
	}
	worst := readViews(t, s, xuidOf(1), every)
	statsBody := wire.Stats{Req: 1, Views: worst}.Marshal()
	if len(worst) != 255 || len(statsBody) != 65480 || len(statsBody) > wire.MaxFrameBody {
		t.Errorf("STATS: %d views, %d bytes, want 255 and 65480 (at most %d)", len(worst), len(statsBody), wire.MaxFrameBody)
	}
	wantStatus(t, "a 5351st prop", write(s, 1, 2, view(100+80, pI32(21, 0, 1))), 2)
	wantStatus(t, "a set of an existing prop at the limit", write(s, 1, 3, view(100+80, pI32(20, 0, -20))), 0)
	if n := len(all(t, s, xuidOf(1))); n != 255 {
		t.Errorf("views after the refused 5351st prop: %d", n)
	}
	// The same view asked 255 times is cut where STATS stops fitting: a
	// 64-prop VIEW is 773 bytes, and 5 + 84 x 773 = 64937 fits, 85 do not.
	ids := make([]uint32, 255)
	for i := range ids {
		ids[i] = 100
	}
	got := readViews(t, s, xuidOf(1), ids)
	if len(got) != 84 {
		t.Errorf("ReadViews of one 64-prop view 255 times: %d views, want 84", len(got))
	}
	if b := (wire.Stats{Req: 1, Views: got}).Marshal(); len(b) > wire.MaxFrameBody {
		t.Errorf("STATS of %d bytes", len(b))
	}
	// 255 distinct ids (two of them views the player lacks): all answered.
	for i := range ids {
		ids[i] = uint32(100 + i)
	}
	ids[0], ids[1] = 9000, 9001
	if got := readViews(t, s, xuidOf(1), ids); len(got) != 255 {
		t.Errorf("ReadViews of 255 distinct ids: %d views", len(got))
	}
}

// STATS_READ: one VIEW per asked id in the asked order, an empty one for no
// row; props sorted by id with op 0; an unknown xuid gives empty views.
func TestReadViews(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI", "HAYATE")
	wantStatus(t, "write", write(s, 1, 1, view(9, pI32(7, 1, 70), pI32(2, 0, 20)), view(4, pI64(1, 0, 1))), 0)
	got := readViews(t, s, xuidOf(1), []uint32{9, 5, 4})
	want := []wire.View{view(9, pI32(2, 0, 20), pI32(7, 0, 70)), {ViewId: 5}, view(4, pI64(1, 0, 1))}
	if !reflect.DeepEqual(got, want) {
		t.Errorf("ReadViews = %+v, want %+v", got, want)
	}
	got = readViews(t, s, xuidOf(2), []uint32{9})
	if want := []wire.View{{ViewId: 9}}; !reflect.DeepEqual(got, want) {
		t.Errorf("another player's read = %+v, want %+v", got, want)
	}
	got = readViews(t, s, xuidOf(77), []uint32{9, 4})
	if want := []wire.View{{ViewId: 9}, {ViewId: 4}}; !reflect.DeepEqual(got, want) {
		t.Errorf("an unknown xuid = %+v, want %+v", got, want)
	}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, []wire.View{view(4, pI64(1, 0, 1)), view(9, pI32(2, 0, 20), pI32(7, 0, 70))}) {
		t.Errorf("AllViews = %+v, want views 4 then 9", got)
	}
	if got := all(t, s, xuidOf(2)); len(got) != 0 {
		t.Errorf("AllViews of a player with no stats = %+v", got)
	}
}

const rating = 0x31

func rowsOf(p wire.BoardPage) string {
	var b strings.Builder
	for _, r := range p.Rows {
		fmt.Fprintf(&b, "%d:%d:%s ", r.Rank, r.Xuid-0x0009000000000000, r.Name)
	}
	return strings.TrimSpace(b.String())
}

// Four players rated 30, 10, 30, 20; a fifth has the view without the rating
// prop and a sixth has the rating prop in another view: neither is on the board.
func boardStore(t *testing.T) *store.Store {
	s := open(t, t.TempDir())
	players(t, s, "P1", "P2", "P3", "P4", "P5", "P6")
	for n, r := range map[uint32]int64{1: 30, 2: 10, 3: 30, 4: 20} {
		wantStatus(t, "rating", write(s, n, 1, view(vA, pI64(rating, 0, r), pI32(2, 0, int32(n)))), 0)
	}
	wantStatus(t, "p5", write(s, 5, 1, view(vA, pI32(2, 0, 5))), 0)
	wantStatus(t, "p6", write(s, 6, 1, view(vB, pI64(rating, 0, 99))), 0)
	return s
}

func TestBoardOrderAndPages(t *testing.T) {
	s := boardStore(t)
	defer s.Close()
	page := board(t, s, vA, rating, 0, 1, 0, 10)
	if got, want := rowsOf(page), "1:1:P1 2:3:P3 3:4:P4 4:2:P2"; got != want {
		t.Errorf("top page = %q, want %q (rating down, ties by lower number; 5 and 6 absent)", got, want)
	}
	if page.Total != 4 || page.ViewId != vA || page.RatingProp != rating {
		t.Errorf("page header = view %#x rating %#x total %d, want %#x %#x 4", page.ViewId, page.RatingProp, page.Total, vA, rating)
	}
	wantRow := wire.BoardRow{Rank: 3, Xuid: xuidOf(4), Name: "P4", Props: []wire.Prop{pI32(2, 0, 4), pI64(rating, 0, 20)}}
	if len(page.Rows) == 4 && !reflect.DeepEqual(page.Rows[2], wantRow) {
		t.Errorf("row 3 = %+v, want %+v (the whole view, props by id)", page.Rows[2], wantRow)
	}

	cases := []struct {
		name  string
		mode  uint8
		start uint32
		xuid  uint64
		rows  int
		want  string
	}{
		{"around the player rated 10, rows 2", 1, 0, xuidOf(2), 2, "3:4:P4 4:2:P2"},
		{"around rank 3, rows 2 (the page, not centred)", 1, 0, xuidOf(4), 2, "3:4:P4 4:2:P2"},
		{"around rank 2, rows 3", 1, 0, xuidOf(3), 3, "1:1:P1 2:3:P3 3:4:P4"},
		{"around rank 4, rows 3", 1, 99, xuidOf(2), 3, "4:2:P2"},
		{"around a player not on the board", 1, 1, xuidOf(5), 2, ""},
		{"around an unknown xuid", 1, 1, xuidOf(42), 2, ""},
		{"from rank 3", 0, 3, xuidOf(1), 10, "3:4:P4 4:2:P2"},
		{"from rank 2, rows 1", 0, 2, 0, 1, "2:3:P3"},
		{"from rank 0 (read as 1), rows 2", 0, 0, 0, 2, "1:1:P1 2:3:P3"},
		{"from rank 4", 0, 4, 0, 10, "4:2:P2"},
		{"from rank 5 (past the end)", 0, 5, 0, 10, ""},
		{"mode 2", 2, 1, xuidOf(1), 10, ""},
		{"rows 0", 0, 1, 0, 0, ""},
		{"rows 11", 0, 1, 0, 11, ""},
	}
	for _, c := range cases {
		p := board(t, s, vA, rating, c.mode, c.start, c.xuid, c.rows)
		if got := rowsOf(p); got != c.want || p.Total != 4 {
			t.Errorf("%s: rows %q total %d, want %q total 4", c.name, got, p.Total, c.want)
		}
		_ = wire.Board{Req: 1, Page: p}.Marshal() // never past a wire bound
	}
	// A view nobody has: an empty board.
	if p := board(t, s, 0x99, rating, 0, 1, 0, 10); p.Total != 0 || len(p.Rows) != 0 {
		t.Errorf("empty view: total %d rows %d", p.Total, len(p.Rows))
	}
}

// BOARD_READ rows 11 is refused by the wire layer already; 10 decodes.
func TestBoardReadRows11RefusedByWire(t *testing.T) {
	b := wire.BoardRead{ViewId: vA, RatingProp: rating, Mode: 0, StartRank: 1, Rows: 10}.Marshal()
	if m, err := wire.UnmarshalBoardRead(b); err != nil || m.Rows != 10 {
		t.Fatalf("rows 10: (%+v, %v)", m, err)
	}
	b[len(b)-1] = 11
	if _, err := wire.UnmarshalBoardRead(b); err == nil {
		t.Errorf("rows 11 decoded")
	}
}

// Ratings compare as signed integers and as doubles, not as raw bytes or
// truncated integers.
func TestBoardSignedAndDoubleOrder(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "P1", "P2", "P3", "P4", "P5", "P6", "P7")
	ints := map[uint32]wire.Prop{1: pI64(rating, 0, -1), 2: pI64(rating, 0, 5), 3: pI32(rating, 0, -3), 4: pI32(rating, 0, 4)}
	for n, p := range ints {
		wantStatus(t, "int", write(s, n, 1, view(vA, p)), 0)
	}
	if got, want := rowsOf(board(t, s, vA, rating, 0, 1, 0, 10)), "1:2:P2 2:4:P4 3:1:P1 4:3:P3"; got != want {
		t.Errorf("signed order = %q, want %q", got, want)
	}
	dbl := map[uint32]float64{1: -1.0, 2: -2.0, 3: 2.25, 4: 2.5, 5: math.NaN(), 6: 0.5, 7: 2.5}
	for n, v := range dbl {
		wantStatus(t, "double", write(s, n, 2, view(vB, pF64(rating, 0, v))), 0)
	}
	if got, want := rowsOf(board(t, s, vB, rating, 0, 1, 0, 10)), "1:4:P4 2:7:P7 3:3:P3 4:6:P6 5:1:P1 6:2:P2 7:5:P5"; got != want {
		t.Errorf("double order = %q, want %q (NaN last)", got, want)
	}
}

// Compare across types uses exact values: 2^53+1 (int64) is above 2^53 (double).
func TestCompareMixedTypesExact(t *testing.T) {
	big := pI64(1, 0, 1<<53+1)
	dbl := pF64(1, 0, 1<<53)
	a := stats.Prop{Type: big.Type, Raw: big.Raw}
	b := stats.Prop{Type: dbl.Type, Raw: dbl.Raw}
	if c := stats.Compare(a, b); c != 1 {
		t.Errorf("Compare(2^53+1, 2^53.0) = %d, want 1", c)
	}
	if c := stats.Compare(b, a); c != -1 {
		t.Errorf("Compare(2^53.0, 2^53+1) = %d, want -1", c)
	}
	i := pI32(1, 0, -7)
	if c := stats.Compare(stats.Prop{Type: 1, Raw: i.Raw}, stats.Prop{Type: 2, Raw: pI64(1, 0, -7).Raw}); c != 0 {
		t.Errorf("Compare(int32 -7, int64 -7) = %d, want 0", c)
	}
}

// A save that fails before the rename leaves memory and file as they were and
// does not remember the id.
func TestFailedSaveLeavesNothing(t *testing.T) {
	dir := t.TempDir()
	s := open(t, dir)
	defer s.Close()
	players(t, s, "KASUMI")
	wantStatus(t, "first", write(s, 1, 1, view(vA, pI64(3, 1, 5))), 0)
	tmp := filepath.Join(dir, "players.json.tmp")
	if err := os.Mkdir(tmp, 0o700); err != nil {
		t.Fatal(err)
	}
	// Ruling R27: a save failure is an error, never a status (a status 2
	// would make the game drop a write the disk lost).
	w := wire.StatsWrite{WriteId: id(2), Xuid: xuidOf(1), Views: []wire.View{view(vA, pI64(3, 1, 5)), view(vB, pI64(1, 0, 1))}}
	// R30: the status beside the error is 255, not a WIRE.md status.
	if st, err := s.ApplyWrite(1, w); err == nil || st != 255 {
		t.Errorf("a write whose save failed: (%d, %v), want (255, an error)", st, err)
	}
	if got, want := all(t, s, xuidOf(1)), []wire.View{view(vA, pI64(3, 0, 5))}; !reflect.DeepEqual(got, want) {
		t.Errorf("memory after a failed save = %+v, want %+v", got, want)
	}
	if err := os.Remove(tmp); err != nil {
		t.Fatal(err)
	}
	// The game resends the same write once the disk recovers: it applies once.
	wantStatus(t, "the resend once the save works", apply(s, 1, w), 0)
	wantI64(t, s, xuidOf(1), vA, 3, 10)
	wantStatus(t, "the resend again", apply(s, 1, w), 1)
	wantI64(t, s, xuidOf(1), vA, 3, 10)
	s.Close()
	s = open(t, dir)
	defer s.Close()
	want := []wire.View{view(vA, pI64(3, 0, 10)), view(vB, pI64(1, 0, 1))}
	if got := all(t, s, xuidOf(1)); !reflect.DeepEqual(got, want) {
		t.Errorf("after reopen = %+v, want %+v", got, want)
	}
	wantStatus(t, "the resend after reopen", apply(s, 1, w), 1)
}

// Two writers summing one player's prop at once lose no update.
func TestConcurrentSumsLoseNothing(t *testing.T) {
	s := open(t, t.TempDir())
	defer s.Close()
	players(t, s, "KASUMI")
	const workers, each = 4, 10
	var wg sync.WaitGroup
	for w := 0; w < workers; w++ {
		wg.Add(1)
		go func(w int) {
			defer wg.Done()
			for i := 0; i < each; i++ {
				if st := write(s, 1, 1000*(w+1)+i, view(vA, pI64(3, 1, 1))); st != 0 {
					t.Errorf("worker %d write %d: status %d", w, i, st)
				}
			}
		}(w)
	}
	wg.Wait()
	wantI64(t, s, xuidOf(1), vA, 3, workers*each)
}

// After Close every call answers ErrClosed and no data: a write gets status
// 255 (R30), and reads give no views or page a game could cache as real
// (R31), although the player holds stats and is on a board.
func TestClosedStore(t *testing.T) {
	s := open(t, t.TempDir())
	players(t, s, "KASUMI")
	wantStatus(t, "before close", write(s, 1, 1, view(vA, pI64(rating, 0, 30))), 0)
	if p := board(t, s, vA, rating, 0, 1, 0, 10); p.Total != 1 {
		t.Fatalf("precondition: the board before close has total %d, want 1", p.Total)
	}
	s.Close()
	if st, err := s.ApplyWrite(1, wire.StatsWrite{WriteId: id(2), Xuid: xuidOf(1)}); !errors.Is(err, store.ErrClosed) || st != 255 {
		t.Errorf("write after close: (%d, %v), want (255, ErrClosed)", st, err)
	}
	if vs, err := s.ReadViews(xuidOf(1), []uint32{vA}); !errors.Is(err, store.ErrClosed) || vs != nil {
		t.Errorf("ReadViews after close = (%+v, %v), want (nil, ErrClosed)", vs, err)
	}
	if vs, err := s.AllViews(xuidOf(1)); !errors.Is(err, store.ErrClosed) || vs != nil {
		t.Errorf("AllViews after close = (%+v, %v), want (nil, ErrClosed)", vs, err)
	}
	if p, err := s.Board(vA, rating, 0, 1, 0, 10); !errors.Is(err, store.ErrClosed) || !reflect.DeepEqual(p, wire.BoardPage{}) {
		t.Errorf("Board after close = (%+v, %v), want (zero page, ErrClosed)", p, err)
	}
}
