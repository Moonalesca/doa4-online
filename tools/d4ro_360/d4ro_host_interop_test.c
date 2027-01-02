/* DOA4 Crossplay Step 3 - Live C89-vs-d4ro-server.exe End-to-End Interop & Unit Test.
 *
 * Compiles with strict C89 (-std=c89 / cl /TC) using the exact same d4ro_config,
 * d4ro_crypto, d4ro_wire, d4ro_match_guard, and d4ro_proto translation units that
 * run on Xbox 360.
 *
 * Usage: d4ro_host_interop_test.exe <server_ip> <tcp_port> <server_pub_hex_64>
 */
#if defined(D4_TEST_XXH_BE)

#include "d4ro_types.h"
#define XXH_VECTOR 0
#define XXH_INLINE_ALL
#define XXH_STATIC_LINKING_ONLY
#include "third_party/xxhash.h"

#if XXH_CPU_LITTLE_ENDIAN != 0
#error "third_party/xxhash.h must force XXH_CPU_LITTLE_ENDIAN=0 under _M_PPCBE"
#endif

d4_u64 d4_test_xxh64_be_path(const d4_u8 *data, size_t len, d4_u64 seed)
{
    return (d4_u64)XXH64(data, len, seed);
}

d4_u64 d4_test_xxh3_be_path(const d4_u8 *data, size_t len)
{
    d4_u8 sec_be[sizeof XXH3_kSecret];
    size_t i, j;
    /* Byte-swap each 8-byte lane of XXH3_kSecret to simulate PPCBE XXH_read64 on an x86-64 LE host. */
    for (i = 0u; i < sizeof sec_be; i += 8u) {
        for (j = 0u; j < 8u; j++) {
            sec_be[i + j] = XXH3_kSecret[i + (7u - j)];
        }
    }
    return (d4_u64)XXH3_64bits_withSecret(data, len, sec_be, sizeof sec_be);
}

#else /* !D4_TEST_XXH_BE */

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "d4ro_types.h"
#include "d4ro_config.h"
#include "d4ro_crypto.h"
#include "d4ro_wire.h"
#include "d4ro_match_guard.h"
#include "d4ro_proto.h"
#include "third_party/monocypher.h"

extern d4_u64 d4_test_xxh64_be_path(const d4_u8 *data, size_t len, d4_u64 seed);
extern d4_u64 d4_test_xxh3_be_path(const d4_u8 *data, size_t len);

static int g_checks = 0;
static int g_fails = 0;

static void check(int cond, const char *what)
{
    g_checks++;
    if (!cond) {
        g_fails++;
        fprintf(stderr, "FAIL: %s\n", what);
        fflush(stderr);
    }
}

static int parse_hex(const char *s, d4_u8 *out, size_t out_len)
{
    size_t i;
    if (!s || strlen(s) != out_len * 2u) return 0;
    for (i = 0; i < out_len; i++) {
        unsigned hi, lo;
        char c0 = s[i * 2u], c1 = s[i * 2u + 1u];
        if (c0 >= '0' && c0 <= '9') hi = (unsigned)(c0 - '0');
        else if (c0 >= 'a' && c0 <= 'f') hi = (unsigned)(c0 - 'a' + 10);
        else if (c0 >= 'A' && c0 <= 'F') hi = (unsigned)(c0 - 'A' + 10);
        else return 0;
        if (c1 >= '0' && c1 <= '9') lo = (unsigned)(c1 - '0');
        else if (c1 >= 'a' && c1 <= 'f') lo = (unsigned)(c1 - 'a' + 10);
        else if (c1 >= 'A' && c1 <= 'F') lo = (unsigned)(c1 - 'A' + 10);
        else return 0;
        out[i] = (d4_u8)((hi << 4) | lo);
    }
    return 1;
}

typedef struct {
    const char        *label;
    SOCKET             tcp;
    SOCKET             udp;
    struct sockaddr_in srv_tcp;
    struct sockaddr_in srv_udp;
    int                udp_bound;
    int                desync_cb_count;
    d4_u32             desync_cb_tick;
    D4Proto            proto;
} HostClient;

static int cb_tcp_send(void *ctx, const d4_u8 *buf, size_t len)
{
    HostClient *c = (HostClient *)ctx;
    int r;
    if (c->tcp == INVALID_SOCKET) return -1;
    r = send(c->tcp, (const char *)buf, (int)len, 0);
    if (r == SOCKET_ERROR) {
        int e = WSAGetLastError();
        if (e == WSAEWOULDBLOCK) return 0;
        return -1;
    }
    return r;
}

static int cb_udp_send(void *ctx, const d4_u8 *buf, size_t len)
{
    HostClient *c = (HostClient *)ctx;
    int r;
    if (c->udp == INVALID_SOCKET || !c->udp_bound) return -1;
    if (c->proto.udp_port != 0u) {
        c->srv_udp.sin_port = htons(c->proto.udp_port);
    }
    r = sendto(c->udp, (const char *)buf, (int)len, 0,
               (const struct sockaddr *)&c->srv_udp, (int)sizeof c->srv_udp);
    return r > 0 ? r : 0;
}

static d4_u32 cb_now_ms(void *ctx)
{
    (void)ctx;
    return (d4_u32)GetTickCount();
}

static int cb_rand_bytes(void *ctx, d4_u8 *buf, size_t len)
{
    (void)ctx;
    return BCryptGenRandom(NULL, buf, (ULONG)len, BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
}

static void cb_log(void *ctx, const char *line)
{
    HostClient *c = (HostClient *)ctx;
    printf("  [%s] %s\n", c->label, line);
    fflush(stdout);
}

static void cb_desync(void *ctx, d4_u32 tick, d4_u64 ours, d4_u64 theirs)
{
    HostClient *c = (HostClient *)ctx;
    c->desync_cb_count++;
    c->desync_cb_tick = tick;
    (void)ours;
    (void)theirs;
}

static int client_start(HostClient *c, const char *label, const char *build_id,
                        const char *name, const char *ip_str, d4_u16 tcp_port,
                        const d4_u8 server_pub[32])
{
    D4ProtoConfig cfg;
    u_long nb = 1u;
    struct sockaddr_in loc;

    memset(c, 0, sizeof *c);
    c->label = label;
    c->tcp = INVALID_SOCKET;
    c->udp = INVALID_SOCKET;

    memset(&cfg, 0, sizeof cfg);
    strncpy(cfg.build_id, build_id, D4_MAX_BUILD_ID);
    strncpy(cfg.name, name, D4_MAX_NAME);
    if (!cb_rand_bytes(NULL, cfg.player_seed, 32u)) return 0;
    memcpy(cfg.server_pub, server_pub, 32u);
    cfg.tcp_send = cb_tcp_send;
    cfg.udp_send = cb_udp_send;
    cfg.now_ms = cb_now_ms;
    cfg.rand_bytes = cb_rand_bytes;
    cfg.log_fn = cb_log;
    cfg.on_desync = cb_desync;
    cfg.ctx = c;

    d4_proto_init(&c->proto, &cfg);

    memset(&c->srv_tcp, 0, sizeof c->srv_tcp);
    c->srv_tcp.sin_family = AF_INET;
    c->srv_tcp.sin_port = htons(tcp_port);
    c->srv_tcp.sin_addr.s_addr = inet_addr(ip_str);
    c->srv_udp = c->srv_tcp;

    c->udp = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (c->udp == INVALID_SOCKET) return 0;
    ioctlsocket(c->udp, FIONBIO, &nb);
    memset(&loc, 0, sizeof loc);
    loc.sin_family = AF_INET;
    loc.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    loc.sin_port = 0;
    if (bind(c->udp, (const struct sockaddr *)&loc, sizeof loc) != 0) return 0;
    c->udp_bound = 1;

    c->tcp = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (c->tcp == INVALID_SOCKET) return 0;
    if (connect(c->tcp, (const struct sockaddr *)&c->srv_tcp, sizeof c->srv_tcp) != 0) return 0;
    ioctlsocket(c->tcp, FIONBIO, &nb);

    return d4_proto_on_tcp_connected(&c->proto);
}

static void client_stop(HostClient *c)
{
    if (c->tcp != INVALID_SOCKET) { closesocket(c->tcp); c->tcp = INVALID_SOCKET; }
    if (c->udp != INVALID_SOCKET) { closesocket(c->udp); c->udp = INVALID_SOCKET; }
}

static void client_pump(HostClient *c)
{
    d4_u8 buf[4096];
    int n;

    for (;;) {
        n = recv(c->tcp, (char *)buf, (int)sizeof buf, 0);
        if (n > 0) {
            if (!d4_proto_on_tcp_bytes(&c->proto, buf, (size_t)n)) {
                d4_proto_on_tcp_disconnected(&c->proto, "proto error");
                break;
            }
        } else {
            break;
        }
    }

    for (;;) {
        struct sockaddr_in src;
        int slen = (int)sizeof src;
        n = recvfrom(c->udp, (char *)buf, (int)sizeof buf, 0,
                     (struct sockaddr *)&src, &slen);
        if (n > 0) {
            d4_proto_on_udp_datagram(&c->proto, buf, (size_t)n);
        } else {
            break;
        }
    }

    d4_proto_tick(&c->proto);
}

static void pump_both(HostClient *a, HostClient *b, d4_u32 ms)
{
    d4_u32 start = (d4_u32)GetTickCount();
    do {
        client_pump(a);
        client_pump(b);
        Sleep(5);
    } while ((d4_u32)((d4_u32)GetTickCount() - start) < ms);
}

static void make_type9_input(d4_u64 match_id, d4_u64 sender, d4_u32 frame, d4_u8 tag, d4_u8 out[53])
{
    memset(out, 0, 53);
    d4_put_be16(out + 0, 51u); /* len = 23 + 28 */
    out[2] = 9u;
    d4_put_be64(out + 3, match_id);
    d4_put_be16(out + 11, 0u);
    d4_put_be64(out + 13, sender);
    d4_put_be32(out + 21, frame);
    out[25] = tag;
    out[52] = (d4_u8)(tag ^ 0x5Au);
}

/* Pack a 2-piece 0xFFB1 bundle (primary + 1 repeat) matching rpo_match.cpp */
static size_t pack_2piece_bundle(const d4_u8 *primary, size_t plen,
                                 const d4_u8 *repeat, size_t rlen,
                                 d4_u8 *out, size_t cap)
{
    size_t need = 4u + 2u + plen + 2u + rlen;
    if (cap < need) return 0u;
    d4_put_be16(out + 0, D4_MAGIC_BUNDLE);
    out[2] = D4_BUNDLE_VER;
    out[3] = 2u;
    d4_put_be16(out + 4, (d4_u16)plen);
    memcpy(out + 6, primary, plen);
    d4_put_be16(out + 6 + plen, (d4_u16)rlen);
    memcpy(out + 8 + plen, repeat, rlen);
    return need;
}

/* ---- Mock TCP harness for deterministic proto unit tests (claim retry/fallback, keepalive) ---- */
typedef struct {
    d4_u32 now_ms;
    d4_u8  tx_buf[65536];
    size_t tx_len;
    d4_u32 srv_seq;
} MockNet;

static int mock_tcp_send(void *ctx, const d4_u8 *buf, size_t len)
{
    MockNet *m = (MockNet *)ctx;
    if (m->tx_len + len > sizeof m->tx_buf) return -1;
    memcpy(m->tx_buf + m->tx_len, buf, len);
    m->tx_len += len;
    return (int)len;
}

static int mock_udp_send(void *ctx, const d4_u8 *buf, size_t len)
{
    (void)ctx; (void)buf;
    return (int)len;
}

static d4_u32 mock_now_ms(void *ctx)
{
    return ((MockNet *)ctx)->now_ms;
}

static int mock_rand_bytes(void *ctx, d4_u8 *buf, size_t len)
{
    size_t i;
    (void)ctx;
    for (i = 0; i < len; i++) buf[i] = (d4_u8)(0x31u + i);
    return 1;
}

static void mock_init_ready(D4Proto *p, MockNet *m, d4_u32 self_num)
{
    D4ProtoConfig cfg;
    memset(m, 0, sizeof *m);
    m->now_ms = 1000u;
    m->srv_seq = 1u;

    memset(&cfg, 0, sizeof cfg);
    strcpy(cfg.build_id, "360-rev1-1");
    strcpy(cfg.name, "MockXbox");
    cfg.tcp_send = mock_tcp_send;
    cfg.udp_send = mock_udp_send;
    cfg.now_ms = mock_now_ms;
    cfg.rand_bytes = mock_rand_bytes;
    cfg.ctx = m;

    d4_proto_init(p, &cfg);
    p->tcp_state = D4_TCP_READY;
    p->has_session_key = 1;
    memset(p->session_key, 0x5Au, 32u);
    p->tx_seq = 10u;
    p->rx_seq = 1u;
    p->self_number = self_num;
    p->self_xuid = d4_xuid_of(self_num);
    p->heartbeat_s = 15u;
    p->last_tcp_tx_ms = m->now_ms;
}

static int mock_pop_client_frame(D4Proto *p, MockNet *m, d4_u8 *type_out, d4_u32 *seq_out,
                                 d4_u8 *body_out, size_t body_cap, size_t *body_len_out)
{
    d4_u32 flen;
    size_t total;
    const d4_u8 *body = NULL;
    size_t blen = 0u;
    d4_u32 seq = 0u;
    if (m->tx_len < 4u) return 0;
    flen = d4_get_le32(m->tx_buf);
    total = 4u + (size_t)flen;
    if (m->tx_len < total) return 0;
    seq = d4_get_le32(m->tx_buf + 5);
    if (!d4_frame_unpack(p->session_key, D4_DIR_CLIENT, seq, m->tx_buf, total,
                         type_out, seq_out, &body, &blen)) {
        return 0;
    }
    if (body_out && blen <= body_cap && blen > 0u) memcpy(body_out, body, blen);
    if (body_len_out) *body_len_out = blen;
    if (m->tx_len > total) memmove(m->tx_buf, m->tx_buf + total, m->tx_len - total);
    m->tx_len -= total;
    return 1;
}

static int mock_inject_server_frame(D4Proto *p, MockNet *m, d4_u8 type, const d4_u8 *body, size_t blen)
{
    d4_u8 frame[4096];
    size_t n = d4_frame_pack(p->session_key, D4_DIR_SERVER, type, m->srv_seq++, body, blen, frame, sizeof frame);
    if (n == 0u) return 0;
    return d4_proto_on_tcp_bytes(p, frame, n);
}

static size_t mock_encode_members(const d4_u8 sid[8], const d4_u8 token[16],
                                  d4_u32 num, d4_u8 flags, d4_u8 *out, size_t cap)
{
    size_t pos = 0u;
    if (cap < 64u) return 0u;
    memcpy(out + pos, sid, 8u); pos += 8u;
    memcpy(out + pos, token, 16u); pos += 16u;
    out[pos++] = 0u; /* verdict */
    out[pos++] = 1u; /* count = 1 */
    d4_put_le32(out + pos, num); pos += 4u;
    d4_put_le64(out + pos, d4_xuid_of(num)); pos += 8u;
    out[pos++] = 4u;
    memcpy(out + pos, "Peer", 4u); pos += 4u;
    out[pos++] = flags;
    memset(out + pos, 0, 4u); pos += 4u;
    d4_put_le16(out + pos, 0u); pos += 2u;
    return pos;
}

/* ---- Step 3 Unit Tests ---- */
static void test_config_and_ux(void)
{
    D4IniConfig cfg;
    char tag[D4_MAX_NAME + 1];

    /* 1. Production defaults */
    d4_config_init_defaults(&cfg);
    check(strcmp(cfg.server_host, "doa4online.duckdns.org") == 0, "default server_host");
    check(cfg.server_port == 7400u, "default server_port == 7400");
    check(strcmp(cfg.build_id, "360-rev1-1") == 0, "default build_id == 360-rev1-1");
    check(cfg.has_server_pub == 1, "default has_server_pub == 1");
    check(cfg.server_pub[0] == 0x98u && cfg.server_pub[31] == 0x81u, "default server_pub bytes");
    check(cfg.has_custom_gamertag == 0, "default has_custom_gamertag == 0");

    /* 2. Partial INI override preserves defaults */
    check(d4_config_apply_ini(&cfg, "port=7401\nserver=134.199.251.114\n") == 1, "apply_ini partial returns 1");
    check(strcmp(cfg.server_host, "134.199.251.114") == 0, "apply_ini overrides server_host");
    check(cfg.server_port == 7401u, "apply_ini overrides server_port");
    check(strcmp(cfg.build_id, "360-rev1-1") == 0, "apply_ini preserves build_id");
    check(cfg.has_server_pub == 1 && cfg.server_pub[0] == 0x98u && cfg.server_pub[31] == 0x81u,
          "apply_ini preserves server_pub");
    check(cfg.has_custom_gamertag == 0, "apply_ini without gamertag keeps has_custom_gamertag == 0");

    check(d4_config_apply_ini(&cfg, "gamertag=  Sheik!@# 360  \n") == 1, "apply_ini with gamertag");
    check(cfg.has_custom_gamertag == 1, "apply_ini with gamertag sets has_custom_gamertag == 1");
    check(strcmp(cfg.gamertag, "Sheik 360") == 0, "apply_ini sanitizes gamertag");

    /* 3. Gamertag sanitization */
    d4_sanitize_gamertag("  Sheik!@# 360  ", tag);
    check(strcmp(tag, "Sheik 360") == 0, "sanitize strips invalid chars and trims edges");
    d4_sanitize_gamertag("A   B   C", tag);
    check(strcmp(tag, "A B C") == 0, "sanitize collapses consecutive spaces");
    d4_sanitize_gamertag("12345678901234567890", tag);
    check(strlen(tag) == 15u && strcmp(tag, "123456789012345") == 0, "sanitize caps at 15 chars");
    d4_sanitize_gamertag("12345678901234 99", tag);
    check(strcmp(tag, "12345678901234") == 0, "sanitize trims trailing space after 15-char cap");
    d4_sanitize_gamertag("   !@#$%^&*()_+-=   ", tag);
    check(strcmp(tag, "Xbox360Player") == 0, "sanitize falls back to Xbox360Player on empty");
    d4_sanitize_gamertag("", tag);
    check(strcmp(tag, "Xbox360Player") == 0, "sanitize falls back on empty string");

    /* 4. Reconnect backoff policy */
    check(d4_reconnect_backoff_ms(1u) == 0u, "backoff RefuseBuild(1) == 0");
    check(d4_reconnect_backoff_ms(2u) == 0u, "backoff RefuseBanned(2) == 0");
    check(d4_reconnect_backoff_ms(3u) == 30000u, "backoff RefuseFull(3) == 30000");
    check(d4_reconnect_backoff_ms(0u) == 3000u, "backoff disconnect(0) == 3000");
}

static void test_host_migration_unit(void)
{
    static const d4_u8 orig_sid[8] = { 0x81u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u, 0x08u };
    static const d4_u8 fb_sid[8]   = { 0x89u, 0x0Au, 0x0Bu, 0x0Cu, 0x0Du, 0x0Eu, 0x0Fu, 0x10u };
    static const d4_u8 tok_old[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    static const d4_u8 tok_new[16] = { 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    d4_u8 rec[6] = { 0x00u, 0x00u, 0xAAu, 0xBBu, 0xCCu, 0xDDu };
    d4_u8 qos[4] = { 0x11u, 0x22u, 0x33u, 0x44u };
    d4_u8 body[64], out[256];
    size_t blen;
    static D4Proto p;
    static MockNet m;
    d4_u8 ftype = 0u;
    d4_u32 fseq = 0u;
    size_t fblen = 0u;

    /* 5a. d4_enc_room_claim matches Go wire.UnmarshalRoomClaim:
     * sid[8] | pub(u8) | priv(u8) | le16(rec_len) | rec | le16(qos_len) | qos */
    blen = d4_enc_room_claim(orig_sid, 4u, 2u, rec, sizeof rec, qos, sizeof qos, body, sizeof body);
    check(blen == 8u + 1u + 1u + 2u + sizeof rec + 2u + sizeof qos, "d4_enc_room_claim exact byte length");
    check(memcmp(body, orig_sid, 8u) == 0 && body[8] == 4u && body[9] == 2u &&
          d4_get_le16(body + 10) == sizeof rec && memcmp(body + 12, rec, sizeof rec) == 0 &&
          d4_get_le16(body + 12 + sizeof rec) == sizeof qos &&
          memcmp(body + 14 + sizeof rec, qos, sizeof qos) == 0,
          "d4_enc_room_claim exact wire layout");

    /* 5b. Claim happy path + same-frame ROOM_LEAVE suppression + heartbeat start */
    mock_init_ready(&p, &m, 2u);
    p.has_room = 1;
    p.hosting = 0;
    memcpy(p.room_sid, orig_sid, 8u);
    memcpy(p.room_token, tok_old, 16u);

    check(d4_proto_room_claim(&p, orig_sid, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
          "d4_proto_room_claim queues initial ROOM_CLAIM");
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_ROOM_CLAIM && fblen == blen && memcmp(out, orig_sid, 8u) == 0,
          "ROOM_CLAIM frame transmitted with type 22");

    /* Same-frame ROOM_LEAVE(orig_sid) MUST be suppressed while claiming! */
    check(d4_proto_room_leave(&p, orig_sid) == 1, "same-frame ROOM_LEAVE returns 1 (suppressed)");
    check(m.tx_len == 0u, "same-frame ROOM_LEAVE did NOT send TCP frame");
    check(p.has_room == 1 && memcmp(p.room_sid, orig_sid, 8u) == 0,
          "same-frame ROOM_LEAVE did NOT tear down room state");

    /* Server answers ROOM_CREATED(status=0) -> hosting=1, final_sid=orig_sid, starts heartbeats */
    {
        d4_u8 rep[21];
        d4_put_le32(rep + 0, fseq);
        rep[4] = 0u;
        memcpy(rep + 5, tok_old, 16u);
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject ROOM_CREATED(0) for claim");
    }
    check(p.req_create.done == 1 && p.req_create.status == 0u &&
          memcmp(p.req_create.sid, orig_sid, 8u) == 0 && p.hosting == 1 && p.has_room == 1,
          "claim success sets hosting=1 and final_sid=orig_sid");

    /* Post-claim ROOM_LEAVE(orig_sid) while hosting MUST return 1 without sending TCP frame */
    check(d4_proto_room_leave(&p, orig_sid) == 1, "post-claim ROOM_LEAVE while hosting returns 1");
    check(m.tx_len == 0u, "post-claim ROOM_LEAVE while hosting did NOT send TCP frame");
    check(p.has_room == 1 && p.hosting == 1 && memcmp(p.room_sid, orig_sid, 8u) == 0,
          "post-claim ROOM_LEAVE while hosting preserves hosted room state");

    m.now_ms += 15000u;
    d4_proto_tick(&p);
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_ROOM_HEARTBEAT && memcmp(out, orig_sid, 8u) == 0,
          "claim success starts periodic ROOM_HEARTBEAT");

    /* 5c. Retry on status=2 (350ms wait), immediate retry on hostless MEMBERS, fallback at 2500ms */
    mock_init_ready(&p, &m, 2u);
    p.has_room = 1; p.hosting = 0;
    memcpy(p.room_sid, orig_sid, 8u);
    memcpy(p.room_token, tok_old, 16u);
    check(d4_proto_room_claim(&p, orig_sid, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
          "claim retry test start");
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
          "claim attempt 1 sent");
    {
        d4_u8 rep[21];
        memset(rep, 0, sizeof rep);
        d4_put_le32(rep + 0, fseq);
        rep[4] = 2u; /* StatusRefused (old host still present) */
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject ROOM_CREATED(2)");
    }
    check(!p.req_create.done && m.tx_len == 0u, "status=2 enters wait-retry without immediate finish");
    m.now_ms += 349u;
    d4_proto_tick(&p);
    check(m.tx_len == 0u, "no retry before 350ms");
    m.now_ms += 1u;
    d4_proto_tick(&p);
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
          "claim retried at 350ms");

    /* Refuse again -> inject hostless MEMBERS -> MUST retry immediately without waiting 350ms! */
    {
        d4_u8 rep[21];
        d4_u8 mbuf[64];
        size_t mlen;
        memset(rep, 0, sizeof rep);
        d4_put_le32(rep + 0, fseq);
        rep[4] = 2u;
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject second ROOM_CREATED(2)");
        check(m.tx_len == 0u, "waiting for retry");
        mlen = mock_encode_members(orig_sid, tok_old, 2u, D4_MEMBER_FLAG_CONSOLE, mbuf, sizeof mbuf);
        check(mock_inject_server_frame(&p, &m, D4_TYPE_MEMBERS, mbuf, mlen) == 1,
              "inject hostless MEMBERS");
        d4_proto_tick(&p);
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
              "hostless MEMBERS triggers immediate claim retry");
    }

    /* Advance past 2500ms window and refuse -> MUST leave orig_sid and fallback to ROOM_CREATE(fb_sid) */
    m.now_ms += 2200u;
    {
        d4_u8 rep[21];
        memset(rep, 0, sizeof rep);
        d4_put_le32(rep + 0, fseq);
        rep[4] = 2u;
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject ROOM_CREATED(2) past 2500ms window");
    }
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_ROOM_LEAVE && memcmp(out, orig_sid, 8u) == 0,
          "timeout fallback posts ROOM_LEAVE(orig_sid)");
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_ROOM_CREATE && memcmp(out, fb_sid, 8u) == 0,
          "timeout fallback posts ROOM_CREATE(fallback_sid)");
    {
        d4_u8 rep[21];
        d4_put_le32(rep + 0, fseq);
        rep[4] = 0u;
        memcpy(rep + 5, tok_new, 16u);
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject fallback ROOM_CREATED(0)");
    }
    check(p.req_create.done == 1 && p.req_create.status == 0u &&
          memcmp(p.req_create.sid, fb_sid, 8u) == 0 && p.hosting == 1,
          "fallback ROOM_CREATE finishes with final_sid=fallback_sid");

    /* 5d. StatusNoRoom (3) falls back immediately WITHOUT posting ROOM_LEAVE */
    mock_init_ready(&p, &m, 2u);
    p.has_room = 1; p.hosting = 0;
    memcpy(p.room_sid, orig_sid, 8u);
    memcpy(p.room_token, tok_old, 16u);
    check(d4_proto_room_claim(&p, orig_sid, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
          "claim StatusNoRoom test start");
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
          "StatusNoRoom claim sent");
    {
        d4_u8 rep[21];
        memset(rep, 0, sizeof rep);
        d4_put_le32(rep + 0, fseq);
        rep[4] = 3u; /* StatusNoRoom */
        check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
              "inject ROOM_CREATED(3)");
    }
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_ROOM_CREATE && memcmp(out, fb_sid, 8u) == 0,
          "StatusNoRoom(3) skips ROOM_LEAVE and immediately sends ROOM_CREATE(fallback_sid)");

    /* 5e. d4_should_update_migrated_host_addr (exact port of mt::ShouldUpdateMigratedHostAddr) */
    {
        d4_u8 pkt0c[58 + 62];
        d4_u64 sid_be = d4_get_be64(orig_sid);
        memset(pkt0c, 0, sizeof pkt0c);
        d4_put_be16(pkt0c + 0, (d4_u16)(sizeof pkt0c - 2u));
        pkt0c[2] = 12u;
        d4_put_be16(pkt0c + 11, 0u);
        memcpy(pkt0c + 29, orig_sid, 8u);
        pkt0c[53] = 1u; /* 1 * 62 + 58 == 120 */

        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0x0A000003u, sid_be, 0u, 1u, 0u, 2u) == 1,
              "0x0C same-SID accepted in state 2");
        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0x0A000003u, sid_be, 0u, 1u, 0u, 139u) == 1,
              "0x0C same-SID accepted in state 139");
        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0x0A000003u, sid_be, 1u, 1u, 0u, 2u) == 0,
              "0x0C rejected when is_host != 0");
        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0x0A000003u, sid_be ^ 1u, 0u, 1u, 0u, 2u) == 0,
              "0x0C rejected on mismatched SID");
        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0u, sid_be, 0u, 1u, 0u, 2u) == 0,
              "0x0C rejected when from_in_addr == 0");
        check(d4_should_update_migrated_host_addr(pkt0c, 57u, 0x0A000003u, sid_be, 0u, 1u, 0u, 2u) == 0,
              "0x0C rejected on short packet");
        pkt0c[2] = 11u;
        check(d4_should_update_migrated_host_addr(pkt0c, sizeof pkt0c, 0x0A000003u, sid_be, 0u, 1u, 0u, 2u) == 0,
              "0x0C rejected on wrong type");
    }

    /* 5f. d4_proto_cancel_create: cancel during claim wait-retry, cancel in-flight + late ROOM_CREATED, cancel done */
    {
        /* Case 1: cancel during D4_CLAIM_WAIT_RETRY -> no fallback, ROOM_LEAVE no longer suppressed */
        mock_init_ready(&p, &m, 2u);
        p.has_room = 1; p.hosting = 0;
        memcpy(p.room_sid, orig_sid, 8u);
        memcpy(p.room_token, tok_old, 16u);
        check(d4_proto_room_claim(&p, orig_sid, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
              "cancel-wait-retry: start claim");
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
              "cancel-wait-retry: claim sent");
        {
            d4_u8 rep[21];
            memset(rep, 0, sizeof rep);
            d4_put_le32(rep + 0, fseq);
            rep[4] = 2u; /* StatusRefused -> D4_CLAIM_WAIT_RETRY */
            check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
                  "cancel-wait-retry: inject StatusRefused");
        }
        d4_proto_cancel_create(&p);
        m.now_ms += 3000u; /* past both 350ms retry and 2500ms fallback window */
        d4_proto_tick(&p);
        check(m.tx_len == 0u && !p.claim.active && !p.req_create.pending,
              "cancel-wait-retry: no retry or fallback ROOM_CREATE sent after cancel");
        check(d4_proto_room_leave(&p, orig_sid) == 1,
              "cancel-wait-retry: ROOM_LEAVE succeeds after cancel");
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
              ftype == D4_TYPE_ROOM_LEAVE && memcmp(out, orig_sid, 8u) == 0,
              "cancel-wait-retry: ROOM_LEAVE is no longer suppressed after cancel");

        /* Case 2: cancel while ROOM_CLAIM is in flight -> late ROOM_CREATED(0) posts ROOM_DELETE */
        mock_init_ready(&p, &m, 2u);
        p.has_room = 1; p.hosting = 0;
        memcpy(p.room_sid, orig_sid, 8u);
        memcpy(p.room_token, tok_old, 16u);
        check(d4_proto_room_claim(&p, orig_sid, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
              "cancel-inflight-claim: start claim");
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CLAIM,
              "cancel-inflight-claim: claim sent");
        d4_proto_cancel_create(&p);
        {
            d4_u8 rep[21];
            d4_put_le32(rep + 0, fseq);
            rep[4] = 0u;
            memcpy(rep + 5, tok_old, 16u);
            check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
                  "cancel-inflight-claim: inject late ROOM_CREATED(0)");
        }
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
              ftype == D4_TYPE_ROOM_DELETE && memcmp(out, orig_sid, 8u) == 0,
              "cancel-inflight-claim: late ROOM_CREATED(0) immediately posts ROOM_DELETE");
        check(!p.hosting && !p.has_room && !p.req_create.done,
              "cancel-inflight-claim: no ghost hosting state left behind");

        /* Case 3: cancel while fresh ROOM_CREATE is in flight -> late ROOM_CREATED(0) posts ROOM_DELETE */
        mock_init_ready(&p, &m, 2u);
        check(d4_proto_room_create(&p, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
              "cancel-inflight-create: start create");
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CREATE,
              "cancel-inflight-create: create sent");
        d4_proto_cancel_create(&p);
        {
            d4_u8 rep[21];
            d4_put_le32(rep + 0, fseq);
            rep[4] = 0u;
            memcpy(rep + 5, tok_new, 16u);
            check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
                  "cancel-inflight-create: inject late ROOM_CREATED(0)");
        }
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
              ftype == D4_TYPE_ROOM_DELETE && memcmp(out, fb_sid, 8u) == 0,
              "cancel-inflight-create: late ROOM_CREATED(0) immediately posts ROOM_DELETE");
        check(!p.hosting && !p.has_room, "cancel-inflight-create: no ghost room");

        /* Case 4: cancel AFTER ROOM_CREATED(0) already set req_create.done -> immediately posts ROOM_DELETE */
        mock_init_ready(&p, &m, 2u);
        check(d4_proto_room_create(&p, fb_sid, 2u, 0u, rec, sizeof rec, qos, sizeof qos) == 1,
              "cancel-already-done: start create");
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 && ftype == D4_TYPE_ROOM_CREATE,
              "cancel-already-done: create sent");
        {
            d4_u8 rep[21];
            d4_put_le32(rep + 0, fseq);
            rep[4] = 0u;
            memcpy(rep + 5, tok_new, 16u);
            check(mock_inject_server_frame(&p, &m, D4_TYPE_ROOM_CREATED, rep, sizeof rep) == 1,
                  "cancel-already-done: inject ROOM_CREATED(0)");
        }
        check(p.req_create.done && p.hosting && p.has_room, "cancel-already-done: completed before cancel");
        d4_proto_cancel_create(&p);
        check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
              ftype == D4_TYPE_ROOM_DELETE && memcmp(out, fb_sid, 8u) == 0,
              "cancel-already-done: cancel immediately posts ROOM_DELETE for undelivered create");
        check(!p.hosting && !p.has_room && !p.req_create.done, "cancel-already-done: cleaned up room state");
    }
}

static void test_match_attestation_and_stages_unit(void)
{
    static const d4_u8 sid[8] = { 0x80u, 0x11u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u, 0x77u };
    d4_u64 ta[2], tb[2];
    d4_u8 buf[64];
    size_t n;

    /* 6a. MATCH_START Single 1v1 */
    ta[0] = d4_xuid_of(10u);
    tb[0] = d4_xuid_of(20u);
    n = d4_enc_match_start(sid, 7u, 0u, 0u, 2u, ta, 1u, tb, 1u, buf, sizeof buf);
    check(n == 8u + 4u + 3u + 1u + 8u + 1u + 8u, "d4_enc_match_start 1v1 exact size (33)");
    check(memcmp(buf, sid, 8u) == 0 && d4_get_le32(buf + 8) == 7u &&
          buf[12] == 0u && buf[13] == 0u && buf[14] == 2u &&
          buf[15] == 1u && d4_get_le64(buf + 16) == ta[0] &&
          buf[24] == 1u && d4_get_le64(buf + 25) == tb[0],
          "d4_enc_match_start 1v1 exact Go UnmarshalMatchStart layout");

    /* 6b. MATCH_START Tag 2v2 */
    ta[1] = d4_xuid_of(11u);
    tb[1] = d4_xuid_of(21u);
    n = d4_enc_match_start(sid, 42u, 1u, 4u, 3u, ta, 2u, tb, 2u, buf, sizeof buf);
    check(n == 8u + 4u + 3u + 1u + 16u + 1u + 16u, "d4_enc_match_start 2v2 exact size (49)");
    check(buf[12] == 1u && buf[13] == 4u && buf[14] == 3u &&
          buf[15] == 2u && d4_get_le64(buf + 16) == ta[0] && d4_get_le64(buf + 24) == ta[1] &&
          buf[32] == 2u && d4_get_le64(buf + 33) == tb[0] && d4_get_le64(buf + 41) == tb[1],
          "d4_enc_match_start 2v2 exact Go UnmarshalMatchStart layout");

    /* 6c. MATCH_RESULT */
    n = d4_enc_match_result(sid, 42u, D4_MATCH_OUTCOME_TEAM_B_WIN, buf, sizeof buf);
    check(n == 13u && memcmp(buf, sid, 8u) == 0 && d4_get_le32(buf + 8) == 42u &&
          buf[12] == D4_MATCH_OUTCOME_TEAM_B_WIN,
          "d4_enc_match_result exact Go UnmarshalMatchResult layout");

    /* 6d. d4_build_match_outcome */
    check(d4_build_match_outcome(0u, 1, 0, 0, 0) == D4_MATCH_OUTCOME_TEAM_A_WIN, "outcome team0 win");
    check(d4_build_match_outcome(0u, 0, 0, 0, 0) == D4_MATCH_OUTCOME_TEAM_B_WIN, "outcome team0 loss");
    check(d4_build_match_outcome(1u, 1, 0, 0, 0) == D4_MATCH_OUTCOME_TEAM_B_WIN, "outcome team1 win");
    check(d4_build_match_outcome(1u, 0, 0, 0, 0) == D4_MATCH_OUTCOME_TEAM_A_WIN, "outcome team1 loss");
    check(d4_build_match_outcome(0u, 0, 1, 0, 0) == D4_MATCH_OUTCOME_DRAW, "outcome draw");
    check(d4_build_match_outcome(1u, 0, 0, 1, 0) == D4_MATCH_OUTCOME_FORFEIT_BY_OTHER, "outcome forfeit_by_other");
    check(d4_build_match_outcome(0u, 0, 0, 0, 1) == D4_MATCH_OUTCOME_FORFEIT_BY_SELF, "outcome forfeit_by_self");
    check(d4_build_match_outcome(2u, 1, 0, 0, 0) == 0u, "outcome invalid team > 1 returns 0");

    /* 6e. Tag stage open/close window preserves already-open flags and ignores 0xFF */
    {
        d4_u8 tbl[D4_TAG_STAGE_COUNT * D4_TAG_STAGE_STRIDE];
        size_t k;
        d4_u32 opened;
        memset(tbl, 0, sizeof tbl);
        for (k = 0; k < D4_TAG_STAGE_COUNT; k++) {
            tbl[k * D4_TAG_STAGE_STRIDE + 0] = (d4_u8)k;
            tbl[k * D4_TAG_STAGE_STRIDE + 1] = (k % 3u == 0u) ? 1u : 0u;
        }
        tbl[16u * D4_TAG_STAGE_STRIDE + 0] = 0xFFu;
        tbl[16u * D4_TAG_STAGE_STRIDE + 1] = 0u;

        opened = d4_open_tag_stage_window(tbl, D4_TAG_STAGE_COUNT);
        check(tbl[16u * D4_TAG_STAGE_STRIDE + 1] == 0u, "open_tag_stage_window skips 0xFF id");
        check((opened & (1u << 0)) == 0u && (opened & (1u << 1)) != 0u && (opened & (1u << 16)) == 0u,
              "open_tag_stage_window records only newly opened bits");
        for (k = 0; k < 16u; k++) {
            check(tbl[k * D4_TAG_STAGE_STRIDE + 1] == 1u, "open_tag_stage_window opens all valid stages");
        }
        d4_close_tag_stage_window(tbl, D4_TAG_STAGE_COUNT, opened);
        for (k = 0; k < 16u; k++) {
            d4_u8 want = (k % 3u == 0u) ? 1u : 0u;
            check(tbl[k * D4_TAG_STAGE_STRIDE + 1] == want, "close_tag_stage_window restores only opened bits");
        }
    }
}

static void test_tcp_keepalive_unit(void)
{
    static D4Proto p;
    static MockNet m;
    d4_u8 ftype = 0u;
    d4_u32 fseq = 0u;
    d4_u8 out[64];
    size_t fblen = 99u;

    /* 7. TCP keepalive PING after > 20 s idle */
    mock_init_ready(&p, &m, 5u);
    m.now_ms += 19999u;
    d4_proto_tick(&p);
    check(m.tx_len == 0u, "no TCP PING before 20 s idle");

    m.now_ms += 2u; /* 20001 ms idle */
    d4_proto_tick(&p);
    check(mock_pop_client_frame(&p, &m, &ftype, &fseq, out, sizeof out, &fblen) == 1 &&
          ftype == D4_TYPE_PING && fblen == 0u,
          "d4_proto_tick emits D4_TYPE_PING after > 20 s TCP idle");

    /* Does not spam on next tick */
    m.now_ms += 1000u;
    d4_proto_tick(&p);
    check(m.tx_len == 0u, "TCP PING does not repeat until another 20 s idle");
}

static void test_xxh64_and_crypto_kat(void)
{
    d4_u8 ramp[64], ramp_be[64];
    d4_u64 h_empty_le, h_empty_be, h_ramp_le, h_ramp_be;
    d4_u64 want_empty = (((d4_u64)0xEF46DB37u) << 32) | ((d4_u64)0x51D8E999u);
    size_t i;

    /* 8. XXH64 empty & 64-byte ramp parity across XXH_CPU_LITTLE_ENDIAN=1 vs 0 */
    h_empty_le = d4_xxh64_empty();
    h_empty_be = d4_test_xxh64_be_path((const d4_u8 *)"", 0u, 0u);
    check(h_empty_le == want_empty, "XXH64(\"\", 0, 0) LE == 0xEF46DB3751D8E999");
    check(h_empty_be == want_empty, "XXH64(\"\", 0, 0) BE == 0xEF46DB3751D8E999");

    for (i = 0; i < 64u; i++) ramp[i] = (d4_u8)i;
    /* Byte-swap each 64-bit lane to simulate how PPCBE's XXH_read64 loads ramp[0..63] */
    for (i = 0; i < 64u; i += 8u) {
        size_t j;
        for (j = 0; j < 8u; j++) ramp_be[i + j] = ramp[i + (7u - j)];
    }
    h_ramp_le = d4_xxh64_bytes(ramp, 64u, 0u);
    h_ramp_be = d4_test_xxh64_be_path(ramp_be, 64u, 0u);
    check(h_ramp_le == h_ramp_be && h_ramp_le != 0u,
          "XXH64 64-byte ramp matches between XXH_CPU_LITTLE_ENDIAN=1 and 0");
    /* Exercise portable XXH3_64bits + XXH_mult64to128 under _M_PPCBE/_XBOX (no <intrin.h> / _umul128) */
    check(d4_test_xxh3_be_path((const d4_u8 *)"", 0u) ==
          ((((d4_u64)0x2D068005u) << 32) | ((d4_u64)0x38D394C2u)),
          "XXH3_64bits(\"\") under _M_PPCBE/_XBOX matches canonical 0x2D06800538D394C2");
    check(d4_test_xxh3_be_path(ramp_be, 64u) != 0u,
          "XXH3_64bits(64-byte ramp) under _M_PPCBE/_XBOX exercises portable XXH_mult64to128");

    /* 9. C89 Monocypher KATs: Ed25519 (RFC 8032), X25519 (RFC 7748), BLAKE2b (RFC 7693), SHA-512 (FIPS 180-4) */
    {
        /* RFC 8032 Section 7.1 TEST 1 (empty message) */
        d4_u8 seed[32], pub[32], want_pub[32], sig[64], want_sig[64];
        check(parse_hex("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60", seed, 32u), "ed25519 seed hex");
        check(parse_hex("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a", want_pub, 32u), "ed25519 pub hex");
        check(parse_hex("e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e06522490155"
                        "5fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b", want_sig, 64u),
              "ed25519 sig hex");
        d4_ed25519_public(seed, pub);
        check(memcmp(pub, want_pub, 32u) == 0, "C89 Ed25519 RFC 8032 public key matches");
        d4_ed25519_sign(seed, (const d4_u8 *)"", 0u, sig);
        check(memcmp(sig, want_sig, 64u) == 0, "C89 Ed25519 RFC 8032 signature matches");
        check(d4_ed25519_verify(pub, (const d4_u8 *)"", 0u, sig) == 1, "C89 Ed25519 RFC 8032 verify succeeds");
    }
    {
        /* RFC 7748 Section 6.1 X25519 vector */
        d4_u8 a_sec[32], b_pub[32], shared[32], want_shared[32];
        check(parse_hex("77076d0a7318a57d3c16c17251b26645df4c2f87ebc0992ab177fba51db92c2a", a_sec, 32u), "x25519 a_sec");
        check(parse_hex("de9edb7d7b7dc1b4d35b61c2ece435373f8343c85b78674dadfc7e146f882b4f", b_pub, 32u), "x25519 b_pub");
        check(parse_hex("4a5d9d5ba4ce2de1728e3bf480350f25e07e21c947d19e3376f09b3c1e161742", want_shared, 32u), "x25519 want");
        check(d4_x25519_shared(a_sec, b_pub, shared) == 1 && memcmp(shared, want_shared, 32u) == 0,
              "C89 X25519 RFC 7748 shared secret matches");
    }
    {
        /* RFC 7693 Appendix A BLAKE2b-512("abc") */
        d4_u8 h[64], want[64];
        check(parse_hex("ba80a53f981c4d0d6a2797b69f12f6e94c212f14685ac4b74b12bb6fdbffa2d1"
                        "7d87c5392aab792dc252d5de4533cc9518d38aa8dbf1925ab92386edd4009923", want, 64u),
              "blake2b want hex");
        crypto_blake2b(h, 64u, (const d4_u8 *)"abc", 3u);
        check(memcmp(h, want, 64u) == 0, "C89 BLAKE2b-512(\"abc\") RFC 7693 matches");
    }
    {
        /* FIPS 180-4 SHA-512("abc") */
        d4_u8 h[64], want[64];
        check(parse_hex("ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a"
                        "2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f", want, 64u),
              "sha512 want hex");
        d4_sha512((const d4_u8 *)"abc", 3u, h);
        check(memcmp(h, want, 64u) == 0, "C89 SHA-512(\"abc\") FIPS 180-4 matches");
    }
}

static void test_offline_guards(void)
{
    d4_u8 pkt[48];
    d4_u64 ids[4];
    d4_u8 s0[D4_SIDE_LEN], s1[D4_SIDE_LEN], mt[D4_MT_LEN];
    d4_u64 h1, h2;

    ids[0] = d4_xuid_of(1u);
    ids[1] = d4_xuid_of(2u);
    ids[2] = 0u;
    ids[3] = 0u;

    /* Legal ready packet (type 8, byte 21 = 1, wish = 3 at +22..+25) accepted */
    memset(pkt, 0, sizeof pkt);
    pkt[2] = 8u;
    pkt[21] = 1u;
    d4_put_be32(pkt + 22, 3u);
    check(d4_legal_ready_console(pkt, 26u) == 1, "guard accepts normal ready wish=3");
    check(d4_game_may_take(pkt, 26u, 2u, ids) == 1, "GameMayTake accepts wish=3");

    /* Delay marker (0x46310004) MUST be rejected on console! */
    d4_put_be32(pkt + 22, 0x46310004u);
    check(d4_legal_ready_console(pkt, 26u) == 0, "guard rejects delay marker 0x46310004");
    check(d4_game_may_take(pkt, 26u, 2u, ids) == 0, "GameMayTake rejects delay marker 0x46310004");

    /* Legal & malformed start packets (type 9, frame = 0xFFFFFFFF) */
    memset(pkt, 0, sizeof pkt);
    pkt[2] = 9u;
    d4_put_be32(pkt + 21, 0xFFFFFFFFu);
    d4_put_be32(pkt + 37, 0x3F800000u); /* 1.0f copy count */
    d4_put_be32(pkt + 41, 0x40400000u); /* 3.0f delay */
    check(d4_legal_start(pkt, 45u) == 1, "guard accepts valid start packet (delay=3.0f)");
    check(d4_game_may_take(pkt, 45u, 2u, ids) == 1, "GameMayTake accepts valid start");
    d4_put_be32(pkt + 41, 0x41300000u); /* 11.0f out-of-range delay */
    check(d4_legal_start(pkt, 45u) == 0, "guard rejects out-of-range start delay 11.0f");
    check(d4_game_may_take(pkt, 45u, 2u, ids) == 0, "GameMayTake rejects bad start");

    /* Fight state hash masks +0x02, +0x21, +0x22, and normalizes +0x74..+0x77 pointer to 0/1 flag */
    memset(s0, 0x11, sizeof s0);
    memset(s1, 0x22, sizeof s1);
    memset(mt, 0x33, sizeof mt);
    h1 = d4_compute_fight_state_hash(s0, s1, mt);
    s0[0x02] ^= 0xFFu;
    s0[0x21] ^= 0xFFu;
    s0[0x22] ^= 0xFFu;
    s0[0x74] = 0x82u; s0[0x75] = 0x00u; s0[0x76] = 0x00u; s0[0x77] = 0x00u; /* still non-zero wall ptr */
    s1[0x74] = 0x00u; s1[0x75] = 0x00u; s1[0x76] = 0xAAu; s1[0x77] = 0x00u;
    h2 = d4_compute_fight_state_hash(s0, s1, mt);
    check(h1 == h2 && h1 != 0u, "fight state hash masks local-only side fields");
    s0[0x74] = 0u; s0[0x75] = 0u; s0[0x76] = 0u; s0[0x77] = 0u; /* non-zero -> zero wall contact */
    check(d4_compute_fight_state_hash(s0, s1, mt) != h1, "fight state hash detects wall contact change");
}

int main(int argc, char **argv)
{
    WSADATA wsa;
    d4_u8 server_pub[32];
    d4_u16 port;
    static HostClient xbox, pc;
    d4_u8 sid_pc[8], sid_xb[8];
    D4Record rec;
    d4_u8 rec_buf[512];
    size_t rec_len;
    d4_u32 deadline;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <ip> <port> <server_pub_hex_64>\n", argv[0]);
        return 2;
    }
    port = (d4_u16)atoi(argv[2]);
    if (!parse_hex(argv[3], server_pub, 32u)) {
        fprintf(stderr, "Invalid server public key hex\n");
        return 2;
    }

    test_config_and_ux();
    test_host_migration_unit();
    test_match_attestation_and_stages_unit();
    test_tcp_keepalive_unit();
    test_xxh64_and_crypto_kat();
    test_offline_guards();

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        return 2;
    }

    check(client_start(&xbox, "XBOX360", "360-rev1-1", "XboxPlayer", argv[1], port, server_pub),
          "xbox TCP connect + HELLO");
    check(client_start(&pc, "PC", "pc-rev1-1", "PcPlayer", argv[1], port, server_pub),
          "pc TCP connect + HELLO");

    /* 1. Wait for both clients to finish TCP handshake (WELCOME) and UDP HELLO_OK */
    deadline = (d4_u32)GetTickCount() + 5000u;
    while ((d4_u32)GetTickCount() < deadline) {
        client_pump(&xbox);
        client_pump(&pc);
        if (xbox.proto.tcp_state == D4_TCP_READY && pc.proto.tcp_state == D4_TCP_READY &&
            xbox.proto.udp_state == D4_UDP_OK && pc.proto.udp_state == D4_UDP_OK &&
            xbox.proto.counters.udp_pongs_rx >= 1u) {
            break;
        }
        Sleep(10);
    }
    check(xbox.proto.tcp_state == D4_TCP_READY, "xbox WELCOME received");
    check(pc.proto.tcp_state == D4_TCP_READY, "pc WELCOME received");
    check(xbox.proto.udp_state == D4_UDP_OK, "xbox UDP HELLO_OK");
    check(pc.proto.udp_state == D4_UDP_OK, "pc UDP HELLO_OK");
    check(xbox.proto.counters.udp_pongs_rx >= 1u, "xbox UDP PONG received");
    check(d4_valid_number(xbox.proto.self_number) && d4_valid_number(pc.proto.self_number) &&
          xbox.proto.self_number != pc.proto.self_number, "distinct valid player numbers");

    /* 2. PC creates a NORMAL (non-crossplay) room: Console must NOT see it and MUST be refused on join */
    cb_rand_bytes(NULL, sid_pc, 8u);
    sid_pc[0] |= 0x80u;
    d4_record_clear(&rec);
    d4_record_set(&rec, "host", "1");
    rec_len = d4_record_encode(&rec, rec_buf, sizeof rec_buf);
    check(d4_proto_room_create(&pc.proto, sid_pc, 2u, 0u, rec_buf, rec_len, NULL, 0u), "pc normal ROOM_CREATE sent");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !pc.proto.req_create.done) pump_both(&xbox, &pc, 10u);
    check(pc.proto.req_create.done && pc.proto.req_create.status == 0u, "pc normal ROOM_CREATE accepted");

    check(d4_proto_room_search(&xbox.proto, 10u), "xbox ROOM_SEARCH sent");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !xbox.proto.req_search.done) pump_both(&xbox, &pc, 10u);
    check(xbox.proto.req_search.done && xbox.proto.req_search.count == 0u,
          "xbox ROOM_SEARCH hides PC normal room");

    check(d4_proto_room_join(&xbox.proto, sid_pc), "xbox ROOM_JOIN to PC normal room sent");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !xbox.proto.req_join.done) pump_both(&xbox, &pc, 10u);
    check(xbox.proto.req_join.done && xbox.proto.req_join.status != 0u,
          "xbox ROOM_JOIN to PC normal room refused by server");

    check(d4_proto_room_delete(&pc.proto, sid_pc), "pc deletes normal room");
    pump_both(&xbox, &pc, 100u);

    /* 3a. Console trying to create a room with PC-only rpo_alpha152=1 must be REFUSED by server! */
    cb_rand_bytes(NULL, sid_xb, 8u);
    sid_xb[0] |= 0x80u;
    d4_record_clear(&rec);
    d4_record_set(&rec, "rpo_alpha152", "1");
    rec_len = d4_record_encode(&rec, rec_buf, sizeof rec_buf);
    check(d4_proto_room_create(&xbox.proto, sid_xb, 2u, 0u, rec_buf, rec_len, NULL, 0u),
          "xbox non-vanilla ROOM_CREATE sent");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !xbox.proto.req_create.done) pump_both(&xbox, &pc, 10u);
    check(xbox.proto.req_create.done && xbox.proto.req_create.status != 0u,
          "server refused console room with rpo_alpha152=1");

    /* 3b. Console creates a clean vanilla room omitting rpo_crossplay:
     *     Server must accept and force rpo_crossplay=1 in ROOM_LIST. PC sees it and joins! */
    cb_rand_bytes(NULL, sid_xb, 8u);
    sid_xb[0] |= 0x80u;
    d4_record_clear(&rec);
    d4_record_set(&rec, "host", "1");
    rec_len = d4_record_encode(&rec, rec_buf, sizeof rec_buf);
    {
        d4_u8 fake_qos[16];
        memset(fake_qos, 0xAB, sizeof fake_qos);
        check(d4_proto_room_create(&xbox.proto, sid_xb, 2u, 0u, rec_buf, rec_len, fake_qos, sizeof fake_qos),
              "xbox vanilla ROOM_CREATE sent");
    }
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !xbox.proto.req_create.done) pump_both(&xbox, &pc, 10u);
    check(xbox.proto.req_create.done && xbox.proto.req_create.status == 0u, "xbox ROOM_CREATE accepted");

    check(d4_proto_room_search(&pc.proto, 10u), "pc ROOM_SEARCH sent");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline && !pc.proto.req_search.done) pump_both(&xbox, &pc, 10u);
    check(pc.proto.req_search.done && pc.proto.req_search.count == 1u, "pc sees xbox crossplay room");
    if (pc.proto.req_search.count == 1u) {
        D4Record parsed;
        check(memcmp(pc.proto.req_search.entries[0].sid, sid_xb, 8u) == 0, "pc search returned xbox sid");
        check(d4_record_decode(pc.proto.req_search.entries[0].record,
                               pc.proto.req_search.entries[0].record_len, &parsed),
              "pc decoded xbox room record");
        check(d4_record_get(&parsed, "rpo_crossplay") != NULL &&
              strcmp(d4_record_get(&parsed, "rpo_crossplay"), "1") == 0,
              "server forced rpo_crossplay=1 on console-hosted room");
    }

    check(d4_proto_room_join(&pc.proto, sid_xb), "pc ROOM_JOIN xbox crossplay room");
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline) {
        client_pump(&xbox);
        client_pump(&pc);
        if (pc.proto.req_join.done && xbox.proto.members.count == 2u && pc.proto.members.count == 2u) break;
        Sleep(10);
    }
    check(pc.proto.req_join.done && pc.proto.req_join.status == 0u, "pc joined xbox crossplay room");
    check(xbox.proto.members.count == 2u && pc.proto.members.count == 2u, "both received 2-member MEMBERS");
    {
        size_t i;
        int saw_console = 0, saw_pc_nonconsole = 0;
        for (i = 0; i < pc.proto.members.count; i++) {
            const D4Member *m = &pc.proto.members.members[i];
            if (m->number == xbox.proto.self_number && (m->flags & D4_MEMBER_FLAG_CONSOLE) != 0u)
                saw_console = 1;
            if (m->number == pc.proto.self_number && (m->flags & D4_MEMBER_FLAG_CONSOLE) == 0u)
                saw_pc_nonconsole = 1;
        }
        check(saw_console, "MEMBERS carries MemberFlagConsole on xbox");
        check(saw_pc_nonconsole, "MEMBERS leaves MemberFlagConsole clear on PC");
    }

    /* 4. Relay probes: wait for both sides to measure peer RTT over D4RM relay */
    deadline = (d4_u32)GetTickCount() + 3000u;
    while ((d4_u32)GetTickCount() < deadline) {
        d4_u32 ms1 = 0, ms2 = 0;
        client_pump(&xbox);
        client_pump(&pc);
        if (d4_proto_peer_ping_ms(&xbox.proto, pc.proto.self_number, &ms1) &&
            d4_proto_peer_ping_ms(&pc.proto, xbox.proto.self_number, &ms2)) {
            break;
        }
        Sleep(10);
    }
    {
        d4_u32 ms1 = 9999u, ms2 = 9999u;
        check(d4_proto_peer_ping_ms(&xbox.proto, pc.proto.self_number, &ms1), "xbox measured PC peer RTT");
        check(d4_proto_peer_ping_ms(&pc.proto, xbox.proto.self_number, &ms2), "pc measured xbox peer RTT");
        check(xbox.proto.counters.probe_pongs_tx >= 1u, "xbox echoed PC chan-1 relay probe");
    }

    /* 5. PC sends 0xFFB1 2-piece input bundle -> Xbox unpacks oldest-first (f100, f101), deduplicates f101 on f102 */
    {
        d4_u8 f100[53], f101[53], f102[53], bun1[200], bun2[200];
        d4_u8 rx[200];
        d4_u32 from = 0;
        size_t bl1, bl2, rlen = 0;
        d4_u64 mid = (d4_u64)0x0102030405060708ull;
        make_type9_input(mid, pc.proto.self_xuid, 100u, 0xA0u, f100);
        make_type9_input(mid, pc.proto.self_xuid, 101u, 0xA1u, f101);
        make_type9_input(mid, pc.proto.self_xuid, 102u, 0xA2u, f102);

        bl1 = pack_2piece_bundle(f101, 53u, f100, 53u, bun1, sizeof bun1);
        check(d4_proto_send_game(&pc.proto, xbox.proto.self_number, bun1, bl1), "pc sent 0xFFB1 bundle 1");
        pump_both(&xbox, &pc, 80u);

        check(d4_proto_recv_game(&xbox.proto, &from, rx, sizeof rx, &rlen) &&
              from == pc.proto.self_number && rlen == 53u && memcmp(rx, f100, 53u) == 0,
              "xbox unpacked repeat frame 100 first");
        check(d4_proto_recv_game(&xbox.proto, &from, rx, sizeof rx, &rlen) &&
              from == pc.proto.self_number && rlen == 53u && memcmp(rx, f101, 53u) == 0,
              "xbox unpacked primary frame 101 second");

        bl2 = pack_2piece_bundle(f102, 53u, f101, 53u, bun2, sizeof bun2);
        check(d4_proto_send_game(&pc.proto, xbox.proto.self_number, bun2, bl2), "pc sent 0xFFB1 bundle 2");
        pump_both(&xbox, &pc, 80u);

        check(d4_proto_recv_game(&xbox.proto, &from, rx, sizeof rx, &rlen) &&
              rlen == 53u && memcmp(rx, f102, 53u) == 0,
              "xbox deduped seen repeat f101 and delivered primary f102");
        check(!d4_proto_recv_game(&xbox.proto, &from, rx, sizeof rx, &rlen),
              "xbox ring empty after bundle 2");
    }

    /* 6. PC sends 0xFFB2 (ready) and 0xFFB3 (rbcap) -> Xbox drops both cleanly */
    {
        d4_u8 ready_pkt[10], rbcap_pkt[8], rx[64];
        d4_u32 from = 0;
        size_t rlen = 0;
        memset(ready_pkt, 0, sizeof ready_pkt);
        d4_put_be16(ready_pkt, D4_MAGIC_READY);
        memset(rbcap_pkt, 0, sizeof rbcap_pkt);
        d4_put_be16(rbcap_pkt, D4_MAGIC_RBCAP);
        check(d4_proto_send_game(&pc.proto, xbox.proto.self_number, ready_pkt, sizeof ready_pkt), "pc sent 0xFFB2");
        check(d4_proto_send_game(&pc.proto, xbox.proto.self_number, rbcap_pkt, sizeof rbcap_pkt), "pc sent 0xFFB3");
        pump_both(&xbox, &pc, 80u);
        check(xbox.proto.counters.pc_ctrl_dropped == 2u, "xbox dropped both 0xFFB2 and 0xFFB3");
        check(!d4_proto_recv_game(&xbox.proto, &from, rx, sizeof rx, &rlen),
              "0xFFB2/0xFFB3 never enter xbox game ring");
    }

    /* 7. Live 0xFFB4 desync digest check: matching tick -> OK; 2 consecutive mismatches -> alert! */
    {
        d4_u8 s0[D4_SIDE_LEN], s1[D4_SIDE_LEN], mt[D4_MT_LEN];
        D4DesyncCheck c_ok, c_bad1, c_bad2;
        d4_u32 mk = d4_desync_match_key((d4_u64)0x1122334455667788ull);
        memset(s0, 0x42, sizeof s0);
        memset(s1, 0x24, sizeof s1);
        memset(mt, 0x77, sizeof mt);

        c_ok.match_key = mk; c_ok.tick = 30u; c_ok.state = d4_compute_fight_state_hash(s0, s1, mt);
        d4_proto_note_and_send_desync(&xbox.proto, &c_ok);
        d4_proto_note_and_send_desync(&pc.proto, &c_ok);
        pump_both(&xbox, &pc, 80u);
        check(xbox.proto.counters.desync_matched == 1u && xbox.proto.counters.desync_confirmed == 0u,
              "matching 0xFFB4 tick passes with 0 desyncs");

        /* Tick 60 and Tick 90 differ -> confirmed desync! */
        c_bad1.match_key = mk; c_bad1.tick = 60u; c_bad1.state = c_ok.state ^ 1u;
        d4_proto_note_and_send_desync(&xbox.proto, &c_bad1);
        c_bad1.state ^= 0xFFu;
        d4_proto_note_and_send_desync(&pc.proto, &c_bad1);
        pump_both(&xbox, &pc, 60u);
        check(xbox.proto.counters.desync_confirmed == 0u, "single mismatched 0xFFB4 tick does not false-alarm");

        c_bad2.match_key = mk; c_bad2.tick = 90u; c_bad2.state = c_ok.state ^ 2u;
        d4_proto_note_and_send_desync(&xbox.proto, &c_bad2);
        c_bad2.state ^= 0xEEu;
        d4_proto_note_and_send_desync(&pc.proto, &c_bad2);
        pump_both(&xbox, &pc, 80u);
        check(xbox.proto.counters.desync_confirmed == 1u && xbox.desync_cb_count == 1 && xbox.desync_cb_tick == 90u,
              "2 consecutive mismatched 0xFFB4 ticks trigger confirmed desync callback");
    }

    /* 8. Console -> PC plain type-9 input crosses relay cleanly */
    {
        d4_u8 xb_in[53], rx[128];
        d4_u32 from = 0;
        size_t rlen = 0;
        make_type9_input((d4_u64)0x0102030405060708ull, xbox.proto.self_xuid, 100u, 0x55u, xb_in);
        check(d4_proto_send_game(&xbox.proto, pc.proto.self_number, xb_in, sizeof xb_in), "xbox sent type-9 input");
        pump_both(&xbox, &pc, 80u);
        check(d4_proto_recv_game(&pc.proto, &from, rx, sizeof rx, &rlen) &&
              from == xbox.proto.self_number && rlen == 53u && memcmp(rx, xb_in, 53u) == 0,
              "pc received xbox type-9 input intact over relay");
    }

    /* 8b. Live unranked crossplay match attestation (MATCH_START + MATCH_RESULT -> MATCH_SETTLED) */
    {
        d4_u64 ta[1], tb[1];
        ta[0] = xbox.proto.self_xuid;
        tb[0] = pc.proto.self_xuid;
        check(d4_proto_match_start(&xbox.proto, sid_xb, 1u, 0u, 0u, 2u, ta, 1u, tb, 1u),
              "live xbox MATCH_START sent");
        check(d4_proto_match_start(&pc.proto, sid_xb, 1u, 0u, 0u, 2u, ta, 1u, tb, 1u),
              "live pc MATCH_START sent");
        pump_both(&xbox, &pc, 80u);
        check(d4_proto_match_result(&xbox.proto, sid_xb, 1u, D4_MATCH_OUTCOME_TEAM_B_WIN),
              "live xbox MATCH_RESULT sent");
        check(d4_proto_match_result(&pc.proto, sid_xb, 1u, D4_MATCH_OUTCOME_TEAM_B_WIN),
              "live pc MATCH_RESULT sent");
        deadline = (d4_u32)GetTickCount() + 3000u;
        while ((d4_u32)GetTickCount() < deadline &&
               (pc.proto.counters.match_settled_rx == 0u || xbox.proto.counters.match_settled_rx == 0u)) {
            pump_both(&xbox, &pc, 15u);
        }
        check(pc.proto.counters.match_settled_rx >= 1u && xbox.proto.counters.match_settled_rx >= 1u,
              "live crossplay MATCH_START/MATCH_RESULT settled by real d4ro-server.exe");
    }

    /* 9. Live host migration (ROOM_DELETE -> hostless MEMBERS -> ROOM_CLAIM in place by survivor!) */
    check(d4_proto_room_delete(&xbox.proto, sid_xb), "xbox deletes crossplay room");
    deadline = (d4_u32)GetTickCount() + 2000u;
    while ((d4_u32)GetTickCount() < deadline && pc.proto.members.count != 1u) pump_both(&xbox, &pc, 15u);
    check(!xbox.proto.has_room, "xbox cleared room on ROOM_DELETE");
    check(pc.proto.members.count == 1u && pc.proto.members.members[0].number == pc.proto.self_number,
          "pc received host-absent 1-member MEMBERS after xbox ROOM_DELETE");
    {
        d4_u8 fb_sid[8];
        cb_rand_bytes(NULL, fb_sid, 8u);
        fb_sid[0] |= 0x80u;
        d4_record_clear(&rec);
        d4_record_set(&rec, "host", "1");
        d4_record_set(&rec, "rpo_crossplay", "1");
        rec_len = d4_record_encode(&rec, rec_buf, sizeof rec_buf);
        check(d4_proto_room_claim(&pc.proto, sid_xb, fb_sid, 2u, 0u, rec_buf, rec_len, NULL, 0u),
              "live survivor ROOM_CLAIM sent to d4ro-server.exe");
        deadline = (d4_u32)GetTickCount() + 3000u;
        while ((d4_u32)GetTickCount() < deadline && !pc.proto.req_create.done) pump_both(&xbox, &pc, 15u);
        check(pc.proto.req_create.done && pc.proto.req_create.status == 0u &&
              pc.proto.hosting == 1 && memcmp(pc.proto.req_create.sid, sid_xb, 8u) == 0,
              "live survivor ROOM_CLAIM accepted in place by d4ro-server.exe (same sid)");
    }
    check(d4_proto_room_delete(&pc.proto, sid_xb), "migrated host deletes crossplay room");
    pump_both(&xbox, &pc, 100u);
    check(!pc.proto.has_room, "migrated host cleared room on ROOM_DELETE");

    client_stop(&xbox);
    client_stop(&pc);
    WSACleanup();

    printf("d4ro_360_interop: %d checks, %d failures\n", g_checks, g_fails);
    return g_fails == 0 ? 0 : 1;
}

#endif /* !D4_TEST_XXH_BE */
