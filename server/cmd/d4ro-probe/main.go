// Command d4ro-probe signs in to a d4ro-server once, through the server's own
// wire and handshake code (internal/wire), with a throwaway identity made in
// memory, and prints one line: "probe ok number=<n>" (exit 0) or
// "probe failed: <reason>" (exit 1). It writes no file. Plan Task 10 (used by
// Task 22 Step 2 through tools/rpo_probe.py); ruling R4.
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
	"os"
	"strconv"
	"time"

	"d4ro/internal/wire"
)

// probeName is the throwaway identity's name (A-Z, 0-9, 1 to 15: the server's name rule).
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
	timeout := fs.Duration("timeout", 5*time.Second, "time limit for the whole sign-in")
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
	n, err := signIn(*host, *port, ed25519.PublicKey(pub), *build, *timeout)
	if err != nil {
		return fail("%v", err)
	}
	fmt.Fprintf(stdout, "probe ok number=%d\n", n)
	return 0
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

// signIn runs HELLO to WELCOME (WIRE.md W1) and returns the WELCOME's number.
func signIn(host string, port int, srvPub ed25519.PublicKey, build string, timeout time.Duration) (uint32, error) {
	deadline := time.Now().Add(timeout)
	d := net.Dialer{Deadline: deadline}
	conn, err := d.Dial("tcp4", net.JoinHostPort(host, strconv.Itoa(port)))
	if err != nil {
		var ne net.Error
		if errors.As(err, &ne) && ne.Timeout() {
			return 0, errNoAnswer
		}
		return 0, errConnect
	}
	defer conn.Close()
	conn.SetDeadline(deadline)

	_, player, err := ed25519.GenerateKey(rand.Reader)
	if err != nil {
		return 0, err
	}
	eph, err := ecdh.X25519().GenerateKey(rand.Reader)
	if err != nil {
		return 0, err
	}
	h := wire.Hello{Proto: wire.Proto, BuildId: build}
	copy(h.ClientEph[:], eph.PublicKey().Bytes())
	if _, err := rand.Read(h.ClientNonce[:]); err != nil {
		return 0, err
	}
	hb := h.Marshal()
	if err := wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: hb}); err != nil {
		return 0, errors.New("the connection failed")
	}
	f, err := readFrame(conn, nil, 1)
	if err != nil {
		return 0, err
	}
	switch f.Type {
	case wire.TypeRefuse:
		return 0, refused(f)
	case wire.TypeChallenge:
	default:
		return 0, errBadFrame
	}
	ch, err := wire.UnmarshalChallenge(f.Body)
	if err != nil {
		return 0, errBadFrame
	}
	if !ed25519.Verify(srvPub, wire.ChallengeSignMsg(hb, ch.ServerEph, ch.ServerNonce), ch.Sig[:]) {
		return 0, errVerify
	}
	key, tr, err := wire.SessionKey(eph.Bytes(), ch.ServerEph[:], hb, f.Body)
	if err != nil {
		return 0, errBadFrame
	}
	si := wire.Signin{Name: probeName} // has_fp 0, zero fp (plan D24)
	copy(si.Pubkey[:], player.Public().(ed25519.PublicKey))
	copy(si.Sig[:], ed25519.Sign(player, wire.SigninSignMsg(tr)))
	if err := wire.WriteFrame(conn, key[:], wire.DirClient, wire.Frame{Type: wire.TypeSignin, Seq: 2, Body: si.Marshal()}); err != nil {
		return 0, errors.New("the connection failed")
	}
	// WELCOME under the key, or REFUSE with the zero mac (codes 2 to 4 answer a SIGNIN)
	var lb [4]byte
	if _, err := io.ReadFull(conn, lb[:]); err != nil {
		return 0, mapRead(err)
	}
	n := uint32(lb[0]) | uint32(lb[1])<<8 | uint32(lb[2])<<16 | uint32(lb[3])<<24
	if n < 21 || n > wire.MaxFrame {
		return 0, errBadFrame
	}
	rest := make([]byte, n)
	if _, err := io.ReadFull(conn, rest); err != nil {
		return 0, mapRead(err)
	}
	whole := append(lb[:], rest...)
	if rest[0] == wire.TypeRefuse {
		f, err = wire.ReadFrame(bytes.NewReader(whole), nil, wire.DirServer, 2)
		if err != nil {
			return 0, errBadFrame
		}
		return 0, refused(f)
	}
	f, err = wire.ReadFrame(bytes.NewReader(whole), key[:], wire.DirServer, 2)
	if err != nil || f.Type != wire.TypeWelcome {
		return 0, errBadFrame
	}
	w, err := wire.UnmarshalWelcome(f.Body)
	if err != nil {
		return 0, errBadFrame
	}
	return w.Number, nil
}

func mapRead(err error) error {
	var ne net.Error
	if errors.As(err, &ne) && ne.Timeout() {
		return errNoAnswer
	}
	return errors.New("the server closed the connection")
}
