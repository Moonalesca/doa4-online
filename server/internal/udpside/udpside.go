// Package udpside is the room side's UDP server (WIRE.md W2): HELLO0/COOKIE,
// HELLO1/HELLO_OK registration, PING/PONG, and RELAY between members of one
// room. It never logs (the server logs Counts; players are never named by
// address).
//
// Serve is the only goroutine that changes state; Endpoint and Counts may be
// called from any goroutine. Every Deps function is called with no lock of the
// Side held, and only from Serve's goroutine or from Endpoint's caller.
package udpside

import (
	"crypto/hmac"
	"crypto/rand"
	"encoding/binary"
	"errors"
	"net"
	"net/netip"
	"sync"
	"time"

	"d4ro/internal/limits"
	"d4ro/internal/wire"
)

// Limits are W4's UDP limits; a zero field means the W4 default.
type Limits struct {
	HelloRate   float64       // HELLO0, HELLO1, PING per source address a second (10)
	HelloBurst  float64       // (10)
	RelayRate   float64       // RELAY per source endpoint a second (240)
	RelayBurst  float64       // (480)
	ForgetAfter time.Duration // endpoint forgotten without a HELLO1 (45 s)
}

func (l Limits) withDefaults() Limits {
	if l.HelloRate == 0 {
		l.HelloRate = 10
	}
	if l.HelloBurst == 0 {
		l.HelloBurst = 10
	}
	if l.RelayRate == 0 {
		l.RelayRate = 240
	}
	if l.RelayBurst == 0 {
		l.RelayBurst = 480
	}
	if l.ForgetAfter == 0 {
		l.ForgetAfter = 45 * time.Second
	}
	return l
}

// Deps are the server's other parts, bound by the caller (Task 7).
type Deps struct {
	// Ticket returns the number's current udp_ticket (false: not signed in).
	Ticket func(number uint32) ([16]byte, bool)
	// SameRoom reports whether from and to are both members of the room with that token.
	SameRoom func(token [16]byte, from, to uint32) bool
	// EndpointChanged is called on a number's first registration and on every
	// move to a different endpoint; never on a keep-alive or when an endpoint
	// is forgotten.
	EndpointChanged func(number uint32)
	Limits          Limits
}

// Counts are drop counters by reason, plus relayed datagrams.
type Counts struct {
	Malformed   uint64 // undecodable, a kind the server does not take, a channel misfit, a non-IPv4 source
	Rate        uint64 // over a hello or relay bucket
	Auth        uint64 // HELLO1/PING mac wrong, HELLO1 counter not newer, number without a ticket
	NotMember   uint64 // RELAY: SameRoom false
	NoEndpoint  uint64 // RELAY: to has no live endpoint
	WrongSource uint64 // PING/RELAY not from the number's live registered endpoint
	ReadErrors  uint64 // read errors other than a closed conn
	WriteErrors uint64 // failed sends
	Relayed     uint64
}

const (
	cookieSlot    = 30 * time.Second
	bucketIdle    = 60 * time.Second // bucket entries unused this long are swept
	counterIdle   = 90 * time.Second // counter entries unused this long are swept
	sweepInterval = time.Second
)

type reg struct {
	ep     netip.AddrPort
	ticket [16]byte
	seen   time.Time
}

type counter struct {
	ticket [16]byte
	last   uint32
	used   time.Time
}

type bucket struct {
	b    *limits.Bucket
	used time.Time
}

// Side is the UDP server.
type Side struct {
	conn   net.PacketConn
	deps   Deps
	lim    Limits
	now    func() time.Time
	secret [32]byte

	mu        sync.Mutex
	regs      map[uint32]reg
	counters  map[uint32]counter
	helloB    map[netip.Addr]*bucket
	relayB    map[netip.AddrPort]*bucket
	lastSweep time.Time
	swept     bool
	counts    Counts
}

// New returns a Side that serves conn; call Serve to run it.
func New(conn net.PacketConn, deps Deps, now func() time.Time) *Side {
	s := &Side{
		conn:     conn,
		deps:     deps,
		lim:      deps.Limits.withDefaults(),
		now:      now,
		regs:     map[uint32]reg{},
		counters: map[uint32]counter{},
		helloB:   map[netip.Addr]*bucket{},
		relayB:   map[netip.AddrPort]*bucket{},
	}
	if _, err := rand.Read(s.secret[:]); err != nil {
		panic("udpside: no random secret: " + err.Error())
	}
	return s
}

// Serve reads datagrams until the conn is closed, then returns nil. Any other
// read error is counted and the loop goes on.
func (s *Side) Serve() error {
	buf := make([]byte, 2048) // longer than any legal datagram, so an over-long one is seen whole
	for {
		n, addr, err := s.conn.ReadFrom(buf)
		if err != nil {
			if errors.Is(err, net.ErrClosed) {
				return nil
			}
			s.count(func(c *Counts) { c.ReadErrors++ })
			continue
		}
		ua, ok := addr.(*net.UDPAddr)
		if !ok {
			s.count(func(c *Counts) { c.Malformed++ })
			continue
		}
		s.handle(buf[:n], ua.AddrPort())
	}
}

// Endpoint returns the number's live endpoint: registered less than
// ForgetAfter ago, under the ticket Deps.Ticket returns now.
func (s *Side) Endpoint(number uint32) (netip.AddrPort, bool) {
	return s.live(number)
}

// Counts returns a copy of the counters.
func (s *Side) Counts() Counts {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.counts
}

func (s *Side) count(f func(*Counts)) {
	s.mu.Lock()
	f(&s.counts)
	s.mu.Unlock()
}

// live looks the registration up under the lock, then asks for the ticket with the lock released.
func (s *Side) live(number uint32) (netip.AddrPort, bool) {
	s.mu.Lock()
	r, ok := s.regs[number]
	s.mu.Unlock()
	if !ok || s.now().Sub(r.seen) >= s.lim.ForgetAfter {
		return netip.AddrPort{}, false
	}
	t, ok := s.deps.Ticket(number)
	if !ok || t != r.ticket {
		return netip.AddrPort{}, false
	}
	return r.ep, true
}

// handle is one datagram from src.
func (s *Side) handle(b []byte, src netip.AddrPort) {
	now := s.now()
	s.sweep(now)
	src = netip.AddrPortFrom(src.Addr().Unmap(), src.Port())
	if !src.Addr().Is4() || len(b) < wire.UdpHeader {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	switch kind := b[5]; kind {
	case wire.KindHello0, wire.KindHello1, wire.KindPing:
		if !s.take(now, src, false) {
			return
		}
		switch kind {
		case wire.KindHello0:
			s.hello0(b, src)
		case wire.KindHello1:
			s.hello1(b, src, now)
		default:
			s.ping(b, src)
		}
	case wire.KindRelay:
		if !s.take(now, src, true) {
			return
		}
		s.relay(b, src)
	default: // DIRECT, every server-to-client kind, unknown kinds
		s.count(func(c *Counts) { c.Malformed++ })
	}
}

// take spends a token from src's hello bucket (by address) or relay bucket (by endpoint).
func (s *Side) take(now time.Time, src netip.AddrPort, relay bool) bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	var e *bucket
	if relay {
		e = s.relayB[src]
		if e == nil {
			e = &bucket{b: limits.NewBucket(s.lim.RelayRate, s.lim.RelayBurst, s.now)}
			s.relayB[src] = e
		}
	} else {
		e = s.helloB[src.Addr()]
		if e == nil {
			e = &bucket{b: limits.NewBucket(s.lim.HelloRate, s.lim.HelloBurst, s.now)}
			s.helloB[src.Addr()] = e
		}
	}
	e.used = now
	if !e.b.Take() {
		s.counts.Rate++
		return false
	}
	return true
}

// sweep removes idle buckets, counters and registrations, at most once a second.
func (s *Side) sweep(now time.Time) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.swept && now.Sub(s.lastSweep) < sweepInterval {
		return
	}
	s.swept, s.lastSweep = true, now
	for k, e := range s.helloB {
		if now.Sub(e.used) >= bucketIdle {
			delete(s.helloB, k)
		}
	}
	for k, e := range s.relayB {
		if now.Sub(e.used) >= bucketIdle {
			delete(s.relayB, k)
		}
	}
	for k, c := range s.counters {
		if now.Sub(c.used) >= counterIdle {
			delete(s.counters, k)
		}
	}
	for k, r := range s.regs {
		if now.Sub(r.seen) >= s.lim.ForgetAfter {
			delete(s.regs, k)
		}
	}
}

// cookieFor is mac16(secret, ip4 + port LE + slot as u64 LE).
func (s *Side) cookieFor(src netip.AddrPort, slot int64) [16]byte {
	ip := src.Addr().As4()
	m := append([]byte(nil), ip[:]...)
	m = binary.LittleEndian.AppendUint16(m, src.Port())
	m = binary.LittleEndian.AppendUint64(m, uint64(slot))
	return wire.Mac16(s.secret[:], m)
}

func (s *Side) slot() int64 { return s.now().Unix() / int64(cookieSlot/time.Second) }

func (s *Side) send(b []byte, to netip.AddrPort) {
	if _, err := s.conn.WriteTo(b, net.UDPAddrFromAddrPort(to)); err != nil {
		s.count(func(c *Counts) { c.WriteErrors++ })
	}
}

func (s *Side) sendCookie(src netip.AddrPort) {
	s.send(wire.Cookie{Cookie: s.cookieFor(src, s.slot())}.Marshal(), src)
}

func (s *Side) hello0(b []byte, src netip.AddrPort) {
	if _, err := wire.UnmarshalHello0(b); err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	s.sendCookie(src)
}

func (s *Side) hello1(b []byte, src netip.AddrPort, now time.Time) {
	m, err := wire.UnmarshalHello1(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	slot := s.slot()
	cur, prev := s.cookieFor(src, slot), s.cookieFor(src, slot-1)
	if !hmac.Equal(m.Cookie[:], cur[:]) && !hmac.Equal(m.Cookie[:], prev[:]) {
		s.sendCookie(src) // a stale cookie, or one taken for another endpoint
		return
	}
	ticket, ok := s.deps.Ticket(m.Number)
	mac := wire.Hello1Mac(ticket, m.Number, m.Cookie, m.Counter)
	if !ok || !hmac.Equal(m.Mac[:], mac[:]) {
		s.count(func(c *Counts) { c.Auth++ })
		return
	}
	// Whether a live registration exists at this endpoint, before this one replaces it.
	oldEp, wasLive := s.live(m.Number)

	s.mu.Lock()
	c, seen := s.counters[m.Number]
	if !seen || c.ticket != ticket {
		c = counter{ticket: ticket} // none yet, or a new sign-in: the counter starts over (last 0)
	}
	if m.Counter <= c.last {
		s.counts.Auth++
		s.mu.Unlock()
		return
	}
	c.last, c.used = m.Counter, now
	s.counters[m.Number] = c
	s.regs[m.Number] = reg{ep: src, ticket: ticket, seen: now}
	s.mu.Unlock()

	// Called before HELLO_OK is sent, so a client that has its HELLO_OK knows the call is done.
	if !wasLive || oldEp != src {
		if s.deps.EndpointChanged != nil {
			s.deps.EndpointChanged(m.Number)
		}
	}
	s.send(wire.HelloOk{Counter: m.Counter, Ip: src.Addr().As4(), Port: src.Port()}.Marshal(), src)
}

func (s *Side) ping(b []byte, src netip.AddrPort) {
	m, err := wire.UnmarshalUdpPing(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	if ep, ok := s.live(m.Number); !ok || ep != src {
		s.count(func(c *Counts) { c.WrongSource++ })
		return
	}
	ticket, ok := s.deps.Ticket(m.Number)
	mac := wire.UdpPingMac(ticket, m.Number, m.TMs)
	if !ok || !hmac.Equal(m.Mac[:], mac[:]) {
		s.count(func(c *Counts) { c.Auth++ })
		return
	}
	s.send(wire.UdpPong{TMs: m.TMs}.Marshal(), src)
}

func (s *Side) relay(b []byte, src netip.AddrPort) {
	m, err := wire.UnmarshalRelay(b)
	if err != nil || !m.PayloadFits() {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	if ep, ok := s.live(m.From); !ok || ep != src {
		s.count(func(c *Counts) { c.WrongSource++ })
		return
	}
	if !s.deps.SameRoom(m.Token, m.From, m.To) {
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	to, ok := s.live(m.To)
	if !ok {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	s.count(func(c *Counts) { c.Relayed++ })
	s.send(b, to) // the received bytes, unchanged
}
