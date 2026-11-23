// The retail online proof's XStringVerify answer (rp_verify.h). Standard library only: the host test builds this file
// alone.
#include "rp_verify.h"

namespace doa4::rp::verify {

std::optional<uint16_t> NumStrings(std::span<const uint8_t> request) {
  if (request.size() < kHeaderSize) return std::nullopt;
  return uint16_t(uint16_t(request[11]) << 8 | request[10]);  // little-endian (fix round 1, rp_verify.h)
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
