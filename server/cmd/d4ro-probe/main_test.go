package main

// The probe against the whole server (internal/app's Start on 127.0.0.1:0),
// and its failure lines. Plan Task 10 (ruling R4).

import (
	"bytes"
	"fmt"
	"io"
	"net"
	"net/netip"
	"os"
	"path/filepath"
	"regexp"
	"strings"
	"testing"
	"time"

	"d4ro/internal/app"
	"d4ro/internal/wire"
)

func startServer(t *testing.T, build, refuseText string) (host, port, pubHex string) {
	t.Helper()
	return startServerWith(t, build, refuseText, "")
}

// startServerWith adds extra settings (`, "key": value` pairs) to the file.
func startServerWith(t *testing.T, build, refuseText, extra string) (host, port, pubHex string) {
	t.Helper()
	dir := t.TempDir()
	pubHex, err := app.Keygen(dir)
	if err != nil {
		t.Fatal(err)
	}
	p := filepath.Join(dir, "d4ro.json")
	body := fmt.Sprintf(`{"listen_tcp": "127.0.0.1:0", "listen_udp": "127.0.0.1:0", "data_dir": "data", "key_file": "server.key",
 "builds": [{"id": %q, "refuse_text": %q}]%s}`, build, refuseText, extra)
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

const udpOkLine = "probe udp ok: a 22-byte COOKIE from the address and port HELLO0 went to\n"

// The whole server passes both legs: its COOKIE comes from the UDP socket
// HELLO0 went to (review S1).
func TestProbeSignsIn(t *testing.T) {
	host, port, pub := startServer(t, "m1-dev", "")
	out, code := probe("-host", host, "-port", port, "-key", pub)
	if code != 0 || out != udpOkLine+"probe ok number=1\n" {
		t.Fatalf("got %q exit %d", out, code)
	}
	// a second run is a second throwaway identity: a new record
	out, code = probe("-host", host, "-port", port, "-key", pub)
	if code != 0 || out != udpOkLine+"probe ok number=2\n" {
		t.Fatalf("second run: got %q exit %d", out, code)
	}
}

// Review S1, through run against the whole server: when the UDP side answers
// nothing (a hello burst below one token drops every HELLO0, counted Rate),
// the sign-in still succeeds and the probe fails on the UDP leg, exit 1.
func TestProbeUdpLegFailsAgainstServer(t *testing.T) {
	host, port, pub := startServerWith(t, "m1-dev", "", `, "udp_hello_burst": 0.5`)
	out, code := probe("-host", host, "-port", port, "-key", pub, "-timeout", "2s")
	if code != 1 || out != "probe failed: udp leg: no COOKIE in time\n" {
		t.Fatalf("got %q exit %d", out, code)
	}
}

// udpFake stands in for the server's UDP side: it listens on 127.0.0.1:0 (the
// endpoint the probe sends HELLO0 to) and answers each datagram with body,
// sent from the socket from (nil: the listening socket itself, as the real
// server's udpside.send does). The good body is the server's own
// wire.Cookie Marshal (udpside.sendCookie), so a row changes only the source
// or the body. It returns the endpoint and a channel of the datagrams it got.
func udpFake(t *testing.T, from *net.UDPConn, body []byte) (netip.AddrPort, chan []byte) {
	t.Helper()
	return udpFakeOn(t, listenUDP(t, "127.0.0.1:0"), from, body)
}

// udpFakeOn is udpFake on a socket the caller opened.
func udpFakeOn(t *testing.T, l, from *net.UDPConn, body []byte) (netip.AddrPort, chan []byte) {
	t.Helper()
	got := make(chan []byte, 64)
	go func() {
		buf := make([]byte, 2048)
		for {
			n, src, err := l.ReadFromUDPAddrPort(buf)
			if err != nil {
				return
			}
			got <- append([]byte(nil), buf[:n]...)
			if body == nil {
				continue
			}
			s := from
			if s == nil {
				s = l
			}
			s.WriteToUDPAddrPort(body, netip.AddrPortFrom(src.Addr().Unmap(), src.Port()))
		}
	}()
	ap := l.LocalAddr().(*net.UDPAddr).AddrPort()
	return netip.AddrPortFrom(ap.Addr().Unmap(), ap.Port()), got
}

func listenUDP(t *testing.T, addr string) *net.UDPConn {
	t.Helper()
	ua, err := net.ResolveUDPAddr("udp4", addr)
	if err != nil {
		t.Fatal(err)
	}
	c, err := net.ListenUDP("udp4", ua)
	if err != nil {
		t.Fatalf("listen %s: %v", addr, err)
	}
	t.Cleanup(func() { c.Close() })
	return c
}

// Review S1's check: the UDP leg passes only a 22-byte COOKIE from exactly the
// endpoint HELLO0 went to. A second loopback socket answering, on another port
// of the same address or on the same port of another address (127.0.0.2),
// makes it fail, as the game's carrier would drop that reply.
func TestUdpLeg(t *testing.T) {
	cookie := wire.Cookie{Cookie: [16]byte{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}}.Marshal()
	notCookieKind := append([]byte(nil), cookie...)
	notCookieKind[5] = wire.KindHelloOk // 22 bytes, the right header but another kind
	helloOk := wire.HelloOk{Counter: 1, Ip: [4]byte{127, 0, 0, 1}, Port: 1000}.Marshal()
	const number = 0x000101
	soon := func() time.Time { return time.Now().Add(3 * time.Second) }

	// The positive control: the fake's own socket answers with the COOKIE.
	ep, got := udpFake(t, nil, cookie)
	if err := udpLeg(ep.Addr(), ep.Port(), number, soon()); err != nil {
		t.Fatalf("COOKIE from the endpoint itself: %v, want nil", err)
	}
	if h := <-got; !bytes.Equal(h, wire.Hello0{Number: number}.Marshal()) {
		t.Fatalf("the probe sent %x, want a 64-byte HELLO0 for number %#x", h, number)
	}

	// Another port of the same address answers.
	other := listenUDP(t, "127.0.0.1:0")
	ep, _ = udpFake(t, other, cookie)
	if err := udpLeg(ep.Addr(), ep.Port(), number, soon()); err != errUdpOtherSource {
		t.Errorf("COOKIE from another port: %v, want %v", err, errUdpOtherSource)
	}

	// The same port number on another loopback address answers.
	l := listenUDP(t, "127.0.0.1:0")
	twin := listenUDP(t, fmt.Sprintf("127.0.0.2:%d", l.LocalAddr().(*net.UDPAddr).Port))
	ep, _ = udpFakeOn(t, l, twin, cookie)
	if err := udpLeg(ep.Addr(), ep.Port(), number, soon()); err != errUdpOtherSource {
		t.Errorf("COOKIE from the same port on 127.0.0.2: %v, want %v", err, errUdpOtherSource)
	}

	// The endpoint itself answers with something else.
	for _, c := range []struct {
		name string
		body []byte
	}{{"a 16-byte HELLO_OK", helloOk}, {"22 bytes of another kind", notCookieKind}, {"a 23-byte COOKIE", append(append([]byte(nil), cookie...), 0)}} {
		ep, _ = udpFake(t, nil, c.body)
		if err := udpLeg(ep.Addr(), ep.Port(), number, soon()); err != errUdpNotCookie {
			t.Errorf("%s: %v, want %v", c.name, err, errUdpNotCookie)
		}
	}

	// Nobody answers: HELLO0 is sent again every helloEvery until the deadline.
	ep, got = udpFake(t, nil, nil)
	start := time.Now()
	if err := udpLeg(ep.Addr(), ep.Port(), number, start.Add(1200*time.Millisecond)); err != errUdpNoAnswer {
		t.Errorf("no answer: %v, want %v", err, errUdpNoAnswer)
	}
	if el := time.Since(start); el < 1200*time.Millisecond {
		t.Errorf("no answer: gave up after %v, before the deadline", el)
	}
	if n := len(got); n < 2 {
		t.Errorf("no answer: %d HELLO0s sent, want at least 2 (one again after %v)", n, helloEvery)
	}

	// WELCOME's endpoint unusable: port 0.
	if err := udpLeg(netip.MustParseAddr("127.0.0.1"), 0, number, soon()); err == nil {
		t.Errorf("port 0: nil error")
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
