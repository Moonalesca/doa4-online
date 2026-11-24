// Package store keeps the real-online server's players in one JSON file,
// <dir>/players.json (design 7.4, G5). The file holds two tables: "keys",
// a public key as 64 lower-case hex characters to a player number, and
// "players", a number (decimal string) to the player's record. A record holds
// no key, so a later password account can add a second way to the same number.
//
// Every save writes the whole file to players.json.tmp, fsyncs it and renames
// it over players.json; a leftover players.json.tmp is never read.
package store

import (
	"bytes"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"runtime"
	"strconv"
	"sync"
	"time"
)

const (
	fileName = "players.json"
	tmpName  = "players.json.tmp"

	// XuidBase + number is the player's xuid (WIRE.md W3).
	XuidBase uint64 = 0x0009000000000000
	// MaxNumber is the highest number ever issued (WIRE.md W3: 1 to 16,777,214).
	MaxNumber uint32 = 16777214
	// DefaultMaxPlayers is WIRE.md W4's "Players stored".
	DefaultMaxPlayers = 100000
	// maxNameLen is WIRE.md's str15.
	maxNameLen = 15
)

var (
	ErrClosed  = errors.New("store: closed")
	ErrCorrupt = errors.New("store: players.json cannot be used")
	ErrFull    = errors.New("store: player limit reached")
	ErrName    = errors.New("store: name empty or longer than 15 bytes")
)

// Player is what a sign-in returns.
type Player struct {
	Number uint32
	Xuid   uint64
	Name   string
}

// record is one entry of the "players" table. It never holds a key.
type record struct {
	Number  uint32 `json:"number"`
	Xuid    uint64 `json:"xuid"`
	Name    string `json:"name"`
	Created string `json:"created,omitempty"`
}

// fileData is players.json.
type fileData struct {
	LastNumber uint32             `json:"last_number"`
	Keys       map[string]uint32  `json:"keys"`
	Players    map[string]*record `json:"players"`
}

// Store is the player store. Every exported method takes mu for its whole body.
type Store struct {
	mu         sync.Mutex
	dir        string
	now        func() time.Time
	data       fileData
	maxPlayers int
	closed     bool

	syncDir     func(dir string) error // the step after the rename (tests replace it)
	syncErrs    int
	lastSyncErr error
}

// Open reads <dir>/players.json (creating dir when missing). A missing file is
// an empty store; a file that cannot be parsed or breaks a rule is an error
// and is left as it is.
func Open(dir string, now func() time.Time) (*Store, error) {
	if err := os.MkdirAll(dir, 0o700); err != nil {
		return nil, err
	}
	s := &Store{
		dir:        dir,
		now:        now,
		maxPlayers: DefaultMaxPlayers,
		syncDir:    syncDir,
		data:       fileData{Keys: map[string]uint32{}, Players: map[string]*record{}},
	}
	b, err := os.ReadFile(filepath.Join(dir, fileName))
	if errors.Is(err, os.ErrNotExist) {
		return s, nil
	}
	if err != nil {
		return nil, err
	}
	var d fileData
	dec := json.NewDecoder(bytes.NewReader(b))
	if err := dec.Decode(&d); err != nil {
		return nil, fmt.Errorf("%w: %s: %v", ErrCorrupt, fileName, err)
	}
	if dec.More() {
		return nil, fmt.Errorf("%w: %s: more than one JSON value", ErrCorrupt, fileName)
	}
	if err := validate(&d); err != nil {
		return nil, err
	}
	s.data = d
	return s, nil
}

func validNumber(n uint32) bool {
	return n >= 1 && n <= MaxNumber && n&0xFF != 0 && n&0xFF != 0xFF
}

func validate(d *fileData) error {
	if d.Keys == nil {
		d.Keys = map[string]uint32{}
	}
	if d.Players == nil {
		d.Players = map[string]*record{}
	}
	for k, r := range d.Players {
		if r == nil {
			return fmt.Errorf("%w: players[%s]: null", ErrCorrupt, k)
		}
		if !validNumber(r.Number) {
			return fmt.Errorf("%w: players[%s]: number %d is not one the server issues", ErrCorrupt, k, r.Number)
		}
		if k != strconv.FormatUint(uint64(r.Number), 10) {
			return fmt.Errorf("%w: players[%s]: holds number %d", ErrCorrupt, k, r.Number)
		}
		if r.Xuid != XuidBase+uint64(r.Number) {
			return fmt.Errorf("%w: players[%s]: xuid %#x, want %#x", ErrCorrupt, k, r.Xuid, XuidBase+uint64(r.Number))
		}
		if len(r.Name) == 0 || len(r.Name) > maxNameLen {
			return fmt.Errorf("%w: players[%s]: name of %d bytes", ErrCorrupt, k, len(r.Name))
		}
		if r.Number > d.LastNumber {
			return fmt.Errorf("%w: last_number %d is below players[%s]", ErrCorrupt, d.LastNumber, k)
		}
	}
	if d.LastNumber > MaxNumber {
		return fmt.Errorf("%w: last_number %d above %d", ErrCorrupt, d.LastNumber, MaxNumber)
	}
	for k, n := range d.Keys {
		if b, err := hex.DecodeString(k); err != nil || len(b) != 32 || hex.EncodeToString(b) != k {
			return fmt.Errorf("%w: keys: %q is not 64 lower-case hex characters", ErrCorrupt, k)
		}
		if _, ok := d.Players[strconv.FormatUint(uint64(n), 10)]; !ok {
			return fmt.Errorf("%w: keys: a key names player %d, which has no record", ErrCorrupt, n)
		}
	}
	return nil
}

// Close ends the store; later calls return ErrClosed. Every save was already
// complete when its call returned, so Close writes nothing.
func (s *Store) Close() error {
	s.mu.Lock()
	defer s.mu.Unlock()
	s.closed = true
	return nil
}

// MaxPlayers returns the player limit.
func (s *Store) MaxPlayers() int {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.maxPlayers
}

// SetMaxPlayers sets the player limit (WIRE.md W4 "Players stored").
func (s *Store) SetMaxPlayers(n int) {
	s.mu.Lock()
	defer s.mu.Unlock()
	s.maxPlayers = n
}

// nextNumber returns the number after last that the server may issue.
func nextNumber(last uint32) (uint32, bool) {
	for n := last + 1; n <= MaxNumber; n++ {
		if validNumber(n) {
			return n, true
		}
	}
	return 0, false
}

// SignIn returns the record of a known key, with its name set to name, or
// makes a new record for a new key. The change is saved before SignIn returns;
// a failed save leaves the store as it was.
func (s *Store) SignIn(pub [32]byte, name string) (Player, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.closed {
		return Player{}, ErrClosed
	}
	if len(name) == 0 || len(name) > maxNameLen {
		return Player{}, ErrName
	}
	hk := hex.EncodeToString(pub[:])
	if n, ok := s.data.Keys[hk]; ok {
		r := s.data.Players[strconv.FormatUint(uint64(n), 10)]
		if r.Name != name {
			old := r.Name
			r.Name = name
			if err := s.save(); err != nil {
				r.Name = old
				return Player{}, err
			}
		}
		return Player{Number: r.Number, Xuid: r.Xuid, Name: r.Name}, nil
	}
	if len(s.data.Players) >= s.maxPlayers {
		return Player{}, ErrFull
	}
	n, ok := nextNumber(s.data.LastNumber)
	if !ok {
		return Player{}, ErrFull
	}
	ns := strconv.FormatUint(uint64(n), 10)
	r := &record{Number: n, Xuid: XuidBase + uint64(n), Name: name, Created: s.now().UTC().Format(time.RFC3339)}
	oldLast := s.data.LastNumber
	s.data.LastNumber = n
	s.data.Keys[hk] = n
	s.data.Players[ns] = r
	if err := s.save(); err != nil {
		s.data.LastNumber = oldLast
		delete(s.data.Keys, hk)
		delete(s.data.Players, ns)
		return Player{}, err
	}
	return Player{Number: r.Number, Xuid: r.Xuid, Name: r.Name}, nil
}

// save writes the whole file to players.json.tmp, fsyncs it and renames it
// over players.json (os.Rename replaces an existing file on Windows too).
// It returns an error only when players.json was not changed, so a caller
// that rolls back on an error never disagrees with the file. The caller
// holds mu.
func (s *Store) save() error {
	b, err := json.MarshalIndent(&s.data, "", " ")
	if err != nil {
		return err
	}
	b = append(b, '\n')
	tmp := filepath.Join(s.dir, tmpName)
	f, err := os.OpenFile(tmp, os.O_WRONLY|os.O_CREATE|os.O_TRUNC, 0o600)
	if err != nil {
		return err
	}
	if _, err := f.Write(b); err != nil {
		f.Close()
		return err
	}
	if err := f.Sync(); err != nil {
		f.Close()
		return err
	}
	if err := f.Close(); err != nil {
		return err
	}
	if err := os.Rename(tmp, filepath.Join(s.dir, fileName)); err != nil {
		return err
	}
	// The rename is the commit: players.json now holds the change, so a
	// failure after it is not rolled back. It is counted for the server's
	// log (SyncErrors) instead of failing the call.
	if err := s.syncDir(s.dir); err != nil {
		s.syncErrs++
		s.lastSyncErr = err
	}
	return nil
}

// SyncErrors returns how many saves were committed (renamed) but could not
// be made durable afterwards, and the last such error.
func (s *Store) SyncErrors() (int, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.syncErrs, s.lastSyncErr
}

// syncDir makes the rename durable where the system allows it (a directory
// cannot be fsynced on Windows).
func syncDir(dir string) error {
	if runtime.GOOS == "windows" {
		return nil
	}
	d, err := os.Open(dir)
	if err != nil {
		return err
	}
	defer d.Close()
	return d.Sync()
}
