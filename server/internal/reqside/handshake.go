// Package reqside is the request side of the real-online server: the TCP
// connection from the game (WIRE.md W1). This file holds the sign-in handshake
// (HELLO, CHALLENGE, SIGNIN, WELCOME or REFUSE) and the signed-in Session.
package reqside

import (
	"crypto/ecdh"
	"crypto/ed25519"
	"crypto/rand"
	"errors"
	"fmt"
	"io"
	"net"
	"sync"
	"sync/atomic"
	"time"

	"d4ro/internal/names"
	"d4ro/internal/store"
	"d4ro/internal/wire"
)

// HandshakeLimit is WIRE.md W4's "Sign-in handshake must finish within".
const HandshakeLimit = 5 * time.Second

// REFUSE codes (WIRE.md W1).
const (
	RefuseBuild uint8 = 1
	RefuseName  uint8 = 2
	RefuseFull  uint8 = 3
	RefuseProof uint8 = 4
	RefuseProto uint8 = 5
)

// Texts sent with the refusals that have no configured text (ASCII 0x20-0x7E,
// at most 120 bytes: Config.Check holds the configured ones to the same rule).
const (
	DefaultUnknownBuildText = "This version of DOA4 Online is not served here. Update the game."
	textName                = "The server refused this name. Pick another name."
	textNameTaken           = "That gamertag is already taken. Pick another in Esc > Online."
	textProof               = "The sign-in proof did not check out."
	textProto               = "This version of DOA4 Online is too old or too new for this server."
)

// The approved refusal texts (design 5.4, 5.4b, 5.5; same rule). TextFull and
// TextNewPlayers go with REFUSE code 3 here; TextAddr and TextSigningIn are the
// serve loop's answers to a connection over its limits.
const (
	TextFull       = "The server is full right now. Try again later."
	TextAddr       = "Too many players from your internet address are online. Try again later."
	TextSigningIn  = "Too many players are signing in right now. Try again later."
	TextNewPlayers = "Too many new players right now. Try again later."
)

var (
	ErrRefused   = errors.New("reqside: sign-in refused")
	ErrMalformed = errors.New("reqside: malformed handshake")
	ErrTimeout   = errors.New("reqside: handshake not finished in time")
	ErrConfig    = errors.New("reqside: bad config")
	ErrClosed    = errors.New("reqside: session closed")
)

// Build is one build id the server knows. An empty RefuseText means the build
// is served; otherwise its HELLO gets REFUSE code 1 with that text.
// Builds with a matching non-empty CrossplayGroup can meet in rpo_crossplay="1"
// rooms; Console builds can only host or join crossplay rooms in their group.
type Build struct {
	Id             string
	RefuseText     string
	CrossplayGroup string
	Console        bool
}

// Config is what the handshake needs from the server's settings.
type Config struct {
	ServerKey        ed25519.PrivateKey // signs CHALLENGE
	Builds           []Build
	UnknownBuildText string // REFUSE text for a build id not in Builds; "" = DefaultUnknownBuildText
	UdpPort          uint16 // WELCOME udp_port
	HeartbeatS       uint8  // WELCOME heartbeat_s
	Sessions         *Sessions

	// Now is the clock. AfterFunc runs f once d has passed on the same clock
	// and returns a stop function (false: f already started, or stopped
	// before). The two are set together or both left nil; nil means the
	// real clock (time.Now and time.AfterFunc). The handshake's limit is an
	// AfterFunc timer that closes the connection.
	Now       func() time.Time
	AfterFunc func(d time.Duration, f func()) (stop func() bool)
	Limit     time.Duration // the handshake's limit; 0 = HandshakeLimit (WIRE.md W4)
	Rand      io.Reader     // nil = crypto/rand

	// AdmitNew is asked once for a SIGNIN whose proof and name passed, whose
	// key the store does not know (a new player) and for which the store has
	// room; false refuses it with code 3 and TextNewPlayers, storing nothing.
	// A returning player is never asked. nil admits every new player. The
	// serve loop sets it to the signup throttle (Server.run).
	AdmitNew func() bool
}

// realAfterFunc is the AfterFunc of the real clock.
func realAfterFunc(d time.Duration, f func()) func() bool { return time.AfterFunc(d, f).Stop }

func checkText(s string) error {
	if len(s) > wire.MaxRefuseText {
		return fmt.Errorf("%d bytes, at most %d", len(s), wire.MaxRefuseText)
	}
	for i := 0; i < len(s); i++ {
		if c := s[i]; c < 0x20 || c > 0x7E {
			return fmt.Errorf("byte %d is %#02x, outside 0x20-0x7E", i, c)
		}
	}
	return nil
}

// Check reports a setting the handshake cannot use.
func (c Config) Check() error {
	if len(c.ServerKey) != ed25519.PrivateKeySize {
		return fmt.Errorf("%w: server key of %d bytes", ErrConfig, len(c.ServerKey))
	}
	if c.Sessions == nil {
		return fmt.Errorf("%w: no session registry", ErrConfig)
	}
	if (c.Now == nil) != (c.AfterFunc == nil) {
		return fmt.Errorf("%w: Now and AfterFunc must be set together (one clock) or both left nil", ErrConfig)
	}
	if c.Limit < 0 {
		return fmt.Errorf("%w: negative handshake limit", ErrConfig)
	}
	for _, b := range c.Builds {
		if len(b.Id) > wire.MaxBuildId {
			return fmt.Errorf("%w: build id of %d bytes, at most %d", ErrConfig, len(b.Id), wire.MaxBuildId)
		}
		if err := checkText(b.RefuseText); err != nil {
			return fmt.Errorf("%w: build %q: refuse text: %v", ErrConfig, b.Id, err)
		}
		if len(b.CrossplayGroup) > wire.MaxBuildId {
			return fmt.Errorf("%w: build %q: crossplay_group of %d bytes, at most %d", ErrConfig, b.Id, len(b.CrossplayGroup), wire.MaxBuildId)
		}
		if err := checkText(b.CrossplayGroup); err != nil {
			return fmt.Errorf("%w: build %q: crossplay_group: %v", ErrConfig, b.Id, err)
		}
		if b.Console && b.RefuseText == "" && b.CrossplayGroup == "" {
			return fmt.Errorf("%w: build %q: console build requires crossplay_group", ErrConfig, b.Id)
		}
	}
	if err := checkText(c.UnknownBuildText); err != nil {
		return fmt.Errorf("%w: unknown-build text: %v", ErrConfig, err)
	}
	return nil
}

// ---- Session ----------------------------------------------------------------------

// Session is a signed-in connection. One goroutine reads (Read); any goroutine
// may Send, Replace or Close.
type Session struct {
	Player         store.Player
	Pubkey         [32]byte
	BuildId        string
	CrossplayGroup string
	Console        bool
	HasFp          bool
	Fp         [32]byte
	UdpTicket  [16]byte
	SignedInAt time.Time
	Renamed    bool

	conn    net.Conn
	key     [32]byte
	recvSeq uint32 // last client seq read (the reader's own)

	wmu     sync.Mutex
	sendSeq uint32 // last server seq written, under wmu
	closed  atomic.Bool

	// superseded: a newer sign-in of the key is registered. Set before that
	// session is in the registry (Sessions.put); REPLACED follows (Replace).
	superseded atomic.Bool
}

// Read returns the client's next frame, checked for its mac and seq.
func (s *Session) Read() (wire.Frame, error) {
	f, err := wire.ReadFrame(s.conn, s.key[:], wire.DirClient, s.recvSeq+1)
	if err != nil {
		return wire.Frame{}, err
	}
	s.recvSeq++
	return f, nil
}

// Send writes one frame with the next server seq.
func (s *Session) Send(typ uint8, body []byte) error {
	s.wmu.Lock()
	defer s.wmu.Unlock()
	if s.closed.Load() {
		return ErrClosed
	}
	if err := wire.WriteFrame(s.conn, s.key[:], wire.DirServer, wire.Frame{Type: typ, Seq: s.sendSeq + 1, Body: body}); err != nil {
		return err
	}
	s.sendSeq++
	return nil
}

// Close closes the connection; it never waits for a Send in progress (closing
// the connection ends that write).
func (s *Session) Close() error {
	s.closed.Store(true)
	return s.conn.Close()
}

// Replace sends REPLACED (type 52, empty body) as the next frame and then ends
// the session (WIRE.md W1, Review Focus 2); a second call does nothing.
//
// Over TCP it ends only the server's sending side and makes Read fail; whoever
// reads the connection then reads the rest away before he closes it
// (Server.linger). Closing here would answer the client's unread or later data
// with a reset, and a Windows client loses a REPLACED it has not read yet to a
// reset: it signs in again and throws the newer session out. A connection
// without two sides (net.Pipe) is closed.
func (s *Session) Replace() {
	s.wmu.Lock()
	defer s.wmu.Unlock()
	if s.closed.Load() {
		return
	}
	err := wire.WriteFrame(s.conn, s.key[:], wire.DirServer, wire.Frame{Type: wire.TypeReplaced, Seq: s.sendSeq + 1})
	if err == nil {
		s.sendSeq++
	}
	s.closed.Store(true)
	cw, ok := s.conn.(interface{ CloseWrite() error })
	if err != nil || !ok || cw.CloseWrite() != nil || s.conn.SetReadDeadline(time.Unix(1, 0)) != nil {
		s.conn.Close()
	}
}

// Sessions is the registry of signed-in sessions by public key.
type Sessions struct {
	mu    sync.Mutex
	byKey map[[32]byte]*Session
}

func NewSessions() *Sessions { return &Sessions{byKey: map[[32]byte]*Session{}} }

// put registers s and returns the session it replaces, if any, marked as
// superseded.
func (r *Sessions) put(s *Session) *Session {
	r.mu.Lock()
	defer r.mu.Unlock()
	old := r.byKey[s.Pubkey]
	if old != nil {
		old.superseded.Store(true)
	}
	r.byKey[s.Pubkey] = s
	return old
}

// Get returns the registered session of a key, or nil.
func (r *Sessions) Get(pub [32]byte) *Session {
	r.mu.Lock()
	defer r.mu.Unlock()
	return r.byKey[pub]
}

// Drop removes s if it is still the registered session of its key.
func (r *Sessions) Drop(s *Session) {
	r.mu.Lock()
	defer r.mu.Unlock()
	if r.byKey[s.Pubkey] == s {
		delete(r.byKey, s.Pubkey)
	}
}

// ---- the handshake ------------------------------------------------------------------

// Handshake runs HELLO to WELCOME on a freshly accepted connection. It must
// finish within HandshakeLimit of its start on cfg's clock; past that the
// connection is closed. On success the session is registered in cfg.Sessions
// and an older session of the same key is sent REPLACED and ended (Replace). On any
// failure the connection is closed (after a REFUSE where WIRE.md gives one),
// no session is registered and no older session is touched. A refused or
// malformed sign-in stores nothing; a failure after the store accepted the
// sign-in (the WELCOME write, or the limit passing after it) leaves the
// player's record saved, which is the record the key's next sign-in returns.
func Handshake(conn net.Conn, cfg Config, st *store.Store) (*Session, error) {
	if err := cfg.Check(); err != nil {
		conn.Close()
		return nil, err
	}
	if cfg.Now == nil { // Check holds Now and AfterFunc together
		cfg.Now, cfg.AfterFunc = time.Now, realAfterFunc
	}
	limit := cfg.Limit
	if limit == 0 {
		limit = HandshakeLimit
	}
	var timedOut atomic.Bool
	stop := cfg.AfterFunc(limit, func() {
		timedOut.Store(true)
		conn.Close()
	})
	s, err := handshake(conn, cfg, st)
	// stop false: the timer has fired, though its f may not have run yet;
	// the connection is about to be closed, so this is a timeout.
	fired := !stop()
	if err == nil && (fired || timedOut.Load()) {
		err = ErrTimeout
	}
	if err != nil {
		if (fired || timedOut.Load()) && !errors.Is(err, ErrTimeout) {
			err = fmt.Errorf("%w: %v", ErrTimeout, err)
		}
		conn.Close()
		return nil, err
	}
	if old := cfg.Sessions.put(s); old != nil {
		// In its own goroutine: a stalled older connection never holds up
		// the newer sign-in. Replace writes REPLACED before it ends the session.
		go old.Replace()
	}
	return s, nil
}

// refuse sends REFUSE (zero mac: WIRE.md W1 lists type 3 among the frames
// sent before the session key) and returns the error Handshake reports.
func refuse(conn net.Conn, seq uint32, code uint8, text string) error {
	body, err := wire.Refuse{Code: code, Text: text}.Marshal()
	if err != nil {
		return fmt.Errorf("%w: REFUSE %d: %v", ErrConfig, code, err)
	}
	if err := wire.WriteFrame(conn, nil, wire.DirServer, wire.Frame{Type: wire.TypeRefuse, Seq: seq, Body: body}); err != nil {
		return err
	}
	return fmt.Errorf("%w: code %d", ErrRefused, code)
}

// configuredBuild looks up the first entry in cfg.Builds matching id.
func configuredBuild(cfg Config, id string) (Build, bool) {
	for _, b := range cfg.Builds {
		if b.Id == id {
			return b, true
		}
	}
	return Build{}, false
}

// served reports whether cfg serves the build id: listed in Builds (the first
// entry with that id decides) with an empty RefuseText. The handshake and the
// serve loop's refusal answer (refuseReply) both ask it.
func served(cfg Config, id string) bool {
	b, ok := configuredBuild(cfg, id)
	return ok && b.RefuseText == ""
}

func handshake(conn net.Conn, cfg Config, st *store.Store) (*Session, error) {
	rnd := cfg.Rand
	if rnd == nil {
		rnd = rand.Reader
	}

	// HELLO (client seq 1).
	f, err := wire.ReadFrame(conn, nil, wire.DirClient, 1)
	if err != nil {
		return nil, err
	}
	if f.Type != wire.TypeHello {
		return nil, fmt.Errorf("%w: first frame type %d", ErrMalformed, f.Type)
	}
	helloBody := f.Body
	hello, err := wire.UnmarshalHello(helloBody)
	if err != nil {
		return nil, fmt.Errorf("%w: HELLO: %v", ErrMalformed, err)
	}
	// Check configured retired-build refuse_text before proto mismatch so
	// retired builds receive their update message instead of RefuseProto.
	b, listed := configuredBuild(cfg, hello.BuildId)
	if listed && b.RefuseText != "" {
		return nil, refuse(conn, 1, RefuseBuild, b.RefuseText)
	}
	if hello.Proto != wire.Proto {
		return nil, refuse(conn, 1, RefuseProto, textProto)
	}
	if !listed {
		text := cfg.UnknownBuildText
		if text == "" {
			text = DefaultUnknownBuildText
		}
		return nil, refuse(conn, 1, RefuseBuild, text)
	}

	// CHALLENGE (server seq 1).
	var seed [32]byte
	var ch wire.Challenge
	if _, err := io.ReadFull(rnd, seed[:]); err != nil {
		return nil, err
	}
	if _, err := io.ReadFull(rnd, ch.ServerNonce[:]); err != nil {
		return nil, err
	}
	eph, err := ecdh.X25519().NewPrivateKey(seed[:])
	if err != nil {
		return nil, err
	}
	copy(ch.ServerEph[:], eph.PublicKey().Bytes())
	copy(ch.Sig[:], ed25519.Sign(cfg.ServerKey, wire.ChallengeSignMsg(helloBody, ch.ServerEph, ch.ServerNonce)))
	chBody := ch.Marshal()
	key, transcript, err := wire.SessionKey(eph.Bytes(), hello.ClientEph[:], helloBody, chBody)
	if err != nil {
		return nil, fmt.Errorf("%w: %v", ErrMalformed, err)
	}
	if err := wire.WriteFrame(conn, nil, wire.DirServer, wire.Frame{Type: wire.TypeChallenge, Seq: 1, Body: chBody}); err != nil {
		return nil, err
	}

	// SIGNIN (client seq 2, under the session key).
	f, err = wire.ReadFrame(conn, key[:], wire.DirClient, 2)
	if err != nil {
		return nil, err
	}
	if f.Type != wire.TypeSignin {
		return nil, fmt.Errorf("%w: second frame type %d", ErrMalformed, f.Type)
	}
	si, err := wire.UnmarshalSignin(f.Body)
	if err != nil {
		return nil, fmt.Errorf("%w: SIGNIN: %v", ErrMalformed, err)
	}
	// has_fp is judged here (ledger R6): 0 with a zero fingerprint, or 1.
	if si.HasFp > 1 || (si.HasFp == 0 && si.Fp != [32]byte{}) {
		return nil, fmt.Errorf("%w: SIGNIN has_fp %d", ErrMalformed, si.HasFp)
	}
	if !ed25519.Verify(ed25519.PublicKey(si.Pubkey[:]), wire.SigninSignMsg(transcript), si.Sig[:]) {
		return nil, refuse(conn, 2, RefuseProof, textProof)
	}
	if err := names.Check(si.Name); err != nil {
		return nil, refuse(conn, 2, RefuseName, textName)
	}
	// A new player (design 5.1): first the store's room (ruling SL-T4a: a full
	// store answers "full" and its retries spend no signup token), then
	// admission. A returning player takes neither check.
	if !st.Known(si.Pubkey) {
		if st.Players() >= st.MaxPlayers() {
			return nil, refuse(conn, 2, RefuseFull, TextFull)
		}
		if cfg.AdmitNew != nil && !cfg.AdmitNew() {
			return nil, refuse(conn, 2, RefuseFull, TextNewPlayers)
		}
	}
	// The ticket is drawn before the store is written, so after SignIn only
	// the views read (a store closed meanwhile: ErrClosed, ledger R31) and the
	// WELCOME write can fail.
	var ticket [16]byte
	if _, err := io.ReadFull(rnd, ticket[:]); err != nil {
		return nil, err
	}
	prev, prevExisted := st.PlayerByKey(si.Pubkey)
	p, err := st.SignIn(si.Pubkey, si.Name)
	if errors.Is(err, store.ErrFull) { // filled since the check above, or no number left
		return nil, refuse(conn, 2, RefuseFull, TextFull)
	}
	if errors.Is(err, store.ErrNameTaken) {
		return nil, refuse(conn, 2, RefuseName, textNameTaken)
	}
	if err != nil {
		return nil, err
	}
	renamed := prevExisted && prev.Name != p.Name

	// WELCOME (server seq 2) carries the player's own stored views (plan D11,
	// ledger R23; at most 255, sorted by view id); n_boards is 0 in M1 (D19).
	views, err := st.AllViews(p.Xuid)
	if err != nil {
		return nil, err
	}
	s := &Session{
		Player:         p,
		Pubkey:         si.Pubkey,
		BuildId:        hello.BuildId,
		CrossplayGroup: b.CrossplayGroup,
		Console:        b.Console,
		HasFp:          si.HasFp == 1,
		Fp:         si.Fp,
		UdpTicket:  ticket,
		SignedInAt: cfg.Now(),
		Renamed:    renamed,
		conn:       conn,
		key:        key,
		recvSeq:    2,
		sendSeq:    2,
	}
	w := wire.Welcome{Number: p.Number, Xuid: p.Xuid, UdpTicket: s.UdpTicket, UdpPort: cfg.UdpPort, HeartbeatS: cfg.HeartbeatS,
		Views: views}
	if err := wire.WriteFrame(conn, key[:], wire.DirServer, wire.Frame{Type: wire.TypeWelcome, Seq: 2, Body: w.Marshal()}); err != nil {
		return nil, err
	}
	return s, nil
}
