// Host test for the retail online proof's title-storage answers (src/retail/rp_storage.h, rp_storage.cpp):
// XStorageBuildServerPath and XStorageEnumerate, each check in the reference's order and the bytes written. Built and
// run by run_rp_storage_test.bat. Writes no file.
//
// Every request and expected reply is written out here byte by byte at the offsets of the reference's structures
// (fork: src/xenia/kernel/xnet.h:799-809 X_STORAGE_BUILD_SERVER_PATH, :1385-1402 XLIVE_ASYNC_TASK, :994-999
// X_STORAGE_ENUMERATE_RESULTS), big-endian, with this file's own Put helpers, never through rp_storage. Fixtures
// against the likeliest wrong versions: a title id and Live id whose bytes are not their own reverse, a results address
// that is not a multiple of 0x100 (items_ptr written as an offset fails), lengths exactly enough and one short, counts
// at each limit and one above, the facility values either side of the two built ones.

#include "../../src/retail/rp_storage.h"

#include <cstdio>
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

using namespace doa4::rp::storage;
using Bytes = std::vector<uint8_t>;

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
// ASCII text as UTF-16 big-endian, without a 0.
static Bytes U16(const char* s) {
  Bytes b;
  for (const char* p = s; *p; ++p) {
    b.push_back(0);
    b.push_back(uint8_t(*p));
  }
  return b;
}

static const uint32_t kTitle = 0x4D53080F;

static BuildRequest Build(uint32_t user, uint32_t facility) {
  BuildRequest r;
  r.user_index = user;
  r.facility = facility;
  r.file_name_ptr = 0x70001000;
  r.server_path_ptr = 0x70002000;
  r.server_path_length_ptr = 0x70003000;
  return r;
}

int main() {
  const std::u16string name = u"doa4.ini";
  const uint64_t me = 0x0009000000000001ull;
  {  // the build request's 0x28 bytes: xuid at +8 (aligned), the rest as xnet.h:799-809
    Bytes raw(0x28, 0);
    Put32(raw, 0, 0xFF);
    Put64(raw, 8, 0x0009000000000002ull);
    Put32(raw, 16, 3);
    Put32(raw, 20, 0x70000100);
    Put32(raw, 24, 0x10);
    Put32(raw, 28, 0x70001000);
    Put32(raw, 32, 0x70002000);
    Put32(raw, 36, 0x70003000);
    const BuildRequest r = DecodeBuild(std::span<const uint8_t, 0x28>(raw.data(), 0x28));
    CHECK(r.user_index == 0xFFu && r.xuid == 0x0009000000000002ull && r.facility == 3u);
    CHECK(r.info_ptr == 0x70000100u && r.info_size == 0x10u);
    CHECK(r.file_name_ptr == 0x70001000u && r.server_path_ptr == 0x70002000u && r.server_path_length_ptr == 0x70003000u);
  }
  {  // per title, user 0: the path, its bytes with the 0, and the length in characters plus 1
    const char* want = "//title.4d53080f/t:4d53080f/doa4.ini";  // 36 characters
    Bytes bytes = U16(want);
    bytes.push_back(0);
    bytes.push_back(0);
    CHECK(bytes.size() == 74);
    const BuildReply ok = BuildServerPath(Build(0, kPerTitle), true, me, name, 74, kTitle);
    CHECK(ok.code == kSuccess);
    CHECK(ok.path == u"//title.4d53080f/t:4d53080f/doa4.ini");
    CHECK(ok.path_bytes == bytes);
    CHECK(ok.length && *ok.length == 37);
    // the buffer one byte short of the path's bytes: the reference's code, nothing written
    const BuildReply short_buf = BuildServerPath(Build(0, kPerTitle), true, me, name, 73, kTitle);
    CHECK(short_buf.code == kInvalidArg && short_buf.path_bytes.empty() && !short_buf.length);
    // no path buffer: nothing written there, the length still is
    BuildRequest nobuf = Build(0, kPerTitle);
    nobuf.server_path_ptr = 0;
    const BuildReply lenonly = BuildServerPath(nobuf, true, me, name, 0, kTitle);
    CHECK(lenonly.code == kSuccess && lenonly.path_bytes.empty() && lenonly.length && *lenonly.length == 37);
  }
  {  // per user title: the user's own Live id, or the request's for user 0xFF
    const BuildReply u0 = BuildServerPath(Build(0, kPerUserTitle), true, me, name, 0x200, kTitle);
    CHECK(u0.code == kSuccess && u0.path == u"//tuser.4d53080f/u:0009000000000001/4d53080f/doa4.ini");
    BuildRequest any = Build(0xFF, kPerUserTitle);
    any.xuid = 0x0009000000000002ull;
    const BuildReply ff = BuildServerPath(any, true, std::nullopt, name, 0x200, kTitle);
    CHECK(ff.code == kSuccess && ff.path == u"//tuser.4d53080f/u:0009000000000002/4d53080f/doa4.ini");
    any.xuid = 0;
    CHECK(BuildServerPath(any, true, std::nullopt, name, 0x200, kTitle).code == kInvalidArg);
  }
  {  // the checks, in the reference's order
    CHECK(BuildServerPath(Build(4, kPerTitle), true, me, name, 0x200, kTitle).code == kInvalidArg);
    CHECK(BuildServerPath(Build(4, kPerTitle), false, me, name, 0x200, kTitle).code == kInvalidArg);  // index first
    CHECK(BuildServerPath(Build(3, kPerTitle), true, me, name, 0x200, kTitle).code == kSuccess);
    CHECK(BuildServerPath(Build(0, kPerTitle), false, me, name, 0x200, kTitle).code == kNotLoggedOn);
    CHECK(BuildServerPath(Build(1, kPerTitle), true, std::nullopt, name, 0x200, kTitle).code == kNotLoggedOn);
    BuildRequest nolen = Build(0, kPerTitle);
    nolen.server_path_length_ptr = 0;
    CHECK(BuildServerPath(nolen, true, me, name, 0x200, kTitle).code == kInvalidArg);
    for (uint32_t f : {0u, 1u, 4u}) {
      const BuildReply bad = BuildServerPath(Build(0, f), true, me, name, 0x200, kTitle);
      CHECK(bad.code == kInvalidFacility && bad.path_bytes.empty() && !bad.length);
    }
    BuildRequest info = Build(0, kPerTitle);
    info.info_ptr = 0x70000100;
    CHECK(BuildServerPath(info, true, me, name, 0x200, kTitle).code == kInvalidArg);
    info = Build(0, kPerUserTitle);
    info.info_size = 4;
    CHECK(BuildServerPath(info, true, me, name, 0x200, kTitle).code == kInvalidArg);
    CHECK(BuildServerPath(Build(0, kPerTitle), true, me, u"", 0x200, kTitle).code == kInvalidArg);
    {  // round 4 (review m2 of 729fd2b): the per-user-title facility refuses an empty name too, writing nothing
      const BuildReply e = BuildServerPath(Build(0, kPerUserTitle), true, me, u"", 0x200, kTitle);
      CHECK(e.code == kInvalidArg && e.path_bytes.empty() && !e.length && e.path.empty());
    }
    CHECK(kInvalidFacility == 0x8015C009u && kInvalidPath == 0x8015C008u && kNotLoggedOn == 0x80151802u);
  }
  {  // UTF-16 big-endian reading: up to the first 0, at most max characters
    const Bytes b = {0x00, 0x61, 0x30, 0x42, 0x00, 0x00, 0x00, 0x62};
    const std::u16string a_hira = {u'a', char16_t(0x3042)};
    CHECK(FromBigEndian(b, 10) == a_hira);
    CHECK(FromBigEndian(b, 1) == u"a");
    CHECK(Ascii(a_hira + u"b") == "a?b");
    CHECK(FacilityOf(u"//title.4d53080f/t:4d53080f/x") == kPerTitle);
    CHECK(FacilityOf(u"//tuser.4d53080f/u:0009000000000001/4d53080f/x") == kPerUserTitle);
    CHECK(FacilityOf(u"//xestats/u:0009000000000001/4d53080f/0") == kGameClip);
    CHECK(FacilityOf(u"/title") == kInvalid);
  }
  // XStorageEnumerate
  Bytes task(0x4C, 0);
  Put32(task, 0x18, 0x40100000);
  Put32(task, 0x2C, 0x40200010);
  Put32(task, 0x30, 0x24B);  // exactly one item's room: 0xC + 0x41 + 255 * 2
  const char* dir = "//title.4d53080f/t:4d53080f/";
  auto marshal = [](uint32_t user, uint32_t len, const Bytes& path, uint32_t start, uint32_t max) {
    Bytes m(8, 0);
    Put32(m, 0, user);
    Put32(m, 4, len);
    m.insert(m.end(), path.begin(), path.end());
    Bytes tail(8, 0);
    Put32(tail, 0, start);
    Put32(tail, 4, max);
    m.insert(m.end(), tail.begin(), tail.end());
    return m;
  };
  const Bytes path = U16(dir);  // 28 characters
  const Bytes m = marshal(0, 28, path, 0, 8);
  Put32(task, 0x1C, uint32_t(m.size()));
  {  // the task's fields
    const Task t = DecodeTask(std::span<const uint8_t, 0x4C>(task.data(), 0x4C));
    CHECK(t.marshalled_ptr == 0x40100000u && t.marshalled_size == m.size() && t.results_ptr == 0x40200010u &&
          t.results_size == 0x24Bu);
    const std::optional<EnumRequest> e = DecodeEnum(m);
    CHECK(e && e->user_index == 0 && e->path_length == 28 && e->path == u"//title.4d53080f/t:4d53080f/" &&
          e->starting_index == 0 && e->max_results == 8);
    CHECK(!DecodeEnum(std::span<const uint8_t>(m.data(), m.size() - 1)));
  }
  const Task t = DecodeTask(std::span<const uint8_t, 0x4C>(task.data(), 0x4C));
  {  // the empty storage: header {0, 0, results + 0xC}, then zeros, exactly results_size bytes
    Bytes want(0x24B, 0);
    Put32(want, 8, 0x4020001C);
    const EnumReply ok = Enumerate(t, m);
    CHECK(ok.code == kSuccess);
    CHECK(ok.bytes == want);
    Task small = t;
    small.results_size = 0x24A;  // one byte short of one item
    const EnumReply none = Enumerate(small, m);
    CHECK(none.code == kInvalidArg && none.bytes.empty());
    small.results_size = 0xB;
    CHECK(Enumerate(small, m).code == kInvalidArg);
  }
  {  // the checks, in order
    CHECK(Enumerate(std::nullopt, m).code == kInvalidArg);
    Task x = t;
    x.marshalled_ptr = 0;
    CHECK(Enumerate(x, m).code == kInvalidArg);
    x = t;
    x.results_ptr = 0;
    CHECK(Enumerate(x, m).code == kInvalidArg);
    x = t;
    x.results_size = 0;
    CHECK(Enumerate(x, m).code == kInvalidArg);
    CHECK(Enumerate(t, std::span<const uint8_t>(m.data(), 10)).code == kInvalidArg);  // shorter than its fields
    // path length 255 (the path itself ends at its first 0) is accepted, 256 is not
    Bytes p255 = path;
    p255.resize(255 * 2, 0);
    CHECK(Enumerate(t, marshal(0, 255, p255, 0, 8)).code == kSuccess);
    Bytes p256 = path;
    p256.resize(256 * 2, 0);
    CHECK(Enumerate(t, marshal(0, 256, p256, 0, 8)).code == kInvalidArg);
    // an empty path
    CHECK(Enumerate(t, marshal(0, 2, Bytes(4, 0), 0, 8)).code == kInvalidPath);
    CHECK(Enumerate(t, marshal(0, 0, Bytes(), 0, 8)).code == kInvalidPath);
    // max_results 256 accepted, 257 not; starting_index 255 accepted, 256 not
    CHECK(Enumerate(t, marshal(0, 28, path, 0, 256)).code == kSuccess);
    CHECK(Enumerate(t, marshal(0, 28, path, 0, 257)).code == kInvalidArg);
    CHECK(Enumerate(t, marshal(0, 28, path, 255, 8)).code == kSuccess);
    CHECK(Enumerate(t, marshal(0, 28, path, 256, 8)).code == kInvalidArg);
    // only the per-title facility is enumerated
    CHECK(Enumerate(t, marshal(0, 10, U16("//tuser.4d"), 0, 8)).code == kFail);
    CHECK(Enumerate(t, marshal(0, 10, U16("//xestats/"), 0, 8)).code == kFail);
    // a results range that passes the end of the guest space
    x = t;
    x.results_ptr = 0xFFFFFDB5;  // + 0x24B = 2^32 exactly: allowed
    CHECK(Enumerate(x, m).code == kSuccess);
    x.results_ptr = 0xFFFFFDB6;
    const EnumReply wrap = Enumerate(x, m);
    CHECK(wrap.code == kInvalidArg && wrap.bytes.empty());
  }

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
