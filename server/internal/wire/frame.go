// Package wire implements the DOA4 real-online wire formats of
// notes/plans/2026-11-24-doa4-real-online-m1/WIRE.md: the TCP request frames
// and messages (W1), the UDP room datagrams (W2), and the handshake's crypto.
//
// All integers are little-endian. Every Unmarshal refuses a whole message on a
// short read, a length or count over its bound, or trailing bytes; nothing is
// ever partly decoded. Every Marshal panics on a value that breaks a bound
// (a programming error of the sender), except Refuse.Marshal, which returns
// an error.
package wire

import (
	"crypto/hmac"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
)

const (
	Proto          = 3
	MagicTCP       = 0x4F523444 // "D4RO" on the wire
	MagicUDP       = 0x4D523444 // "D4RM" on the wire
	MaxFrame       = 65535      // largest value of a frame's len field
	MaxGamePayload = 1210       // RELAY / DIRECT chan 0 payload

	// frameOverhead is what len counts besides the body: type, seq, mac.
	frameOverhead = 1 + 4 + 16
	// MaxFrameBody is the largest body a frame can carry.
	MaxFrameBody = MaxFrame - frameOverhead

	DirClient byte = 0x43 // 'C', frames sent by the client
	DirServer byte = 0x53 // 'S', frames sent by the server
)

var (
	ErrShort      = errors.New("wire: short input")
	ErrTrailing   = errors.New("wire: trailing bytes")
	ErrBound      = errors.New("wire: length or count out of bounds")
	ErrValue      = errors.New("wire: value not allowed")
	ErrMagic      = errors.New("wire: wrong magic")
	ErrVersion    = errors.New("wire: wrong version")
	ErrKind       = errors.New("wire: wrong datagram kind")
	ErrText       = errors.New("wire: text byte outside 0x20-0x7E")
	ErrFrameLen   = errors.New("wire: frame len out of range")
	ErrFrameSeq   = errors.New("wire: frame seq not the next one")
	ErrFrameMac   = errors.New("wire: frame mac wrong")
	ErrZeroShared = errors.New("wire: all-zero X25519 result")
	ErrKeySize    = errors.New("wire: key of the wrong size")
)

// Frame is one W1 request-side frame: u32 len | u8 type | u32 seq | body | mac[16].
type Frame struct {
	Type uint8
	Seq  uint32
	Body []byte
}

func frameMac(key []byte, dir byte, f Frame) [16]byte {
	if key == nil {
		return [16]byte{}
	}
	var hdr [6]byte
	hdr[0] = dir
	binary.LittleEndian.PutUint32(hdr[1:5], f.Seq)
	hdr[5] = f.Type
	return mac16Parts(key, hdr[:], f.Body)
}

// WriteFrame writes f in one Write. key == nil writes the zero mac of the
// handshake; otherwise mac = mac16(key, dir | seq | type | body).
func WriteFrame(w io.Writer, key []byte, dir byte, f Frame) error {
	if len(f.Body) > MaxFrameBody {
		return fmt.Errorf("%w: body of %d bytes", ErrFrameLen, len(f.Body))
	}
	b := make([]byte, 0, 4+frameOverhead+len(f.Body))
	b = binary.LittleEndian.AppendUint32(b, uint32(frameOverhead+len(f.Body)))
	b = append(b, f.Type)
	b = binary.LittleEndian.AppendUint32(b, f.Seq)
	b = append(b, f.Body...)
	mac := frameMac(key, dir, f)
	b = append(b, mac[:]...)
	_, err := w.Write(b)
	return err
}

// ReadFrame reads one frame sent in direction dir and checks its len, its mac
// (key == nil: the mac must be 16 zero bytes) and that its seq is wantSeq.
// Any failure means the connection is closed with no reply.
func ReadFrame(r io.Reader, key []byte, dir byte, wantSeq uint32) (Frame, error) {
	var lb [4]byte
	if _, err := io.ReadFull(r, lb[:]); err != nil {
		return Frame{}, err
	}
	n := binary.LittleEndian.Uint32(lb[:])
	if n < frameOverhead || n > MaxFrame {
		return Frame{}, fmt.Errorf("%w: len %d", ErrFrameLen, n)
	}
	b := make([]byte, n)
	if _, err := io.ReadFull(r, b); err != nil {
		if err == io.EOF {
			err = io.ErrUnexpectedEOF
		}
		return Frame{}, err
	}
	f := Frame{Type: b[0], Seq: binary.LittleEndian.Uint32(b[1:5])}
	if body := b[5 : n-16]; len(body) > 0 {
		f.Body = body
	}
	want := frameMac(key, dir, f)
	if !hmac.Equal(want[:], b[n-16:]) {
		return Frame{}, ErrFrameMac
	}
	if f.Seq != wantSeq {
		return Frame{}, fmt.Errorf("%w: got %d, want %d", ErrFrameSeq, f.Seq, wantSeq)
	}
	return f, nil
}

// ---- encoder and decoder shared by every message ----------------------------

// encoder is implemented by every message.
type encoder interface {
	encode(w *wr)
}

// wr builds a message. In strict mode (every public Marshal) a value that
// breaks a bound panics; lax mode (tests only) writes it as given, so tests
// can build the bytes a careless sender would send.
type wr struct {
	b   []byte
	lax bool
}

func (w *wr) boundPanic(field string, format string, a ...any) {
	if !w.lax {
		panic(fmt.Sprintf("wire: Marshal: %s: %s", field, fmt.Sprintf(format, a...)))
	}
}

func (w *wr) u8(v uint8)   { w.b = append(w.b, v) }
func (w *wr) u16(v uint16) { w.b = binary.LittleEndian.AppendUint16(w.b, v) }
func (w *wr) u32(v uint32) { w.b = binary.LittleEndian.AppendUint32(w.b, v) }
func (w *wr) u64(v uint64) { w.b = binary.LittleEndian.AppendUint64(w.b, v) }
func (w *wr) i64(v int64)  { w.u64(uint64(v)) }
func (w *wr) raw(p []byte) { w.b = append(w.b, p...) }

// str writes strN: one length byte then the bytes.
func (w *wr) str(field string, s string, max int) {
	if len(s) > max {
		w.boundPanic(field, "%d bytes, at most %d", len(s), max)
	}
	w.u8(uint8(len(s)))
	w.b = append(w.b, s...)
}

// blob16 writes blob16(N): u16 length then the bytes.
func (w *wr) blob16(field string, p []byte, max int) {
	if len(p) > max {
		w.boundPanic(field, "%d bytes, at most %d", len(p), max)
	}
	w.u16(uint16(len(p)))
	w.raw(p)
}

// count writes a u8 count that must lie in [min, max].
func (w *wr) count(field string, n, min, max int) {
	if n < min || n > max {
		w.boundPanic(field, "%d, allowed %d to %d", n, min, max)
	}
	w.u8(uint8(n))
}

func encodeStrict(m encoder) []byte {
	w := &wr{}
	m.encode(w)
	return w.b
}

// encodeLax writes m without the bound checks (for tests).
func encodeLax(m encoder) []byte {
	w := &wr{lax: true}
	m.encode(w)
	return w.b
}

// rd reads a message; the first failure sticks and every later read returns zero.
type rd struct {
	b   []byte
	off int
	err error
}

func (r *rd) take(n int) []byte {
	if r.err != nil {
		return nil
	}
	if n > len(r.b)-r.off {
		r.err = ErrShort
		return nil
	}
	p := r.b[r.off : r.off+n]
	r.off += n
	return p
}

func (r *rd) u8() uint8 {
	if p := r.take(1); p != nil {
		return p[0]
	}
	return 0
}

func (r *rd) u16() uint16 {
	if p := r.take(2); p != nil {
		return binary.LittleEndian.Uint16(p)
	}
	return 0
}

func (r *rd) u32() uint32 {
	if p := r.take(4); p != nil {
		return binary.LittleEndian.Uint32(p)
	}
	return 0
}

func (r *rd) u64() uint64 {
	if p := r.take(8); p != nil {
		return binary.LittleEndian.Uint64(p)
	}
	return 0
}

func (r *rd) i64() int64 { return int64(r.u64()) }

func (r *rd) fixed(dst []byte) {
	if p := r.take(len(dst)); p != nil {
		copy(dst, p)
	}
}

func (r *rd) fail(err error, field string, format string, a ...any) {
	if r.err == nil {
		r.err = fmt.Errorf("%w: %s: %s", err, field, fmt.Sprintf(format, a...))
	}
}

func (r *rd) str(field string, max int) string {
	n := int(r.u8())
	if r.err != nil {
		return ""
	}
	if n > max {
		r.fail(ErrBound, field, "%d bytes, at most %d", n, max)
		return ""
	}
	return string(r.take(n))
}

// blob16 returns a copy of the bytes, nil when the length is 0.
func (r *rd) blob16(field string, max int) []byte {
	n := int(r.u16())
	if r.err != nil {
		return nil
	}
	if n > max {
		r.fail(ErrBound, field, "%d bytes, at most %d", n, max)
		return nil
	}
	p := r.take(n)
	if len(p) == 0 {
		return nil
	}
	return append([]byte(nil), p...)
}

func (r *rd) count(field string, min, max int) int {
	n := int(r.u8())
	if r.err != nil {
		return 0
	}
	if n < min || n > max {
		r.fail(ErrBound, field, "%d, allowed %d to %d", n, min, max)
		return 0
	}
	return n
}

// rest returns a copy of every byte left, nil when none.
func (r *rd) rest() []byte {
	p := r.take(len(r.b) - r.off)
	if len(p) == 0 {
		return nil
	}
	return append([]byte(nil), p...)
}

// done reports the first failure, or trailing bytes.
func (r *rd) done() error {
	if r.err == nil && r.off != len(r.b) {
		r.err = fmt.Errorf("%w: %d after the last field", ErrTrailing, len(r.b)-r.off)
	}
	return r.err
}
