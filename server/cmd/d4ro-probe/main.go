// Command d4ro-probe signs in to a d4ro-server once, through the server's own
// wire and handshake code (internal/wire), with a throwaway identity made in
// memory, then runs a UDP leg (review S1): HELLO0 to the server's address and
// WELCOME's udp_port, and a 22-byte COOKIE must come back from exactly that
// address and port. It prints "probe udp ok: ..." and then
// "probe ok number=<n>" (exit 0), or one line "probe failed: <reason>" (exit
// 1; a UDP leg failure reads "probe failed: udp leg: <reason>"). It writes no
// file. Plan Task 10 (used by Task 22 Step 2 through tools/rpo_probe.py, which
// keeps the last "probe ok number=" or "probe failed:" line); ruling R4.
//
//	d4ro-probe -host <ipv4 or name> -port <port> -key <64 hex: the server's public key> [-build m1-dev] [-timeout 5s]
//
// The key verifies CHALLENGE (WIRE.md W1). The probe connects over IPv4 only
// (ruling R54e). Each run makes a new player record on the server (a new key
// is a new record, design section 7). The reason never names an address.
package main

import (
	"bytes"
	"crypto/ecdh"
	"crypto/ed25519"
	"crypto/rand"
	"encoding/hex"
	"errors"
	"flag"
	"fmt"
	"io"
	"net"
	"net/netip"
	"os"
	"strconv"
	"time"

	"d4ro/internal/wire"
)

// probeName is the throwaway identity's name: 5 capital letters, no space, which
// the server's gamertag rule accepts (1 to 15 of A-Z, a-z, 0-9 and single inner spaces).
const probeName = "PROBE"

func main() {
	os.Exit(run(os.Args[1:], os.Stdout, os.Stderr))
}

func run(args []string, stdout, stderr io.Writer) int {
	fs := flag.NewFlagSet("d4ro-probe", flag.ContinueOnError)
	fs.SetOutput(stderr)
	host := fs.String("host", "", "server address: an IPv4 literal or a name resolved to IPv4")
	port := fs.Int("port", 7400, "server TCP port")
	key := fs.String("key", "", "the server's Ed25519 public key, 64 hex digits")
	build := fs.String("build", "m1-dev", "the build id sent in HELLO")
	timeout := fs.Duration("timeout", 5*time.Second, "time limit for the whole probe (sign-in and UDP leg)")
	if err := fs.Parse(args); err != nil {
		return 2
	}
	fail := func(format string, a ...any) int {
		fmt.Fprintf(stdout, "probe failed: %s\n", fmt.Sprintf(format, a...))
		return 1
	}
	pub, err := hex.DecodeString(*key)
	if err != nil || len(pub) != ed25519.PublicKeySize {
		return fail("-key must be 64 hex digits")
	}
	if *host == "" || *port <= 0 || *port > 65535 {
		return fail("-host and -port (1 to 65535) are required")
	}
	if len(*build) > wire.MaxBuildId {
		return fail("-build longer than %d bytes", wire.MaxBuildId)
	}
	deadline := time.Now().Add(*timeout)
	w, conn, err := signIn(*host, *port, ed25519.PublicKey(pub), *build, deadline)
	if err != nil {
		return fail("%v", err)
	}
	defer conn.Close() // signed in through the UDP leg, as the game is
	// The UDP leg's address is the one the TCP connection reached (a name is
	// resolved once, by the dial).
	var srvIP netip.Addr
	if ta, ok := conn.RemoteAddr().(*net.TCPAddr); ok {
		srvIP = ta.AddrPort().Addr().Unmap()
	}
	if err := udpLeg(srvIP, w.UdpPort, w.Number, deadline); err != nil {
		return fail("udp leg: %v", err)
	}
	fmt.Fprintf(stdout, "probe udp ok: a 22-byte COOKIE from the address and port HELLO0 went to\n")
	fmt.Fprintf(stdout, "probe ok number=%d\n", w.Number)
	return 0
}

var (
	errUdpNoAnswer    = errors.New("no COOKIE in time")
	errUdpOtherSource = errors.New("a reply came from another address or port than HELLO0 went to (the game drops it)")
	errUdpNotCookie   = errors.New("the reply is not a 22-byte COOKIE")
)

// helloEvery is how often HELLO0 is sent again while no reply has come (a
// datagram can be lost).
const helloEvery = 500 * time.Millisecond

// udpLeg is review S1's UDP leg: HELLO0 (WIRE.md W2) to ip:port, the server's
// address as the TCP connection reached it (the game's carrier uses that
// address too, ruling R89) and WELCOME's udp_port. It requires the first reply
// to be a 22-byte COOKIE whose source is exactly ip:port: the game's carrier
// drops any datagram from another source (rpo_carrier.cpp, drop_source), so a
// server whose replies leave from another address cannot register a player.
// The reason never names an address.
func udpLeg(ip netip.Addr, port uint16, number uint32, deadline time.Time) error {
	if !ip.Is4() || port == 0 {
		return errors.New("WELCOME gave no usable UDP endpoint")
	}
	to := netip.AddrPortFrom(ip, port)
	c, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4zero, Port: 0})
	if err != nil {
		return errors.New("cannot open a UDP socket")
	}
	defer c.Close()
	h0 := wire.Hello0{Number: number}.Marshal()
	buf := make([]byte, 2048)
	for {
		if !time.Now().Before(deadline) {
			return errUdpNoAnswer
		}
		if _, err := c.WriteToUDPAddrPort(h0, to); err != nil {
			return errors.New("cannot send HELLO0")
		}
		wait := time.Now().Add(helloEvery)
		if wait.After(deadline) {
			wait = deadline
		}
		c.SetReadDeadline(wait)
		n, from, err := c.ReadFromUDPAddrPort(buf)
		if err != nil {
			var ne net.Error
			if errors.As(err, &ne) && ne.Timeout() {
				continue // send HELLO0 again, or end at the deadline
			}
			return errors.New("the UDP socket failed")
		}
		if netip.AddrPortFrom(from.Addr().Unmap(), from.Port()) != to {
			return errUdpOtherSource
		}
		if n != 22 {
			return errUdpNotCookie
		}
		if _, err := wire.UnmarshalCookie(buf[:n]); err != nil {
			return errUdpNotCookie
		}
		return nil
	}
}

var (
	errConnect  = errors.New("cannot connect")
	errNoAnswer = errors.New("no answer in time")
	errBadFrame = errors.New("a frame from the server did not check out")
	errVerify   = errors.New("CHALLENGE does not verify with the given key")
)

// readFrame maps every read failure to a reason that names no address.
func readFrame(conn net.Conn, key []byte, seq uint32) (wire.Frame, error) {
	f, err := wire.ReadFrame(conn, key, wire.DirServer, seq)
	if err == nil {
		return f, nil
	}
	var ne net.Error
	if errors.As(err, &ne) && ne.Timeout() {
		return f, errNoAnswer
	}
	if errors.Is(err, io.EOF) || errors.Is(err, io.ErrUnexpectedEOF) {
		return f, errors.New("the server closed the connection")
	}
	if errors.Is(err, wire.ErrFrameLen) || errors.Is(err, wire.ErrFrameMac) || errors.Is(err, wire.ErrFrameSeq) {
		return f, errBadFrame
	}
	return f, errors.New("the connection failed")
}

// refused turns a REFUSE frame (zero mac, ledger R11) into its reason. The text
// is shown sanitised: a REFUSE carries no mac, so any peer at the address can
// forge one (Task 10 fix round, F4).
func refused(f wire.Frame) error {
	r, err := wire.UnmarshalRefuse(f.Body)
	if err != nil {
		return errBadFrame
	}
	return fmt.Errorf("refused code %d: %s", r.Code, sanitise(r.Text))
}

// sanitise is the game client's rule for REFUSE text (rpo::SanitiseRefuseText):
// at most 120 bytes, every byte outside 0x20-0x7E replaced by '?'.
func sanitise(s string) string {
	b := []byte(s)
	if len(b) > wire.MaxRefuseText {
		b = b[:wire.MaxRefuseText]
	}
	for i, c := range b {
		if c < 0x20 || c > 0x7E {
			b[i] = '?'
		}
	}
	return string(b)
}

// signIn runs HELLO to WELCOME (WIRE.md W1) and returns the WELCOME and the
// open connection (the caller closes it).
func signIn(host string, port int, srvPub ed25519.PublicKey, build string, deadline time.Time) (wire.Welcome, net.Conn, error) {
	d := net.Dialer{Deadline: deadline}
	conn, err := d.Dial("tcp4", net.JoinHostPort(host, strconv.Itoa(port)))
	if err != nil {
		var ne net.Error
		if errors.As(err, &ne) && ne.Timeout() {
			return wire.Welcome{}, nil, errNoAnswer
		}
		return wire.Welcome{}, nil, errConnect
	}
	w, err := handshake(conn, srvPub, build, deadline)
	if err != nil {
		conn.Close()
		return wire.Welcome{}, nil, err
	}
	return w, conn, nil
}

func handshake(conn net.Conn, srvPub ed25519.PublicKey, build string, deadline time.Time) (wire.Welcome, error) {
	conn.SetDeadline(deadline)

	_, player, err := ed25519.GenerateKey(rand.Reader)
	if err != nil {
		return wire.Welcome{}, err
	}
	eph, err := ecdh.X25519().GenerateKey(rand.Reader)
	if err != nil {
		return wire.Welcome{}, err
	}
	h := wire.Hello{Proto: wire.Proto, BuildId: build}
	copy(h.ClientEph[:], eph.PublicKey().Bytes())
	if _, err := rand.Read(h.ClientNonce[:]); err != nil {
		return wire.Welcome{}, err
	}
	hb := h.Marshal()
	if err := wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: hb}); err != nil {
		return wire.Welcome{}, errors.New("the connection failed")
	}
	f, err := readFrame(conn, nil, 1)
	if err != nil {
		return wire.Welcome{}, err
	}
	switch f.Type {
	case wire.TypeRefuse:
		return wire.Welcome{}, refused(f)
	case wire.TypeChallenge:
	default:
		return wire.Welcome{}, errBadFrame
	}
	ch, err := wire.UnmarshalChallenge(f.Body)
	if err != nil {
		return wire.Welcome{}, errBadFrame
	}
	if !ed25519.Verify(srvPub, wire.ChallengeSignMsg(hb, ch.ServerEph, ch.ServerNonce), ch.Sig[:]) {
		return wire.Welcome{}, errVerify
	}
	key, tr, err := wire.SessionKey(eph.Bytes(), ch.ServerEph[:], hb, f.Body)
	if err != nil {
		return wire.Welcome{}, errBadFrame
	}
	si := wire.Signin{Name: probeName} // has_fp 0, zero fp (plan D24)
	copy(si.Pubkey[:], player.Public().(ed25519.PublicKey))
	copy(si.Sig[:], ed25519.Sign(player, wire.SigninSignMsg(tr)))
	if err := wire.WriteFrame(conn, key[:], wire.DirClient, wire.Frame{Type: wire.TypeSignin, Seq: 2, Body: si.Marshal()}); err != nil {
		return wire.Welcome{}, errors.New("the connection failed")
	}
	// WELCOME under the key, or REFUSE with the zero mac (codes 2 to 4 answer a SIGNIN)
	var lb [4]byte
	if _, err := io.ReadFull(conn, lb[:]); err != nil {
		return wire.Welcome{}, mapRead(err)
	}
	n := uint32(lb[0]) | uint32(lb[1])<<8 | uint32(lb[2])<<16 | uint32(lb[3])<<24
	if n < 21 || n > wire.MaxFrame {
		return wire.Welcome{}, errBadFrame
	}
	rest := make([]byte, n)
	if _, err := io.ReadFull(conn, rest); err != nil {
		return wire.Welcome{}, mapRead(err)
	}
	whole := append(lb[:], rest...)
	if rest[0] == wire.TypeRefuse {
		f, err = wire.ReadFrame(bytes.NewReader(whole), nil, wire.DirServer, 2)
		if err != nil {
			return wire.Welcome{}, errBadFrame
		}
		return wire.Welcome{}, refused(f)
	}
	f, err = wire.ReadFrame(bytes.NewReader(whole), key[:], wire.DirServer, 2)
	if err != nil || f.Type != wire.TypeWelcome {
		return wire.Welcome{}, errBadFrame
	}
	w, err := wire.UnmarshalWelcome(f.Body)
	if err != nil {
		return wire.Welcome{}, errBadFrame
	}
	return w, nil
}

func mapRead(err error) error {
	var ne net.Error
	if errors.As(err, &ne) && ne.Timeout() {
		return errNoAnswer
	}
	return errors.New("the server closed the connection")
}
