package rooms

import "testing"

func BenchmarkSameRoomParallel(b *testing.B) {
	clk := newClock()
	tab := New(Config{Cap: 4}, clk.now)
	sid := sidOf(1)
	tok, st := tab.Create(mem(1, "b1"), "127.0.0.1", sid, 2, 0, nil, nil, nil)
	if st != StatusDone {
		b.Fatalf("create: %d", st)
	}
	if _, st, _ := tab.Join(mem(2, "b1"), sid); st != StatusDone {
		b.Fatalf("join: %d", st)
	}

	b.ReportAllocs()
	b.ResetTimer()
	b.RunParallel(func(pb *testing.PB) {
		for pb.Next() {
			if !tab.SameRoom(tok, 1, 2) {
				b.Fatal("expected SameRoom true")
			}
		}
	})
}
