package logx

import (
	"bytes"
	"errors"
	"regexp"
	"strings"
	"testing"
)

// An error whose text quotes socket endpoints (as net.OpError does) is logged
// with every address shape replaced; the rest of the text stays.
func TestErrorRedactsAddresses(t *testing.T) {
	var b bytes.Buffer
	l := New(&b)
	l.Error("accept", errors.New("read tcp 127.0.0.1:7400->10.0.0.2:5555: wsarecv: reset"))
	l.Error("accept", errors.New("read tcp [::1]:7400->[fe80::1]:5555: reset; at 12:00:00"))
	out := b.String()
	if regexp.MustCompile(`\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}`).MatchString(out) || strings.Contains(out, "::1") || strings.Contains(out, "fe80") {
		t.Fatalf("log holds an address:\n%s", out)
	}
	if !strings.Contains(out, "error accept: read tcp <addr>:7400-><addr>:5555: wsarecv: reset") || !strings.Contains(out, "at 12:00:00") {
		t.Fatalf("log lost the error text:\n%s", out)
	}
}

func TestTickPrintsCountersAndGauges(t *testing.T) {
	var b bytes.Buffer
	l := New(&b)
	l.Count("signins", 2)
	l.Count("signins", 1)
	l.Gauge("udp_relayed", func() int64 { return 5 })
	l.Error("x", errors.New("y"))
	l.Tick()
	lines := strings.Split(strings.TrimSpace(b.String()), "\n")
	if !strings.HasSuffix(lines[len(lines)-1], " counts errors=1 signins=3 udp_relayed=5") {
		t.Fatalf("counter line %q", lines[len(lines)-1])
	}
}
