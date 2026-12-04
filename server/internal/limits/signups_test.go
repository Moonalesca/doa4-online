package limits_test

import (
	"testing"
	"time"

	"d4ro/internal/limits"
)

// Peek reports whether a token is there and spends none; it refills as Take does.
func TestBucketPeekSpendsNothing(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(1, 1, c.now)
	if !b.Peek() {
		t.Fatalf("first Peek on a full burst-1 bucket: false, want true")
	}
	if !b.Peek() {
		t.Fatalf("second Peek on a full burst-1 bucket: false, want true (Peek spent the token)")
	}
	if !b.Take() {
		t.Fatalf("Take after two Peeks: false, want true (a Peek spent the token)")
	}
	if b.Peek() {
		t.Fatalf("Peek after the only token was taken: true, want false")
	}

	// Refill row: rate 2, burst 1. 500 ms give exactly one token.
	c2 := newClock()
	b2 := limits.NewBucket(2, 1, c2.now)
	if !b2.Take() {
		t.Fatalf("refill row: first Take: false, want true")
	}
	if b2.Peek() {
		t.Fatalf("refill row: Peek on the emptied bucket: true, want false")
	}
	c2.add(500 * time.Millisecond)
	if !b2.Peek() {
		t.Fatalf("refill row: Peek 500 ms later at rate 2: false, want true (Peek must refill)")
	}
	if !b2.Peek() {
		t.Fatalf("refill row: second Peek: false, want true (Peek spent the token)")
	}
	if !b2.Take() {
		t.Fatalf("refill row: Take after the Peeks: false, want true")
	}
}

func lim(perAddrBurst, perAddrPerH, burst, perH float64) limits.SignupLimits {
	return limits.SignupLimits{PerAddrBurst: perAddrBurst, PerAddrPerH: perAddrPerH, Burst: burst, PerH: perH}
}

func want(t *testing.T, s *limits.Signups, addr, cause, step string) {
	t.Helper()
	if got := s.Take(addr); got != cause {
		t.Fatalf("%s: Take(%q) = %q, want %q", step, addr, got, cause)
	}
}

// Five sign-ups from one address in one instant; the sixth is refused "addr";
// another address is not affected.
func TestSignupsPerAddrBurst(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1000, 1000), c.now)
	for i := 1; i <= 5; i++ {
		want(t, s, "a", "", "take "+string(rune('0'+i)))
	}
	want(t, s, "a", "addr", "take 6")
	want(t, s, "b", "", "other address")
}

// 6/h is one token per 600 s: 598 s after the refusal still none, 601 s one.
func TestSignupsRefillPerAddr(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1000, 1000), c.now)
	for i := 0; i < 5; i++ {
		want(t, s, "a", "", "burst")
	}
	want(t, s, "a", "addr", "take 6")
	c.add(598 * time.Second)
	want(t, s, "a", "addr", "+598 s (0.997 tokens)")
	c.add(3 * time.Second)
	want(t, s, "a", "", "+601 s (1.002 tokens)")
}

// A "total" refusal of a fresh address spends no address token (and, SL-T2a,
// stores none): c's five tokens are all there afterwards. 1000/h is one server
// token per 3.6 s, so each 3.7 s step admits one more.
func TestSignupsTotalRefusalSpendsNoAddrToken(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 2, 1000), c.now)
	want(t, s, "a", "", "a")
	want(t, s, "b", "", "b")
	want(t, s, "c", "total", "c, server empty")
	for i := 1; i <= 5; i++ {
		c.add(3700 * time.Millisecond)
		want(t, s, "c", "", "c after +3.7 s step "+string(rune('0'+i)))
	}
	c.add(3700 * time.Millisecond)
	want(t, s, "c", "addr", "c after a sixth +3.7 s step")
}

// Added by the implementer: the plan's test above refuses a FRESH address, which
// under SL-T2a has no stored bucket to spend from, so a Take that spends the
// address token before checking the server would survive it. Here the "total"
// refusal hits a KNOWN address (c, one token spent, four left).
func TestSignupsTotalRefusalOnKnownAddrSpendsNoAddrToken(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 2, 1000), c.now)
	want(t, s, "c", "", "c first")
	want(t, s, "a", "", "a")
	want(t, s, "c", "total", "c, server empty")
	for i := 1; i <= 4; i++ {
		c.add(3700 * time.Millisecond)
		want(t, s, "c", "", "c after +3.7 s step "+string(rune('0'+i)))
	}
	c.add(3700 * time.Millisecond)
	want(t, s, "c", "addr", "c after a fifth +3.7 s step")
}

// An "addr" refusal spends no server token: exactly two server tokens go, to a and b.
func TestSignupsAddrRefusalSpendsNoTotalToken(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(1, 6, 2, 1000), c.now)
	want(t, s, "a", "", "a")
	want(t, s, "a", "addr", "a again")
	want(t, s, "b", "", "b")
	want(t, s, "c", "total", "c")
}

// Both buckets empty: the address is checked first, so the cause is "addr".
func TestSignupsAddrCheckedFirst(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(1, 6, 1, 1000), c.now)
	want(t, s, "a", "", "a")
	want(t, s, "a", "addr", "a again, both empty")
}

// SL-T2a: a fresh address refused "total" is not stored.
func TestSignupsTotalRefusalStoresNoNewAddr(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1, 1000), c.now)
	want(t, s, "a", "", "a")
	want(t, s, "b", "total", "b")
	if got := s.Addrs(); got != 1 {
		t.Fatalf("Addrs after a admitted and fresh b refused total: %d, want 1", got)
	}
}

// Entries unused for the refill time 5/(6/3600) = 3000 s are swept.
func TestSignupsSweep(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1000, 1000), c.now)
	want(t, s, "a", "", "a")
	c.add(2990 * time.Second)
	s.Sweep()
	if got := s.Addrs(); got != 1 {
		t.Fatalf("Addrs after Sweep at +2990 s: %d, want 1", got)
	}
	c.add(20 * time.Second)
	s.Sweep()
	if got := s.Addrs(); got != 0 {
		t.Fatalf("Addrs after Sweep at +3010 s: %d, want 0", got)
	}
}

// Take sweeps too: a is swept by Take("b") at +3010 s, b is added.
func TestSignupsTakeSweeps(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1000, 1000), c.now)
	want(t, s, "a", "", "a")
	c.add(3010 * time.Second)
	want(t, s, "b", "", "b")
	if got := s.Addrs(); got != 1 {
		t.Fatalf("Addrs after Take(b) at +3010 s: %d, want 1 (a swept, b added)", got)
	}
}

// Added by the implementer, SL-T2b: an explicit Sweep is not held back by the
// once-a-second gate of the sweep Take runs. Take(b) at +2999.5 s sweeps and
// keeps a (2999.5 s < 3000 s); Sweep 0.6 s later must still drop a.
func TestSignupsExplicitSweepNotGated(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1000, 1000), c.now)
	want(t, s, "a", "", "a")
	c.add(2999500 * time.Millisecond)
	want(t, s, "b", "", "b")
	if got := s.Addrs(); got != 2 {
		t.Fatalf("Addrs after Take(b) at +2999.5 s: %d, want 2 (a not yet due)", got)
	}
	c.add(600 * time.Millisecond)
	s.Sweep()
	if got := s.Addrs(); got != 1 {
		t.Fatalf("Addrs after Sweep at +3000.1 s: %d, want 1 (a due, b kept)", got)
	}
}

// SL-T2c' (fix round 1): only an admitted Take sets used; a refusal does not
// keep an entry alive. Refill 1/(6/3600) = 600 s. a admitted at 0, refused
// "addr" at +10 s (0.017 tokens); at +590 s a is still held (590 s since the
// admission), at +601 s it is gone (601 s since the admission, though only
// 591 s since the refusal).
func TestSignupsRefusalDoesNotRefreshUsed(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(1, 6, 1000, 1000), c.now)
	want(t, s, "a", "", "a at 0")
	c.add(10 * time.Second)
	want(t, s, "a", "addr", "a at +10 s")
	c.add(580 * time.Second)
	s.Sweep()
	if got := s.Addrs(); got != 1 {
		t.Fatalf("Addrs after Sweep at +590 s, a admitted at 0: %d, want 1", got)
	}
	c.add(11 * time.Second)
	s.Sweep()
	if got := s.Addrs(); got != 0 {
		t.Fatalf("Addrs after Sweep at +601 s, a admitted at 0 and refused at +10 s: %d, want 0", got)
	}
}

// Fix round 1 (review Important 1): the server bucket refills at PerH/3600 a
// second, pinned from above. 1000/h: 3.5 s give 0.972 tokens, 3.7 s 1.028.
func TestSignupsServerRefillRate(t *testing.T) {
	c := newClock()
	s := limits.NewSignups(lim(5, 6, 1, 1000), c.now)
	want(t, s, "a", "", "a at 0")
	c.add(3500 * time.Millisecond)
	want(t, s, "b", "total", "b at +3.5 s (0.972 server tokens)")
	c.add(200 * time.Millisecond)
	want(t, s, "b", "", "b at +3.7 s (1.028 server tokens)")
}
