package reqside

import (
	"testing"
	"time"

	"d4ro/internal/rooms"
	"d4ro/internal/wire"
)

func syncFriends(t *testing.T, c *sclient) wire.FriendsState {
	t.Helper()
	seq := c.send(wire.TypeFriendsSync, wire.FriendsSync{}.Marshal())
	f := c.expect(wire.TypeFriendsState)
	st, err := wire.UnmarshalFriendsState(f.Body)
	if err != nil || st.Req != seq {
		t.Fatalf("FRIENDS_STATE %+v %v, want req %d", st, err, seq)
	}
	return st
}

func sendFriendAction(t *testing.T, c *sclient, act wire.FriendAction) wire.FriendActionResult {
	t.Helper()
	seq := c.send(wire.TypeFriendAction, act.Marshal())
	f := c.expect(wire.TypeFriendActionResult)
	res, err := wire.UnmarshalFriendActionResult(f.Body)
	if err != nil || res.Req != seq {
		t.Fatalf("FRIEND_ACTION_RESULT %+v %v, want req %d", res, err, seq)
	}
	return res
}

func setPresence(t *testing.T, c *sclient, activity, privacyFlags uint8) {
	t.Helper()
	seq := c.send(wire.TypePresenceSet, wire.PresenceSet{Activity: activity, PrivacyFlags: privacyFlags}.Marshal())
	if st := ack(t, c.next(), seq); st != StatusOk {
		t.Fatalf("PRESENCE_SET status %d, want %d", st, StatusOk)
	}
}

func readPresencePush(t *testing.T, c *sclient) wire.FriendEntry {
	t.Helper()
	f := c.expect(wire.TypeFriendPresencePush)
	p, err := wire.UnmarshalFriendPresencePush(f.Body)
	if err != nil {
		t.Fatalf("UnmarshalFriendPresencePush: %v", err)
	}
	return p.Entry
}

func readEventPush(t *testing.T, c *sclient) wire.FriendEventPush {
	t.Helper()
	f := c.expect(wire.TypeFriendEventPush)
	p, err := wire.UnmarshalFriendEventPush(f.Body)
	if err != nil {
		t.Fatalf("UnmarshalFriendEventPush: %v", err)
	}
	return p
}

func readInvitePush(t *testing.T, c *sclient) wire.FriendInviteEntry {
	t.Helper()
	f := c.expect(wire.TypeFriendInvitePush)
	p, err := wire.UnmarshalFriendInvitePush(f.Body)
	if err != nil {
		t.Fatalf("UnmarshalFriendInvitePush: %v", err)
	}
	return p.Invite
}

func makeFriendsSynced(t *testing.T, a, b *sclient) {
	t.Helper()
	res := sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: b.w.Number})
	if res.Status != wire.FriendActionStatusOk {
		t.Fatalf("ReqByNum status %d, want Ok", res.Status)
	}
	ev := readEventPush(t, b)
	if ev.Event != wire.FriendEventReqReceived || ev.Number != a.w.Number {
		t.Fatalf("ReqReceived event = %+v", ev)
	}
	res = sendFriendAction(t, b, wire.FriendAction{Op: wire.FriendActionAccept, TargetNumber: a.w.Number})
	if res.Status != wire.FriendActionStatusOk {
		t.Fatalf("Accept status %d, want Ok", res.Status)
	}
	// B gets A's presence push after FriendActionResult.
	_ = readPresencePush(t, b)
	// A gets ReqAccepted event push then B's presence push.
	ev = readEventPush(t, a)
	if ev.Event != wire.FriendEventReqAccepted || ev.Number != b.w.Number {
		t.Fatalf("ReqAccepted event = %+v", ev)
	}
	_ = readPresencePush(t, a)
}

func waitEnded(t *testing.T, se *senv, num uint32) {
	t.Helper()
	deadline := time.After(5 * time.Second)
	for {
		select {
		case n := <-se.ended:
			if n == num {
				return
			}
		case <-deadline:
			t.Fatalf("player %d ended not observed within 5 s", num)
		}
	}
}

// Review Focus #2: An Appear-Offline player NEVER leaks online=true on sign-in,
// reconnect, activity update, room creation, or disconnect.
func TestAppearOfflineSuppressesSigninAndReconnectPush(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
	})
	a := se.signIn("ALPHA", 1, signOpt{})
	b := se.signIn("BRAVO", 2, signOpt{})
	syncFriends(t, a)
	syncFriends(t, b)
	makeFriendsSynced(t, a, b)

	// B enables AppearOffline (persisted). A receives ONE offline push.
	setPresence(t, b, 1, wire.PrivacyPersistOptions|wire.PrivacyAppearOffline)
	pe := readPresencePush(t, a)
	if pe.Number != b.w.Number || pe.Flags != 0 || pe.Activity != 0 || pe.Sid != [8]byte{} {
		t.Fatalf("appear-offline toggle push = %+v, want offline flags=0", pe)
	}

	// B updates activity while still appear-offline -> A gets NO push.
	setPresence(t, b, 3, 0)
	a.sentinel("no push on activity change while appear-offline")

	// B creates a room while appear-offline -> A gets NO push.
	sid := [8]byte{'H', 'I', 'D', 'E', 1, 2, 3, 4}
	b.create(sid)
	a.sentinel("no push on room create while appear-offline")
	seq := b.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sid}.Marshal())
	if st := ack(t, b.next(), seq); st != StatusOk {
		t.Fatalf("ROOM_DELETE status %d", st)
	}
	a.sentinel("no push on room delete while appear-offline")

	// B disconnects -> A gets NO push (already appear-offline).
	bKey := b.player
	bNum := b.w.Number
	b.conn.Close()
	waitEnded(t, se, bNum)
	a.sentinel("no push on disconnect while appear-offline")

	// B reconnects with same key -> register reads store.Privacy BEFORE any online push.
	// A MUST receive ZERO presence pushes!
	b2 := se.signIn("BRAVO", 2, signOpt{player: bKey})
	a.sentinel("no push on reconnect while appear-offline")

	// FRIENDS_SYNC on A sees B as offline (Flags == 0).
	stA := syncFriends(t, a)
	if len(stA.Friends) != 1 || stA.Friends[0].Number != bNum || stA.Friends[0].Flags != 0 {
		t.Fatalf("A FRIENDS_STATE while B appear-offline = %+v, want offline", stA.Friends)
	}

	// FRIENDS_SYNC on B2 reports persisted PrivacyAppearOffline flag.
	stB := syncFriends(t, b2)
	if stB.PrivacyFlags&wire.PrivacyAppearOffline == 0 {
		t.Fatalf("B2 FRIENDS_STATE privacy_flags = %#02x, want PrivacyAppearOffline set", stB.PrivacyFlags)
	}

	// B2 disables AppearOffline -> NOW A receives online push with B2's activity!
	setPresence(t, b2, 2, wire.PrivacyPersistOptions)
	pe2 := readPresencePush(t, a)
	if pe2.Number != bNum || pe2.Flags&wire.FriendFlagOnline == 0 || pe2.Activity != 2 {
		t.Fatalf("appear-offline disabled push = %+v, want online activity=2", pe2)
	}
}

// Review Focus #5: Legacy clients that never send FRIENDS_SYNC (80) MUST NOT
// receive any unsolicited friend/presence/invite pushes (91..93).
func TestLegacyClientReceivesNoFriendPushes(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
	})
	legacy := se.signIn("LEGACY", 10, signOpt{})
	modern := se.signIn("MODERN", 11, signOpt{})
	syncFriends(t, modern)

	// Modern sends friend request to Legacy -> Legacy gets NO TypeFriendEventPush (92).
	res := sendFriendAction(t, modern, wire.FriendAction{Op: wire.FriendActionReqByName, TargetName: "LEGACY"})
	if res.Status != wire.FriendActionStatusOk {
		t.Fatalf("ReqByName status %d", res.Status)
	}
	legacy.sentinel("no FriendEventPush(ReqReceived) to legacy client")

	// Accept friendship directly in store so Legacy still never sends FRIENDS_SYNC.
	out, err := se.st.AcceptFriendRequest(legacy.w.Number, modern.w.Number)
	if err != nil || out.Status != wire.FriendActionStatusOk {
		t.Fatalf("store AcceptFriendRequest = (%+v, %v)", out, err)
	}

	// Modern changes activity -> Legacy gets NO TypeFriendPresencePush (91).
	setPresence(t, modern, 2, 0)
	legacy.sentinel("no FriendPresencePush on activity change to legacy client")

	// Modern creates room, starts match, invites Legacy -> Legacy gets NO 91 or 93!
	sid := [8]byte{'L', 'E', 'G', '1', 0, 0, 0, 1}
	modern.create(sid)
	legacy.sentinel("no FriendPresencePush on room create to legacy client")

	invSeq := modern.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: legacy.w.Number}.Marshal())
	invRes, err := wire.UnmarshalFriendInviteResult(modern.expect(wire.TypeFriendInviteResult).Body)
	if err != nil || invRes.Req != invSeq || invRes.Status != wire.FriendInviteStatusOk || invRes.SentCount != 1 {
		t.Fatalf("FRIEND_INVITE_RESULT = (%+v, %v)", invRes, err)
	}
	legacy.sentinel("no FriendInvitePush/FriendPresencePush to legacy client")

	// Modern starts & ends match, deletes room -> Legacy gets NO pushes.
	seq := modern.send(wire.TypeRoomStart, wire.RoomStart{Sid: sid}.Marshal())
	if st := ack(t, modern.next(), seq); st != StatusOk {
		t.Fatalf("ROOM_START status %d", st)
	}
	seq = modern.send(wire.TypeRoomEnd, wire.RoomEnd{Sid: sid}.Marshal())
	if st := ack(t, modern.next(), seq); st != StatusOk {
		t.Fatalf("ROOM_END status %d", st)
	}
	seq = modern.send(wire.TypeRoomDelete, wire.RoomDelete{Sid: sid}.Marshal())
	if st := ack(t, modern.next(), seq); st != StatusOk {
		t.Fatalf("ROOM_DELETE status %d", st)
	}
	legacy.sentinel("no pushes on room lifecycle to legacy client")

	// Modern disconnects and reconnects -> Legacy gets NO pushes.
	modKey := modern.player
	modNum := modern.w.Number
	modern.conn.Close()
	waitEnded(t, se, modNum)
	legacy.sentinel("no push on disconnect to legacy client")

	modern2 := se.signIn("MODERN", 11, signOpt{player: modKey})
	legacy.sentinel("no push on reconnect to legacy client")

	// Modern removes Legacy -> Legacy gets NO TypeFriendEventPush (92).
	res = sendFriendAction(t, modern2, wire.FriendAction{Op: wire.FriendActionRemove, TargetNumber: legacy.w.Number})
	if res.Status != wire.FriendActionStatusOk {
		t.Fatalf("Remove status %d", res.Status)
	}
	legacy.sentinel("no FriendEventPush(Removed) to legacy client")
}

// Review Focus #3: Gamertag rename at sign-in immediately pushes FRIEND_PRESENCE_PUSH
// with the player's new Name to online synced friends (both normal and appear-offline).
func TestRenamePushesNewNameToOnlineFriends(t *testing.T) {
	se := newServeEnv(t, nil)
	a := se.signIn("WATCHER", 20, signOpt{})
	b := se.signIn("OLDNAME", 21, signOpt{})
	syncFriends(t, a)
	syncFriends(t, b)
	makeFriendsSynced(t, a, b)

	bKey := b.player
	bNum := b.w.Number

	// 1. Disconnect then reconnect with a new gamertag.
	b.conn.Close()
	waitEnded(t, se, bNum)
	off := readPresencePush(t, a)
	if off.Number != bNum || off.Flags != 0 || off.Name != "OLDNAME" {
		t.Fatalf("offline push = %+v, want OLDNAME offline", off)
	}

	b2 := se.signIn("NEWNAME", 21, signOpt{player: bKey})
	on := readPresencePush(t, a)
	if on.Number != bNum || on.Name != "NEWNAME" || on.Flags&wire.FriendFlagOnline == 0 {
		t.Fatalf("rename reconnect push = %+v, want NEWNAME online", on)
	}

	// 2. Session replacement while still online with another new gamertag.
	b3 := se.signIn("NEWERNAME", 21, signOpt{player: bKey})
	_ = b2
	on2 := readPresencePush(t, a)
	if on2.Number != bNum || on2.Name != "NEWERNAME" || on2.Flags&wire.FriendFlagOnline == 0 {
		t.Fatalf("rename replace push = %+v, want NEWERNAME online", on2)
	}

	// 3. Rename while AppearOffline == true pushes new name with Flags == 0 (never leaks online).
	setPresence(t, b3, 0, wire.PrivacyPersistOptions|wire.PrivacyAppearOffline)
	off2 := readPresencePush(t, a)
	if off2.Number != bNum || off2.Flags != 0 {
		t.Fatalf("appear-offline push = %+v", off2)
	}
	b3.conn.Close()
	waitEnded(t, se, bNum)
	a.sentinel("no push on disconnect while appear-offline")

	_ = se.signIn("STEALTHNAME", 21, signOpt{player: bKey})
	stealth := readPresencePush(t, a)
	if stealth.Number != bNum || stealth.Name != "STEALTHNAME" || stealth.Flags != 0 {
		t.Fatalf("stealth rename push = %+v, want STEALTHNAME offline (flags=0)", stealth)
	}
}

// End-to-end reqside unit test for friend search, request/accept/decline/cancel/remove/
// accept-all/decline-all, real-time presence & room slot fanout, Closed/InviteOnly policy,
// non-host invites, invite-all skipping appear-offline friends, cooldown, and ROOM_LOOKUP.
func TestFriendActionsAndInvitesPushRealtime(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
		c.Signups.PerAddrBurst = 16
		c.Handshake.Builds = []Build{{Id: buildServed}, {Id: "other-build"}}
	})

	a := se.signIn("ALICE", 30, signOpt{})
	b := se.signIn("BOBBY", 31, signOpt{})
	c := se.signIn("CAROL", 32, signOpt{})
	d := se.signIn("DAVID", 33, signOpt{})
	e := se.signIn("EDDIE", 34, signOpt{}) // will be appear-offline
	fOther := se.signIn("FRANK", 35, signOpt{build: "other-build"})

	for _, cl := range []*sclient{a, b, c, d, e, fOther} {
		syncFriends(t, cl)
	}

	// 1. FRIEND_SEARCH prefix match.
	sSeq := a.send(wire.TypeFriendSearch, wire.FriendSearch{Prefix: "bob"}.Marshal())
	sr, err := wire.UnmarshalFriendSearchResult(a.expect(wire.TypeFriendSearchResult).Body)
	if err != nil || sr.Req != sSeq || len(sr.Hits) != 1 || sr.Hits[0].Number != b.w.Number || sr.Hits[0].Name != "BOBBY" || sr.Hits[0].Relation != wire.FriendRelationNone {
		t.Fatalf("FRIEND_SEARCH = (%+v, %v)", sr, err)
	}

	// 2. Request by name -> EventPush(ReqReceived) -> Accept -> EventPush(ReqAccepted) + mutual presence push.
	res := sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionReqByName, TargetName: "bobby"})
	if res.Status != wire.FriendActionStatusOk || res.TargetNumber != b.w.Number || res.TargetName != "BOBBY" {
		t.Fatalf("ReqByName = %+v", res)
	}
	ev := readEventPush(t, b)
	if ev.Event != wire.FriendEventReqReceived || ev.Number != a.w.Number || ev.Name != "ALICE" {
		t.Fatalf("B ReqReceived = %+v", ev)
	}
	res = sendFriendAction(t, b, wire.FriendAction{Op: wire.FriendActionAccept, TargetNumber: a.w.Number})
	if res.Status != wire.FriendActionStatusOk {
		t.Fatalf("B Accept = %+v", res)
	}
	peForB := readPresencePush(t, b)
	if peForB.Number != a.w.Number || peForB.Flags&wire.FriendFlagOnline == 0 {
		t.Fatalf("B mutual presence push = %+v", peForB)
	}
	evA := readEventPush(t, a)
	if evA.Event != wire.FriendEventReqAccepted || evA.Number != b.w.Number {
		t.Fatalf("A ReqAccepted = %+v", evA)
	}
	peForA := readPresencePush(t, a)
	if peForA.Number != b.w.Number || peForA.Flags&wire.FriendFlagOnline == 0 {
		t.Fatalf("A mutual presence push = %+v", peForA)
	}

	// 3. Invalid op returns FriendActionStatusInvalid.
	badRes := sendFriendAction(t, a, wire.FriendAction{Op: 99, TargetNumber: c.w.Number})
	if badRes.Status != wire.FriendActionStatusInvalid {
		t.Fatalf("invalid op status = %d, want Invalid (%d)", badRes.Status, wire.FriendActionStatusInvalid)
	}

	// 4. Bulk AcceptAll: C and D both request B; B AcceptAll -> both get ReqAccepted + mutual presence.
	sendFriendAction(t, c, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: b.w.Number})
	_ = readEventPush(t, b)
	sendFriendAction(t, d, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: b.w.Number})
	_ = readEventPush(t, b)
	sendFriendAction(t, e, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: b.w.Number})
	_ = readEventPush(t, b)
	resAll := sendFriendAction(t, b, wire.FriendAction{Op: wire.FriendActionAcceptAll})
	if resAll.Status != wire.FriendActionStatusOk {
		t.Fatalf("AcceptAll status = %d", resAll.Status)
	}
	// B receives 3 presence pushes (C, D, E).
	for i := 0; i < 3; i++ {
		_ = readPresencePush(t, b)
	}
	for _, peer := range []*sclient{c, d, e} {
		evP := readEventPush(t, peer)
		if evP.Event != wire.FriendEventReqAccepted || evP.Number != b.w.Number {
			t.Fatalf("AcceptAll event for %d = %+v", peer.w.Number, evP)
		}
		peP := readPresencePush(t, peer)
		if peP.Number != b.w.Number || peP.Flags&wire.FriendFlagOnline == 0 {
			t.Fatalf("AcceptAll presence for %d = %+v", peer.w.Number, peP)
		}
	}

	// Also make A and D friends so A's room updates can be observed by D too, and test DeclineAll.
	sendFriendAction(t, fOther, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: a.w.Number})
	_ = readEventPush(t, a)
	resDecAll := sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionDeclineAll})
	if resDecAll.Status != wire.FriendActionStatusOk {
		t.Fatalf("DeclineAll status = %d", resDecAll.Status)
	}
	evDecl := readEventPush(t, fOther)
	if evDecl.Event != wire.FriendEventReqDeclined || evDecl.Number != a.w.Number {
		t.Fatalf("DeclineAll event = %+v", evDecl)
	}

	// E enables AppearOffline -> B receives offline push for E.
	setPresence(t, e, 0, wire.PrivacyPersistOptions|wire.PrivacyAppearOffline)
	if peE := readPresencePush(t, b); peE.Number != e.w.Number || peE.Flags != 0 {
		t.Fatalf("E appear-offline push to B = %+v", peE)
	}

	// 5. A reports RTT, sets InviteOnlyRooms (Closed lobby), and creates a room (pub=2, priv=2).
	a.send(wire.TypeRttReport, wire.RttReport{ServerRttMs: 42}.Marshal())
	setPresence(t, a, 1, wire.PrivacyPersistOptions|wire.PrivacyInviteOnlyRooms)
	if peA := readPresencePush(t, b); peA.Number != a.w.Number || peA.Activity != 1 {
		t.Fatalf("A activity push to B = %+v", peA)
	}

	sid := [8]byte{'R', 'M', 'I', 'N', 'V', 0, 0, 1}
	cSeq := a.send(wire.TypeRoomCreate, wire.RoomCreate{Sid: sid, PublicSlots: 2, PrivateSlots: 2, Record: []byte("rec"), Qos: []byte("qos")}.Marshal())
	members(t, a.next())
	rc, err := wire.UnmarshalRoomCreated(a.expect(wire.TypeRoomCreated).Body)
	if err != nil || rc.Req != cSeq || rc.Status != 0 {
		t.Fatalf("ROOM_CREATED = (%+v, %v)", rc, err)
	}

	// B immediately receives FRIEND_PRESENCE_PUSH showing A in Closed/InviteOnly room (1/4, pub 1/2, priv 0/2).
	peRoom := readPresencePush(t, b)
	wantFlags := wire.FriendFlagOnline | wire.FriendFlagInRoom | wire.FriendFlagSameBuild | wire.FriendFlagInviteOnly
	if peRoom.Number != a.w.Number || peRoom.Sid != sid || peRoom.Flags != wantFlags ||
		peRoom.PubSlots != 2 || peRoom.PrivSlots != 2 || peRoom.FilledPub != 1 || peRoom.FilledPriv != 0 || peRoom.EffectiveCap != 4 {
		t.Fatalf("room create presence push = %+v, want flags=%#02x pub=1/2 priv=0/2 cap=4", peRoom, wantFlags)
	}

	// 6. Uninvited ROOM_LOOKUP on Closed room returns RoomLookupStatusInviteOnly (Ruling PF-1).
	lSeq := b.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sid}.Marshal())
	lr, err := wire.UnmarshalRoomLookupResult(b.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lr.Req != lSeq || lr.Status != wire.RoomLookupStatusInviteOnly ||
		lr.Flags&wire.LookupFlagHasRoom != 0 || lr.Flags&wire.LookupFlagInviteOnly == 0 || lr.Room != nil ||
		lr.PubSlots != 2 || lr.PrivSlots != 2 || lr.FilledPub != 1 || lr.FilledPriv != 0 || lr.EffectiveCap != 4 {
		t.Fatalf("uninvited closed ROOM_LOOKUP = (%+v, %v), want InviteOnly", lr, err)
	}

	// Wrong-build ROOM_LOOKUP returns RoomLookupStatusWrongBuild.
	lfSeq := fOther.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sid}.Marshal())
	lfr, err := wire.UnmarshalRoomLookupResult(fOther.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lfr.Req != lfSeq || lfr.Status != wire.RoomLookupStatusWrongBuild || lfr.Room != nil {
		t.Fatalf("wrong-build ROOM_LOOKUP = (%+v, %v), want WrongBuild", lfr, err)
	}

	// Unknown sid ROOM_LOOKUP returns RoomLookupStatusNoRoom.
	luSeq := b.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: [8]byte{'N', 'O', 'P', 'E'}}.Marshal())
	lur, err := wire.UnmarshalRoomLookupResult(b.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lur.Req != luSeq || lur.Status != wire.RoomLookupStatusNoRoom || lur.Room != nil {
		t.Fatalf("unknown sid ROOM_LOOKUP = (%+v, %v), want NoRoom", lur, err)
	}

	// 7. A invites B -> B gets FriendInvitePush + FriendPresencePush with HasInvite bit set!
	invSeq := a.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: b.w.Number}.Marshal())
	invRes, err := wire.UnmarshalFriendInviteResult(a.expect(wire.TypeFriendInviteResult).Body)
	if err != nil || invRes.Req != invSeq || invRes.Status != wire.FriendInviteStatusOk || invRes.SentCount != 1 {
		t.Fatalf("A->B FRIEND_INVITE = (%+v, %v)", invRes, err)
	}
	invPush := readInvitePush(t, b)
	if invPush.Sid != sid || invPush.InviterNumber != a.w.Number || invPush.InviterName != "ALICE" ||
		invPush.PubSlots != 2 || invPush.PrivSlots != 2 || invPush.FilledPub != 1 || invPush.FilledPriv != 0 || invPush.EffectiveCap != 4 || invPush.ExpiresS == 0 {
		t.Fatalf("B FriendInvitePush = %+v", invPush)
	}
	peHasInv := readPresencePush(t, b)
	if peHasInv.Number != a.w.Number || peHasInv.Flags&wire.FriendFlagHasInvite == 0 {
		t.Fatalf("B HasInvite presence push = %+v", peHasInv)
	}

	// Immediate re-invite from A to B hits cooldown (Ruling PF-1).
	cdSeq := a.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: b.w.Number}.Marshal())
	cdRes, err := wire.UnmarshalFriendInviteResult(a.expect(wire.TypeFriendInviteResult).Body)
	if err != nil || cdRes.Req != cdSeq || cdRes.Status != wire.FriendInviteStatusCooldown || cdRes.SentCount != 0 {
		t.Fatalf("cooldown FRIEND_INVITE = (%+v, %v)", cdRes, err)
	}

	// B now does ROOM_LOOKUP -> Ok, HasRoom + HasInvite + InviteOnly, HostRttMs == 42!
	lSeq = b.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sid}.Marshal())
	lr, err = wire.UnmarshalRoomLookupResult(b.expect(wire.TypeRoomLookupResult).Body)
	wantLookupFlags := wire.LookupFlagHasRoom | wire.LookupFlagHasInvite | wire.LookupFlagInviteOnly
	if err != nil || lr.Req != lSeq || lr.Status != wire.RoomLookupStatusOk || lr.Flags != wantLookupFlags ||
		lr.Room == nil || lr.Room.Sid != sid || lr.Room.HostRttMs != 42 {
		t.Fatalf("invited ROOM_LOOKUP = (%+v, %v)", lr, err)
	}

	// B joins A's room -> MEMBERS strictly before ROOM_JOINED, then B gets A's updated presence;
	// C and D get B's room-enter presence push (filledPub=1, filledPriv=1 because B used invite!).
	jSeq := b.send(wire.TypeRoomJoin, wire.RoomJoin{Sid: sid}.Marshal())
	members(t, b.next())
	rj, err := wire.UnmarshalRoomJoined(b.expect(wire.TypeRoomJoined).Body)
	if err != nil || rj.Req != jSeq || rj.Status != rooms.StatusDone {
		t.Fatalf("B ROOM_JOINED = (%+v, %v)", rj, err)
	}
	// Drain A's MEMBERS + B's presence push, and B's updated A presence push.
	members(t, a.next())
	if peBforA := readPresencePush(t, a); peBforA.Number != b.w.Number || peBforA.FilledPub != 1 || peBforA.FilledPriv != 1 {
		t.Fatalf("A presence push for B = %+v, want pub=1 priv=1", peBforA)
	}
	if peAforB := readPresencePush(t, b); peAforB.Number != a.w.Number || peAforB.FilledPub != 1 || peAforB.FilledPriv != 1 {
		t.Fatalf("B presence push for A = %+v, want pub=1 priv=1", peAforB)
	}
	for _, obs := range []*sclient{c, d, e} {
		peObs := readPresencePush(t, obs)
		if peObs.Number != b.w.Number || peObs.Sid != sid || peObs.FilledPub != 1 || peObs.FilledPriv != 1 || peObs.Flags&wire.FriendFlagInviteOnly == 0 {
			t.Fatalf("observer %d presence push for B = %+v", obs.w.Number, peObs)
		}
	}

	// 8. Non-host member B in Closed/private room invites single-target appear-offline E -> FriendInviteStatusOffline.
	invESeq := b.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: e.w.Number}.Marshal())
	invERes, err := wire.UnmarshalFriendInviteResult(b.expect(wire.TypeFriendInviteResult).Body)
	if err != nil || invERes.Req != invESeq || invERes.Status != wire.FriendInviteStatusOffline || invERes.SentCount != 0 {
		t.Fatalf("single invite to appear-offline E = (%+v, %v), want Offline", invERes, err)
	}
	e.sentinel("appear-offline E receives no invite push")

	// 9. Non-host member B invites ALL online friends (target_number == 0):
	// B's friends are: A (already in room), C (online), D (disconnect D first to test offline too!), E (appear-offline).
	dNum := d.w.Number
	d.conn.Close()
	waitEnded(t, se, dNum)
	_ = readPresencePush(t, b) // D went offline

	// Now B's friends: A (in room), C (visible online), D (offline), E (appear-offline).
	// Invite-all MUST ONLY invite C -> SentCount == 1 (never leaks E's online state!).
	allSeq := b.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: 0}.Marshal())
	allRes, err := wire.UnmarshalFriendInviteResult(b.expect(wire.TypeFriendInviteResult).Body)
	if err != nil || allRes.Req != allSeq || allRes.Status != wire.FriendInviteStatusOk || allRes.SentCount != 1 {
		t.Fatalf("non-host invite-all = (%+v, %v), want Ok SentCount=1 (only C)", allRes, err)
	}
	invC := readInvitePush(t, c)
	if invC.Sid != sid || invC.InviterNumber != b.w.Number || invC.InviterName != "BOBBY" {
		t.Fatalf("C FriendInvitePush = %+v, want from BOBBY", invC)
	}
	peC := readPresencePush(t, c)
	if peC.Number != b.w.Number || peC.Flags&wire.FriendFlagHasInvite == 0 {
		t.Fatalf("C HasInvite presence push = %+v", peC)
	}
	e.sentinel("appear-offline E skipped by invite-all")

	// C can now ROOM_LOOKUP the Closed room thanks to non-host B's invite!
	lcSeq := c.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sid}.Marshal())
	lcr, err := wire.UnmarshalRoomLookupResult(c.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lcr.Req != lcSeq || lcr.Status != wire.RoomLookupStatusOk || lcr.Flags&wire.LookupFlagHasInvite == 0 || lcr.Room == nil {
		t.Fatalf("C ROOM_LOOKUP after non-host invite = (%+v, %v)", lcr, err)
	}

	// 10. ROOM_START sets FriendFlagInMatch; ROOM_END clears it.
	stSeq := a.send(wire.TypeRoomStart, wire.RoomStart{Sid: sid}.Marshal())
	if st := ack(t, a.next(), stSeq); st != StatusOk {
		t.Fatalf("ROOM_START status %d", st)
	}
	if peStart := readPresencePush(t, c); peStart.Number != b.w.Number || peStart.Flags&wire.FriendFlagInMatch == 0 {
		t.Fatalf("C presence push on ROOM_START = %+v, want InMatch", peStart)
	}
	_ = readPresencePush(t, a)
	_ = readPresencePush(t, b)

	endSeq := a.send(wire.TypeRoomEnd, wire.RoomEnd{Sid: sid}.Marshal())
	if st := ack(t, a.next(), endSeq); st != StatusOk {
		t.Fatalf("ROOM_END status %d", st)
	}
	if peEnd := readPresencePush(t, c); peEnd.Number != b.w.Number || peEnd.Flags&wire.FriendFlagInMatch != 0 {
		t.Fatalf("C presence push on ROOM_END = %+v, want InMatch cleared", peEnd)
	}
	_ = readPresencePush(t, a)
	_ = readPresencePush(t, b)
	// Drain E's presence pushes from ROOM_START and ROOM_END too.
	_ = readPresencePush(t, e)
	_ = readPresencePush(t, e)

	// 11. Host A switches roomJoinPolicy from InviteOnly -> Open while hosting ->
	// friends of both A and B immediately see FriendFlagInviteOnly cleared!
	setPresence(t, a, 1, wire.PrivacyPersistOptions)
	if peOpenB := readPresencePush(t, b); peOpenB.Number != a.w.Number || peOpenB.Flags&wire.FriendFlagInviteOnly != 0 {
		t.Fatalf("B presence push on Open policy = %+v, want InviteOnly cleared", peOpenB)
	}
	if peOpenC := readPresencePush(t, c); peOpenC.Number != b.w.Number || peOpenC.Flags&wire.FriendFlagInviteOnly != 0 {
		t.Fatalf("C presence push for B on Open policy = %+v, want InviteOnly cleared", peOpenC)
	}
	_ = readPresencePush(t, a) // A's deferred push for B
	_ = readPresencePush(t, e) // E's push for B

	// 12. Joiner B leaves room -> C sees B returned to menu (InRoom cleared) and A sees B left.
	lvSeq := b.send(wire.TypeRoomLeave, wire.RoomLeave{Sid: sid}.Marshal())
	if st := ack(t, b.next(), lvSeq); st != StatusOk {
		t.Fatalf("B ROOM_LEAVE status %d", st)
	}
	if peLeftC := readPresencePush(t, c); peLeftC.Number != b.w.Number || peLeftC.Flags&wire.FriendFlagInRoom != 0 {
		t.Fatalf("C presence push on B ROOM_LEAVE = %+v, want InRoom cleared", peLeftC)
	}
	if peAfterLeaveB := readPresencePush(t, b); peAfterLeaveB.Number != a.w.Number || peAfterLeaveB.FilledPriv != 0 || peAfterLeaveB.FilledPub != 1 {
		t.Fatalf("B presence push for A after leave = %+v, want pub=1 priv=0", peAfterLeaveB)
	}
	if mAfterLeave := members(t, a.next()); len(mAfterLeave.Members) != 1 {
		t.Fatalf("A MEMBERS after B leave = %+v, want 1 member", mAfterLeave)
	}
	if peLeftA := readPresencePush(t, a); peLeftA.Number != b.w.Number || peLeftA.Flags&wire.FriendFlagInRoom != 0 {
		t.Fatalf("A presence push on B ROOM_LEAVE = %+v, want InRoom cleared", peLeftA)
	}

	// 13. Cancel, Decline, Mutual AutoAccept, and Remove push exact FriendEventPush events.
	sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: c.w.Number})
	if ev := readEventPush(t, c); ev.Event != wire.FriendEventReqReceived || ev.Number != a.w.Number {
		t.Fatalf("C ReqReceived = %+v", ev)
	}
	if res := sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionCancel, TargetNumber: c.w.Number}); res.Status != wire.FriendActionStatusOk {
		t.Fatalf("Cancel = %+v", res)
	}
	if ev := readEventPush(t, c); ev.Event != wire.FriendEventReqCancelled || ev.Number != a.w.Number {
		t.Fatalf("C ReqCancelled = %+v", ev)
	}

	// Mutual auto-accept: A requests C, then C requests A -> AutoAccepted + mutual presence pushes.
	sendFriendAction(t, a, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: c.w.Number})
	_ = readEventPush(t, c)
	autoRes := sendFriendAction(t, c, wire.FriendAction{Op: wire.FriendActionReqByNum, TargetNumber: a.w.Number})
	if autoRes.Status != wire.FriendActionStatusAutoAccepted {
		t.Fatalf("mutual auto-accept status = %d, want AutoAccepted (%d)", autoRes.Status, wire.FriendActionStatusAutoAccepted)
	}
	if peAutoC := readPresencePush(t, c); peAutoC.Number != a.w.Number || peAutoC.Flags&wire.FriendFlagInRoom == 0 {
		t.Fatalf("C auto-accept presence for A = %+v, want A in room", peAutoC)
	}
	if evAutoA := readEventPush(t, a); evAutoA.Event != wire.FriendEventReqAccepted || evAutoA.Number != c.w.Number {
		t.Fatalf("A auto-accept event = %+v", evAutoA)
	}
	if peAutoA := readPresencePush(t, a); peAutoA.Number != c.w.Number || peAutoA.Flags&wire.FriendFlagOnline == 0 {
		t.Fatalf("A auto-accept presence for C = %+v", peAutoA)
	}

	// Remove friend pushes FriendEventFriendRemoved.
	if rmRes := sendFriendAction(t, c, wire.FriendAction{Op: wire.FriendActionRemove, TargetNumber: a.w.Number}); rmRes.Status != wire.FriendActionStatusOk {
		t.Fatalf("Remove = %+v", rmRes)
	}
	if evRm := readEventPush(t, a); evRm.Event != wire.FriendEventFriendRemoved || evRm.Number != c.w.Number {
		t.Fatalf("A FriendRemoved = %+v", evRm)
	}
}

// M-4: dropPlayer for an active host (which DropPlayer does not remove until Expiry)
// MUST NOT fan out redundant presence updates to remaining room members' friends,
// while dropPlayer for a joiner (which DropPlayer DOES remove) DOES fan out.
func TestDropPlayerActiveHostDoesNotFanOutPresence(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
		c.Rooms.Expiry = 30 * time.Second
		c.Tcp.JoinerGrace = 5 * time.Second
	})
	host := se.signIn("HOSTA", 40, signOpt{})
	joiner := se.signIn("JOINB", 41, signOpt{})
	watcherOfJoiner := se.signIn("WATCHC", 42, signOpt{})
	watcherOfHost := se.signIn("WATCHD", 43, signOpt{})
	for _, cl := range []*sclient{host, joiner, watcherOfJoiner, watcherOfHost} {
		syncFriends(t, cl)
	}
	makeFriendsSynced(t, joiner, watcherOfJoiner)
	makeFriendsSynced(t, host, watcherOfHost)

	sid := [8]byte{'D', 'R', 'O', 'P', 0, 0, 0, 1}
	host.create(sid)
	_ = readPresencePush(t, watcherOfHost) // host entered room (1/2)

	jSeq := joiner.send(wire.TypeRoomJoin, wire.RoomJoin{Sid: sid}.Marshal())
	members(t, joiner.next())
	if rj, err := wire.UnmarshalRoomJoined(joiner.expect(wire.TypeRoomJoined).Body); err != nil || rj.Req != jSeq || rj.Status != rooms.StatusDone {
		t.Fatalf("joiner ROOM_JOINED = (%+v, %v)", rj, err)
	}
	members(t, host.next())
	_ = readPresencePush(t, watcherOfJoiner) // joiner entered room (filled=2)
	_ = readPresencePush(t, watcherOfHost)   // host room updated (filled=2)

	// 1. Active host disconnects and JoinerGrace expires -> DropPlayer does NOT remove host.
	// watcherOfJoiner MUST NOT receive any redundant presence push for joiner.
	hostKey := host.player
	hostNum := host.w.Number
	host.conn.Close()
	waitEnded(t, se, hostNum)
	_ = readPresencePush(t, watcherOfHost) // host went offline
	se.advance(5 * time.Second)
	se.waitFor("host dropPlayer", func() bool { return se.log.get("player_drops") == 1 })
	watcherOfJoiner.sentinel("no presence fanout when DropPlayer did not remove active host")

	// 2. Host reconnects (still active host of sid), then joiner disconnects and expires JoinerGrace ->
	// DropPlayer DOES remove joiner, so watcherOfHost receives host's updated presence (filled_pub=1).
	host2 := se.signIn("HOSTA", 40, signOpt{player: hostKey})
	_ = host2
	_ = readPresencePush(t, watcherOfHost) // host back online in room (filled_pub=2)

	joinerNum := joiner.w.Number
	joiner.conn.Close()
	waitEnded(t, se, joinerNum)
	_ = readPresencePush(t, watcherOfJoiner) // joiner went offline
	se.advance(5 * time.Second)
	se.waitFor("joiner dropPlayer", func() bool { return se.log.get("player_drops") == 2 })
	pe := readPresencePush(t, watcherOfHost)
	if pe.Number != hostNum || pe.FilledPub != 1 || pe.FilledPriv != 0 {
		t.Fatalf("watcherOfHost presence after joiner drop = %+v, want host filled_pub=1 filled_priv=0", pe)
	}
}

func TestRoomLookupDoa2uStagesRequired(t *testing.T) {
	se := newServeEnv(t, func(c *ServeConfig) {
		c.Rooms.Cap = 4
	})
	host := se.signIn("HOSTSTG", 60, signOpt{})
	friend := se.signIn("FRNDSTG", 61, signOpt{})
	syncFriends(t, host)
	syncFriends(t, friend)
	makeFriendsSynced(t, host, friend)

	var fpA, fpB [32]byte
	fpA[0] = 0xAA
	fpB[0] = 0xBB
	stA := wire.StageEntry{Name: "aquarium", StagesVersion: 1, Fingerprint: fpA}
	stB := wire.StageEntry{Name: "frozen_peaks", StagesVersion: 1, Fingerprint: fpB}

	if st := host.setStages([]wire.StageEntry{stA, stB}); st != StatusOk {
		t.Fatalf("host STAGES_SET status %d", st)
	}
	if st := friend.setStages([]wire.StageEntry{stA}); st != StatusOk {
		t.Fatalf("friend STAGES_SET status %d", st)
	}

	sid := [8]byte{'D', '2', 'U', 'L', 'O', 'O', 'K', 1}
	seq := host.send(wire.TypeRoomCreate, wire.RoomCreate{
		Sid: sid, PublicSlots: 2, PrivateSlots: 2,
		Record: encodeTestRecord(t, map[string]string{"rpo_doa2u_stages": "1"}),
	}.Marshal())
	members(t, host.next())
	if rc, err := wire.UnmarshalRoomCreated(host.expect(wire.TypeRoomCreated).Body); err != nil || rc.Req != seq || rc.Status != StatusOk {
		t.Fatalf("ROOM_CREATED = (%+v, %v)", rc, err)
	}
	_ = readPresencePush(t, friend)

	// Host invites friend into the DOA2U-required room.
	invSeq := host.send(wire.TypeFriendInvite, wire.FriendInvite{Sid: sid, TargetNumber: friend.w.Number}.Marshal())
	if invRes, err := wire.UnmarshalFriendInviteResult(host.expect(wire.TypeFriendInviteResult).Body); err != nil || invRes.Req != invSeq || invRes.Status != wire.FriendInviteStatusOk {
		t.Fatalf("FRIEND_INVITE_RESULT = (%+v, %v)", invRes, err)
	}
	_ = readInvitePush(t, friend)
	_ = readPresencePush(t, friend)

	// Even with a valid friend invite, missing frozen_peaks refuses ROOM_LOOKUP with status 5 and no Room entry.
	lSeq := friend.send(wire.TypeRoomLookup, wire.RoomLookup{Sid: sid}.Marshal())
	lr, err := wire.UnmarshalRoomLookupResult(friend.expect(wire.TypeRoomLookupResult).Body)
	if err != nil || lr.Req != lSeq || lr.Status != wire.RoomLookupStatusDoa2uStagesRequired {
		t.Fatalf("ROOM_LOOKUP = (%+v, %v), want status %d", lr, err, wire.RoomLookupStatusDoa2uStagesRequired)
	}
	if lr.Room != nil || lr.Flags&wire.LookupFlagHasRoom != 0 {
		t.Fatalf("ROOM_LOOKUP refused must omit Room entry: %+v", lr)
	}
}
