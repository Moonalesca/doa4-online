package limits_test

import (
	"testing"
	"time"

	"d4ro/internal/limits"
)

type clock struct{ t time.Time }

func (c *clock) now() time.Time      { return c.t }
func (c *clock) add(d time.Duration) { c.t = c.t.Add(d) }
func newClock() *clock               { return &clock{t: time.Unix(1_800_000_000, 0)} }
func takes(b *limits.Bucket, n int) int {
	k := 0
	for i := 0; i < n; i++ {
		if b.Take() {
			k++
		}
	}
	return k
}

// The bucket starts full at burst: burst takes succeed in one instant, the next fails.
func TestBucketStartsFull(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(2, 5, c.now)
	if got := takes(b, 6); got != 5 {
		t.Fatalf("6 takes in one instant on burst 5: %d succeeded, want 5", got)
	}
}

// Refill at rate per second of the injected clock: at rate 2, 500 ms gives
// exactly one token and 499 ms none (both edges of the step).
func TestBucketRefillsAtRate(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(2, 5, c.now)
	takes(b, 5)
	c.add(499 * time.Millisecond)
	if b.Take() {
		t.Fatalf("take after 499 ms at rate 2 succeeded, want refused (0.998 tokens)")
	}

	c2 := newClock()
	b2 := limits.NewBucket(2, 5, c2.now)
	takes(b2, 5)
	c2.add(500 * time.Millisecond)
	if !b2.Take() {
		t.Fatalf("take after 500 ms at rate 2 refused, want one token")
	}
	if b2.Take() {
		t.Fatalf("second take after 500 ms at rate 2 succeeded, want only one token (not burst)")
	}

	// Two seconds give 4 tokens at rate 2, not 5 (burst) and not 2 (one a second).
	c3 := newClock()
	b3 := limits.NewBucket(2, 5, c3.now)
	takes(b3, 5)
	c3.add(2 * time.Second)
	if got := takes(b3, 6); got != 4 {
		t.Fatalf("takes after 2 s at rate 2 from empty: %d, want 4", got)
	}
}

// The bucket never holds more than burst, however long it idles.
func TestBucketCapsAtBurst(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(10, 3, c.now)
	takes(b, 1)
	c.add(time.Hour)
	if got := takes(b, 10); got != 3 {
		t.Fatalf("takes after an hour idle on burst 3: %d, want 3", got)
	}
}

// A clock that steps backwards adds no tokens, and the bucket resumes when the clock passes its last time.
func TestBucketClockBackwards(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(1, 1, c.now)
	takes(b, 1)
	c.add(-10 * time.Second)
	if b.Take() {
		t.Fatalf("take after the clock stepped back succeeded")
	}
	c.add(10 * time.Second) // back at the last take: still nothing
	if b.Take() {
		t.Fatalf("take at the last take's time succeeded")
	}
	c.add(time.Second)
	if !b.Take() {
		t.Fatalf("take one second after the last take refused")
	}
}

func TestBucketTakeAt(t *testing.T) {
	c := newClock()
	b := limits.NewBucket(2, 2, c.now)
	t0 := c.now()
	if !b.TakeAt(t0) || !b.TakeAt(t0) {
		t.Fatalf("initial burst 2 via TakeAt failed")
	}
	if b.TakeAt(t0.Add(499 * time.Millisecond)) {
		t.Fatalf("TakeAt at 499 ms succeeded, want refused")
	}
	if !b.TakeAt(t0.Add(500 * time.Millisecond)) {
		t.Fatalf("TakeAt at 500 ms refused, want 1 token")
	}
	if b.TakeAt(t0.Add(250 * time.Millisecond)) {
		t.Fatalf("TakeAt backwards in time succeeded, want refused")
	}
}
