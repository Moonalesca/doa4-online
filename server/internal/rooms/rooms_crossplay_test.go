package rooms

import (
	"d4ro/internal/wire"
	"testing"
)

func encRec(t *testing.T, kv map[string]string) []byte {
	t.Helper()
	b, err := wire.EncodeRecord(kv)
	if err != nil {
		t.Fatalf("EncodeRecord: %v", err)
	}
	return b
}

func decRec(t *testing.T, b []byte) map[string]string {
	t.Helper()
	m, err := wire.DecodeRecord(b)
	if err != nil {
		t.Fatalf("DecodeRecord: %v", err)
	}
	return m
}

func memCP(n uint32, build, cpGroup string, isConsole bool) Member {
	m := mem(n, build)
	m.CrossplayGroup = cpGroup
	m.Console = isConsole
	return m
}

func TestCrossplayNormalRoomIsolatedFromConsole(t *testing.T) {
	f := newFixture(t, Config{Cap: 4})
	pcHost := memCP(1, "pc-054", "rev1-1", false)
	pcOther := memCP(2, "pc-054", "rev1-1", false)
	xbox := memCP(3, "360-rev1-1", "rev1-1", true)

	sid := sidOf(1)
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sid, 4, 0, nil, encRec(t, map[string]string{"mode": "single"}), nil, nil); st != StatusDone {
		t.Fatalf("CreateWhy normal PC room = (%d, %q), want Done", st, cause)
	}

	// PC peer sees and can lookup/join; console peer cannot see, lookup, or join.
	if got := f.tab.SearchFor(pcOther.Number, pcOther.Build, pcOther.CrossplayGroup, pcOther.Console, 25, nil); len(got) != 1 {
		t.Fatalf("PC SearchFor normal room = %d, want 1", len(got))
	}
	if got := f.tab.SearchFor(xbox.Number, xbox.Build, xbox.CrossplayGroup, xbox.Console, 25, nil); len(got) != 0 {
		t.Fatalf("Console SearchFor normal room = %d, want 0", len(got))
	}
	if lr := f.tab.LookupFor(xbox.Number, xbox.Build, xbox.CrossplayGroup, xbox.Console, sid, false, nil); lr.Status != StatusRefused {
		t.Fatalf("Console LookupFor normal room = %d, want StatusRefused", lr.Status)
	}
	if _, st, _ := f.tab.Join(xbox, sid); st != StatusRefused {
		t.Fatalf("Console Join normal room = %d, want StatusRefused", st)
	}
	if _, st, _ := f.tab.Join(pcOther, sid); st != StatusDone {
		t.Fatalf("PC Join normal room = %d, want StatusDone", st)
	}
}

func TestCrossplayRoomMatchesByGroupAndEnforcesVanilla(t *testing.T) {
	f := newFixture(t, Config{Cap: 4})
	pcHost := memCP(1, "pc-054", "rev1-1", false)
	pcOtherBuild := memCP(2, "pc-055", "rev1-1", false)
	xboxSame := memCP(3, "360-rev1-1", "rev1-1", true)
	xboxOther := memCP(4, "360-rev1-2", "rev1-2", true)
	pcNoGroup := memCP(5, "pc-054", "", false)

	// Invalid rpo_crossplay value rejected.
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sidOf(1), 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "yes"}), nil, nil); st != StatusRefused || cause != CauseCrossplay {
		t.Fatalf("bad rpo_crossplay = (%d, %q), want Refused/CauseCrossplay", st, cause)
	}
	// Crossplay without CrossplayGroup rejected.
	if _, st, cause := f.tab.CreateWhy(pcNoGroup, "a5", sidOf(1), 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "1"}), nil, nil); st != StatusRefused || cause != CauseCrossplay {
		t.Fatalf("no-group crossplay = (%d, %q), want Refused/CauseCrossplay", st, cause)
	}
	// Crossplay + Alpha-152 rejected.
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sidOf(1), 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "1", "rpo_alpha152": "1"}), nil, nil); st != StatusRefused || cause != CauseCrossplay {
		t.Fatalf("crossplay+alpha = (%d, %q), want Refused/CauseCrossplay", st, cause)
	}
	// Crossplay + DOA2U stages rejected.
	stEntry := []wire.StageEntry{{Name: "stage_a"}}
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sidOf(1), 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "1", "rpo_doa2u_stages": "1"}), nil, stEntry); st != StatusRefused || cause != CauseCrossplay {
		t.Fatalf("crossplay+doa2u = (%d, %q), want Refused/CauseCrossplay", st, cause)
	}

	// Valid PC-hosted crossplay room.
	sid := sidOf(10)
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sid, 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "1"}), nil, nil); st != StatusDone {
		t.Fatalf("valid crossplay create = (%d, %q), want Done", st, cause)
	}

	// Same crossplay group (PC other build + 360) can search, lookup, and join.
	if got := f.tab.SearchFor(xboxSame.Number, xboxSame.Build, xboxSame.CrossplayGroup, xboxSame.Console, 25, nil); len(got) != 1 || decRec(t, got[0].Record)["rpo_crossplay"] != "1" {
		t.Fatalf("xboxSame SearchFor crossplay room = %+v", got)
	}
	if got := f.tab.SearchFor(pcOtherBuild.Number, pcOtherBuild.Build, pcOtherBuild.CrossplayGroup, pcOtherBuild.Console, 25, nil); len(got) != 1 {
		t.Fatalf("pcOtherBuild SearchFor crossplay room = %d, want 1", len(got))
	}
	// Wrong crossplay group or empty group cannot see, lookup, or join.
	if got := f.tab.SearchFor(xboxOther.Number, xboxOther.Build, xboxOther.CrossplayGroup, xboxOther.Console, 25, nil); len(got) != 0 {
		t.Fatalf("xboxOther SearchFor = %d, want 0", len(got))
	}
	if got := f.tab.SearchFor(pcNoGroup.Number, pcNoGroup.Build, pcNoGroup.CrossplayGroup, pcNoGroup.Console, 25, nil); len(got) != 0 {
		t.Fatalf("pcNoGroup SearchFor = %d, want 0", len(got))
	}
	if lr := f.tab.LookupFor(xboxOther.Number, xboxOther.Build, xboxOther.CrossplayGroup, xboxOther.Console, sid, false, nil); lr.Status != StatusRefused {
		t.Fatalf("xboxOther LookupFor = %d, want StatusRefused", lr.Status)
	}
	if _, st, _ := f.tab.Join(xboxOther, sid); st != StatusRefused {
		t.Fatalf("xboxOther Join = %d, want StatusRefused", st)
	}
	if _, st, _ := f.tab.Join(pcNoGroup, sid); st != StatusRefused {
		t.Fatalf("pcNoGroup Join = %d, want StatusRefused", st)
	}
	if _, st, _ := f.tab.Join(xboxSame, sid); st != StatusDone {
		t.Fatalf("xboxSame Join = %d, want StatusDone", st)
	}
	if _, st, _ := f.tab.Join(pcOtherBuild, sid); st != StatusDone {
		t.Fatalf("pcOtherBuild Join = %d, want StatusDone", st)
	}
}

func TestCrossplayConsoleHostForcesCrossplayFlagAndClaimPreservesIt(t *testing.T) {
	f := newFixture(t, Config{Cap: 4})
	xbox := memCP(1, "360-rev1-1", "rev1-1", true)
	pc := memCP(2, "pc-054", "rev1-1", false)
	sid := sidOf(20)

	// Console creates a room omitting rpo_crossplay -> server forces rpo_crossplay="1" in stored record.
	if _, st, cause := f.tab.CreateWhy(xbox, "ax", sid, 4, 0, nil, encRec(t, map[string]string{"mode": "single"}), nil, nil); st != StatusDone {
		t.Fatalf("console create = (%d, %q), want Done", st, cause)
	}
	got := f.tab.SearchFor(pc.Number, pc.Build, pc.CrossplayGroup, pc.Console, 25, nil)
	if len(got) != 1 || decRec(t, got[0].Record)["rpo_crossplay"] != "1" {
		t.Fatalf("console room SearchFor by PC = %+v, want rpo_crossplay=1", got)
	}
	if _, st, _ := f.tab.Join(pc, sid); st != StatusDone {
		t.Fatalf("PC join console room = %d, want StatusDone", st)
	}

	// Host leaves -> room becomes host-absent -> PC claims with a record that tries to drop rpo_crossplay="1".
	f.tab.Delete(xbox.Number, sid)
	if _, st, cause := f.tab.ClaimWhy(pc, "ap", sid, 4, 0, encRec(t, map[string]string{"mode": "single"}), nil); st != StatusDone {
		t.Fatalf("PC ClaimWhy = (%d, %q), want Done", st, cause)
	}
	gotAfter := f.tab.SearchFor(xbox.Number, xbox.Build, xbox.CrossplayGroup, xbox.Console, 25, nil)
	if len(gotAfter) != 1 || decRec(t, gotAfter[0].Record)["rpo_crossplay"] != "1" {
		t.Fatalf("after ClaimWhy, rpo_crossplay was not preserved: %+v", gotAfter)
	}

	// Normal PC room sorts ahead of crossplay room for a PC searcher (special-rule sorting).
	sidNormal := sidOf(21)
	pc2 := memCP(3, "pc-054", "rev1-1", false)
	if _, st, _ := f.tab.CreateWhy(pc2, "ap2", sidNormal, 4, 0, nil, encRec(t, map[string]string{"mode": "single"}), nil, nil); st != StatusDone {
		t.Fatalf("normal PC room create = %d", st)
	}
	pcSearcher := memCP(4, "pc-054", "rev1-1", false)
	list := f.tab.SearchFor(pcSearcher.Number, pcSearcher.Build, pcSearcher.CrossplayGroup, pcSearcher.Console, 25, nil)
	if len(list) != 2 || list[0].Sid != sidNormal || list[1].Sid != sid {
		t.Fatalf("PC SearchFor order = %+v, want normal room (%x) ahead of crossplay room (%x)", list, sidNormal, sid)
	}
}

func TestRoomClaimPreservesCrossplay(t *testing.T) {
	f := newFixture(t, Config{Cap: 4})
	pcHost := memCP(1, "pc-054", "rev1-1", false)
	xbox := memCP(2, "360-rev1-1", "rev1-1", true)
	pcOther := memCP(3, "pc-055", "rev1-1", false)
	pcNonCrossplay := memCP(4, "pc-054", "", false)

	sid := sidOf(30)
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sid, 4, 0, nil, encRec(t, map[string]string{"rpo_crossplay": "1"}), nil, nil); st != StatusDone {
		t.Fatalf("CreateWhy crossplay room = (%d, %q), want Done", st, cause)
	}
	if !f.tab.IsCrossplay(sid) {
		t.Fatalf("IsCrossplay before claim = false, want true")
	}
	if _, st, _ := f.tab.Join(xbox, sid); st != StatusDone {
		t.Fatalf("xbox Join = %d, want StatusDone", st)
	}

	// Drop PC host so room becomes host-absent (rooms.Table has no HostLost; Delete invokes evictHost).
	if st, _, _ := f.tab.Delete(pcHost.Number, sid); st != StatusDone {
		t.Fatalf("PC host Delete = %d, want StatusDone", st)
	}
	if !f.tab.IsCrossplay(sid) {
		t.Fatalf("IsCrossplay while hostAbsent = false, want true")
	}

	// Console peer claims the room while attempting to omit/clear rpo_crossplay.
	if _, st, cause := f.tab.ClaimWhy(xbox, "ax", sid, 4, 0, encRec(t, map[string]string{"rpo_crossplay": "0"}), nil); st != StatusDone {
		t.Fatalf("xbox ClaimWhy = (%d, %q), want Done", st, cause)
	}
	if !f.tab.IsCrossplay(sid) {
		t.Fatalf("IsCrossplay after ClaimWhy = false, want true")
	}
	if f.tab.IsCrossplay(sidOf(99)) {
		t.Fatalf("IsCrossplay on unknown sid = true, want false")
	}

	// Another PC in rev1-1 sees the claimed room with rpo_crossplay="1" and can join.
	got := f.tab.SearchFor(pcOther.Number, pcOther.Build, pcOther.CrossplayGroup, pcOther.Console, 25, nil)
	if len(got) != 1 || got[0].Sid != sid || decRec(t, got[0].Record)["rpo_crossplay"] != "1" {
		t.Fatalf("pcOther SearchFor after claim = %+v, want room %x with rpo_crossplay=1", got, sid)
	}
	if _, st, _ := f.tab.Join(pcOther, sid); st != StatusDone {
		t.Fatalf("pcOther Join after claim = %d, want StatusDone", st)
	}

	// Non-crossplay PC build cannot see or join the claimed crossplay room.
	if got := f.tab.SearchFor(pcNonCrossplay.Number, pcNonCrossplay.Build, pcNonCrossplay.CrossplayGroup, pcNonCrossplay.Console, 25, nil); len(got) != 0 {
		t.Fatalf("pcNonCrossplay SearchFor after claim = %+v, want 0 rooms", got)
	}
	if _, st, _ := f.tab.Join(pcNonCrossplay, sid); st != StatusRefused {
		t.Fatalf("pcNonCrossplay Join after claim = %d, want StatusRefused", st)
	}
}

func TestCrossplayStripsMaxPingAndAllowsConsoleJoin(t *testing.T) {
	f := newFixture(t, Config{Cap: 4})
	pcHost := memCP(1, "pc-054", "rev1-1", false)
	pcOther := memCP(2, "pc-054", "rev1-1", false)
	xbox := memCP(3, "360-rev1-1", "rev1-1", true)

	// PC host creates a crossplay room while passing rpo_max_ping="100" (e.g. saved preference or older client).
	// Server strips rpo_max_ping on crossplay rooms and never blocks console joiners with StatusProbeRequired.
	sidCp := sidOf(40)
	if _, st, cause := f.tab.CreateWhy(pcHost, "a1", sidCp, 4, 0, nil,
		encRec(t, map[string]string{"rpo_crossplay": "1", "rpo_max_ping": "100"}), nil, nil); st != StatusDone {
		t.Fatalf("CreateWhy crossplay with rpo_max_ping=100 = (%d, %q), want Done", st, cause)
	}
	got := f.tab.SearchFor(xbox.Number, xbox.Build, xbox.CrossplayGroup, xbox.Console, 25, nil)
	if len(got) != 1 {
		t.Fatalf("xbox SearchFor crossplay room = %d, want 1", len(got))
	}
	rec := decRec(t, got[0].Record)
	if rec["rpo_crossplay"] != "1" {
		t.Fatalf("crossplay room record rpo_crossplay = %q, want 1", rec["rpo_crossplay"])
	}
	if _, hasPing := rec["rpo_max_ping"]; hasPing {
		t.Fatalf("crossplay room record unexpectedly kept rpo_max_ping=%q", rec["rpo_max_ping"])
	}
	if maxPing, _, bypass, pst := f.tab.ProbeTarget(sidCp, xbox.Number); pst != StatusDone || !bypass || maxPing != 0 {
		t.Fatalf("ProbeTarget crossplay = (max=%d, bypass=%v, st=%d), want (0, true, 0)", maxPing, bypass, pst)
	}
	if _, st, _ := f.tab.JoinBypass(xbox, sidCp); st != StatusDone {
		t.Fatalf("xbox JoinBypass crossplay room = %d, want StatusDone (0)", st)
	}

	// Host migration claim passing rpo_max_ping="100" still strips it on crossplay rooms.
	if st, _, _ := f.tab.Delete(pcHost.Number, sidCp); st != StatusDone {
		t.Fatalf("pcHost Delete = %d, want StatusDone", st)
	}
	if _, st, cause := f.tab.ClaimWhy(xbox, "ax", sidCp, 4, 0,
		encRec(t, map[string]string{"rpo_crossplay": "1", "rpo_max_ping": "100"}), nil); st != StatusDone {
		t.Fatalf("xbox ClaimWhy = (%d, %q), want Done", st, cause)
	}
	gotClaimed := f.tab.SearchFor(pcOther.Number, pcOther.Build, pcOther.CrossplayGroup, pcOther.Console, 25, nil)
	if len(gotClaimed) != 1 {
		t.Fatalf("pcOther SearchFor claimed crossplay = %d, want 1", len(gotClaimed))
	}
	if _, hasPing := decRec(t, gotClaimed[0].Record)["rpo_max_ping"]; hasPing {
		t.Fatalf("claimed crossplay room kept rpo_max_ping: %+v", decRec(t, gotClaimed[0].Record))
	}

	// Normal PC<->PC room with rpo_max_ping="100" STILL enforces StatusProbeRequired (12).
	sidNormal := sidOf(41)
	pcHost2 := memCP(4, "pc-054", "rev1-1", false)
	if _, st, cause := f.tab.CreateWhy(pcHost2, "a4", sidNormal, 4, 0, nil,
		encRec(t, map[string]string{"rpo_max_ping": "100"}), nil, nil); st != StatusDone {
		t.Fatalf("CreateWhy normal PC room with max_ping=100 = (%d, %q), want Done", st, cause)
	}
	if _, st, _ := f.tab.JoinBypass(pcOther, sidNormal); st != StatusProbeRequired {
		t.Fatalf("PC JoinBypass normal capped room = %d, want StatusProbeRequired (12)", st)
	}
	// Even if a room had maxPingMs > 0 in memory, JoinBypass never refuses a console member with StatusProbeRequired.
	f.tab.mu.Lock()
	f.tab.bySid[sidCp].maxPingMs = 100
	f.tab.mu.Unlock()
	xbox2 := memCP(5, "360-rev1-1", "rev1-1", true)
	if _, st, _ := f.tab.JoinBypass(xbox2, sidCp); st != StatusDone {
		t.Fatalf("xbox2 JoinBypass with forced maxPingMs=100 = %d, want StatusDone (0)", st)
	}
}
