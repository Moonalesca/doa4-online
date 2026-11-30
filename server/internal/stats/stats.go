// Package stats holds the rules of the real-online server's stats (design 7.7,
// WIRE.md W1 shared pieces): how a STATS_WRITE's properties change a player's
// stored views, and how a board orders players. The game sends each
// property's rule (op) and each board's rating column, so nothing here knows
// the game's views (plan D2). The store (package store) keeps the values and
// calls these functions under its mutex.
package stats

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"math"
	"math/big"
	"sort"

	"d4ro/internal/wire"
)

// ACK statuses a stats write answers with (WIRE.md W1 "ACK and reply status").
const (
	StatusDone    uint8 = 0
	StatusAlready uint8 = 1 // a repeated write_id: success for the sender
	StatusRefused uint8 = 2
	// StatusNone goes with every non-nil error: not a WIRE.md status, so a
	// caller that reads the status before the error cannot ACK it (ledger R30;
	// 2 would make the game drop the write for good).
	StatusNone uint8 = 255
)

// PROP op and type values (WIRE.md W1 PROP).
const (
	OpSet  uint8 = 0
	OpSum  uint8 = 1
	Int32  uint8 = 1
	Int64  uint8 = 2
	Double uint8 = 3
)

// Bounds that keep every stored player readable through the wire: a VIEW holds
// at most 64 props (n_props) and a WELCOME or STATS at most 255 views (u8).
const (
	MaxProps = wire.MaxProps
	MaxViews = 255
)

// MaxPlayerProps bounds the props one player holds across all views so that
// a WELCOME carrying all of them, and a STATS answering any 255 distinct view
// ids, always fit one frame (wire.MaxFrameBody): a VIEW takes 5 bytes and a
// PROP 12, and up to 255 views each take their 5. Without it a player could
// store stats that make every later sign-in fail. 5350 = (65514 - 33 -
// 5*255) / 12, with 65514 the largest frame body and 33 a WELCOME without
// views; the worst WELCOME is then 65508 bytes and the worst STATS 65480
// (TestPlayerPropLimitKeepsRepliesInOneFrame derives both from the wire).
const MaxPlayerProps = 5350

// ErrRefused is the cause of every refused write; the error text says which rule.
var ErrRefused = errors.New("stats: write refused")

// Prop is one stored property: a PROP without its id (the map key) and its op
// (a stored value has none). In players.json it is {"type": t, "raw": "<16
// lower-case hex>"}.
type Prop struct {
	Type uint8
	Raw  [8]byte
}

type propJSON struct {
	Type uint8  `json:"type"`
	Raw  string `json:"raw"`
}

func (p Prop) MarshalJSON() ([]byte, error) {
	return json.Marshal(propJSON{Type: p.Type, Raw: hex.EncodeToString(p.Raw[:])})
}

func (p *Prop) UnmarshalJSON(b []byte) error {
	var j propJSON
	if err := json.Unmarshal(b, &j); err != nil {
		return err
	}
	r, err := hex.DecodeString(j.Raw)
	if err != nil || len(r) != 8 || hex.EncodeToString(r) != j.Raw {
		return fmt.Errorf("stats: raw %q is not 16 lower-case hex characters", j.Raw)
	}
	p.Type = j.Type
	copy(p.Raw[:], r)
	return nil
}

// Views is one player's stats: view id to prop id to value.
type Views map[uint32]map[uint16]Prop

// CheckProp says whether p is a value the server stores: type 1, 2 or 3, and
// for type 1 (int32) the high four bytes zero (WIRE.md: "the value in the low
// bytes, the rest zero").
func CheckProp(p Prop) error {
	switch p.Type {
	case Int32:
		if binary.LittleEndian.Uint32(p.Raw[4:]) != 0 {
			return fmt.Errorf("type 1 with non-zero high bytes")
		}
	case Int64, Double:
	default:
		return fmt.Errorf("type %d", p.Type)
	}
	return nil
}

// PropCount is the number of props a player holds across all views.
func PropCount(v Views) int {
	n := 0
	for _, props := range v {
		n += len(props)
	}
	return n
}

// Check validates a stored player's stats (players.json): at most 255 views,
// each with 1 to 64 valid props, MaxPlayerProps in all.
func Check(v Views) error {
	if len(v) > MaxViews {
		return fmt.Errorf("%d views, at most %d", len(v), MaxViews)
	}
	if n := PropCount(v); n > MaxPlayerProps {
		return fmt.Errorf("%d props in all, at most %d", n, MaxPlayerProps)
	}
	for id, props := range v {
		if len(props) == 0 {
			return fmt.Errorf("view %d holds no props", id)
		}
		if len(props) > MaxProps {
			return fmt.Errorf("view %d holds %d props, at most %d", id, len(props), MaxProps)
		}
		for pid, p := range props {
			if err := CheckProp(p); err != nil {
				return fmt.Errorf("view %d prop %d: %v", id, pid, err)
			}
		}
	}
	return nil
}

func i32(p Prop) int64 { return int64(int32(binary.LittleEndian.Uint32(p.Raw[:4]))) }
func i64(p Prop) int64 { return int64(binary.LittleEndian.Uint64(p.Raw[:])) }
func f64(p Prop) float64 {
	return math.Float64frombits(binary.LittleEndian.Uint64(p.Raw[:]))
}

func intProp(t uint8, v int64) (p Prop) {
	p.Type = t
	if t == Int32 {
		binary.LittleEndian.PutUint32(p.Raw[:4], uint32(int32(v)))
	} else {
		binary.LittleEndian.PutUint64(p.Raw[:], uint64(v))
	}
	return
}

func sum(cur, add Prop) (Prop, error) {
	if cur.Type != add.Type {
		return Prop{}, fmt.Errorf("sum of type %d onto a stored type %d", add.Type, cur.Type)
	}
	switch cur.Type {
	case Int32:
		s := i32(cur) + i32(add) // cannot overflow int64
		if s < math.MinInt32 || s > math.MaxInt32 {
			return Prop{}, fmt.Errorf("int32 sum %d + %d wraps", i32(cur), i32(add))
		}
		return intProp(Int32, s), nil
	case Int64:
		a, b := i64(cur), i64(add)
		s := a + b
		if (b > 0 && s < a) || (b < 0 && s > a) {
			return Prop{}, fmt.Errorf("int64 sum %d + %d wraps", a, b)
		}
		return intProp(Int64, s), nil
	default: // Double
		var p Prop
		p.Type = Double
		binary.LittleEndian.PutUint64(p.Raw[:], math.Float64bits(f64(cur)+f64(add)))
		return p, nil
	}
}

// Apply returns the stats after every PROP of in is applied to cur in order,
// or an error wrapping ErrRefused and no change at all. cur is never modified:
// the result shares only the views in doesn't touch. A set replaces type and
// value; a sum on a missing property stores the added value; a sum on type 1
// or 2 refuses wrap-around; a sum on type 3 adds as a double; a sum whose type
// differs from the stored one is refused. A view with 0 props changes nothing.
// A prop named more than once in one VIEW counts once: only its last copy is
// applied, with that copy's op (ledger R32, as the proof's store and
// xsession do); every copy must still be valid. Two VIEWs of one view id in
// one write apply in turn.
func Apply(cur Views, in []wire.View) (Views, error) {
	out := Views{}
	for id, props := range cur {
		out[id] = props
	}
	copied := map[uint32]bool{}
	for _, v := range in {
		if len(v.Props) > MaxProps {
			return nil, fmt.Errorf("%w: view %d carries %d props", ErrRefused, v.ViewId, len(v.Props))
		}
		last := make(map[uint16]int, len(v.Props))
		for i, wp := range v.Props {
			last[wp.PropId] = i
		}
		for i, wp := range v.Props {
			p := Prop{Type: wp.Type, Raw: wp.Raw}
			if wp.Op != OpSet && wp.Op != OpSum {
				return nil, fmt.Errorf("%w: view %d prop %d: op %d", ErrRefused, v.ViewId, wp.PropId, wp.Op)
			}
			if err := CheckProp(p); err != nil {
				return nil, fmt.Errorf("%w: view %d prop %d: %v", ErrRefused, v.ViewId, wp.PropId, err)
			}
			if last[wp.PropId] != i {
				continue // a later copy in this VIEW replaces this one
			}
			if !copied[v.ViewId] {
				m := make(map[uint16]Prop, len(out[v.ViewId])+len(v.Props))
				for k, x := range out[v.ViewId] {
					m[k] = x
				}
				out[v.ViewId] = m
				copied[v.ViewId] = true
			}
			m := out[v.ViewId]
			if old, ok := m[wp.PropId]; ok && wp.Op == OpSum {
				s, err := sum(old, p)
				if err != nil {
					return nil, fmt.Errorf("%w: view %d prop %d: %v", ErrRefused, v.ViewId, wp.PropId, err)
				}
				p = s
			}
			m[wp.PropId] = p
		}
	}
	for id := range copied {
		if n := len(out[id]); n > MaxProps {
			return nil, fmt.Errorf("%w: view %d would hold %d props, at most %d", ErrRefused, id, n, MaxProps)
		}
	}
	if len(out) > MaxViews {
		return nil, fmt.Errorf("%w: the player would hold %d views, at most %d", ErrRefused, len(out), MaxViews)
	}
	if n := PropCount(out); n > MaxPlayerProps {
		return nil, fmt.Errorf("%w: the player would hold %d props in all, at most %d", ErrRefused, n, MaxPlayerProps)
	}
	if len(out) == 0 {
		return nil, nil
	}
	return out, nil
}

// WireView returns a stored view as a VIEW: props sorted by id, op 0. A nil
// map gives a view with 0 props ("no row").
func WireView(id uint32, props map[uint16]Prop) wire.View {
	v := wire.View{ViewId: id}
	if len(props) == 0 {
		return v
	}
	ids := make([]int, 0, len(props))
	for pid := range props {
		ids = append(ids, int(pid))
	}
	sort.Ints(ids)
	v.Props = make([]wire.Prop, len(ids))
	for i, pid := range ids {
		p := props[uint16(pid)]
		v.Props[i] = wire.Prop{PropId: uint16(pid), Op: 0, Type: p.Type, Raw: p.Raw}
	}
	return v
}

// Compare orders two rating values: -1 when a is below b, 0 equal, 1 above.
// Types 1 and 2 are signed integers, type 3 a double; values of different
// types compare by their exact numeric value. NaN is below every number and
// equal to another NaN.
func Compare(a, b Prop) int {
	af, bf := a.Type == Double, b.Type == Double
	if !af && !bf {
		x, y := intValue(a), intValue(b)
		switch {
		case x < y:
			return -1
		case x > y:
			return 1
		}
		return 0
	}
	an, bn := af && math.IsNaN(f64(a)), bf && math.IsNaN(f64(b))
	switch {
	case an && bn:
		return 0
	case an:
		return -1
	case bn:
		return 1
	}
	return exact(a).Cmp(exact(b))
}

func intValue(p Prop) int64 {
	if p.Type == Int32 {
		return i32(p)
	}
	return i64(p)
}

func exact(p Prop) *big.Float {
	if p.Type == Double {
		return new(big.Float).SetFloat64(f64(p)) // exact; NaN handled by the caller
	}
	return new(big.Float).SetInt64(intValue(p))
}

// Entry is one player on a board.
type Entry struct {
	Number uint32
	Rating Prop
}

// SortBoard orders entries for a board: rating descending, ties by the lower
// player number. Rank = index + 1.
func SortBoard(es []Entry) {
	sort.Slice(es, func(i, j int) bool {
		if c := Compare(es[i].Rating, es[j].Rating); c != 0 {
			return c > 0
		}
		return es[i].Number < es[j].Number
	})
}

// Board modes (BOARD_READ mode).
const (
	ModeFromRank uint8 = 0
	ModeAround   uint8 = 1
)

// PageStart returns the first rank of the page a BOARD_READ asks for, or 0
// for an empty page. total is the board's size; ownRank is the asked player's
// rank (0 when not on the board). Mode 0 starts at startRank (0 read as 1);
// mode 1 returns the page of rows rows that holds ownRank (pages start at 1,
// 1+rows, 1+2*rows ...). A rows value outside 1 to 10, any other mode, a
// start past the end and an absent player give an empty page.
func PageStart(mode uint8, startRank uint32, ownRank uint32, rows int, total uint32) uint32 {
	if rows < 1 || rows > wire.MaxBoardRows {
		return 0
	}
	var start uint32
	switch mode {
	case ModeFromRank:
		start = startRank
		if start == 0 {
			start = 1
		}
	case ModeAround:
		if ownRank == 0 {
			return 0
		}
		start = (ownRank-1)/uint32(rows)*uint32(rows) + 1
	default:
		return 0
	}
	if start > total {
		return 0
	}
	return start
}
