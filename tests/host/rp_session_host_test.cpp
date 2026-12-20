// Host test for the retail online proof's session answers (src/retail/rp_session.h, rp_session.cpp): the decoding of
// XUserSetContext, XUserSetProperty, XSessionCreate and XSessionSearch, the value sizes kept, the session id's rule,
// the info and nonce bytes, the session record and its reading back, and the search reply's bytes. Built and run by
// run_rp_session_test.bat (with rp_rules.cpp, for XnAddrBytes). Writes no file.
//
// Every expected byte string is written out here from the reference's structures (fork: src/xenia/kernel/xnet.h:520-560
// and :1492-1589, src/xenia/kernel/xam/user_property.h:24-39, user_data.h:67-86, xam/apps/xgi_app.cc:69-85) with this
// file's own Put32/Put64 at literal offsets, never through rp_session. The XNADDR of copy k is written out literally from
// rp_rules.h's comment (10.99.0.k twice, port 1000, CC CC CC CC CC k, 10.99.0.k, 12 zeros, 01, 3 zeros).
//
// Fixtures chosen against the likeliest wrong versions: values whose bytes are not their own reverse (a little-endian
// slip fails), a results address that is not a multiple of 0x100 (an offset written in place of an address fails), one
// result (its array ends at 100, so a block written without the 8-alignment lands at 100, not 104) and two results (no
// padding), a context count different from the property count (swapped count fields fail), sizes exactly large enough
// and one byte short, a count asked below the sessions found, the searcher's own session first in the list (a writer
// that leaves out the wrong one, or none, fails), a session id random value whose top byte is not 0 (a rule that ORs
// 0x80 in without masking gives 0xFF.., not 0x80..), and settings beyond the record's key limit.

#include "../../src/retail/rp_session.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::rp::session;
using Bytes = std::vector<uint8_t>;
using doa4::rp::meet::Record;

static void Put32(Bytes& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
static void Put64(Bytes& b, size_t at, uint64_t v) {
  Put32(b, at, uint32_t(v >> 32));
  Put32(b, at + 4, uint32_t(v));
}
static void Put16(Bytes& b, size_t at, uint16_t v) {
  b[at] = uint8_t(v >> 8);
  b[at + 1] = uint8_t(v);
}

static long FirstDiff(const Bytes& a, const Bytes& b) {
  const size_t n = a.size() < b.size() ? a.size() : b.size();
  for (size_t i = 0; i < n; ++i) {
    if (a[i] != b[i]) return long(i);
  }
  return a.size() == b.size() ? -1 : long(n);
}
static bool Same(const Bytes& got, const Bytes& want) {
  const long d = FirstDiff(got, want);
  if (d >= 0) {
    std::printf("  bytes differ at %ld (got size %zu, want size %zu)\n", d, got.size(), want.size());
  }
  return d < 0;
}

// The XNADDR of copy k as rp_rules.h's comment states it, at `at` in `b`.
static void PutXnAddr(Bytes& b, size_t at, uint8_t k) {
  const uint8_t x[36] = {0x0A, 0x63, 0x00, k, 0x0A, 0x63, 0x00, k, 0x03, 0xE8, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, k,
                         0x0A, 0x63, 0x00, k, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x01, 0, 0, 0};
  std::memcpy(b.data() + at, x, 36);
}
// An XSESSION_INFO at `at`: id big-endian, copy k's XNADDR, the key 00..0F.
static void PutInfo(Bytes& b, size_t at, uint64_t id, uint8_t k) {
  Put64(b, at, id);
  PutXnAddr(b, at + 8, k);
  for (int i = 0; i < 16; ++i) b[at + 44 + i] = uint8_t(i);
}

static SearchRequest Search(uint32_t num_results, uint32_t size, uint32_t at) {
  SearchRequest r;
  r.num_results = num_results;
  r.results_size = size;
  r.results_ptr = at;
  return r;
}

int main() {
  {  // XUserSetContext (fork xgi_app.cc:69-75): user +0, unused +4, xuid +8, id +16, value +20
    Bytes b(0x18, 0);
    Put32(b, 0, 0x01020304);
    Put32(b, 4, 0xDEADBEEF);
    Put64(b, 8, 0x0009000000000002ull);
    Put32(b, 16, 0x0000800A);
    Put32(b, 20, 0x11223344);
    const ContextRequest c = DecodeContext(std::span<const uint8_t, 0x18>(b.data(), 0x18));
    CHECK(c.user_index == 0x01020304 && c.xuid == 0x0009000000000002ull && c.id == 0x800A && c.value == 0x11223344);
    CHECK(c.user_index != 0x04030201 && c.id != 0x0A800000);  // NOT little-endian
  }
  {  // XUserSetProperty (fork xgi_app.cc:77-85): user +0, unused +4, xuid +8, id +16, size +20, data +24
    Bytes b(0x20, 0);
    Put32(b, 0, 0x00000001);
    Put32(b, 4, 0xFFFFFFFF);
    Put64(b, 8, 0x0102030405060708ull);
    Put32(b, 16, 0x10000085);
    Put32(b, 20, 0x00000004);
    Put32(b, 24, 0x70997A90);
    Put32(b, 28, 0xAAAAAAAA);
    const PropertyRequest p = DecodeProperty(std::span<const uint8_t, 0x20>(b.data(), 0x20));
    CHECK(p.user_index == 1 && p.xuid == 0x0102030405060708ull && p.id == 0x10000085 && p.size == 4 &&
          p.data_ptr == 0x70997A90);
  }
  {  // ValueSize (fork user_data.h:171-191): the size given when 4 or 8; else 4 for context (0), int32 (1), float (5);
     // else 8; none for wide string (4) and binary (6)
    CHECK(ValueSize(0x10000001, 4) == 4u);
    CHECK(ValueSize(0x10000001, 8) == 8u);  // the given 8 stands even for an int32 id
    CHECK(ValueSize(0x10000001, 0) == 4u);
    CHECK(ValueSize(0x10000001, 3) == 4u);
    CHECK(ValueSize(0x00000003, 5) == 4u);
    CHECK(ValueSize(0x50000002, 0) == 4u);
    CHECK(ValueSize(0x20000003, 0) == 8u);
    CHECK(ValueSize(0x30000003, 7) == 8u);
    CHECK(ValueSize(0x70000003, 1) == 8u);
    CHECK(ValueSize(0x20000003, 4) == 4u);  // the given 4 stands even for an int64 id
    CHECK(!ValueSize(0x40000001, 4).has_value());
    CHECK(!ValueSize(0x60000001, 8).has_value());
    CHECK(!ValueSize(0x6000FFFF, 0).has_value());
  }
  {  // XSessionCreate's request (fork xnet.h:1580-1589)
    Bytes b(0x1C, 0);
    Put32(b, 0, 0xDEADF00D);
    Put32(b, 4, 0x0000002F);
    Put32(b, 8, 0x00000010);
    Put32(b, 12, 0x00000002);
    Put32(b, 16, 0x00000000);
    Put32(b, 20, 0x82E6D998);
    Put32(b, 24, 0x82E6D990);
    const CreateRequest c = DecodeCreate(std::span<const uint8_t, 0x1C>(b.data(), 0x1C));
    CHECK(c.object == 0xDEADF00D && c.flags == 0x2F && c.public_slots == 16 && c.private_slots == 2 &&
          c.user_index == 0 && c.info_ptr == 0x82E6D998 && c.nonce_ptr == 0x82E6D990);
    CHECK(Hosts(0x2F) && Hosts(0x3F) && Hosts(0x01));
    CHECK(!Hosts(0x2E) && !Hosts(0x3E) && !Hosts(0x00));  // the joiner's flags (reading B6)
  }
  {  // the session id (fork xnet.h:1681-1686, XNKID_ONLINE_PEER 0x80 at :1635)
    CHECK(SessionId(0x0123456789ABCDEFull) == 0x8023456789ABCDEFull);
    CHECK(SessionId(0xFFFFFFFFFFFFFFFFull) == 0x80FFFFFFFFFFFFFFull);  // NOT 0xFF.. (no mask)
    CHECK(SessionId(0x7F00000000000000ull) == 0x8000000000000000ull);
    CHECK(SessionId(0) == 0x8000000000000000ull);
    CHECK((SessionId(0x5A5A5A5A5A5A5A5Aull) >> 56) == 0x80);
  }
  {  // the key, the info and the nonce bytes
    const auto k = Key();
    bool key_ok = true;
    for (int i = 0; i < 16; ++i) key_ok = key_ok && k[i] == uint8_t(i);
    CHECK(key_ok);
    Bytes want(60, 0);
    PutInfo(want, 0, 0x8023456789ABCDEFull, 2);
    const auto info = InfoBytes(0x8023456789ABCDEFull, 2);
    CHECK(Same(Bytes(info.begin(), info.end()), want));
    Bytes want1(60, 0);
    PutInfo(want1, 0, 0x80000000000000FFull, 1);
    const auto info1 = InfoBytes(0x80000000000000FFull, 1);
    CHECK(Same(Bytes(info1.begin(), info1.end()), want1));
    Bytes nonce(8, 0);
    Put64(nonce, 0, 0x0123456789ABCDEFull);
    const auto n = NonceBytes(0x0123456789ABCDEFull);
    CHECK(Same(Bytes(n.begin(), n.end()), nonce));
    CHECK(IdText(0x8023456789ABCDEFull) == "8023456789ABCDEF" && IdText(0x80000000000000FFull) == "80000000000000FF");
  }
  Settings settings;
  settings.contexts = {{0x800A, 1}, {0x800B, 0}, {3, 2}, {4, 1}, {5, 0x1C}, {8, 0x0A}};
  settings.properties = {{0x10000001, {0x00, 0x01, 0x02, 0x03}},
                         {0x10000084, {0x00, 0x00, 0x00, 0x00}},
                         {0x10000085, {0x00, 0x00, 0x00, 0x13}},
                         {0x20000009, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}}};
  CreateRequest create;
  create.flags = 0x2F;
  create.public_slots = 16;
  create.private_slots = 0;
  {  // the session record: every key in its one form
    const Record r = SessionRecord(1, create, 0x0123456789ABCDEFull, settings);
    const Record want = {{"host", "1"},
                         {"flags", "0000002F"},
                         {"public", "16"},
                         {"private", "0"},
                         {"open_public", "16"},
                         {"open_private", "0"},
                         {"filled_public", "0"},
                         {"filled_private", "0"},
                         {"nonce", "0123456789ABCDEF"},
                         {"ctx_00000003", "00000002"},
                         {"ctx_00000004", "00000001"},
                         {"ctx_00000005", "0000001C"},
                         {"ctx_00000008", "0000000A"},
                         {"ctx_0000800a", "00000001"},
                         {"ctx_0000800b", "00000000"},
                         {"prop_10000001", "00010203"},
                         {"prop_10000084", "00000000"},
                         {"prop_10000085", "00000013"},
                         {"prop_20000009", "0102030405060708"}};
    CHECK(r == want);
    if (r != want) {
      for (const auto& [k, v] : r) std::printf("  got %s=%s\n", k.c_str(), v.c_str());
    }
    // every key is the store's form (a-z, 0-9, _), so the store accepts the record
    bool keys_ok = true;
    for (const auto& [k, v] : r) {
      for (char c : k) keys_ok = keys_ok && ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_');
    }
    CHECK(keys_ok);
    // read back: the same session
    std::string why;
    const auto s = FromRecord(0x8023456789ABCDEFull, r, why);
    CHECK(s.has_value() && why.empty());
    if (s) {
      CHECK(s->id == 0x8023456789ABCDEFull && s->host == 1 && s->open_public == 16 && s->open_private == 0 &&
            s->filled_public == 0 && s->filled_private == 0);
      CHECK(s->contexts.size() == 6 && s->contexts[0] == std::make_pair(3u, 2u) &&
            s->contexts[5] == std::make_pair(0x800Bu, 0u));
      CHECK(s->properties.size() == 4 && s->properties[3].first == 0x20000009 && s->properties[3].second.size() == 8 &&
            s->properties[3].second[7] == 0x08);
    }
  }
  {  // the key limit: contexts first, each kind ascending by id, at most kMaxSettings (55) of both
    CHECK(kMaxSettings == 55);
    Settings many;
    for (uint32_t i = 0; i < 50; ++i) many.contexts[i + 1] = i;
    for (uint32_t i = 0; i < 10; ++i) many.properties[0x10000001 + i] = {0, 0, 0, uint8_t(i)};
    const Record r = SessionRecord(2, create, 1, many);
    CHECK(r.size() == 64);
    CHECK(r.count("ctx_00000032") == 1 && r.count("prop_10000005") == 1);  // the 50th context, the 5th property
    CHECK(r.count("prop_10000006") == 0);                                   // the 6th property is the 56th setting
    Settings ctx_only;
    for (uint32_t i = 0; i < 56; ++i) ctx_only.contexts[i] = i;
    const Record r2 = SessionRecord(2, create, 1, ctx_only);
    CHECK(r2.size() == 64 && r2.count("ctx_00000036") == 1 && r2.count("ctx_00000037") == 0);
    Settings at_limit;
    for (uint32_t i = 0; i < 55; ++i) at_limit.contexts[i] = i;
    CHECK(SessionRecord(2, create, 1, at_limit).size() == 64);
  }
  {  // FromRecord: a record that breaks the form is unreadable, naming the key; an unknown key is left alone
    const Record good = SessionRecord(2, create, 7, settings);
    std::string why;
    CHECK(FromRecord(1, good, why).has_value() && why.empty());
    auto with = [&](const std::string& k, const std::string& v) {
      Record r = good;
      r[k] = v;
      return r;
    };
    auto without = [&](const std::string& k) {
      Record r = good;
      r.erase(k);
      return r;
    };
    struct Bad {
      Record r;
      const char* key;
    };
    const std::vector<Bad> bad = {
        {with("host", "3"), "host"},          {with("host", "0"), "host"},
        {with("host", "01"), "host"},         {without("host"), "host"},
        {with("open_public", "x"), "open_public"},
        {with("open_public", "4294967296"), "open_public"},
        {with("filled_private", ""), "filled_private"},
        {without("open_private"), "open_private"},
        {without("filled_public"), "filled_public"},
        {with("ctx_00000003", "2"), "ctx_00000003"},
        {with("ctx_00000003", "0000000g"), "ctx_00000003"},
        {with("ctx_3", "00000002"), "ctx_3"},
        {with("prop_10000001", "000102"), "prop_10000001"},
        {with("prop_10000001", "0001020"), "prop_10000001"},
        {with("prop_10000001", "000102030405"), "prop_10000001"},
        {with("prop_1000000x", "00010203"), "prop_1000000x"},
    };
    for (const Bad& b : bad) {
      std::string w;
      const bool unreadable = !FromRecord(1, b.r, w).has_value();
      CHECK(unreadable && w.find(b.key) != std::string::npos);
      if (!unreadable || w.find(b.key) == std::string::npos) std::printf("  key %s: why '%s'\n", b.key, w.c_str());
    }
    CHECK(FromRecord(1, with("host", "2"), why).has_value());
    CHECK(FromRecord(1, with("open_public", "4294967295"), why).has_value());
    CHECK(FromRecord(1, with("zzz", "anything"), why).has_value());
    CHECK(FromRecord(1, with("prop_10000001", "0001020304050607"), why).has_value());
  }
  {  // XSessionSearch's request (fork xnet.h:1492-1503)
    Bytes b(0x20, 0);
    Put32(b, 0, 0x00000000);
    Put32(b, 4, 0x00000001);
    Put32(b, 8, 0x00000019);
    Put16(b, 12, 0x0003);
    Put16(b, 14, 0x0005);
    Put32(b, 16, 0x82E71858);
    Put32(b, 20, 0x82E71888);
    Put32(b, 24, 0x00003974);
    Put32(b, 28, 0x82E71854);
    const SearchRequest s = DecodeSearch(std::span<const uint8_t, 0x20>(b.data(), 0x20));
    CHECK(s.proc_index == 0 && s.user_index == 1 && s.num_results == 25 && s.num_props == 3 && s.num_ctx == 5 &&
          s.props_ptr == 0x82E71858 && s.ctx_ptr == 0x82E71888 && s.results_size == 14708 &&
          s.results_ptr == 0x82E71854);
  }
  // Sessions for the search. A: host 1, two contexts and one 4-byte property. B: host 2, nothing set, slots 12/4/2/1.
  // C: host 2, one context and one 8-byte property.
  Session a;
  a.id = 0x8011223344556677ull;
  a.host = 1;
  a.open_public = 16;
  a.contexts = {{3, 2}, {0x800A, 1}};
  a.properties = {{0x10000001, {0x00, 0x01, 0x02, 0x03}}};
  Session b;
  b.id = 0x80AABBCCDDEEFF00ull;
  b.host = 2;
  b.open_public = 12;
  b.open_private = 4;
  b.filled_public = 2;
  b.filled_private = 1;
  Session c;
  c.id = 0x80000000000000C3ull;
  c.host = 2;
  c.open_public = 15;
  c.filled_public = 1;
  c.contexts = {{8, 0x0A}};
  c.properties = {{0x20000009, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}}};
  const uint32_t at = 0x70990010;  // not a multiple of 0x100
  // the expected reply for A alone: header, result at 8 (ends at 100), contexts at 104 (2 x 8), property at 120 (24)
  Bytes want_a(144, 0);
  Put32(want_a, 0, 1);
  Put32(want_a, 4, at + 8);
  PutInfo(want_a, 8, a.id, 1);
  Put32(want_a, 8 + 60, 16);
  Put32(want_a, 8 + 64, 0);
  Put32(want_a, 8 + 68, 0);
  Put32(want_a, 8 + 72, 0);
  Put32(want_a, 8 + 76, 1);          // property count
  Put32(want_a, 8 + 80, 2);          // context count
  Put32(want_a, 8 + 84, at + 120);   // properties
  Put32(want_a, 8 + 88, at + 104);   // contexts
  Put32(want_a, 104, 3);
  Put32(want_a, 108, 2);
  Put32(want_a, 112, 0x800A);
  Put32(want_a, 116, 1);
  Put32(want_a, 120, 0x10000001);
  want_a[128] = 0x01;  // X_USER_DATA type INT32
  Put32(want_a, 136, 0x00010203);
  {  // one result, searched by copy 2: the bytes
    const SearchReply r = BuildSearch(Search(25, 14708, at), {a}, 2);
    CHECK(r.code == kSuccess && r.ids.size() == 1 && r.ids[0] == a.id && r.own == 0 && r.no_room == 0 &&
          r.over_count == 0);
    CHECK(Same(r.bytes, want_a));
    // the exact size is enough; one byte short and A no longer fits whole: no result, the header only
    const SearchReply exact = BuildSearch(Search(25, 144, at), {a}, 2);
    CHECK(exact.code == kSuccess && Same(exact.bytes, want_a));
    const SearchReply short1 = BuildSearch(Search(25, 143, at), {a}, 2);
    Bytes header_only(8, 0);
    Put32(header_only, 4, at + 8);
    CHECK(short1.code == kSuccess && short1.ids.empty() && short1.no_room == 1 && Same(short1.bytes, header_only));
    CHECK(short1.bytes.size() <= 143);
  }
  {  // the searcher's own session is left out (fork XLiveAPI.cpp:1167-1173): A is copy 1's
    const SearchReply r = BuildSearch(Search(25, 14708, at), {a}, 1);
    Bytes header_only(8, 0);
    Put32(header_only, 4, at + 8);  // NOT 0: the pointer is the first result's address whatever the count
    CHECK(r.code == kSuccess && r.ids.empty() && r.own == 1 && Same(r.bytes, header_only));
  }
  // two results, B then C, searched by copy 1 with A (its own) first: array 8 + 2 x 92 = 192 (no padding);
  // B has no blocks (pointers 0); C's context at 192, its property at 200
  Bytes want_bc(224, 0);
  Put32(want_bc, 0, 2);
  Put32(want_bc, 4, at + 8);
  PutInfo(want_bc, 8, b.id, 2);
  Put32(want_bc, 8 + 60, 12);
  Put32(want_bc, 8 + 64, 4);
  Put32(want_bc, 8 + 68, 2);
  Put32(want_bc, 8 + 72, 1);
  PutInfo(want_bc, 100, c.id, 2);
  Put32(want_bc, 100 + 60, 15);
  Put32(want_bc, 100 + 68, 1);
  Put32(want_bc, 100 + 76, 1);
  Put32(want_bc, 100 + 80, 1);
  Put32(want_bc, 100 + 84, at + 200);
  Put32(want_bc, 100 + 88, at + 192);
  Put32(want_bc, 192, 8);
  Put32(want_bc, 196, 0x0A);
  Put32(want_bc, 200, 0x20000009);
  want_bc[208] = 0x02;  // X_USER_DATA type INT64
  Put64(want_bc, 216, 0x0102030405060708ull);
  {
    const SearchReply r = BuildSearch(Search(25, 14708, at), {a, b, c}, 1);
    CHECK(r.code == kSuccess && r.ids.size() == 2 && r.own == 1 && r.no_room == 0);
    CHECK(Same(r.bytes, want_bc));
    // exact size and one short: then only B fits (array of one, B has no blocks: 100 bytes)
    const SearchReply exact = BuildSearch(Search(25, 224, at), {a, b, c}, 1);
    CHECK(exact.code == kSuccess && exact.ids.size() == 2 && Same(exact.bytes, want_bc));
    const SearchReply short1 = BuildSearch(Search(25, 223, at), {a, b, c}, 1);
    CHECK(short1.code == kSuccess && short1.ids.size() == 1 && short1.ids[0] == b.id && short1.no_room == 1);
    CHECK(short1.bytes.size() == 100 && short1.bytes.size() <= 223);
    if (short1.bytes.size() == 100) {
      Bytes b_only(want_bc.begin(), want_bc.begin() + 100);
      Put32(b_only, 0, 1);
      CHECK(Same(short1.bytes, b_only));
    }
    // the count asked: one of two
    const SearchReply one = BuildSearch(Search(1, 14708, at), {a, b, c}, 1);
    CHECK(one.code == kSuccess && one.ids.size() == 1 && one.ids[0] == b.id && one.over_count == 1 &&
          one.no_room == 0 && one.bytes.size() == 100);
    const SearchReply zero = BuildSearch(Search(0, 14708, at), {a, b, c}, 1);
    CHECK(zero.code == kSuccess && zero.ids.empty() && zero.over_count == 2 && zero.bytes.size() == 8);
    // searched by copy 2: A only (B and C are its own); copy 3 (no such copy) sees all three
    const SearchReply by2 = BuildSearch(Search(25, 14708, at), {a, b, c}, 2);
    CHECK(by2.code == kSuccess && by2.ids.size() == 1 && by2.ids[0] == a.id && by2.own == 2);
    CHECK(BuildSearch(Search(25, 14708, at), {a, b, c}, 3).ids.size() == 3);
  }
  {  // refusals: no address, a buffer below the header, a buffer past the end of guest space; the edges accepted
    CHECK(BuildSearch(Search(25, 14708, 0), {a}, 2).code == kInvalidArg);
    const SearchReply r7 = BuildSearch(Search(25, 7, at), {a}, 2);
    CHECK(r7.code == kInvalidArg && r7.bytes.empty());
    const SearchReply r8 = BuildSearch(Search(25, 8, at), {a}, 2);
    CHECK(r8.code == kSuccess && r8.bytes.size() == 8 && r8.no_room == 1);
    const SearchReply wrap = BuildSearch(Search(25, 0x1001, 0xFFFFF000), {a}, 2);
    CHECK(wrap.code == kInvalidArg && wrap.bytes.empty());
    const SearchReply top = BuildSearch(Search(25, 0x1000, 0xFFFFF000), {a}, 2);
    CHECK(top.code == kSuccess && top.ids.size() == 1);
    CHECK(BuildSearch(Search(25, 14708, at), {}, 2).code == kSuccess);
  }
  {  // no result has a count with a null pointer, or a pointer outside the reply, over 25 sessions
    std::vector<Session> many;
    for (uint32_t i = 0; i < 30; ++i) {
      Session s = (i % 3 == 0) ? a : (i % 3 == 1) ? b : c;
      s.id = 0x8000000000000100ull + i;
      s.host = 2;
      many.push_back(s);
    }
    const SearchReply r = BuildSearch(Search(25, 14708, at), many, 1);
    CHECK(r.code == kSuccess && r.ids.size() == 25 && r.over_count == 5 && r.bytes.size() <= 14708);
    bool ok = r.bytes.size() >= 8;
    for (size_t i = 0; ok && i < r.ids.size(); ++i) {
      const size_t base = 8 + 92 * i;
      auto get = [&](size_t off) {
        return uint32_t(r.bytes[off]) << 24 | uint32_t(r.bytes[off + 1]) << 16 | uint32_t(r.bytes[off + 2]) << 8 |
               uint32_t(r.bytes[off + 3]);
      };
      const uint32_t np = get(base + 76), nc = get(base + 80), pp = get(base + 84), cp = get(base + 88);
      ok = ok && (np == 0) == (pp == 0) && (nc == 0) == (cp == 0);
      ok = ok && (pp == 0 || (pp >= at && pp - at + np * 24 <= r.bytes.size() && (pp - at) % 8 == 0));
      ok = ok && (cp == 0 || (cp >= at && cp - at + nc * 8 <= r.bytes.size() && (cp - at) % 8 == 0));
    }
    CHECK(ok);
  }

  // ---- ruling R94: the put tried again on a later frame step; the game's answer never depends on it ----
  // A fake store put: fails its first `fail_first` calls (all when -1), records every call, and (on the call numbered
  // `nested_at`) calls back into the Putter as another thread would, to show the Putter's mutex is not held across it.
  struct FakePut {
    int fail_first = 0;
    int calls = 0;
    std::vector<std::pair<uint64_t, Record>> seen;
    Putter* putter = nullptr;
    int nested_at = 0;
    uint64_t nested_id = 0;
    bool reentry_ok = true;
    uint64_t always_fail_id = 0;  // a put of this id always fails (0: none)
    doa4::rp::meet::Status operator()(uint64_t id, const Record& r) {
      ++calls;
      seen.emplace_back(id, r);
      if (putter && calls == nested_at) {
        try {
          (void)putter->Waiting();
          putter->Put(nested_id, Record{{"host", "2"}});  // its own first try is call nested_at + 1
        } catch (...) {
          reentry_ok = false;
        }
      }
      if (fail_first < 0 || calls <= fail_first || (always_fail_id != 0 && id == always_fail_id)) {
        return {false, "cannot replace it after 1 tries in 26.2 ms"};
      }
      return {true, ""};
    }
  };
  const Record rec = {{"host", "1"}, {"nonce", "0000000000000001"}};
  {  // P1 written at the first try: nothing waits, no step tries anything
    FakePut f;
    Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
    CHECK(p.Put(7, rec).ok && !p.Waiting() && f.calls == 1);
    CHECK(!p.Step(100).has_value() && f.calls == 1);
  }
  {  // P2 fails once, written at the next frame step; then nothing more
    FakePut f;
    f.fail_first = 1;
    Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
    const auto first = p.Put(7, rec);
    CHECK(!first.ok && p.Waiting() && f.calls == 1);
    const auto a = p.Step(101);
    CHECK(a.has_value() && a->id == 7 && a->tries == 2 && a->status.ok);
    CHECK(!p.Waiting() && f.calls == 2 && f.seen.size() == 2 && f.seen[1].first == 7 && f.seen[1].second == rec);
    CHECK(!p.Step(102).has_value() && !p.Step(200).has_value() && f.calls == 2);
  }
  {  // P3 never written: tried at the first step after the failure, then every kPutRetryFrames frames, still waiting
    CHECK(kPutRetryFrames == 30);
    FakePut f;
    f.fail_first = -1;
    Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
    CHECK(!p.Put(9, rec).ok);
    const auto a = p.Step(500);
    CHECK(a.has_value() && a->tries == 2 && !a->status.ok && p.Waiting());
    CHECK(!p.Step(501).has_value() && !p.Step(529).has_value() && f.calls == 2);  // 29 frames: not yet
    const auto b = p.Step(530);                                                    // 30 frames: due
    CHECK(b.has_value() && b->tries == 3 && !b->status.ok && p.Waiting() && f.calls == 3);
    CHECK(!p.Step(559).has_value() && p.Step(560).has_value() && f.calls == 4);
    // a frame counter that wraps keeps the spacing (unsigned difference)
    FakePut g;
    g.fail_first = -1;
    Putter q([&](uint64_t id, const Record& r) { return g(id, r); });
    q.Put(9, rec);
    CHECK(q.Step(0xFFFFFFF0u).has_value());
    CHECK(!q.Step(0x0000000Cu).has_value() && q.Step(0x0000000Eu).has_value());
  }
  {  // P4 a newer Put replaces a waiting record: the step tries the newer one only
    FakePut f;
    f.fail_first = 2;
    Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
    p.Put(1, rec);
    p.Put(2, rec);
    const auto a = p.Step(10);
    CHECK(a.has_value() && a->id == 2 && a->tries == 2 && a->status.ok && !p.Waiting());
    CHECK(f.calls == 3 && f.seen[2].first == 2);
    // P4b an older waiting record is dropped by a newer Put that is written at once: no step writes the older one
    FakePut g;
    g.fail_first = 1;
    Putter q([&](uint64_t id, const Record& r) { return g(id, r); });
    CHECK(!q.Put(1, rec).ok && q.Waiting());
    CHECK(q.Put(2, rec).ok && !q.Waiting() && !q.Step(10).has_value() && g.calls == 2);
  }
  {  // P5 a Put made while a step's put runs (another thread) is kept: the step's success does not clear it
    FakePut f;
    f.fail_first = -1;
    Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
    f.putter = &p;
    f.nested_at = 2;  // the step's put of id 1 makes a Put of id 2, which fails too
    f.nested_id = 2;
    p.Put(1, rec);
    const auto a = p.Step(10);
    CHECK(f.reentry_ok);  // the Putter's mutex was not held across the put
    CHECK(a.has_value() && a->id == 1 && p.Waiting() && f.calls == 3);
    f.fail_first = 0;
    const auto b = p.Step(11);  // the newer record (id 2) was never tried by a step: tried now
    CHECK(b.has_value() && b->id == 2 && b->status.ok && !p.Waiting());
    // P5b the step's put of the older record SUCCEEDS while the newer one, Put meanwhile, failed: the newer one stays
    FakePut g;
    g.fail_first = 1;       // id 1's first try fails, its step try succeeds
    g.always_fail_id = 22;  // id 22, Put during that step try, fails
    Putter q([&](uint64_t id, const Record& r) { return g(id, r); });
    g.putter = &q;
    g.nested_at = 2;
    g.nested_id = 22;
    q.Put(1, rec);
    const auto c = q.Step(10);
    CHECK(c.has_value() && c->id == 1 && c->status.ok && g.calls == 3);
    CHECK(q.Waiting());  // NOT cleared by the older record's success
    const auto d = q.Step(11);
    CHECK(d.has_value() && d->id == 22 && !d->status.ok);
  }
  {  // P6 the game's answer is the same whether the put is written, written later or never
    Bytes want_info(60, 0);
    PutInfo(want_info, 0, SessionId(0x0123456789ABCDEFull), 1);
    std::vector<HostCreateAnswer> answers;
    std::vector<int> fails = {0, 1, -1};
    for (int fail : fails) {
      FakePut f;
      f.fail_first = fail;
      Putter p([&](uint64_t id, const Record& r) { return f(id, r); });
      const HostCreateAnswer a = AnswerHostCreate(1, create, 0x0123456789ABCDEFull, 0x1122334455667788ull, settings, p);
      CHECK(a.code == kSuccess && a.id == 0x8023456789ABCDEFull && a.nonce == 0x1122334455667788ull);
      CHECK(Same(Bytes(a.info.begin(), a.info.end()), want_info));
      CHECK(a.nonce_bytes[0] == 0x11 && a.nonce_bytes[7] == 0x88);
      CHECK(a.put.ok == (fail == 0) && p.Waiting() == (fail != 0));
      CHECK(f.calls == 1 && f.seen.size() == 1 && f.seen[0].first == a.id &&
            f.seen[0].second == SessionRecord(1, create, 0x1122334455667788ull, settings));
      if (fail == 1) {
        const auto later = p.Step(1);
        CHECK(later.has_value() && later->status.ok && f.calls == 2 && f.seen[1].second == f.seen[0].second);
      }
      answers.push_back(a);
    }
    CHECK(answers.size() == 3 && answers[0].info == answers[2].info && answers[0].nonce_bytes == answers[2].nonce_bytes &&
          answers[0].code == answers[1].code && answers[1].code == answers[2].code);
  }

  // ---- Real online M1 Task 14: HostForm::kPlayer (DOA4_RP=online), the record's host a player number ----
  {  // FromRecord's host range per form: 3 is a player number but not a copy; 0, low byte 0 or 255 fail under both
    const Record good = SessionRecord(2, create, 7, settings);
    auto host = [&](const std::string& v) {
      Record r = good;
      r["host"] = v;
      return r;
    };
    std::string why;
    CHECK(!FromRecord(1, host("3"), why, HostForm::kCopy).has_value() && why.find("host") != std::string::npos);
    CHECK(!FromRecord(1, host("3"), why).has_value());  // the default is kCopy (DOA4_RP=on unchanged)
    const auto p3 = FromRecord(1, host("3"), why, HostForm::kPlayer);
    CHECK(p3.has_value() && p3->host == 3 && why.empty());
    const auto big = FromRecord(1, host("66051"), why, HostForm::kPlayer);  // 0x010203
    CHECK(big.has_value() && big->host == 0x010203);
    CHECK(FromRecord(1, host("16777214"), why, HostForm::kPlayer).has_value());  // 0xFFFFFE, the largest number
    for (const char* v : {"0", "255", "256", "511", "16777215", "16777216"}) {  // 0, low byte 255/0/255, past the top
      std::string w1, w2;
      const bool copy_refused = !FromRecord(1, host(v), w1, HostForm::kCopy).has_value();
      const bool player_refused = !FromRecord(1, host(v), w2, HostForm::kPlayer).has_value();
      CHECK(copy_refused && player_refused && w2.find("host") != std::string::npos);
      if (!copy_refused || !player_refused) std::printf("  host %s: copy %d player %d\n", v, copy_refused, player_refused);
    }
    CHECK(FromRecord(1, host("1"), why, HostForm::kPlayer).has_value());  // 1 and 2 are player numbers too
    CHECK(FromRecord(1, host("2"), why, HostForm::kCopy).has_value());
  }
  // Player 0x010203's XNADDR written out from WIRE.md W3 (never through rpo_addr): 10.1.2.3 twice, port 03 E8, abEnet
  // 02 44 34 01 02 03, abOnline 00 01 02 03 then 12 zeros, byte 32 = 01, 3 zeros
  const uint8_t w3[36] = {0x0A, 0x01, 0x02, 0x03, 0x0A, 0x01, 0x02, 0x03, 0x03, 0xE8, 0x02, 0x44,
                          0x34, 0x01, 0x02, 0x03, 0x00, 0x01, 0x02, 0x03, 0, 0, 0, 0,
                          0,    0,    0,    0,    0,    0,    0,    0,    0x01, 0, 0, 0};
  {  // InfoBytes under kPlayer: the id, the W3 XNADDR, the key; under the default the copy's record as before
    const auto info = InfoBytes(0x8023456789ABCDEFull, 0x010203, HostForm::kPlayer);
    Bytes want(60, 0);
    Put64(want, 0, 0x8023456789ABCDEFull);
    std::memcpy(want.data() + 8, w3, 36);
    for (int i = 0; i < 16; ++i) want[44 + size_t(i)] = uint8_t(i);
    CHECK(Same(Bytes(info.begin(), info.end()), want));
    Bytes want_copy(60, 0);
    PutInfo(want_copy, 0, 0x8023456789ABCDEFull, 2);
    const auto copy2 = InfoBytes(0x8023456789ABCDEFull, 2);
    CHECK(Same(Bytes(copy2.begin(), copy2.end()), want_copy));
  }
  {  // BuildSearch under kPlayer: the result's host address is the player's W3 XNADDR; the own check is by number
    Session p;
    p.id = 0x8011223344556677ull;
    p.host = 0x010203;
    p.open_public = 1;
    const SearchReply r = BuildSearch(Search(25, 14708, at), {p}, 0x0A0B0C, HostForm::kPlayer);
    Bytes want_info(60, 0);
    Put64(want_info, 0, p.id);
    std::memcpy(want_info.data() + 8, w3, 36);
    for (int i = 0; i < 16; ++i) want_info[44 + size_t(i)] = uint8_t(i);
    CHECK(r.code == kSuccess && r.ids.size() == 1 && r.own == 0 && r.bytes.size() >= 68 &&
          Same(Bytes(r.bytes.begin() + 8, r.bytes.begin() + 68), want_info));
    const SearchReply own = BuildSearch(Search(25, 14708, at), {p}, 0x010203, HostForm::kPlayer);
    CHECK(own.code == kSuccess && own.ids.empty() && own.own == 1);
  }
  {  // SearchByIdDecodeAndReply: 20-byte 0x000B001B decode + compact <= 180-byte reply
    CHECK(kSearchById == 0x000B001Bu && kSearchByIdRequestSize == 0x14u);
    Bytes req_bytes(0x14, 0);
    Put32(req_bytes, 0, 0x00000000);
    Put64(req_bytes, 4, 0x8011223344556677ull);
    Put32(req_bytes, 12, 180u);  // DOA4 allocates exactly 180 bytes (0xB4)
    Put32(req_bytes, 16, at);
    const SearchByIdRequest r =
        DecodeSearchById(std::span<const uint8_t, kSearchByIdRequestSize>(req_bytes.data(), req_bytes.size()));
    CHECK(r.user_index == 0u && r.sid == 0x8011223344556677ull && r.results_size == 180u && r.results_ptr == at);

    // Full hosted room with 8 contexts and 5 properties: would overflow 180 bytes unfiltered
    Session full;
    full.id = 0x8011223344556677ull;
    full.host = 0x010203;
    full.open_public = 12;
    full.open_private = 2;
    full.filled_public = 1;
    full.filled_private = 1;
    full.contexts = {{2u, 10u},     {3u, 2u},       {4u, 1u},      {5u, 0x1Cu},
                     {8u, 0x0Au},   {0x8001u, 7u},  {0x800Au, 1u}, {0x800Bu, 0u}};
    full.properties = {{0x10000001u, {0x00, 0x01, 0x02, 0x03}},
                       {0x10000084u, {0x00, 0x00, 0x00, 0x00}},
                       {0x10000085u, {0x00, 0x00, 0x00, 0x13}},
                       {0x20000009u, {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08}},
                       {0x10000099u, {0xAA, 0xBB, 0xCC, 0xDD}}};
    const SearchReply rep = BuildSearchById(r, full, HostForm::kPlayer);
    CHECK(rep.code == kSuccess && rep.ids.size() == 1 && rep.ids[0] == full.id && rep.no_room == 0);
    CHECK(rep.bytes.size() <= 180u);  // strict 180-byte DOA4 buffer bound (104 + 32 + 24 = 160)
    CHECK(rep.bytes.size() == 160u);
    auto get32 = [&](const Bytes& buf, size_t off) {
      return uint32_t(buf[off]) << 24 | uint32_t(buf[off + 1]) << 16 | uint32_t(buf[off + 2]) << 8 |
             uint32_t(buf[off + 3]);
    };
    if (rep.bytes.size() == 160u) {
      CHECK(get32(rep.bytes, 0) == 1u && get32(rep.bytes, 4) == at + 8u);
      // XSESSION_INFO uses W3 XNADDR for player 0x010203
      Bytes want_info(60, 0);
      Put64(want_info, 0, full.id);
      std::memcpy(want_info.data() + 8, w3, 36);
      for (int i = 0; i < 16; ++i) want_info[44 + size_t(i)] = uint8_t(i);
      CHECK(Same(Bytes(rep.bytes.begin() + 8, rep.bytes.begin() + 68), want_info));
      // Live open/filled slot counts
      CHECK(get32(rep.bytes, 8 + 60) == 12u && get32(rep.bytes, 8 + 64) == 2u &&
            get32(rep.bytes, 8 + 68) == 1u && get32(rep.bytes, 8 + 72) == 1u);
      // Compact counts: 1 property (0x10000001) and 4 contexts ({3, 4, 5, 0x800A})
      CHECK(get32(rep.bytes, 8 + 76) == 1u && get32(rep.bytes, 8 + 80) == 4u);
      const uint32_t props_off = get32(rep.bytes, 8 + 84) - at;
      const uint32_t ctx_off = get32(rep.bytes, 8 + 88) - at;
      CHECK(ctx_off == 104u && props_off == 136u);
      CHECK(get32(rep.bytes, 104) == 3u && get32(rep.bytes, 108) == 2u);
      CHECK(get32(rep.bytes, 112) == 4u && get32(rep.bytes, 116) == 1u);
      CHECK(get32(rep.bytes, 120) == 5u && get32(rep.bytes, 124) == 0x1Cu);
      CHECK(get32(rep.bytes, 128) == 0x800Au && get32(rep.bytes, 132) == 1u);
      CHECK(get32(rep.bytes, 136) == 0x10000001u && rep.bytes[144] == 0x01 &&
            get32(rep.bytes, 152) == 0x00010203u);
    }

    // Absent room (std::nullopt) produces 0-result 8-byte header
    const SearchReply empty_rep = BuildSearchById(r, std::nullopt, HostForm::kPlayer);
    Bytes want_empty(8, 0);
    Put32(want_empty, 0, 0u);
    Put32(want_empty, 4, at + 8u);
    CHECK(empty_rep.code == kSuccess && empty_rep.ids.empty() && Same(empty_rep.bytes, want_empty));
  }

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
