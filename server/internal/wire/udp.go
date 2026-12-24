package wire

import "encoding/binary"

// UDP datagram kinds (WIRE.md W2). Every datagram starts with
// u32 magic = 0x4D523444 ("D4RM"), u8 ver = 1, u8 kind.
const (
	KindHello0  uint8 = 1
	KindCookie  uint8 = 2
	KindHello1  uint8 = 3
	KindHelloOk uint8 = 4
	KindPing    uint8 = 5
	KindPong    uint8 = 6
	KindRelay    uint8 = 7
	KindDirect   uint8 = 8
	KindPreProbe uint8 = 9
	KindPrePong  uint8 = 10

	UdpVersion   = 1
	UdpHeader    = 6    // magic, ver, kind
	HelloSize    = 64   // HELLO0 and HELLO1 are exactly this long
	RelayHeader  = 31   // RELAY / DIRECT bytes before the payload
	MaxDatagram  = 1241 // RelayHeader + MaxGamePayload
	ProbePayload = 8    // chan 1 / 2 payload: u32 id, u32 t_ms
)

func writeUdpHeader(w *wr, kind uint8) {
	w.u32(MagicUDP)
	w.u8(UdpVersion)
	w.u8(kind)
}

func readUdpHeader(r *rd, kind uint8) {
	magic := r.u32()
	ver := r.u8()
	k := r.u8()
	switch {
	case r.err != nil:
	case magic != MagicUDP:
		r.fail(ErrMagic, "magic", "%#08x", magic)
	case ver != UdpVersion:
		r.fail(ErrVersion, "ver", "%d", ver)
	case k != kind:
		r.fail(ErrKind, "kind", "%d, want %d", k, kind)
	}
}

// pad writes zero bytes up to HelloSize; readPad requires them to be zero.
func pad(w *wr) {
	for len(w.b) < HelloSize {
		w.b = append(w.b, 0)
	}
}

func readPad(r *rd, n int) {
	p := r.take(n)
	for _, c := range p {
		if c != 0 {
			r.fail(ErrValue, "padding", "non-zero byte")
			return
		}
	}
}

// Hello0 is HELLO0 (kind 1): u32 number, zero padding to 64 bytes.
type Hello0 struct {
	Number uint32 `wire:"number"`
}

func (m Hello0) encode(w *wr)    { writeUdpHeader(w, KindHello0); w.u32(m.Number); pad(w) }
func (m Hello0) Marshal() []byte { return encodeStrict(m) }
func UnmarshalHello0(b []byte) (Hello0, error) {
	return decodeWith(b, func(r *rd) (m Hello0) {
		readUdpHeader(r, KindHello0)
		m.Number = r.u32()
		readPad(r, HelloSize-UdpHeader-4)
		return
	})
}

// Cookie is COOKIE (kind 2).
type Cookie struct {
	Cookie [16]byte `wire:"cookie"`
}

func (m Cookie) encode(w *wr)    { writeUdpHeader(w, KindCookie); w.raw(m.Cookie[:]) }
func (m Cookie) Marshal() []byte { return encodeStrict(m) }
func UnmarshalCookie(b []byte) (Cookie, error) {
	return decodeWith(b, func(r *rd) (m Cookie) {
		readUdpHeader(r, KindCookie)
		r.fixed(m.Cookie[:])
		return
	})
}

// Hello1 is HELLO1 (kind 3): u32 number, cookie[16], u32 counter, mac[16],
// zero padding to 64 bytes. Mac = Hello1Mac(udp_ticket, number, cookie, counter).
type Hello1 struct {
	Number  uint32   `wire:"number"`
	Cookie  [16]byte `wire:"cookie"`
	Counter uint32   `wire:"counter"`
	Mac     [16]byte `wire:"mac"`
}

func (m Hello1) encode(w *wr) {
	writeUdpHeader(w, KindHello1)
	w.u32(m.Number)
	w.raw(m.Cookie[:])
	w.u32(m.Counter)
	w.raw(m.Mac[:])
	pad(w)
}

func (m Hello1) Marshal() []byte { return encodeStrict(m) }

func UnmarshalHello1(b []byte) (Hello1, error) {
	return decodeWith(b, func(r *rd) (m Hello1) {
		readUdpHeader(r, KindHello1)
		m.Number = r.u32()
		r.fixed(m.Cookie[:])
		m.Counter = r.u32()
		r.fixed(m.Mac[:])
		readPad(r, HelloSize-UdpHeader-4-16-4-16)
		return
	})
}

// HelloOk is HELLO_OK (kind 4): the sender's endpoint as the server sees it.
type HelloOk struct {
	Counter uint32  `wire:"counter"`
	Ip      [4]byte `wire:"ip"`
	Port    uint16  `wire:"port"`
}

func (m HelloOk) encode(w *wr) {
	writeUdpHeader(w, KindHelloOk)
	w.u32(m.Counter)
	w.raw(m.Ip[:])
	w.u16(m.Port)
}

func (m HelloOk) Marshal() []byte { return encodeStrict(m) }

func UnmarshalHelloOk(b []byte) (HelloOk, error) {
	return decodeWith(b, func(r *rd) (m HelloOk) {
		readUdpHeader(r, KindHelloOk)
		m.Counter = r.u32()
		r.fixed(m.Ip[:])
		m.Port = r.u16()
		return
	})
}

// UdpPing is the room side's PING (kind 5). Mac = UdpPingMac(udp_ticket, number, t_ms).
type UdpPing struct {
	Number uint32   `wire:"number"`
	TMs    uint32   `wire:"t_ms"`
	Mac    [16]byte `wire:"mac"`
}

func (m UdpPing) encode(w *wr) {
	writeUdpHeader(w, KindPing)
	w.u32(m.Number)
	w.u32(m.TMs)
	w.raw(m.Mac[:])
}

func (m UdpPing) Marshal() []byte { return encodeStrict(m) }

func UnmarshalUdpPing(b []byte) (UdpPing, error) {
	return decodeWith(b, func(r *rd) (m UdpPing) {
		readUdpHeader(r, KindPing)
		m.Number = r.u32()
		m.TMs = r.u32()
		r.fixed(m.Mac[:])
		return
	})
}

// UdpPong is the room side's PONG (kind 6).
type UdpPong struct {
	TMs uint32 `wire:"t_ms"`
}

func (m UdpPong) encode(w *wr)    { writeUdpHeader(w, KindPong); w.u32(m.TMs) }
func (m UdpPong) Marshal() []byte { return encodeStrict(m) }
func UnmarshalUdpPong(b []byte) (UdpPong, error) {
	return decodeWith(b, func(r *rd) (m UdpPong) {
		readUdpHeader(r, KindPong)
		m.TMs = r.u32()
		return
	})
}

// Relay is RELAY (kind 7): token[16], u32 from, u32 to, u8 chan, payload
// (the rest of the datagram, at most MaxGamePayload bytes).
type Relay struct {
	Token   [16]byte `wire:"token"`
	From    uint32   `wire:"from"`
	To      uint32   `wire:"to"`
	Chan    uint8    `wire:"chan"`
	Payload []byte   `wire:"payload"`
}

// Direct is DIRECT (kind 8): the same body as RELAY, sent player to player.
type Direct struct {
	Token   [16]byte `wire:"token"`
	From    uint32   `wire:"from"`
	To      uint32   `wire:"to"`
	Chan    uint8    `wire:"chan"`
	Payload []byte   `wire:"payload"`
}

func writeRelayBody(w *wr, kind uint8, m Relay) {
	writeUdpHeader(w, kind)
	w.raw(m.Token[:])
	w.u32(m.From)
	w.u32(m.To)
	w.u8(m.Chan)
	if len(m.Payload) > MaxGamePayload {
		w.boundPanic("payload", "%d bytes, at most %d", len(m.Payload), MaxGamePayload)
	}
	w.raw(m.Payload)
}

func readRelayBody(r *rd, kind uint8) (m Relay) {
	readUdpHeader(r, kind)
	r.fixed(m.Token[:])
	m.From = r.u32()
	m.To = r.u32()
	m.Chan = r.u8()
	if r.err == nil && len(r.b)-r.off > MaxGamePayload {
		r.fail(ErrBound, "payload", "%d bytes, at most %d", len(r.b)-r.off, MaxGamePayload)
	}
	m.Payload = r.rest()
	return
}

// payloadFits is WIRE.md W2's channel rule: chan 0 carries 1 to 1210 bytes,
// chan 1 (probe) and chan 2 (probe answer) exactly 8; no other channel exists.
func payloadFits(ch uint8, n int) bool {
	switch ch {
	case 0:
		return n >= 1 && n <= MaxGamePayload
	case 1, 2:
		return n == ProbePayload
	}
	return false
}

func (m Relay) encode(w *wr)       { writeRelayBody(w, KindRelay, m) }
func (m Relay) Marshal() []byte    { return encodeStrict(m) }
func (m Relay) PayloadFits() bool  { return payloadFits(m.Chan, len(m.Payload)) }
func (m Direct) encode(w *wr)      { writeRelayBody(w, KindDirect, Relay(m)) }
func (m Direct) Marshal() []byte   { return encodeStrict(m) }
func (m Direct) PayloadFits() bool { return payloadFits(m.Chan, len(m.Payload)) }

// RelayHead is the fixed 31-byte header of a RELAY datagram (WIRE.md W2),
// parsed without copying the payload.
type RelayHead struct {
	Token [16]byte
	From  uint32
	To    uint32
	Chan  uint8
}

// ParseRelayHeader validates a RELAY datagram's header and channel payload
// length (WIRE.md W2) without copying the payload. It returns ok == false for
// any malformed datagram (wrong magic, version, or kind, truncated header,
// unknown channel, or payload length outside that channel's bounds).
func ParseRelayHeader(b []byte) (h RelayHead, ok bool) {
	if len(b) < RelayHeader {
		return h, false
	}
	if binary.LittleEndian.Uint32(b[0:4]) != MagicUDP || b[4] != UdpVersion || b[5] != KindRelay {
		return h, false
	}
	ch := b[30]
	if !payloadFits(ch, len(b)-RelayHeader) {
		return h, false
	}
	copy(h.Token[:], b[6:22])
	h.From = binary.LittleEndian.Uint32(b[22:26])
	h.To = binary.LittleEndian.Uint32(b[26:30])
	h.Chan = ch
	return h, true
}

func UnmarshalRelay(b []byte) (Relay, error) {
	return decodeWith(b, func(r *rd) Relay { return readRelayBody(r, KindRelay) })
}

func UnmarshalDirect(b []byte) (Direct, error) {
	return decodeWith(b, func(r *rd) Direct { return Direct(readRelayBody(r, KindDirect)) })
}

// PreProbe is PRE_PROBE (kind 9): exact 44-byte datagram.
type PreProbe struct {
	ProbeToken [16]byte `wire:"probe_token"`
	From       uint32   `wire:"from"`
	To         uint32   `wire:"to"`
	Id         uint32   `wire:"id"`
	TMs        uint32   `wire:"t_ms"`
	PeerIp     [4]byte  `wire:"peer_ip"`
	PeerPort   uint16   `wire:"peer_port"`
}

func (m PreProbe) encode(w *wr) {
	writeUdpHeader(w, KindPreProbe)
	w.raw(m.ProbeToken[:])
	w.u32(m.From)
	w.u32(m.To)
	w.u32(m.Id)
	w.u32(m.TMs)
	w.raw(m.PeerIp[:])
	w.u16(m.PeerPort)
}

func (m PreProbe) Marshal() []byte { return encodeStrict(m) }

func UnmarshalPreProbe(b []byte) (PreProbe, error) {
	return decodeWith(b, func(r *rd) (m PreProbe) {
		readUdpHeader(r, KindPreProbe)
		r.fixed(m.ProbeToken[:])
		m.From = r.u32()
		m.To = r.u32()
		m.Id = r.u32()
		m.TMs = r.u32()
		r.fixed(m.PeerIp[:])
		m.PeerPort = r.u16()
		return
	})
}

// PrePong is PRE_PONG (kind 10): exact 38-byte datagram.
type PrePong struct {
	ProbeToken [16]byte `wire:"probe_token"`
	From       uint32   `wire:"from"`
	To         uint32   `wire:"to"`
	Id         uint32   `wire:"id"`
	TMs        uint32   `wire:"t_ms"`
}

func (m PrePong) encode(w *wr) {
	writeUdpHeader(w, KindPrePong)
	w.raw(m.ProbeToken[:])
	w.u32(m.From)
	w.u32(m.To)
	w.u32(m.Id)
	w.u32(m.TMs)
}

func (m PrePong) Marshal() []byte { return encodeStrict(m) }

func UnmarshalPrePong(b []byte) (PrePong, error) {
	return decodeWith(b, func(r *rd) (m PrePong) {
		readUdpHeader(r, KindPrePong)
		r.fixed(m.ProbeToken[:])
		m.From = r.u32()
		m.To = r.u32()
		m.Id = r.u32()
		m.TMs = r.u32()
		return
	})
}
