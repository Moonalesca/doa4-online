// The retail online proof's session answers (rp_session.h). Standard library only (with rp_rules.cpp for the address).
#include "rp_session.h"

#include <algorithm>

#include "rp_rules.h"
#include "rpo_addr.h"  // Task 14: HostForm::kPlayer (ValidNumber, XnAddrOf)

namespace doa4::rp::session {
namespace {

uint32_t Get32(const uint8_t* p) {
  return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | uint32_t(p[3]);
}
uint16_t Get16(const uint8_t* p) { return uint16_t(uint16_t(p[0]) << 8 | p[1]); }
uint64_t Get64(const uint8_t* p) { return uint64_t(Get32(p)) << 32 | Get32(p + 4); }
void Put32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t(v >> 16);
  p[2] = uint8_t(v >> 8);
  p[3] = uint8_t(v);
}
void Put64(uint8_t* p, uint64_t v) {
  Put32(p, uint32_t(v >> 32));
  Put32(p + 4, uint32_t(v));
}

constexpr char kUpper[] = "0123456789ABCDEF";
constexpr char kLower[] = "0123456789abcdef";

std::string Hex32(uint32_t v, const char* digits) {
  std::string s(8, '0');
  for (int i = 7; i >= 0; --i, v >>= 4) s[size_t(i)] = digits[v & 0xF];
  return s;
}
std::string HexBytes(const std::vector<uint8_t>& b) {
  std::string s;
  for (uint8_t x : b) {
    s += kUpper[x >> 4];
    s += kUpper[x & 0xF];
  }
  return s;
}
int Nibble(char c, const char* digits) {
  for (int i = 0; i < 16; ++i) {
    if (digits[i] == c) return i;
  }
  return -1;
}
// Exactly 8 hex digits of `digits`' case.
std::optional<uint32_t> ParseHex32(std::string_view s, const char* digits) {
  if (s.size() != 8) return std::nullopt;
  uint32_t v = 0;
  for (char c : s) {
    const int n = Nibble(c, digits);
    if (n < 0) return std::nullopt;
    v = v << 4 | uint32_t(n);
  }
  return v;
}
// Canonical decimal (digits only, no leading zero but the single 0), at most 0xFFFFFFFF.
std::optional<uint32_t> ParseDecimal(std::string_view s) {
  if (s.empty() || s.size() > 10 || (s.size() > 1 && s[0] == '0')) return std::nullopt;
  uint64_t v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return std::nullopt;
    v = v * 10 + uint64_t(c - '0');
  }
  if (v > 0xFFFFFFFFull) return std::nullopt;
  return uint32_t(v);
}

uint32_t Align8(uint32_t n) { return (n + 7u) & ~7u; }

constexpr std::string_view kCtxPrefix = "ctx_";
constexpr std::string_view kPropPrefix = "prop_";

}  // namespace

ContextRequest DecodeContext(std::span<const uint8_t, kContextRequestSize> b) {
  ContextRequest r;
  r.user_index = Get32(b.data());
  r.xuid = Get64(b.data() + 8);
  r.id = Get32(b.data() + 16);
  r.value = Get32(b.data() + 20);
  return r;
}

PropertyRequest DecodeProperty(std::span<const uint8_t, kPropertyRequestSize> b) {
  PropertyRequest r;
  r.user_index = Get32(b.data());
  r.xuid = Get64(b.data() + 8);
  r.id = Get32(b.data() + 16);
  r.size = Get32(b.data() + 20);
  r.data_ptr = Get32(b.data() + 24);
  return r;
}

std::optional<uint32_t> ValueSize(uint32_t id, uint32_t size) {
  const uint32_t type = id >> 28;
  if (type == 4 || type == 6) return std::nullopt;  // WSTRING, BINARY
  if (size == 4 || size == 8) return size;
  if (type == 0 || type == 1 || type == 5) return 4u;  // CONTEXT, INT32, FLOAT
  return 8u;
}

CreateRequest DecodeCreate(std::span<const uint8_t, kCreateRequestSize> b) {
  CreateRequest r;
  r.object = Get32(b.data());
  r.flags = Get32(b.data() + 4);
  r.public_slots = Get32(b.data() + 8);
  r.private_slots = Get32(b.data() + 12);
  r.user_index = Get32(b.data() + 16);
  r.info_ptr = Get32(b.data() + 20);
  r.nonce_ptr = Get32(b.data() + 24);
  return r;
}

uint64_t SessionId(uint64_t random) { return (uint64_t(0x80) << 56) | (random & 0x00FFFFFFFFFFFFFFull); }

std::array<uint8_t, 16> Key() {
  std::array<uint8_t, 16> k{};
  for (size_t i = 0; i < k.size(); ++i) k[i] = uint8_t(i);
  return k;
}

std::array<uint8_t, kInfoSize> InfoBytes(uint64_t id, int host_index, HostForm form) {
  std::array<uint8_t, kInfoSize> b{};
  Put64(b.data(), id);
  // Task 14: under kPlayer the host is a player number (rpo_addr.h W3 address); under kCopy the proof's copy record
  const std::array<uint8_t, 36> addr =
      form == HostForm::kPlayer ? rpo::XnAddrOf(uint32_t(host_index)) : XnAddrBytes(host_index);
  std::copy(addr.begin(), addr.end(), b.begin() + 8);
  const std::array<uint8_t, 16> key = Key();
  std::copy(key.begin(), key.end(), b.begin() + 44);
  return b;
}

std::array<uint8_t, 8> NonceBytes(uint64_t nonce) {
  std::array<uint8_t, 8> b{};
  Put64(b.data(), nonce);
  return b;
}

std::string IdText(uint64_t id) { return Hex32(uint32_t(id >> 32), kUpper) + Hex32(uint32_t(id), kUpper); }

meet::Record SessionRecord(int host_index, const CreateRequest& create, uint64_t nonce, const Settings& settings) {
  meet::Record r;
  r["host"] = std::to_string(host_index);
  r["flags"] = Hex32(create.flags, kUpper);
  r["public"] = std::to_string(create.public_slots);
  r["private"] = std::to_string(create.private_slots);
  r["open_public"] = std::to_string(create.public_slots);
  r["open_private"] = std::to_string(create.private_slots);
  r["filled_public"] = "0";
  r["filled_private"] = "0";
  r["nonce"] = IdText(nonce);
  size_t kept = 0;
  for (const auto& [id, value] : settings.contexts) {
    if (kept == kMaxSettings) break;
    r[std::string(kCtxPrefix) + Hex32(id, kLower)] = Hex32(value, kUpper);
    ++kept;
  }
  for (const auto& [id, value] : settings.properties) {
    if (kept == kMaxSettings) break;
    r[std::string(kPropPrefix) + Hex32(id, kLower)] = HexBytes(value);
    ++kept;
  }
  return r;
}

std::optional<Session> FromRecord(uint64_t id, const meet::Record& record, std::string& why, HostForm form) {
  why.clear();
  Session s;
  s.id = id;
  auto number = [&](const char* key, uint32_t& out) {
    const auto it = record.find(key);
    const std::optional<uint32_t> v = it == record.end() ? std::nullopt : ParseDecimal(it->second);
    if (!v) {
      if (why.empty()) why = std::string("key ") + key + (it == record.end() ? " missing" : " not a decimal number");
      return false;
    }
    out = *v;
    return true;
  };
  uint32_t host = 0;
  // Task 14: a copy index (1 or 2) under kCopy, a player number (rpo_addr.h ValidNumber) under kPlayer
  if (!number("host", host) || !(form == HostForm::kPlayer ? rpo::ValidNumber(host) : (host == 1 || host == 2))) {
    if (why.empty()) why = form == HostForm::kPlayer ? "key host not a player number" : "key host not 1 or 2";
    return std::nullopt;
  }
  s.host = int(host);
  if (!number("open_public", s.open_public) || !number("open_private", s.open_private) ||
      !number("filled_public", s.filled_public) || !number("filled_private", s.filled_private)) {
    return std::nullopt;
  }
  for (const auto& [key, value] : record) {
    const std::string_view k = key;
    if (k.starts_with(kCtxPrefix)) {
      const auto cid = ParseHex32(k.substr(kCtxPrefix.size()), kLower);
      const auto cv = ParseHex32(value, kUpper);
      if (!cid || !cv) {
        why = "key " + key + " not ctx_<8 lowercase hex>=<8 hex>";
        return std::nullopt;
      }
      s.contexts.emplace_back(*cid, *cv);
    } else if (k.starts_with(kPropPrefix)) {
      const auto pid = ParseHex32(k.substr(kPropPrefix.size()), kLower);
      std::vector<uint8_t> bytes;
      bool ok = pid.has_value() && (value.size() == 8 || value.size() == 16);
      for (size_t i = 0; ok && i < value.size(); i += 2) {
        const int hi = Nibble(value[i], kUpper), lo = Nibble(value[i + 1], kUpper);
        ok = hi >= 0 && lo >= 0;
        if (ok) bytes.push_back(uint8_t(hi << 4 | lo));
      }
      if (!ok) {
        why = "key " + key + " not prop_<8 lowercase hex>=<4 or 8 bytes in hex>";
        return std::nullopt;
      }
      s.properties.emplace_back(*pid, std::move(bytes));
    }
  }
  std::sort(s.contexts.begin(), s.contexts.end());
  std::sort(s.properties.begin(), s.properties.end());
  return s;
}

SearchRequest DecodeSearch(std::span<const uint8_t, kSearchRequestSize> b) {
  SearchRequest r;
  r.proc_index = Get32(b.data());
  r.user_index = Get32(b.data() + 4);
  r.num_results = Get32(b.data() + 8);
  r.num_props = Get16(b.data() + 12);
  r.num_ctx = Get16(b.data() + 14);
  r.props_ptr = Get32(b.data() + 16);
  r.ctx_ptr = Get32(b.data() + 20);
  r.results_size = Get32(b.data() + 24);
  r.results_ptr = Get32(b.data() + 28);
  return r;
}

SearchByIdRequest DecodeSearchById(std::span<const uint8_t, kSearchByIdRequestSize> b) {
  SearchByIdRequest r;
  r.user_index = Get32(b.data());
  r.sid = Get64(b.data() + 4);
  r.results_size = Get32(b.data() + 12);
  r.results_ptr = Get32(b.data() + 16);
  return r;
}

namespace {

SearchReply BuildSearchImpl(uint32_t num_results, uint32_t results_size, uint32_t results_ptr,
                            const std::vector<Session>& sessions, std::optional<int> own_index, HostForm form) {
  SearchReply reply;
  if (results_ptr == 0 || results_size < kHeaderSize ||
      uint64_t(results_ptr) + results_size > 0x100000000ull) {
    reply.code = kInvalidArg;
    return reply;
  }
  std::vector<const Session*> found;
  for (const Session& s : sessions) {
    if (own_index && s.host == *own_index) {
      ++reply.own;
    } else {
      found.push_back(&s);
    }
  }
  const size_t asked = std::min<size_t>(found.size(), num_results);
  reply.over_count = uint32_t(found.size() - asked);
  // The longest prefix of `asked` whose results array and blocks fit whole (64-bit sums: no wrap).
  auto end_for = [&](size_t k) {
    uint64_t end = kHeaderSize + uint64_t(kResultSize) * k;
    uint64_t at = (end + 7) & ~uint64_t(7);
    for (size_t i = 0; i < k; ++i) {
      const Session& s = *found[i];
      if (!s.contexts.empty()) {
        at = (at + 7) & ~uint64_t(7);
        at += uint64_t(kContextSize) * s.contexts.size();
        end = at;
      }
      if (!s.properties.empty()) {
        at = (at + 7) & ~uint64_t(7);
        at += uint64_t(kPropertySize) * s.properties.size();
        end = at;
      }
    }
    return end;
  };
  size_t k = asked;
  while (k > 0 && end_for(k) > results_size) --k;
  reply.no_room = uint32_t(asked - k);
  const uint64_t total = end_for(k);
  reply.bytes.assign(size_t(total), 0);
  uint8_t* out = reply.bytes.data();
  Put32(out, uint32_t(k));
  Put32(out + 4, results_ptr + kHeaderSize);
  uint32_t at = Align8(kHeaderSize + kResultSize * uint32_t(k));
  for (size_t i = 0; i < k; ++i) {
    const Session& s = *found[i];
    uint8_t* res = out + kHeaderSize + kResultSize * i;
    const std::array<uint8_t, kInfoSize> info = InfoBytes(s.id, s.host, form);
    std::copy(info.begin(), info.end(), res);
    Put32(res + 60, s.open_public);
    Put32(res + 64, s.open_private);
    Put32(res + 68, s.filled_public);
    Put32(res + 72, s.filled_private);
    Put32(res + 76, uint32_t(s.properties.size()));
    Put32(res + 80, uint32_t(s.contexts.size()));
    if (!s.contexts.empty()) {
      at = Align8(at);
      Put32(res + 88, results_ptr + at);
      for (const auto& [id, value] : s.contexts) {
        Put32(out + at, id);
        Put32(out + at + 4, value);
        at += kContextSize;
      }
    }
    if (!s.properties.empty()) {
      at = Align8(at);
      Put32(res + 84, results_ptr + at);
      for (const auto& [id, value] : s.properties) {
        Put32(out + at, id);
        out[at + 8] = uint8_t(id >> 28);  // X_USER_DATA type
        std::copy(value.begin(), value.begin() + std::min<size_t>(value.size(), 8), out + at + 16);
        at += kPropertySize;
      }
    }
    reply.ids.push_back(s.id);
  }
  reply.code = kSuccess;
  return reply;
}

}  // namespace

SearchReply BuildSearch(const SearchRequest& r, const std::vector<Session>& sessions, int own_index, HostForm form) {
  return BuildSearchImpl(r.num_results, r.results_size, r.results_ptr, sessions, own_index, form);
}

SearchReply BuildSearchById(const SearchByIdRequest& r, const std::optional<Session>& session, HostForm form) {
  std::vector<Session> list;
  if (session) {
    Session compact;
    compact.id = session->id;
    compact.host = session->host;
    compact.open_public = session->open_public;
    compact.open_private = session->open_private;
    compact.filled_public = session->filled_public;
    compact.filled_private = session->filled_private;
    for (const auto& [id, value] : session->contexts) {
      if (id == 3u || id == 4u || id == 5u || id == 0x0000800Au) {
        compact.contexts.emplace_back(id, value);
      }
    }
    for (const auto& [id, value] : session->properties) {
      if (id == 0x10000001u) {
        compact.properties.emplace_back(id, value);
      }
    }
    std::sort(compact.contexts.begin(), compact.contexts.end());
    std::sort(compact.properties.begin(), compact.properties.end());
    list.push_back(std::move(compact));
  }
  return BuildSearchImpl(1u, r.results_size, r.results_ptr, list, std::nullopt, form);
}

meet::Status Putter::Put(uint64_t id, const meet::Record& record) {
  uint64_t generation;
  {
    std::lock_guard<std::mutex> lock(mu_);
    generation = ++generation_;
    waiting_.reset();  // a newer hosted session replaces a waiting record
  }
  const meet::Status status = put_(id, record);  // no lock of the Putter held
  if (!status.ok) {
    std::lock_guard<std::mutex> lock(mu_);
    if (generation_ == generation) {  // no newer Put since
      Pending p;
      p.id = id;
      p.record = record;
      p.generation = generation;
      p.tries = 1;
      waiting_ = std::move(p);
    }
  }
  return status;
}

std::optional<Putter::Attempt> Putter::Step(uint32_t frame) {
  Pending p;
  {
    std::lock_guard<std::mutex> lock(mu_);
    if (!waiting_) return std::nullopt;
    if (waiting_->tried_at_step && uint32_t(frame - waiting_->last_frame) < kPutRetryFrames) return std::nullopt;
    waiting_->tried_at_step = true;
    waiting_->last_frame = frame;
    waiting_->tries += 1;
    p = *waiting_;
  }
  Attempt a;
  a.id = p.id;
  a.tries = p.tries;
  a.status = put_(p.id, p.record);  // no lock of the Putter held
  if (a.status.ok) {
    std::lock_guard<std::mutex> lock(mu_);
    if (waiting_ && waiting_->generation == p.generation) waiting_.reset();  // a newer record stays
  }
  return a;
}

bool Putter::Waiting() const {
  std::lock_guard<std::mutex> lock(mu_);
  return waiting_.has_value();
}

HostCreateAnswer AnswerHostCreate(int host_index, const CreateRequest& create, uint64_t random_id, uint64_t nonce,
                                  const Settings& settings, Putter& putter) {
  HostCreateAnswer a;
  a.code = kSuccess;
  a.id = SessionId(random_id);
  a.nonce = nonce;
  a.info = InfoBytes(a.id, host_index);
  a.nonce_bytes = NonceBytes(nonce);
  a.put = putter.Put(a.id, SessionRecord(host_index, create, nonce, settings));  // its result changes nothing above
  return a;
}

}  // namespace doa4::rp::session
