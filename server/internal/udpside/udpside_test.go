package udpside

// Tests over real loopback UDP sockets (127.0.0.1, port 0). A "nothing
// arrives" check is never a sleep: after each dropped datagram the test sends
// one that IS answered (or relayed) on the same path and asserts that the next
// datagram received is that one, and it compares the whole Counts struct, so
// each drop shows WHICH rule dropped it. Read deadlines (2 s of wall clock)
// only bound a test that would otherwise hang.

import (
	"bytes"
	"encoding/binary"
	"errors"
	"net"
	"net/netip"
	"sync"
	"testing"
	"time"

	"d4ro/internal/wire"
)

// t0 is the start of a 30 s cookie slot (1_800_000_000 / 30 = 60_000_000).
var t0 = time.Unix(1_800_000_000, 0)

const (
	n1 uint32 = 0x000101
	n2 uint32 = 0x000102
	n3 uint32 = 0x000103
	n4 uint32 = 0x000104
	n5 uint32 = 0x000105
	n9 uint32 = 0x000109 // never has a ticket
)

var (
	roomR  = [16]byte{'R', 'o', 'o', 'm', 'R'}      // n1, n2, n5
	roomR2 = [16]byte{'R', 'o', 'o', 'm', 'R', '2'} // n3, n4
	roomR3 = [16]byte{'R', 'o', 'o', 'm', 'R', '3'} // n1, n3
)

// open lifts the hello bucket out of the way for tests that are not about it
// (every test socket is 127.0.0.1, so all share one hello bucket); the relay
// limits and ForgetAfter stay zero, which means the W4 defaults.
var open = Limits{HelloRate: 1e6, HelloBurst: 1e6}

func ticketOf(n uint32, gen byte) [16]byte {
	var t [16]byte
	binary.LittleEndian.PutUint32(t[:], n)
	t[4] = gen
	t[15] = 0xA5
	return t
}

// ---- fakes ----------------------------------------------------------------------

type fakeClock struct {
	mu sync.Mutex
	t  time.Time
}

func (c *fakeClock) now() time.Time      { c.mu.Lock(); defer c.mu.Unlock(); return c.t }
func (c *fakeClock) set(t time.Time)     { c.mu.Lock(); c.t = t; c.mu.Unlock() }
func (c *fakeClock) add(d time.Duration) { c.mu.Lock(); c.t = c.t.Add(d); c.mu.Unlock() }

// fakeDeps stands in for reqside's tickets and rooms.(*Table).SameRoom (same
// rule: the token's room holds both numbers and from != to). Every call checks
// that the Side's lock is free (R39): TryLock fails while Serve holds it.
type fakeDeps struct {
	mu        sync.Mutex
	side      *Side
	tickets   map[uint32][16]byte
	rooms     map[[16]byte][]uint32
	changed   []uint32
	lockedDep int
}

func newFakeDeps() *fakeDeps {
	f := &fakeDeps{tickets: map[uint32][16]byte{}, rooms: map[[16]byte][]uint32{}}
	for _, n := range []uint32{n1, n2, n3, n4, n5} {
		f.tickets[n] = ticketOf(n, 1)
	}
	f.rooms[roomR] = []uint32{n1, n2, n5}
	f.rooms[roomR2] = []uint32{n3, n4}
	f.rooms[roomR3] = []uint32{n1, n3}
	return f
}

func (f *fakeDeps) checkLock() {
	if f.side != nil {
		if f.side.mu.TryLock() {
			f.side.mu.Unlock()
		} else {
			f.lockedDep++
		}
	}
}

func (f *fakeDeps) ticket(n uint32) [16]byte { f.mu.Lock(); defer f.mu.Unlock(); return f.tickets[n] }
func (f *fakeDeps) setTicket(n uint32, t [16]byte) {
	f.mu.Lock()
	f.tickets[n] = t
	f.mu.Unlock()
}
func (f *fakeDeps) changes() []uint32 {
	f.mu.Lock()
	defer f.mu.Unlock()
	return append([]uint32(nil), f.changed...)
}
func (f *fakeDeps) locked() int { f.mu.Lock(); defer f.mu.Unlock(); return f.lockedDep }

func has(ms []uint32, n uint32) bool {
	for _, m := range ms {
		if m == n {
			return true
		}
	}
	return false
}

func (f *fakeDeps) deps(lim Limits) Deps {
	return Deps{
		Ticket: func(n uint32) ([16]byte, bool) {
			f.mu.Lock()
			defer f.mu.Unlock()
			f.checkLock()
			t, ok := f.tickets[n]
			return t, ok
		},
		SameRoom: func(tok [16]byte, from, to uint32) bool {
			f.mu.Lock()
			defer f.mu.Unlock()
			f.checkLock()
			ms := f.rooms[tok]
			return from != to && has(ms, from) && has(ms, to)
		},
		EndpointChanged: func(n uint32) {
			f.mu.Lock()
			defer f.mu.Unlock()
			f.checkLock()
			f.changed = append(f.changed, n)
		},
		Limits: lim,
	}
}

// ---- environment ----------------------------------------------------------------

type env struct {
	t    *testing.T
	clk  *fakeClock
	fd   *fakeDeps
	srv  *net.UDPConn
	side *Side
	want Counts
}

func listen(t *testing.T) *net.UDPConn {
	t.Helper()
	c, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("listen: %v", err)
	}
	if err := c.SetReadBuffer(4 << 20); err != nil {
		t.Fatalf("SetReadBuffer: %v", err)
	}
	return c
}

// newSide builds a Side over a real socket without starting Serve.
func newSide(t *testing.T, lim Limits) *env {
	t.Helper()
	e := &env{t: t, clk: &fakeClock{t: t0}, fd: newFakeDeps(), srv: listen(t)}
	e.side = New(e.srv, e.fd.deps(lim), e.clk.now)
	e.fd.side = e.side
	t.Cleanup(func() {
		e.srv.Close()
		if n := e.fd.locked(); n != 0 {
			t.Errorf("%d Deps calls were made with the Side's lock held", n)
		}
	})
	return e
}

// newEnv also runs Serve; cleanup closes the socket and requires Serve to return nil (R45).
func newEnv(t *testing.T, lim Limits) *env {
	t.Helper()
	e := newSide(t, lim)
	done := make(chan error, 1)
	go func() { done <- e.side.Serve() }()
	t.Cleanup(func() {
		e.srv.Close()
		select {
		case err := <-done:
			if err != nil {
				t.Errorf("Serve returned %v after Close, want nil", err)
			}
		case <-time.After(2 * time.Second):
			t.Errorf("Serve did not return within 2 s of Close")
		}
	})
	return e
}

func (e *env) check(step string) {
	e.t.Helper()
	if got := e.side.Counts(); got != e.want {
		e.t.Fatalf("%s: counts %+v, want %+v", step, got, e.want)
	}
}

// settle waits (polling, bounded at 2 s of wall clock) until Serve's counts
// equal e.want. It is used before the injected clock moves while a datagram
// that must be dropped may still be unread: read after the clock moved, it
// would meet a refilled bucket. It waits for a positive event; it is never
// the evidence that something did not arrive.
func (e *env) settle(step string) {
	e.t.Helper()
	deadline := time.Now().Add(2 * time.Second)
	for e.side.Counts() != e.want {
		if time.Now().After(deadline) {
			e.t.Fatalf("%s: counts %+v, want %+v within 2 s", step, e.side.Counts(), e.want)
		}
		time.Sleep(time.Millisecond)
	}
}

type client struct {
	e *env
	c *net.UDPConn
}

func (e *env) client() *client {
	c := listen(e.t)
	e.t.Cleanup(func() { c.Close() })
	return &client{e: e, c: c}
}

func (c *client) port() uint16 { return uint16(c.c.LocalAddr().(*net.UDPAddr).Port) }
func (c *client) addr() netip.AddrPort {
	ap := c.c.LocalAddr().(*net.UDPAddr).AddrPort()
	return netip.AddrPortFrom(ap.Addr().Unmap(), ap.Port())
}
func (c *client) srvAddr() *net.UDPAddr    { return c.e.srv.LocalAddr().(*net.UDPAddr) }
func (c *client) ticket(n uint32) [16]byte { return c.e.fd.ticket(n) }

func (c *client) send(b []byte) {
	c.e.t.Helper()
	if _, err := c.c.WriteToUDP(b, c.srvAddr()); err != nil {
		c.e.t.Fatalf("send: %v", err)
	}
}

func (c *client) recv() []byte {
	c.e.t.Helper()
	c.c.SetReadDeadline(time.Now().Add(2 * time.Second))
	buf := make([]byte, 4096)
	n, from, err := c.c.ReadFromUDP(buf)
	if err != nil {
		c.e.t.Fatalf("no datagram within 2 s: %v", err)
	}
	if from.Port != c.srvAddr().Port {
		c.e.t.Fatalf("datagram from %v, want the server", from)
	}
	return append([]byte(nil), buf[:n]...)
}

// exchange sends a request and returns the next datagram, which must be no longer than the request.
func (c *client) exchange(req []byte) []byte {
	c.e.t.Helper()
	c.send(req)
	rep := c.recv()
	if len(rep) > len(req) {
		c.e.t.Fatalf("reply %d bytes to a %d-byte request (kind %d)", len(rep), len(req), req[5])
	}
	return rep
}

func asCookie(t *testing.T, rep []byte) [16]byte {
	t.Helper()
	if len(rep) != 22 {
		t.Fatalf("reply %d bytes, want a 22-byte COOKIE", len(rep))
	}
	ck, err := wire.UnmarshalCookie(rep)
	if err != nil {
		t.Fatalf("reply is not a COOKIE: %v", err)
	}
	return ck.Cookie
}

func (c *client) cookie(n uint32) [16]byte {
	c.e.t.Helper()
	return asCookie(c.e.t, c.exchange(wire.Hello0{Number: n}.Marshal()))
}

// badPadHello0 is a 64-byte HELLO0 whose last padding byte is not zero: the
// right header and length, so it takes a hello bucket (review S2), then fails
// to decode (Malformed) and gets no reply.
func badPadHello0(n uint32) []byte {
	b := wire.Hello0{Number: n}.Marshal()
	b[wire.HelloSize-1] = 1
	return b
}

func hello1(n uint32, tk, ck [16]byte, ctr uint32) []byte {
	return wire.Hello1{Number: n, Cookie: ck, Counter: ctr, Mac: wire.Hello1Mac(tk, n, ck, ctr)}.Marshal()
}

func (c *client) wantOk(rep []byte, ctr uint32) {
	c.e.t.Helper()
	if len(rep) != 16 {
		c.e.t.Fatalf("reply %d bytes, want a 16-byte HELLO_OK", len(rep))
	}
	ok, err := wire.UnmarshalHelloOk(rep)
	if err != nil {
		c.e.t.Fatalf("reply is not a HELLO_OK: %v", err)
	}
	if ok.Counter != ctr || ok.Ip != [4]byte{127, 0, 0, 1} || ok.Port != c.port() {
		c.e.t.Fatalf("HELLO_OK %+v, want counter %d, 127.0.0.1:%d", ok, ctr, c.port())
	}
}

// register takes a cookie and sends HELLO1 with the number's current ticket.
func (c *client) register(n, ctr uint32) {
	c.e.t.Helper()
	ck := c.cookie(n)
	c.wantOk(c.exchange(hello1(n, c.ticket(n), ck, ctr)), ctr)
}

func ping(n, tms uint32, tk [16]byte) []byte {
	return wire.UdpPing{Number: n, TMs: tms, Mac: wire.UdpPingMac(tk, n, tms)}.Marshal()
}

func (c *client) wantPong(rep []byte, tms uint32) {
	c.e.t.Helper()
	p, err := wire.UnmarshalUdpPong(rep)
	if err != nil || len(rep) != 10 || p.TMs != tms {
		c.e.t.Fatalf("reply %x, want a 10-byte PONG t_ms %d (err %v)", rep, tms, err)
	}
}

func (c *client) ping(n, tms uint32) {
	c.e.t.Helper()
	c.wantPong(c.exchange(ping(n, tms, c.ticket(n))), tms)
}

func relay(tok [16]byte, from, to uint32, ch uint8, payload []byte) []byte {
	return wire.Relay{Token: tok, From: from, To: to, Chan: ch, Payload: payload}.Marshal()
}

// relayed sends b from one client and requires the next datagram at the other to be b, byte for byte.
func (e *env) relayed(from, to *client, b []byte) {
	e.t.Helper()
	from.send(b)
	got := to.recv()
	if !bytes.Equal(got, b) {
		e.t.Fatalf("relayed datagram %x, want %x", got, b)
	}
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(b))
}

func (e *env) wantEndpoint(n uint32, c *client) {
	e.t.Helper()
	ep, ok := e.side.Endpoint(n)
	if !ok || ep != c.addr() {
		e.t.Fatalf("Endpoint(%#x) = %v, %v; want %v, true", n, ep, ok, c.addr())
	}
}

func (e *env) wantNoEndpoint(n uint32) {
	e.t.Helper()
	if ep, ok := e.side.Endpoint(n); ok {
		e.t.Fatalf("Endpoint(%#x) = %v, true; want false", n, ep)
	}
}

func (e *env) wantChanges(want ...uint32) {
	e.t.Helper()
	got := e.fd.changes()
	if len(got) != len(want) {
		e.t.Fatalf("EndpointChanged calls %v, want %v", got, want)
	}
	for i := range got {
		if got[i] != want[i] {
			e.t.Fatalf("EndpointChanged calls %v, want %v", got, want)
		}
	}
}

// ---- HELLO0 / HELLO1 --------------------------------------------------------------

func TestHello0(t *testing.T) {
	e := newEnv(t, open)
	a := e.client()
	a.cookie(n1) // 22-byte COOKIE, no longer than the 64-byte HELLO0
	a.register(n1, 1)

	// The sentinels are PINGs: had a bad HELLO0 been answered, its COOKIE
	// would be the next datagram instead of the PONG.
	full := wire.Hello0{Number: n1}.Marshal()
	a.send(full[:63])
	e.want.Malformed++
	a.ping(n1, 1)
	e.check("63-byte HELLO0")

	a.send(append(append([]byte(nil), full...), 0))
	e.want.Malformed++
	a.ping(n1, 2)
	e.check("65-byte HELLO0")
}

// R51: a HELLO1 that does not decode gets nothing (no fresh COOKIE).
func TestHello1Malformed(t *testing.T) {
	e := newEnv(t, open)
	a := e.client()
	a.register(n1, 1)
	ck := a.cookie(n1)
	full := hello1(n1, a.ticket(n1), ck, 2)

	a.send(full[:63])
	e.want.Malformed++
	a.ping(n1, 1)
	e.check("63-byte HELLO1")

	a.send(full[:6]) // header only, kind 3
	e.want.Malformed++
	a.ping(n1, 2)
	e.check("6-byte HELLO1")

	a.wantOk(a.exchange(full), 2) // the counter was not spent
}

func TestHello1Registers(t *testing.T) {
	e := newEnv(t, open)
	a := e.client()
	e.wantNoEndpoint(n1)
	ck := a.cookie(n1)
	a.wantOk(a.exchange(hello1(n1, a.ticket(n1), ck, 1)), 1)
	e.wantEndpoint(n1, a)
	e.wantChanges(n1)

	// Counter 1 again: nothing. The sentinel is a PING: had the replay been
	// answered, its HELLO_OK would be the next datagram instead of the PONG.
	a.send(hello1(n1, a.ticket(n1), ck, 1))
	e.want.Auth++
	a.ping(n1, 7001)
	e.check("counter 1 again")

	// A wrong mac (another number's ticket): nothing.
	a.send(hello1(n1, ticketOf(n2, 1), ck, 2))
	e.want.Auth++
	a.ping(n1, 7002)
	e.check("wrong mac")

	// A number with no ticket: nothing.
	a.send(hello1(n9, ticketOf(n9, 1), ck, 1))
	e.want.Auth++
	a.ping(n1, 7003)
	e.check("no ticket")
	// ... and with the mac of the all-zero ticket a "no ticket" lookup returns beside false.
	a.send(hello1(n9, [16]byte{}, ck, 1))
	e.want.Auth++
	a.ping(n1, 7004)
	e.check("no ticket, zero-ticket mac")

	// The refusals left the counter at 1: counter 2 is accepted (a keep-alive, no EndpointChanged).
	a.wantOk(a.exchange(hello1(n1, a.ticket(n1), ck, 2)), 2)
	e.wantChanges(n1)
	e.check("counter 2")
}

func TestHello1CookieFromAnotherPort(t *testing.T) {
	e := newEnv(t, open)
	a, c := e.client(), e.client()
	ckA := a.cookie(n1)

	rep := c.exchange(hello1(n1, c.ticket(n1), ckA, 1))
	fresh := asCookie(t, rep) // a fresh COOKIE, no registration
	if fresh == ckA {
		t.Fatalf("fresh cookie for another port equals the first port's cookie")
	}
	e.wantNoEndpoint(n1)
	e.wantChanges()
	e.check("cookie of another port")

	// The fresh cookie is c's own: it registers.
	c.wantOk(c.exchange(hello1(n1, c.ticket(n1), fresh, 1)), 1)
	e.wantEndpoint(n1, c)
	e.wantChanges(n1)
}

// The current and the previous 30 s slot are accepted: a cookie taken at the
// start of a slot is good 59 s later and stale at 60 s.
func TestCookieLife(t *testing.T) {
	e := newEnv(t, open)
	a := e.client()
	ck := a.cookie(n1)
	e.clk.add(59 * time.Second)
	a.wantOk(a.exchange(hello1(n1, a.ticket(n1), ck, 1)), 1)

	e.clk.add(time.Second)
	rep := a.exchange(hello1(n1, a.ticket(n1), ck, 2))
	fresh := asCookie(t, rep)
	if fresh == ck {
		t.Fatalf("stale cookie answered with the same cookie")
	}
	a.wantOk(a.exchange(hello1(n1, a.ticket(n1), fresh, 2)), 2)
	e.check("cookie life")
}

// After 45 s of the injected clock without a HELLO1 the endpoint is forgotten.
func TestEndpointForgotten(t *testing.T) {
	e := newEnv(t, open)
	a, b := e.client(), e.client()
	a.register(n1, 1)
	e.clk.add(5 * time.Second)
	b.register(n2, 1)
	e.clk.add(40*time.Second - time.Millisecond) // a: 45 s - 1 ms
	e.wantEndpoint(n1, a)
	e.clk.add(time.Millisecond) // a: 45 s
	e.wantNoEndpoint(n1)
	e.wantEndpoint(n2, b)

	// A RELAY to the forgotten number: dropped, no endpoint.
	b.send(relay(roomR, n2, n1, 0, []byte("lost")))
	e.want.NoEndpoint++
	b.ping(n2, 1)
	e.check("relay to forgotten")

	// A PING from the forgotten endpoint: dropped, the source is no longer registered.
	a.send(ping(n1, 2, a.ticket(n1)))
	e.want.WrongSource++
	a.cookie(n1)
	e.check("ping from forgotten")

	// Forgetting called nothing; registering again is a first registration.
	e.wantChanges(n1, n2)
	a.register(n1, 2)
	e.wantChanges(n1, n2, n1)
}

// Review Focus 3 and R39: a keep-alive from the same endpoint calls nothing, a move calls EndpointChanged.
func TestEndpointMoves(t *testing.T) {
	e := newEnv(t, open)
	a, d, b := e.client(), e.client(), e.client()
	a.register(n1, 1)
	e.wantChanges(n1)
	a.register(n1, 2)
	e.wantChanges(n1)
	e.wantEndpoint(n1, a)

	d.register(n1, 3)
	e.wantEndpoint(n1, d)
	e.wantChanges(n1, n1)

	// The old endpoint no longer speaks for n1.
	b.register(n2, 1)
	e.wantChanges(n1, n1, n2)
	a.send(relay(roomR, n1, n2, 0, []byte("old")))
	e.want.WrongSource++
	e.relayed(d, b, relay(roomR, n1, n2, 0, []byte("new")))
	e.check("relay from the old endpoint")

	a.send(ping(n1, 5, a.ticket(n1)))
	e.want.WrongSource++
	a.cookie(n1)
	e.check("ping from the old endpoint")
	d.ping(n1, 6)
}

// R37/R38: the counter and the registration live under their ticket.
func TestTicketChange(t *testing.T) {
	e := newEnv(t, open)
	a, b := e.client(), e.client()
	a.register(n1, 5)
	b.register(n2, 1)
	e.wantChanges(n1, n2)

	e.fd.setTicket(n1, ticketOf(n1, 2)) // a new sign-in
	e.wantNoEndpoint(n1)
	b.send(relay(roomR, n2, n1, 0, []byte("to old")))
	e.want.NoEndpoint++
	b.ping(n2, 1)
	e.check("relay to a number whose ticket changed")

	// A PING with the new ticket's mac from the old registration: not live, dropped.
	a.send(ping(n1, 2, a.ticket(n1)))
	e.want.WrongSource++
	a.cookie(n1)
	e.check("ping after the ticket changed")

	// Counter 1 under the new ticket is accepted although 5 was accepted under the old one.
	a.register(n1, 1)
	e.wantEndpoint(n1, a)
	e.wantChanges(n1, n2, n1)

	// The old ticket's mac no longer works.
	a.send(ping(n1, 3, ticketOf(n1, 1)))
	e.want.Auth++
	a.ping(n1, 4)
	e.check("ping with the old ticket")
	e.relayed(b, a, relay(roomR, n2, n1, 0, []byte("to new")))
}

// ---- PING ----------------------------------------------------------------------------

func TestPing(t *testing.T) {
	e := newEnv(t, open)
	a, c := e.client(), e.client()
	a.register(n1, 1)
	a.ping(n1, 0xDEADBEEF) // PONG with the same t_ms, 10 <= 30 bytes

	a.send(ping(n1, 11, ticketOf(n2, 1)))
	e.want.Auth++
	a.ping(n1, 12)
	e.check("wrong mac")

	// The right mac from a socket that is not n1's registered endpoint: nothing.
	c.send(ping(n1, 13, c.ticket(n1)))
	e.want.WrongSource++
	c.cookie(n1)
	e.check("right mac, unregistered socket")

	// A number nobody registered.
	a.send(ping(n2, 14, a.ticket(n2)))
	e.want.WrongSource++
	a.ping(n1, 15)
	e.check("unregistered number")

	// A 29-byte PING.
	a.send(ping(n1, 16, a.ticket(n1))[:29])
	e.want.Malformed++
	a.ping(n1, 17)
	e.check("short ping")
}

// ---- RELAY ----------------------------------------------------------------------------

func TestRelay(t *testing.T) {
	e := newEnv(t, open)
	a, b, c, x := e.client(), e.client(), e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)
	x.register(n3, 1)

	e.relayed(a, b, relay(roomR, n1, n2, 0, []byte("hello b")))
	e.relayed(b, a, relay(roomR, n2, n1, 0, []byte("hello a")))
	sentinel := func(step string, p string) {
		t.Helper()
		e.relayed(a, b, relay(roomR, n1, n2, 0, []byte(p)))
		e.check(step)
	}

	// From a third socket with A's number.
	c.send(relay(roomR, n1, n2, 0, []byte("spoof")))
	e.want.WrongSource++
	sentinel("third socket", "s1")

	// With a token of another room.
	a.send(relay(roomR2, n1, n2, 0, []byte("other room")))
	e.want.NotMember++
	sentinel("other room's token", "s2")

	// To a registered non-member (n3 is not in R); x must receive nothing.
	a.send(relay(roomR, n1, n3, 0, []byte("non-member")))
	e.want.NotMember++
	e.relayed(a, x, relay(roomR3, n1, n3, 0, []byte("s3 for x")))
	e.check("non-member")

	// To a member with no endpoint (n5 is in R, never registered).
	a.send(relay(roomR, n1, n5, 0, []byte("nobody")))
	e.want.NoEndpoint++
	sentinel("no endpoint", "s4")

	// Sizes: the largest datagram (1241 bytes) passes; 1242 bytes is dropped.
	big := relay(roomR, n1, n2, 0, bytes.Repeat([]byte{0x5A}, wire.MaxGamePayload))
	if len(big) != 1241 {
		t.Fatalf("largest RELAY is %d bytes, want 1241", len(big))
	}
	e.relayed(a, b, big)
	a.send(append(append([]byte(nil), big...), 0x5A))
	e.want.Malformed++
	sentinel("1242-byte relay", "s5")

	// Channels: chan 0 empty, chan 1 with 7 bytes and chan 3: dropped; chan 1 and 2 with 8 bytes pass.
	a.send(relay(roomR, n1, n2, 0, nil))
	e.want.Malformed++
	sentinel("chan 0 empty", "s6")
	e.relayed(a, b, relay(roomR, n1, n2, 1, []byte("12345678")))
	e.relayed(b, a, relay(roomR, n2, n1, 2, []byte("12345678")))
	a.send(relay(roomR, n1, n2, 1, []byte("1234567")))
	e.want.Malformed++
	sentinel("chan 1, 7 bytes", "s7")
	a.send(relay(roomR, n1, n2, 3, []byte("12345678")))
	e.want.Malformed++
	sentinel("chan 3", "s8")

	// DIRECT and every server-to-client kind arriving at the server: dropped.
	direct := wire.Direct{Token: roomR, From: n1, To: n2, Chan: 0, Payload: []byte("direct")}.Marshal()
	for i, d := range [][]byte{
		direct,
		wire.Cookie{}.Marshal(),
		wire.HelloOk{Counter: 1, Ip: [4]byte{127, 0, 0, 1}, Port: b.port()}.Marshal(),
		wire.UdpPong{TMs: 1}.Marshal(),
	} {
		a.send(d)
		e.want.Malformed++
		sentinel("server-side kind "+string(rune('0'+i)), "k"+string(rune('0'+i)))
	}

	// A wrong magic, a wrong version, an unknown kind, and a 5-byte datagram.
	good := relay(roomR, n1, n2, 0, []byte("x"))
	for i, mut := range []func(b []byte) []byte{
		func(b []byte) []byte { b[0] ^= 1; return b },
		func(b []byte) []byte { b[4] = 2; return b },
		func(b []byte) []byte { b[5] = 9; return b },
		func(b []byte) []byte { return b[:5] },
	} {
		a.send(mut(append([]byte(nil), good...)))
		e.want.Malformed++
		sentinel("bad header "+string(rune('0'+i)), "h"+string(rune('0'+i)))
	}
}

// ---- limits -----------------------------------------------------------------------------

// R36: HELLO0, HELLO1 and PING share one bucket per source ADDRESS (10 a
// second, burst 10 by default): 11 requests from 127.0.0.1 in one instant, on
// two ports and of two kinds, get 10 answers.
func TestHelloBucketShared(t *testing.T) {
	e := newEnv(t, Limits{})
	a, b := e.client(), e.client()
	a.register(n1, 1) // 2 tokens
	b.register(n2, 1) // 2 tokens
	// Full again (6 + 9.99, capped at 10). Under 1 s, so the sweep keeps the
	// bucket and the cap, not a new bucket, is what limits it to 10.
	e.clk.add(999 * time.Millisecond)

	for i := 0; i < 4; i++ {
		a.send(wire.Hello0{Number: n1}.Marshal())
	}
	for i := uint32(1); i <= 3; i++ {
		a.send(ping(n1, i, a.ticket(n1)))
	}
	for i := uint32(11); i <= 14; i++ {
		b.send(ping(n2, i, b.ticket(n2)))
	}
	for i := 0; i < 4; i++ {
		asCookie(t, a.recv())
	}
	for i := uint32(1); i <= 3; i++ {
		a.wantPong(a.recv(), i)
	}
	for i := uint32(11); i <= 13; i++ {
		b.wantPong(b.recv(), i)
	}
	e.want.Rate++
	e.settle("11 hellos")             // the 11th is read before the clock moves
	e.clk.add(100 * time.Millisecond) // one token
	b.ping(n2, 99)                    // the next datagram at b is this PONG, not t_ms 14
	e.check("11 hellos in one instant")
}

// RELAY has one bucket per source ENDPOINT (240 a second, burst 480 by
// default): 481 RELAYs in one instant, 480 arrive; another port on the same
// address still relays in that instant.
func TestRelayBucket(t *testing.T) {
	e := newEnv(t, Limits{})
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)

	const n = 481
	for i := 0; i < n; i++ {
		a.send(relay(roomR, n1, n2, 0, []byte{byte(i), byte(i >> 8)}))
	}
	seen := map[int]bool{}
	for i := 0; i < n-1; i++ {
		got := b.recv()
		r, err := wire.UnmarshalRelay(got)
		if err != nil {
			t.Fatalf("datagram %d at b: %v", i, err)
		}
		seen[int(r.Payload[0])|int(r.Payload[1])<<8] = true
	}
	if len(seen) != n-1 || seen[n-1] {
		t.Fatalf("b got %d distinct relays (last one in: %v), want indices 0-479", len(seen), seen[n-1])
	}
	e.want.Relayed += n - 1
	e.want.RelayBytesToday += uint64(n-1) * uint64(len(relay(roomR, n1, n2, 0, []byte{0, 0}))) // every one is the same length
	e.want.Rate++
	e.settle("481 relays") // the 481st is read before the clock moves

	// Same instant, b's own endpoint has its own bucket.
	e.relayed(b, a, relay(roomR, n2, n1, 0, []byte("b's bucket is full")))
	// a's bucket refills: 5 ms later (1.2 tokens) one more passes, and it is the next datagram at b.
	e.clk.add(5 * time.Millisecond)
	e.relayed(a, b, relay(roomR, n1, n2, 0, []byte("refilled")))
	e.check("481 relays")
}

// ---- relay data allowance ----------------------------------------------------------
//
// Design 5.7: per player (keyed by the RELAY's from), the relayed bytes
// (len(b)) of the current UTC day; a datagram that would take the count past
// relay_bytes_per_player_day is dropped and counted (Allowance), one that fits
// exactly is sent and added. The counts reset at 00:00 UTC. Every datagram in
// these tests has a 4-byte payload, so each is allowL bytes long whatever its
// token, from and to, and the allowance is set in multiples of allowL.

var allowL = len(relay(roomR, n1, n2, 0, []byte("0000")))

// aRel is a RELAY on channel 0 with a 4-byte payload: allowL bytes.
func (e *env) aRel(tok [16]byte, from, to uint32, tag string) []byte {
	e.t.Helper()
	b := relay(tok, from, to, 0, []byte(tag))
	if len(b) != allowL {
		e.t.Fatalf("relay %q is %d bytes, want allowL %d", tag, len(b), allowL)
	}
	return b
}

// drained pings from c and waits for the PONG before settle: Serve has then
// handled every datagram c sent before, Deps calls included, so settle polls
// Counts while Serve is idle. fakeDeps.checkLock counts a Deps call made while
// ANY goroutine holds the Side's lock, and a settle polling Counts during the
// dropped datagrams' Deps calls was counted once in 20 runs (green20.log).
func (e *env) drained(c *client, n, tms uint32, step string) {
	e.t.Helper()
	c.ping(n, tms)
	e.settle(step)
}

// allowLim is open with the given daily allowance.
func allowLim(n int) Limits {
	l := open
	l.RelayBytesPerPlayerDay = int64(n)
	return l
}

func TestRelayAllowanceStopsAtLimit(t *testing.T) {
	e := newEnv(t, allowLim(3*allowL))
	a, b, c := e.client(), e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)
	c.register(n5, 1)

	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003"))
	a.send(e.aRel(roomR, n1, n2, "a004")) // 4L > 3L: dropped
	e.want.Allowance++
	e.drained(a, n1, 1, "4th relay")
	if e.want.Relayed != 3 || e.want.Allowance != 1 || e.want.RelayBytesToday != uint64(3*allowL) {
		t.Fatalf("fixture: want %+v, the spec's Relayed 3, Allowance 1, RelayBytesToday 3L", e.want)
	}
	e.check("4th relay over the allowance")
	// The next datagram at b is n5's, not a's 4th.
	e.relayed(c, b, e.aRel(roomR, n5, n2, "c001"))
	e.check("sentinel after the 4th")
}

func TestRelayAllowanceExactFit(t *testing.T) {
	// Allowance 3L: the third datagram takes the count to exactly 3L and is sent.
	e := newEnv(t, allowLim(3*allowL))
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003")) // 3L == 3L: sent
	e.check("exact fit at 3L")

	// Allowance 3L - 1: the third would take the count to 3L > 3L - 1: dropped.
	f := newEnv(t, allowLim(3*allowL-1))
	a, b, c := f.client(), f.client(), f.client()
	a.register(n1, 1)
	b.register(n2, 1)
	c.register(n5, 1)
	f.relayed(a, b, f.aRel(roomR, n1, n2, "a001"))
	f.relayed(a, b, f.aRel(roomR, n1, n2, "a002"))
	a.send(f.aRel(roomR, n1, n2, "a003"))
	f.want.Allowance++
	f.drained(a, n1, 1, "3rd relay at 3L - 1")
	f.relayed(c, b, f.aRel(roomR, n5, n2, "c001")) // the next datagram at b, not a's 3rd
	f.check("one byte short")
}

// SL-T7d: the count is keyed by from, not to. n2 has received 3L when n5
// relays to it, so a count keyed by to would drop n5's datagram.
func TestRelayAllowancePerPlayer(t *testing.T) {
	e := newEnv(t, allowLim(3*allowL))
	a, b, c := e.client(), e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)
	c.register(n5, 1)

	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003"))
	a.send(e.aRel(roomR, n1, n2, "a004"))
	e.want.Allowance++
	e.drained(a, n1, 1, "n1's 4th")
	e.relayed(b, a, e.aRel(roomR, n2, n1, "b001"))
	e.relayed(c, b, e.aRel(roomR, n5, n2, "c001")) // also the next datagram at b after a's dropped 4th
	if e.want.Relayed != 5 || e.want.Allowance != 1 || e.want.RelayBytesToday != uint64(5*allowL) {
		t.Fatalf("fixture: want %+v, the spec's Relayed 5, Allowance 1, RelayBytesToday 5L", e.want)
	}
	e.check("per player")
}

func TestRelayAllowanceResetsAtUtcMidnight(t *testing.T) {
	e := newEnv(t, allowLim(3*allowL))
	y, m, d := t0.UTC().Date()
	midnight := time.Date(y, m, d+1, 0, 0, 0, 0, time.UTC)
	// SL-T7h: the clock moves first (about 16 h past t0, beyond ForgetAfter), then the players register.
	e.clk.set(midnight.Add(-time.Second))
	if h, mi, s := e.clk.now().UTC().Clock(); h != 23 || mi != 59 || s != 59 {
		t.Fatalf("fixture: clock at %v UTC, want 23:59:59", e.clk.now().UTC())
	}
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)

	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003"))
	a.send(e.aRel(roomR, n1, n2, "a004"))
	e.want.Allowance++
	e.drained(a, n1, 1, "4th at 23:59:59") // read before the clock moves
	e.check("23:59:59")

	e.clk.set(midnight) // 1 s later: the registrations are still live
	e.want.RelayBytesToday = 0
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a005")) // the next datagram at b: not the dropped 4th
	if e.want.RelayBytesToday != uint64(allowL) {
		t.Fatalf("fixture: want %+v, RelayBytesToday L", e.want)
	}
	e.check("00:00:00 next day")
}

// Drops by earlier checks add nothing: two RELAYs to a non-member spend both
// relay tokens (takeRelay runs before SameRoom) and count NotMember; a third
// (a valid one) meets the empty bucket (Rate). Three relays then fit in 3L.
func TestRelayAllowanceIgnoresEarlierDrops(t *testing.T) {
	lim := allowLim(3 * allowL)
	lim.RelayBurst = 2
	e := newEnv(t, lim)
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)

	a.send(e.aRel(roomR, n1, n3, "x001")) // n3 is not in R
	a.send(e.aRel(roomR, n1, n3, "x002"))
	a.send(e.aRel(roomR, n1, n2, "x003")) // no token left
	e.want.NotMember += 2
	e.want.Rate++
	e.drained(a, n1, 1, "three earlier drops") // read before the clock moves
	e.check("three earlier drops")

	e.clk.add(time.Second) // 240 tokens, capped at the burst of 2
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.clk.add(time.Second)
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003"))
	e.check("three relays after three drops")
}

// SL-T7e: a RELAY to a member with no live endpoint adds nothing.
func TestRelayAllowanceIgnoresNoEndpointDrops(t *testing.T) {
	e := newEnv(t, allowLim(3*allowL))
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)

	for _, tag := range []string{"n001", "n002", "n003"} {
		a.send(e.aRel(roomR, n1, n5, tag)) // n5 is in R, never registered
	}
	e.want.NoEndpoint += 3
	e.drained(a, n1, 1, "three no-endpoint drops")
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a003"))
	if e.want.Allowance != 0 || e.want.RelayBytesToday != uint64(3*allowL) {
		t.Fatalf("fixture: want %+v, Allowance 0, RelayBytesToday 3L", e.want)
	}
	e.check("three relays after three no-endpoint drops")
}

// SL-T7c: RelayBytesToday is shown 2L first, so the 0 after midnight is the day check, not a missing gauge.
func TestRelayBytesTodayZeroAfterMidnight(t *testing.T) {
	e := newEnv(t, open)
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a001"))
	e.relayed(a, b, e.aRel(roomR, n1, n2, "a002"))
	if e.want.RelayBytesToday != uint64(2*allowL) {
		t.Fatalf("fixture: want %+v, RelayBytesToday 2L", e.want)
	}
	e.check("two relays")

	e.clk.add(24 * time.Hour) // no relay after this
	e.want.RelayBytesToday = 0
	e.check("a day later")
}

func TestRelayAllowanceDefault(t *testing.T) {
	if got := (Limits{}).withDefaults().RelayBytesPerPlayerDay; got != 4000000000 {
		t.Fatalf("default RelayBytesPerPlayerDay %d, want 4000000000", got)
	}
}

// ---- Serve, sources, memory bound ---------------------------------------------------

func TestServeReturnsNilOnClose(t *testing.T) {
	e := newSide(t, open)
	done := make(chan error, 1)
	go func() { done <- e.side.Serve() }()
	e.srv.Close()
	select {
	case err := <-done:
		if err != nil {
			t.Fatalf("Serve returned %v, want nil", err)
		}
	case <-time.After(2 * time.Second):
		t.Fatalf("Serve did not return within 2 s of Close")
	}
}

// flakyConn fails its first read with an error that is not net.ErrClosed.
type flakyConn struct {
	net.PacketConn
	mu     sync.Mutex
	failed bool
}

func (f *flakyConn) ReadFrom(b []byte) (int, net.Addr, error) {
	f.mu.Lock()
	first := !f.failed
	f.failed = true
	f.mu.Unlock()
	if first {
		return 0, nil, errors.New("synthetic read error")
	}
	return f.PacketConn.ReadFrom(b)
}

func TestServeCountsReadErrors(t *testing.T) {
	e := &env{t: t, clk: &fakeClock{t: t0}, fd: newFakeDeps(), srv: listen(t)}
	e.side = New(&flakyConn{PacketConn: e.srv}, e.fd.deps(open), e.clk.now)
	done := make(chan error, 1)
	go func() { done <- e.side.Serve() }()
	t.Cleanup(func() {
		e.srv.Close()
		select {
		case err := <-done:
			if err != nil {
				t.Errorf("Serve returned %v, want nil", err)
			}
		case <-time.After(2 * time.Second):
			t.Errorf("Serve did not return within 2 s of Close")
		}
	})
	a := e.client()
	a.cookie(n1) // the loop went on after the error
	e.want.ReadErrors++
	e.check("read error")
}

// R41: an IPv4-mapped source is unmapped; any other IPv6 source is dropped.
func TestSourceUnmapped(t *testing.T) {
	e := newSide(t, open)
	a := e.client()
	mapped := netip.AddrPortFrom(netip.AddrFrom16(a.addr().Addr().As16()), a.port())
	if mapped.Addr().Is4() {
		t.Fatalf("fixture: %v should be an IPv4-mapped IPv6 address", mapped)
	}
	e.side.handle(wire.Hello0{Number: n1}.Marshal(), mapped)
	ck := asCookie(t, a.recv())
	e.side.handle(hello1(n1, a.ticket(n1), ck, 1), mapped)
	a.wantOk(a.recv(), 1)
	e.wantEndpoint(n1, a)

	e.side.handle(wire.Hello0{Number: n1}.Marshal(), netip.MustParseAddrPort("[::1]:5000"))
	e.want.Malformed++
	e.check("IPv6 source")
	if _, _, hb, _ := e.side.lens(); hb != 1 {
		t.Fatalf("IPv6 source took a hello bucket: %d buckets, want 1", hb)
	}
}

// lens reads the sizes of the Side's maps (test-only accessor).
func (s *Side) lens() (regs, counters, helloB, relayB int) {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.regs), len(s.counters), len(s.helloB), len(s.relayB)
}

func (s *Side) hasHello(a string) bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	_, ok := s.helloB[netip.MustParseAddr(a)]
	return ok
}

func (s *Side) hasRelay(ap string) bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	_, ok := s.relayB[netip.MustParseAddrPort(ap)]
	return ok
}

func (e *env) lens(step string, regs, counters, helloB, relayB int) {
	e.t.Helper()
	if a, b, c, d := e.side.lens(); a != regs || b != counters || c != helloB || d != relayB {
		e.t.Fatalf("%s: regs %d counters %d hello buckets %d relay buckets %d; want %d %d %d %d",
			step, a, b, c, d, regs, counters, helloB, relayB)
	}
}

// R44/R50: hello buckets idle burst/rate (1 s here), relay buckets idle
// burst/rate (2 s at the default relay limits), counters unused for 90 s and
// registrations older than ForgetAfter are swept, at most once a second.
func TestSweep(t *testing.T) {
	e := newSide(t, open)
	r := e.client()
	h0 := wire.Hello0{Number: n1}.Marshal()
	// quiet runs the sweep at t0+d with a malformed HELLO0 from 127.0.0.9,
	// which takes only that address's hello bucket (badPadHello0: the right
	// length, so it reaches the bucket since review S2).
	quiet := func(d time.Duration) {
		e.clk.set(t0.Add(d))
		e.side.handle(badPadHello0(n1), netip.MustParseAddrPort("127.0.0.9:1000"))
	}

	e.side.handle(h0, r.addr())
	ck := asCookie(t, r.recv())
	first := hello1(n1, r.ticket(n1), ck, 1)
	e.side.handle(first, r.addr())
	r.wantOk(r.recv(), 1)
	e.side.handle(relay(roomR, n1, n2, 0, []byte("x")), r.addr()) // r's relay bucket; n2 has no endpoint
	e.lens("t0", 1, 1, 1, 1)

	quiet(time.Second)
	e.lens("1 s", 1, 1, 1, 1)
	if e.side.hasHello("127.0.0.1") || !e.side.hasHello("127.0.0.9") || !e.side.hasRelay(r.addr().String()) {
		t.Fatalf("1 s: want 127.0.0.1's hello bucket gone, 127.0.0.9's and r's relay bucket kept")
	}
	quiet(2 * time.Second)
	e.lens("2 s", 1, 1, 1, 0)

	quiet(44 * time.Second)
	e.lens("44 s", 1, 1, 1, 0)
	quiet(45 * time.Second)
	e.lens("45 s", 0, 1, 1, 0)

	// The sweep runs at most once a second, so the counter's edges are 89 s and 90 s.
	quiet(89 * time.Second)
	e.lens("89 s", 0, 1, 1, 0)
	quiet(90 * time.Second)
	e.lens("90 s", 0, 0, 1, 0)

	// The counter is gone (90 s), and the replayed HELLO1 meets its stale
	// cookie (good for at most 60 s): a fresh COOKIE, no registration.
	e.side.handle(first, r.addr())
	asCookie(t, r.recv())
	e.wantNoEndpoint(n1)
}

// R50 (a), (b): a datagram that is not a client's request, and a RELAY that
// is not from its from's live endpoint, take no bucket.
func TestNoBucketBeforeChecks(t *testing.T) {
	e := newSide(t, open)
	src := netip.MustParseAddrPort("127.0.0.2:1000")
	h0 := wire.Hello0{Number: n1}.Marshal()
	for i, mut := range []func(b []byte) []byte{
		func(b []byte) []byte { b[0] ^= 1; return b },
		func(b []byte) []byte { b[3] ^= 0x80; return b },
		func(b []byte) []byte { b[4] = 2; return b },
		func(b []byte) []byte { b[5] = wire.KindCookie; return b },
		func(b []byte) []byte { b[5] = wire.KindHelloOk; return b },
		func(b []byte) []byte { b[5] = wire.KindPong; return b },
		func(b []byte) []byte { b[5] = wire.KindDirect; return b },
		func(b []byte) []byte { b[5] = 0; return b },
		func(b []byte) []byte { b[5] = 9; return b },
		func(b []byte) []byte { return b[:5] },
	} {
		e.side.handle(mut(append([]byte(nil), h0...)), src)
		e.want.Malformed++
		e.check("bad header " + string(rune('0'+i)))
	}
	e.lens("after bad headers", 0, 0, 0, 0)

	// Review S2: a right header with the wrong length for its kind (WIRE.md
	// W2: HELLO0 and HELLO1 exactly 64, PING 30) takes no bucket either.
	tk := ticketOf(n1, 1)
	for _, w := range []struct {
		name string
		b    []byte
	}{
		{"63-byte HELLO0", h0[:63]},
		{"65-byte HELLO0", append(append([]byte(nil), h0...), 0)},
		{"63-byte HELLO1", hello1(n1, tk, [16]byte{}, 1)[:63]},
		{"65-byte HELLO1", append(hello1(n1, tk, [16]byte{}, 1), 0)},
		{"6-byte HELLO1", hello1(n1, tk, [16]byte{}, 1)[:6]},
		{"29-byte PING", ping(n1, 1, tk)[:29]},
		{"31-byte PING", append(ping(n1, 1, tk), 0)},
		{"64-byte PING", append(ping(n1, 1, tk), make([]byte, 34)...)},
	} {
		e.side.handle(w.b, src)
		e.want.Malformed++
		e.check(w.name)
		e.lens(w.name, 0, 0, 0, 0)
	}

	good := relay(roomR, n1, n2, 0, []byte("x"))
	bad := append([]byte(nil), good...)
	bad[0] ^= 1
	e.side.handle(bad, netip.MustParseAddrPort("127.0.0.1:2000"))
	e.want.Malformed++
	e.side.handle(good[:10], netip.MustParseAddrPort("127.0.0.1:2000"))
	e.want.Malformed++
	e.side.handle(good, netip.MustParseAddrPort("127.0.0.1:2001")) // n1 is not registered
	e.want.WrongSource++
	e.check("relays")
	e.lens("after relays", 0, 0, 0, 0)

	// The control: from the same source, a right-length HELLO0 that does not
	// decode (non-zero padding) does take a bucket, so the rows above were
	// refused by their length, not by anything about the source.
	e.side.handle(badPadHello0(n1), src)
	e.want.Malformed++
	e.check("right length, bad padding")
	e.lens("right length, bad padding", 0, 0, 1, 0)
}

// R50 (c): at the W4 defaults (10 a second, burst 10) a hello bucket is swept once it has been idle 1 s.
func TestHelloBucketIdle(t *testing.T) {
	e := newSide(t, Limits{})
	bad := badPadHello0(n1) // the right length (review S2), so it takes a bucket
	at := func(d time.Duration, ip string) {
		e.clk.set(t0.Add(d))
		e.side.handle(bad, netip.MustParseAddrPort(ip+":1000"))
	}
	at(0, "127.0.0.9") // sweeps at t0
	at(time.Millisecond, "127.0.0.2")
	at(time.Second, "127.0.0.3") // sweeps: .9 idle 1 s goes, .2 idle 0.999 s stays
	if e.side.hasHello("127.0.0.9") || !e.side.hasHello("127.0.0.2") || !e.side.hasHello("127.0.0.3") {
		t.Fatalf("1 s: want .9 gone, .2 and .3 kept")
	}
	e.lens("1 s", 0, 0, 2, 0)
	at(2*time.Second, "127.0.0.4")
	e.lens("2 s", 0, 0, 1, 0)
	if !e.side.hasHello("127.0.0.4") {
		t.Fatalf("2 s: the kept bucket is not .4's")
	}
}

// R50 (d) as revised by review S2: with MaxHelloSources 2 and the map full of
// two other addresses, a HELLO0 from a new address, and a HELLO1 or PING that
// is not from its number's live registered endpoint, are dropped (Rate); a
// HELLO1 keep-alive and a PING from n1's live endpoint are still served (each
// takes a bucket beyond the cap). Before S2 the keep-alive was dropped, so a
// spoofed flood that kept the map full locked every registered player out.
func TestHelloSourcesCap(t *testing.T) {
	e := newSide(t, Limits{MaxHelloSources: 2})
	r, q := e.client(), e.client() // q shares r's address 127.0.0.1, on another port
	h0 := wire.Hello0{Number: n1}.Marshal()
	e.side.handle(h0, r.addr())
	ck := asCookie(t, r.recv())
	e.side.handle(hello1(n1, r.ticket(n1), ck, 1), r.addr())
	r.wantOk(r.recv(), 1)
	e.wantEndpoint(n1, r)
	e.lens("registered", 1, 1, 1, 0)

	// fill moves the clock to t0+d, where the sweep removes every bucket idle
	// 1 s (127.0.0.1's among them), and fills the map with .2 and .3.
	fill := func(step string, d time.Duration) {
		t.Helper()
		e.clk.set(t0.Add(d))
		e.side.handle(badPadHello0(n1), netip.MustParseAddrPort("127.0.0.2:1000"))
		e.side.handle(badPadHello0(n1), netip.MustParseAddrPort("127.0.0.3:1000"))
		e.want.Malformed += 2
		e.check(step)
		e.lens(step, 1, 1, 2, 0)
		if e.side.hasHello("127.0.0.1") {
			t.Fatalf("%s: 127.0.0.1 still has a hello bucket; the fixture needs the map full without it", step)
		}
	}

	fill("full at 1 s", time.Second)
	e.side.handle(h0, r.addr()) // the cap stays for HELLO0, even from a registered endpoint
	e.want.Rate++
	e.check("HELLO0 while full")
	e.side.handle(ping(n1, 5, q.ticket(n1)), q.addr()) // n1's number and mac, not n1's endpoint
	e.want.Rate++
	e.check("PING from another port while full")
	e.side.handle(hello1(n2, q.ticket(n2), ck, 1), q.addr()) // n2 has no registration
	e.want.Rate++
	e.check("unregistered HELLO1 while full")
	e.lens("after the refusals", 1, 1, 2, 0)

	e.side.handle(hello1(n1, r.ticket(n1), ck, 2), r.addr()) // the keep-alive
	e.check("keep-alive while full")
	// The next datagram at r is this HELLO_OK: the HELLO0 above got no COOKIE.
	r.wantOk(r.recv(), 2)
	e.lens("keep-alive while full", 1, 1, 3, 0)

	fill("full at 2 s", 2*time.Second)
	e.side.handle(ping(n1, 7, r.ticket(n1)), r.addr())
	e.check("PING while full")
	r.wantPong(r.recv(), 7)
	e.lens("PING while full", 1, 1, 3, 0)

	// Once the others are idle the map has room: a HELLO0 from r is answered.
	e.clk.set(t0.Add(3 * time.Second))
	e.side.handle(h0, r.addr())
	asCookie(t, r.recv())
	e.lens("room again", 1, 1, 1, 0)
	e.check("room again")

	// Re-review RR2 (R223): the map full WITH r's own address in it (cap 2:
	// 127.0.0.1 and .2). The cap refuses only a NEW address, so r's HELLO0
	// (an address that already holds a bucket, say mid-registration) is
	// answered and Rate stays. A guard that refused whenever the map is full
	// would drop it.
	e.clk.set(t0.Add(3500 * time.Millisecond))
	e.side.handle(badPadHello0(n1), netip.MustParseAddrPort("127.0.0.2:1000"))
	e.want.Malformed++
	e.lens("full with r's own bucket", 1, 1, 2, 0)
	if !e.side.hasHello("127.0.0.1") {
		t.Fatalf("full with r's own bucket: 127.0.0.1 has no hello bucket; the fixture needs it in the full map")
	}
	e.side.handle(h0, r.addr())
	e.check("own bucket while full")
	asCookie(t, r.recv())
	e.lens("own bucket while full", 1, 1, 2, 0)
}

// R52 M2: configured RelayBurst, RelayRate and ForgetAfter are used, not the defaults.
func TestConfiguredLimits(t *testing.T) {
	e := newEnv(t, Limits{HelloRate: 1e6, HelloBurst: 1e6, RelayRate: 4, RelayBurst: 3, ForgetAfter: 10 * time.Second})
	a, b := e.client(), e.client()
	a.register(n1, 1)
	b.register(n2, 1)

	rel := func(i byte) []byte { return relay(roomR, n1, n2, 0, []byte{i}) }
	wantAtB := func(i byte) {
		t.Helper()
		if got := b.recv(); !bytes.Equal(got, rel(i)) {
			t.Fatalf("at b: %x, want relay %d", got, i)
		}
		e.want.Relayed++
		e.want.RelayBytesToday += uint64(len(rel(i)))
	}
	for i := byte(0); i < 4; i++ {
		a.send(rel(i))
	}
	for i := byte(0); i < 3; i++ { // burst 3: relay 3 is dropped
		wantAtB(i)
	}
	e.want.Rate++
	e.settle("relay 3") // read before the clock moves

	e.clk.add(250 * time.Millisecond) // one token at rate 4 (60 at the default 240)
	a.send(rel(10))
	a.send(rel(11))
	wantAtB(10)
	e.want.Rate++
	e.settle("relay 11")
	e.clk.add(250 * time.Millisecond)
	a.send(rel(12))
	wantAtB(12) // not 3 and not 11
	e.check("relay burst 3, rate 4")

	e.clk.set(t0.Add(10*time.Second - 100*time.Millisecond))
	e.wantEndpoint(n1, a)
	e.clk.set(t0.Add(10 * time.Second))
	e.wantNoEndpoint(n1)
}

func TestPreProbePermitBoundsTTLAndSingleUse(t *testing.T) {
	e := newSide(t, open)
	sid := [8]byte{'P', 'R', 'O', 'B', 'E', 1}

	// Fill global 256 active permits across 64 distinct joiners x 4 distinct sids; 257th from joiner 65 fails.
	toks := make([][16]byte, 256)
	joiners := make([]uint32, 256)
	sids := make([][8]byte, 256)
	for i := range toks {
		j := uint32(1000 + i/4)
		s := [8]byte{'P', 'R', 'O', 'B', 'E', byte(i % 4)}
		tok, ok := e.side.IssuePreProbePermit(s, j, n2, 100)
		if !ok || tok == ([16]byte{}) {
			t.Fatalf("permit %d: (%x, %v), want ok non-zero", i, tok, ok)
		}
		toks[i], joiners[i], sids[i] = tok, j, s
	}
	if _, ok := e.side.IssuePreProbePermit(sid, 9999, n2, 100); ok {
		t.Fatalf("257th permit succeeded, want cap 256")
	}

	// Wrong sid, joiner, or host fails WITHOUT burning the permit.
	if _, ok := e.side.ConsumePreProbePermit(toks[0], [8]byte{'X'}, joiners[0], n2); ok {
		t.Fatalf("wrong sid consumed permit")
	}
	if _, ok := e.side.ConsumePreProbePermit(toks[0], sids[0], n3, n2); ok {
		t.Fatalf("wrong joiner consumed permit")
	}
	if _, ok := e.side.ConsumePreProbePermit(toks[0], sids[0], joiners[0], n3); ok {
		t.Fatalf("wrong host consumed permit")
	}
	// Right tuple consumes once; replay fails.
	if _, ok := e.side.ConsumePreProbePermit(toks[0], sids[0], joiners[0], n2); !ok {
		t.Fatalf("first valid consume failed")
	}
	if _, ok := e.side.ConsumePreProbePermit(toks[0], sids[0], joiners[0], n2); ok {
		t.Fatalf("permit replay succeeded")
	}
	// One slot is now free.
	tokNew, ok := e.side.IssuePreProbePermit(sid, 9999, n2, 100)
	if !ok {
		t.Fatalf("issue after consume failed")
	}
	// Advance to 10s TTL: all remaining permits expire.
	e.clk.add(10 * time.Second)
	if _, ok := e.side.ConsumePreProbePermit(tokNew, sid, 9999, n2); ok {
		t.Fatalf("expired permit consumed")
	}
	if _, ok := e.side.IssuePreProbePermit(sid, 9999, n2, 100); !ok {
		t.Fatalf("issue after expiry failed")
	}
}

func TestPreProbePermitPerJoinerCapAndReplacement(t *testing.T) {
	e := newSide(t, open)
	s0 := [8]byte{'R', 0}
	s1 := [8]byte{'R', 1}
	s2 := [8]byte{'R', 2}
	s3 := [8]byte{'R', 3}
	s4 := [8]byte{'R', 4}

	// Re-issuing for the same (sid, joiner) replaces the previous permit.
	first, ok := e.side.IssuePreProbePermit(s0, n1, n2, 100)
	if !ok {
		t.Fatalf("first issue failed")
	}
	second, ok := e.side.IssuePreProbePermit(s0, n1, n2, 100)
	if !ok || second == first {
		t.Fatalf("replacement issue = (%x, %v), want distinct new token", second, ok)
	}
	if _, ok := e.side.ConsumePreProbePermit(first, s0, n1, n2); ok {
		t.Fatalf("replaced permit was still consumable")
	}
	if _, ok := e.side.ConsumePreProbePermit(second, s0, n1, n2); !ok {
		t.Fatalf("replacement permit failed consume")
	}

	// Issuing 5 distinct rooms for the same joiner evicts the oldest (s0), keeping s1..s4.
	var toks [5][16]byte
	sids := [5][8]byte{s0, s1, s2, s3, s4}
	for i, s := range sids {
		tok, ok := e.side.IssuePreProbePermit(s, n1, n2, 100)
		if !ok {
			t.Fatalf("issue s%d failed", i)
		}
		toks[i] = tok
	}
	if _, ok := e.side.ConsumePreProbePermit(toks[0], sids[0], n1, n2); ok {
		t.Fatalf("oldest permit s0 survived 5th issue for same joiner")
	}
	for i := 1; i < 5; i++ {
		if _, ok := e.side.ConsumePreProbePermit(toks[i], sids[i], n1, n2); !ok {
			t.Fatalf("permit s%d should still be active", i)
		}
	}

	// A single abusive joiner issuing 300 permits cannot exhaust the global 256 table for n3.
	for i := 0; i < 300; i++ {
		s := [8]byte{'D', 'O', 'S', byte(i >> 8), byte(i)}
		if _, ok := e.side.IssuePreProbePermit(s, n1, n2, 100); !ok {
			t.Fatalf("abusive retry %d failed", i)
		}
	}
	otherTok, ok := e.side.IssuePreProbePermit(s0, n3, n2, 100)
	if !ok {
		t.Fatalf("legitimate joiner n3 locked out by single-joiner spam")
	}
	if _, ok := e.side.ConsumePreProbePermit(otherTok, s0, n3, n2); !ok {
		t.Fatalf("legitimate joiner n3 permit failed consume")
	}
}

func TestPreProbeStampingAndPrePongServerRtt(t *testing.T) {
	e := newEnv(t, open)
	joiner, host, stranger := e.client(), e.client(), e.client()
	joiner.register(n1, 1)
	host.register(n2, 1)
	stranger.register(n3, 1)

	sid := [8]byte{'P', 'R', 'O', 'B', 'E', 2}
	tok, ok := e.side.IssuePreProbePermit(sid, n1, n2, 100)
	if !ok {
		t.Fatalf("IssuePreProbePermit failed")
	}

	// Send PreProbe with spoofed peer_ip/peer_port; server must stamp joiner's real endpoint.
	p0 := wire.PreProbe{
		ProbeToken: tok,
		From:       n1,
		To:         n2,
		Id:         0,
		TMs:        1234,
		PeerIp:     [4]byte{1, 2, 3, 4},
		PeerPort:   9999,
	}.Marshal()
	joiner.send(p0)
	got, err := wire.UnmarshalPreProbe(host.recv())
	if err != nil {
		t.Fatalf("host UnmarshalPreProbe: %v", err)
	}
	if got.ProbeToken != tok || got.From != n1 || got.To != n2 || got.Id != 0 || got.TMs != 1234 ||
		got.PeerIp != [4]byte{127, 0, 0, 1} || got.PeerPort != joiner.port() {
		t.Fatalf("stamped PreProbe = %+v, want PeerIp=127.0.0.1 PeerPort=%d", got, joiner.port())
	}
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(p0))
	e.check("after pre-probe 0")

	// Wait 120 ms, then resend id=0 (must NOT overwrite original send time!), wait 30 ms, host replies id=0 -> RTT must be 150 ms, not 30 ms.
	e.clk.add(120 * time.Millisecond)
	joiner.send(p0)
	_ = host.recv()
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(p0))
	e.clk.add(30 * time.Millisecond)
	pong0 := wire.PrePong{ProbeToken: tok, From: n2, To: n1, Id: 0, TMs: 1234}.Marshal()
	host.send(pong0)
	gotPong, err := wire.UnmarshalPrePong(joiner.recv())
	if err != nil {
		t.Fatalf("joiner UnmarshalPrePong: %v", err)
	}
	if gotPong.ProbeToken != tok || gotPong.From != n2 || gotPong.To != n1 || gotPong.Id != 0 || gotPong.TMs != 1234 {
		t.Fatalf("forwarded PrePong = %+v", gotPong)
	}
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(pong0))

	// Duplicate PrePong id=0 is forwarded or ignored for RTT, must not duplicate RTT sample.
	e.clk.add(50 * time.Millisecond)
	host.send(pong0)
	_ = joiner.recv()
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(pong0))

	// Second probe id=1 with 80 ms server-observed RTT.
	p1 := wire.PreProbe{ProbeToken: tok, From: n1, To: n2, Id: 1, TMs: 2000}.Marshal()
	joiner.send(p1)
	_ = host.recv()
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(p1))
	e.clk.add(80 * time.Millisecond)
	pong1 := wire.PrePong{ProbeToken: tok, From: n2, To: n1, Id: 1, TMs: 2000}.Marshal()
	host.send(pong1)
	_ = joiner.recv()
	e.want.Relayed++
	e.want.RelayBytesToday += uint64(len(pong1))

	// Invalid cases: wrong direction (joiner sending PrePong), malformed length, wrong source (stranger), wrong permit.
	stranger.send(wire.PreProbe{ProbeToken: tok, From: n1, To: n2, Id: 2}.Marshal())
	e.want.WrongSource++
	joiner.send(wire.PrePong{ProbeToken: tok, From: n1, To: n2, Id: 1}.Marshal())
	e.want.NotMember++
	joiner.send(wire.PreProbe{ProbeToken: [16]byte{0xEE}, From: n1, To: n2, Id: 2}.Marshal())
	e.want.NotMember++
	joiner.send(p0[:len(p0)-1])
	e.want.Malformed++
	pongShort := pong0[:len(pong0)-1]
	host.send(pongShort)
	e.want.Malformed++
	e.settle("invalid pre-probe/pre-pong drops")

	rtts, ok := e.side.ConsumePreProbePermit(tok, sid, n1, n2)
	if !ok {
		t.Fatalf("ConsumePreProbePermit failed")
	}
	if len(rtts) != 2 || rtts[0] != 150 || rtts[1] != 80 {
		t.Fatalf("observed relayRtts = %v, want [150 80]", rtts)
	}
}

func TestPreProbePermitConcurrentRace(t *testing.T) {
	e := newEnv(t, open)
	joiner, host := e.client(), e.client()
	joiner.register(n1, 1)
	host.register(n2, 1)
	sid := [8]byte{'R', 'A', 'C', 'E', 1}

	var wg sync.WaitGroup
	wg.Add(2)
	go func() {
		defer wg.Done()
		for i := 0; i < 64; i++ {
			tok, ok := e.side.IssuePreProbePermit(sid, n1, n2, 100)
			if !ok {
				continue
			}
			joiner.send(wire.PreProbe{ProbeToken: tok, From: n1, To: n2, Id: uint32(i)}.Marshal())
			host.send(wire.PrePong{ProbeToken: tok, From: n2, To: n1, Id: uint32(i)}.Marshal())
			_, _ = e.side.ConsumePreProbePermit(tok, sid, n1, n2)
		}
	}()
	go func() {
		defer wg.Done()
		for i := 0; i < 64; i++ {
			tok, ok := e.side.IssuePreProbePermit(sid, n1, n2, 100)
			if ok {
				_, _ = e.side.ConsumePreProbePermit(tok, sid, n1, n2)
			}
		}
	}()
	wg.Wait()
}
