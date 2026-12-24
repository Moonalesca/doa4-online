// The retail online proof's answers (Task 5, ruling R32/R34): the stand-in's built-in answers by name, and the answers
// file (DOA4_RP_ANSWERS) that turns built-in answers off or adds result-only ones. No SDK: the host test
// (tests/host/rp_answers_host_test.cpp) builds rp_answers.cpp alone; rp_switch.cpp parses the file with it and rp_live.cpp
// asks it which answers stand.
//
// Built-in answers (kBuiltIns, the one table the file's check and the hooks both use):
//   signin     XamUserGetSigninState: 2 (signed in to Live) for user 0; users 1 to 3 as the SDK answers. Skipped:
//              never 2 (the SDK answers every call).
//   signin_boot  with signin: 2 from the first call (a console signed in at boot). Skipped: the SDK answers until the
//              stand-in has delivered the 0xA/1 of an answered sign-in screen (signin_ui), 2 from then on; skipped
//              together with signin_ui: never 2. The rule is rp_rules.h SigninAnswer.
//   live_connection  the Live connection notification 0x02000001 with 0x001510F0 ("connection established"), once:
//              at the first frame step with a Live listener (boot order) or right after the sign-in screen's 0xA/1
//              (late order); never when the state is never 2 (rp_rules.h LiveConnection)
//   xuid       XamUserGetXUID: 0x0009000000000000 + index for user 0
//   name       XamUserGetName: the switch's name for user 0
//   privilege  XamUserCheckPrivilege: granted (1) for user 0
//   xnaddr     NetDll_XNetGetTitleXnAddr: the copy's address 10.99.0.<index> with the online status bits
//   signin_ui  XamShowSigninUI: notification 9 (system UI) with 1 at the call, 0xA (sign-in changed) with 1 and 9 with 0
//              kSigninUiDelay frames later (rp_rules.h)
//   socket     NetDll_bind, NetDll_sendto, NetDll_recvfrom: the loopback mapping. Cannot be skipped (the "loopback only"
//              rule, not an experiment).
//   stats_read XGI 0xFB message 0x000B0021 (XUserReadStats): the request is checked as the reference checks it and, when
//              accepted, completes with success and a result written into the game's buffer (rp_stats.h). Skipped: the
//              SDK's own dispatch (success with nothing written; the boot order then crashes after about 1240 frames).
//   stats_rows with stats_read: each view gets one row per id asked (id, rank 0, rating 0, no values). Skipped: a view
//              gets no row for an id the rows source has nothing for (with this build's empty source: 0 rows).
//   storage_path  XLiveBase 0xFC message 0x00058035 (XStorageBuildServerPath): the server path written as the reference
//              builds it (rp_storage.h). Skipped: the SDK's own dispatch (unimplemented: 0x80004005).
//   storage_enum  XLiveBase 0xFC message 0x0005000A (XStorageEnumerate): an empty per-title storage (0 items) written
//              into the task's results (rp_storage.h). Skipped: the SDK's own dispatch (unimplemented: 0x80004005).
//   async_later  (round 4) every application message the stand-in answers that the game starts asynchronously
//              (XMsgStartIORequest(Ex) with an overlapped) is reported pending and completed by the frame step later
//              (rp_async.h). Skipped: completed inside the call, as build rp5d did.
//   async_short  (round 4) with async_later: the completion comes kShortDelay (2) frames after the call. Skipped:
//              kLongDelay (30) frames.
//   Task 7 round 3b (rp_session.h; the store rp_meet.h, opened on DOA4_RP_DIR under `on` only):
//   session_context  XGI 0xFB message 0x000B0006 (XUserSetContext): the context's last value is remembered for the
//              session record, and the answer is success (0, the SDK's own result). Skipped: the SDK's dispatch, nothing
//              remembered.
//   session_property  XGI 0xFB message 0x000B0007 (XUserSetProperty): the same for a property (its 4 or 8 value bytes;
//              a binary or wide-string property is not kept).
//   session_create  XGI 0xFB message 0x000B0010 (XSessionCreate): with the host bit, the nonce and the session info (an
//              id by the reference's online rule, the copy's own address record, the key 00..0F) written to the game and
//              the session put into the store; without it, success and nothing written or put. Skipped: the SDK's
//              dispatch (success, nothing written: the session's id stays 0).
//   session_search  XGI 0xFB message 0x000B0016 (XSessionSearch): the store's sessions but the copy's own as results in
//              the game's buffer. Skipped: the SDK's dispatch (success, nothing written: 0 results).
//   Task 7 round 3b, second half (rp_net.h; by reading, not yet asked in any run):
//   qos_listen NetDll_XNetQosListen: the QoS data (flag SET_DATA) put into the store for the session this copy hosts
//              (PutQos; a failed put is put again by a later frame step), result 0. Skipped: the SDK's
//              X_ERROR_FUNCTION_FAILED.
//   qos_lookup NetDll_XNetQosLookup: an XNQOS block from the SDK's system heap, every console complete with nothing
//              pending, both rtt values DOA4_RP_PING, each with the store's QoS data for its session id. Skipped: the
//              SDK's stub (r3 untouched, nothing written).
//   xnaddr_inaddr  NetDll_XNetXnAddrToInAddr: the in_addr of an XNADDR that is a copy's address record (rp_rules.h),
//              result 0. Skipped: the SDK's 1, nothing written.
//   Task 11 (rp_stats.h; the store rp_meet.h):
//   stats_write  XGI 0xFB message 0x000B0025 (XSessionWriteStats): the views and properties are read and each view's
//              record merged into the store's stats/<xuid>/<view>.txt; the answer is success (0) for every request that
//              can be read, whatever the arrays or the store did (both are in the log line). Skipped: the SDK's
//              dispatch (success, nothing read or kept), the route of every match before build rp11a.
//   stats_flush  XGI 0xFB message 0x000B0026 (XSessionFlushStats): a log line and success; nothing changes in the
//              store (this stand-in stores at the write). Skipped: the SDK's dispatch (success).
//   Task 13 (rp_enum.h):
//   stats_enum XamUserCreateStatsEnumerator (through the net hook): the arguments checked as the reference checks them;
//              when accepted, an SDK enumerator of one item (the results block: each asked view with the stats read's
//              rows for the pivot id, or the copy's own id for a type other than 0; stats_rows skipped gives none) and
//              its size and handle written, result 0; XamEnumerate and NtClose of the handle are the SDK's own. Skipped:
//              the SDK's stub (r3 untouched, nothing written; Survival then crashes under `on`, run rp13_sv1_1).
//   The look-around fix round (rp_verify.h; rulings LR1, LR2):
//   string_verify  XLiveBase 0xFC message 0x0005000D (XStringVerify: DOA4's schema index 0x0D = ordinal 0x0801; see
//              LR1): every string the request names is accepted (an HRESULT 0 each), the reply written into the task's
//              results as the reference writes it, result 0. Skipped: the SDK's own dispatch (unimplemented:
//              0x80004005), and the game refuses every comment, message and session name it checks.
//
// The file: bytes; lines end at LF (a CR right before the LF is dropped, so a CRLF file reads as an LF one). Each line is
// read without its outer spaces and tabs. A line that is then empty, or starts with #, is nothing. Every other line is
// fields separated by spaces and tabs, in printable ASCII:
//   skip <answer name>               that built-in answer is not given; the SDK's own behaviour stands for it
//   xmsg <app> <message> <result>    a result-only answer for an application message (XMsg, apps 0xFB/0xFC)
//   net <export name> <result>       a result-only answer for an export that consults the SDK's net hook
//   ui <export name> <result>        a result-only answer for an export that consults the SDK's ui hook
// Numbers are 0x followed by 1 to 8 hex digits (either case). A result-only answer returns its result, writes nothing to
// guest memory and is logged "standin". The whole file is refused (one problem naming the file's line) for a line that
// does not parse, an unknown or unskippable answer name, an export that consults no such hook, a repeated key (the same
// skip twice; the same app and message; the same export), a key a built-in answer covers (whether or not it is
// skipped; from round 3 that includes "xmsg 0xFB 0xB0021", covered by stats_read), or a file that cannot be read.
//
// The driver (tools/rp_pair.py answer_counts) counts a file's skip and result lines with Python's str.split(); for every
// file this parser accepts, Counts() equals that count (the host test checks a CRLF file with indented lines and an
// indented comment against the numbers answer_counts gives for the same bytes).
#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>

namespace doa4::rp {

struct BuiltIn {
  std::string_view name;
  bool skippable;
  std::string_view hook;  // "net", "ui" or "" (an SDK member of its own)
  std::array<std::string_view, 3> exports;  // the exports it answers ("" for unused slots)
  uint32_t app = 0, message = 0;            // the application message it answers (0, 0: none)
};

inline constexpr std::array<BuiltIn, 28> kBuiltIns = {{
    {"signin", true, "", {"XamUserGetSigninState", "", ""}},
    {"signin_boot", true, "", {"XamUserGetSigninState", "", ""}},
    {"live_connection", true, "", {"", "", ""}},
    {"xuid", true, "", {"XamUserGetXUID", "", ""}},
    {"name", true, "", {"XamUserGetName", "", ""}},
    {"privilege", true, "", {"XamUserCheckPrivilege", "", ""}},
    {"xnaddr", true, "net", {"NetDll_XNetGetTitleXnAddr", "", ""}},
    {"signin_ui", true, "ui", {"XamShowSigninUI", "", ""}},
    {"socket", false, "address", {"NetDll_bind", "NetDll_sendto", "NetDll_recvfrom"}},
    {"stats_read", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0021},
    {"stats_rows", true, "", {"", "", ""}},
    {"storage_path", true, "xmsg", {"", "", ""}, 0xFC, 0x00058035},
    {"storage_enum", true, "xmsg", {"", "", ""}, 0xFC, 0x0005000A},
    {"async_later", true, "", {"", "", ""}},
    {"async_short", true, "", {"", "", ""}},
    {"session_context", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0006},
    {"session_property", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0007},
    {"session_create", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0010},
    {"session_search", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0016},
    {"session_search_by_id", true, "xmsg", {"", "", ""}, 0xFB, 0x000B001B},
    {"invite_accepted_info", true, "xmsg", {"", "", ""}, 0xFC, 0x00058023},
    {"qos_listen", true, "net", {"NetDll_XNetQosListen", "", ""}},
    {"qos_lookup", true, "net", {"NetDll_XNetQosLookup", "", ""}},
    {"xnaddr_inaddr", true, "net", {"NetDll_XNetXnAddrToInAddr", "", ""}},
    {"stats_write", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0025},
    {"stats_flush", true, "xmsg", {"", "", ""}, 0xFB, 0x000B0026},
    {"stats_enum", true, "net", {"XamUserCreateStatsEnumerator", "", ""}},
    // DOA4's schema index 0x0D = ordinal 0x0801 (XStringVerify); see LR1
    {"string_verify", true, "xmsg", {"", "", ""}, 0xFC, 0x0005000D},
}};

// The exports that consult the SDK's net hook (sdk-rp: REX_LIVE_EXPORT(..., kNet), REX_LIVE_EXPORT_NET_STUB,
// NetDll_XNetQosLookup and, from Task 13, REX_LIVE_EXPORT_NET_STUB_ARGS) and its ui hook (REX_LIVE_EXPORT(..., kUi)).
inline constexpr std::array<std::string_view, 18> kNetExports = {
    "NetDll_XNetStartup",    "NetDll_XNetRandom",     "NetDll_WSAStartup",         "NetDll_WSAGetLastError",
    "NetDll_XNetGetTitleXnAddr", "NetDll_XNetXnAddrToInAddr", "NetDll_XNetInAddrToXnAddr", "NetDll_XNetQosRelease",
    "NetDll_XNetQosListen",  "NetDll_XNetQosLookup",  "NetDll_socket",             "NetDll_closesocket",
    "NetDll_ioctlsocket",    "NetDll_bind",           "NetDll_recvfrom",           "NetDll_sendto",
    "XNetLogonGetTitleID",   "XamUserCreateStatsEnumerator"};
inline constexpr std::array<std::string_view, 6> kUiExports = {
    "XamShowSigninUI",         "XamShowMessageBoxUI",     "XamShowMessageBoxUIEx",
    "XamShowKeyboardUI",       "XamShowDeviceSelectorUI", "XamShowDirtyDiscErrorUI"};

// The built-in answer `name`, or nullptr.
const BuiltIn* FindBuiltIn(std::string_view name);

struct Answers {
  std::set<std::string> skipped;                                 // built-in answer names
  std::map<std::pair<uint32_t, uint32_t>, uint32_t> xmsg;        // (app, message) -> result
  std::map<std::string, uint32_t, std::less<>> net;              // export -> result
  std::map<std::string, uint32_t, std::less<>> ui;               // export -> result
  std::string problem;  // empty when the file was accepted: "line <n>: <why>"

  bool Skipped(std::string_view name) const { return skipped.count(std::string(name)) != 0; }
  // (skip lines, result lines), as the game prints them and the driver counts them.
  std::pair<size_t, size_t> Counts() const { return {skipped.size(), xmsg.size() + net.size() + ui.size()}; }
};

// The file's bytes as an Answers; a refused file has every map empty and `problem` set.
Answers ParseAnswers(std::string_view bytes);

// Round 4 (review m5 of 729fd2b): the application messages the stand-in answers, read from kBuiltIns' app and message
// fields, never from a second list. AnyMessageAnswer: a built-in answer of an application message is given (one with an
// app or message field, not skipped). AnswersMessage(app, message): that message is answered, by a built-in answer not
// skipped or by a result-only xmsg line of the file. Round 5 (review F1): a file line answers only for the applications
// whose inline route consults the xmsg hook, kFileXmsgAppXgi and kFileXmsgAppXlivebase; another application's line is
// taken and counted by the parser and answers nothing on either route.
inline constexpr uint32_t kFileXmsgAppXgi = 0xFB;
inline constexpr uint32_t kFileXmsgAppXlivebase = 0xFC;
bool AnyMessageAnswer(const Answers& a);
bool AnswersMessage(const Answers& a, uint32_t app, uint32_t message);

}  // namespace doa4::rp
