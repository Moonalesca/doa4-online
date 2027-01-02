package reqside

import (
	"bytes"
	"crypto/ed25519"
	"encoding/json"
	"os"
	"path/filepath"
	"testing"

	"d4ro/internal/matches"
	"d4ro/internal/rooms"
	"d4ro/internal/store"
	"d4ro/internal/wire"
)

func TestCrossplayEndToEndRoomsMembersProbeAndFriends(t *testing.T) {
	const (
		pcBuild   = "0.4.54"
		xboxBuild = "360-rev1-1"
		cpGroup   = "rev1-1"
	)
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
		c.Handshake.Builds = []Build{
			{Id: pcBuild, CrossplayGroup: cpGroup},
			{Id: xboxBuild, CrossplayGroup: cpGroup, Console: true},
			{Id: "pc-nogroup"},
		}
	})

	pcA := se.signIn("PCALPHA", 11, signOpt{build: pcBuild})
	xbox := se.signIn("XBOXONE", 12, signOpt{build: xboxBuild})
	pcNoGrp := se.signIn("PCNOGRP", 13, signOpt{build: "pc-nogroup"})

	// Sync friends between PC and Xbox.
	syncFriends(t, pcA)
	syncFriends(t, xbox)
	makeFriendsSynced(t, pcA, xbox)

	// 1. PC creates a normal (non-crossplay) room: invisible to Xbox, FriendFlagSameBuild NOT set, ROOM_LOOKUP returns WrongBuild, ROOM_PROBE_REQ refused.
	sidNormal := [8]byte{'N', 'O', 'R', 'M', 0, 0, 0, 1}
	recNormal, _ := wire.EncodeRecord(map[string]string{"mode": "single"})
	seq := pcA.send(wire.TypeRoomCreate, wire.RoomCreate{Sid: sidNormal, PublicSlots: 4, Record: recNormal}.Marshal())
	_ = pcA.expect(wire.TypeMembers)
	rc, err := wire.UnmarshalRoomCreated(pcA.expect(wire.TypeRoomCreated).Body)
	if err != nil || rc.Req != seq || rc.Status != rooms.StatusDone {
		t.Fatalf("normal RoomCreate = (%+v, %v)", rc, err)
	}
	pe := readPresencePush(t, xbox)
	if pe.Flags&wire.FriendFlagInRoom == 0 {
		t.Fatalf("expected Xbox to see PC in room, got flags=0x%x", pe.Flags)
	}
	if pe.Flags&wire.FriendFlagSameBuild != 0 {
		t.Fatalf("normal PC room should NOT set FriendFlagSameBuild for Xbox, got flags=0x%x", pe.Flags)
	}

	sSeq := xbox.send(wire.TypeRoomSearch, wire.RoomSearch{Max: 25}.Marshal())
	rl, err := wire.UnmarshalRoomList(xbox.expect(wire.TypeRoomList).Body)
	if err != nil || rl.Req != sSeq || len(rl.Rooms) != 0 {
		t.Fatalf("Xbox search on normal PC room = (%+v, %v), want 0 rooms", rl, err)
	}

	lSeq := xbox.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sidNormal}.Marshal())
	lr, err := wire.UnmarshalRoomLookupResult(xbox.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lr.Req != lSeq || lr.Status != wire.RoomLookupStatusWrongBuild {
		t.Fatalf("Xbox lookup on normal PC room = (%+v, %v), want WrongBuild", lr, err)
	}

	pSeq := xbox.send(wire.TypeRoomProbeReq, wire.RoomProbeReq{Sid: sidNormal}.Marshal())
	pg, err := wire.UnmarshalRoomProbeGrant(xbox.expect(wire.TypeRoomProbeGrant).Body)
	if err != nil || pg.Req != pSeq || pg.Status != rooms.StatusRefused {
		t.Fatalf("Xbox probe on normal PC room = (%+v, %v), want StatusRefused", pg, err)
	}

	// Delete normal room.
	dSeq := pcA.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sidNormal}.Marshal())
	if st := ack(t, pcA.next(), dSeq); st != StatusOk {
		t.Fatalf("delete normal room ack=%d", st)
	}
	_ = readPresencePush(t, xbox)

	// 2. Xbox creates a crossplay room (omitting rpo_crossplay -> server forces rpo_crossplay="1").
	sidCP := [8]byte{'X', 'P', 'L', 'A', 'Y', 0, 0, 1}
	cSeq := xbox.send(wire.TypeRoomCreate, wire.RoomCreate{Sid: sidCP, PublicSlots: 2, Record: recNormal}.Marshal())
	mHost, err := wire.UnmarshalMembers(xbox.expect(wire.TypeMembers).Body)
	if err != nil || len(mHost.Members) != 1 || mHost.Members[0].Flags&wire.MemberFlagConsole == 0 || mHost.Members[0].Flags&wire.MemberFlagHost == 0 {
		t.Fatalf("Xbox host MEMBERS = (%+v, %v), want Host|Console", mHost, err)
	}
	rc2, err := wire.UnmarshalRoomCreated(xbox.expect(wire.TypeRoomCreated).Body)
	if err != nil || rc2.Req != cSeq || rc2.Status != rooms.StatusDone {
		t.Fatalf("Xbox RoomCreate = (%+v, %v)", rc2, err)
	}

	// PC friend gets presence push with FriendFlagSameBuild SET!
	pe2 := readPresencePush(t, pcA)
	if pe2.Flags&wire.FriendFlagSameBuild == 0 || pe2.Sid != sidCP {
		t.Fatalf("PC presence push for Xbox crossplay room = %+v, want FriendFlagSameBuild", pe2)
	}

	// pcNoGrp cannot see Xbox room; pcA sees it with rpo_crossplay="1".
	snSeq := pcNoGrp.send(wire.TypeRoomSearch, wire.RoomSearch{Max: 25}.Marshal())
	rln, _ := wire.UnmarshalRoomList(pcNoGrp.expect(wire.TypeRoomList).Body)
	if rln.Req != snSeq || len(rln.Rooms) != 0 {
		t.Fatalf("pcNoGrp saw crossplay room: %+v", rln)
	}

	spSeq := pcA.send(wire.TypeRoomSearch, wire.RoomSearch{Max: 25}.Marshal())
	rlp, err := wire.UnmarshalRoomList(pcA.expect(wire.TypeRoomList).Body)
	if err != nil || rlp.Req != spSeq || len(rlp.Rooms) != 1 {
		t.Fatalf("pcA search = (%+v, %v), want 1 crossplay room", rlp, err)
	}
	recMap, err := wire.DecodeRecord(rlp.Rooms[0].Record)
	if err != nil || recMap["rpo_crossplay"] != "1" {
		t.Fatalf("crossplay room record = (%+v, %v), want rpo_crossplay=1", recMap, err)
	}

	// pcA probes (passes via LookupFor!) and joins Xbox room.
	ppSeq := pcA.send(wire.TypeRoomProbeReq, wire.RoomProbeReq{Sid: sidCP}.Marshal())
	ppg, err := wire.UnmarshalRoomProbeGrant(pcA.expect(wire.TypeRoomProbeGrant).Body)
	if err != nil || ppg.Req != ppSeq || ppg.Status != rooms.StatusDone {
		t.Fatalf("pcA probe on Xbox crossplay room = (%+v, %v), want StatusDone", ppg, err)
	}

	jSeq := pcA.send(wire.TypeRoomJoin, wire.RoomJoin{Sid: sidCP}.Marshal())
	var gotMembers wire.Members
	for i := 0; i < 2; i++ {
		f := pcA.next()
		switch f.Type {
		case wire.TypeMembers:
			gotMembers, err = wire.UnmarshalMembers(f.Body)
			if err != nil {
				t.Fatalf("UnmarshalMembers: %v", err)
			}
		case wire.TypeRoomJoined:
			rj, err := wire.UnmarshalRoomJoined(f.Body)
			if err != nil || rj.Req != jSeq || rj.Status != rooms.StatusDone {
				t.Fatalf("pcA RoomJoined = (%+v, %v)", rj, err)
			}
		default:
			t.Fatalf("unexpected frame type %d during join", f.Type)
		}
	}
	if len(gotMembers.Members) != 2 {
		t.Fatalf("expected 2 members, got %+v", gotMembers.Members)
	}
	// Member 0 is Xbox host (Console flag set), Member 1 is PC joiner (Console flag clear).
	if gotMembers.Members[0].Number != xbox.w.Number || gotMembers.Members[0].Flags&wire.MemberFlagConsole == 0 {
		t.Fatalf("member 0 = %+v, want Xbox with MemberFlagConsole", gotMembers.Members[0])
	}
	if gotMembers.Members[1].Number != pcA.w.Number || gotMembers.Members[1].Flags&wire.MemberFlagConsole != 0 {
		t.Fatalf("member 1 = %+v, want PC without MemberFlagConsole", gotMembers.Members[1])
	}
}

func TestConfigRejectsConsoleWithoutCrossplayGroup(t *testing.T) {
	e := newEnv(t)
	e.cfg.Builds = []Build{{Id: "360-bad", Console: true}}
	if err := e.cfg.Check(); err == nil {
		t.Fatalf("expected Config.Check to reject Console=true with empty CrossplayGroup")
	}
}

func TestCrossplayUnrankedZackCashSettlementAndNoRoomBonus(t *testing.T) {
	const (
		pcBuild   = "0.4.54"
		xboxBuild = "360-rev1-1"
		cpGroup   = "rev1-1"
	)

	// Pre-seed the Xbox 360 console player without an economy block (Economy == nil).
	xboxSeed := bytes.Repeat([]byte{0x36}, 32)
	xboxKey := ed25519.NewKeyFromSeed(xboxSeed)
	var xboxPub [32]byte
	copy(xboxPub[:], xboxKey.Public().(ed25519.PublicKey))

	clk := newFakeClock()
	dir := t.TempDir()
	preSt, err := store.Open(dir, clk.Now)
	if err != nil {
		t.Fatal(err)
	}
	if _, err := preSt.SignIn(xboxPub, "XBOXONE"); err != nil {
		t.Fatal(err)
	}
	if err := preSt.Close(); err != nil {
		t.Fatal(err)
	}
	pPath := filepath.Join(dir, "players.json")
	raw, err := os.ReadFile(pPath)
	if err != nil {
		t.Fatal(err)
	}
	var doc map[string]any
	if err := json.Unmarshal(raw, &doc); err != nil {
		t.Fatal(err)
	}
	playersMap := doc["players"].(map[string]any)
	for _, entry := range playersMap {
		delete(entry.(map[string]any), "economy")
	}
	stripped, err := json.Marshal(doc)
	if err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(pPath, stripped, 0o600); err != nil {
		t.Fatal(err)
	}
	customSt, err := store.Open(dir, clk.Now)
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { customSt.Close() })

	se := newServeEnv(t, func(c *ServeConfig) {
		c.Store = customSt
		c.Rooms.Cap = 4
		c.Handshake.Builds = []Build{
			{Id: pcBuild, CrossplayGroup: cpGroup},
			{Id: xboxBuild, CrossplayGroup: cpGroup, Console: true},
		}
	})
	se.st = customSt

	pcA := se.signIn("PCALPHA", 11, signOpt{build: pcBuild})
	pcB := se.signIn("PCBETA", 12, signOpt{build: pcBuild})
	xbox := se.signIn("XBOXONE", 13, signOpt{build: xboxBuild, player: xboxKey})

	xboxInit, err := customSt.InspectPlayer(xbox.w.Number)
	if err != nil || xboxInit.HasEconomy {
		t.Fatalf("console InspectPlayer = (%+v, %v), want HasEconomy=false", xboxInit, err)
	}

	// Give pcA a non-zero GP change and win streak (10100 GP, streak=1) via a normal ranked PC<->PC match.
	sidRanked := [8]byte{'R', 'A', 'N', 'K', 0, 0, 0, 1}
	pcA.create(sidRanked)
	if rj := pcB.join(sidRanked); rj.Status != 0 {
		t.Fatalf("pcB join ranked: %+v", rj)
	}
	members(t, pcA.next())
	msR := wire.MatchStart{Sid: sidRanked, MatchSeq: 1, Track: 1, Mode: matches.ModeSingle, Rounds: 2, TeamA: []uint64{pcA.w.Xuid}, TeamB: []uint64{pcB.w.Xuid}}
	seq := pcA.send(wire.TypeMatchStart, msR.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA ranked start status=%d", st)
	}
	seq = pcB.send(wire.TypeMatchStart, msR.Marshal())
	if st := ack(t, pcB.next(), seq); st != StatusOk {
		t.Fatalf("pcB ranked start status=%d", st)
	}
	seq = pcA.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidRanked, MatchSeq: 1, Outcome: wire.MatchOutcomeTeamAWin}.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA ranked result status=%d", st)
	}
	seq = pcB.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidRanked, MatchSeq: 1, Outcome: wire.MatchOutcomeTeamAWin}.Marshal())
	if st := ack(t, pcB.next(), seq); st != StatusOk {
		t.Fatalf("pcB ranked result status=%d", st)
	}
	if _, err := wire.UnmarshalMatchSettled(pcA.expect(wire.TypeMatchSettled).Body); err != nil {
		t.Fatal(err)
	}
	if _, err := wire.UnmarshalMatchSettled(pcB.expect(wire.TypeMatchSettled).Body); err != nil {
		t.Fatal(err)
	}
	seq = pcB.send(wire.TypeRoomLeave, wire.RoomLeave{Sid: sidRanked}.Marshal())
	if st := ack(t, pcB.next(), seq); st != StatusOk {
		t.Fatalf("pcB leave ranked status=%d", st)
	}
	members(t, pcA.next())
	seq = pcA.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sidRanked}.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA delete ranked status=%d", st)
	}

	pcPre, err := customSt.InspectPlayer(pcA.w.Number)
	if err != nil || !pcPre.HasEconomy || pcPre.Gp0f != 10100 || pcPre.WinStreak0f != 1 {
		t.Fatalf("pcA pre-crossplay = (%+v, %v), want HasEconomy=true Gp0f=10100 WinStreak0f=1", pcPre, err)
	}

	// Create crossplay room hosted by PC; Xbox joins.
	sidCP := [8]byte{'X', 'P', 'C', 'A', 'S', 'H', 0, 1}
	recCP, _ := wire.EncodeRecord(map[string]string{"rpo_crossplay": "1"})
	seq = pcA.send(wire.TypeRoomCreate, wire.RoomCreate{Sid: sidCP, PublicSlots: 4, Record: recCP}.Marshal())
	_ = pcA.expect(wire.TypeMembers)
	rc, err := wire.UnmarshalRoomCreated(pcA.expect(wire.TypeRoomCreated).Body)
	if err != nil || rc.Req != seq || rc.Status != rooms.StatusDone {
		t.Fatalf("pcA crossplay create = (%+v, %v)", rc, err)
	}
	if rj := xbox.join(sidCP); rj.Status != 0 {
		t.Fatalf("xbox join crossplay: %+v", rj)
	}
	members(t, pcA.next())

	// Case 1: PC wins (ModeTournament, 2 rounds). winDelta for pcA (10100 vs 10000, streak 1) = 110.
	ms1 := wire.MatchStart{
		Sid: sidCP, MatchSeq: 1, Track: 1, Mode: matches.ModeTournament, Rounds: 2,
		TeamA: []uint64{pcA.w.Xuid}, TeamB: []uint64{xbox.w.Xuid},
	}
	seq = pcA.send(wire.TypeMatchStart, ms1.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA crossplay start 1 status=%d", st)
	}
	seq = xbox.send(wire.TypeMatchStart, ms1.Marshal())
	if st := ack(t, xbox.next(), seq); st != StatusOk {
		t.Fatalf("xbox crossplay start 1 status=%d", st)
	}
	seq = pcA.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidCP, MatchSeq: 1, Outcome: wire.MatchOutcomeTeamAWin}.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA crossplay result 1 status=%d", st)
	}
	seq = xbox.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidCP, MatchSeq: 1, Outcome: wire.MatchOutcomeTeamAWin}.Marshal())
	if st := ack(t, xbox.next(), seq); st != StatusOk {
		t.Fatalf("xbox crossplay result 1 status=%d", st)
	}
	pcWin, err := wire.UnmarshalMatchSettled(pcA.expect(wire.TypeMatchSettled).Body)
	if err != nil || pcWin.Status != wire.MatchStatusSettled || pcWin.GpDelta != 0 || pcWin.NewGp != 10100 || pcWin.CashDelta != 110 || pcWin.NewCash != pcPre.ZackCash+110 {
		t.Fatalf("pcA win MATCH_SETTLED = (%+v, %v), want GpDelta=0 NewGp=10100 CashDelta=110", pcWin, err)
	}
	xbLoss, err := wire.UnmarshalMatchSettled(xbox.expect(wire.TypeMatchSettled).Body)
	if err != nil || xbLoss.Status != wire.MatchStatusSettled || xbLoss.GpDelta != 0 || xbLoss.CashDelta != 0 || xbLoss.NewCash != 0 {
		t.Fatalf("xbox loss MATCH_SETTLED = (%+v, %v), want GpDelta=0 CashDelta=0", xbLoss, err)
	}

	// Case 2: Xbox wins (PC loses). Half loss cash for pcA = 110 / 2 = 55.
	ms2 := wire.MatchStart{
		Sid: sidCP, MatchSeq: 2, Track: 1, Mode: matches.ModeSingle, Rounds: 2,
		TeamA: []uint64{pcA.w.Xuid}, TeamB: []uint64{xbox.w.Xuid},
	}
	seq = pcA.send(wire.TypeMatchStart, ms2.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA crossplay start 2 status=%d", st)
	}
	seq = xbox.send(wire.TypeMatchStart, ms2.Marshal())
	if st := ack(t, xbox.next(), seq); st != StatusOk {
		t.Fatalf("xbox crossplay start 2 status=%d", st)
	}
	seq = pcA.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidCP, MatchSeq: 2, Outcome: wire.MatchOutcomeTeamBWin}.Marshal())
	if st := ack(t, pcA.next(), seq); st != StatusOk {
		t.Fatalf("pcA crossplay result 2 status=%d", st)
	}
	seq = xbox.send(wire.TypeMatchResult, wire.MatchResult{Sid: sidCP, MatchSeq: 2, Outcome: wire.MatchOutcomeTeamBWin}.Marshal())
	if st := ack(t, xbox.next(), seq); st != StatusOk {
		t.Fatalf("xbox crossplay result 2 status=%d", st)
	}
	pcLoss, err := wire.UnmarshalMatchSettled(pcA.expect(wire.TypeMatchSettled).Body)
	if err != nil || pcLoss.Status != wire.MatchStatusSettled || pcLoss.GpDelta != 0 || pcLoss.NewGp != 10100 || pcLoss.CashDelta != 55 || pcLoss.NewCash != pcPre.ZackCash+165 {
		t.Fatalf("pcA loss MATCH_SETTLED = (%+v, %v), want GpDelta=0 NewGp=10100 CashDelta=55", pcLoss, err)
	}
	xbWin, err := wire.UnmarshalMatchSettled(xbox.expect(wire.TypeMatchSettled).Body)
	if err != nil || xbWin.Status != wire.MatchStatusSettled || xbWin.GpDelta != 0 || xbWin.CashDelta != 0 || xbWin.NewCash != 0 {
		t.Fatalf("xbox win MATCH_SETTLED = (%+v, %v), want GpDelta=0 CashDelta=0", xbWin, err)
	}

	// Verify PC GP and win streak unchanged in store, cash increased by 110 + 55, console still has Economy == nil, zero settle errors.
	pcPost, err := customSt.InspectPlayer(pcA.w.Number)
	if err != nil || pcPost.Gp0f != 10100 || pcPost.WinStreak0f != 1 || pcPost.ZackCash != pcPre.ZackCash+165 {
		t.Fatalf("pcA post-crossplay = (%+v, %v), want Gp0f=10100 WinStreak0f=1 ZackCash=%d", pcPost, err, pcPre.ZackCash+165)
	}
	xboxPost, err := customSt.InspectPlayer(xbox.w.Number)
	if err != nil || xboxPost.HasEconomy {
		t.Fatalf("xbox post-crossplay = (%+v, %v), want HasEconomy=false", xboxPost, err)
	}
	if se.log.counts["match_settle_errors"] != 0 {
		t.Fatalf("match_settle_errors = %d, want 0", se.log.counts["match_settle_errors"])
	}

	// Room bonus claim on crossplay room must return StatusInvalid.
	bSeq := pcA.send(wire.TypeRoomBonusClaim, wire.RoomBonusClaim{Sid: sidCP, Track: 1, Mode: matches.ModeTournament, Rounds: 2}.Marshal())
	if st := ack(t, pcA.next(), bSeq); st != StatusInvalid {
		t.Fatalf("TypeRoomBonusClaim on crossplay room = %d, want StatusInvalid (%d)", st, StatusInvalid)
	}
	if se.log.counts["room_bonus_refused"] != 1 {
		t.Fatalf("room_bonus_refused = %d, want 1", se.log.counts["room_bonus_refused"])
	}
}
