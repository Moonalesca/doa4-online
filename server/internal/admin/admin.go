// Package admin exposes a local Unix domain socket JSON-line server and client
// for zero-downtime player inspection and resets on d4ro-server.
package admin

import (
	"bufio"
	"bytes"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net"
	"os"
	"path/filepath"
	"runtime"
	"sync"
	"time"

	"d4ro/internal/promos"
	"d4ro/internal/store"
)

const (
	CmdResetPlayer   = "reset-player"
	CmdInspectPlayer = "inspect-player"

	maxLineBytes = 64 * 1024
	ioTimeout    = 10 * time.Second
)

// Logger records admin counters and errors without naming players or addresses.
type Logger interface {
	Count(name string, n int)
	Error(where string, err error)
}

type nopLog struct{}

func (nopLog) Count(string, int)   {}
func (nopLog) Error(string, error) {}

// Request is one JSON-line admin command.
type Request struct {
	Cmd      string  `json:"cmd"`
	Number   uint32  `json:"number"`
	SetGP    *int64  `json:"set_gp,omitempty"`
	SetCash  *uint64 `json:"set_cash,omitempty"`
	WipeShop bool    `json:"wipe_shop,omitempty"`
}

// Response is the JSON-line reply to an admin command.
type Response struct {
	Ok     bool                 `json:"ok"`
	Error  string               `json:"error,omitempty"`
	Kicked bool                 `json:"kicked,omitempty"`
	Player *store.InspectResult `json:"player,omitempty"`
}

// Deps supplies the live server dependencies used by admin commands.
type Deps struct {
	Store  *store.Store
	Promos *promos.Engine
	Kick   func(number uint32) bool
	Now    func() time.Time
	Log    Logger
}

// Server listens on a local Unix domain socket and executes admin commands.
type Server struct {
	deps     Deps
	sockPath string
	ln       net.Listener

	mu     sync.Mutex
	closed bool
	wg     sync.WaitGroup
}

// Listen removes any stale socket file at sockPath, binds a Unix domain socket
// (chmod 0660 on Unix), and starts serving admin requests in the background.
func Listen(sockPath string, deps Deps) (*Server, error) {
	if sockPath == "" {
		return nil, errors.New("admin: empty socket path")
	}
	if deps.Store == nil {
		return nil, errors.New("admin: nil store")
	}
	if deps.Now == nil {
		deps.Now = time.Now
	}
	if deps.Log == nil {
		deps.Log = nopLog{}
	}
	if err := os.MkdirAll(filepath.Dir(sockPath), 0o750); err != nil {
		return nil, fmt.Errorf("admin: mkdir %s: %w", filepath.Dir(sockPath), err)
	}
	if err := os.Remove(sockPath); err != nil && !errors.Is(err, os.ErrNotExist) {
		return nil, fmt.Errorf("admin: remove stale socket %s: %w", sockPath, err)
	}
	ln, err := net.Listen("unix", sockPath)
	if err != nil {
		return nil, fmt.Errorf("admin: listen %s: %w", sockPath, err)
	}
	if runtime.GOOS != "windows" {
		if err := os.Chmod(sockPath, 0o660); err != nil {
			_ = ln.Close()
			_ = os.Remove(sockPath)
			return nil, fmt.Errorf("admin: chmod %s: %w", sockPath, err)
		}
	}
	s := &Server{
		deps:     deps,
		sockPath: sockPath,
		ln:       ln,
	}
	s.wg.Add(1)
	go s.acceptLoop()
	return s, nil
}

// Addr returns the bound socket path.
func (s *Server) Addr() string { return s.sockPath }

// Close stops accepting connections, waits for active handlers, and removes the socket file.
func (s *Server) Close() error {
	s.mu.Lock()
	if s.closed {
		s.mu.Unlock()
		return nil
	}
	s.closed = true
	s.mu.Unlock()

	err := s.ln.Close()
	s.wg.Wait()
	_ = os.Remove(s.sockPath)
	return err
}

func (s *Server) acceptLoop() {
	defer s.wg.Done()
	for {
		c, err := s.ln.Accept()
		if err != nil {
			if errors.Is(err, net.ErrClosed) {
				return
			}
			s.mu.Lock()
			closed := s.closed
			s.mu.Unlock()
			if closed {
				return
			}
			s.deps.Log.Count("admin_accept_errors", 1)
			time.Sleep(50 * time.Millisecond)
			continue
		}
		s.wg.Add(1)
		go func(conn net.Conn) {
			defer s.wg.Done()
			s.handleConn(conn)
		}(c)
	}
}

func (s *Server) handleConn(conn net.Conn) {
	defer conn.Close()
	_ = conn.SetDeadline(time.Now().Add(ioTimeout))

	br := bufio.NewReader(io.LimitReader(conn, maxLineBytes))
	line, err := br.ReadBytes('\n')
	if err != nil && !errors.Is(err, io.EOF) {
		writeResponse(conn, Response{Error: err.Error()})
		return
	}
	line = bytes.TrimSpace(line)
	if len(line) == 0 {
		writeResponse(conn, Response{Error: "empty request"})
		return
	}

	var req Request
	dec := json.NewDecoder(bytes.NewReader(line))
	dec.DisallowUnknownFields()
	if err := dec.Decode(&req); err != nil {
		writeResponse(conn, Response{Error: fmt.Sprintf("invalid request: %v", err)})
		return
	}
	if dec.More() {
		writeResponse(conn, Response{Error: "trailing data after request"})
		return
	}

	writeResponse(conn, s.execute(req))
}

func (s *Server) execute(req Request) Response {
	switch req.Cmd {
	case CmdInspectPlayer:
		res, err := s.deps.Store.InspectPlayer(req.Number)
		if err != nil {
			return Response{Error: err.Error()}
		}
		return Response{Ok: true, Player: &res}

	case CmdResetPlayer:
		if req.SetGP == nil && req.SetCash == nil && !req.WipeShop {
			return Response{Error: "reset-player requires at least one of set_gp, set_cash, or wipe_shop"}
		}
		var activeKeys []string
		if req.WipeShop && s.deps.Promos != nil {
			activeKeys = s.deps.Promos.ActiveClaimKeys(s.deps.Now())
		}
		res, err := s.deps.Store.AdminResetPlayer(store.AdminResetOpts{
			Number:               req.Number,
			SetGP:                req.SetGP,
			SetCash:              req.SetCash,
			WipeShop:             req.WipeShop,
			ActivePromoClaimKeys: activeKeys,
		})
		if err != nil {
			s.deps.Log.Error("admin reset", err)
			return Response{Error: err.Error()}
		}
		kicked := false
		if s.deps.Kick != nil {
			kicked = s.deps.Kick(req.Number)
		}
		s.deps.Log.Count("admin_resets", 1)
		return Response{Ok: true, Kicked: kicked, Player: &res}

	default:
		return Response{Error: fmt.Sprintf("unknown cmd %q", req.Cmd)}
	}
}

func writeResponse(w io.Writer, resp Response) {
	b, err := json.Marshal(resp)
	if err != nil {
		b = []byte(`{"ok":false,"error":"marshal error"}`)
	}
	b = append(b, '\n')
	_, _ = w.Write(b)
}

// Call sends req to an admin Unix domain socket and decodes its Response.
func Call(sockPath string, req Request) (Response, error) {
	conn, err := net.DialTimeout("unix", sockPath, 5*time.Second)
	if err != nil {
		return Response{}, err
	}
	defer conn.Close()
	_ = conn.SetDeadline(time.Now().Add(ioTimeout))

	b, err := json.Marshal(req)
	if err != nil {
		return Response{}, err
	}
	b = append(b, '\n')
	if _, err := conn.Write(b); err != nil {
		return Response{}, err
	}

	br := bufio.NewReader(io.LimitReader(conn, 1<<20))
	line, err := br.ReadBytes('\n')
	if err != nil && !errors.Is(err, io.EOF) {
		return Response{}, err
	}
	line = bytes.TrimSpace(line)
	if len(line) == 0 {
		return Response{}, errors.New("admin: empty response")
	}
	var resp Response
	if err := json.Unmarshal(line, &resp); err != nil {
		return Response{}, fmt.Errorf("admin: decode response: %w", err)
	}
	return resp, nil
}
