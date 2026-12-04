package udpside

import (
	"math"
	"net"
	"net/netip"
	"testing"
	"time"

	"d4ro/internal/wire"
)

func benchListenUDP(b *testing.B) *net.UDPConn {
	b.Helper()
	c, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		b.Fatalf("listen: %v", err)
	}
	_ = c.SetReadBuffer(4 << 20)
	_ = c.SetWriteBuffer(4 << 20)
	b.Cleanup(func() { _ = c.Close() })
	return c
}

func makeBenchRelayPacket(payloadLen int) []byte {
	payload := make([]byte, payloadLen)
	for i := range payload {
		payload[i] = byte(i)
	}
	return wire.Relay{
		Token:   roomR,
		From:    n1,
		To:      n2,
		Chan:    0,
		Payload: payload,
	}.Marshal()
}

// BenchmarkRelay measures the UDP relay hot path both through direct handle()
// dispatch and end-to-end through Serve() over real loopback *net.UDPConn sockets.
func BenchmarkRelay(b *testing.B) {
	lim := Limits{
		HelloRate:              1e9,
		HelloBurst:             1e9,
		RelayRate:              1e9,
		RelayBurst:             1e9,
		RelayBytesPerPlayerDay: math.MaxInt64,
	}

	// Typical DOA4 GekkoNet input/game packet (~96 bytes payload -> 127 bytes UDP).
	pkt := makeBenchRelayPacket(96)

	b.Run("Dispatch", func(b *testing.B) {
		nc := &nopAddrPortConn{}
		t1 := ticketOf(n1, 1)
		t2 := ticketOf(n2, 1)
		deps := Deps{
			Ticket: func(n uint32) ([16]byte, bool) {
				if n == n1 {
					return t1, true
				}
				if n == n2 {
					return t2, true
				}
				return [16]byte{}, false
			},
			SameRoom: func(tok [16]byte, from, to uint32) bool {
				return tok == roomR && from == n1 && to == n2
			},
			Limits: lim,
		}

		s := New(nc, deps, time.Now)
		srcAP := netip.MustParseAddrPort("127.0.0.1:40001")
		dstAP := netip.MustParseAddrPort("127.0.0.1:40002")

		ts := time.Now()
		s.mu.Lock()
		s.regs[n1] = reg{ep: srcAP, ticket: t1, seen: ts}
		s.regs[n2] = reg{ep: dstAP, ticket: t2, seen: ts}
		s.mu.Unlock()

		// Warm up bucket & daily map so steady-state relay is measured.
		s.handle(pkt, srcAP)

		b.ReportAllocs()
		b.ResetTimer()
		for i := 0; i < b.N; i++ {
			s.handle(pkt, srcAP)
		}
		b.StopTimer()
	})

	b.Run("Handle", func(b *testing.B) {
		srv := benchListenUDP(b)
		dst := benchListenUDP(b)

		// Zero-alloc drainer so dst's socket buffer never fills.
		drainDone := make(chan struct{})
		go func() {
			defer close(drainDone)
			var buf [2048]byte
			for {
				if _, err := dst.Read(buf[:]); err != nil {
					return
				}
			}
		}()
		b.Cleanup(func() {
			_ = dst.Close()
			<-drainDone
		})

		t1 := ticketOf(n1, 1)
		t2 := ticketOf(n2, 1)
		deps := Deps{
			Ticket: func(n uint32) ([16]byte, bool) {
				if n == n1 {
					return t1, true
				}
				if n == n2 {
					return t2, true
				}
				return [16]byte{}, false
			},
			SameRoom: func(tok [16]byte, from, to uint32) bool {
				return tok == roomR && from == n1 && to == n2
			},
			Limits: lim,
		}

		now := time.Now
		s := New(srv, deps, now)

		srcAP := netip.MustParseAddrPort("127.0.0.1:40001")
		dstAP := dst.LocalAddr().(*net.UDPAddr).AddrPort()
		dstAP = netip.AddrPortFrom(dstAP.Addr().Unmap(), dstAP.Port())

		ts := now()
		s.mu.Lock()
		s.regs[n1] = reg{ep: srcAP, ticket: t1, seen: ts}
		s.regs[n2] = reg{ep: dstAP, ticket: t2, seen: ts}
		s.mu.Unlock()

		// Warm up bucket & daily map so steady-state relay is measured.
		s.handle(pkt, srcAP)

		b.ReportAllocs()
		b.ResetTimer()
		for i := 0; i < b.N; i++ {
			s.handle(pkt, srcAP)
		}
		b.StopTimer()
	})

	b.Run("LoopbackUDP", func(b *testing.B) {
		srv := benchListenUDP(b)
		cliA := benchListenUDP(b)
		cliB := benchListenUDP(b)

		t1 := ticketOf(n1, 1)
		t2 := ticketOf(n2, 1)
		deps := Deps{
			Ticket: func(n uint32) ([16]byte, bool) {
				if n == n1 {
					return t1, true
				}
				if n == n2 {
					return t2, true
				}
				return [16]byte{}, false
			},
			SameRoom: func(tok [16]byte, from, to uint32) bool {
				return tok == roomR && from == n1 && to == n2
			},
			Limits: lim,
		}

		s := New(srv, deps, time.Now)
		srvAP := srv.LocalAddr().(*net.UDPAddr).AddrPort()
		srvAP = netip.AddrPortFrom(srvAP.Addr().Unmap(), srvAP.Port())
		aAP := cliA.LocalAddr().(*net.UDPAddr).AddrPort()
		aAP = netip.AddrPortFrom(aAP.Addr().Unmap(), aAP.Port())
		bAP := cliB.LocalAddr().(*net.UDPAddr).AddrPort()
		bAP = netip.AddrPortFrom(bAP.Addr().Unmap(), bAP.Port())

		ts := time.Now()
		s.mu.Lock()
		s.regs[n1] = reg{ep: aAP, ticket: t1, seen: ts}
		s.regs[n2] = reg{ep: bAP, ticket: t2, seen: ts}
		s.mu.Unlock()

		done := make(chan error, 1)
		go func() { done <- s.Serve() }()
		b.Cleanup(func() {
			_ = srv.Close()
			<-done
		})

		var rbuf [2048]byte
		// Warm up bucket & daily map.
		if _, err := cliA.WriteToUDPAddrPort(pkt, srvAP); err != nil {
			b.Fatalf("warmup write: %v", err)
		}
		if _, _, err := cliB.ReadFromUDPAddrPort(rbuf[:]); err != nil {
			b.Fatalf("warmup read: %v", err)
		}

		b.ReportAllocs()
		b.ResetTimer()
		for i := 0; i < b.N; i++ {
			if _, err := cliA.WriteToUDPAddrPort(pkt, srvAP); err != nil {
				b.Fatalf("write: %v", err)
			}
			if _, _, err := cliB.ReadFromUDPAddrPort(rbuf[:]); err != nil {
				b.Fatalf("read: %v", err)
			}
		}
		b.StopTimer()
	})
}

// nopAddrPortConn is a zero-syscall PacketConn that implements *net.UDPConn's
// AddrPort methods so Dispatch measures pure Go relay CPU cost without kernel
// loopback jitter.
type nopAddrPortConn struct{}

func (*nopAddrPortConn) ReadFrom([]byte) (int, net.Addr, error)         { return 0, nil, net.ErrClosed }
func (*nopAddrPortConn) WriteTo(b []byte, _ net.Addr) (int, error)      { return len(b), nil }
func (*nopAddrPortConn) Close() error                                   { return nil }
func (*nopAddrPortConn) LocalAddr() net.Addr                            { return &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 7400} }
func (*nopAddrPortConn) SetDeadline(time.Time) error                    { return nil }
func (*nopAddrPortConn) SetReadDeadline(time.Time) error                { return nil }
func (*nopAddrPortConn) SetWriteDeadline(time.Time) error               { return nil }
func (*nopAddrPortConn) ReadFromUDPAddrPort([]byte) (int, netip.AddrPort, error) {
	return 0, netip.AddrPort{}, net.ErrClosed
}
func (*nopAddrPortConn) WriteToUDPAddrPort(b []byte, _ netip.AddrPort) (int, error) {
	return len(b), nil
}
