package wire

import "testing"

func BenchmarkFrameMac(b *testing.B) {
	key := make([]byte, 32)
	for i := range key {
		key[i] = byte(i + 1)
	}
	for _, tc := range []struct {
		name string
		size int
	}{
		{"64B", 64},
		{"512B", 512},
	} {
		f := Frame{
			Type: 12,
			Seq:  42,
			Body: make([]byte, tc.size),
		}
		for i := range f.Body {
			f.Body[i] = byte(i)
		}
		b.Run(tc.name, func(b *testing.B) {
			b.ReportAllocs()
			b.ResetTimer()
			var sink [16]byte
			for i := 0; i < b.N; i++ {
				sink = frameMac(key, DirServer, f)
			}
			_ = sink
		})
	}
}
