package main

// The probe against the whole server (internal/app's Start on 127.0.0.1:0),
// and its failure lines. Plan Task 10 (ruling R4).

import (
	"bytes"
	"fmt"
	"io"
	"net"
	"os"
	"path/filepath"
	"regexp"
	"strings"
	"testing"

	"d4ro/internal/app"
	"d4ro/internal/wire"
)

func startServer(t *testing.T, build, refuseText string) (host, port, pubHex string) {
	t.Helper()
	dir := t.TempDir()
	pubHex, err := app.Keygen(dir)
	if err != nil {
		t.Fatal(err)
	}
	p := filepath.Join(dir, "d4ro.json")
	body := fmt.Sprintf(`{"listen_tcp": "127.0.0.1:0", "listen_udp": "127.0.0.1:0", "data_dir": "data", "key_file": "server.key",
 "builds": [{"id": %q, "refuse_text": %q}]}`, build, refuseText)
	if err := os.WriteFile(p, []byte(body), 0o600); err != nil {
		t.Fatal(err)
	}
	st, err := app.LoadSettings(p)
	if err != nil {
		t.Fatal(err)
	}
	r, err := app.Start(st, io.Discard)
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(r.Close)
	host, port, err = net.SplitHostPort(r.TcpAddr)
	if err != nil {
		t.Fatal(err)
	}
	return host, port, pubHex
}

func probe(args ...string) (string, int) {
	var out, errb bytes.Buffer
	code := run(args, &out, &errb)
	return out.String() + errb.String(), code
}

var dotted = regexp.MustCompile(`\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}`)

func TestProbeSignsIn(t *testing.T) {
	host, port, pub := startServer(t, "m1-dev", "")
	out, code := probe("-host", host, "-port", port, "-key", pub)
	if code != 0 || out != "probe ok number=1\n" {
		t.Fatalf("got %q exit %d", out, code)
	}
	// a second run is a second throwaway identity: a new record
	out, code = probe("-host", host, "-port", port, "-key", pub)
	if code != 0 || out != "probe ok number=2\n" {
		t.Fatalf("second run: got %q exit %d", out, code)
	}
}

func TestProbeFailures(t *testing.T) {
	host, port, pub := startServer(t, "m1-dev", "")
	other := strings.Repeat("ab", 32)
	cases := []struct {
		name string
		args []string
		want string
	}{
		{"wrong key", []string{"-host", host, "-port", port, "-key", other}, "probe failed: CHALLENGE does not verify with the given key\n"},
		{"build not served", []string{"-host", host, "-port", port, "-key", pub, "-build", "m1-other"},
			"probe failed: refused code 1: This version of DOA4 Online is not served here. Update the game.\n"},
		{"short key", []string{"-host", host, "-port", port, "-key", "abcd"}, "probe failed: -key must be 64 hex digits\n"},
		{"no host", []string{"-port", port, "-key", pub}, "probe failed: -host and -port (1 to 65535) are required\n"},
	}
	for _, c := range cases {
		out, code := probe(c.args...)
		if code != 1 || out != c.want {
			t.Errorf("%s: got %q exit %d, want %q exit 1", c.name, out, code, c.want)
		}
	}
	// nothing listening: a port taken and released again
	l, err := net.Listen("tcp4", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	_, free, _ := net.SplitHostPort(l.Addr().String())
	l.Close()
	out, code := probe("-host", "127.0.0.1", "-port", free, "-key", pub, "-timeout", "3s")
	if code != 1 || out != "probe failed: cannot connect\n" {
		t.Errorf("unbound port: got %q exit %d", out, code)
	}
	if dotted.MatchString(out) {
		t.Errorf("a reason names an address: %q", out)
	}
}

// F4: a REFUSE carries the zero mac, so any peer can forge one; its text is
// shown sanitised. A one-shot listener answers HELLO with a REFUSE whose text
// holds 0x07, 0x1B, 0x7F and 0x80 (bytes the real server's Marshal refuses).
func TestProbeRefuseTextSanitised(t *testing.T) {
	l, err := net.Listen("tcp4", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	defer l.Close()
	text := []byte{'a', 0x07, 'b', 0x1B, 'c', 0x7F, 0x80, ' ', '~'}
	go func() {
		c, err := l.Accept()
		if err != nil {
			return
		}
		defer c.Close()
		if _, err := wire.ReadFrame(c, nil, wire.DirClient, 1); err != nil {
			return
		}
		body := append([]byte{2, byte(len(text))}, text...) // u8 code, str120 text, built by hand
		wire.WriteFrame(c, nil, wire.DirServer, wire.Frame{Type: wire.TypeRefuse, Seq: 1, Body: body})
	}()
	host, port, _ := net.SplitHostPort(l.Addr().String())
	out, code := probe("-host", host, "-port", port, "-key", strings.Repeat("ab", 32))
	if code != 1 || out != "probe failed: refused code 2: a?b?c?? ~\n" {
		t.Fatalf("got %q exit %d", out, code)
	}
}

func TestSanitise(t *testing.T) {
	edges := string([]byte{0x1F, 0x20, 0x7E, 0x7F, 0xFF})
	if got := sanitise(edges); got != "? ~??" {
		t.Errorf("edges: got %q", got)
	}
	long := strings.Repeat("x", 119) + "YZ"
	if got := sanitise(long); len(got) != 120 || got[119] != 'Y' {
		t.Errorf("121 bytes: got %d bytes ending %q", len(got), got[len(got)-1:])
	}
	if got := sanitise(""); got != "" {
		t.Errorf("empty: got %q", got)
	}
}

func TestProbeRefusedBuildText(t *testing.T) {
	host, port, pub := startServer(t, "m1-dev", "Update to 0.4.")
	out, code := probe("-host", host, "-port", port, "-key", pub)
	if code != 1 || out != "probe failed: refused code 1: Update to 0.4.\n" {
		t.Fatalf("got %q exit %d", out, code)
	}
}
