// Package limits holds the server's rate limiters.
package limits

import (
	"sync"
	"time"
)

// Bucket is a token bucket: it starts full at burst tokens, refills at rate
// tokens per second of its clock, never holds more than burst, and Take spends
// one token. A clock that steps backwards adds nothing until it passes the
// last time the bucket saw. Safe for concurrent use.
type Bucket struct {
	mu     sync.Mutex
	rate   float64
	burst  float64
	tokens float64
	last   time.Time
	now    func() time.Time
}

// NewBucket returns a full bucket.
func NewBucket(rate, burst float64, now func() time.Time) *Bucket {
	return &Bucket{rate: rate, burst: burst, tokens: burst, last: now(), now: now}
}

// Take spends one token and reports whether there was one.
func (b *Bucket) Take() bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	b.refill()
	if b.tokens >= 1 {
		b.tokens--
		return true
	}
	return false
}

// Peek refills as Take does and reports whether a token is there, spending none.
func (b *Bucket) Peek() bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	b.refill()
	return b.tokens >= 1
}

// refill adds the tokens earned since the last time the bucket saw, capped at
// burst. The caller holds mu.
func (b *Bucket) refill() {
	t := b.now()
	if t.After(b.last) {
		b.tokens += t.Sub(b.last).Seconds() * b.rate
		if b.tokens > b.burst {
			b.tokens = b.burst
		}
		b.last = t
	}
}
