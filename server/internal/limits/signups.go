package limits

import (
	"math"
	"sync"
	"time"
)

// SignupLimits are the new-player limits, all per hour: a bucket per address
// (PerAddrBurst, refilling PerAddrPerH an hour) and one for the server (Burst,
// PerH an hour).
type SignupLimits struct {
	PerAddrBurst, PerAddrPerH, Burst, PerH float64
}

// Signups throttles new-player sign-ups per address and server-wide. A
// sign-up takes one token from its address's bucket AND one from the server's;
// a refusal by either spends neither. Safe for concurrent use.
type Signups struct {
	mu        sync.Mutex
	lim       SignupLimits
	now       func() time.Time
	total     *Bucket
	addrs     map[string]*signupAddr
	idle      time.Duration // an address entry unused this long is full again
	swept     bool
	lastSweep time.Time
}

// signupAddr is one address's bucket and the time of its last admitted Take
// (Bucket keeps no last-use time of its own).
type signupAddr struct {
	b    *Bucket
	used time.Time
}

// sweepInterval is how often Take runs the sweep itself, at most.
const sweepInterval = time.Second

// refillTime is how long an unused bucket takes to be full again from empty
// (burst/rate, rounded up to the nanosecond): the udpside formula. A bucket
// idle that long is indistinguishable from a new one, so it may be dropped.
func refillTime(rate, burst float64) time.Duration {
	return time.Duration(math.Ceil(burst / rate * float64(time.Second)))
}

// NewSignups returns full buckets for the limits l, on the clock now. Every
// field of l must be >= 1; zero or fractional values are the caller's error.
func NewSignups(l SignupLimits, now func() time.Time) *Signups {
	return &Signups{
		lim:   l,
		now:   now,
		total: NewBucket(l.PerH/3600, l.Burst, now),
		addrs: make(map[string]*signupAddr),
		idle:  refillTime(l.PerAddrPerH/3600, l.PerAddrBurst),
	}
}

// Take admits one sign-up from addr: "" admitted (one token spent from the
// address's bucket and one from the server's), "addr" the address's bucket is
// empty, "total" the address has a token but the server's bucket is empty. A
// refusal spends nothing. The address is checked first. A fresh address that
// is refused is not stored (SL-T2a): an entry is made only by an admitted Take.
func (s *Signups) Take(addr string) (cause string) {
	s.mu.Lock()
	defer s.mu.Unlock()
	t := s.now()
	if !s.swept || t.Sub(s.lastSweep) >= sweepInterval {
		s.sweep(t)
	}
	e, known := s.addrs[addr]
	if known && !e.b.Peek() {
		return "addr"
	}
	// A fresh address's bucket would be full (burst >= 1), so it needs no peek.
	if !s.total.Peek() {
		return "total"
	}
	if !known {
		e = &signupAddr{b: NewBucket(s.lim.PerAddrPerH/3600, s.lim.PerAddrBurst, s.now)}
		s.addrs[addr] = e
	}
	// used is set only here, by an admitted Take (SL-T2c'): refusals spend
	// nothing, so a bucket unspent for the refill time is full and may go.
	e.used = t
	// Both peeked true under s.mu, and nothing else takes from these buckets.
	e.b.Take()
	s.total.Take()
	return ""
}

// Sweep drops address entries unused for the refill time. Not gated: it
// always sweeps (SL-T2b); the once-a-second gate is only Take's own sweep.
func (s *Signups) Sweep() {
	s.mu.Lock()
	defer s.mu.Unlock()
	s.sweep(s.now())
}

// sweep is Sweep with s.mu held.
func (s *Signups) sweep(t time.Time) {
	s.swept, s.lastSweep = true, t
	for k, e := range s.addrs {
		if t.Sub(e.used) >= s.idle {
			delete(s.addrs, k)
		}
	}
}

// Addrs is the number of address entries held.
func (s *Signups) Addrs() int {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.addrs)
}
