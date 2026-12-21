// Host test for the retail online proof's answers (src/retail/rp_answers.h, rp_answers.cpp): the built-in answers'
// table and the answers file's grammar (DOA4_RP_ANSWERS, ruling R32). Built and run by run_rp_answers_test.bat. Writes
// no file.
//
// The contract (rp_answers.h):
// - lines end at LF, a CR right before it is dropped; outer spaces and tabs are dropped; empty and #-lines are nothing;
// - skip <name> | xmsg <app> <message> <result> | net <export> <result> | ui <export> <result>, numbers 0x + 1..8 hex;
// - refused (the whole file, naming the line): a line that does not parse, an unknown or unskippable name, an export
//   that consults no such hook, a repeated key, a key a built-in answer covers;
// - for every accepted file, Counts() equals what the driver's answer_counts (tools/rp_pair.py) gives for the bytes.

#include "../../src/retail/rp_answers.h"

#include <cstdint>
#include <cstdio>
#include <set>
#include <string>
#include <string_view>
#include <utility>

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

using doa4::rp::Answers;
using doa4::rp::ParseAnswers;
using Counts = std::pair<size_t, size_t>;

// A map's value, or kMissing (never a 32-bit result) when the key is absent: a check never throws.
constexpr uint64_t kMissing = uint64_t(1) << 40;
template <typename M, typename K>
static uint64_t Value(const M& map, const K& key) {
  const auto it = map.find(key);
  return it == map.end() ? kMissing : uint64_t(it->second);
}

// Accepted with these counts.
static bool Accepted(std::string_view bytes, size_t skip, size_t result) {
  const Answers a = ParseAnswers(bytes);
  if (!a.problem.empty()) std::printf("  refused: %s\n", a.problem.c_str());
  return a.problem.empty() && a.Counts() == Counts(skip, result);
}

// Refused, the problem naming `line` (1-based) and containing `why`; and nothing kept.
static bool Refused(std::string_view bytes, int line, std::string_view why) {
  const Answers a = ParseAnswers(bytes);
  const std::string want = "line " + std::to_string(line) + ": ";
  const bool ok = a.problem.rfind(want, 0) == 0 && a.problem.find(why) != std::string::npos && a.skipped.empty() &&
                  a.xmsg.empty() && a.net.empty() && a.ui.empty();
  if (!ok) std::printf("  problem was: '%s' (want '%s...%s')\n", a.problem.c_str(), want.c_str(), std::string(why).c_str());
  return ok;
}

int main() {
  {  // the built-in table: nineteen names (round 2 added signin_boot and live_connection, round 3 stats_read,
     // stats_rows, storage_path and storage_enum, round 4 async_later and async_short, Task 7 round 3b
     // session_context, session_property, session_create and session_search, its second half qos_listen, qos_lookup
     // and xnaddr_inaddr: twenty-two; Task 11 stats_write and stats_flush: twenty-four; Task 13 stats_enum:
     // twenty-five; the look-around fix round string_verify: twenty-six), unique, each found; only socket cannot be
     // skipped
    std::set<std::string_view> names;
    for (const auto& b : doa4::rp::kBuiltIns) names.insert(b.name);
    CHECK(names.size() == 28 && doa4::rp::kBuiltIns.size() == 28);
    for (const char* n : {"signin", "signin_boot", "live_connection", "xuid", "name", "privilege", "xnaddr", "signin_ui",
                          "socket", "stats_read", "stats_rows", "storage_path", "storage_enum", "async_later",
                          "async_short", "session_context", "session_property", "session_create",
                          "session_search", "session_search_by_id", "invite_accepted_info", "qos_listen",
                          "qos_lookup", "xnaddr_inaddr", "stats_write", "stats_flush", "stats_enum",
                          "string_verify"}) {
      const auto* b = doa4::rp::FindBuiltIn(n);
      CHECK(b != nullptr && b->name == n);
      CHECK(b != nullptr && b->skippable == (std::string_view(n) != "socket"));
    }
    CHECK(doa4::rp::FindBuiltIn("Signin") == nullptr);
    CHECK(doa4::rp::FindBuiltIn("") == nullptr);
    // the two new names are skippable from a file, alone and together, and counted as skips
    const doa4::rp::Answers both = doa4::rp::ParseAnswers("skip signin_boot\nskip live_connection\nskip signin_ui\n");
    CHECK(both.problem.empty() && both.Skipped("signin_boot") && both.Skipped("live_connection") &&
          both.Counts() == Counts(3, 0));
    CHECK(doa4::rp::ParseAnswers("skip signin_boot\nskip signin_boot\n").problem.find("repeated") != std::string::npos);
    // round 3: the stats read's two names, alone and together
    const doa4::rp::Answers st = doa4::rp::ParseAnswers("skip stats_rows\n");
    CHECK(st.problem.empty() && st.Skipped("stats_rows") && !st.Skipped("stats_read") && st.Counts() == Counts(1, 0));
    const doa4::rp::Answers st2 = doa4::rp::ParseAnswers("skip stats_read\nskip stats_rows\n");
    CHECK(st2.problem.empty() && st2.Skipped("stats_read") && st2.Skipped("stats_rows") && st2.Counts() == Counts(2, 0));
    // the stats read's key (XGI 0xFB, message 0x000B0021) is covered by stats_read: a result-only line for it is
    // refused, whether or not stats_read is skipped, however the numbers are spelled
    const auto* sr = doa4::rp::FindBuiltIn("stats_read");
    CHECK(sr != nullptr && sr->app == 0xFBu && sr->message == 0x000B0021u);
    const auto* rows = doa4::rp::FindBuiltIn("stats_rows");
    CHECK(rows != nullptr && rows->app == 0u && rows->message == 0u);
    CHECK(Refused("xmsg 0xFB 0xB0021 0x80070057\n", 1, "covered by the built-in answer stats_read"));
    CHECK(Refused("xmsg 0xfb 0x000b0021 0x0\n", 1, "covered by the built-in answer stats_read"));
    CHECK(Refused("skip stats_read\nxmsg 0xFB 0xB0021 0x0\n", 2, "covered by the built-in answer stats_read"));
    CHECK(Accepted("xmsg 0xFC 0xB0021 0x0\nxmsg 0xFB 0xB0022 0x0\nxmsg 0xFB 0xB0020 0x0\n", 0, 3));
    // an answer that covers no application message (app 0, message 0) does not cover the key (0, 0) (probe r3 055)
    CHECK(Accepted("xmsg 0x0 0x0 0x0\n", 0, 1));
    // round 3 (rp5d): the two title-storage answers cover their XLiveBase keys
    const auto* sp = doa4::rp::FindBuiltIn("storage_path");
    CHECK(sp != nullptr && sp->app == 0xFCu && sp->message == 0x00058035u && sp->skippable);
    const auto* se = doa4::rp::FindBuiltIn("storage_enum");
    CHECK(se != nullptr && se->app == 0xFCu && se->message == 0x0005000Au && se->skippable);
    CHECK(Refused("xmsg 0xFC 0x58035 0x0\n", 1, "covered by the built-in answer storage_path"));
    CHECK(Refused("skip storage_enum\nxmsg 0xfc 0x5000a 0x0\n", 2, "covered by the built-in answer storage_enum"));
    CHECK(Accepted("skip storage_path\nskip storage_enum\nxmsg 0xFC 0x58020 0x0\n", 2, 1));
    // the look-around fix round (U1/U5, LR1, LR2): string_verify covers XLiveBase 0xFC message 0x0005000D (DOA4's
    // schema index 0x0D = ordinal 0x0801, XStringVerify), skipped or not: Task 1's control line is refused from now on
    const auto* sv = doa4::rp::FindBuiltIn("string_verify");
    CHECK(sv != nullptr && sv->app == 0xFCu && sv->message == 0x0005000Du && sv->skippable && sv->hook == "xmsg");
    CHECK(Refused("xmsg 0xFC 0x5000D 0x0\n", 1, "covered by the built-in answer string_verify"));
    CHECK(Refused("skip string_verify\nxmsg 0xfc 0x0005000d 0x80004005\n", 2,
                  "covered by the built-in answer string_verify"));
    // its neighbours are not covered (0x5000C, 0x5000E; the same message of application 0xFB)
    CHECK(Accepted("xmsg 0xFC 0x5000C 0x0\nxmsg 0xFC 0x5000E 0x0\nxmsg 0xFB 0x5000D 0x0\n", 0, 3));
    // Task 7 round 3b: the four session answers cover their XGI keys (fork: src/xenia/kernel/xam/apps/xgi_app.cc
    // :286 0x000B0006, :337 0x000B0007, :411 0x000B0010, :155 0x000B0016)
    const struct {
      const char* name;
      uint32_t message;
      const char* line;
    } sessions[] = {{"session_context", 0x000B0006u, "xmsg 0xFB 0xB0006 0x0\n"},
                    {"session_property", 0x000B0007u, "xmsg 0xfb 0x000b0007 0x0\n"},
                    {"session_create", 0x000B0010u, "xmsg 0xFB 0xB0010 0x80004005\n"},
                    {"session_search", 0x000B0016u, "xmsg 0xFB 0xB0016 0x0\n"}};
    for (const auto& s : sessions) {
      const auto* b = doa4::rp::FindBuiltIn(s.name);
      CHECK(b != nullptr && b->app == 0xFBu && b->message == s.message && b->skippable && b->hook == "xmsg");
      CHECK(Refused(s.line, 1, std::string("covered by the built-in answer ") + s.name));
      CHECK(Refused(std::string("skip ") + s.name + "\n" + s.line, 2, std::string("covered by the built-in answer ") + s.name));
    }
    // the local join (0x000B0012) is not answered: a result-only line for it is taken
    CHECK(Accepted("xmsg 0xFB 0xB0012 0x0\n", 0, 1));
    // Task 11: the stats write and flush cover their XGI keys (fork: src/xenia/kernel/xam/apps/xgi_app.cc:519
    // 0x000B0025, :578 0x000B0026), skipped or not
    const struct {
      const char* name;
      uint32_t message;
      const char* line;
    } writes[] = {{"stats_write", 0x000B0025u, "xmsg 0xFB 0xB0025 0x0\n"},
                  {"stats_flush", 0x000B0026u, "xmsg 0xfb 0x000b0026 0x80070057\n"}};
    for (const auto& w : writes) {
      const auto* b = doa4::rp::FindBuiltIn(w.name);
      CHECK(b != nullptr && b->app == 0xFBu && b->message == w.message && b->skippable && b->hook == "xmsg");
      CHECK(Refused(w.line, 1, std::string("covered by the built-in answer ") + w.name));
      CHECK(Refused(std::string("skip ") + w.name + "\n" + w.line, 2, std::string("covered by the built-in answer ") + w.name));
    }
    // the neighbours of the two keys are not covered (0xB0024, 0xB0027; the same messages of application 0xFC)
    CHECK(Accepted("xmsg 0xFB 0xB0024 0x0\nxmsg 0xFB 0xB0027 0x0\nxmsg 0xFC 0xB0025 0x0\n", 0, 3));
    // friends invite-join: session_search_by_id (0xFB / 0x000B001B) and invite_accepted_info (0xFC / 0x00058023)
    const auto* sbi = doa4::rp::FindBuiltIn("session_search_by_id");
    CHECK(sbi != nullptr && sbi->app == 0xFBu && sbi->message == 0x000B001Bu && sbi->skippable && sbi->hook == "xmsg");
    CHECK(Refused("xmsg 0xFB 0xB001B 0x0\n", 1, "covered by the built-in answer session_search_by_id"));
    CHECK(Refused("skip session_search_by_id\nxmsg 0xfb 0x000b001b 0x0\n", 2,
                  "covered by the built-in answer session_search_by_id"));
    const auto* iai = doa4::rp::FindBuiltIn("invite_accepted_info");
    CHECK(iai != nullptr && iai->app == 0xFCu && iai->message == 0x00058023u && iai->skippable && iai->hook == "xmsg");
    CHECK(Refused("xmsg 0xFC 0x58023 0x0\n", 1, "covered by the built-in answer invite_accepted_info"));
    CHECK(Refused("skip invite_accepted_info\nxmsg 0xfc 0x00058023 0x0\n", 2,
                  "covered by the built-in answer invite_accepted_info"));
    // no other built-in answer covers an application message
    for (const auto& b : doa4::rp::kBuiltIns) {
      CHECK((b.app != 0 || b.message != 0) ==
            (b.name == "stats_read" || b.name == "storage_path" || b.name == "storage_enum" ||
             b.name == "session_context" || b.name == "session_property" || b.name == "session_create" ||
             b.name == "session_search" || b.name == "session_search_by_id" || b.name == "invite_accepted_info" ||
             b.name == "stats_write" || b.name == "stats_flush" || b.name == "string_verify"));
    }
    // round 4: the two timing names, alone and together, counted as skips; they cover no export and no message
    const doa4::rp::Answers t = doa4::rp::ParseAnswers("skip async_short\n");
    CHECK(t.problem.empty() && t.Skipped("async_short") && !t.Skipped("async_later") && t.Counts() == Counts(1, 0));
    const doa4::rp::Answers t2 = doa4::rp::ParseAnswers("skip async_later\nskip async_short\n");
    CHECK(t2.problem.empty() && t2.Skipped("async_later") && t2.Skipped("async_short") && t2.Counts() == Counts(2, 0));
    for (const char* n : {"async_later", "async_short"}) {
      const auto* b = doa4::rp::FindBuiltIn(n);
      CHECK(b != nullptr && b->hook.empty() && b->exports[0].empty() && b->app == 0u && b->message == 0u);
    }
  }
  {  // round 4 (review m5): the answered messages come from the table's app and message fields
    using doa4::rp::AnswersMessage;
    using doa4::rp::AnyMessageAnswer;
    const Answers none = ParseAnswers("");
    CHECK(AnyMessageAnswer(none));
    CHECK(AnswersMessage(none, 0xFB, 0x000B0021) && AnswersMessage(none, 0xFC, 0x00058035) &&
          AnswersMessage(none, 0xFC, 0x0005000A));
    CHECK(!AnswersMessage(none, 0xFC, 0x00058020) && !AnswersMessage(none, 0xFB, 0x000B0022) &&
          !AnswersMessage(none, 0xFC, 0x000B0021) && !AnswersMessage(none, 0xFB, 0x0005000A));
    // an answer of no message (app 0, message 0) answers no key (0, 0)
    CHECK(!AnswersMessage(none, 0, 0));
    // each message answer skipped alone: that key only goes, the others stay, and some answer is still given
    const Answers s1 = ParseAnswers("skip stats_read\n");
    CHECK(AnyMessageAnswer(s1) && !AnswersMessage(s1, 0xFB, 0x000B0021) && AnswersMessage(s1, 0xFC, 0x0005000A));
    const Answers s2 = ParseAnswers("skip storage_enum\n");
    CHECK(AnyMessageAnswer(s2) && AnswersMessage(s2, 0xFB, 0x000B0021) && !AnswersMessage(s2, 0xFC, 0x0005000A) &&
          AnswersMessage(s2, 0xFC, 0x00058035));
    // Task 7 round 3b: the four session messages are answered by default, each goes alone with its skip
    CHECK(AnswersMessage(none, 0xFB, 0x000B0006) && AnswersMessage(none, 0xFB, 0x000B0007) &&
          AnswersMessage(none, 0xFB, 0x000B0010) && AnswersMessage(none, 0xFB, 0x000B0016));
    CHECK(!AnswersMessage(none, 0xFB, 0x000B0012) && !AnswersMessage(none, 0xFC, 0x000B0010));
    const Answers sc = ParseAnswers("skip session_create\n");
    CHECK(!AnswersMessage(sc, 0xFB, 0x000B0010) && AnswersMessage(sc, 0xFB, 0x000B0016) &&
          AnswersMessage(sc, 0xFB, 0x000B0006));
    const Answers ss = ParseAnswers("skip session_search\n");
    CHECK(!AnswersMessage(ss, 0xFB, 0x000B0016) && AnswersMessage(ss, 0xFB, 0x000B0010));
    // the three of round 3 skipped: the session answers still make AnyMessageAnswer true
    const Answers s3old = ParseAnswers("skip stats_read\nskip storage_path\nskip storage_enum\n");
    CHECK(AnyMessageAnswer(s3old) && !AnswersMessage(s3old, 0xFB, 0x000B0021));
    // Task 11: the stats write and flush are answered by default; each goes alone with its skip, and both together
    CHECK(AnswersMessage(none, 0xFB, 0x000B0025) && AnswersMessage(none, 0xFB, 0x000B0026));
    CHECK(!AnswersMessage(none, 0xFB, 0x000B0024) && !AnswersMessage(none, 0xFB, 0x000B0027) &&
          !AnswersMessage(none, 0xFC, 0x000B0025));
    const Answers sw = ParseAnswers("skip stats_write\n");
    CHECK(sw.problem.empty() && sw.Counts() == Counts(1, 0) && !AnswersMessage(sw, 0xFB, 0x000B0025) &&
          AnswersMessage(sw, 0xFB, 0x000B0026) && AnswersMessage(sw, 0xFB, 0x000B0021));
    const Answers sf = ParseAnswers("skip stats_flush\n");
    CHECK(sf.problem.empty() && sf.Counts() == Counts(1, 0) && AnswersMessage(sf, 0xFB, 0x000B0025) &&
          !AnswersMessage(sf, 0xFB, 0x000B0026) && AnswersMessage(sf, 0xFB, 0x000B0021));
    const Answers swf = ParseAnswers("skip stats_write\nskip stats_flush\n");
    CHECK(swf.problem.empty() && swf.Counts() == Counts(2, 0) && !AnswersMessage(swf, 0xFB, 0x000B0025) &&
          !AnswersMessage(swf, 0xFB, 0x000B0026) && AnswersMessage(swf, 0xFB, 0x000B0021) && AnyMessageAnswer(swf));
    // the seven of before Task 11 skipped: the stats write and flush still make AnyMessageAnswer true
    constexpr std::string_view kAllSeven =
        "skip stats_read\nskip storage_path\nskip storage_enum\nskip session_context\nskip session_property\n"
        "skip session_create\nskip session_search\n";
    const Answers s7 = ParseAnswers(kAllSeven);
    CHECK(s7.problem.empty() && AnyMessageAnswer(s7) && AnswersMessage(s7, 0xFB, 0x000B0025) &&
          AnswersMessage(s7, 0xFB, 0x000B0026) && !AnswersMessage(s7, 0xFB, 0x000B0021));
    // the nine of before the look-around fix round skipped: string_verify still makes AnyMessageAnswer true
    const std::string kAllNine = std::string(kAllSeven) + "skip stats_write\nskip stats_flush\n";
    const Answers s9 = ParseAnswers(kAllNine);
    CHECK(s9.problem.empty() && AnyMessageAnswer(s9) && AnswersMessage(s9, 0xFC, 0x0005000D) &&
          !AnswersMessage(s9, 0xFB, 0x000B0021) && !AnswersMessage(s9, 0xFB, 0x000B0026));
    // the look-around fix round: string_verify is answered by default (XLiveBase 0xFC 0x0005000D); its skip takes that
    // key only, and no neighbour is answered
    CHECK(AnswersMessage(none, 0xFC, 0x0005000D));
    CHECK(!AnswersMessage(none, 0xFC, 0x0005000C) && !AnswersMessage(none, 0xFC, 0x0005000E) &&
          !AnswersMessage(none, 0xFB, 0x0005000D));
    const Answers sv = ParseAnswers("skip string_verify\n");
    CHECK(sv.problem.empty() && sv.Counts() == Counts(1, 0) && AnyMessageAnswer(sv) &&
          !AnswersMessage(sv, 0xFC, 0x0005000D) && AnswersMessage(sv, 0xFC, 0x0005000A) &&
          AnswersMessage(sv, 0xFB, 0x000B0021));
    // all twelve skipped: none given; a skip of a name with no message (stats_rows, async_later) changes nothing
    CHECK(AnswersMessage(none, 0xFB, 0x000B001B) && AnswersMessage(none, 0xFC, 0x00058023));
    const std::string kAllTwelve =
        kAllNine + "skip string_verify\nskip session_search_by_id\nskip invite_accepted_info\n";
    const Answers s3 = ParseAnswers(kAllTwelve);
    CHECK(s3.problem.empty() && !AnyMessageAnswer(s3) && !AnswersMessage(s3, 0xFB, 0x000B0021) &&
          !AnswersMessage(s3, 0xFC, 0x00058035) && !AnswersMessage(s3, 0xFB, 0x000B0016) &&
          !AnswersMessage(s3, 0xFB, 0x000B001B) && !AnswersMessage(s3, 0xFC, 0x00058023) &&
          !AnswersMessage(s3, 0xFB, 0x000B0025) && !AnswersMessage(s3, 0xFB, 0x000B0026) &&
          !AnswersMessage(s3, 0xFC, 0x0005000D));
    const Answers s4 = ParseAnswers("skip stats_rows\nskip async_later\nskip signin\n");
    CHECK(AnyMessageAnswer(s4) && AnswersMessage(s4, 0xFB, 0x000B0021));
    // a result-only xmsg line answers its key (and only it), also when every built-in message answer is skipped;
    // AnyMessageAnswer speaks of the built-in answers only
    const Answers f = ParseAnswers(kAllTwelve + "xmsg 0xFC 0x58020 0x0\n");
    CHECK(f.problem.empty() && !AnyMessageAnswer(f) && AnswersMessage(f, 0xFC, 0x00058020) &&
          !AnswersMessage(f, 0xFC, 0x00058021) && !AnswersMessage(f, 0xFB, 0x00058020));
    // round 5 (review F1 of round 4): a file line answers only on the applications whose inline route consults the
    // xmsg hook (0xFB, xgi_app.cpp; 0xFC, xlivebase_app.cpp), so the deferred route answers no key the inline route
    // would leave to the SDK. The line is still taken (and counted); for another application it answers nothing.
    const Answers g = ParseAnswers("xmsg 0xFA 0x7001B 0x0\nxmsg 0x0 0x0 0x0\nxmsg 0xFD 0x1 0x0\nxmsg 0xFE 0x2 0x0\n"
                                   "xmsg 0xFB 0xB0022 0x0\nxmsg 0xFC 0x58020 0x0\nxmsg 0x1FB 0xB0023 0x0\n");
    CHECK(g.problem.empty() && g.xmsg.size() == 7u);
    CHECK(!AnswersMessage(g, 0xFA, 0x0007001B));
    CHECK(!AnswersMessage(g, 0, 0));
    CHECK(!AnswersMessage(g, 0xFD, 0x1) && !AnswersMessage(g, 0xFE, 0x2));
    CHECK(!AnswersMessage(g, 0x1FB, 0x000B0023));  // the low byte alone does not make it 0xFB
    CHECK(AnswersMessage(g, 0xFB, 0x000B0022) && AnswersMessage(g, 0xFC, 0x00058020));
    // a refused file (every map empty, nothing skipped) answers as the built-in table does
    const Answers bad = ParseAnswers("skip nothing_here\n");
    CHECK(!bad.problem.empty() && AnyMessageAnswer(bad) && AnswersMessage(bad, 0xFB, 0x000B0021));
  }
  {  // agreement with the driver's answer_counts: CRLF ends, indented lines, an indented comment, a tab comment, blank
     // lines of spaces and tabs, a last line without an end. answer_counts gives (2, 3) for these exact bytes (checked
     // with tools/rp_pair.py's own function: np_runs/rp/t5/answers_agree.py).
    const std::string_view file =
        "# answers for rp5\r\n"
        "   # an indented comment\r\n"
        "skip signin\r\n"
        "\tskip  xuid \r\n"
        "\r\n"
        "   \t \r\n"
        "  xmsg 0xFB 0x58004 0x0\r\n"
        "net\tNetDll_XNetQosRelease\t0x0\r\n"
        "ui XamShowKeyboardUI 0x4C7   \r\n"
        "\t# a tab comment";
    // the byte count the agreement script printed for its copy of these bytes (np_runs/rp/t7/r3b2/answers_agree_r3b2.py,
    // Task 7 round 3b: NetDll_XNetQosListen, now covered by qos_listen, became NetDll_XNetQosRelease, one byte longer)
    CHECK(file.size() == 184);
    const Answers a = ParseAnswers(file);
    CHECK(a.problem.empty());
    CHECK(a.Counts() == Counts(2, 3));
    CHECK(a.Skipped("signin") && a.Skipped("xuid") && !a.Skipped("name"));
    CHECK(a.xmsg.size() == 1 && a.xmsg.count({0xFB, 0x58004}) == 1 && Value(a.xmsg, std::make_pair(0xFBu, 0x58004u)) == 0);
    CHECK(a.net.size() == 1 && a.net.count("NetDll_XNetQosRelease") == 1 && Value(a.net, std::string_view("NetDll_XNetQosRelease")) == 0);
    CHECK(a.ui.size() == 1 && a.ui.count("XamShowKeyboardUI") == 1 && Value(a.ui, std::string_view("XamShowKeyboardUI")) == 0x4C7);
    // the same file with LF ends reads the same
    std::string lf;
    for (char c : file) {
      if (c != '\r') lf += c;
    }
    const Answers b = ParseAnswers(lf);
    CHECK(b.problem.empty() && b.Counts() == Counts(2, 3) && Value(b.ui, std::string_view("XamShowKeyboardUI")) == 0x4C7);
  }
  {  // nothing: an empty file, only comments and blanks; a CR at the very end
    CHECK(Accepted("", 0, 0));
    CHECK(Accepted("\n\n# x\n  \t\n", 0, 0));
    CHECK(Accepted("skip signin\r", 1, 0));
    CHECK(Accepted("# comment with bytes \x01\xFF and \r inside\nskip name\n", 1, 0));  // a comment is free text
  }
  {  // numbers: 0x and 1 to 8 hex digits, either case of digit; the value is hex, not decimal
    const Answers a = ParseAnswers("xmsg 0xfc 0x10 0xFFFFFFFF\nxmsg 0x1 0x2 0x10\n");
    CHECK(a.problem.empty() && Value(a.xmsg, std::make_pair(0xFCu, 0x10u)) == 0xFFFFFFFFu && Value(a.xmsg, std::make_pair(0x1u, 0x2u)) == 16);
    CHECK(Refused("xmsg 0xFB 0x1 0x\n", 1, "hex"));
    CHECK(Refused("xmsg 0xFB 0x1 0x123456789\n", 1, "hex"));
    CHECK(Refused("xmsg 0xFB 0x1 12\n", 1, "hex"));
    CHECK(Refused("xmsg 0xFB 0x1 0X12\n", 1, "hex"));
    CHECK(Refused("xmsg 0xFB 0x1 0xG\n", 1, "hex"));
    // (round 3b: an export no built-in covers, so the number's check is the one that refuses it)
    CHECK(Refused("net NetDll_XNetQosRelease -0x1\n", 1, "hex"));
  }
  {  // field counts and kinds
    CHECK(Refused("skip\n", 1, "one answer name"));
    CHECK(Refused("skip signin xuid\n", 1, "one answer name"));
    CHECK(Refused("skip signin # why\n", 1, "one answer name"));  // no comment after an entry
    CHECK(Refused("xmsg 0xFB 0x1\n", 1, "xmsg takes"));
    CHECK(Refused("xmsg 0xFB 0x1 0x0 0x0\n", 1, "xmsg takes"));  // probe survivor 017: a fifth field
    CHECK(Refused("net NetDll_XNetQosListen\n", 1, "net takes"));
    CHECK(Refused("ui XamShowKeyboardUI 0x0 0x1\n", 1, "ui takes"));
    CHECK(Refused("SKIP signin\n", 1, "unknown entry"));
    CHECK(Refused("result 0x0\n", 1, "unknown entry"));
  }
  {  // names and exports
    CHECK(Refused("skip nosuch\n", 1, "unknown answer name nosuch"));
    CHECK(Refused("skip socket\n", 1, "cannot be skipped"));
    CHECK(Refused("net XamShowKeyboardUI 0x0\n", 1, "does not consult the net hook"));
    CHECK(Refused("ui NetDll_XNetQosListen 0x0\n", 1, "does not consult the ui hook"));
    CHECK(Refused("net NetDll_Nothing 0x0\n", 1, "does not consult"));
    CHECK(Refused("ui XamShowGamerCardUIForXUID 0x0\n", 1, "does not consult the ui hook"));
    // keys a built-in answer covers, skipped or not
    CHECK(Refused("net NetDll_XNetGetTitleXnAddr 0x0\n", 1, "built-in answer xnaddr"));
    CHECK(Refused("skip xnaddr\nnet NetDll_XNetGetTitleXnAddr 0x0\n", 2, "built-in answer xnaddr"));
    CHECK(Refused("net NetDll_bind 0x0\n", 1, "built-in answer socket"));
    CHECK(Refused("net NetDll_sendto 0x0\n", 1, "built-in answer socket"));
    CHECK(Refused("net NetDll_recvfrom 0x0\n", 1, "built-in answer socket"));
    CHECK(Refused("ui XamShowSigninUI 0x0\n", 1, "built-in answer signin_ui"));
    // Task 7 round 3b, second half: the three net answers by reading cover their exports, skipped or not
    CHECK(Refused("net NetDll_XNetQosListen 0x0\n", 1, "built-in answer qos_listen"));
    CHECK(Refused("skip qos_listen\nnet NetDll_XNetQosListen 0x0\n", 2, "built-in answer qos_listen"));
    CHECK(Refused("net NetDll_XNetQosLookup 0x0\n", 1, "built-in answer qos_lookup"));
    CHECK(Refused("net NetDll_XNetXnAddrToInAddr 0x0\n", 1, "built-in answer xnaddr_inaddr"));
    CHECK(Accepted("net NetDll_XNetInAddrToXnAddr 0x0\nnet NetDll_XNetQosRelease 0x0\n", 0, 2));  // not answered
    for (const char* n : {"qos_listen", "qos_lookup", "xnaddr_inaddr"}) {
      const auto* b = doa4::rp::FindBuiltIn(n);
      CHECK(b != nullptr && b->hook == "net" && b->app == 0u && b->message == 0u && b->skippable);
      const Answers a = ParseAnswers("skip " + std::string(n) + "\n");
      CHECK(a.problem.empty() && a.Skipped(n) && a.Counts() == Counts(1, 0));
    }
    // Task 13: stats_enum answers XamUserCreateStatsEnumerator through the net hook; it covers that export (skipped or
    // not), not XamEnumerate (which consults no hook); skip stats_enum is taken, a misspelt name is refused
    const auto* en = doa4::rp::FindBuiltIn("stats_enum");
    CHECK(en != nullptr && en->hook == "net" && en->exports[0] == "XamUserCreateStatsEnumerator" &&
          en->exports[1].empty() && en->exports[2].empty() && en->app == 0u && en->message == 0u && en->skippable);
    const Answers ens = ParseAnswers("skip stats_enum\n");
    CHECK(ens.problem.empty() && ens.Skipped("stats_enum") && !ens.Skipped("stats_rows") && ens.Counts() == Counts(1, 0));
    CHECK(Accepted("skip stats_enum\nskip stats_rows\nskip stats_read\n", 3, 0));
    CHECK(Refused("skip stats_enums\n", 1, "unknown answer name stats_enums"));
    CHECK(Refused("skip stat_enum\n", 1, "unknown answer name stat_enum"));
    CHECK(Refused("skip Stats_enum\n", 1, "unknown answer name Stats_enum"));
    CHECK(Refused("net XamUserCreateStatsEnumerator 0x0\n", 1, "built-in answer stats_enum"));
    CHECK(Refused("skip stats_enum\nnet XamUserCreateStatsEnumerator 0x57\n", 2, "built-in answer stats_enum"));
    CHECK(Refused("net XamEnumerate 0x0\n", 1, "does not consult the net hook"));
    size_t listed = 0;  // the export is listed once among the net hook's (sdk-rp REX_LIVE_EXPORT_NET_STUB_ARGS)
    for (const auto e : doa4::rp::kNetExports) listed += e == "XamUserCreateStatsEnumerator" ? 1 : 0;
    CHECK(listed == 1 && doa4::rp::kNetExports.size() == 18);
    // the three skipped together (round 3c's first pair run): accepted, and no message answer changes
    const Answers three = ParseAnswers("skip qos_listen\nskip qos_lookup\nskip xnaddr_inaddr\n");
    CHECK(three.problem.empty() && three.Counts() == Counts(3, 0) && AnyMessageAnswer(three) &&
          AnswersMessage(three, 0xFB, 0x000B0016));
    // every listed net and ui export that no built-in covers is accepted
    for (const auto e : doa4::rp::kNetExports) {
      const bool covered = e == "NetDll_XNetGetTitleXnAddr" || e == "NetDll_bind" || e == "NetDll_sendto" ||
                           e == "NetDll_recvfrom" || e == "NetDll_XNetQosListen" || e == "NetDll_XNetQosLookup" ||
                           e == "NetDll_XNetXnAddrToInAddr" || e == "XamUserCreateStatsEnumerator";  // Task 13
      const Answers a = ParseAnswers("net " + std::string(e) + " 0x1\n");
      CHECK(a.problem.empty() != covered);
    }
    for (const auto e : doa4::rp::kUiExports) {
      const Answers a = ParseAnswers("ui " + std::string(e) + " 0x1\n");
      CHECK(a.problem.empty() != (e == "XamShowSigninUI"));
    }
  }
  {  // repeated keys
    CHECK(Refused("skip signin\nskip signin\n", 2, "repeated"));
    CHECK(Refused("xmsg 0xFB 0x1 0x0\nxmsg 0xFB 0x1 0x5\n", 2, "repeated"));
    CHECK(Accepted("xmsg 0xFB 0x1 0x0\nxmsg 0xFC 0x1 0x0\nxmsg 0xFB 0x2 0x0\n", 0, 3));  // app and message both key
    CHECK(Refused("net NetDll_socket 0x0\nnet NetDll_socket 0x1\n", 2, "repeated"));
    CHECK(Refused("ui XamShowKeyboardUI 0x0\nui XamShowKeyboardUI 0x0\n", 2, "repeated"));
  }
  {  // bytes: only printable ASCII, spaces and tabs outside comments; line numbers count LF only (a CRLF file's
     // numbers are an LF file's numbers)
    CHECK(Refused("skip signin\nskip x\x01y\n", 2, "printable ASCII"));
    CHECK(Refused(std::string_view("skip si\0gnin\n", 13), 1, "printable ASCII"));
    CHECK(Refused("skip signin\rskip xuid\n", 1, "printable ASCII"));        // a lone CR is not a line end
    CHECK(Refused("skip signin\r\r\n", 1, "printable ASCII"));                // one CR is dropped, not two
    CHECK(Refused("\xEF\xBB\xBFskip signin\n", 1, "printable ASCII"));        // a BOM
    CHECK(Refused("\vskip signin\n", 1, "printable ASCII"));                  // only spaces and tabs are outer blanks
    CHECK(Refused("# a\r\n\r\nskip signin\r\nskip nosuch\r\n", 4, "unknown answer name"));
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
