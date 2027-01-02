// Package rooms is the real-online server's room table (design 7.6, WIRE.md W1
// and W4): create, search, join, leave, delete, start, end, heartbeat, expiry and
// member snapshots. It holds no network state; the request side (plan Task 7)
// turns its answers into ROOM_* replies, MEMBERS and ROOM_GONE, and the UDP side
// (plan Task 6) asks it about membership by token (SameRoom).
//
// Locking: every exported method takes the table's mutex for its own body only.
// Config.Notify is called AFTER the mutex is released, with a snapshot copied
// under it, so a callback may call back into the table (and may block on a
// network write) without a deadlock or a stall of other callers. Because two
// changes on two goroutines can deliver their snapshots in either order, every
// Snapshot carries Version, from one table-wide counter that rises at every
// member-list change (so it also rises for a sid across a re-created room);
// a receiver drops a snapshot whose Version is not above the last it sent for
// that Sid. A room's removal (host Delete, Expire) advances the same counter and
// stamps it on every Gone it returns, so a MEMBERS still in flight when the room
// goes is older than its ROOM_GONE; Join returns its snapshot's Version, so the
// caller can see that a removal overtook the join (last seen for the sid above
// it: the join is answered as status 3, not "joined"). The Notify of a change is
// always delivered before the method that made the change returns (so a request
// handler that sends a reply after Join returns has already sent MEMBERS:
// WIRE.md's join order).
//
// Nothing here logs; a player is never named by address or name.
package rooms

import (
	"crypto/rand"
	"crypto/subtle"
	"d4ro/internal/wire"
	"io"
	"math"
	"slices"
	"sort"
	"strconv"
	"strings"
	"sync"
	"time"
)

// SlotKind identifies whether a room member occupies a public or private slot.
type SlotKind uint8

const (
	SlotPublic  SlotKind = 0
	SlotPrivate SlotKind = 1
)

// Status values: WIRE.md W1's ACK and reply status list, plus internal room
// statuses for friends/invites (mapped to wire codes by reqside).
const (
	StatusDone          uint8 = 0
	StatusRefused       uint8 = 2
	StatusNoRoom        uint8 = 3
	StatusFull          uint8 = 4
	StatusInRoom        uint8 = 5
	StatusNotHost       uint8 = 6
	StatusInviteOnly    uint8 = 8
	StatusAlreadyInRoom uint8 = 9
	StatusCooldown      uint8 = 10
	StatusPingTooHigh         uint8 = 11
	StatusProbeRequired       uint8 = 12
	StatusDoa2uStagesRequired uint8 = wire.StatusDoa2uStagesRequired
)

// Invite timings.
const (
	InviteTTL      = 5 * time.Minute
	InviteCooldown = 15 * time.Second
)

// ROOM_GONE reasons (WIRE.md W1).
const (
	ReasonExpired uint8 = 1
	ReasonDeleted uint8 = 2
)

// Verdicts (WIRE.md W1 `verdict`).
const (
	VerdictSame   uint8 = 1
	VerdictDiffer uint8 = 2
)

// Defaults: WIRE.md W4. DefaultMaxPerAddr: design 5.3 (server limits, Task 6)
// raised it from 2 to 4, so a household can host four rooms at once while
// taking all 64 rooms needs 16 addresses; a host's room outlives its
// connection until expiry, so this cap binds apart from the connection cap.
const (
	DefaultCap             = 2
	DefaultMaxRooms        = 64
	DefaultMaxPerAddr      = 4
	DefaultExpiry          = 15 * time.Second
	DefaultMigrationExpiry = 5 * time.Minute
	// MaxCap is what MEMBERS can carry (count 1 to 16).
	MaxCap = 16
	// tokenDraws bounds the redraws when the source repeats a live room's token.
	tokenDraws = 4
)

// Config holds the table's settings. A zero or negative number takes its
// default; Cap above MaxCap becomes MaxCap.
type Config struct {
	Cap             int            // members in a room (`room_cap`)
	MaxRooms        int            // rooms in total
	MaxPerAddr      int            // live rooms created from one source address key
	Expiry          time.Duration  // a hosted room expires when now - last heartbeat >= Expiry
	MigrationExpiry time.Duration  // a host-absent room expires when now - last host departure >= MigrationExpiry
	Notify          func(Snapshot) // called after every member-list change; nil = none
	Rand            io.Reader      // token source; nil = crypto/rand.Reader
}

// Member is a player as the table keeps it.
type Member struct {
	Number         uint32
	Xuid           uint64
	Name           string
	Build          string
	CrossplayGroup string
	Console        bool
	Fp             [32]byte
	HasFp          bool
	ConnType       uint8
	Stages         []wire.StageEntry
}

// RoomMember is a member in a snapshot, with the host flag (MEMBER flags bit 0).
type RoomMember struct {
	Member
	Host bool
}

// Snapshot is a room's member list at one change, host first, then joiners in
// the order they joined. Members is the snapshot's own slice.
//
// Expiry is set when Expire made the change: it checks every room in one call,
// so its Notify must return without waiting for any client.
type Snapshot struct {
	Sid     [8]byte
	Token   [16]byte
	Verdict uint8
	Version uint64
	Members []RoomMember
	Expiry  bool
}

// Listing is one ROOM_LIST entry without host_rtt_ms, which the request side
// fills from the host's own RTT_REPORT. Filled is the number of members the
// server holds; Total is the host's public + private slots (saturating at 255).
// Record and Qos are copies.
type Listing struct {
	Sid        [8]byte
	HostNumber uint32
	Filled     uint8
	Total      uint8
	Verdict    uint8
	Record     []byte
	Qos        []byte
}

// RoomSlotInfo summarizes a live room's public/private slot occupancy and state.
type RoomSlotInfo struct {
	Sid            [8]byte
	HostNumber     uint32
	Build          string
	Crossplay      bool
	CrossplayGroup string
	PubSlots       uint8
	PrivSlots      uint8
	FilledPub      uint8
	FilledPriv     uint8
	EffectiveCap   uint8
	Started        bool
	HostAbsent     bool
}

// ActiveInvite describes an unexpired invite grant for a player in a live room.
type ActiveInvite struct {
	Sid           [8]byte
	InviterNumber uint32
	InviterName   string
	Slots         RoomSlotInfo
	ExpiresS      uint16
}

// LookupResult is returned by Table.Lookup for direct room joins (ROOM_LOOKUP).
type LookupResult struct {
	Status    uint8
	Listing   Listing
	Slots     RoomSlotInfo
	HasInvite bool
}

// Gone names one player whose room was removed, for a ROOM_GONE. Version is the
// removal's place on the table-wide counter Snapshot.Version uses.
type Gone struct {
	Number  uint32
	Sid     [8]byte
	Reason  uint8
	Version uint64
}

// EvictedHost names a silent host evicted from a multi-player room on Expiry
// while the room stayed alive in hostAbsent state for remaining members.
type EvictedHost struct {
	Number  uint32
	Xuid    uint64
	Sid     [8]byte
	Token   [16]byte
	Version uint64
}

// ExpireResult holds both completely removed rooms (Gone) and silent hosts
// evicted from multi-player rooms that transitioned to hostAbsent.
type ExpireResult struct {
	Gone         []Gone
	EvictedHosts []EvictedHost
}

type roomEntryMember struct {
	Member
	slot SlotKind
}

type inviteGrant struct {
	inviter     uint32
	inviterName string
	sentAt      time.Time
	expiresAt   time.Time
}

type room struct {
	sid          [8]byte
	token        [16]byte
	addrKey      string
	build        string
	total        uint8
	pubSlots     uint8
	privSlots    uint8
	effectiveCap uint8
	record       []byte
	qos          []byte
	maxPingMs           uint16
	alpha152            bool
	doa2uStagesRequired bool
	crossplay           bool
	crossplayGroup      string
	requiredStages      []wire.StageEntry
	activeSharedStages  []wire.StageEntry
	members             []roomEntryMember // when !hostAbsent, members[0] is the host
	invites      map[uint32]inviteGrant
	hostAbsent   bool // true after host departs/expires with remaining members
	last         time.Time
	started      bool
	seq          uint64 // creation order, for Search
}

// Table is the room table.
type Table struct {
	mu       sync.RWMutex
	cfg      Config
	now      func() time.Time
	bySid    map[[8]byte]*room
	byToken  map[[16]byte]*room
	byPlayer map[uint32]*room
	perAddr  map[string]int
	seq      uint64
	version  uint64 // table-wide, so a re-created sid's snapshots still rise
}

// New makes an empty table.
func New(cfg Config, now func() time.Time) *Table {
	if cfg.Cap <= 0 {
		cfg.Cap = DefaultCap
	}
	if cfg.Cap > MaxCap {
		cfg.Cap = MaxCap
	}
	if cfg.MaxRooms <= 0 {
		cfg.MaxRooms = DefaultMaxRooms
	}
	if cfg.MaxPerAddr <= 0 {
		cfg.MaxPerAddr = DefaultMaxPerAddr
	}
	if cfg.Expiry <= 0 {
		cfg.Expiry = DefaultExpiry
	}
	if cfg.MigrationExpiry <= 0 {
		cfg.MigrationExpiry = DefaultMigrationExpiry
	}
	if cfg.Rand == nil {
		cfg.Rand = rand.Reader
	}
	return &Table{
		cfg:      cfg,
		now:      now,
		bySid:    map[[8]byte]*room{},
		byToken:  map[[16]byte]*room{},
		byPlayer: map[uint32]*room{},
		perAddr:  map[string]int{},
	}
}

// Settings returns the settings in use, defaults applied.
func (t *Table) Settings() Config {
	t.mu.RLock()
	defer t.mu.RUnlock()
	return t.cfg
}

// Why Create refused (deferred item R205 (2), review S4): the server counts
// each under room_create_refused_<cause>. "" when it did not refuse.
const (
	CauseInRoom  = "in_room"  // status 5: the host is in a room
	CauseTotal   = "total"    // status 2: MaxRooms rooms exist
	CausePerAddr = "per_addr" // status 2: MaxPerAddr rooms from this address exist
	CauseSid     = "sid"      // status 2: a live room has this sid
	CauseToken   = "token"    // status 2: a live room holds the given token
	CauseDraw    = "draw"     // status 2: no free token could be drawn
	CauseNoRoom  = "no_room"  // status 3: unknown sid or claimant not a member
	CauseHasHost  = "has_host" // status 2: room currently has a live host
	CauseMaxPing     = "max_ping"     // status 2: invalid rpo_max_ping value in record
	CauseAlpha152    = "alpha152"     // status 2: invalid rpo_alpha152 value in record
	CauseDoa2uStages = "doa2u_stages" // status 2: invalid rpo_doa2u_stages value or host has no stages
	CauseCrossplay   = "crossplay"    // status 2: invalid rpo_crossplay value, missing group, or non-vanilla option
)

// Create makes a room hosted by host. given non-nil (ROOM_CREATE has_token 1)
// makes the room take that token (plan D20); a token a live room holds is
// refused. Statuses: 0, 2 (a limit, a sid or token a live room holds, or no
// token could be drawn), 5 (host is in a room).
func (t *Table) Create(host Member, addrKey string, sid [8]byte, pub, priv uint8, given *[16]byte, record, qos []byte) (token [16]byte, status uint8) {
	token, status, _ = t.CreateWhy(host, addrKey, sid, pub, priv, given, record, qos, host.Stages)
	return token, status
}

// CreateWhy is Create that also names the cause of a refusal (a Cause*
// constant; "" on success). The checks run in this order: in_room, total,
// per_addr, sid, max_ping, alpha152, doa2u_stages, then token or draw.
func (t *Table) CreateWhy(host Member, addrKey string, sid [8]byte, pub, priv uint8, given *[16]byte, record, qos []byte, hostStages []wire.StageEntry) (token [16]byte, status uint8, cause string) {
	t.mu.Lock()
	if t.byPlayer[host.Number] != nil {
		t.mu.Unlock()
		return token, StatusInRoom, CauseInRoom
	}
	refuse := ""
	switch {
	case len(t.bySid) >= t.cfg.MaxRooms:
		refuse = CauseTotal
	case t.perAddr[addrKey] >= t.cfg.MaxPerAddr:
		refuse = CausePerAddr
	case t.bySid[sid] != nil:
		refuse = CauseSid
	}
	if refuse != "" {
		t.mu.Unlock()
		return token, StatusRefused, refuse
	}
	maxPing, ok := parseMaxPing(record)
	if !ok {
		t.mu.Unlock()
		return token, StatusRefused, CauseMaxPing
	}
	alpha152, ok := parseAlpha152(record)
	if !ok {
		t.mu.Unlock()
		return token, StatusRefused, CauseAlpha152
	}
	doa2uStages, ok := parseDoa2uStages(record)
	if !ok || (doa2uStages && len(hostStages) == 0) {
		t.mu.Unlock()
		return token, StatusRefused, CauseDoa2uStages
	}
	crossplay, ok := parseCrossplay(record)
	if !ok {
		t.mu.Unlock()
		return token, StatusRefused, CauseCrossplay
	}
	if host.Console {
		crossplay = true
	}
	var cpGroup string
	if crossplay {
		if host.CrossplayGroup == "" || alpha152 || doa2uStages {
			t.mu.Unlock()
			return token, StatusRefused, CauseCrossplay
		}
		cpGroup = host.CrossplayGroup
		maxPing = 0
	}
	var reqStages []wire.StageEntry
	if doa2uStages {
		reqStages = cloneStages(hostStages)
	}
	if given != nil {
		if t.byToken[*given] != nil {
			t.mu.Unlock()
			return token, StatusRefused, CauseToken
		}
		token = *given
	} else {
		ok := false
		for i := 0; i < tokenDraws && !ok; i++ {
			if _, err := io.ReadFull(t.cfg.Rand, token[:]); err != nil {
				break
			}
			ok = t.byToken[token] == nil
		}
		if !ok {
			t.mu.Unlock()
			return [16]byte{}, StatusRefused, CauseDraw
		}
	}
	pubSlots, privSlots, effectiveCap := clampSlots(pub, priv, t.cfg.Cap)
	total := int(pub) + int(priv)
	if total == 0 {
		total = int(effectiveCap)
	} else if total > 255 {
		total = 255
	}
	hostSlot := SlotPublic
	if pubSlots == 0 && privSlots > 0 {
		hostSlot = SlotPrivate
	}
	t.seq++
	r := &room{
		sid:          sid,
		token:        token,
		addrKey:      addrKey,
		build:        host.Build,
		total:        uint8(total),
		pubSlots:     pubSlots,
		privSlots:    privSlots,
		effectiveCap: effectiveCap,
		record:              withRoomAttrsRecord(record, maxPing, alpha152, doa2uStages, crossplay),
		qos:                 clone(qos),
		maxPingMs:           maxPing,
		alpha152:            alpha152,
		doa2uStagesRequired: doa2uStages,
		crossplay:           crossplay,
		crossplayGroup:      cpGroup,
		requiredStages:      reqStages,
		members:      []roomEntryMember{{Member: host, slot: hostSlot}},
		last:         t.now(),
		seq:          t.seq,
	}
	t.bySid[sid] = r
	t.byToken[token] = r
	t.byPlayer[host.Number] = r
	t.perAddr[addrKey]++
	snap := t.changed(r)
	t.mu.Unlock()
	t.notify(snap)
	return token, StatusDone, ""
}

// CanJoinRoom reports whether a player with (askerBuild, askerCrossplayGroup,
// askerConsole) is allowed to see and join a room with (roomBuild,
// roomCrossplayGroup, roomCrossplay).
//   - Crossplay rooms match exclusively by non-empty CrossplayGroup (both PC
//     and Xbox 360 clients in that group).
//   - Normal PC rooms match by exact Build and never admit console builds.
func CanJoinRoom(roomBuild, roomCrossplayGroup string, roomCrossplay bool,
	askerBuild, askerCrossplayGroup string, askerConsole bool) bool {
	if roomCrossplay {
		return roomCrossplayGroup != "" && askerCrossplayGroup == roomCrossplayGroup
	}
	return !askerConsole && roomBuild == askerBuild
}

// Search lists up to max rooms of the asker's build that the asker is not in
// and that have a public slot, taken or not (the user's rule, 2026-12-23): those
// the asker can enter now first, then the others, each group normal rooms ahead
// of special-rule rooms (alpha152 || doa2uStagesRequired || crossplay), oldest
// first within each group. A client whose Quick Match would offer a full one
// (freeOnly) gets those with a free public slot only. Returned Listing.Record
// carries rewritten live slot counts and appends rpo_doa2u_compat="0" when
// askerStages fails the room's active stage requirement.
func (t *Table) Search(asker uint32, build string, max int, askerStages []wire.StageEntry) []Listing {
	return t.SearchFor(asker, build, "", false, max, askerStages)
}

// SearchFor is Search that also honors crossplay groups and console isolation.
func (t *Table) SearchFor(asker uint32, build, crossplayGroup string, isConsole bool, max int, askerStages []wire.StageEntry) []Listing {
	t.mu.RLock()
	defer t.mu.RUnlock()
	if max <= 0 {
		return nil
	}
	now, onlyFree := t.now(), freeOnly(build)
	rs := make([]*room, 0, len(t.bySid))
	var full []*room
	for _, r := range t.bySid {
		if r.hostAbsent || !CanJoinRoom(r.build, r.crossplayGroup, r.crossplay, build, crossplayGroup, isConsole) ||
			r.pubSlots == 0 || r.has(asker) {
			continue
		}
		switch room := len(r.members) < int(r.effectiveCap); {
		case room && r.filledPub() < int(r.pubSlots), room && !onlyFree && r.hasValidInvite(asker, now):
			rs = append(rs, r)
		case !onlyFree:
			full = append(full, r)
		}
	}
	sortRooms := func(list []*room) {
		sort.Slice(list, func(i, j int) bool {
			specialI := list[i].alpha152 || list[i].doa2uStagesRequired || list[i].crossplay
			specialJ := list[j].alpha152 || list[j].doa2uStagesRequired || list[j].crossplay
			if specialI != specialJ {
				return !specialI
			}
			return list[i].seq < list[j].seq
		})
	}
	sortRooms(rs)
	sortRooms(full)
	rs = append(rs, full...)
	if len(rs) > max {
		rs = rs[:max]
	}
	out := make([]Listing, 0, len(rs))
	for _, r := range rs {
		l := r.listing()
		if req := r.joinStageRequirements(); len(req) > 0 && !HasMatchingStages(askerStages, req) {
			l.Record = withViewerCompatRecord(l.Record, false)
		}
		out = append(out, l)
	}
	return out
}

// freeOnly reports a released client up to 0.4.45: its game sorts the list by
// ping again and Quick Match offers the first room, full or not; later clients
// leave the full ones out there. A release's build id is its three numbers; any
// other id is not a release's and counts as later.
func freeOnly(build string) bool {
	parts := strings.Split(build, ".")
	v := make([]uint64, len(parts))
	for i, p := range parts {
		n, err := strconv.ParseUint(p, 10, 32)
		if err != nil {
			return false
		}
		v[i] = n
	}
	return len(v) == 3 && slices.Compare(v, []uint64{0, 4, 45}) <= 0
}

// Join adds m to the room sid. Statuses: 0, 2 (another build), 3, 4, 5.
// Invited players (valid unexpired invite in r.invites) prefer SlotPrivate and
// fall back to SlotPublic if private slots are full; uninvited players strictly
// require an open SlotPublic and never consume private slots.
// On success Notify has run before Join returns, and version is the Version of
// the snapshot it delivered (0 on a refusal).
func (t *Table) Join(m Member, sid [8]byte) (token [16]byte, status uint8, version uint64) {
	return t.join(m, sid, nil, false)
}

// JoinBypass is Join that atomically requires StatusProbeRequired (12) when the
// room has a maxPingMs cap and m does not hold a valid unexpired invite.
func (t *Table) JoinBypass(m Member, sid [8]byte) (token [16]byte, status uint8, version uint64) {
	return t.join(m, sid, nil, true)
}

// JoinWithToken joins sid when token matches the live room's 128-bit token
// (constant-time compare), bypassing maxPingMs probing. Because possession of
// the secret token proves prior room membership, an open private slot may be
// used when public slots are full.
func (t *Table) JoinWithToken(m Member, sid [8]byte, token [16]byte) ([16]byte, uint8, uint64) {
	return t.join(m, sid, &token, false)
}

func (t *Table) join(m Member, sid [8]byte, withToken *[16]byte, enforceMaxPing bool) (token [16]byte, status uint8, version uint64) {
	t.mu.Lock()
	if t.byPlayer[m.Number] != nil {
		t.mu.Unlock()
		return token, StatusInRoom, 0
	}
	r := t.bySid[sid]
	if r == nil || r.hostAbsent {
		t.mu.Unlock()
		return token, StatusNoRoom, 0
	}
	if !CanJoinRoom(r.build, r.crossplayGroup, r.crossplay, m.Build, m.CrossplayGroup, m.Console) {
		t.mu.Unlock()
		return token, StatusRefused, 0
	}
	if withToken != nil && subtle.ConstantTimeCompare(r.token[:], withToken[:]) != 1 {
		t.mu.Unlock()
		return token, StatusRefused, 0
	}
	if req := r.joinStageRequirements(); len(req) > 0 && !HasMatchingStages(m.Stages, req) {
		t.mu.Unlock()
		return token, StatusDoa2uStagesRequired, 0
	}
	if len(r.members) >= int(r.effectiveCap) {
		t.mu.Unlock()
		return token, StatusFull, 0
	}
	now := t.now()
	invited := false
	if r.invites != nil {
		if g, ok := r.invites[m.Number]; ok {
			if now.Before(g.expiresAt) {
				invited = true
			} else {
				delete(r.invites, m.Number)
			}
		}
	}
	var slot SlotKind
	switch {
	case withToken != nil:
		if invited {
			switch {
			case r.filledPriv() < int(r.privSlots):
				slot = SlotPrivate
			case r.filledPub() < int(r.pubSlots):
				slot = SlotPublic
			default:
				t.mu.Unlock()
				return token, StatusFull, 0
			}
			delete(r.invites, m.Number)
		} else if r.filledPub() < int(r.pubSlots) {
			slot = SlotPublic
		} else if r.filledPriv() < int(r.privSlots) {
			slot = SlotPrivate
		} else {
			t.mu.Unlock()
			return token, StatusFull, 0
		}
	case invited:
		switch {
		case r.filledPriv() < int(r.privSlots):
			slot = SlotPrivate
		case r.filledPub() < int(r.pubSlots):
			slot = SlotPublic
		default:
			t.mu.Unlock()
			return token, StatusFull, 0
		}
		delete(r.invites, m.Number)
	default:
		if r.filledPub() >= int(r.pubSlots) {
			t.mu.Unlock()
			return token, StatusFull, 0
		}
		if enforceMaxPing && r.maxPingMs > 0 && !m.Console {
			t.mu.Unlock()
			return token, StatusProbeRequired, 0
		}
		slot = SlotPublic
	}
	r.members = append(r.members, roomEntryMember{Member: m, slot: slot})
	t.byPlayer[m.Number] = r
	snap := t.changed(r)
	t.mu.Unlock()
	t.notify(snap)
	return snap.Token, StatusDone, snap.Version
}

// ProbeTarget returns the room's maxPingMs cap and active host number for
// pre-join probing. It returns bypass=true (maxPingMs=0) when the room has no
// cap, is hostAbsent, or joiner holds a valid unexpired invite.
func (t *Table) ProbeTarget(sid [8]byte, joiner uint32) (maxPingMs uint16, hostNumber uint32, bypass bool, status uint8) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil {
		return 0, 0, false, StatusNoRoom
	}
	if r.hostAbsent {
		return 0, 0, true, StatusDone
	}
	hostNumber = r.members[0].Number
	if r.maxPingMs == 0 || r.hasValidInvite(joiner, t.now()) {
		return 0, hostNumber, true, StatusDone
	}
	return r.maxPingMs, hostNumber, false, StatusDone
}

// SetConnType updates number's connection type inside its current live room and
// delivers a new Snapshot if it changed. Returns false when number is not in a
// room or already had connType.
func (t *Table) SetConnType(number uint32, connType uint8) bool {
	t.mu.Lock()
	r := t.byPlayer[number]
	if r == nil {
		t.mu.Unlock()
		return false
	}
	changed := false
	for i := range r.members {
		if r.members[i].Number == number {
			if r.members[i].ConnType != connType {
				r.members[i].ConnType = connType
				changed = true
			}
			break
		}
	}
	if !changed {
		t.mu.Unlock()
		return false
	}
	snap := t.changed(r)
	t.mu.Unlock()
	t.notify(snap)
	return true
}

// Claim promotes an existing member of a host-absent room to host in place,
// preserving sid, token, and remaining members. Statuses: 0, 2 (has_host or
// per_addr), 3 (no_room).
func (t *Table) Claim(claimer Member, addrKey string, sid [8]byte, pub, priv uint8, record, qos []byte) (token [16]byte, status uint8) {
	token, status, _ = t.ClaimWhy(claimer, addrKey, sid, pub, priv, record, qos)
	return token, status
}

// ClaimWhy is Claim that also names the refusal cause ("" on success).
func (t *Table) ClaimWhy(claimer Member, addrKey string, sid [8]byte, pub, priv uint8, record, qos []byte) (token [16]byte, status uint8, cause string) {
	t.mu.Lock()
	r := t.bySid[sid]
	if r == nil || !r.has(claimer.Number) {
		t.mu.Unlock()
		return token, StatusNoRoom, CauseNoRoom
	}
	if !r.hostAbsent {
		t.mu.Unlock()
		return token, StatusRefused, CauseHasHost
	}
	if t.perAddr[addrKey] >= t.cfg.MaxPerAddr {
		t.mu.Unlock()
		return token, StatusRefused, CausePerAddr
	}
	idx := -1
	for i, m := range r.members {
		if m.Number == claimer.Number {
			idx = i
			break
		}
	}
	slot := r.members[idx].slot
	if idx > 0 {
		copy(r.members[1:idx+1], r.members[0:idx])
	}
	r.members[0] = roomEntryMember{Member: claimer, slot: slot}
	r.hostAbsent = false
	r.addrKey = addrKey
	t.perAddr[addrKey]++
	r.pubSlots, r.privSlots, r.effectiveCap = clampSlots(pub, priv, t.cfg.Cap)
	total := int(pub) + int(priv)
	if total == 0 {
		total = int(r.effectiveCap)
	} else if total > 255 {
		total = 255
	}
	r.total = uint8(total)
	if r.crossplay {
		r.maxPingMs = 0
	}
	r.record = withRoomAttrsRecord(record, r.maxPingMs, r.alpha152, r.doa2uStagesRequired, r.crossplay)
	r.qos = clone(qos)
	r.last = t.now()
	snap := t.changed(r)
	t.mu.Unlock()
	t.notify(snap)
	return snap.Token, StatusDone, ""
}

// Invite grants inviteeNum a time-limited invite (InviteTTL) to sid on behalf
// of inviterNum (any current member of the live hosted room). Statuses:
// StatusDone, StatusNoRoom, StatusAlreadyInRoom, StatusFull, StatusCooldown.
func (t *Table) Invite(inviterNum uint32, inviterName string, inviteeNum uint32, sid [8]byte) (slots RoomSlotInfo, status uint8) {
	t.mu.Lock()
	defer t.mu.Unlock()
	r := t.bySid[sid]
	if r == nil || r.hostAbsent || !r.has(inviterNum) {
		return RoomSlotInfo{}, StatusNoRoom
	}
	info := r.slotInfo()
	if r.has(inviteeNum) {
		return info, StatusAlreadyInRoom
	}
	if len(r.members) >= int(r.effectiveCap) {
		return info, StatusFull
	}
	now := t.now()
	if r.invites != nil {
		if g, ok := r.invites[inviteeNum]; ok {
			if g.inviter == inviterNum && now.Sub(g.sentAt) < InviteCooldown {
				return info, StatusCooldown
			}
		}
		for k, g := range r.invites {
			if !now.Before(g.expiresAt) {
				delete(r.invites, k)
			}
		}
	} else {
		r.invites = map[uint32]inviteGrant{}
	}
	r.invites[inviteeNum] = inviteGrant{
		inviter:     inviterNum,
		inviterName: inviterName,
		sentAt:      now,
		expiresAt:   now.Add(InviteTTL),
	}
	return info, StatusDone
}

// Lookup resolves sid for a direct Friends-tab join (ROOM_LOOKUP).
// Statuses: StatusNoRoom, StatusRefused (build mismatch),
// StatusDoa2uStagesRequired, StatusInviteOnly, StatusFull, StatusDone.
func (t *Table) Lookup(asker uint32, build string, sid [8]byte, hostInviteOnly bool) LookupResult {
	return t.LookupWithStages(asker, build, sid, hostInviteOnly, nil)
}

// LookupWithStages is Lookup that also enforces the room's active DOA2U stage
// requirement against askerStages (even when asker holds a valid invite).
func (t *Table) LookupWithStages(asker uint32, build string, sid [8]byte, hostInviteOnly bool, askerStages []wire.StageEntry) LookupResult {
	return t.LookupFor(asker, build, "", false, sid, hostInviteOnly, askerStages)
}

// LookupFor is LookupWithStages that also honors crossplay groups and console isolation.
func (t *Table) LookupFor(asker uint32, build, crossplayGroup string, isConsole bool, sid [8]byte, hostInviteOnly bool, askerStages []wire.StageEntry) LookupResult {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil || r.hostAbsent {
		return LookupResult{Status: StatusNoRoom}
	}
	res := LookupResult{Slots: r.slotInfo()}
	if !CanJoinRoom(r.build, r.crossplayGroup, r.crossplay, build, crossplayGroup, isConsole) {
		res.Status = StatusRefused
		return res
	}
	invited := r.hasValidInvite(asker, t.now())
	if invited {
		res.HasInvite = true
	}
	if req := r.joinStageRequirements(); len(req) > 0 && !HasMatchingStages(askerStages, req) {
		res.Status = StatusDoa2uStagesRequired
		return res
	}
	if invited {
		if len(r.members) >= int(r.effectiveCap) {
			res.Status = StatusFull
			return res
		}
		res.Status = StatusDone
		res.Listing = r.listing()
		return res
	}
	if hostInviteOnly {
		res.Status = StatusInviteOnly
		return res
	}
	if r.filledPub() >= int(r.pubSlots) || len(r.members) >= int(r.effectiveCap) {
		res.Status = StatusFull
		return res
	}
	res.Status = StatusDone
	res.Listing = r.listing()
	return res
}

// PlayerRoom returns live slot info for the room num currently belongs to.
func (t *Table) PlayerRoom(num uint32) (RoomSlotInfo, bool) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.byPlayer[num]
	if r == nil {
		return RoomSlotInfo{}, false
	}
	return r.slotInfo(), true
}

// HasValidInvite reports whether num currently holds an unexpired invite to the
// live hosted room sid.
func (t *Table) HasValidInvite(sid [8]byte, num uint32) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil || r.hostAbsent {
		return false
	}
	return r.hasValidInvite(num, t.now())
}

// ActiveInvitesFor returns all unexpired invites across live non-hostAbsent
// rooms for num (in room creation order), pruning expired invite grants.
func (t *Table) ActiveInvitesFor(num uint32) []ActiveInvite {
	t.mu.Lock()
	defer t.mu.Unlock()
	now := t.now()
	type item struct {
		seq uint64
		inv ActiveInvite
	}
	var items []item
	for _, r := range t.bySid {
		if r.invites == nil {
			continue
		}
		g, ok := r.invites[num]
		if !ok {
			continue
		}
		if !now.Before(g.expiresAt) {
			delete(r.invites, num)
			continue
		}
		if r.hostAbsent {
			continue
		}
		rem := g.expiresAt.Sub(now)
		secs := (rem + time.Second - 1) / time.Second
		if secs < 1 {
			secs = 1
		}
		if secs > math.MaxUint16 {
			secs = math.MaxUint16
		}
		items = append(items, item{
			seq: r.seq,
			inv: ActiveInvite{
				Sid:           r.sid,
				InviterNumber: g.inviter,
				InviterName:   g.inviterName,
				Slots:         r.slotInfo(),
				ExpiresS:      uint16(secs),
			},
		})
	}
	if len(items) == 0 {
		return nil
	}
	sort.Slice(items, func(i, j int) bool { return items[i].seq < items[j].seq })
	out := make([]ActiveInvite, len(items))
	for i, it := range items {
		out[i] = it.inv
	}
	return out
}

// Leave: a joiner leaves the room (0). The host's ROOM_LEAVE changes nothing and
// answers 0: the game makes its leave call only on the host, when a member
// leaves, and the message cannot say which member (proof_code_seams.md:150);
// the joiner's own ROOM_DELETE or its drop takes it out. A non-member or an
// unknown sid: 3.
func (t *Table) Leave(number uint32, sid [8]byte) uint8 {
	st, _, _ := t.LeaveMember(number, sid)
	return st
}

// LeaveMember is Leave that also reports whether number was removed from sid
// (false when number is the active host, whose ROOM_LEAVE is a no-op) and the
// removal's Version when leaving emptied a host-absent room (else 0).
func (t *Table) LeaveMember(number uint32, sid [8]byte) (status uint8, left bool, removed uint64) {
	t.mu.Lock()
	r := t.bySid[sid]
	if r == nil || !r.has(number) {
		t.mu.Unlock()
		return StatusNoRoom, false, 0
	}
	if !r.hostAbsent && r.members[0].Number == number {
		t.mu.Unlock()
		return StatusDone, false, 0
	}
	if len(r.members) == 1 {
		v := t.removeRoom(r)
		t.mu.Unlock()
		return StatusDone, true, v
	}
	snap := t.removeMember(r, number)
	t.mu.Unlock()
	t.notify(snap)
	return StatusDone, true, 0
}

// Delete: by the active host of a multi-player room, only the host leaves and
// the room transitions to hostAbsent (notifying remaining members with Host=false);
// by the host of a solo room (or the last member of a hostAbsent room), the room
// is removed and removed returns the removal's Version; by a joiner (or one of
// multiple members of a hostAbsent room), only that member leaves.
func (t *Table) Delete(number uint32, sid [8]byte) (status uint8, gone []Gone, removed uint64) {
	t.mu.Lock()
	r := t.bySid[sid]
	if r == nil || !r.has(number) {
		t.mu.Unlock()
		return StatusNoRoom, nil, 0
	}
	if !r.hostAbsent && r.members[0].Number == number {
		if len(r.members) == 1 {
			v := t.removeRoom(r)
			t.mu.Unlock()
			return StatusDone, nil, v
		}
		snap := t.evictHost(r, t.now())
		t.mu.Unlock()
		t.notify(snap)
		return StatusDone, nil, 0
	}
	if len(r.members) == 1 {
		v := t.removeRoom(r)
		t.mu.Unlock()
		return StatusDone, nil, v
	}
	snap := t.removeMember(r, number)
	t.mu.Unlock()
	t.notify(snap)
	return StatusDone, nil, 0
}

// RoomOf returns the sid of the live room number is a member of.
func (t *Table) RoomOf(number uint32) ([8]byte, bool) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	if r := t.byPlayer[number]; r != nil {
		return r.sid, true
	}
	return [8]byte{}, false
}

// InAnyRoom reports whether number is currently a member of any live room.
func (t *Table) InAnyRoom(number uint32) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	return t.byPlayer[number] != nil
}

// MemberRoom returns the sid, token, and a fresh slice of member numbers for
// the live room number is currently in.
func (t *Table) MemberRoom(number uint32) (sid [8]byte, token [16]byte, members []uint32, ok bool) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.byPlayer[number]
	if r == nil {
		return sid, token, nil, false
	}
	members = make([]uint32, len(r.members))
	for i, m := range r.members {
		members[i] = m.Number
	}
	return r.sid, r.token, members, true
}

// MemberXuids returns a fresh slice of member XUIDs for the live room sid,
// or (nil, false) when sid is not live.
func (t *Table) MemberXuids(sid [8]byte) ([]uint64, bool) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil {
		return nil, false
	}
	xuids := make([]uint64, len(r.members))
	for i, m := range r.members {
		xuids[i] = m.Xuid
	}
	return xuids, true
}

// IsAlpha152 reports whether the live room sid has Alpha-152 enabled.
func (t *Table) IsAlpha152(sid [8]byte) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	return r != nil && r.alpha152
}

// IsDoa2uStagesRequired reports whether the live room sid requires DOA2U stages.
func (t *Table) IsDoa2uStagesRequired(sid [8]byte) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	return r != nil && r.doa2uStagesRequired
}

// IsCrossplay reports whether the live room sid is a crossplay room.
func (t *Table) IsCrossplay(sid [8]byte) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	return r != nil && r.crossplay
}

// ActiveSharedStages returns a copy of the optional-room active-bout stage lock
// for sid (nil if not locked or not live).
func (t *Table) ActiveSharedStages(sid [8]byte) []wire.StageEntry {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil || !r.started {
		return nil
	}
	return cloneStages(r.activeSharedStages)
}

// JoinStageRequirements returns a copy of the stage list a joiner must satisfy
// to enter sid (requiredStages when required, activeSharedStages during an
// active bout in an optional room, else nil).
func (t *Table) JoinStageRequirements(sid [8]byte) []wire.StageEntry {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.bySid[sid]
	if r == nil {
		return nil
	}
	return cloneStages(r.joinStageRequirements())
}

// Start marks the room's match as started. Statuses: 0 (host), 6 (a joiner), 3.
func (t *Table) Start(number uint32, sid [8]byte) uint8 {
	return t.StartWithStages(number, sid, nil)
}

// StartWithStages marks the room's match as started and, for optional rooms
// (!doa2uStagesRequired), atomically snapshots activeSharedStages as the
// intersection of memberStageLists until End or room removal.
func (t *Table) StartWithStages(number uint32, sid [8]byte, memberStageLists [][]wire.StageEntry) uint8 {
	t.mu.Lock()
	defer t.mu.Unlock()
	r := t.bySid[sid]
	if r == nil {
		return StatusNoRoom
	}
	if r.hostAbsent || r.members[0].Number != number {
		return StatusNotHost
	}
	r.started = true
	if !r.doa2uStagesRequired {
		r.activeSharedStages = IntersectStages(memberStageLists)
	} else {
		r.activeSharedStages = nil
	}
	return StatusDone
}

// End marks the room's match as ended and clears any optional-room active-bout
// stage lock. Statuses as Start.
func (t *Table) End(number uint32, sid [8]byte) uint8 {
	t.mu.Lock()
	defer t.mu.Unlock()
	r := t.bySid[sid]
	if r == nil {
		return StatusNoRoom
	}
	if r.hostAbsent || r.members[0].Number != number {
		return StatusNotHost
	}
	r.started = false
	r.activeSharedStages = nil
	return StatusDone
}

// Heartbeat keeps the room alive and, when qos is not empty, replaces its QoS
// data. filled is the host game's own count; the table's member count stays the
// one Search and Join use. Statuses: 0, 3 (unknown sid: the host re-creates,
// plan Review Focus 4), 6 (not the room's host, including a host-absent room).
func (t *Table) Heartbeat(number uint32, sid [8]byte, filled uint8, qos []byte) uint8 {
	t.mu.Lock()
	defer t.mu.Unlock()
	r := t.bySid[sid]
	if r == nil {
		return StatusNoRoom
	}
	if r.hostAbsent || r.members[0].Number != number {
		return StatusNotHost
	}
	r.last = t.now()
	if len(qos) > 0 {
		r.qos = clone(qos)
	}
	return StatusDone
}

// Expire checks every room in creation order:
//   - A hosted room with now - last >= Expiry: if solo, removes the room with
//     ReasonExpired; if multi-player, evicts only the silent host into
//     EvictedHosts, transitions the room to hostAbsent (resetting last to now),
//     and notifies remaining members after releasing t.mu.
//   - A host-absent room with now - last >= MigrationExpiry: removes the room
//     and returns each remaining member with ReasonDeleted.
func (t *Table) Expire() ExpireResult {
	t.mu.Lock()
	now := t.now()
	var old []*room
	for _, r := range t.bySid {
		if (!r.hostAbsent && now.Sub(r.last) >= t.cfg.Expiry) ||
			(r.hostAbsent && now.Sub(r.last) >= t.cfg.MigrationExpiry) {
			old = append(old, r)
		}
	}
	sort.Slice(old, func(i, j int) bool { return old[i].seq < old[j].seq })
	var res ExpireResult
	var snaps []Snapshot
	for _, r := range old {
		if r.hostAbsent {
			v := t.removeRoom(r)
			for _, m := range r.members {
				res.Gone = append(res.Gone, Gone{Number: m.Number, Sid: r.sid, Reason: ReasonDeleted, Version: v})
			}
			continue
		}
		if len(r.members) == 1 {
			v := t.removeRoom(r)
			res.Gone = append(res.Gone, Gone{Number: r.members[0].Number, Sid: r.sid, Reason: ReasonExpired, Version: v})
			continue
		}
		oldHost := r.members[0]
		snap := t.evictHost(r, now)
		snap.Expiry = true
		snaps = append(snaps, snap)
		res.EvictedHosts = append(res.EvictedHosts, EvictedHost{
			Number:  oldHost.Number,
			Xuid:    oldHost.Xuid,
			Sid:     r.sid,
			Token:   r.token,
			Version: snap.Version,
		})
	}
	t.mu.Unlock()
	for _, snap := range snaps {
		t.notify(snap)
	}
	return res
}

// DropPlayer is called when a player's session ends. A joiner (or any member
// of a host-absent room) leaves its room; an active host stays recorded until
// Expiry. When dropping empties a host-absent room, removed is the removal's
// Version (else 0).
func (t *Table) DropPlayer(number uint32) (sid [8]byte, removed uint64) {
	t.mu.Lock()
	r := t.byPlayer[number]
	if r == nil || (!r.hostAbsent && r.members[0].Number == number) {
		t.mu.Unlock()
		return [8]byte{}, 0
	}
	sid = r.sid
	if len(r.members) == 1 {
		v := t.removeRoom(r)
		t.mu.Unlock()
		return sid, v
	}
	snap := t.removeMember(r, number)
	t.mu.Unlock()
	t.notify(snap)
	return sid, 0
}

// SameRoom reports whether from and to are two different members of the live
// room holding token (the UDP side's RELAY rule).
func (t *Table) SameRoom(token [16]byte, from, to uint32) bool {
	t.mu.RLock()
	defer t.mu.RUnlock()
	r := t.byToken[token]
	return r != nil && from != to && r.has(from) && r.has(to)
}

// ---- under t.mu -----------------------------------------------------------------

func (r *room) has(number uint32) bool {
	for _, m := range r.members {
		if m.Number == number {
			return true
		}
	}
	return false
}

func (r *room) filledPub() int {
	n := 0
	for _, m := range r.members {
		if m.slot == SlotPublic {
			n++
		}
	}
	return n
}

func (r *room) filledPriv() int {
	n := 0
	for _, m := range r.members {
		if m.slot == SlotPrivate {
			n++
		}
	}
	return n
}

func (r *room) hasValidInvite(num uint32, now time.Time) bool {
	if r.invites == nil {
		return false
	}
	g, ok := r.invites[num]
	return ok && now.Before(g.expiresAt)
}

func (r *room) slotInfo() RoomSlotInfo {
	var hostNum uint32
	if !r.hostAbsent && len(r.members) > 0 {
		hostNum = r.members[0].Number
	}
	return RoomSlotInfo{
		Sid:            r.sid,
		HostNumber:     hostNum,
		Build:          r.build,
		Crossplay:      r.crossplay,
		CrossplayGroup: r.crossplayGroup,
		PubSlots:       r.pubSlots,
		PrivSlots:      r.privSlots,
		FilledPub:      uint8(r.filledPub()),
		FilledPriv:     uint8(r.filledPriv()),
		EffectiveCap:   r.effectiveCap,
		Started:        r.started,
		HostAbsent:     r.hostAbsent,
	}
}

func (r *room) joinStageRequirements() []wire.StageEntry {
	if r.doa2uStagesRequired {
		return r.requiredStages
	}
	if r.started && len(r.activeSharedStages) > 0 {
		return r.activeSharedStages
	}
	return nil
}

func (r *room) liveRecord() []byte {
	if len(r.record) == 0 {
		return clone(r.record)
	}
	rec, err := wire.DecodeRecord(r.record)
	if err != nil {
		return clone(r.record)
	}
	fp := r.filledPub()
	fr := r.filledPriv()
	openPub := int(r.pubSlots) - fp
	if openPub < 0 {
		openPub = 0
	}
	openPriv := int(r.privSlots) - fr
	if openPriv < 0 {
		openPriv = 0
	}
	rec["filled_public"] = strconv.Itoa(fp)
	rec["open_public"] = strconv.Itoa(openPub)
	rec["filled_private"] = strconv.Itoa(fr)
	rec["open_private"] = strconv.Itoa(openPriv)
	if r.maxPingMs > 0 {
		rec[maxPingRecordKey] = strconv.Itoa(int(r.maxPingMs))
	} else {
		delete(rec, maxPingRecordKey)
	}
	if r.alpha152 {
		rec[alpha152RecordKey] = "1"
	} else {
		delete(rec, alpha152RecordKey)
	}
	if r.doa2uStagesRequired {
		rec[doa2uStagesRecordKey] = "1"
	} else {
		delete(rec, doa2uStagesRecordKey)
	}
	delete(rec, doa2uCompatRecordKey)
	enc, err := wire.EncodeRecord(rec)
	if err != nil {
		return clone(r.record)
	}
	return enc
}

func (r *room) listing() Listing {
	return Listing{
		Sid:        r.sid,
		HostNumber: r.members[0].Number,
		Filled:     uint8(len(r.members)),
		Total:      r.total,
		Verdict:    verdict(r.members),
		Record:     r.liveRecord(),
		Qos:        clone(r.qos),
	}
}

// clampSlots applies Ruling PF-3: if pub+priv == 0, fall back to all-public at
// cap; if pub+priv > cap, preserve private slots first, but for the one public
// slot a host who asked for any keeps (else Search would hide the room), so
// pubSlots + privSlots == effectiveCap.
func clampSlots(pub, priv uint8, cap int) (pubSlots, privSlots, effectiveCap uint8) {
	if pub == 0 && priv == 0 {
		return uint8(cap), 0, uint8(cap)
	}
	if int(pub)+int(priv) <= cap {
		return pub, priv, pub + priv
	}
	p := min(int(priv), cap)
	if pub > 0 {
		p = min(p, cap-1)
	}
	return uint8(cap - p), uint8(p), uint8(cap)
}

// removeMember takes a non-host member out and returns the snapshot to notify.
func (t *Table) removeMember(r *room, number uint32) Snapshot {
	for i, m := range r.members {
		if m.Number == number {
			r.members = append(r.members[:i:i], r.members[i+1:]...)
			break
		}
	}
	delete(t.byPlayer, number)
	return t.changed(r)
}

// evictHost removes r.members[0] from a multi-player hosted room, releases its
// perAddr slot, marks the room hostAbsent, clears any optional-room
// activeSharedStages lock, resets r.last to now, and returns the snapshot for
// remaining members.
func (t *Table) evictHost(r *room, now time.Time) Snapshot {
	hostNum := r.members[0].Number
	r.members = append(r.members[:0:0], r.members[1:]...)
	delete(t.byPlayer, hostNum)
	if !r.hostAbsent {
		if t.perAddr[r.addrKey]--; t.perAddr[r.addrKey] <= 0 {
			delete(t.perAddr, r.addrKey)
		}
	}
	r.addrKey = ""
	r.hostAbsent = true
	r.activeSharedStages = nil
	r.last = now
	return t.changed(r)
}

// removeRoom takes the room out of every index and returns the Version of the
// removal (the table-wide counter, advanced). r.members is left as it was.
func (t *Table) removeRoom(r *room) uint64 {
	t.version++
	for _, m := range r.members {
		delete(t.byPlayer, m.Number)
	}
	r.activeSharedStages = nil
	delete(t.bySid, r.sid)
	delete(t.byToken, r.token)
	if !r.hostAbsent {
		if t.perAddr[r.addrKey]--; t.perAddr[r.addrKey] <= 0 {
			delete(t.perAddr, r.addrKey)
		}
	}
	return t.version
}

// changed records a member-list change and copies the snapshot to deliver.
func (t *Table) changed(r *room) Snapshot {
	t.version++
	ms := make([]RoomMember, len(r.members))
	for i, m := range r.members {
		ms[i] = RoomMember{Member: m.Member, Host: !r.hostAbsent && i == 0}
	}
	return Snapshot{Sid: r.sid, Token: r.token, Verdict: verdict(r.members), Version: t.version, Members: ms}
}

// ---- without t.mu ---------------------------------------------------------------

func (t *Table) notify(s Snapshot) {
	if t.cfg.Notify != nil {
		t.cfg.Notify(s)
	}
}

// verdict is 1 only when every member has a fingerprint and all are equal.
func verdict(ms []roomEntryMember) uint8 {
	for _, m := range ms {
		if !m.HasFp || m.Fp != ms[0].Fp {
			return VerdictDiffer
		}
	}
	return VerdictSame
}

const (
	maxPingRecordKey     = "rpo_max_ping"
	alpha152RecordKey    = "rpo_alpha152"
	doa2uStagesRecordKey = "rpo_doa2u_stages"
	doa2uCompatRecordKey = "rpo_doa2u_compat"
	crossplayRecordKey   = "rpo_crossplay"
)

// HasMatchingStages reports whether playerStages contains every (Name, Fingerprint)
// entry in required. Empty required matches any playerStages.
func HasMatchingStages(playerStages, required []wire.StageEntry) bool {
	if len(required) == 0 {
		return true
	}
	for _, req := range required {
		found := false
		for _, ps := range playerStages {
			if ps.Name == req.Name && ps.Fingerprint == req.Fingerprint {
				found = true
				break
			}
		}
		if !found {
			return false
		}
	}
	return true
}

// IntersectStages returns the sorted unique stage entries present with identical
// (Name, Fingerprint) in every list of memberStageLists. Returns nil if
// memberStageLists is empty or any list is empty.
func IntersectStages(memberStageLists [][]wire.StageEntry) []wire.StageEntry {
	if len(memberStageLists) == 0 {
		return nil
	}
	for _, list := range memberStageLists {
		if len(list) == 0 {
			return nil
		}
	}
	var out []wire.StageEntry
	for _, cand := range memberStageLists[0] {
		inAll := true
		for _, other := range memberStageLists[1:] {
			matched := false
			for _, oe := range other {
				if oe.Name == cand.Name && oe.Fingerprint == cand.Fingerprint {
					matched = true
					break
				}
			}
			if !matched {
				inAll = false
				break
			}
		}
		if inAll {
			out = append(out, cand)
		}
	}
	if len(out) == 0 {
		return nil
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Name < out[j].Name })
	dedup := out[:0]
	for _, e := range out {
		if len(dedup) > 0 && dedup[len(dedup)-1].Name == e.Name {
			continue
		}
		dedup = append(dedup, e)
	}
	return dedup
}

// parseMaxPing reads and validates the canonical rpo_max_ping value from an
// encoded room record. Non-record raw blobs and records omitting the key map to
// (0, true). When present, the value must be exactly "0", "50", "100", "150",
// or "200".
func parseMaxPing(record []byte) (uint16, bool) {
	if len(record) == 0 {
		return 0, true
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return 0, true
	}
	raw, ok := rec[maxPingRecordKey]
	if !ok {
		return 0, true
	}
	switch raw {
	case "0":
		return 0, true
	case "50":
		return 50, true
	case "100":
		return 100, true
	case "150":
		return 150, true
	case "200":
		return 200, true
	default:
		return 0, false
	}
}

// parseAlpha152 reads and validates the canonical rpo_alpha152 value from an
// encoded room record. Non-record raw blobs and records omitting the key map to
// (false, true). When present, the value must be exactly "0" or "1".
func parseAlpha152(record []byte) (bool, bool) {
	if len(record) == 0 {
		return false, true
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return false, true
	}
	raw, ok := rec[alpha152RecordKey]
	if !ok {
		return false, true
	}
	switch raw {
	case "0":
		return false, true
	case "1":
		return true, true
	default:
		return false, false
	}
}

// parseDoa2uStages reads and validates the canonical rpo_doa2u_stages value
// from an encoded room record. Non-record raw blobs and records omitting the
// key map to (false, true). When present, the value must be exactly "0" or "1".
func parseDoa2uStages(record []byte) (bool, bool) {
	if len(record) == 0 {
		return false, true
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return false, true
	}
	raw, ok := rec[doa2uStagesRecordKey]
	if !ok {
		return false, true
	}
	switch raw {
	case "0":
		return false, true
	case "1":
		return true, true
	default:
		return false, false
	}
}

// parseCrossplay reads and validates the canonical rpo_crossplay value from an
// encoded room record. Non-record raw blobs and records omitting the key map to
// (false, true). When present, the value must be exactly "0" or "1".
func parseCrossplay(record []byte) (bool, bool) {
	if len(record) == 0 {
		return false, true
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return false, true
	}
	raw, ok := rec[crossplayRecordKey]
	if !ok {
		return false, true
	}
	switch raw {
	case "0":
		return false, true
	case "1":
		return true, true
	default:
		return false, false
	}
}

// withRoomAttrsRecord returns a copy of record with canonical rpo_max_ping,
// rpo_alpha152, rpo_doa2u_stages, and rpo_crossplay entries (set when enabled,
// omitted when disabled) and always strips client-supplied rpo_doa2u_compat.
func withRoomAttrsRecord(record []byte, maxPingMs uint16, alpha152, doa2uStages, crossplay bool) []byte {
	if len(record) == 0 {
		if maxPingMs == 0 && !alpha152 && !doa2uStages && !crossplay {
			return clone(record)
		}
		rec := make(map[string]string, 4)
		if maxPingMs > 0 {
			rec[maxPingRecordKey] = strconv.Itoa(int(maxPingMs))
		}
		if alpha152 {
			rec[alpha152RecordKey] = "1"
		}
		if doa2uStages {
			rec[doa2uStagesRecordKey] = "1"
		}
		if crossplay {
			rec[crossplayRecordKey] = "1"
		}
		enc, err := wire.EncodeRecord(rec)
		if err != nil {
			return clone(record)
		}
		return enc
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return clone(record)
	}
	if maxPingMs == 0 && !alpha152 && !doa2uStages && !crossplay {
		_, hasPing := rec[maxPingRecordKey]
		_, hasAlpha := rec[alpha152RecordKey]
		_, hasStages := rec[doa2uStagesRecordKey]
		_, hasCompat := rec[doa2uCompatRecordKey]
		_, hasCrossplay := rec[crossplayRecordKey]
		if !hasPing && !hasAlpha && !hasStages && !hasCompat && !hasCrossplay {
			return clone(record)
		}
	}
	if maxPingMs == 0 {
		delete(rec, maxPingRecordKey)
	} else {
		rec[maxPingRecordKey] = strconv.Itoa(int(maxPingMs))
	}
	if !alpha152 {
		delete(rec, alpha152RecordKey)
	} else {
		rec[alpha152RecordKey] = "1"
	}
	if !doa2uStages {
		delete(rec, doa2uStagesRecordKey)
	} else {
		rec[doa2uStagesRecordKey] = "1"
	}
	if !crossplay {
		delete(rec, crossplayRecordKey)
	} else {
		rec[crossplayRecordKey] = "1"
	}
	delete(rec, doa2uCompatRecordKey)
	enc, err := wire.EncodeRecord(rec)
	if err != nil {
		return clone(record)
	}
	return enc
}

// withViewerCompatRecord annotates a ROOM_LIST entry's Record copy with
// rpo_doa2u_compat="0" when compat is false; returns record unchanged otherwise.
func withViewerCompatRecord(record []byte, compat bool) []byte {
	if compat {
		return record
	}
	if len(record) == 0 {
		enc, err := wire.EncodeRecord(map[string]string{doa2uCompatRecordKey: "0"})
		if err != nil {
			return record
		}
		return enc
	}
	rec, err := wire.DecodeRecord(record)
	if err != nil {
		return record
	}
	rec[doa2uCompatRecordKey] = "0"
	enc, err := wire.EncodeRecord(rec)
	if err != nil {
		return record
	}
	return enc
}

func cloneStages(s []wire.StageEntry) []wire.StageEntry {
	if len(s) == 0 {
		return nil
	}
	return slices.Clone(s)
}

func clone(b []byte) []byte {
	if b == nil {
		return nil
	}
	return append([]byte{}, b...)
}
