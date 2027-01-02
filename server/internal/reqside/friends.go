package reqside

import (
	"slices"
	"time"

	"d4ro/internal/rooms"
	"d4ro/internal/store"
	"d4ro/internal/wire"
)

// mapRoomLookupStatus maps rooms.Table.Lookup internal status codes to wire RoomLookupStatus* (Ruling PF-1).
func mapRoomLookupStatus(st uint8) uint8 {
	switch st {
	case rooms.StatusDone:
		return wire.RoomLookupStatusOk
	case rooms.StatusNoRoom:
		return wire.RoomLookupStatusNoRoom
	case rooms.StatusFull:
		return wire.RoomLookupStatusFull
	case rooms.StatusInviteOnly:
		return wire.RoomLookupStatusInviteOnly
	case rooms.StatusRefused:
		return wire.RoomLookupStatusWrongBuild
	case rooms.StatusDoa2uStagesRequired:
		return wire.RoomLookupStatusDoa2uStagesRequired
	default:
		return wire.RoomLookupStatusNoRoom
	}
}

// mapFriendInviteStatus maps rooms.Table.Invite internal status codes to wire FriendInviteStatus* (Ruling PF-1).
func mapFriendInviteStatus(st uint8) uint8 {
	switch st {
	case rooms.StatusDone:
		return wire.FriendInviteStatusOk
	case rooms.StatusFull:
		return wire.FriendInviteStatusRoomFull
	case rooms.StatusAlreadyInRoom:
		return wire.FriendInviteStatusAlreadyInRoom
	case rooms.StatusCooldown:
		return wire.FriendInviteStatusCooldown
	default:
		return wire.FriendInviteStatusNotInRoom
	}
}

// hostInviteOnly returns true when hostNum's room_join_policy is InviteOnly (1),
// reading the host's live session first and falling back to players.json.
// Never holds s.mu across store calls.
func (s *Server) hostInviteOnly(hostNum uint32) bool {
	if hostNum == 0 {
		return false
	}
	s.mu.Lock()
	if p := s.players[hostNum]; p != nil && p.cur != nil {
		pol := p.cur.roomJoinPolicy
		s.mu.Unlock()
		return pol == 1
	}
	s.mu.Unlock()
	priv, ok := s.st.Privacy(hostNum)
	return ok && priv.RoomJoinPolicy == 1
}

// hostRtt returns the host's latest reported RTT in ms (0 if none).
func (s *Server) hostRtt(hostNum uint32) uint16 {
	s.mu.Lock()
	rtt := s.rtt[hostNum]
	s.mu.Unlock()
	return rtt
}

// targetPresenceSnap holds a point-in-time snapshot of a target player's session state.
type targetPresenceSnap struct {
	name     string
	online   bool
	activity uint8
}

func (s *Server) snapshotTargetPresence(target store.Player) targetPresenceSnap {
	snap := targetPresenceSnap{name: target.Name}
	s.mu.Lock()
	if p := s.players[target.Number]; p != nil && p.cur != nil {
		snap.name = p.cur.sess.Player.Name
		if !p.cur.appearOffline {
			snap.online = true
			snap.activity = p.cur.activity
		}
	}
	s.mu.Unlock()
	return snap
}

// buildFriendEntry constructs a viewer-specific wire.FriendEntry for target.
// Lock-safe: queries s.mu, s.rooms, and s.st independently without nesting locks.
func (s *Server) buildFriendEntry(viewerNum uint32, viewerBuild, viewerCrossplayGroup string, viewerConsole bool, target store.Player) wire.FriendEntry {
	snap := s.snapshotTargetPresence(target)
	if !snap.online {
		return wire.FriendEntry{
			Number: target.Number,
			Xuid:   target.Xuid,
			Name:   snap.name,
		}
	}
	info, inRoom := s.rooms.PlayerRoom(target.Number)
	inviteOnly := false
	if inRoom && !info.HostAbsent {
		inviteOnly = s.hostInviteOnly(info.HostNumber)
	}
	return s.buildFriendEntryFromSnap(viewerNum, viewerBuild, viewerCrossplayGroup, viewerConsole, target, snap, info, inRoom, inviteOnly)
}

func (s *Server) buildFriendEntryFromSnap(
	viewerNum uint32,
	viewerBuild string,
	viewerCrossplayGroup string,
	viewerConsole bool,
	target store.Player,
	snap targetPresenceSnap,
	info rooms.RoomSlotInfo,
	inRoom bool,
	inviteOnly bool,
) wire.FriendEntry {
	entry := wire.FriendEntry{
		Number:   target.Number,
		Xuid:     target.Xuid,
		Name:     snap.name,
		Flags:    wire.FriendFlagOnline,
		Activity: snap.activity,
	}
	if inRoom && !info.HostAbsent {
		entry.Flags |= wire.FriendFlagInRoom
		entry.Sid = info.Sid
		entry.PubSlots = info.PubSlots
		entry.PrivSlots = info.PrivSlots
		entry.FilledPub = info.FilledPub
		entry.FilledPriv = info.FilledPriv
		entry.EffectiveCap = info.EffectiveCap
		if info.Started {
			entry.Flags |= wire.FriendFlagInMatch
		}
		if rooms.CanJoinRoom(info.Build, info.CrossplayGroup, info.Crossplay, viewerBuild, viewerCrossplayGroup, viewerConsole) {
			entry.Flags |= wire.FriendFlagSameBuild
		}
		if inviteOnly {
			entry.Flags |= wire.FriendFlagInviteOnly
		}
		if s.rooms.HasValidInvite(info.Sid, viewerNum) {
			entry.Flags |= wire.FriendFlagHasInvite
		}
	}
	return entry
}

// ---- unsolicited push helpers (91..93) ------------------------------------------
// All push helpers strictly skip legacy sessions where friendsSynced == false and
// enqueue non-blockingly without holding s.mu across socket writes or store/rooms calls.

type syncedViewer struct {
	num            uint32
	build          string
	crossplayGroup string
	console        bool
	c              *conn
}

func (s *Server) pushEventToPlayer(targetNum uint32, ev wire.FriendEventPush) {
	s.mu.Lock()
	p := s.players[targetNum]
	var c *conn
	if p != nil && p.cur != nil && p.cur.friendsSynced {
		c = p.cur
	}
	s.mu.Unlock()
	if c == nil {
		return
	}
	b, err := marshal(ev)
	if err != nil {
		s.log.Error("friend event push", err)
		return
	}
	c.enqueue(outItem{typ: wire.TypeFriendEventPush, body: b})
}

func (s *Server) pushInviteToConn(c *conn, inv wire.FriendInviteEntry) {
	if c == nil {
		return
	}
	b, err := marshal(wire.FriendInvitePush{Invite: inv})
	if err != nil {
		s.log.Error("friend invite push", err)
		return
	}
	c.enqueue(outItem{typ: wire.TypeFriendInvitePush, body: b})
}

func (s *Server) pushPresenceToViewer(targetNum, viewerNum uint32) {
	s.mu.Lock()
	vp := s.players[viewerNum]
	var vc *conn
	var vBuild, vCrossplayGroup string
	var vConsole bool
	if vp != nil && vp.cur != nil && vp.cur.friendsSynced {
		vc = vp.cur
		vBuild = vp.cur.sess.BuildId
		vCrossplayGroup = vp.cur.sess.CrossplayGroup
		vConsole = vp.cur.sess.Console
	}
	s.mu.Unlock()
	if vc == nil {
		return
	}
	target, ok := s.st.PlayerByNumber(targetNum)
	if !ok {
		return
	}
	entry := s.buildFriendEntry(viewerNum, vBuild, vCrossplayGroup, vConsole, target)
	b, err := marshal(wire.FriendPresencePush{Entry: entry})
	if err != nil {
		s.log.Error("friend presence push", err)
		return
	}
	vc.enqueue(outItem{typ: wire.TypeFriendPresencePush, body: b})
}

// pushPresenceToFriends pushes targetNum's current presence (online or offline)
// to all online synced friends of targetNum, optionally skipping excludeViewer (0 = none).
func (s *Server) pushPresenceToFriends(targetNum uint32) {
	s.pushPresenceToFriendsExcept(targetNum, 0)
}

func (s *Server) pushPresenceToFriendsExcept(targetNum, excludeViewer uint32) {
	friendNums := s.st.FriendNumbers(targetNum)
	if len(friendNums) == 0 {
		return
	}
	target, ok := s.st.PlayerByNumber(targetNum)
	if !ok {
		return
	}
	snap := targetPresenceSnap{name: target.Name}
	var viewers []syncedViewer
	s.mu.Lock()
	if tp := s.players[targetNum]; tp != nil && tp.cur != nil {
		snap.name = tp.cur.sess.Player.Name
		if !tp.cur.appearOffline {
			snap.online = true
			snap.activity = tp.cur.activity
		}
	}
	for _, fNum := range friendNums {
		if fNum == excludeViewer {
			continue
		}
		if fp := s.players[fNum]; fp != nil && fp.cur != nil && fp.cur.friendsSynced {
			viewers = append(viewers, syncedViewer{
				num:            fNum,
				build:          fp.cur.sess.BuildId,
				crossplayGroup: fp.cur.sess.CrossplayGroup,
				console:        fp.cur.sess.Console,
				c:              fp.cur,
			})
		}
	}
	s.mu.Unlock()
	if len(viewers) == 0 {
		return
	}
	if !snap.online {
		entry := wire.FriendEntry{
			Number: target.Number,
			Xuid:   target.Xuid,
			Name:   snap.name,
		}
		b, err := marshal(wire.FriendPresencePush{Entry: entry})
		if err != nil {
			s.log.Error("friend presence push", err)
			return
		}
		for _, v := range viewers {
			v.c.enqueue(outItem{typ: wire.TypeFriendPresencePush, body: b})
		}
		return
	}
	info, inRoom := s.rooms.PlayerRoom(targetNum)
	inviteOnly := false
	if inRoom && !info.HostAbsent {
		inviteOnly = s.hostInviteOnly(info.HostNumber)
	}
	for _, v := range viewers {
		entry := s.buildFriendEntryFromSnap(v.num, v.build, v.crossplayGroup, v.console, target, snap, info, inRoom, inviteOnly)
		b, err := marshal(wire.FriendPresencePush{Entry: entry})
		if err != nil {
			s.log.Error("friend presence push", err)
			continue
		}
		v.c.enqueue(outItem{typ: wire.TypeFriendPresencePush, body: b})
	}
}

// pushPresenceIfVisible pushes targetNum's presence to online synced friends
// (skipping excludeViewer) ONLY when targetNum is currently connected and not appearOffline.
func (s *Server) pushPresenceIfVisible(targetNum uint32) {
	s.pushPresenceIfVisibleExcept(targetNum, 0)
}

func (s *Server) pushPresenceIfVisibleExcept(targetNum, excludeViewer uint32) {
	s.mu.Lock()
	p := s.players[targetNum]
	vis := p != nil && p.cur != nil && !p.cur.appearOffline
	s.mu.Unlock()
	if !vis {
		return
	}
	s.pushPresenceToFriendsExcept(targetNum, excludeViewer)
}

// pushPresenceForRoomMembersExcept fans out room presence changes for every
// visible member in members to their online synced friends, skipping excludeViewer
// so the caller's own request reply (e.g. ROOM_JOINED / ACK) is never interleaved.
func (s *Server) pushPresenceForRoomMembersExcept(members []uint32, excludeViewer uint32) {
	for _, m := range members {
		s.pushPresenceIfVisibleExcept(m, excludeViewer)
	}
}

// pushRoomMembersPresenceToViewer delivers deferred presence pushes for visible
// room members who are friends of viewerNum, after viewerNum's own request reply.
func (s *Server) pushRoomMembersPresenceToViewer(members []uint32, viewerNum uint32) {
	if len(members) == 0 {
		return
	}
	s.mu.Lock()
	vp := s.players[viewerNum]
	synced := vp != nil && vp.cur != nil && vp.cur.friendsSynced
	s.mu.Unlock()
	if !synced {
		return
	}
	friendNums := s.st.FriendNumbers(viewerNum)
	if len(friendNums) == 0 {
		return
	}
	for _, m := range members {
		if m == viewerNum || !slices.Contains(friendNums, m) {
			continue
		}
		s.mu.Lock()
		mp := s.players[m]
		vis := mp != nil && mp.cur != nil && !mp.cur.appearOffline
		s.mu.Unlock()
		if !vis {
			continue
		}
		s.pushPresenceToViewer(m, viewerNum)
	}
}

// ---- request handlers (types 80, 82, 84, 86, 87, 89) ----------------------------

func (s *Server) handleFriendsSync(c *conn, f wire.Frame) bool {
	n := c.sess.Player.Number
	s.mu.Lock()
	c.friendsSynced = true
	s.mu.Unlock()

	friends, incoming, outgoing, privacy, ok := s.st.FriendsOf(n)
	if !ok {
		s.log.Count("friends_read_errors", 1)
		return false
	}

	var privacyFlags uint8
	if privacy.AppearOffline {
		privacyFlags |= wire.PrivacyAppearOffline
	}
	if privacy.RoomJoinPolicy == 1 {
		privacyFlags |= wire.PrivacyInviteOnlyRooms
	}

	if len(friends) > wire.MaxFriends {
		friends = friends[:wire.MaxFriends]
	}
	friendEntries := make([]wire.FriendEntry, 0, len(friends))
	for _, fr := range friends {
		friendEntries = append(friendEntries, s.buildFriendEntry(n, c.sess.BuildId, c.sess.CrossplayGroup, c.sess.Console, fr))
	}

	if len(incoming) > wire.MaxFriendReqs {
		incoming = incoming[:wire.MaxFriendReqs]
	}
	inEntries := make([]wire.FriendReqEntry, 0, len(incoming))
	for _, p := range incoming {
		inEntries = append(inEntries, wire.FriendReqEntry{Number: p.Number, Name: p.Name})
	}

	if len(outgoing) > wire.MaxFriendReqs {
		outgoing = outgoing[:wire.MaxFriendReqs]
	}
	outEntries := make([]wire.FriendReqEntry, 0, len(outgoing))
	for _, p := range outgoing {
		outEntries = append(outEntries, wire.FriendReqEntry{Number: p.Number, Name: p.Name})
	}

	activeInvites := s.rooms.ActiveInvitesFor(n)
	if len(activeInvites) > wire.MaxFriendInvites {
		activeInvites = activeInvites[:wire.MaxFriendInvites]
	}
	invEntries := make([]wire.FriendInviteEntry, 0, len(activeInvites))
	for _, inv := range activeInvites {
		invEntries = append(invEntries, wire.FriendInviteEntry{
			Sid:           inv.Sid,
			InviterNumber: inv.InviterNumber,
			InviterName:   inv.InviterName,
			PubSlots:      inv.Slots.PubSlots,
			PrivSlots:     inv.Slots.PrivSlots,
			FilledPub:     inv.Slots.FilledPub,
			FilledPriv:    inv.Slots.FilledPriv,
			EffectiveCap:  inv.Slots.EffectiveCap,
			ExpiresS:      inv.ExpiresS,
		})
	}

	return s.reply(c, wire.TypeFriendsState, wire.FriendsState{
		Req:          f.Seq,
		PrivacyFlags: privacyFlags,
		Friends:      friendEntries,
		Incoming:     inEntries,
		Outgoing:     outEntries,
		Invites:      invEntries,
	})
}

func (s *Server) handleFriendSearch(c *conn, f wire.Frame) bool {
	m, err := wire.UnmarshalFriendSearch(f.Body)
	if !s.okBody(err) {
		return false
	}
	isVisibleOnline := func(num uint32) bool {
		s.mu.Lock()
		p := s.players[num]
		vis := p != nil && p.cur != nil && !p.cur.appearOffline
		s.mu.Unlock()
		return vis
	}
	hits := s.st.SearchPlayers(c.sess.Player.Number, m.Prefix, isVisibleOnline)
	wireHits := make([]wire.FriendSearchHit, 0, len(hits))
	for _, h := range hits {
		wireHits = append(wireHits, wire.FriendSearchHit{
			Number:   h.Number,
			Name:     h.Name,
			Relation: h.Relation,
		})
	}
	return s.reply(c, wire.TypeFriendSearchResult, wire.FriendSearchResult{
		Req:  f.Seq,
		Hits: wireHits,
	})
}

func (s *Server) handleFriendAction(c *conn, f wire.Frame) bool {
	m, err := wire.UnmarshalFriendAction(f.Body)
	if !s.okBody(err) {
		return false
	}
	n := c.sess.Player.Number
	selfName := c.sess.Player.Name

	switch m.Op {
	case wire.FriendActionAcceptAll:
		accepted, _, err := s.st.AcceptAllRequests(n)
		if err != nil {
			s.log.Count("friend_action_errors", 1)
			s.log.Error("friend accept all", err)
			return false
		}
		for _, peer := range accepted {
			s.pushEventToPlayer(peer.Number, wire.FriendEventPush{
				Event:  wire.FriendEventReqAccepted,
				Number: n,
				Name:   selfName,
			})
			s.pushPresenceToViewer(n, peer.Number)
		}
		if !s.reply(c, wire.TypeFriendActionResult, wire.FriendActionResult{
			Req:    f.Seq,
			Status: wire.FriendActionStatusOk,
		}) {
			return false
		}
		for _, peer := range accepted {
			s.pushPresenceToViewer(peer.Number, n)
		}
		return true

	case wire.FriendActionDeclineAll:
		declined, err := s.st.DeclineAllRequests(n)
		if err != nil {
			s.log.Count("friend_action_errors", 1)
			s.log.Error("friend decline all", err)
			return false
		}
		for _, fromNum := range declined {
			s.pushEventToPlayer(fromNum, wire.FriendEventPush{
				Event:  wire.FriendEventReqDeclined,
				Number: n,
				Name:   selfName,
			})
		}
		return s.reply(c, wire.TypeFriendActionResult, wire.FriendActionResult{
			Req:    f.Seq,
			Status: wire.FriendActionStatusOk,
		})
	}

	var outcome store.FriendActionOutcome
	switch m.Op {
	case wire.FriendActionReqByName:
		outcome, err = s.st.SendFriendRequestByName(n, m.TargetName)
	case wire.FriendActionReqByNum:
		outcome, err = s.st.SendFriendRequest(n, m.TargetNumber)
	case wire.FriendActionAccept:
		outcome, err = s.st.AcceptFriendRequest(n, m.TargetNumber)
	case wire.FriendActionDecline:
		outcome, err = s.st.DeclineFriendRequest(n, m.TargetNumber)
	case wire.FriendActionCancel:
		outcome, err = s.st.CancelFriendRequest(n, m.TargetNumber)
	case wire.FriendActionRemove:
		outcome, err = s.st.RemoveFriend(n, m.TargetNumber)
	default:
		return s.reply(c, wire.TypeFriendActionResult, wire.FriendActionResult{
			Req:          f.Seq,
			Status:       wire.FriendActionStatusInvalid,
			TargetNumber: m.TargetNumber,
			TargetName:   m.TargetName,
		})
	}
	if err != nil {
		s.log.Count("friend_action_errors", 1)
		s.log.Error("friend action", err)
		return false
	}

	ok := outcome.Status == wire.FriendActionStatusOk || outcome.Status == wire.FriendActionStatusAutoAccepted
	formed := ok && (m.Op == wire.FriendActionAccept || outcome.Status == wire.FriendActionStatusAutoAccepted)
	if ok && outcome.PeerEvent != 0 {
		s.pushEventToPlayer(outcome.TargetNumber, wire.FriendEventPush{
			Event:  outcome.PeerEvent,
			Number: n,
			Name:   selfName,
		})
	}
	if formed {
		s.pushPresenceToViewer(n, outcome.TargetNumber)
	}
	if !s.reply(c, wire.TypeFriendActionResult, wire.FriendActionResult{
		Req:          f.Seq,
		Status:       outcome.Status,
		TargetNumber: outcome.TargetNumber,
		TargetName:   outcome.TargetName,
	}) {
		return false
	}
	if formed {
		s.pushPresenceToViewer(outcome.TargetNumber, n)
	}
	return true
}

func (s *Server) handlePresenceSet(c *conn, f wire.Frame) bool {
	m, err := wire.UnmarshalPresenceSet(f.Body)
	if !s.okBody(err) {
		return false
	}
	n := c.sess.Player.Number
	persist := (m.PrivacyFlags & wire.PrivacyPersistOptions) != 0
	var newAppear bool
	var newPolicy uint8
	if persist {
		newAppear = (m.PrivacyFlags & wire.PrivacyAppearOffline) != 0
		if (m.PrivacyFlags & wire.PrivacyInviteOnlyRooms) != 0 {
			newPolicy = 1
		}
		if err := s.st.SetPrivacy(n, store.PrivacyOptions{
			AppearOffline:  newAppear,
			RoomJoinPolicy: newPolicy,
		}); err != nil {
			s.log.Count("presence_write_errors", 1)
			s.log.Error("presence set", err)
			return false
		}
	}

	s.mu.Lock()
	oldActivity := c.activity
	oldAppear := c.appearOffline
	oldPolicy := c.roomJoinPolicy
	c.activity = m.Activity
	if persist {
		c.appearOffline = newAppear
		c.roomJoinPolicy = newPolicy
	} else {
		newAppear = oldAppear
		newPolicy = oldPolicy
	}
	s.mu.Unlock()

	appearChanged := oldAppear != newAppear
	activityChanged := oldActivity != m.Activity
	policyChanged := oldPolicy != newPolicy

	var hostingMembers []uint32
	if policyChanged {
		if info, inRoom := s.rooms.PlayerRoom(n); inRoom && !info.HostAbsent && info.HostNumber == n {
			_, _, hostingMembers, _ = s.rooms.MemberRoom(n)
		}
	}

	if appearChanged {
		// Transitioned online <-> appear-offline: always push n's new state.
		s.pushPresenceToFriends(n)
	} else if !newAppear && (activityChanged || len(hostingMembers) > 0) {
		// Visible player changed activity or changed room join policy while hosting.
		s.pushPresenceToFriends(n)
	}
	// If hosting and policy changed, other visible room members' InviteOnly flag changed too.
	for _, memberNum := range hostingMembers {
		if memberNum == n {
			continue
		}
		s.pushPresenceIfVisibleExcept(memberNum, n)
	}

	if !s.ack(c, f.Seq, StatusOk) {
		return false
	}
	if len(hostingMembers) > 0 {
		s.pushRoomMembersPresenceToViewer(hostingMembers, n)
	}
	return true
}

func (s *Server) handleFriendInvite(c *conn, f wire.Frame) bool {
	m, err := wire.UnmarshalFriendInvite(f.Body)
	if !s.okBody(err) {
		return false
	}
	n := c.sess.Player.Number
	info, inRoom := s.rooms.PlayerRoom(n)
	if !inRoom || info.Sid != m.Sid || info.HostAbsent {
		return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
			Req:    f.Seq,
			Status: wire.FriendInviteStatusNotInRoom,
		})
	}

	s.mu.Lock()
	inviterAppearOffline := c.appearOffline
	s.mu.Unlock()
	expiresS := uint16(rooms.InviteTTL / time.Second)

	friendNums := s.st.FriendNumbers(n)

	if m.TargetNumber != 0 {
		if !slices.Contains(friendNums, m.TargetNumber) {
			return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
				Req:    f.Seq,
				Status: wire.FriendInviteStatusNotFriend,
			})
		}
		s.mu.Lock()
		tp := s.players[m.TargetNumber]
		var targetConn *conn
		var targetVisible bool
		var targetSynced bool
		if tp != nil && tp.cur != nil && !tp.cur.appearOffline {
			targetVisible = true
			targetConn = tp.cur
			targetSynced = tp.cur.friendsSynced
		}
		s.mu.Unlock()
		if !targetVisible {
			return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
				Req:    f.Seq,
				Status: wire.FriendInviteStatusOffline,
			})
		}
		slots, st := s.rooms.Invite(n, c.sess.Player.Name, m.TargetNumber, m.Sid)
		wireSt := mapFriendInviteStatus(st)
		if st != rooms.StatusDone {
			return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
				Req:    f.Seq,
				Status: wireSt,
			})
		}
		if targetSynced {
			s.pushInviteToConn(targetConn, wire.FriendInviteEntry{
				Sid:           m.Sid,
				InviterNumber: n,
				InviterName:   c.sess.Player.Name,
				PubSlots:      slots.PubSlots,
				PrivSlots:     slots.PrivSlots,
				FilledPub:     slots.FilledPub,
				FilledPriv:    slots.FilledPriv,
				EffectiveCap:  slots.EffectiveCap,
				ExpiresS:      expiresS,
			})
			if !inviterAppearOffline {
				s.pushPresenceToViewer(n, m.TargetNumber)
			}
		}
		return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
			Req:       f.Seq,
			Status:    wire.FriendInviteStatusOk,
			SentCount: 1,
		})
	}

	// Invite all online friends (target_number == 0).
	if int(info.FilledPub)+int(info.FilledPriv) >= int(info.EffectiveCap) {
		return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
			Req:    f.Seq,
			Status: wire.FriendInviteStatusRoomFull,
		})
	}
	type candidate struct {
		num    uint32
		c      *conn
		synced bool
	}
	var cands []candidate
	s.mu.Lock()
	for _, fNum := range friendNums {
		if fp := s.players[fNum]; fp != nil && fp.cur != nil && !fp.cur.appearOffline {
			cands = append(cands, candidate{
				num:    fNum,
				c:      fp.cur,
				synced: fp.cur.friendsSynced,
			})
		}
	}
	s.mu.Unlock()

	var sentCount uint8
	var hitFull, hitNoRoom bool
	for _, cand := range cands {
		slots, st := s.rooms.Invite(n, c.sess.Player.Name, cand.num, m.Sid)
		if st == rooms.StatusFull {
			hitFull = true
			break
		}
		if st == rooms.StatusNoRoom {
			hitNoRoom = true
			break
		}
		if st != rooms.StatusDone {
			// Skip friends already in room or on cooldown.
			continue
		}
		if cand.synced {
			s.pushInviteToConn(cand.c, wire.FriendInviteEntry{
				Sid:           m.Sid,
				InviterNumber: n,
				InviterName:   c.sess.Player.Name,
				PubSlots:      slots.PubSlots,
				PrivSlots:     slots.PrivSlots,
				FilledPub:     slots.FilledPub,
				FilledPriv:    slots.FilledPriv,
				EffectiveCap:  slots.EffectiveCap,
				ExpiresS:      expiresS,
			})
			if !inviterAppearOffline {
				s.pushPresenceToViewer(n, cand.num)
			}
		}
		if sentCount < 255 {
			sentCount++
		}
	}
	if sentCount == 0 && hitFull {
		return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
			Req:    f.Seq,
			Status: wire.FriendInviteStatusRoomFull,
		})
	}
	if sentCount == 0 && hitNoRoom {
		return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
			Req:    f.Seq,
			Status: wire.FriendInviteStatusNotInRoom,
		})
	}
	return s.reply(c, wire.TypeFriendInviteResult, wire.FriendInviteResult{
		Req:       f.Seq,
		Status:    wire.FriendInviteStatusOk,
		SentCount: sentCount,
	})
}

func (s *Server) handleRoomLookup(c *conn, f wire.Frame) bool {
	m, err := wire.UnmarshalRoomLookup(f.Body)
	if !s.okBody(err) {
		return false
	}
	n := c.sess.Player.Number
	askerStages := s.playerStages(n)
	res := s.rooms.LookupFor(n, c.sess.BuildId, c.sess.CrossplayGroup, c.sess.Console, m.Sid, false, askerStages)
	inviteOnly := false
	if res.Status != rooms.StatusNoRoom && res.Slots.HostNumber != 0 {
		inviteOnly = s.hostInviteOnly(res.Slots.HostNumber)
		if inviteOnly {
			res = s.rooms.LookupFor(n, c.sess.BuildId, c.sess.CrossplayGroup, c.sess.Console, m.Sid, true, askerStages)
		}
	}
	wireSt := mapRoomLookupStatus(res.Status)
	var flags uint8
	if res.HasInvite {
		flags |= wire.LookupFlagHasInvite
	}
	if inviteOnly && res.Status != rooms.StatusNoRoom {
		flags |= wire.LookupFlagInviteOnly
	}
	var roomEntry *wire.RoomEntry
	if res.Status == rooms.StatusDone {
		flags |= wire.LookupFlagHasRoom
		l := res.Listing
		e := wire.RoomEntry{
			Sid:        l.Sid,
			HostNumber: l.HostNumber,
			Filled:     l.Filled,
			Total:      l.Total,
			HostRttMs:  s.hostRtt(l.HostNumber),
			Verdict:    l.Verdict,
			Record:     l.Record,
			Qos:        l.Qos,
		}
		roomEntry = &e
	}
	return s.reply(c, wire.TypeRoomLookupResult, wire.RoomLookupResult{
		Req:          f.Seq,
		Status:       wireSt,
		Flags:        flags,
		PubSlots:     res.Slots.PubSlots,
		PrivSlots:    res.Slots.PrivSlots,
		FilledPub:    res.Slots.FilledPub,
		FilledPriv:   res.Slots.FilledPriv,
		EffectiveCap: res.Slots.EffectiveCap,
		Room:         roomEntry,
	})
}
