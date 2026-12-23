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
	"math"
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
	// MaxHelloSources caps the hello buckets (one per source address); when
	// the map is full a datagram from a new address is dropped and counted
	// under Rate (65536), unless it is a HELLO1 or PING from its number's live
	// registered endpoint (review S2).
	MaxHelloSources int
	// RelayBytesPerPlayerDay is how many bytes each player (a RELAY's from)
	// may have relayed per UTC day; past it a RELAY is dropped (4000000000).
	RelayBytesPerPlayerDay int64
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
	if l.MaxHelloSources == 0 {
		l.MaxHelloSources = 65536
	}
	if l.RelayBytesPerPlayerDay == 0 {
		l.RelayBytesPerPlayerDay = 4000000000
	}
	return l
}

// refillTime is how long an unused bucket takes to be full again from empty
// (burst/rate, rounded up to the nanosecond); a bucket idle that long is
// indistinguishable from a new one, so the sweep may remove it.
func refillTime(rate, burst float64) time.Duration {
	return time.Duration(math.Ceil(burst / rate * float64(time.Second)))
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
	Rate        uint64 // over a hello or relay bucket, or a new address while the hello buckets are at MaxHelloSources
	Auth        uint64 // HELLO1/PING mac wrong, HELLO1 counter not newer, number without a ticket
	NotMember   uint64 // RELAY: SameRoom false
	NoEndpoint  uint64 // RELAY: to has no live endpoint
	WrongSource uint64 // PING/RELAY not from the number's live registered endpoint
	ReadErrors  uint64 // read errors other than a closed conn
	WriteErrors uint64 // failed sends
	Relayed     uint64
	Allowance   uint64 // RELAY: over the sender's daily allowance
	// RelayBytesToday is the bytes relayed today (UTC), all players; 0 when
	// no relay has been made since the last 00:00 UTC.
	RelayBytesToday uint64
}

const (
	cookieSlot         = 30 * time.Second
	counterIdle        = 90 * time.Second // counter entries unused this long are swept
	sweepInterval               = time.Second
	maxPreProbePermits          = 256
	maxPreProbePermitsPerJoiner = 4
	preProbePermitTTL           = 10 * time.Second
	maxPreProbeIDs              = 64
	maxPreProbeRtts             = 16
	preProbeLen                 = wire.UdpHeader + 16 + 4 + 4 + 4 + 4 + 4 + 2 // 44
	prePongLen                  = wire.UdpHeader + 16 + 4 + 4 + 4 + 4         // 38
)

type preProbePermit struct {
	sid       [8]byte
	joiner    uint32
	host      uint32
	maxPingMs uint16
	issuedSeq uint64
	expiresAt time.Time
	sentAt    map[uint32]time.Time
	replied   map[uint32]bool
	relayRtts []uint32
}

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

// addrPortConn is the zero-allocation AddrPort I/O subset of *net.UDPConn.
type addrPortConn interface {
	ReadFromUDPAddrPort(b []byte) (int, netip.AddrPort, error)
	WriteToUDPAddrPort(b []byte, addr netip.AddrPort) (int, error)
}

// Side is the UDP server.
type Side struct {
	conn    net.PacketConn
	udpConn addrPortConn // non-nil for *net.UDPConn (zero-alloc AddrPort I/O)
	deps    Deps
	lim     Limits
	now     func() time.Time
	secret  [32]byte
	// Buckets unused this long are full again and are swept.
	helloIdle, relayIdle time.Duration

	// Only Serve's goroutine reads and writes lastSweep/swept.
	lastSweep time.Time
	swept     bool

	mu       sync.Mutex
	regs     map[uint32]reg
	counters map[uint32]counter
	helloB map[netip.Addr]*bucket
	relayB map[netip.AddrPort]*bucket
	counts Counts
	// The relay allowance: the UTC day (Unix seconds / 86400) the counts are
	// for, each from's relayed bytes that day (nil until the day's first
	// relay), and their sum.
	day        int64
	relayBytes map[uint32]int64
	relayTotal int64

	// pmu guards preProbes independently of mu so TCP permit calls never
	// contend with UDP registration/relay locks. Never nest mu and pmu.
	pmu             sync.Mutex
	preProbes       map[[16]byte]*preProbePermit
	nextPreProbeSeq uint64
}

// New returns a Side that serves conn; call Serve to run it.
func New(conn net.PacketConn, deps Deps, now func() time.Time) *Side {
	uc, _ := conn.(addrPortConn)
	s := &Side{
		conn:     conn,
		udpConn:  uc,
		deps:     deps,
		lim:      deps.Limits.withDefaults(),
		now:      now,
		regs:     map[uint32]reg{},
		counters: map[uint32]counter{},
		helloB:    map[netip.Addr]*bucket{},
		relayB:    map[netip.AddrPort]*bucket{},
		preProbes: map[[16]byte]*preProbePermit{},
	}
	s.helloIdle = refillTime(s.lim.HelloRate, s.lim.HelloBurst)
	s.relayIdle = refillTime(s.lim.RelayRate, s.lim.RelayBurst)
	if _, err := rand.Read(s.secret[:]); err != nil {
		panic("udpside: no random secret: " + err.Error())
	}
	return s
}

// Serve reads datagrams until the conn is closed, then returns nil. Any other
// read error is counted and the loop goes on.
func (s *Side) Serve() error {
	buf := make([]byte, 2048) // longer than any legal datagram, so an over-long one is seen whole
	if s.udpConn != nil {
		for {
			n, ap, err := s.udpConn.ReadFromUDPAddrPort(buf)
			if err != nil {
				if errors.Is(err, net.ErrClosed) {
					return nil
				}
				s.count(func(c *Counts) { c.ReadErrors++ })
				continue
			}
			s.handle(buf[:n], ap)
		}
	}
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
// ForgetAfter ago, under the ticket Deps.Ticket returns now. It calls
// Deps.Ticket on the caller's goroutine (not Serve's), so it must not be called
// while holding any lock that Deps.Ticket takes.
func (s *Side) Endpoint(number uint32) (netip.AddrPort, bool) {
	return s.liveAt(number, s.now())
}

// Limits returns the limits in use, defaults applied. They are set once in
// New and never written again, so no lock is taken.
func (s *Side) Limits() Limits { return s.lim }

// Counts returns a copy of the counters. RelayBytesToday is 0 when the stored
// day is not today (no relay yet since 00:00 UTC); nothing is reset here.
func (s *Side) Counts() Counts {
	today := utcDay(s.now())
	s.mu.Lock()
	defer s.mu.Unlock()
	c := s.counts
	c.RelayBytesToday = 0
	if s.relayBytes != nil && s.day == today {
		c.RelayBytesToday = uint64(s.relayTotal)
	}
	return c
}

func (s *Side) count(f func(*Counts)) {
	s.mu.Lock()
	f(&s.counts)
	s.mu.Unlock()
}

// liveAt looks the registration up under the lock, then asks for the ticket with the lock released.
func (s *Side) liveAt(number uint32, now time.Time) (netip.AddrPort, bool) {
	s.mu.Lock()
	r, ok := s.regs[number]
	s.mu.Unlock()
	if !ok || now.Sub(r.seen) >= s.lim.ForgetAfter {
		return netip.AddrPort{}, false
	}
	t, ok := s.deps.Ticket(number)
	if !ok || t != r.ticket {
		return netip.AddrPort{}, false
	}
	return r.ep, true
}

// IssuePreProbePermit creates a bounded (256 global active, 4 per joiner),
// 10 s TTL single-use permit allowing joiner and host to exchange
// PRE_PROBE/PRE_PONG datagrams through this UDP side for room sid. Any
// existing permit for the same (sid, joiner) pair is replaced, and issuing a
// 5th distinct-room permit for the same joiner evicts that joiner's oldest
// permit. Safe to call from any goroutine.
func (s *Side) IssuePreProbePermit(sid [8]byte, joiner, host uint32, maxPingMs uint16) ([16]byte, bool) {
	if joiner == 0 || host == 0 || joiner == host || maxPingMs == 0 {
		return [16]byte{}, false
	}
	now := s.now()
	s.pmu.Lock()
	defer s.pmu.Unlock()
	if s.preProbes == nil {
		s.preProbes = map[[16]byte]*preProbePermit{}
	}
	s.prunePreProbesLocked(now)
	// Replace any existing permit for (sid, joiner) so retries do not leak slots.
	for tok, p := range s.preProbes {
		if p.sid == sid && p.joiner == joiner {
			delete(s.preProbes, tok)
		}
	}
	// Cap active permits per joiner, evicting the oldest by monotonic issuedSeq.
	for {
		joinerCount := 0
		var oldestTok [16]byte
		var oldestSeq uint64
		for tok, p := range s.preProbes {
			if p.joiner != joiner {
				continue
			}
			if joinerCount == 0 || p.issuedSeq < oldestSeq {
				oldestTok, oldestSeq = tok, p.issuedSeq
			}
			joinerCount++
		}
		if joinerCount < maxPreProbePermitsPerJoiner {
			break
		}
		delete(s.preProbes, oldestTok)
	}
	if len(s.preProbes) >= maxPreProbePermits {
		return [16]byte{}, false
	}
	var tok [16]byte
	ok := false
	for i := 0; i < 4 && !ok; i++ {
		if _, err := rand.Read(tok[:]); err != nil {
			return [16]byte{}, false
		}
		if tok != ([16]byte{}) && s.preProbes[tok] == nil {
			ok = true
		}
	}
	if !ok {
		return [16]byte{}, false
	}
	s.nextPreProbeSeq++
	s.preProbes[tok] = &preProbePermit{
		sid:       sid,
		joiner:    joiner,
		host:      host,
		maxPingMs: maxPingMs,
		issuedSeq: s.nextPreProbeSeq,
		expiresAt: now.Add(preProbePermitTTL),
	}
	return tok, true
}

// ConsumePreProbePermit atomically consumes an unexpired permit matching
// (token, sid, joiner, host) and returns a copy of the server-observed relay
// RTT samples in milliseconds. A mismatched tuple leaves the permit intact.
// Safe to call from any goroutine.
func (s *Side) ConsumePreProbePermit(token [16]byte, sid [8]byte, joiner, host uint32) (relayRtts []uint32, ok bool) {
	now := s.now()
	s.pmu.Lock()
	defer s.pmu.Unlock()
	p := s.preProbes[token]
	if p == nil {
		return nil, false
	}
	if !now.Before(p.expiresAt) {
		delete(s.preProbes, token)
		return nil, false
	}
	if p.sid != sid || p.joiner != joiner || p.host != host {
		return nil, false
	}
	delete(s.preProbes, token)
	if len(p.relayRtts) > 0 {
		relayRtts = make([]uint32, len(p.relayRtts))
		copy(relayRtts, p.relayRtts)
	}
	return relayRtts, true
}

// prunePreProbesLocked removes expired pre-probe permits. s.pmu must be held.
func (s *Side) prunePreProbesLocked(now time.Time) {
	for tok, p := range s.preProbes {
		if !now.Before(p.expiresAt) {
			delete(s.preProbes, tok)
		}
	}
}

// handle is one datagram from src.
func (s *Side) handle(b []byte, src netip.AddrPort) {
	now := s.now()
	s.sweep(now)
	src = netip.AddrPortFrom(src.Addr().Unmap(), src.Port())
	// The header is checked before any bucket is taken, so a datagram that is
	// not a client's request costs no memory.
	if !src.Addr().Is4() || len(b) < wire.UdpHeader ||
		binary.LittleEndian.Uint32(b) != wire.MagicUDP || b[4] != wire.UdpVersion {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	switch kind := b[5]; kind {
	case wire.KindHello0, wire.KindHello1, wire.KindPing:
		// The exact length for the kind (WIRE.md W2) is checked before a
		// bucket is taken too (review S2): a datagram no client sends costs
		// no memory.
		if len(b) != helloLen(kind) {
			s.count(func(c *Counts) { c.Malformed++ })
			return
		}
		if !s.takeHello(now, src, b) {
			return
		}
		switch kind {
		case wire.KindHello0:
			s.hello0(b, src, now)
		case wire.KindHello1:
			s.hello1(b, src, now)
		default:
			s.ping(b, src, now)
		}
	case wire.KindRelay:
		s.relay(b, src, now)
	case wire.KindPreProbe:
		s.preProbe(b, src, now)
	case wire.KindPrePong:
		s.prePong(b, src, now)
	default: // DIRECT, every server-to-client kind, unknown kinds
		s.count(func(c *Counts) { c.Malformed++ })
	}
}

// pingLen is a PING's exact length (WIRE.md W2: header, u32 number, u32 t_ms, mac[16]).
const pingLen = wire.UdpHeader + 4 + 4 + 16

// helloLen is the exact length of a HELLO0, HELLO1 or PING.
func helloLen(kind uint8) int {
	if kind == wire.KindPing {
		return pingLen
	}
	return wire.HelloSize
}

// takeHello spends a token from the source address's hello bucket. While the
// map holds MaxHelloSources buckets, a new address is refused (counted Rate),
// except a HELLO1 or PING whose number's live registered endpoint is src
// (review S2: a spoofed flood that fills the map must not lock a registered
// player out). The cap stays for HELLO0, which anyone may send. The map then
// holds at most MaxHelloSources plus the live registrations.
// b has passed handle's header and length checks, so its number is b[6:10].
func (s *Side) takeHello(now time.Time, src netip.AddrPort, b []byte) bool {
	a := src.Addr()
	s.mu.Lock()
	full := s.helloB[a] == nil && len(s.helloB) >= s.lim.MaxHelloSources
	s.mu.Unlock()
	// Only Serve's goroutine adds to or sweeps helloB, so what was read above
	// still holds after live (which takes the lock itself and calls Deps).
	if full {
		if b[5] == wire.KindHello0 {
			s.count(func(c *Counts) { c.Rate++ })
			return false
		}
		if ep, ok := s.liveAt(binary.LittleEndian.Uint32(b[wire.UdpHeader:]), now); !ok || ep != src {
			s.count(func(c *Counts) { c.Rate++ })
			return false
		}
	}
	s.mu.Lock()
	defer s.mu.Unlock()
	e := s.helloB[a]
	if e == nil {
		e = &bucket{b: limits.NewBucket(s.lim.HelloRate, s.lim.HelloBurst, s.now)}
		s.helloB[a] = e
	}
	return s.spend(now, e)
}

// takeRelay spends a token from the source endpoint's relay bucket; it is
// called only for the live registered endpoint of the RELAY's from, so the
// relay buckets are bounded by the live registrations.
func (s *Side) takeRelay(now time.Time, src netip.AddrPort) bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	e := s.relayB[src]
	if e == nil {
		e = &bucket{b: limits.NewBucket(s.lim.RelayRate, s.lim.RelayBurst, s.now)}
		s.relayB[src] = e
	}
	return s.spend(now, e)
}

// spend is under s.mu.
func (s *Side) spend(now time.Time, e *bucket) bool {
	e.used = now
	if !e.b.TakeAt(now) {
		s.counts.Rate++
		return false
	}
	return true
}

// sweep removes, at most once a second: hello and relay buckets idle long
// enough to be full again (burst/rate: 1 s and 2 s at the W4 defaults),
// counters unused for 90 s, and registrations older than ForgetAfter.
// Only Serve's goroutine calls sweep, so the interval fast-path needs no lock.
func (s *Side) sweep(now time.Time) {
	if s.swept && now.Sub(s.lastSweep) < sweepInterval {
		return
	}
	s.swept, s.lastSweep = true, now
	s.mu.Lock()
	for k, e := range s.helloB {
		if now.Sub(e.used) >= s.helloIdle {
			delete(s.helloB, k)
		}
	}
	for k, e := range s.relayB {
		if now.Sub(e.used) >= s.relayIdle {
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
	s.mu.Unlock()
	s.pmu.Lock()
	s.prunePreProbesLocked(now)
	s.pmu.Unlock()
}

// cookieFor is mac16(secret, ip4 + port LE + slot as u64 LE).
func (s *Side) cookieFor(src netip.AddrPort, slot int64) [16]byte {
	ip := src.Addr().As4()
	var m [14]byte
	copy(m[0:4], ip[:])
	binary.LittleEndian.PutUint16(m[4:6], src.Port())
	binary.LittleEndian.PutUint64(m[6:14], uint64(slot))
	return wire.Mac16(s.secret[:], m[:])
}

func slotAt(now time.Time) int64 { return now.Unix() / int64(cookieSlot/time.Second) }

func (s *Side) send(b []byte, to netip.AddrPort) {
	var err error
	if s.udpConn != nil {
		_, err = s.udpConn.WriteToUDPAddrPort(b, to)
	} else {
		_, err = s.conn.WriteTo(b, net.UDPAddrFromAddrPort(to))
	}
	if err != nil {
		s.count(func(c *Counts) { c.WriteErrors++ })
	}
}

func (s *Side) sendCookie(src netip.AddrPort, now time.Time) {
	s.send(wire.Cookie{Cookie: s.cookieFor(src, slotAt(now))}.Marshal(), src)
}

func (s *Side) hello0(b []byte, src netip.AddrPort, now time.Time) {
	if _, err := wire.UnmarshalHello0(b); err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	s.sendCookie(src, now)
}

func (s *Side) hello1(b []byte, src netip.AddrPort, now time.Time) {
	m, err := wire.UnmarshalHello1(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	slot := slotAt(now)
	cur, prev := s.cookieFor(src, slot), s.cookieFor(src, slot-1)
	if !hmac.Equal(m.Cookie[:], cur[:]) && !hmac.Equal(m.Cookie[:], prev[:]) {
		s.sendCookie(src, now) // a stale cookie, or one taken for another endpoint
		return
	}
	ticket, ok := s.deps.Ticket(m.Number)
	mac := wire.Hello1Mac(ticket, m.Number, m.Cookie, m.Counter)
	if !ok || !hmac.Equal(m.Mac[:], mac[:]) {
		s.count(func(c *Counts) { c.Auth++ })
		return
	}
	// Whether a live registration exists at this endpoint, before this one replaces it.
	oldEp, wasLive := s.liveAt(m.Number, now)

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

func (s *Side) ping(b []byte, src netip.AddrPort, now time.Time) {
	m, err := wire.UnmarshalUdpPing(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	if ep, ok := s.liveAt(m.Number, now); !ok || ep != src {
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

func (s *Side) relay(b []byte, src netip.AddrPort, now time.Time) {
	h, ok := wire.ParseRelayHeader(b)
	if !ok {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	// Batch both registration lookups under one lock; Serve is the sole writer
	// to s.regs, so rTo remains valid after Deps calls run unlocked.
	s.mu.Lock()
	rFrom, okFrom := s.regs[h.From]
	if !okFrom || now.Sub(rFrom.seen) >= s.lim.ForgetAfter || rFrom.ep != src {
		s.counts.WrongSource++
		s.mu.Unlock()
		return
	}
	rTo, okTo := s.regs[h.To]
	s.mu.Unlock()

	if tFrom, ok := s.deps.Ticket(h.From); !ok || tFrom != rFrom.ticket {
		s.count(func(c *Counts) { c.WrongSource++ })
		return
	}
	if !s.takeRelay(now, src) {
		return
	}
	if !s.deps.SameRoom(h.Token, h.From, h.To) {
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	if !okTo || now.Sub(rTo.seen) >= s.lim.ForgetAfter {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	if tTo, ok := s.deps.Ticket(h.To); !ok || tTo != rTo.ticket {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	// The sender's allowance for the UTC day (design 5.7), after every other
	// check passed: a datagram that would take from's count past it is
	// dropped; one that fits (exactly too) is counted, then sent. A send that
	// then fails was already counted.
	s.mu.Lock()
	ok = s.chargeRelayLocked(h.From, int64(len(b)), now)
	s.mu.Unlock()
	if !ok {
		return
	}
	s.send(b, rTo.ep) // the received bytes, unchanged
}

// chargeRelayLocked checks and charges the sender's daily relay byte allowance
// and increments Relayed. s.mu must be held.
func (s *Side) chargeRelayLocked(from uint32, n int64, now time.Time) bool {
	day := utcDay(now)
	if s.relayBytes == nil || day != s.day {
		s.day, s.relayBytes, s.relayTotal = day, map[uint32]int64{}, 0
	}
	if s.relayBytes[from]+n > s.lim.RelayBytesPerPlayerDay {
		s.counts.Allowance++
		return false
	}
	s.relayBytes[from] += n
	s.relayTotal += n
	s.counts.Relayed++
	return true
}

func (s *Side) preProbe(b []byte, src netip.AddrPort, now time.Time) {
	if len(b) != preProbeLen {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	m, err := wire.UnmarshalPreProbe(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	s.mu.Lock()
	rFrom, okFrom := s.regs[m.From]
	if !okFrom || now.Sub(rFrom.seen) >= s.lim.ForgetAfter || rFrom.ep != src {
		s.counts.WrongSource++
		s.mu.Unlock()
		return
	}
	rTo, okTo := s.regs[m.To]
	s.mu.Unlock()

	if tFrom, ok := s.deps.Ticket(m.From); !ok || tFrom != rFrom.ticket {
		s.count(func(c *Counts) { c.WrongSource++ })
		return
	}
	if !s.takeRelay(now, src) {
		return
	}
	s.pmu.Lock()
	p := s.preProbes[m.ProbeToken]
	permitOk := p != nil && now.Before(p.expiresAt) && p.joiner == m.From && p.host == m.To
	s.pmu.Unlock()
	if !permitOk {
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	if !okTo || now.Sub(rTo.seen) >= s.lim.ForgetAfter {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	if tTo, ok := s.deps.Ticket(m.To); !ok || tTo != rTo.ticket {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	m.PeerIp = rFrom.ep.Addr().As4()
	m.PeerPort = rFrom.ep.Port()
	out := m.Marshal()

	// Charge under mu first, then re-check permit and record send time under
	// pmu so pmu and mu are never nested and dropped packets do not stamp sentAt.
	s.mu.Lock()
	ok := s.chargeRelayLocked(m.From, int64(len(out)), now)
	s.mu.Unlock()
	if !ok {
		return
	}

	s.pmu.Lock()
	p = s.preProbes[m.ProbeToken]
	if p == nil || !now.Before(p.expiresAt) || p.joiner != m.From || p.host != m.To {
		s.pmu.Unlock()
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	if p.sentAt == nil {
		p.sentAt = map[uint32]time.Time{}
	}
	if _, exists := p.sentAt[m.Id]; !exists && len(p.sentAt) < maxPreProbeIDs {
		p.sentAt[m.Id] = now
	}
	s.pmu.Unlock()
	s.send(out, rTo.ep)
}

func (s *Side) prePong(b []byte, src netip.AddrPort, now time.Time) {
	if len(b) != prePongLen {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	m, err := wire.UnmarshalPrePong(b)
	if err != nil {
		s.count(func(c *Counts) { c.Malformed++ })
		return
	}
	s.mu.Lock()
	rFrom, okFrom := s.regs[m.From]
	if !okFrom || now.Sub(rFrom.seen) >= s.lim.ForgetAfter || rFrom.ep != src {
		s.counts.WrongSource++
		s.mu.Unlock()
		return
	}
	rTo, okTo := s.regs[m.To]
	s.mu.Unlock()

	if tFrom, ok := s.deps.Ticket(m.From); !ok || tFrom != rFrom.ticket {
		s.count(func(c *Counts) { c.WrongSource++ })
		return
	}
	if !s.takeRelay(now, src) {
		return
	}
	s.pmu.Lock()
	p := s.preProbes[m.ProbeToken]
	permitOk := p != nil && now.Before(p.expiresAt) && p.host == m.From && p.joiner == m.To
	s.pmu.Unlock()
	if !permitOk {
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	if !okTo || now.Sub(rTo.seen) >= s.lim.ForgetAfter {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}
	if tTo, ok := s.deps.Ticket(m.To); !ok || tTo != rTo.ticket {
		s.count(func(c *Counts) { c.NoEndpoint++ })
		return
	}

	s.pmu.Lock()
	p = s.preProbes[m.ProbeToken]
	if p == nil || !now.Before(p.expiresAt) || p.host != m.From || p.joiner != m.To {
		s.pmu.Unlock()
		s.count(func(c *Counts) { c.NotMember++ })
		return
	}
	s.pmu.Unlock()

	s.mu.Lock()
	ok := s.chargeRelayLocked(m.From, int64(len(b)), now)
	s.mu.Unlock()
	if !ok {
		return
	}

	s.pmu.Lock()
	p = s.preProbes[m.ProbeToken]
	if p != nil && now.Before(p.expiresAt) && p.host == m.From && p.joiner == m.To && p.sentAt != nil {
		if sent, ok := p.sentAt[m.Id]; ok && !p.replied[m.Id] && len(p.relayRtts) < maxPreProbeRtts {
			if p.replied == nil {
				p.replied = map[uint32]bool{}
			}
			p.replied[m.Id] = true
			rtt := now.Sub(sent)
			if rtt < 0 {
				rtt = 0
			}
			p.relayRtts = append(p.relayRtts, uint32(rtt/time.Millisecond))
		}
	}
	s.pmu.Unlock()
	s.send(b, rTo.ep)
}

// utcDay is the UTC day t falls in, as days since 1970-01-01.
func utcDay(t time.Time) int64 { return t.UTC().Unix() / 86400 }
