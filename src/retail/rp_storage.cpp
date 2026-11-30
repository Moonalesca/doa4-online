// The retail online proof's title-storage answers (rp_storage.h). Standard library only: the host test builds this file
// alone.
#include "rp_storage.h"

#include <cstdio>

namespace doa4::rp::storage {
namespace {

uint32_t Get32(std::span<const uint8_t> b, size_t at) {
  return (uint32_t(b[at]) << 24) | (uint32_t(b[at + 1]) << 16) | (uint32_t(b[at + 2]) << 8) | uint32_t(b[at + 3]);
}
void Put32(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
std::u16string Widen(const char* s) {
  std::u16string w;
  for (const char* p = s; *p; ++p) w += char16_t(static_cast<unsigned char>(*p));
  return w;
}

}  // namespace

BuildRequest DecodeBuild(std::span<const uint8_t, kBuildRequestSize> b) {
  BuildRequest r;
  r.user_index = Get32(b, 0);
  r.xuid = (uint64_t(Get32(b, 8)) << 32) | Get32(b, 12);
  r.facility = Get32(b, 16);
  r.info_ptr = Get32(b, 20);
  r.info_size = Get32(b, 24);
  r.file_name_ptr = Get32(b, 28);
  r.server_path_ptr = Get32(b, 32);
  r.server_path_length_ptr = Get32(b, 36);
  return r;
}

BuildReply BuildServerPath(const BuildRequest& r, bool logged_on, std::optional<uint64_t> user_xuid,
                           const std::u16string& file_name, uint32_t length_in, uint32_t title_id) {
  BuildReply out;
  if (r.user_index >= 4 && r.user_index != 0xFF) return out;  // X_E_INVALIDARG
  if (!logged_on) {
    out.code = kNotLoggedOn;
    return out;
  }
  uint64_t xuid = 0;
  if (r.user_index == 0xFF) {
    if (r.xuid == 0) return out;
    xuid = r.xuid;
  } else {
    if (!user_xuid) {
      out.code = kNotLoggedOn;
      return out;
    }
    xuid = *user_xuid;
  }
  if (r.server_path_length_ptr == 0) return out;
  char text[96];
  if (r.facility == kPerTitle) {
    if (r.info_ptr != 0 || r.info_size != 0 || file_name.empty()) return out;
    std::snprintf(text, sizeof text, "//title.%08x/t:%08x/", title_id, title_id);
  } else if (r.facility == kPerUserTitle) {
    if (r.info_ptr != 0 || r.info_size != 0 || file_name.empty()) return out;
    std::snprintf(text, sizeof text, "//tuser.%08x/u:%016llx/%08x/", title_id, static_cast<unsigned long long>(xuid),
                  title_id);
  } else {
    out.code = kInvalidFacility;  // the game-clip facility is not built here
    return out;
  }
  const std::u16string path = Widen(text) + file_name;
  if (r.server_path_ptr != 0) {
    const uint64_t size_bytes = (uint64_t(path.size()) + 1) * 2;
    if (length_in < size_bytes) return out;
    for (char16_t c : path) {
      out.path_bytes.push_back(uint8_t(c >> 8));
      out.path_bytes.push_back(uint8_t(c & 0xFF));
    }
    out.path_bytes.push_back(0);
    out.path_bytes.push_back(0);
  }
  out.path = path;
  out.length = uint32_t(path.size() + 1);
  out.code = kSuccess;
  return out;
}

Task DecodeTask(std::span<const uint8_t, kTaskSize> b) {
  Task t;
  t.marshalled_ptr = Get32(b, 0x18);
  t.marshalled_size = Get32(b, 0x1C);
  t.results_ptr = Get32(b, 0x2C);
  t.results_size = Get32(b, 0x30);
  return t;
}

std::optional<EnumRequest> DecodeEnum(std::span<const uint8_t> m) {
  if (m.size() < 8) return std::nullopt;
  EnumRequest e;
  e.user_index = Get32(m, 0);
  e.path_length = Get32(m, 4);
  const uint64_t path_end = 8 + uint64_t(e.path_length) * 2;
  if (path_end + 8 > m.size()) return std::nullopt;
  e.path = FromBigEndian(m.subspan(8, size_t(e.path_length) * 2), e.path_length);
  e.starting_index = Get32(m, size_t(path_end));
  e.max_results = Get32(m, size_t(path_end) + 4);
  return e;
}

EnumReply Enumerate(const std::optional<Task>& task, std::span<const uint8_t> marshalled) {
  EnumReply fail;  // X_E_INVALIDARG, nothing written
  if (!task || task->marshalled_ptr == 0) return fail;
  if (task->results_ptr == 0 || task->results_size == 0) return fail;
  const std::optional<EnumRequest> e = DecodeEnum(marshalled);
  if (!e) return fail;
  if (e->path_length > kMaxPath) return fail;
  if (e->path.empty()) return EnumReply{kInvalidPath, {}};
  if (e->max_results > kMaxResults || e->starting_index >= kMaxResults) return fail;
  if (task->results_size < kEnumResultsSize || (task->results_size - kEnumResultsSize) / kItemSize == 0) return fail;
  if (uint64_t(task->results_ptr) + task->results_size > 0x100000000ull) return fail;
  if (FacilityOf(e->path) != kPerTitle) return EnumReply{kFail, {}};
  std::vector<uint8_t> b(task->results_size, 0);
  Put32(b, 0, 0);                                         // total_num_items
  Put32(b, 4, 0);                                         // num_items_returned
  Put32(b, 8, task->results_ptr + kEnumResultsSize);      // items_ptr
  return EnumReply{kSuccess, std::move(b)};
}

Facility FacilityOf(const std::u16string& path) {
  if (path.starts_with(u"//xestats")) return kGameClip;
  if (path.starts_with(u"//title")) return kPerTitle;
  if (path.starts_with(u"//tuser")) return kPerUserTitle;
  return kInvalid;
}

std::string Ascii(const std::u16string& s) {
  std::string a;
  for (char16_t c : s) a += (c >= 0x20 && c < 0x7F) ? char(c) : '?';
  return a;
}

std::u16string FromBigEndian(std::span<const uint8_t> bytes, size_t max_chars) {
  std::u16string s;
  for (size_t i = 0; i + 1 < bytes.size() && s.size() < max_chars; i += 2) {
    const char16_t c = char16_t((uint16_t(bytes[i]) << 8) | bytes[i + 1]);
    if (c == 0) break;
    s += c;
  }
  return s;
}

}  // namespace doa4::rp::storage
