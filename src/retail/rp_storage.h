// The retail online proof's answers to the game's title-storage step (Task 5 round 3, build rp5d): after the stats read
// the game builds a server path (XStorageBuildServerPath, XLiveBase 0xFC message 0x00058035, synchronous) and lists the
// files there (XStorageEnumerate, 0xFC message 0x0005000A, asynchronous); measured in runs rp5c_on, rp5c_path and
// rp5c_enum (np_runs/rp/t5/loop.md). No SDK: the host test (tests/host/rp_storage_host_test.cpp) builds rp_storage.cpp
// alone; rp_live.cpp reads guest memory, calls these functions and writes what they return. Every field big-endian.
//
// XStorageBuildServerPath (fork: src/xenia/kernel/xam/apps/xlivebase_app.cc:319-325 and :1988-2140): the request at the
// message's buffer is X_STORAGE_BUILD_SERVER_PATH (0x28, fork xnet.h:799-809):
//   +0 user_index, +8 xuid (8), +16 storage_location (X_STORAGE_FACILITY, xnet.h:792-797), +20 info_ptr, +24 info_size,
//   +28 file_name_ptr (UTF-16, big-endian, 0-ended), +32 server_path_ptr, +36 server_path_length_ptr
// The reference's checks, in order: user_index 4 or more and not 0xFF -> X_E_INVALIDARG; not logged on to Live ->
// X_ONLINE_E_LOGON_NOT_LOGGED_ON; user_index 0xFF with xuid 0 -> X_E_INVALIDARG; a user with no profile -> not logged
// on; server_path_length_ptr null -> X_E_INVALIDARG; the facility: per title (2) and per user title (3) need info_ptr 0
// and info_size 0 and a non-empty file name, else X_E_INVALIDARG; any other facility -> X_ONLINE_E_STORAGE_INVALID_
// FACILITY (the reference also builds game-clip paths, facility 1: not built here, see below); a server path buffer
// whose length (the value at server_path_length_ptr) is below the path's size in bytes with its 0 -> X_E_INVALIDARG.
// Then the path is written at server_path_ptr (when not null) as UTF-16 with its 0, and the value at
// server_path_length_ptr becomes the path's length in characters plus 1; X_E_SUCCESS. The path:
//   per title       //title.<title id, 8 hex>/t:<title id, 8 hex>/<file name>
//   per user title  //tuser.<title id>/u:<xuid, 16 hex>/<title id>/<file name>            (hex in lower case)
// Not built: the game-clip facility (1) is answered X_ONLINE_E_STORAGE_INVALID_FACILITY; the reference's backend and
// symbolic-link folder steps (it creates folders on the host) are not taken.
//
// XStorageEnumerate (fork: xlivebase_app.cc:148-151, XStorageEnumerate :1240-1420; unmarshaller/xstorage_enumerate_
// unmarshaller.cc; unmarshaller.cc IsValid): the message's buffer is XLIVEBASE_ASYNC_MESSAGE (0x28, xnet.h:1404-1411)
// whose first word points to XLIVE_ASYNC_TASK (0x4C, xnet.h:1385-1402): +0x18 marshalled_request_ptr, +0x1C
// marshalled_request_size, +0x2C results_ptr, +0x30 results_size. The marshalled request: user_index, path_length,
// path_length UTF-16 characters (the path ends at the first 0 among them), starting_index, max_results. Checks, in
// order: no task or no marshalled request -> X_E_INVALIDARG; results_ptr 0 or results_size 0 -> X_E_INVALIDARG; a
// request shorter than its fields -> X_E_INVALIDARG; path_length above 255 -> X_E_INVALIDARG; an empty path ->
// X_ONLINE_E_STORAGE_INVALID_STORAGE_PATH; max_results above 256 or starting_index 256 or more -> X_E_INVALIDARG;
// results_size below 0xC or with room for no item (0xC + one X_STORAGE_FILE_INFO 0x41 + 255 UTF-16 characters) ->
// X_E_INVALIDARG; a path that is not per title ("//title") -> X_E_FAIL. Else the title's storage is empty here: every
// byte of [results_ptr, results_ptr + results_size) is written, X_STORAGE_ENUMERATE_RESULTS (xnet.h:994-999)
// total_num_items 0, num_items_returned 0, items_ptr = results_ptr + 0xC, then zeros; X_E_SUCCESS. A request that fails
// a check writes nothing (the reference clears the results before some of its checks). The results' address and size
// must not pass the end of the 32-bit guest space.
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::rp::storage {

inline constexpr uint32_t kApp = 0xFC;
inline constexpr uint32_t kBuildPath = 0x00058035;
inline constexpr uint32_t kEnumerate = 0x0005000A;

inline constexpr uint32_t kSuccess = 0x00000000;
inline constexpr uint32_t kInvalidArg = 0x80070057;         // X_E_INVALIDARG
inline constexpr uint32_t kFail = 0x80004005;               // X_E_FAIL
inline constexpr uint32_t kNotLoggedOn = 0x80151802;        // X_ONLINE_E_LOGON_NOT_LOGGED_ON (xnet.h:44)
inline constexpr uint32_t kInvalidFacility = 0x8015C009;    // X_ONLINE_E_STORAGE_INVALID_FACILITY (xnet.h:67)
inline constexpr uint32_t kInvalidPath = 0x8015C008;        // X_ONLINE_E_STORAGE_INVALID_STORAGE_PATH (xnet.h:69)

inline constexpr uint32_t kBuildRequestSize = 0x28;   // X_STORAGE_BUILD_SERVER_PATH
inline constexpr uint32_t kTaskSize = 0x4C;           // XLIVE_ASYNC_TASK
inline constexpr uint32_t kMaxPath = 255;             // X_ONLINE_MAX_PATHNAME_LENGTH (xnet.h:132)
inline constexpr uint32_t kMaxResults = 256;          // X_STORAGE_MAX_RESULTS_TO_RETURN (xnet.h:134)
inline constexpr uint32_t kEnumResultsSize = 0xC;     // X_STORAGE_ENUMERATE_RESULTS
inline constexpr uint32_t kItemSize = 0x41 + kMaxPath * 2;  // X_STORAGE_FILE_INFO plus its path, per item
inline constexpr uint32_t kMaxMarshalled = 0x400;     // a marshalled request read here is at most this long
inline constexpr uint32_t kMaxFileName = 256;         // characters of a file name read here, its 0 included

enum Facility : uint32_t { kInvalid = 0, kGameClip = 1, kPerTitle = 2, kPerUserTitle = 3 };

// ---- XStorageBuildServerPath ----
struct BuildRequest {
  uint32_t user_index = 0;
  uint64_t xuid = 0;
  uint32_t facility = 0, info_ptr = 0, info_size = 0, file_name_ptr = 0, server_path_ptr = 0,
           server_path_length_ptr = 0;
};
BuildRequest DecodeBuild(std::span<const uint8_t, kBuildRequestSize> bytes);

struct BuildReply {
  uint32_t code = kInvalidArg;
  std::u16string path;                   // the path built (also on success with no buffer to write it to)
  std::vector<uint8_t> path_bytes;       // to write at server_path_ptr (path and its 0, big-endian); empty: nothing
  std::optional<uint32_t> length;        // to write at server_path_length_ptr; no value: nothing
};
// `user_xuid(user_index)` is the signed-in user's Live id for indices 0 to 3, or no value; `file_name` is the name read
// at file_name_ptr (empty when the pointer is null); `length_in` the value read at server_path_length_ptr.
BuildReply BuildServerPath(const BuildRequest& r, bool logged_on, std::optional<uint64_t> user_xuid,
                           const std::u16string& file_name, uint32_t length_in, uint32_t title_id);

// ---- XStorageEnumerate ----
struct Task {
  uint32_t marshalled_ptr = 0, marshalled_size = 0, results_ptr = 0, results_size = 0;
};
Task DecodeTask(std::span<const uint8_t, kTaskSize> bytes);

struct EnumRequest {
  uint32_t user_index = 0, path_length = 0, starting_index = 0, max_results = 0;
  std::u16string path;
};
// The marshalled request's fields, or no value when the bytes are shorter than them.
std::optional<EnumRequest> DecodeEnum(std::span<const uint8_t> marshalled);

struct EnumReply {
  uint32_t code = kInvalidArg;
  std::vector<uint8_t> bytes;  // with kSuccess: exactly results_size bytes for [results_ptr, +results_size)
};
// `task` is the decoded task, or no value when the message has none; `marshalled` the request's bytes (read only
// when the task names them).
EnumReply Enumerate(const std::optional<Task>& task, std::span<const uint8_t> marshalled);

// Facility of a server path by its start (fork: xlivebase_app.cc:3006-3025).
Facility FacilityOf(const std::u16string& path);

// For the log: a UTF-16 string as ASCII (other characters as '?').
std::string Ascii(const std::u16string& s);
// UTF-16 big-endian bytes to a string, up to the first 0 or `max_chars` characters.
std::u16string FromBigEndian(std::span<const uint8_t> bytes, size_t max_chars);

}  // namespace doa4::rp::storage
