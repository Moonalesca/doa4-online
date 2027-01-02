package reqside

// "Signed in elsewhere" over real TCP. A socket closed while the client's data
// is unread, or that gets data after the close, answers with a reset, and a
// Windows client then loses a REPLACED it has not read yet: it signs in again
// and throws the newer session out. A net.Pipe has no resets, so these tests
// use loopback sockets.

import (
	"net"
	"sync"
	"testing"
	"time"

	"d4ro/internal/wire"
)

// tcpSignIn signs a client in over a loopback TCP connection and returns it
// with the server's conn.
func (se *senv) tcpSignIn(name string, seed byte) (*client, *conn) {
	se.t.Helper()
	ln, err := net.Listen("tcp4", "127.0.0.1:0")
	if err != nil {
		se.t.Fatal(err)
	}
	defer ln.Close()
	cEnd, err := net.Dial("tcp4", ln.Addr().String())
	if err != nil {
		se.t.Fatal(err)
	}
	se.t.Cleanup(func() { cEnd.Close() })
	sEnd, err := ln.Accept()
	if err != nil {
		se.t.Fatal(err)
	}
	se.ln.ch <- sEnd
	c := newClient(se.t, cEnd, seed)
	w := c.signInFully(se.env, name)
	var sc *conn
	se.waitFor("the TCP session's registration", func() bool {
		se.srv.mu.Lock()
		defer se.srv.mu.Unlock()
		if p := se.srv.players[w.Number]; p != nil {
			sc = p.cur
		}
		return sc != nil
	})
	return c, sc
}

// put writes one client frame; the write may fail on a connection that is gone.
func (c *client) put(typ uint8, body []byte) {
	c.sendSeq++
	wire.WriteFrame(c.conn, c.key[:], wire.DirClient, wire.Frame{Type: typ, Seq: c.sendSeq, Body: body})
}

// wantReplaced asserts that the client's next bytes are REPLACED (server seq 3)
// and then a clean end, no reset.
func (c *client) wantReplaced() {
	c.t.Helper()
	c.conn.SetReadDeadline(time.Now().Add(5 * time.Second)) // only wrong code can run into it
	f, err := wire.ReadFrame(c.conn, c.key[:], wire.DirServer, 3)
	if err != nil || f.Type != wire.TypeReplaced {
		c.t.Fatalf("the older client read (%+v, %v), want REPLACED", f, err)
	}
	c.wantClosed()
}

// waitEnded waits for the end of number n's older session, as waitEnd.
func (se *senv) waitEnded(n uint32) {
	se.t.Helper()
	select {
	case got := <-se.ended:
		if got != n {
			se.t.Fatalf("player %d ended, want %d", got, n)
		}
	case <-time.After(5 * time.Second):
		se.t.Fatal("the older session did not end in 5 s")
	}
}

// waitEnd waits for ch in real time; only wrong code can run into the limit.
func waitEnd(t *testing.T, what string, ch <-chan struct{}) {
	t.Helper()
	select {
	case <-ch:
	case <-time.After(5 * time.Second):
		t.Fatalf("%s: not in 5 s", what)
	}
}

func TestReplacedReachesAClientThatIsStillSending(t *testing.T) {
	catalog := wire.CatalogSet{Catalog: []byte{1, 1, 5, 1, 1, 6, 12, 1, 1, 0xAA}}.Marshal()
	for _, tc := range []struct {
		name        string
		typ         uint8 // the request the server is busy with at the newer sign-in
		body        []byte
		readerFirst bool // the reader ends before REPLACED is written
	}{
		{"request answered", wire.TypePing, nil, false},
		{"request refused as superseded", wire.TypeCatalogSet, catalog, false},
		{"reader ends before REPLACED is written", wire.TypeCatalogSet, catalog, true},
	} {
		t.Run(tc.name, func(t *testing.T) {
			se := newServeEnv(t, nil)
			entered, gate, released := make(chan struct{}), make(chan struct{}), make(chan struct{})
			var hold, rel sync.Once
			se.srv.hookDispatch = func(typ uint8) {
				if typ == tc.typ {
					hold.Do(func() { close(entered); <-gate })
				}
			}
			se.srv.hookRelease = func() { rel.Do(func() { close(released) }) }
			old, sc := se.tcpSignIn("KASUMI", 0x10)
			old.put(tc.typ, tc.body)
			waitEnd(t, "the held request", entered)
			old.put(wire.TypePong, nil) // unread on the server at the newer sign-in

			unlock := func() {}
			if tc.readerFirst {
				sc.sess.wmu.Lock()
				unlock = sync.OnceFunc(sc.sess.wmu.Unlock)
				defer unlock() // a failed test's cleanup needs it too
			}
			se.signIn("KASUMI", 0x20, signOpt{player: old.player})
			if !tc.readerFirst {
				se.waitFor("the older session's end", func() bool { return sc.sess.closed.Load() })
			}
			old.put(wire.TypePong, nil) // sent before the client has read REPLACED
			close(gate)
			// The session is over for the player at once, whatever its client does.
			se.waitEnded(sc.sess.Player.Number)
			unlock()
			time.Sleep(50 * time.Millisecond) // a reset, if there is one, is here before the client reads
			old.wantReplaced()
			select {
			case <-released:
				t.Fatal("the server closed before its client did")
			case <-time.After(50 * time.Millisecond):
			}
			old.conn.Close()
			waitEnd(t, "the older connection's end after its client closed", released)
		})
	}
}

// The same with a server that is idle: its reader waits for the next frame, and
// the client's frame crosses REPLACED on the way.
func TestReplacedReachesAClientWhoseFrameCrossesIt(t *testing.T) {
	se := newServeEnv(t, nil)
	old, sc := se.tcpSignIn("KASUMI", 0x10)
	se.signIn("KASUMI", 0x20, signOpt{player: old.player})
	se.waitFor("the older session's end", func() bool { return sc.sess.closed.Load() })
	se.waitEnded(sc.sess.Player.Number)
	old.put(wire.TypePong, nil)
	time.Sleep(50 * time.Millisecond)
	old.put(wire.TypePong, nil)
	time.Sleep(50 * time.Millisecond)
	old.wantReplaced()
}

// A client that ignores REPLACED and keeps its connection is closed after 5 s
// on the server's clock, not before; what the server still pushes to it in that
// time is dropped, wakes whoever waits for it and does not close it.
func TestReplacedConnectionIsClosedAfter5s(t *testing.T) {
	se := newServeEnv(t, nil)
	released := make(chan struct{})
	var rel sync.Once
	se.srv.hookRelease = func() { rel.Do(func() { close(released) }) }
	old, sc := se.tcpSignIn("KASUMI", 0x10)
	se.signIn("KASUMI", 0x20, signOpt{player: old.player})
	se.waitEnded(sc.sess.Player.Number)
	old.wantReplaced()

	done := make(chan struct{})
	if !sc.enqueue(outItem{typ: wire.TypePing, done: done}) {
		t.Fatal("the replaced connection takes no push: it is closed already")
	}
	waitEnd(t, "the dropped push", done)
	se.clk.waitTimer(t, se.clk.Now().Add(5*time.Second))
	se.clk.Advance(5*time.Second - time.Millisecond)
	old.put(wire.TypePong, nil)
	select {
	case <-released:
		t.Fatal("closed before the 5 s were over")
	case <-time.After(100 * time.Millisecond):
	}
	se.clk.Advance(time.Millisecond)
	waitEnd(t, "the close after 5 s", released)
}

// Server.Close does not wait for a replaced client's 5 s.
func TestCloseEndsAReplacedConnection(t *testing.T) {
	se := newServeEnv(t, nil)
	old, sc := se.tcpSignIn("KASUMI", 0x10)
	se.signIn("KASUMI", 0x20, signOpt{player: old.player})
	se.waitEnded(sc.sess.Player.Number)
	old.wantReplaced()
	if !within(se.srv.Close) {
		t.Fatal("Close waits for the replaced connection")
	}
}
