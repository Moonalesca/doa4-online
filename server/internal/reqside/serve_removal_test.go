package reqside

import (
	"net/netip"
	"testing"
	"time"

	"d4ro/internal/rooms"
	"d4ro/internal/wire"
)

// Ledger R55: every removal of a room clears its sid's snapshot, whether or not
// anyone is told; EndpointChanged re-sends only the room the number is in now.

func (se *senv) sentState(sid [8]byte) (kept, removed, hasSnap bool) {
	se.srv.mu.Lock()
	defer se.srv.mu.Unlock()
	ss, ok := se.srv.sent[sid]
	if !ok {
		return false, false, false
	}
	return true, ss.removed, ss.snap != nil
}

func (se *senv) sentLen() int {
	se.srv.mu.Lock()
	defer se.srv.mu.Unlock()
	return len(se.srv.sent)
}

// endpointResendsOnly calls EndpointChanged(host) n times and requires every
// MEMBERS both members get to be the live room's.
func endpointResendsOnly(t *testing.T, se *senv, host, joiner *sclient, live [8]byte, n int) {
	t.Helper()
	se.eps.Store(host.w.Number, netip.MustParseAddrPort("10.1.2.3:4567"))
	for i := 0; i < n; i++ {
		se.srv.EndpointChanged(host.w.Number)
		for _, c := range []*sclient{host, joiner} {
			if m := members(t, c.next()); m.Sid != live || len(m.Members) != 2 {
				t.Fatalf("EndpointChanged(host) call %d: player %d got MEMBERS of sid %x with %d members, want the live room %x",
					i+1, c.w.Number, m.Sid, len(m.Members), live)
			}
		}
	}
	host.sentinel("after the re-sends")
	joiner.sentinel("after the re-sends")
}

var sidOld = [8]byte{'O', 'L', 'D'}

// A host deletes a room nobody else is in (Delete tells nobody): the sid is
// recorded as removed with no snapshot, and the host's later re-sends go to
// its live room only.
func TestSoloDeleteClearsSnapshot(t *testing.T) {
	se := newServeEnv(t, nil)
	a := se.signIn("KASUMI", 0x10, signOpt{})
	b := se.signIn("HAYATE", 0x20, signOpt{})
	a.create(sidOld)
	seq := a.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sidOld}.Marshal())
	if st := ack(t, a.next(), seq); st != 0 {
		t.Fatalf("solo delete: status %d", st)
	}
	if kept, removed, snap := se.sentState(sidOld); !kept || !removed || snap {
		t.Errorf("after a solo delete sent[old]: kept %v removed %v snapshot %v, want a removal with no snapshot", kept, removed, snap)
	}
	a.create(sidA)
	b.join(sidA)
	members(t, a.next())
	endpointResendsOnly(t, se, a, b, sidA, 40)
}

// 300 solo create/delete cycles with expiry ticks leave s.sent bounded by the
// live room plus removals younger than the prune age.
func TestSoloCyclesKeepSentBounded(t *testing.T) {
	se := newServeEnv(t, nil)
	a := se.signIn("KASUMI", 0x10, signOpt{})
	b := se.signIn("HAYATE", 0x20, signOpt{})
	a.create(sidA)
	b.join(sidA)
	members(t, a.next())
	c := se.signIn("HITOMI", 0x30, signOpt{}) // in no room
	for i := 0; i < 300; i++ {
		sid := [8]byte{'G', byte(i), byte(i >> 8)}
		c.create(sid)
		seq := c.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sid}.Marshal())
		if st := ack(t, c.next(), seq); st != 0 {
			t.Fatalf("cycle %d delete: status %d", i, st)
		}
		se.advance(time.Second) // one expiry tick (and prune) per cycle
	}
	// Live: sidA. Removed and not yet pruned: those deleted less than 60 s
	// before the last tick (60 at one per second, 61 at the boundary).
	if n := se.sentLen(); n > 1+61 {
		t.Fatalf("s.sent holds %d entries after 300 solo create/delete cycles, want at most 62", n)
	}
	if kept, _, snap := se.sentState(sidA); !kept || !snap {
		t.Fatalf("the live room's snapshot is gone")
	}
}

// A solo room's expiry is recorded the same way (its host is told ROOM_GONE).
func TestSoloExpiryClearsSnapshot(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) { c.Rooms.Expiry = 15 * time.Second })
	a := se.signIn("KASUMI", 0x10, signOpt{})
	b := se.signIn("HAYATE", 0x20, signOpt{})
	a.create(sidOld)
	se.advance(15 * time.Second)
	if g, err := wire.UnmarshalRoomGone(a.expect(wire.TypeRoomGone).Body); err != nil || g.Sid != sidOld || g.Reason != rooms.ReasonExpired {
		t.Fatalf("ROOM_GONE %+v %v", g, err)
	}
	if kept, removed, snap := se.sentState(sidOld); !kept || !removed || snap {
		t.Fatalf("after a solo expiry sent[old]: kept %v removed %v snapshot %v", kept, removed, snap)
	}
	a.create(sidA)
	b.join(sidA)
	members(t, a.next())
	endpointResendsOnly(t, se, a, b, sidA, 40)
}
