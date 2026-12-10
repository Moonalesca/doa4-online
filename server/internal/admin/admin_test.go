package admin_test

import (
	"bytes"
	"crypto/ecdh"
	"crypto/ed25519"
	"crypto/rand"
	"io"
	"net"
	"os"
	"path/filepath"
	"testing"
	"time"

	"d4ro/internal/admin"
	"d4ro/internal/economy"
	"d4ro/internal/promos"
	"d4ro/internal/reqside"
	"d4ro/internal/rooms"
	"d4ro/internal/store"
	"d4ro/internal/wire"
)

func signInTCP(t *testing.T, addr string, srvPub ed25519.PublicKey, player ed25519.PrivateKey, name string) (net.Conn, wire.Welcome) {
	t.Helper()
	conn, err := net.DialTimeout("tcp4", addr, 5*time.Second)
	if err != nil {
		t.Fatalf("dial: %v", err)
	}
	t.Cleanup(func() { conn.Close() })
	eph, err := ecdh.X25519().GenerateKey(rand.Reader)
	if err != nil {
		t.Fatal(err)
	}
	h := wire.Hello{Proto: wire.Proto, BuildId: "m1-test"}
	copy(h.ClientEph[:], eph.PublicKey().Bytes())
	hb := h.Marshal()
	if err := wire.WriteFrame(conn, nil, wire.DirClient, wire.Frame{Type: wire.TypeHello, Seq: 1, Body: hb}); err != nil {
		t.Fatal(err)
	}
	cf, err := wire.ReadFrame(conn, nil, wire.DirServer, 1)
	if err != nil || cf.Type != wire.TypeChallenge {
		t.Fatalf("CHALLENGE: %+v %v", cf, err)
	}
	ch, err := wire.UnmarshalChallenge(cf.Body)
	if err != nil {
		t.Fatal(err)
	}
	key, tr, err := wire.SessionKey(eph.Bytes(), ch.ServerEph[:], hb, cf.Body)
	if err != nil {
		t.Fatal(err)
	}
	si := wire.Signin{Name: name}
	copy(si.Pubkey[:], player.Public().(ed25519.PublicKey))
	copy(si.Sig[:], ed25519.Sign(player, wire.SigninSignMsg(tr)))
	if err := wire.WriteFrame(conn, key[:], wire.DirClient, wire.Frame{Type: wire.TypeSignin, Seq: 2, Body: si.Marshal()}); err != nil {
		t.Fatal(err)
	}
	wf, err := wire.ReadFrame(conn, key[:], wire.DirServer, 2)
	if err != nil || wf.Type != wire.TypeWelcome {
		t.Fatalf("WELCOME: %+v %v", wf, err)
	}
	w, err := wire.UnmarshalWelcome(wf.Body)
	if err != nil {
		t.Fatal(err)
	}
	return conn, w
}

func TestAdminSocketInspectResetAndKick(t *testing.T) {
	now := time.Date(2026, 12, 5, 12, 0, 0, 0, time.UTC)
	clkNow := func() time.Time { return now }
	clkAfter := func(d time.Duration, f func()) func() bool { return time.AfterFunc(d, f).Stop }

	st, err := store.Open(t.TempDir(), clkNow)
	if err != nil {
		t.Fatalf("store.Open: %v", err)
	}
	defer st.Close()

	promoEng, err := promos.New(200, nil, []promos.Promo{
		{
			Id:       "holiday-2026",
			StartsAt: "2026-12-01T00:00:00Z",
			EndsAt:   "2027-01-08T00:00:00Z",
			ZackCash: 10000,
			LobbyId:  8,
		},
	})
	if err != nil {
		t.Fatalf("promos.New: %v", err)
	}

	priv := ed25519.NewKeyFromSeed(bytes.Repeat([]byte{0x5A}, 32))
	srvPub := priv.Public().(ed25519.PublicKey)
	srv, err := reqside.NewServer(reqside.ServeConfig{
		Handshake: reqside.Config{
			ServerKey:  priv,
			Builds:     []reqside.Build{{Id: "m1-test"}},
			UdpPort:    7400,
			HeartbeatS: 5,
			Sessions:   reqside.NewSessions(),
			Now:        clkNow,
			AfterFunc:  clkAfter,
		},
		Store:  st,
		Rooms:  rooms.Config{Expiry: 24 * time.Hour},
		Promos: promoEng,
	})
	if err != nil {
		t.Fatalf("reqside.NewServer: %v", err)
	}
	defer srv.Close()

	ln, err := net.Listen("tcp4", "127.0.0.1:0")
	if err != nil {
		t.Fatalf("tcp listen: %v", err)
	}
	defer ln.Close()
	go srv.Serve(ln)

	// Sign in player 1 over TCP so KickPlayer has an active session to disconnect.
	p1Key := ed25519.NewKeyFromSeed(bytes.Repeat([]byte{0x31}, 32))
	p1Conn, w := signInTCP(t, ln.Addr().String(), srvPub, p1Key, "TEARS")

	// Set GP & cash via AdminResetPlayer first so Tears starts inflated, then add lobby + old promo.
	gpInflated := int64(164078)
	cashInflated := uint64(500000)
	if _, err := st.AdminResetPlayer(store.AdminResetOpts{Number: w.Number, SetGP: &gpInflated, SetCash: &cashInflated}); err != nil {
		t.Fatal(err)
	}
	ownedWithLobby, err := economy.GrantLobbyBit(economy.DefaultOwned(), 8)
	if err != nil {
		t.Fatal(err)
	}
	ownedZ, err := economy.Compress(ownedWithLobby)
	if err != nil {
		t.Fatal(err)
	}
	if _, status, err := st.ApplyBuy(w.Number, wire.EconomyBuy{Cost: 0, IsFreeStarter: 1, OwnedZ: ownedZ}); err != nil || status != 0 {
		t.Fatalf("ApplyBuy setup: (%d, %v)", status, err)
	}
	if err := st.ClaimPromo(w.Number, "old-promo:popup"); err != nil {
		t.Fatal(err)
	}

	shortDir, err := os.MkdirTemp("", "d4")
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { os.RemoveAll(shortDir) })
	sockPath := filepath.Join(shortDir, "a.sock")
	if err := os.WriteFile(sockPath, []byte("stale"), 0o600); err != nil {
		t.Fatalf("write stale socket: %v", err)
	}

	adm, err := admin.Listen(sockPath, admin.Deps{
		Store:  st,
		Promos: promoEng,
		Kick:   srv.KickPlayer,
		Now:    clkNow,
	})
	if err != nil {
		t.Fatalf("admin.Listen: %v", err)
	}
	defer adm.Close()

	// 1. Inspect player over socket.
	resp, err := admin.Call(sockPath, admin.Request{Cmd: admin.CmdInspectPlayer, Number: w.Number})
	if err != nil || !resp.Ok || resp.Player == nil {
		t.Fatalf("inspect-player = (%+v, %v)", resp, err)
	}
	if resp.Player.Number != w.Number || resp.Player.Gp0f != 164078 || resp.Player.ZackCash != 500000 || resp.Player.OwnedLobbiesMask != (1<<8) {
		t.Fatalf("unexpected inspect before reset: %+v", resp.Player)
	}

	// 2. Inspect missing player returns structured error.
	miss, err := admin.Call(sockPath, admin.Request{Cmd: admin.CmdInspectPlayer, Number: 99999})
	if err != nil || miss.Ok || miss.Error == "" {
		t.Fatalf("inspect missing = (%+v, %v), want Ok=false", miss, err)
	}

	// 3. Reset player with -gp 10000 -cash 0 -wipe-shop; active TCP session must be kicked.
	gp10k := int64(10000)
	cash0 := uint64(0)
	resetResp, err := admin.Call(sockPath, admin.Request{
		Cmd:      admin.CmdResetPlayer,
		Number:   w.Number,
		SetGP:    &gp10k,
		SetCash:  &cash0,
		WipeShop: true,
	})
	if err != nil || !resetResp.Ok || !resetResp.Kicked || resetResp.Player == nil {
		t.Fatalf("reset-player = (%+v, %v)", resetResp, err)
	}
	pl := resetResp.Player
	if pl.Gp0f != 10000 || pl.ZackCash != 0 || !pl.Migrated || pl.ResetEpoch != 1 || !pl.ForceClearNewBadges || pl.OwnedLobbiesMask != 0 {
		t.Fatalf("reset player state mismatch: %+v", pl)
	}
	wantPromos := map[string]bool{"old-promo:popup": true, "holiday-2026:popup": true, "holiday-2026:lobby": true}
	for _, k := range pl.ClaimedPromos {
		delete(wantPromos, k)
	}
	if len(wantPromos) != 0 {
		t.Fatalf("reset ClaimedPromos = %v, missing %v", pl.ClaimedPromos, wantPromos)
	}

	// Verify active TCP connection was disconnected by KickPlayer.
	p1Conn.SetReadDeadline(time.Now().Add(2 * time.Second))
	var one [1]byte
	if n, err := p1Conn.Read(one[:]); n != 0 || err != io.EOF {
		t.Fatalf("kicked TCP conn Read = (%d, %v), want (0, EOF)", n, err)
	}

	// 4. Empty reset-player request is rejected cleanly.
	badReset, err := admin.Call(sockPath, admin.Request{Cmd: admin.CmdResetPlayer, Number: w.Number})
	if err != nil || badReset.Ok || badReset.Error == "" {
		t.Fatalf("empty reset = (%+v, %v), want Ok=false", badReset, err)
	}

	// 5. Unknown command is rejected cleanly.
	badCmd, err := admin.Call(sockPath, admin.Request{Cmd: "bogus"})
	if err != nil || badCmd.Ok || badCmd.Error == "" {
		t.Fatalf("unknown cmd = (%+v, %v), want Ok=false", badCmd, err)
	}

	// 6. Close removes the socket file.
	if err := adm.Close(); err != nil {
		t.Fatalf("adm.Close: %v", err)
	}
	if _, err := os.Stat(sockPath); !os.IsNotExist(err) {
		t.Fatalf("socket file still exists after Close: %v", err)
	}
}
