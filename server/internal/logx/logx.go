// Package logx is the real-online server's log (plan Task 7). The rest of the
// server logs through two calls only: Count(name, n), which adds to a named
// counter, and Error(where, err). Neither takes an address or a player name: a
// player is named by number where it must be named at all, and the counters
// are printed as one line once a minute (Tick) and at the end (the program
// calls Tick from its own timer). Error text is passed through Redact, which
// replaces anything shaped like an IPv4 or IPv6 address, so a system error
// that quotes a socket's endpoints cannot write one into the log.
//
// The program's first line ("listening tcp ... udp ...", the server's own bind
// addresses, ledger R5) is written by the program itself, not through logx.
package logx

import (
	"fmt"
	"io"
	"log"
	"regexp"
	"sort"
	"strings"
	"sync"
)

// Log is one server's log. Safe for concurrent use.
type Log struct {
	mu     sync.Mutex
	out    *log.Logger
	counts map[string]int64
	gauges []gauge
}

type gauge struct {
	name string
	f    func() int64
}

// New returns a log writing to w, each line prefixed with the date and time.
func New(w io.Writer) *Log {
	return &Log{out: log.New(w, "", log.LstdFlags), counts: map[string]int64{}}
}

// Count adds n to the counter name (printed by Tick).
func (l *Log) Count(name string, n int) {
	l.mu.Lock()
	l.counts[name] += int64(n)
	l.mu.Unlock()
}

// Error writes one line "error <where>: <err>" at once, the error text redacted.
func (l *Log) Error(where string, err error) {
	l.Count("errors", 1)
	l.out.Print(Redact("error " + where + ": " + fmt.Sprint(err)))
}

// Gauge registers a value read at every Tick (the UDP side's drop counts, the
// store's sync failures). It is how the program wires counters kept by other
// packages into the minute line; it takes no address or name either.
func (l *Log) Gauge(name string, f func() int64) {
	l.mu.Lock()
	l.gauges = append(l.gauges, gauge{name, f})
	l.mu.Unlock()
}

// Tick writes the counter line: "counts a=1 b=2 ...", counters and gauges
// sorted by name. Counters are totals since the start, never reset.
func (l *Log) Tick() {
	l.mu.Lock()
	vals := make(map[string]int64, len(l.counts)+len(l.gauges))
	for k, v := range l.counts {
		vals[k] = v
	}
	gs := append([]gauge(nil), l.gauges...)
	l.mu.Unlock()
	for _, g := range gs { // read with no lock of ours held
		vals[g.name] = g.f()
	}
	keys := make([]string, 0, len(vals))
	for k := range vals {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	var b strings.Builder
	b.WriteString("counts")
	for _, k := range keys {
		fmt.Fprintf(&b, " %s=%d", k, vals[k])
	}
	l.out.Print(Redact(b.String()))
}

var (
	ipv4 = regexp.MustCompile(`\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}`)
	// An IPv6 literal: at least two colon-separated hex groups with a "::" or
	// at least seven colons, optionally in brackets.
	ipv6 = regexp.MustCompile(`\[?[0-9A-Fa-f]{0,4}(:[0-9A-Fa-f]{0,4}){2,7}\]?`)
)

// Redact replaces IPv4 and IPv6 address shapes in s with "<addr>".
func Redact(s string) string {
	s = ipv4.ReplaceAllString(s, "<addr>")
	return ipv6.ReplaceAllStringFunc(s, func(m string) string {
		// "a:b" (one colon, e.g. "error x: y" never matches: {2,7} needs two
		// colons) and clock times "12:00:00" are left alone: an address has a
		// "::" or at least seven colons.
		if strings.Contains(m, "::") || strings.Count(m, ":") >= 7 {
			return "<addr>"
		}
		return m
	})
}
