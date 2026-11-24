// The retail online proof's XStringVerify answer (rp_verify.h). Standard library only: the host test builds this file
// alone.
#include "rp_verify.h"

namespace doa4::rp::verify {

std::optional<uint16_t> NumStrings(std::span<const uint8_t> request) {
  if (request.size() < kHeaderSize) return std::nullopt;
  return uint16_t(uint16_t(request[11]) << 8 | request[10]);  // little-endian (fix round 1, rp_verify.h)
}

std::string RecordsError(std::span<const uint8_t> request) {
  if (request.size() < kHeaderSize) return "request shorter than its header";
  // every field little-endian (fix round 1, LR34): locale size at 8-9, string count at 10-11; the offsets stay below
  // request.size() + 2 + 65535 (each step is checked before the next), so size_t never wraps
  const size_t locale = size_t(request[8]) | size_t(request[9]) << 8;
  const size_t count = size_t(request[10]) | size_t(request[11]) << 8;
  size_t at = kHeaderSize + locale;
  if (at > request.size()) return "the locale's " + std::to_string(locale) + " bytes run past the request's end";
  for (size_t k = 1; k <= count; ++k) {
    const std::string which = "string " + std::to_string(k) + " of " + std::to_string(count) + ": ";
    if (at + 2 > request.size()) return which + "its size field runs past the request's end";
    const size_t size = size_t(request[at]) | size_t(request[at + 1]) << 8;
    at += 2 + size;
    if (at > request.size()) return which + "its " + std::to_string(size) + " bytes run past the request's end";
  }
  return {};
}

std::optional<std::vector<uint8_t>> BuildReply(uint16_t num_strings, uint32_t results_ptr, uint32_t results_size) {
  // at most 6 + 4 * 65535 = 262146: no 32-bit overflow
  if (kResponseSize + kResultSize * uint32_t(num_strings) > results_size) return std::nullopt;
  std::vector<uint8_t> bytes(results_size, 0);  // the results cleared (the reference's ZeroResults), the HRESULTs 0
  const uint32_t first = results_ptr + kResponseSize;  // the HRESULT array right after the response
  bytes[0] = uint8_t(num_strings >> 8);
  bytes[1] = uint8_t(num_strings);
  bytes[2] = uint8_t(first >> 24);
  bytes[3] = uint8_t(first >> 16);
  bytes[4] = uint8_t(first >> 8);
  bytes[5] = uint8_t(first);
  return bytes;
}

std::string RequestText(std::span<const uint8_t> request) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string text = std::to_string(request.size()) + ":";
  const size_t shown = request.size() < kRequestTextBytes ? request.size() : kRequestTextBytes;
  for (size_t i = 0; i < shown; ++i) {
    text += kHex[request[i] >> 4];
    text += kHex[request[i] & 0xF];
  }
  return text;
}

}  // namespace doa4::rp::verify
