package reqside

import (
	"bytes"
	"crypto/ecdh"
	"crypto/ed25519"
	"errors"
	"io"
	"net"
	"os"
	"reflect"
	"strings"
	"sync"
	"sync/atomic"
	"testing"
	"time"

	"d4ro/internal/store"
	"d4ro/internal/wire"
)

// ---- a clock the test drives ----------------------------------------------------

type fakeTimer struct {
	at      time.Time
	f       func()
	stopped bool
	fired   bool
}

type fakeClock struct {
	mu         sync.Mutex
	now        time.Time
	timers     []*fakeTimer
	registered chan struct{}
}

func newFakeClock() *fakeClock {
	return &fakeClock{now: time.Date(2026, 11, 24, 12, 0, 0, 0, time.UTC), registered: make(chan struct{}, 16)}
}

func (c *fakeClock) Now() time.Time {
	c.mu.Lock()
	defer c.mu.Unlock()
	return c.now
}

func (c *fakeClock) AfterFunc(d time.Duration, f func()) func() bool {
	c.mu.Lock()
	ft := &fakeTimer{at: c.now.Add(d), f: f}
	c.timers = append(c.timers, ft)
	c.mu.Unlock()
	select {
	case c.registered <- struct{}{}:
	default:
	}
	return func() bool {
		c.mu.Lock()
		defer c.mu.Unlock()
		was := !ft.stopped && !ft.fired
		ft.stopped = true
		return was
	}
}

// Advance moves the clock and runs, in this goroutine, every timer now due.
func (c *fakeClock) Advance(d time.Duration) {
	c.mu.Lock()
	c.now = c.now.Add(d)
	var due []*fakeTimer
	for _, ft := range c.timers {
		if !ft.stopped && !ft.fired && !ft.at.After(c.now) {
			ft.fired = true
			due = append(due, ft)
		}
	}
	c.mu.Unlock()
	for _, ft := range due {
		ft.f()
	}
}

// ---- a server end that records Close ----------------------------------------

type watchConn struct {
	net.Conn
	closes atomic.Int32
}

func (w *watchConn) Close() error {
	w.closes.Add(1)
	return w.Conn.Close()
}

// ---- the test server ----------------------------------------------------------

type result struct {
	s   *Session
	err error
}

type env struct {
	t      *testing.T
	clk    *fakeClock
	st     *store.Store
	cfg    Config
	srvPub ed25519.PublicKey
}

const (
	buildServed  = "m1-test"
	buildOld     = "m1-old"
	buildOldText = "Update DOA4 Online to 0.3.9 to play here."
)

func newEnv(t *testing.T) *env {
	t.Helper()
	clk := newFakeClock()
	st, err := store.Open(t.TempDir(), clk.Now)
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { st.Close() })
	priv := ed25519.NewKeyFromSeed(bytes.Repeat([]byte{0x5A}, 32))
	return &env{
		t:   t,
		clk: clk,
		st:  st,
		cfg: Config{
			ServerKey:  priv,
			Builds:     []Build{{Id: buildServed}, {Id: buildOld, RefuseText: buildOldText}},
			UdpPort:    7400,
			HeartbeatS: 5,
			Sessions:   NewSessions(),
			Now:        clk.Now,
			AfterFunc:  clk.AfterFunc,
		},
		srvPub: priv.Public().(ed25519.PublicKey),
	}
}

// start runs Handshake on one end of a pipe and returns the client end.
func (e *env) start() (net.Conn, *watchConn, chan result) {
	cEnd, sEnd := net.Pipe()
	wc := &watchConn{Conn: sEnd}
	res := make(chan result, 1)
	go func() {
		s, err := Handshake(wc, e.cfg, e.st)
		res <- result{s, err}
	}()
	e.t.Cleanup(func() { cEnd.Close(); wc.Close() })
	return cEnd, wc, res
}

// ---- the test client (written against WIRE.md through the wire package) ----

type client struct {
	t       *testing.T
	conn    net.Conn
	eph     *ecdh.PrivateKey
	player  ed25519.PrivateKey
	hello   []byte
	chal    []byte
	ch      wire.Challenge
	key     [32]byte
	tr      [64]byte
	recvSeq uint32
	sendSeq uint32
}

func newClient(t *testing.T, conn net.Conn, seed byte) *client {
	eph, err := ecdh.X25519().NewPrivateKey(bytes.Repeat([]byte{seed}, 32))
	if err != nil {
		t.Fatal(err)
	}
	return &client{t: t, conn: conn, eph: eph, player: ed25519.NewKeyFromSeed(bytes.Repeat([]byte{seed + 1}, 32))}
}

func (c *client) pub() (k [32]byte) {
	copy(k[:], c.player.Public().(ed25519.PublicKey))
	return
}

func (c *client) sendHello(proto uint16, build string) {
	c.t.Helper()
	h := wire.Hello{Proto: proto, BuildId: build}
	copy(h.ClientEph[:], c.eph.PublicKey().Bytes())
	copy(h.ClientNonce[:], bytes.Repeat([]byte{0x77}, 16))
	c.hello = h.Marshal()
	c.sendSeq = 1
	if err := wire.WriteFrame(c.conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: c.hello}); err != nil {
		c.t.Fatalf("write HELLO: %v", err)
	}
}

// readChallenge reads CHALLENGE, checks its signature with the test server's
// public key and derives the session key as the game will.
func (c *client) readChallenge(srvPub ed25519.PublicKey) {
	c.t.Helper()
	f, err := wire.ReadFrame(c.conn, nil, wire.DirServer, 1)
	if err != nil {
		c.t.Fatalf("read CHALLENGE: %v", err)
	}
	if f.Type != wire.TypeChallenge {
		c.t.Fatalf("first server frame type %d, want CHALLENGE (2)", f.Type)
	}
	c.recvSeq = 1
	c.chal = f.Body
	c.ch, err = wire.UnmarshalChallenge(f.Body)
	if err != nil {
		c.t.Fatalf("CHALLENGE body: %v", err)
	}
	msg := wire.ChallengeSignMsg(c.hello, c.ch.ServerEph, c.ch.ServerNonce)
	if !ed25519.Verify(srvPub, msg, c.ch.Sig[:]) {
		c.t.Fatalf("CHALLENGE signature does not verify with the server key")
	}
	c.key, c.tr, err = wire.SessionKey(c.eph.Bytes(), c.ch.ServerEph[:], c.hello, c.chal)
	if err != nil {
		c.t.Fatalf("SessionKey: %v", err)
	}
}

type signinOpt struct {
	name    string
	badSig  bool
	hasFp   uint8
	fp      [32]byte
	signKey ed25519.PrivateKey // nil = the client's own key
}

func (c *client) sendSignin(o signinOpt) {
	c.t.Helper()
	s := wire.Signin{Pubkey: c.pub(), Name: o.name, HasFp: o.hasFp, Fp: o.fp}
	k := c.player
	if o.signKey != nil {
		k = o.signKey
	}
	copy(s.Sig[:], ed25519.Sign(k, wire.SigninSignMsg(c.tr)))
	if o.badSig {
		s.Sig[10] ^= 0x01
	}
	c.sendSeq = 2
	if err := wire.WriteFrame(c.conn, c.key[:], wire.DirClient, wire.Frame{Type: wire.TypeSignin, Seq: 2, Body: s.Marshal()}); err != nil {
		c.t.Fatalf("write SIGNIN: %v", err)
	}
}

func (c *client) readWelcome() wire.Welcome {
	c.t.Helper()
	f, err := wire.ReadFrame(c.conn, c.key[:], wire.DirServer, 2)
	if err != nil {
		c.t.Fatalf("read WELCOME: %v", err)
	}
	if f.Type != wire.TypeWelcome {
		c.t.Fatalf("server frame type %d, want WELCOME (5)", f.Type)
	}
	c.recvSeq = 2
	w, err := wire.UnmarshalWelcome(f.Body)
	if err != nil {
		c.t.Fatalf("WELCOME body: %v", err)
	}
	return w
}

// readRefuse reads a REFUSE frame (zero mac: WIRE.md W1 lists type 3 among the
// frames sent before the session key) with the given seq, then the close.
func (c *client) readRefuse(seq uint32) wire.Refuse {
	c.t.Helper()
	f, err := wire.ReadFrame(c.conn, nil, wire.DirServer, seq)
	if err != nil {
		c.t.Fatalf("read REFUSE: %v", err)
	}
	if f.Type != wire.TypeRefuse {
		c.t.Fatalf("server frame type %d, want REFUSE (3)", f.Type)
	}
	r, err := wire.UnmarshalRefuse(f.Body)
	if err != nil {
		c.t.Fatalf("REFUSE body: %v", err)
	}
	c.wantClosed()
	return r
}

// wantClosed asserts the server closed the connection with nothing more sent.
func (c *client) wantClosed() {
	c.t.Helper()
	var b [1]byte
	n, err := c.conn.Read(b[:])
	if n != 0 || err != io.EOF {
		c.t.Fatalf("after the end: read %d bytes, err %v; want 0 and EOF (closed, nothing more)", n, err)
	}
}

func (c *client) signInFully(e *env, name string) wire.Welcome {
	c.t.Helper()
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: name})
	return c.readWelcome()
}

func wantFailed(t *testing.T, res chan result) {
	t.Helper()
	r := <-res
	if r.err == nil || r.s != nil {
		t.Fatalf("Handshake = (%v, %v), want (nil, error)", r.s, r.err)
	}
}

func wantNoPlayer(t *testing.T, e *env) {
	t.Helper()
	// The refused attempts used no number: the next new key gets 1.
	p, err := e.st.SignIn([32]byte{0xEE}, "PROBE")
	if err != nil || p.Number != 1 {
		t.Errorf("next new key got (%+v, %v), want number 1 (nothing stored by the refusal)", p, err)
	}
}

// ---- the tests ------------------------------------------------------------------

func TestHandshakeGoodClient(t *testing.T) {
	e := newEnv(t)
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	w := c.signInFully(e, "KASUMI")

	if w.Number != 1 || w.Xuid != 0x0009000000000001 {
		t.Errorf("WELCOME number %d xuid %#x, want 1 and 0x0009000000000001", w.Number, w.Xuid)
	}
	if w.UdpPort != 7400 || w.HeartbeatS != 5 || len(w.Views) != 0 || len(w.Boards) != 0 {
		t.Errorf("WELCOME udp_port %d heartbeat_s %d views %d boards %d, want 7400 5 0 0", w.UdpPort, w.HeartbeatS, len(w.Views), len(w.Boards))
	}
	if w.UdpTicket == ([16]byte{}) {
		t.Errorf("WELCOME udp_ticket is all zero")
	}
	r := <-res
	if r.err != nil {
		t.Fatalf("Handshake: %v", r.err)
	}
	s := r.s
	if s.Player != (store.Player{Number: 1, Xuid: 0x0009000000000001, Name: "KASUMI"}) {
		t.Errorf("Session.Player = %+v", s.Player)
	}
	if s.Pubkey != c.pub() || s.BuildId != buildServed || s.UdpTicket != w.UdpTicket || s.HasFp {
		t.Errorf("Session pubkey/build/ticket/has_fp wrong: %+v", s)
	}
	if !s.SignedInAt.Equal(e.clk.Now()) {
		t.Errorf("SignedInAt = %v, want the injected clock's %v", s.SignedInAt, e.clk.Now())
	}

	// The session carries on: client PING seq 3, server PONG seq 3.
	go func() {
		wire.WriteFrame(conn, c.key[:], wire.DirClient, wire.Frame{Type: wire.TypePing, Seq: 3})
	}()
	f, err := s.Read()
	if err != nil || f.Type != wire.TypePing || f.Seq != 3 {
		t.Fatalf("Session.Read = (%+v, %v), want PING seq 3", f, err)
	}
	go s.Send(wire.TypePong, wire.Pong{Req: 3}.Marshal())
	f, err = wire.ReadFrame(conn, c.key[:], wire.DirServer, 3)
	if err != nil || f.Type != wire.TypePong {
		t.Fatalf("client read = (%+v, %v), want PONG seq 3", f, err)
	}
}

// WELCOME carries the player's own stored views, sorted by view id (plan D11,
// ledger R23); a new player gets 0 views while other players hold stats.
func TestWelcomeCarriesOwnViews(t *testing.T) {
	e := newEnv(t)
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)

	// c's key is known with stats before it signs in; player 2 holds stats too.
	p, err := e.st.SignIn(c.pub(), "KASUMI")
	if err != nil || p.Number != 1 {
		t.Fatalf("SignIn = (%+v, %v)", p, err)
	}
	q, err := e.st.SignIn([32]byte{0xEE}, "OTHER")
	if err != nil || q.Number != 2 {
		t.Fatalf("SignIn = (%+v, %v)", q, err)
	}
	prop := func(id uint16, op uint8, v byte) wire.Prop {
		return wire.Prop{PropId: id, Op: op, Type: 2, Raw: [8]byte{v}}
	}
	w1 := wire.StatsWrite{WriteId: [16]byte{1}, Xuid: p.Xuid, Views: []wire.View{
		{ViewId: 7, Props: []wire.Prop{prop(9, 0, 42)}},
		{ViewId: 3, Props: []wire.Prop{prop(5, 1, 6), prop(1, 0, 4)}},
	}}
	if st, err := e.st.ApplyWrite(1, w1); st != 0 || err != nil {
		t.Fatalf("ApplyWrite 1: (%d, %v)", st, err)
	}
	w2 := wire.StatsWrite{WriteId: [16]byte{1}, Xuid: q.Xuid, Views: []wire.View{{ViewId: 5, Props: []wire.Prop{prop(1, 0, 77)}}}}
	if st, err := e.st.ApplyWrite(2, w2); st != 0 || err != nil {
		t.Fatalf("ApplyWrite 2: (%d, %v)", st, err)
	}

	w := c.signInFully(e, "KASUMI")
	if r := <-res; r.err != nil {
		t.Fatalf("Handshake: %v", r.err)
	}
	want := []wire.View{
		{ViewId: 3, Props: []wire.Prop{prop(1, 0, 4), prop(5, 0, 6)}},
		{ViewId: 7, Props: []wire.Prop{prop(9, 0, 42)}},
	}
	if w.Number != 1 || !reflect.DeepEqual(w.Views, want) || len(w.Boards) != 0 {
		t.Errorf("WELCOME number %d views %+v boards %d, want 1, %+v, 0", w.Number, w.Views, len(w.Boards), want)
	}

	// A new key: number 3, no views.
	conn3, _, res3 := e.start()
	c3 := newClient(t, conn3, 0x50)
	w = c3.signInFully(e, "HITOMI")
	if r := <-res3; r.err != nil {
		t.Fatalf("Handshake: %v", r.err)
	}
	if w.Number != 3 || len(w.Views) != 0 {
		t.Errorf("new player's WELCOME number %d views %+v, want 3 and none", w.Number, w.Views)
	}
}

// The CHALLENGE signature covers the HELLO body and the server's values, and
// only the server key verifies it.
func TestChallengeSignature(t *testing.T) {
	e := newEnv(t)
	conn, _, _ := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub) // verifies with the test server key (fatal otherwise)

	other := ed25519.NewKeyFromSeed(bytes.Repeat([]byte{0x11}, 32)).Public().(ed25519.PublicKey)
	msg := wire.ChallengeSignMsg(c.hello, c.ch.ServerEph, c.ch.ServerNonce)
	if ed25519.Verify(other, msg, c.ch.Sig[:]) {
		t.Errorf("signature verifies with another key")
	}
	h2 := append([]byte(nil), c.hello...)
	h2[len(h2)-1] ^= 1
	if ed25519.Verify(e.srvPub, wire.ChallengeSignMsg(h2, c.ch.ServerEph, c.ch.ServerNonce), c.ch.Sig[:]) {
		t.Errorf("signature verifies over another HELLO body")
	}
	if c.ch.ServerNonce == ([16]byte{}) {
		t.Errorf("server nonce is all zero")
	}
}

func TestRefuseBuild(t *testing.T) {
	for _, tc := range []struct {
		build, text string
	}{
		{buildOld, buildOldText},                // configured with a text: refused with it
		{"m1-unknown", DefaultUnknownBuildText}, // not configured at all
	} {
		t.Run(tc.build, func(t *testing.T) {
			e := newEnv(t)
			conn, _, res := e.start()
			c := newClient(t, conn, 0x30)
			c.sendHello(wire.Proto, tc.build)
			r := c.readRefuse(1)
			if r.Code != 1 || r.Text != tc.text {
				t.Errorf("REFUSE = %d %q, want 1 %q", r.Code, r.Text, tc.text)
			}
			wantFailed(t, res)
			wantNoPlayer(t, e)
		})
	}
}

func TestRefuseProto(t *testing.T) {
	for _, proto := range []uint16{0, 1, 2, 4} { // old protos (1, 2) and both sides of the one served value (3)
		e := newEnv(t)
		conn, _, res := e.start()
		c := newClient(t, conn, 0x30)
		c.sendHello(proto, buildServed) // a served build, so only proto can refuse it
		r := c.readRefuse(1)
		if r.Code != 5 {
			t.Errorf("proto %d: REFUSE code %d, want 5 (proto)", proto, r.Code)
		}
		wantFailed(t, res)
	}
}

func TestRetiredBuildGetsRefuseTextEvenOnOldProto(t *testing.T) {
	e := newEnv(t)
	e.cfg.Builds = append(e.cfg.Builds, Build{Id: "0.4.23", RefuseText: "Please update to 0.4.24"})

	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(2, "0.4.23")
	r := c.readRefuse(1)
	if r.Code != RefuseBuild || r.Text != "Please update to 0.4.24" {
		t.Fatalf("retired build on proto 2: REFUSE (%d, %q), want (%d, %q)", r.Code, r.Text, RefuseBuild, "Please update to 0.4.24")
	}
	wantFailed(t, res)
	wantNoPlayer(t, e)

	// Unknown build on mismatched proto still falls through to RefuseProto.
	conn2, _, res2 := e.start()
	c2 := newClient(t, conn2, 0x31)
	c2.sendHello(2, "unknown-build")
	r2 := c2.readRefuse(1)
	if r2.Code != RefuseProto {
		t.Fatalf("unknown build on proto 2: REFUSE code %d, want %d (RefuseProto)", r2.Code, RefuseProto)
	}
	wantFailed(t, res2)
}

// A build id of exactly 32 bytes (WIRE.md str32) is served when configured.
func TestBuildIdOf32Bytes(t *testing.T) {
	e := newEnv(t)
	id := strings.Repeat("b", 32)
	e.cfg.Builds = append(e.cfg.Builds, Build{Id: id})
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, id)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	if w := c.readWelcome(); w.Number != 1 {
		t.Errorf("WELCOME number %d, want 1", w.Number)
	}
	if r := <-res; r.err != nil || r.s.BuildId != id {
		t.Errorf("Handshake = (%+v, %v), want build %q", r.s, r.err, id)
	}
}

// Every handshake draws its own server ephemeral key and nonce.
func TestServerEphFreshPerHandshake(t *testing.T) {
	e := newEnv(t)
	var chs [2]wire.Challenge
	for i := range chs {
		conn, _, _ := e.start()
		c := newClient(t, conn, 0x30) // the same client values both times
		c.sendHello(wire.Proto, buildServed)
		c.readChallenge(e.srvPub)
		chs[i] = c.ch
	}
	if chs[0].ServerEph == chs[1].ServerEph {
		t.Errorf("two handshakes sent the same server_eph %x", chs[0].ServerEph)
	}
	if chs[0].ServerNonce == chs[1].ServerNonce {
		t.Errorf("two handshakes sent the same server_nonce %x", chs[0].ServerNonce)
	}
}

// ---- the limit passing at the end of the handshake ----------------------------

// hookConn runs onWelcome after a WELCOME frame (type 5) was written whole.
type hookConn struct {
	net.Conn
	onWelcome func()
}

func (h *hookConn) Write(b []byte) (int, error) {
	n, err := h.Conn.Write(b)
	if err == nil && len(b) > 4 && b[4] == wire.TypeWelcome && h.onWelcome != nil {
		h.onWelcome()
	}
	return n, err
}

// startHook is start with the server end wrapped in a hookConn.
func (e *env) startHook(onWelcome func()) (net.Conn, chan result) {
	cEnd, sEnd := net.Pipe()
	hc := &hookConn{Conn: sEnd, onWelcome: onWelcome}
	res := make(chan result, 1)
	go func() {
		s, err := Handshake(hc, e.cfg, e.st)
		res <- result{s, err}
	}()
	e.t.Cleanup(func() { cEnd.Close(); sEnd.Close() })
	return cEnd, res
}

// fireNoRun moves the clock and marks every due timer fired without running
// its f yet (the window between time.AfterFunc firing and f starting); it
// returns the fs for the caller to run later.
func (c *fakeClock) fireNoRun(d time.Duration) []func() {
	c.mu.Lock()
	defer c.mu.Unlock()
	c.now = c.now.Add(d)
	var fs []func()
	for _, ft := range c.timers {
		if !ft.stopped && !ft.fired && !ft.at.After(c.now) {
			ft.fired = true
			fs = append(fs, ft.f)
		}
	}
	return fs
}

// signInOld signs the key of seed in on a normal connection and returns the
// client and its server session.
func (e *env) signInOld(seed byte) (*client, *Session) {
	conn, _, res := e.start()
	c := newClient(e.t, conn, seed)
	c.signInFully(e, "KASUMI")
	r := <-res
	if r.err != nil {
		e.t.Fatal(r.err)
	}
	return c, r.s
}

// wantUntouched asserts the older session got no frame and still works.
func wantUntouched(t *testing.T, e *env, c *client, s *Session) {
	t.Helper()
	if e.cfg.Sessions.Get(c.pub()) != s {
		t.Errorf("the registry no longer holds the older session")
	}
	c.conn.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	var one [1]byte
	if n, err := c.conn.Read(one[:]); n != 0 || !errors.Is(err, os.ErrDeadlineExceeded) {
		t.Fatalf("the older session received bytes: n %d err %v", n, err)
	}
	c.conn.SetReadDeadline(time.Time{})
	go s.Send(wire.TypePong, wire.Pong{Req: 1}.Marshal())
	if f, err := wire.ReadFrame(c.conn, c.key[:], wire.DirServer, 3); err != nil || f.Type != wire.TypePong {
		t.Fatalf("the older session's next frame = (%+v, %v), want PONG seq 3", f, err)
	}
}

// The limit passes after WELCOME was written and the timer's f has run (it
// closed the connection): a timeout; no session registered, the older
// session of the key untouched.
func TestTimeoutAfterWelcomeWritten(t *testing.T) {
	e := newEnv(t)
	oldC, oldS := e.signInOld(0x30)
	conn, res := e.startHook(func() { e.clk.Advance(5 * time.Second) })
	c := newClient(t, conn, 0x31)
	c.player = oldC.player
	c.signInFully(e, "KASUMI") // WELCOME arrives, then the limit passes
	r := <-res
	if !errors.Is(r.err, ErrTimeout) || r.s != nil {
		t.Fatalf("Handshake = (%v, %v), want (nil, ErrTimeout)", r.s, r.err)
	}
	c.wantClosed()
	wantUntouched(t, e, oldC, oldS)
}

// The timer has fired but its f has not run yet when the handshake ends:
// stop() returns false, and that alone makes it a timeout.
func TestTimeoutFiredBeforeStop(t *testing.T) {
	e := newEnv(t)
	oldC, oldS := e.signInOld(0x30)
	var pending []func()
	conn, res := e.startHook(func() { pending = e.clk.fireNoRun(5 * time.Second) })
	c := newClient(t, conn, 0x31)
	c.player = oldC.player
	c.signInFully(e, "KASUMI")
	r := <-res
	if !errors.Is(r.err, ErrTimeout) || r.s != nil {
		t.Fatalf("Handshake = (%v, %v), want (nil, ErrTimeout)", r.s, r.err)
	}
	if len(pending) != 1 {
		t.Fatalf("%d timers fired, want the handshake's 1", len(pending))
	}
	c.wantClosed() // Handshake closed it itself, before f ran
	for _, f := range pending {
		f()
	}
	wantUntouched(t, e, oldC, oldS)
}

// The real clock: a Config with neither Now nor AfterFunc arms a real timer.
// The limit is shortened to 20 ms; the 5 s bound only fails a timer that
// never fires.
func TestRealClockTimer(t *testing.T) {
	e := newEnv(t)
	e.cfg.Now, e.cfg.AfterFunc, e.cfg.Limit = nil, nil, 20*time.Millisecond
	conn, wc, res := e.start()
	start := time.Now()
	select {
	case r := <-res:
		if !errors.Is(r.err, ErrTimeout) {
			t.Errorf("Handshake = %v, want ErrTimeout", r.err)
		}
	case <-time.After(5 * time.Second):
		t.Fatalf("a silent client was not closed by the real timer within 5 s")
	}
	if el := time.Since(start); el < 20*time.Millisecond {
		t.Errorf("closed after %v, before the 20 ms limit", el)
	}
	if wc.closes.Load() == 0 {
		t.Errorf("the connection was not closed")
	}
	(&client{t: t, conn: conn}).wantClosed()

	// The same config signs a client in, with SignedInAt from the real clock.
	e.cfg.Limit = 5 * time.Second
	conn, _, res = e.start()
	c := newClient(t, conn, 0x30)
	c.signInFully(e, "KASUMI")
	r := <-res
	if r.err != nil || time.Since(r.s.SignedInAt) > time.Minute || r.s.SignedInAt.IsZero() {
		t.Errorf("real-clock sign-in = (%+v, %v)", r.s, r.err)
	}
}

func TestRefuseBadProof(t *testing.T) {
	for _, tc := range []struct {
		name string
		o    signinOpt
	}{
		{"flipped bit", signinOpt{name: "KASUMI", badSig: true}},
		{"signed by another key", signinOpt{name: "KASUMI", signKey: ed25519.NewKeyFromSeed(bytes.Repeat([]byte{0x99}, 32))}},
	} {
		t.Run(tc.name, func(t *testing.T) {
			e := newEnv(t)
			conn, _, res := e.start()
			c := newClient(t, conn, 0x30)
			c.sendHello(wire.Proto, buildServed)
			c.readChallenge(e.srvPub)
			c.sendSignin(tc.o)
			r := c.readRefuse(2)
			if r.Code != 4 {
				t.Errorf("REFUSE code %d, want 4 (bad proof)", r.Code)
			}
			wantFailed(t, res)
			wantNoPlayer(t, e)
		})
	}
}

func TestRefuseName(t *testing.T) {
	// Names the gamertag rule refuses (a space first, two spaces in a row,
	// punctuation, empty); "kasumi" and "AB C" are legal names now.
	for _, name := range []string{" Dw", "Dw  X", "Dw-1", ""} {
		t.Run(name, func(t *testing.T) {
			e := newEnv(t)
			conn, _, res := e.start()
			c := newClient(t, conn, 0x30)
			c.sendHello(wire.Proto, buildServed)
			c.readChallenge(e.srvPub)
			c.sendSignin(signinOpt{name: name})
			r := c.readRefuse(2)
			if r.Code != 2 {
				t.Errorf("REFUSE code %d, want 2 (name)", r.Code)
			}
			wantFailed(t, res)
			wantNoPlayer(t, e)
		})
	}
}

func TestRefuseFull(t *testing.T) {
	e := newEnv(t)
	e.st.SetMaxPlayers(1)
	if _, err := e.st.SignIn([32]byte{0xEE}, "FIRST"); err != nil {
		t.Fatal(err)
	}
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	r := c.readRefuse(2)
	if r.Code != 3 || r.Text != TextFull {
		t.Errorf("REFUSE (%d, %q), want (3, %q) (server full)", r.Code, r.Text, TextFull)
	}
	wantFailed(t, res)
}

// ---- admission of new players (Task 4) --------------------------------------------

// countAdmit is an AdmitNew that counts its calls and answers ok.
type countAdmit struct {
	n  atomic.Int32
	ok bool
}

func (a *countAdmit) admit() bool { a.n.Add(1); return a.ok }

// The approved texts, verbatim (plan Global Constraints; design 5.4, 5.4b, 5.5).
func TestTextsFitTheWire(t *testing.T) {
	for _, tc := range []struct{ name, got, want string }{
		{"TextFull", TextFull, "The server is full right now. Try again later."},
		{"TextAddr", TextAddr, "Too many players from your internet address are online. Try again later."},
		{"TextSigningIn", TextSigningIn, "Too many players are signing in right now. Try again later."},
		{"TextNewPlayers", TextNewPlayers, "Too many new players right now. Try again later."},
	} {
		if tc.got != tc.want {
			t.Errorf("%s = %q, want %q", tc.name, tc.got, tc.want)
		}
		if err := checkText(tc.got); err != nil {
			t.Errorf("%s does not fit the wire: %v", tc.name, err)
		}
	}
}

// AdmitNew false: a new key gets REFUSE 3 with the new-players text and
// nothing is stored.
func TestAdmitNewRefusesNewKey(t *testing.T) {
	e := newEnv(t)
	a := &countAdmit{ok: false}
	e.cfg.AdmitNew = a.admit
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	r := c.readRefuse(2)
	if r.Code != 3 || r.Text != TextNewPlayers {
		t.Errorf("REFUSE (%d, %q), want (3, %q)", r.Code, r.Text, TextNewPlayers)
	}
	wantFailed(t, res)
	if n := e.st.Players(); n != 0 {
		t.Errorf("store holds %d players after the refusal, want 0", n)
	}
	if e.st.Known(c.pub()) {
		t.Errorf("the refused key is known to the store")
	}
	if n := a.n.Load(); n != 1 {
		t.Errorf("AdmitNew called %d times, want 1", n)
	}
}

// A returning key is never asked about: it signs in whatever AdmitNew says.
func TestAdmitNewNotAskedForKnownKey(t *testing.T) {
	e := newEnv(t)
	a := &countAdmit{ok: false}
	e.cfg.AdmitNew = a.admit
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	if _, err := e.st.SignIn(c.pub(), "KASUMI"); err != nil {
		t.Fatal(err)
	}
	c.signInFully(e, "KASUMI")
	if r := <-res; r.err != nil {
		t.Fatalf("Handshake: %v", r.err)
	}
	if n := a.n.Load(); n != 0 {
		t.Errorf("AdmitNew called %d times for a known key, want 0", n)
	}
}

// The proof and the name are judged before admission: their refusals keep
// their own codes and AdmitNew is never asked.
func TestAdmitNewNotAskedBeforeProofAndName(t *testing.T) {
	for _, tc := range []struct {
		name string
		o    signinOpt
		code uint8
		text string
	}{
		{"bad proof", signinOpt{name: "KASUMI", badSig: true}, 4, textProof},
		{"refused name", signinOpt{name: "Dw-1"}, 2, textName},
	} {
		t.Run(tc.name, func(t *testing.T) {
			e := newEnv(t)
			a := &countAdmit{ok: false}
			e.cfg.AdmitNew = a.admit
			conn, _, res := e.start()
			c := newClient(t, conn, 0x30)
			c.sendHello(wire.Proto, buildServed)
			c.readChallenge(e.srvPub)
			c.sendSignin(tc.o)
			r := c.readRefuse(2)
			if r.Code != tc.code || r.Text != tc.text {
				t.Errorf("REFUSE (%d, %q), want (%d, %q)", r.Code, r.Text, tc.code, tc.text)
			}
			wantFailed(t, res)
			if n := a.n.Load(); n != 0 {
				t.Errorf("AdmitNew called %d times, want 0", n)
			}
			wantNoPlayer(t, e)
		})
	}
}

// Store max 1: the first new key signs in, the second gets REFUSE 3 with
// TextFull (AdmitNew nil: every new player admitted).
func TestStoreFullText(t *testing.T) {
	e := newEnv(t)
	e.st.SetMaxPlayers(1)
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.signInFully(e, "KASUMI")
	if r := <-res; r.err != nil {
		t.Fatalf("first sign-in: %v", r.err)
	}
	conn2, _, res2 := e.start()
	c2 := newClient(t, conn2, 0x40)
	c2.sendHello(wire.Proto, buildServed)
	c2.readChallenge(e.srvPub)
	c2.sendSignin(signinOpt{name: "HAYATE"})
	r := c2.readRefuse(2)
	if r.Code != 3 || r.Text != TextFull {
		t.Errorf("REFUSE (%d, %q), want (3, %q)", r.Code, r.Text, TextFull)
	}
	wantFailed(t, res2)
	if n := e.st.Players(); n != 1 {
		t.Errorf("store holds %d players, want 1", n)
	}
}

// SL-T4a: a full store refuses a new key with TextFull before AdmitNew is
// asked (a full store's retries spend no signup token); the stored key still
// signs in, also without AdmitNew.
func TestStoreFullBeforeAdmitNew(t *testing.T) {
	e := newEnv(t)
	e.st.SetMaxPlayers(1)
	stored := newClient(t, nil, 0x50)
	if _, err := e.st.SignIn(stored.pub(), "FIRST"); err != nil {
		t.Fatal(err)
	}
	a := &countAdmit{ok: true}
	e.cfg.AdmitNew = a.admit

	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	r := c.readRefuse(2)
	if r.Code != 3 || r.Text != TextFull {
		t.Errorf("new key: REFUSE (%d, %q), want (3, %q)", r.Code, r.Text, TextFull)
	}
	wantFailed(t, res)
	if n := a.n.Load(); n != 0 {
		t.Errorf("new key on a full store: AdmitNew called %d times, want 0", n)
	}
	if n := e.st.Players(); n != 1 || e.st.Known(c.pub()) {
		t.Errorf("store holds %d players (refused key known: %v), want 1 and false", n, e.st.Known(c.pub()))
	}

	conn2, _, res2 := e.start()
	stored.conn = conn2
	stored.signInFully(e, "FIRST")
	if r := <-res2; r.err != nil {
		t.Fatalf("stored key on a full store: %v", r.err)
	}
	if n := a.n.Load(); n != 0 {
		t.Errorf("stored key: AdmitNew called %d times, want 0", n)
	}
}

// A store that fills between the room check and SignIn (here: inside AdmitNew)
// still answers with TextFull (SignIn's ErrFull branch).
func TestStoreFilledDuringAdmitNew(t *testing.T) {
	e := newEnv(t)
	e.st.SetMaxPlayers(1)
	var calls atomic.Int32
	e.cfg.AdmitNew = func() bool {
		calls.Add(1)
		if _, err := e.st.SignIn([32]byte{0xEE}, "OTHER"); err != nil {
			t.Errorf("filling the store: %v", err)
		}
		return true
	}
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	r := c.readRefuse(2)
	if r.Code != 3 || r.Text != TextFull {
		t.Errorf("REFUSE (%d, %q), want (3, %q)", r.Code, r.Text, TextFull)
	}
	wantFailed(t, res)
	if n := calls.Load(); n != 1 {
		t.Errorf("AdmitNew called %d times, want 1", n)
	}
	if e.st.Known(c.pub()) {
		t.Errorf("the refused key is known to the store")
	}
}

// A closed store fails the sign-in (ledger R31): no WELCOME (which would
// carry no views for a player who has some), the connection closes, and
// Handshake returns ErrClosed. The store is closed before the sign-in, so this
// reaches SignIn's ErrClosed; the AllViews error check after SignIn covers a
// store closed between the two calls, which no test can time.
func TestClosedStoreFailsSignIn(t *testing.T) {
	e := newEnv(t)
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	p, err := e.st.SignIn(c.pub(), "KASUMI")
	if err != nil {
		t.Fatal(err)
	}
	if st, err := e.st.ApplyWrite(p.Number, wire.StatsWrite{WriteId: [16]byte{1}, Xuid: p.Xuid,
		Views: []wire.View{{ViewId: 3, Props: []wire.Prop{{PropId: 1, Type: 2, Raw: [8]byte{9}}}}}}); st != 0 || err != nil {
		t.Fatalf("ApplyWrite: (%d, %v)", st, err)
	}
	e.st.Close()
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI"})
	c.wantClosed()
	r := <-res
	if r.s != nil || !errors.Is(r.err, store.ErrClosed) {
		t.Errorf("Handshake = (%v, %v), want (nil, ErrClosed)", r.s, r.err)
	}
}

// has_fp is judged by the handshake (ledger R6): above 1, or 0 with a non-zero
// fingerprint, is a malformed SIGNIN: the connection closes with no reply.
func TestMalformedFingerprintCloses(t *testing.T) {
	var fp [32]byte
	fp[3] = 1
	for _, tc := range []struct {
		name string
		o    signinOpt
	}{
		{"has_fp 2", signinOpt{name: "KASUMI", hasFp: 2, fp: fp}},
		{"has_fp 0 with bytes", signinOpt{name: "KASUMI", hasFp: 0, fp: fp}},
	} {
		t.Run(tc.name, func(t *testing.T) {
			e := newEnv(t)
			conn, _, res := e.start()
			c := newClient(t, conn, 0x30)
			c.sendHello(wire.Proto, buildServed)
			c.readChallenge(e.srvPub)
			c.sendSignin(tc.o)
			c.wantClosed()
			wantFailed(t, res)
			wantNoPlayer(t, e)
		})
	}
	// has_fp 1 with a fingerprint is accepted and kept on the session.
	e := newEnv(t)
	conn, _, res := e.start()
	c := newClient(t, conn, 0x30)
	c.sendHello(wire.Proto, buildServed)
	c.readChallenge(e.srvPub)
	c.sendSignin(signinOpt{name: "KASUMI", hasFp: 1, fp: fp})
	c.readWelcome()
	r := <-res
	if r.err != nil || !r.s.HasFp || r.s.Fp != fp {
		t.Errorf("has_fp 1: session (%+v, %v), want HasFp and the fingerprint", r.s, r.err)
	}
}

// A first frame that is not a HELLO, or a HELLO with another magic, closes the
// connection with no reply.
func TestMalformedHelloCloses(t *testing.T) {
	t.Run("not a hello", func(t *testing.T) {
		e := newEnv(t)
		conn, _, res := e.start()
		// A good HELLO body under another type: only the type check refuses it.
		c := newClient(t, conn, 0x30)
		h := wire.Hello{Proto: wire.Proto, BuildId: buildServed}
		copy(h.ClientEph[:], c.eph.PublicKey().Bytes())
		go wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypePing, Seq: 1, Body: h.Marshal()})
		c.wantClosed()
		wantFailed(t, res)
	})
	// A client ephemeral key of all zeros gives an all-zero X25519 result:
	// refused (WIRE.md W1) with no CHALLENGE.
	t.Run("zero client eph", func(t *testing.T) {
		e := newEnv(t)
		conn, _, res := e.start()
		h := wire.Hello{Proto: wire.Proto, BuildId: buildServed}
		if err := wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: h.Marshal()}); err != nil {
			t.Fatal(err)
		}
		(&client{t: t, conn: conn}).wantClosed()
		wantFailed(t, res)
	})
	t.Run("second frame not a signin", func(t *testing.T) {
		e := newEnv(t)
		conn, _, res := e.start()
		c := newClient(t, conn, 0x30)
		c.sendHello(wire.Proto, buildServed)
		c.readChallenge(e.srvPub)
		// A good SIGNIN body under another type: only the type check refuses it.
		s := wire.Signin{Pubkey: c.pub(), Name: "KASUMI"}
		copy(s.Sig[:], ed25519.Sign(c.player, wire.SigninSignMsg(c.tr)))
		if err := wire.WriteFrame(conn, c.key[:], wire.DirClient, wire.Frame{Type: wire.TypePing, Seq: 2, Body: s.Marshal()}); err != nil {
			t.Fatal(err)
		}
		c.wantClosed()
		wantFailed(t, res)
		wantNoPlayer(t, e)
	})
	t.Run("signin with a trailing byte", func(t *testing.T) {
		e := newEnv(t)
		conn, _, res := e.start()
		c := newClient(t, conn, 0x30)
		c.sendHello(wire.Proto, buildServed)
		c.readChallenge(e.srvPub)
		s := wire.Signin{Pubkey: c.pub(), Name: "KASUMI"}
		copy(s.Sig[:], ed25519.Sign(c.player, wire.SigninSignMsg(c.tr)))
		body := append(s.Marshal(), 0)
		if err := wire.WriteFrame(conn, c.key[:], wire.DirClient, wire.Frame{Type: wire.TypeSignin, Seq: 2, Body: body}); err != nil {
			t.Fatal(err)
		}
		c.wantClosed()
		wantFailed(t, res)
		wantNoPlayer(t, e)
	})
	t.Run("bad magic", func(t *testing.T) {
		e := newEnv(t)
		conn, _, res := e.start()
		c := newClient(t, conn, 0x30)
		h := wire.Hello{Proto: wire.Proto, BuildId: buildServed}
		b := h.Marshal()
		b[0] ^= 0xFF
		go wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: b})
		c.wantClosed()
		wantFailed(t, res)
	})
}

// The handshake must finish within 5 s of its start, counted on the injected
// clock; the timer closes the connection.
func TestHandshakeTimeout(t *testing.T) {
	t.Run("hello then nothing", func(t *testing.T) {
		e := newEnv(t)
		conn, wc, res := e.start()
		<-e.clk.registered
		c := newClient(t, conn, 0x30)
		c.sendHello(wire.Proto, buildServed)
		c.readChallenge(e.srvPub)
		e.clk.Advance(4999 * time.Millisecond)
		if n := wc.closes.Load(); n != 0 {
			t.Fatalf("closed at 4.999 s (%d closes)", n)
		}
		select {
		case r := <-res:
			t.Fatalf("Handshake returned at 4.999 s: %v", r.err)
		default:
		}
		e.clk.Advance(1 * time.Millisecond)
		if n := wc.closes.Load(); n == 0 {
			t.Fatalf("not closed at 5.000 s")
		}
		wantFailed(t, res)
		c.wantClosed()
	})
	// The 5 s run from the start, not from the last frame: a HELLO sent at
	// 3 s does not give the client another 5 s.
	t.Run("counted from the start", func(t *testing.T) {
		e := newEnv(t)
		conn, wc, res := e.start()
		<-e.clk.registered
		e.clk.Advance(3 * time.Second)
		c := newClient(t, conn, 0x30)
		c.sendHello(wire.Proto, buildServed)
		c.readChallenge(e.srvPub)
		e.clk.Advance(1999 * time.Millisecond)
		if n := wc.closes.Load(); n != 0 {
			t.Fatalf("closed at 4.999 s")
		}
		e.clk.Advance(1 * time.Millisecond)
		if n := wc.closes.Load(); n == 0 {
			t.Fatalf("not closed at 5.000 s after a HELLO at 3 s")
		}
		wantFailed(t, res)
	})
	// A finished handshake stops its timer: 5 s later the session is open.
	t.Run("stopped on success", func(t *testing.T) {
		e := newEnv(t)
		conn, wc, res := e.start()
		<-e.clk.registered
		c := newClient(t, conn, 0x30)
		c.signInFully(e, "KASUMI")
		r := <-res
		if r.err != nil {
			t.Fatal(r.err)
		}
		e.clk.Advance(10 * time.Second)
		if n := wc.closes.Load(); n != 0 {
			t.Fatalf("a signed-in session was closed by the handshake timer")
		}
	})
}

// A second sign-in with the same key: the older session receives one REPLACED
// frame (type 52, empty body, a valid mac, the next seq) and is then closed;
// the newer one works (Review Focus 2).
func TestReplaced(t *testing.T) {
	e := newEnv(t)
	conn1, wc1, res1 := e.start()
	c1 := newClient(t, conn1, 0x30)
	c1.signInFully(e, "KASUMI")
	r1 := <-res1
	if r1.err != nil {
		t.Fatal(r1.err)
	}
	old := r1.s

	// Another key does not replace anyone.
	connB, _, resB := e.start()
	cB := newClient(t, connB, 0x50)
	if w := cB.signInFully(e, "HAYATE"); w.Number != 2 {
		t.Fatalf("B got number %d, want 2", w.Number)
	}
	if r := <-resB; r.err != nil {
		t.Fatal(r.err)
	}
	if n := wc1.closes.Load(); n != 0 {
		t.Fatalf("another key's sign-in closed A's session")
	}
	// Nothing at all is sent to A (a REPLACED write waits on the pipe until
	// A reads, so closes alone cannot show it). The deadline is real time,
	// but only the wrong code can be caught by it: the right code sends
	// nothing, so the read always times out.
	conn1.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	var one [1]byte
	if n, err := conn1.Read(one[:]); n != 0 || !errors.Is(err, os.ErrDeadlineExceeded) {
		t.Fatalf("A received bytes after B's sign-in: n %d err %v", n, err)
	}
	conn1.SetReadDeadline(time.Time{})
	// A's session still works both ways.
	go wire.WriteFrame(conn1, c1.key[:], wire.DirClient, wire.Frame{Type: wire.TypePing, Seq: 3})
	if f, err := old.Read(); err != nil || f.Type != wire.TypePing {
		t.Fatalf("A's session Read after B's sign-in = (%+v, %v)", f, err)
	}
	go old.Send(wire.TypePong, wire.Pong{Req: 3}.Marshal())
	if f, err := wire.ReadFrame(conn1, c1.key[:], wire.DirServer, 3); err != nil || f.Type != wire.TypePong {
		t.Fatalf("A's client read after B's sign-in = (%+v, %v), want PONG seq 3", f, err)
	}

	// The same key again, from another connection (its own ephemeral key).
	conn2, _, res2 := e.start()
	c2 := newClient(t, conn2, 0x31)
	c2.player = c1.player
	w2 := c2.signInFully(e, "KASUMI")
	if w2.Number != 1 {
		t.Fatalf("second sign-in got number %d, want 1", w2.Number)
	}

	// The older client's next bytes are exactly one REPLACED frame, built here
	// by hand from WIRE.md W1: len 21, type 52, seq 4 (CHALLENGE 1, WELCOME 2,
	// PONG 3), no body, mac16(K_old, 'S' | seq | type).
	want := []byte{21, 0, 0, 0, 52, 4, 0, 0, 0}
	mac := wire.Mac16(c1.key[:], []byte{0x53, 4, 0, 0, 0, 52})
	want = append(want, mac[:]...)
	got := make([]byte, len(want))
	if _, err := io.ReadFull(conn1, got); err != nil {
		t.Fatalf("old client read: %v", err)
	}
	if !bytes.Equal(got, want) {
		t.Errorf("old client got % x\nwant           % x", got, want)
	}
	c1.wantClosed()
	if err := old.Send(wire.TypePing, nil); err == nil {
		t.Errorf("the replaced session still sends")
	}

	r2 := <-res2
	if r2.err != nil {
		t.Fatal(r2.err)
	}
	// The newer session works both ways.
	go wire.WriteFrame(conn2, c2.key[:], wire.DirClient, wire.Frame{Type: wire.TypePing, Seq: 3})
	if f, err := r2.s.Read(); err != nil || f.Type != wire.TypePing {
		t.Fatalf("new session Read = (%+v, %v)", f, err)
	}
	go r2.s.Send(wire.TypePong, wire.Pong{Req: 3}.Marshal())
	f, err := wire.ReadFrame(conn2, c2.key[:], wire.DirServer, 3)
	if err != nil || f.Type != wire.TypePong {
		t.Fatalf("new client read = (%+v, %v), want PONG seq 3", f, err)
	}
	if e.cfg.Sessions.Get(c1.pub()) != r2.s {
		t.Errorf("the registry does not hold the newer session")
	}
	// Dropping the replaced session leaves the newer one registered.
	e.cfg.Sessions.Drop(old)
	if e.cfg.Sessions.Get(c1.pub()) != r2.s {
		t.Errorf("Drop of the old session removed the newer one")
	}
	e.cfg.Sessions.Drop(r2.s)
	if e.cfg.Sessions.Get(c1.pub()) != nil {
		t.Errorf("Drop of the current session left it registered")
	}
}

// A REPLACED frame follows whatever the old session sent before it: its seq is
// the next one, not a fixed 3.
func TestReplacedSeqFollowsTraffic(t *testing.T) {
	e := newEnv(t)
	conn1, _, res1 := e.start()
	c1 := newClient(t, conn1, 0x30)
	c1.signInFully(e, "KASUMI")
	old := (<-res1).s
	for i := 0; i < 2; i++ { // seq 3 and 4
		go old.Send(wire.TypePong, wire.Pong{Req: 9}.Marshal())
		if _, err := wire.ReadFrame(conn1, c1.key[:], wire.DirServer, uint32(3+i)); err != nil {
			t.Fatal(err)
		}
	}
	conn2, _, _ := e.start()
	c2 := newClient(t, conn2, 0x31)
	c2.player = c1.player
	c2.signInFully(e, "KASUMI")
	f, err := wire.ReadFrame(conn1, c1.key[:], wire.DirServer, 5)
	if err != nil || f.Type != wire.TypeReplaced || len(f.Body) != 0 {
		t.Fatalf("old client read = (%+v, %v), want REPLACED seq 5", f, err)
	}
	c1.wantClosed()
}

func TestConfigCheck(t *testing.T) {
	e := newEnv(t)
	if err := e.cfg.Check(); err != nil {
		t.Fatalf("good config: %v", err)
	}
	bad := e.cfg
	bad.Builds = []Build{{Id: "m1-x", RefuseText: "bell\x07"}}
	if err := bad.Check(); err == nil || !strings.Contains(err.Error(), "m1-x") {
		t.Errorf("a refuse text with 0x07: %v, want an error naming the build", err)
	}
	bad = e.cfg
	bad.Builds = []Build{{Id: strings.Repeat("b", 33)}}
	if err := bad.Check(); err == nil {
		t.Errorf("a 33-byte build id passed")
	}
	bad = e.cfg
	bad.Sessions = nil
	if err := bad.Check(); err == nil {
		t.Errorf("a nil Sessions passed")
	}
	bad = e.cfg
	bad.ServerKey = nil
	if err := bad.Check(); err == nil {
		t.Errorf("a missing server key passed")
	}
	// One clock: Now and AfterFunc are set together or both left nil.
	bad = e.cfg
	bad.Now = nil
	if err := bad.Check(); err == nil {
		t.Errorf("AfterFunc without Now passed")
	}
	bad = e.cfg
	bad.AfterFunc = nil
	if err := bad.Check(); err == nil {
		t.Errorf("Now without AfterFunc passed (two clocks)")
	}
	bad = e.cfg
	bad.Now, bad.AfterFunc = nil, nil
	if err := bad.Check(); err != nil {
		t.Errorf("both nil (the real clock): %v, want nil", err)
	}
	bad = e.cfg
	bad.Limit = -time.Second
	if err := bad.Check(); err == nil {
		t.Errorf("a negative limit passed")
	}
	bad = e.cfg
	bad.UnknownBuildText = strings.Repeat("x", 121)
	if err := bad.Check(); err == nil || !strings.Contains(err.Error(), "unknown-build") {
		t.Errorf("a 121-byte unknown-build text: %v, want an error naming it", err)
	}
	bad.UnknownBuildText = strings.Repeat("x", 120)
	if err := bad.Check(); err != nil {
		t.Errorf("a 120-byte unknown-build text: %v, want nil", err)
	}
	// Handshake refuses to run on a bad config and closes the connection.
	cEnd, sEnd := net.Pipe()
	defer cEnd.Close()
	bad = e.cfg
	bad.Sessions = nil
	if s, err := Handshake(sEnd, bad, e.st); err == nil || s != nil {
		t.Errorf("Handshake with a bad config = (%v, %v)", s, err)
	}
	(&client{t: t, conn: cEnd}).wantClosed()
}

func TestHandshakeRefusesTakenGamertag(t *testing.T) {
	e := newEnv(t)

	// First player claims "Kasumi"
	conn1, _, res1 := e.start()
	c1 := newClient(t, conn1, 0x30)
	c1.signInFully(e, "Kasumi")
	if r := <-res1; r.err != nil {
		t.Fatalf("first sign-in: %v", r.err)
	}

	// Second player (different key) tries "KASUMI" (case-insensitive collision)
	conn2, _, res2 := e.start()
	c2 := newClient(t, conn2, 0x40)
	c2.sendHello(wire.Proto, buildServed)
	c2.readChallenge(e.srvPub)
	c2.sendSignin(signinOpt{name: "KASUMI"})
	r := c2.readRefuse(2)
	const wantText = "That gamertag is already taken. Pick another in Esc > Online."
	if r.Code != RefuseName || r.Text != wantText {
		t.Errorf("REFUSE = (%d, %q), want (%d, %q)", r.Code, r.Text, RefuseName, wantText)
	}
	wantFailed(t, res2)
	if e.st.Known(c2.pub()) {
		t.Errorf("refused duplicate player was stored in Keys")
	}
}
