// The retail online proof's answer to the game's XStringVerify (look-around fix round, U1/U5; ruling LR1, LR2):
// XLiveBase 0xFC message 0x0005000D, built-in answer string_verify. DOA4's schema index 0x0D = ordinal 0x0801
// (XStringVerify); see LR1 (DOA4's embedded schema version 1.0 at 0x82B898E0; the reference's own case numbers are its
// latest schema's). No SDK: the host test (tests/host/rp_verify_host_test.cpp) builds rp_verify.cpp alone; rp_live.cpp
// reads the task and its marshalled request from guest memory, calls these functions and writes what they return.
//
// Why: every comment, lobby message and session name the game checks goes through XStringVerify (recon-R1: the comment
// editor sub_8253BC20, the leave message sub_824B6230, ...), twice per check (locales "en-us" and "jp-JP"); the SDK
// does not answer the message (X_E_FAIL) and the game then refuses the text ("This comment cannot be used").
//
// The message's buffer is XLIVEBASE_ASYNC_MESSAGE (0x28) whose first word points to XLIVE_ASYNC_TASK (0x4C; rp_storage.h
// DecodeTask: marshalled request at +0x18, its size +0x1C, results at +0x2C, results size +0x30). The marshalled
// request (fork: src/xenia/kernel/xam/unmarshaller/xstring_verify_unmarshaller.cc:20-60, which reads it with Read<T>, no
// swap): title id u32, flags u32, locale size u16 (strlen, no 0), string count u16, then the locale's bytes and per
// string a u16 size and its UTF-8 bytes. FIX ROUND 1 (run lr5_u1 logged "strings=256" for one string; ruling LR34):
// every field is LITTLE-endian. Read in DOA4's code: sub_82964600 (generated/default/dead_or_alive_4_recomp.60.cpp
// :26323-26647) pushes its fields for the schema-driven marshaller and calls sub_82965598(r3..r7 = 0, ...) at :26521-26539;
// sub_82965598 takes bit 2 of ~r6 as the output stream's swap flag (:28717-28724, so 1 here), handed through
// sub_82965DB8 (:29973-29987) to the stream (sub_82966700, :31276-31291, +16); the u16 and u32 writers byte-reverse
// when that flag is set (sub_829668F0 :31588-31599, sub_82966970 :31661-31676). The field order is the request program
// of schema index 0x0D (39 bytes at the schema's code area + 0x17F, read from the image by
// np_runs/rp/lr/t2a/fix1/programs.py): 82 04 (title), 82 00 (flags), 91 05 (locale size, u16), 91 06 (count, u16),
// a0 01 (locale bytes), a4 .. 03 (the strings). The reply (fork:
// src/xenia/kernel/xam/apps/xlivebase_app.cc:1523-1559, src/xenia/kernel/xnet.h:1001-1005): the results cleared, then
// STRING_VERIFY_RESPONSE {u16 num_strings, u32 string_result_ptr} with the pointer at the HRESULT array right after it
// (results_ptr + 6), each HRESULT 0 (accepted); the answer is 0. The game's buffer is 14 bytes (recon-R1 Q1: one
// string per call needs 10). The reply stays BIG-endian: the game's poll reads it with native loads, no library step in
// between (sub_8244A7C8, generated/default/dead_or_alive_4_recomp.12.cpp:5593-5609: lhz count at +0, lwz pointer at +2,
// lwzx each HRESULT).
#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::rp::verify {

inline constexpr uint32_t kApp = 0xFC;
inline constexpr uint32_t kMessage = 0x0005000D;  // DOA4's schema index 0x0D = ordinal 0x0801 (XStringVerify)
inline constexpr uint32_t kOrdinal = 0x0801;

inline constexpr uint32_t kSuccess = 0x00000000;
inline constexpr uint32_t kInvalidArg = 0x80070057;          // X_E_INVALIDARG: an unmapped task, request or results
inline constexpr uint32_t kInsufficientBuffer = 0x8007007A;  // HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER)

inline constexpr uint32_t kHeaderSize = 12;   // title id, flags, locale size, string count
inline constexpr uint32_t kResponseSize = 6;  // STRING_VERIFY_RESPONSE
inline constexpr uint32_t kResultSize = 4;    // one HRESULT

// The string count of the marshalled request (little-endian u16 at bytes 10-11); no value when it is shorter than 12
// bytes.
std::optional<uint16_t> NumStrings(std::span<const uint8_t> request);

// Final review m3: the declared string count checked against the request's bytes. Empty when the request holds its
// header, the locale's bytes and every declared string's record (u16 size, little-endian, then its bytes): 12 + locale
// size + the sum over the strings of (2 + size) is at most the request's length (bytes past the records are allowed).
// Otherwise the reason, for the wiring's log line (it then answers 0x8007007A and writes nothing):
//   "request shorter than its header", "the locale's <n> bytes run past the request's end",
//   "string <k> of <n>: its size field runs past the request's end", "string <k> of <n>: its <size> bytes run past the
//   request's end" (k counts from 1). Reads nothing past the request's end.
std::string RecordsError(std::span<const uint8_t> request);

// Exactly `results_size` bytes for [results_ptr, results_ptr + results_size): big-endian {u16 num_strings, u32
// results_ptr + 6}, then `num_strings` zero u32 results, then zeros to results_size. No value when
// 6 + 4 * num_strings > results_size.
std::optional<std::vector<uint8_t>> BuildReply(uint16_t num_strings, uint32_t results_ptr, uint32_t results_size);

// Fix round 1 (LR34): the request for the log line's req= field, "<size>:<hex of at most its first 16 bytes>" (lower
// case, no separators), so a run shows the real bytes whatever the decode makes of them.
inline constexpr size_t kRequestTextBytes = 16;
std::string RequestText(std::span<const uint8_t> request);

}  // namespace doa4::rp::verify
