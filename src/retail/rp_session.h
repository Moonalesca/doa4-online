// The retail online proof's session answers (Task 7 round 3b, first half; ruling R88 (2)): what the stand-in remembers of
// the game's XUserSetContext and XUserSetProperty, the bytes it writes for a hosted XSessionCreate, the record it puts
// into the meeting store (rp_meet.h) for that session, and the reply it builds for XSessionSearch from the store's
// sessions. All XGI messages (application 0xFB). Pure functions over bytes: no SDK and no store (only the store's
// Record type, a std::map). The host test (tests/host/rp_session_host_test.cpp) builds rp_session.cpp with
// rp_rules.cpp (for XnAddrBytes) and, from Task 14, rpo_addr.cpp (XnAddrOf, ValidNumber); rp_live.cpp reads the requests from guest memory, calls these and writes the results.
//
// Layouts (every field big-endian, as the guest sees it), each read in the reference and, where the game reads it, in
// the generated code:
//   XGI_XUSER_SET_CONTEXT  0x18: user_index +0, unused +4, xuid +8, context id +16, value +20
//                          (fork: src/xenia/kernel/xam/apps/xgi_app.cc:69-75; sdk-rp xgi_app.cpp:38-50 reads the same)
//   XGI_XUSER_SET_PROPERTY 0x20: user_index +0, unused +4, xuid +8, property id +16, data size +20, data address +24
//                          (fork: xgi_app.cc:77-85; sdk-rp xgi_app.cpp:52-59)
//   XGI_SESSION_CREATE     0x1C: object +0, flags +4, public slots +8, private slots +12, user index +16, session info
//                          address +20, nonce address +24 (fork: src/xenia/kernel/xnet.h:1580-1589)
//   XSESSION_INFO          0x3C: session id (XNKID, 8 bytes) +0, host address (XNADDR, 36) +8, key (XNKEY, 16) +44
//                          (fork: xnet.h:520-527)
//   XGI_SESSION_SEARCH     0x20: proc index +0, user index +4, results asked +8, property count (u16) +12, context count
//                          (u16) +14, properties +16, contexts +20, results size +24, results address +28
//                          (fork: xnet.h:1492-1503)
//   results header         0x8: result count +0, address of the first result +4 (fork: xnet.h:556-560)
//   XSESSION_SEARCHRESULT  0x5C: XSESSION_INFO +0, open public +60, open private +64, filled public +68, filled private
//                          +72, property count +76, context count +80, properties +84, contexts +88 (fork: xnet.h:543-554;
//                          the game reads +60..+88 in sub_824494B8, generated recomp.12.cpp:2707-2830, and walks the
//                          results with a stride of 92 from the header's +4 in sub_82449268, recomp.12.cpp:2392-2407)
//   XUSER_CONTEXT          0x8: id +0, value +4 (fork: src/xenia/kernel/xam/user_property.h:24-28)
//   XUSER_PROPERTY         0x18: id +0, X_USER_DATA +8 (alignas 8): type byte +8, value +16 (fork: user_property.h:30-39,
//                          user_data.h:35-45 and :67-86; the game reads the value at +16, recomp.12.cpp:2768-2787)
//
// The session id's rule (fork: src/xenia/kernel/xsession.cc:216-218 for a Live session, GenerateSessionId(
// XNKID_ONLINE_PEER); xnet.h:1681-1686 and :1635): (0x80 << 56) | (a 64-bit random value & 0x00FFFFFFFFFFFFFF), written
// as an XNKID big-endian (Uint64toXNKID, xnet.h:1688-1691). The nonce is a 64-bit random value written big-endian
// (xsession.cc:181-184). The key is GenerateIdentityExchangeKey's: the bytes 00 01 .. 0F (xnet.h:1699-1703), at create
// (xsession.cc:116) and in every search result (xsession.cc:1369). The host address is the copy's own XNADDR as
// rp_rules.h XnAddrBytes builds it (the reference writes the console's, xsession.cc:233).
//
// A create with the host bit (flags & 0x1; fork: xsession.cc:142-145, 178) gets the nonce and the info written and its
// session put into the store; one without it (a joiner's create) gets success and nothing else (ledger ruling R86, I2:
// only the copy that hosts a session writes sessions/<id>.txt).
//
// The session record (rp_meet.h Record; each value in one form, since a filter compares values as strings):
//   host=<1|2>                   the hosting copy's index (decimal): its XNADDR is XnAddrBytes(host); Task 14, under
//                                DOA4_RP=online: the host's player number, its XNADDR rpo::XnAddrOf(host) (HostForm)
//   flags=<8 hex>                the create's flags, uppercase
//   public=<n> private=<n>       the create's slot counts (decimal)
//   open_public=<n> open_private=<n> filled_public=<n> filled_private=<n>
//                                at create the open counts are the slot counts and the filled counts 0 (the reference's
//                                AvailablePublicSlots/AvailablePrivateSlots at create, xsession.cc:154-158)
//   nonce=<16 hex>               the nonce written to the game (for the log and a later delete)
//   ctx_<8 lowercase hex id>=<8 hex>        each context the copy last set, by id (at most kMaxSettings in all with
//   prop_<8 lowercase hex id>=<hex bytes>   the properties, contexts first, each kind ascending by id)
// FromRecord reads it back; a record that breaks it is "unreadable" (the search leaves it out and says why).
//
// The search reply (R52 m1 and m2 applied to this reply): built as the result only (never a host buffer as large as the
// game's size field); the caller zeroes the game's whole buffer in place and copies the reply to its start. Layout from
// the buffer's start: the header; the results array; then, result by result, its contexts and its properties, each block
// at the next multiple of 8 from the buffer's start. A count of 0 has a pointer of 0; the header's pointer is the first
// result's address whatever the count (xsession.cc:1326-1353). The results are the store's sessions in the order given
// (ascending id), without the searching copy's own (the reference's server leaves out the searcher's own sessions,
// fork: src/xenia/kernel/XLiveAPI.cpp:1167-1173), at most the count asked (xsession.cc:1162-1163), and only as many as
// fit whole in the size given: the longest prefix whose results, contexts and properties all fit. No filtering by the
// search's contexts or properties: the game checks every result itself (sub_824494B8).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "rp_meet.h"

namespace doa4::rp::session {

inline constexpr uint32_t kApp = 0xFB;                // XGI
inline constexpr uint32_t kSetContext = 0x000B0006;   // XUserSetContext
inline constexpr uint32_t kSetProperty = 0x000B0007;  // XUserSetProperty
inline constexpr uint32_t kCreate = 0x000B0010;       // XSessionCreate
inline constexpr uint32_t kJoin = 0x000B0012;         // XSessionJoinLocal / Remote (not answered by this round)
inline constexpr uint32_t kSearch = 0x000B0016;       // XSessionSearch
inline constexpr uint32_t kSearchById = 0x000B001B;   // XSessionSearchByID
inline constexpr uint32_t kContextRequestSize = 0x18, kPropertyRequestSize = 0x20, kCreateRequestSize = 0x1C,
                          kSearchRequestSize = 0x20, kSearchByIdRequestSize = 0x14;
inline constexpr uint32_t kInfoSize = 0x3C, kHeaderSize = 0x8, kResultSize = 0x5C, kContextSize = 0x8,
                          kPropertySize = 0x18;
inline constexpr uint32_t kHostFlag = 0x1;  // XSESSION_CREATE_HOST
inline constexpr size_t kMaxSettings = meet::kMaxKeys - 9;  // contexts and properties a record holds beside its 9 keys

inline constexpr uint32_t kSuccess = 0x00000000;     // X_E_SUCCESS
inline constexpr uint32_t kInvalidArg = 0x80070057;  // X_E_INVALIDARG
inline constexpr uint32_t kFail = 0x80004005;        // X_E_FAIL (rp_live.cpp: an exception inside an answer)

// ---- XUserSetContext, XUserSetProperty ----
struct ContextRequest {
  uint32_t user_index = 0;
  uint64_t xuid = 0;
  uint32_t id = 0, value = 0;
};
ContextRequest DecodeContext(std::span<const uint8_t, kContextRequestSize> bytes);

struct PropertyRequest {
  uint32_t user_index = 0;
  uint64_t xuid = 0;
  uint32_t id = 0, size = 0, data_ptr = 0;
};
PropertyRequest DecodeProperty(std::span<const uint8_t, kPropertyRequestSize> bytes);

// The bytes of a property's value the stand-in keeps (the reference's Property::get_valid_data_size for a type that
// needs no additional data, fork: src/xenia/kernel/xam/user_data.h:171-191): the size given when it is 4 or 8, else 4
// for a context, float or int32 type and 8 for any other; no value for a binary (6) or wide-string (4) type (their data
// lives elsewhere; not kept). The type is the id's top 4 bits (user_data.h:152-154).
std::optional<uint32_t> ValueSize(uint32_t id, uint32_t size);

// The values a copy last set, by id (one copy, one signed-in user).
struct Settings {
  std::map<uint32_t, uint32_t> contexts;
  std::map<uint32_t, std::vector<uint8_t>> properties;
};

// ---- XSessionCreate ----
struct CreateRequest {
  uint32_t object = 0, flags = 0, public_slots = 0, private_slots = 0, user_index = 0, info_ptr = 0, nonce_ptr = 0;
};
CreateRequest DecodeCreate(std::span<const uint8_t, kCreateRequestSize> bytes);
inline bool Hosts(uint32_t flags) { return (flags & kHostFlag) != 0; }

// Real online M1 Task 14: what a record's `host` names, and so whose XNADDR the info holds. kCopy (DOA4_RP=on, the
// proof): a copy index, 1 or 2 only, XNADDR rp_rules.h XnAddrBytes(host). kPlayer (DOA4_RP=online): a player number,
// rpo_addr.h ValidNumber only, XNADDR rpo_addr.h XnAddrOf(host). Every default below is kCopy, so DOA4_RP=on's callers
// are unchanged.
enum class HostForm { kCopy, kPlayer };

uint64_t SessionId(uint64_t random);
std::array<uint8_t, 16> Key();
std::array<uint8_t, kInfoSize> InfoBytes(uint64_t id, int host_index, HostForm form = HostForm::kCopy);
std::array<uint8_t, 8> NonceBytes(uint64_t nonce);

// The record a hosted session is put with (see the top of this file).
meet::Record SessionRecord(int host_index, const CreateRequest& create, uint64_t nonce, const Settings& settings);

// A session as the search writes it, read back from the store.
struct Session {
  uint64_t id = 0;
  int host = 0;
  uint32_t open_public = 0, open_private = 0, filled_public = 0, filled_private = 0;
  std::vector<std::pair<uint32_t, uint32_t>> contexts;                // ascending by id
  std::vector<std::pair<uint32_t, std::vector<uint8_t>>> properties;  // ascending by id
};
// No value when the record breaks the form above (`why` then says which key). Task 14: `host` is 1 or 2 under kCopy and
// a ValidNumber under kPlayer (0 and a number whose low byte is 0 or 255 fail under both).
std::optional<Session> FromRecord(uint64_t id, const meet::Record& record, std::string& why,
                                  HostForm form = HostForm::kCopy);

// ---- XSessionSearch ----
struct SearchRequest {
  uint32_t proc_index = 0, user_index = 0, num_results = 0;
  uint16_t num_props = 0, num_ctx = 0;
  uint32_t props_ptr = 0, ctx_ptr = 0, results_size = 0, results_ptr = 0;
};
SearchRequest DecodeSearch(std::span<const uint8_t, kSearchRequestSize> bytes);

struct SearchReply {
  uint32_t code = kInvalidArg;
  std::vector<uint8_t> bytes;  // the reply from the buffer's start; never longer than results_size
  std::vector<uint64_t> ids;   // the sessions written, in order
  uint32_t own = 0;            // sessions left out as the searcher's own
  uint32_t over_count = 0;     // left out beyond the count asked
  uint32_t no_room = 0;        // left out because they did not fit
};
// kInvalidArg with nothing to write when results_ptr is 0, results_size is below the header, or the buffer passes the
// end of the 32-bit guest space; otherwise kSuccess and the reply (see the top of this file). Task 14: each result's host
// address is InfoBytes(id, host, form); under kPlayer `own_index` is the searcher's player number (the server already
// leaves out the asker's own room; this check by number stays).
SearchReply BuildSearch(const SearchRequest& r, const std::vector<Session>& sessions, int own_index,
                        HostForm form = HostForm::kCopy);

// ---- XSessionSearchByID (0xFB / 0x000B001B) ----
struct SearchByIdRequest {
  uint32_t user_index = 0;
  uint64_t sid = 0;
  uint32_t results_size = 0;
  uint32_t results_ptr = 0;
};
SearchByIdRequest DecodeSearchById(std::span<const uint8_t, kSearchByIdRequestSize> b);
// Emits at most 1 result with compact contexts {3, 4, 5, 0x0000800A} and property {0x10000001} so the reply always
// fits within DOA4's 180-byte buffer (<= 160 B). When `!session`, writes a 0-result 8-byte header.
SearchReply BuildSearchById(const SearchByIdRequest& r, const std::optional<Session>& session,
                            HostForm form = HostForm::kCopy);

// "<16 uppercase hex>" for a session id (the store's file name form).
std::string IdText(uint64_t id);

// ---- Ledger ruling R94: a put that fails is tried again on a later frame step ----
// A store put can fail for a passing reason (the round 3a review measured 1 PutSession in about 19,000 under two
// processes: one refused try that itself lasted over the 20 ms budget). So:
//   1. the answer the game gets never depends on a put's result (AnswerHostCreate: kSuccess, the nonce and the info,
//      whatever the put said);
//   2. a failed put leaves its record waiting in the Putter, and Step (called by the frame step, never inside the call
//      that made the first try) puts it again until it is written: at the first frame step after the failure, then at
//      most once every kPutRetryFrames frames (a passing hold clears in milliseconds; a folder that is gone does not
//      fill the log at 60 lines a second). A later Put (a newer hosted session) replaces a waiting record.
// The Putter's own mutex is held only to read and change what waits, never across the put function, which is called
// with no lock of the Putter held (the store's own rule: never call it under another lock of the stand-in).
inline constexpr uint32_t kPutRetryFrames = 30;
using PutFn = std::function<meet::Status(uint64_t id, const meet::Record& record)>;

class Putter {
 public:
  explicit Putter(PutFn put) : put_(std::move(put)) {}
  // The first try, in the create's call. On failure the record waits for Step.
  meet::Status Put(uint64_t id, const meet::Record& record);
  struct Attempt {
    uint64_t id = 0;
    uint32_t tries = 0;  // tries so far for this record, this one included
    meet::Status status;
  };
  // A frame step at `frame`: tries the waiting record again when it is due; no value when nothing was tried.
  std::optional<Attempt> Step(uint32_t frame);
  bool Waiting() const;

 private:
  struct Pending {
    uint64_t id = 0;
    meet::Record record;
    uint64_t generation = 0;
    uint32_t tries = 0;
    bool tried_at_step = false;  // a Step has tried it (then the spacing applies)
    uint32_t last_frame = 0;
  };
  PutFn put_;
  mutable std::mutex mu_;
  std::optional<Pending> waiting_;
  uint64_t generation_ = 0;
};

// A create with the host bit, as the game sees it (R94: the same whatever the put says): code kSuccess, the session id
// SessionId(random_id), the nonce, the 60 info bytes and the 8 nonce bytes to write; and the first put's status (for
// the log only). The record put is SessionRecord(host_index, create, nonce, settings).
struct HostCreateAnswer {
  uint32_t code = kSuccess;
  uint64_t id = 0, nonce = 0;
  std::array<uint8_t, kInfoSize> info{};
  std::array<uint8_t, 8> nonce_bytes{};
  meet::Status put;
};
HostCreateAnswer AnswerHostCreate(int host_index, const CreateRequest& create, uint64_t random_id, uint64_t nonce,
                                  const Settings& settings, Putter& putter);

}  // namespace doa4::rp::session
