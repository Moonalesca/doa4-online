package app

import (
	"bytes"
	"crypto/ed25519"
	"encoding/hex"
	"net"
	"os"
	"path/filepath"
	"reflect"
	"strconv"
	"strings"
	"testing"
	"time"
	"unicode"

	"d4ro/internal/reqside"
	"d4ro/internal/udpside"
)

// snake is the snake_case of a Go field name (TcpReqRate -> tcp_req_rate).
func snake(s string) string {
	var b strings.Builder
	for i, r := range s {
		if unicode.IsUpper(r) {
			if i > 0 {
				b.WriteByte('_')
			}
			r = unicode.ToLower(r)
		}
		b.WriteRune(r)
	}
	return b.String()
}

// Every key is the snake_case of its Go field (ledger R49).
func TestSettingKeysAreSnakeCaseOfFields(t *testing.T) {
	ty := reflect.TypeOf(Settings{})
	for i := 0; i < ty.NumField(); i++ {
		f := ty.Field(i)
		if got, want := f.Tag.Get("json"), snake(f.Name); got != want {
			t.Errorf("field %s has key %q, want %q", f.Name, got, want)
		}
	}
	if snake("UdpMaxHelloSources") != "udp_max_hello_sources" {
		t.Fatalf("snake helper is wrong")
	}
}

// Each W4 default, written here from WIRE.md W4 (and W2's 45 s forget), and
// the values the components end up with when the program starts on defaults.
func TestDefaultsAreW4(t *testing.T) {
	d := Defaults()
	want := Settings{
		ListenTcp: "127.0.0.1:7400", ListenUdp: "127.0.0.1:7400", DataDir: "data", KeyFile: "server.key",
		RoomCap: 2, MaxRooms: 64, MaxRoomsPerAddr: 2, RoomExpiryS: 15,
		TcpConnsPerAddr: 4, TcpConns: 256, TcpReqRate: 50, TcpReqBurst: 100, TcpIdleS: 60, TcpPingS: 20,
		UdpHelloRate: 10, UdpHelloBurst: 10, UdpRelayRate: 240, UdpRelayBurst: 480, UdpForgetS: 45, UdpMaxHelloSources: 65536,
		HandshakeS: 5, MaxPlayers: 100000, HeartbeatS: 5, DebugDelayMs: 0,
	}
	if !reflect.DeepEqual(d, want) {
		t.Fatalf("Defaults() = %+v\nwant       %+v", d, want)
	}
	if got := UdpLimits(d); got != (udpside.Limits{HelloRate: 10, HelloBurst: 10, RelayRate: 240, RelayBurst: 480,
		ForgetAfter: 45 * time.Second, MaxHelloSources: 65536}) {
		t.Errorf("UdpLimits(defaults) = %+v", got)
	}

	// Started on defaults (bound to port 0): the components hold the W4 values.
	dir := t.TempDir()
	if _, err := Keygen(dir); err != nil {
		t.Fatal(err)
	}
	st := d
	st.ListenTcp, st.ListenUdp = "127.0.0.1:0", "127.0.0.1:0"
	st.DataDir, st.KeyFile = filepath.Join(dir, "data"), filepath.Join(dir, "server.key")
	var log bytes.Buffer
	r, err := Start(st, &log)
	if err != nil {
		t.Fatal(err)
	}
	defer r.Close()
	if got := r.Server().Limits(); got != (reqside.TcpLimits{ConnsPerAddr: 4, Conns: 256, ReqRate: 50, ReqBurst: 100,
		Idle: 60 * time.Second, PingAfter: 20 * time.Second, WriteStall: reqside.DefaultWriteStall,
		JoinerGrace: 30 * time.Second, ExpireEvery: time.Second}) {
		t.Errorf("TCP limits in use %+v", got)
	}
	rc := r.Server().Rooms().Settings()
	if rc.Cap != 2 || rc.MaxRooms != 64 || rc.MaxPerAddr != 2 || rc.Expiry != 15*time.Second {
		t.Errorf("room settings in use %+v", rc)
	}
}

// Every setting reaches its component: each is set to a value no default has,
// so a value left out of the wiring (and defaulted downstream) shows.
func TestSettingsReachComponents(t *testing.T) {
	dir := t.TempDir()
	if _, err := Keygen(dir); err != nil {
		t.Fatal(err)
	}
	st := Settings{
		ListenTcp: "127.0.0.1:0", ListenUdp: "127.0.0.1:0", DataDir: filepath.Join(dir, "data"), KeyFile: filepath.Join(dir, "server.key"),
		Builds:  []Build{{Id: "m1-a"}, {Id: "m1-old", RefuseText: "Update."}},
		RoomCap: 3, MaxRooms: 65, MaxRoomsPerAddr: 3, RoomExpiryS: 16,
		TcpConnsPerAddr: 5, TcpConns: 257, TcpReqRate: 51, TcpReqBurst: 101, TcpIdleS: 61, TcpPingS: 21,
		UdpHelloRate: 11, UdpHelloBurst: 12, UdpRelayRate: 241, UdpRelayBurst: 481, UdpForgetS: 46, UdpMaxHelloSources: 65537,
		HandshakeS: 6, MaxPlayers: 100001, HeartbeatS: 7,
	}
	if got := UdpLimits(st); got != (udpside.Limits{HelloRate: 11, HelloBurst: 12, RelayRate: 241, RelayBurst: 481,
		ForgetAfter: 46 * time.Second, MaxHelloSources: 65537}) {
		t.Errorf("UdpLimits = %+v", got)
	}
	var log bytes.Buffer
	r, err := Start(st, &log)
	if err != nil {
		t.Fatal(err)
	}
	defer r.Close()
	if got := r.Server().Limits(); got != (reqside.TcpLimits{ConnsPerAddr: 5, Conns: 257, ReqRate: 51, ReqBurst: 101,
		Idle: 61 * time.Second, PingAfter: 21 * time.Second, WriteStall: reqside.DefaultWriteStall,
		JoinerGrace: 30 * time.Second, ExpireEvery: time.Second}) {
		t.Errorf("TCP limits in use %+v", got)
	}
	if rc := r.Server().Rooms().Settings(); rc.Cap != 3 || rc.MaxRooms != 65 || rc.MaxPerAddr != 3 || rc.Expiry != 16*time.Second {
		t.Errorf("room settings in use %+v", rc)
	}
	hc := r.Server().SignInConfig()
	_, port, _ := net.SplitHostPort(r.UdpAddr)
	if hc.Limit != 6*time.Second || hc.HeartbeatS != 7 || strconv.Itoa(int(hc.UdpPort)) != port ||
		!reflect.DeepEqual(hc.Builds, []reqside.Build{{Id: "m1-a"}, {Id: "m1-old", RefuseText: "Update."}}) {
		t.Errorf("sign-in config in use: limit %v heartbeat %d udp_port %d (bound %s) builds %+v", hc.Limit, hc.HeartbeatS, hc.UdpPort, port, hc.Builds)
	}
	if n := r.st.MaxPlayers(); n != 100001 {
		t.Errorf("store player limit %d", n)
	}
}

func writeSettings(t *testing.T, body string) string {
	t.Helper()
	p := filepath.Join(t.TempDir(), "d4ro.json")
	if err := os.WriteFile(p, []byte(body), 0o600); err != nil {
		t.Fatal(err)
	}
	return p
}

// A file that cannot be used stops the start with a message naming the key
// (or the file); nothing falls back to defaults.
func TestBadSettingsStopTheStart(t *testing.T) {
	for _, c := range []struct{ body, needle string }{
		{`{"listen_tcp": "127.0.0.1:0", "bogus_key": 1}`, `unknown field "bogus_key"`},
		{`{`, "unexpected EOF"},
		{`{"room_cap": "two"}`, "room_cap"},
		{`{"room_cap": 17}`, "room_cap is 17"},
		{`{"tcp_req_rate": 0}`, "tcp_req_rate is 0"},
		{`{"udp_max_hello_sources": -1}`, "udp_max_hello_sources is -1"},
		{`{"debug_delay_ms": 3000}`, "debug_delay_ms is 3000"},
		{`{} {}`, "more than one JSON value"},
		// Review L3: the game sends UDP to the TCP port (R89) and heartbeats every 5 s.
		{`{"listen_tcp": "127.0.0.1:17400", "listen_udp": "127.0.0.1:17401"}`,
			"listen_udp port 17401 differs from listen_tcp port 17400"},
		{`{"listen_tcp": ":17400", "listen_udp": ":0"}`, "listen_udp port 0 differs from listen_tcp port 17400"},
		{`{"listen_tcp": "127.0.0.1:0", "listen_udp": "127.0.0.1:0", "room_expiry_s": 9}`,
			"room_expiry_s is 9, must be at least 10"},
	} {
		p := writeSettings(t, c.body)
		_, err := LoadSettings(p)
		if err == nil || !strings.Contains(err.Error(), c.needle) || !strings.Contains(err.Error(), p) {
			t.Errorf("%s: LoadSettings error %v, want one naming %q and the file", c.body, err, c.needle)
		}
		if err == nil {
			continue // Main would serve this file and wait for a signal
		}
		var out, errb bytes.Buffer
		if code := Main([]string{"-config", p}, &out, &errb); code != 1 || !strings.Contains(errb.String(), c.needle) {
			t.Errorf("%s: Main exit %d stderr %q, want 1 and %q", c.body, code, errb.String(), c.needle)
		}
	}
	// The control: a known key with a good value loads.
	p := writeSettings(t, `{"room_cap": 3, "builds": [{"id": "m1-x", "refuse_text": ""}]}`)
	st, err := LoadSettings(p)
	if err != nil || st.RoomCap != 3 || len(st.Builds) != 1 || st.DataDir != filepath.Join(filepath.Dir(p), "data") {
		t.Errorf("good file: %+v %v", st, err)
	}
}

// Review L3's accept side, through LoadSettings only (nothing is bound): an
// expiry of exactly 10 s, the same port on two hosts, the shipped
// deploy/d4ro.json, and the file tools/rpo_server.py writes (its keys and
// values copied from rpo_server.py's settings dict) all load.
func TestL3SettingsThatLoad(t *testing.T) {
	dir := t.TempDir()
	for _, body := range []string{
		`{"room_expiry_s": 10}`,
		`{"listen_tcp": "127.0.0.1:17400", "listen_udp": ":17400"}`,
		`{"listen_tcp": "127.0.0.1:7400", "listen_udp": "127.0.0.1:7400", "data_dir": ` + strconv.Quote(filepath.Join(dir, "data")) +
			`, "key_file": ` + strconv.Quote(filepath.Join(dir, "server.key")) + `, "builds": [{"id": "m1-dev", "refuse_text": ""}], "debug_delay_ms": 0}`,
	} {
		if _, err := LoadSettings(writeSettings(t, body)); err != nil {
			t.Errorf("%s: %v, want it to load", body, err)
		}
	}
	st, err := LoadSettings(filepath.Join("..", "..", "deploy", "d4ro.json"))
	if err != nil || st.ListenTcp != ":7400" || st.ListenUdp != ":7400" || st.RoomExpiryS != 15 {
		t.Errorf("deploy/d4ro.json: %+v %v", st, err)
	}
}

// The first line shows the configured host with the bound port: ":7400" on
// the droplet, "127.0.0.1:<port>" for a port-0 test.
func TestShownAddr(t *testing.T) {
	if got := shownAddr(":7400", &net.TCPAddr{IP: net.IPv4zero, Port: 7400}); got != ":7400" {
		t.Errorf("shownAddr(:7400) = %q", got)
	}
	if got := shownAddr("127.0.0.1:0", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 51234}); got != "127.0.0.1:51234" {
		t.Errorf("shownAddr(127.0.0.1:0) = %q", got)
	}
}

func TestVersionLine(t *testing.T) {
	var out, errb bytes.Buffer
	if code := Main([]string{"-version"}, &out, &errb); code != 0 || out.String() != "d4ro-server m1-1 proto 1\n" {
		t.Fatalf("-version: exit %d out %q", code, out.String())
	}
}

// keygen writes the 32-byte seed (0600) and prints its public key; it never
// replaces an existing key.
func TestKeygen(t *testing.T) {
	dir := t.TempDir()
	var out, errb bytes.Buffer
	if code := Main([]string{"keygen", "-out", dir}, &out, &errb); code != 0 {
		t.Fatalf("keygen exit %d: %s", code, errb.String())
	}
	seed, err := os.ReadFile(filepath.Join(dir, "server.key"))
	if err != nil || len(seed) != 32 {
		t.Fatalf("server.key: %d bytes, %v", len(seed), err)
	}
	pub := hex.EncodeToString(ed25519.NewKeyFromSeed(seed).Public().(ed25519.PublicKey))
	if strings.TrimSpace(out.String()) != pub || len(pub) != 64 {
		t.Fatalf("printed %q, want %s", out.String(), pub)
	}
	k, err := ReadKey(filepath.Join(dir, "server.key"))
	if err != nil || hex.EncodeToString(k.Public().(ed25519.PublicKey)) != pub {
		t.Fatalf("ReadKey: %v", err)
	}
	out.Reset()
	if code := Main([]string{"keygen", "-out", dir}, &out, &errb); code == 0 {
		t.Fatalf("a second keygen into the same folder succeeded")
	}
	if again, _ := os.ReadFile(filepath.Join(dir, "server.key")); !bytes.Equal(again, seed) {
		t.Fatalf("the second keygen changed the key")
	}
}
