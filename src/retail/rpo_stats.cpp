// The player's own stats rows and the wire's stats write (rpo_stats.h). No SDK: the host test builds this file with
// rp_stats.cpp (the title table and the sum), rpo_wire.cpp and rpo_crypto.cpp.
#include "rpo_stats.h"

#include <cassert>
#include <chrono>
#include <cstdio>

#include "rp_stats.h"
#include "rpo_crypto.h"

namespace doa4::rpo::stats {

namespace pstats = doa4::rp::stats;

namespace {

enum class Kind { kFour, kEight, kNoValue, kRefused };

// The wire type and size of a game id's top four bits (the header's map).
Kind KindOf(uint32_t id, uint8_t* wire_type) {
  switch (id >> 28) {
    case 0:
    case 1:
    case 5:
      *wire_type = 1;
      return Kind::kFour;
    case 2:
    case 7:
      *wire_type = 2;
      return Kind::kEight;
    case 3:
      *wire_type = 3;
      return Kind::kEight;
    case 4:
    case 6:
      return Kind::kNoValue;
    default:
      return Kind::kRefused;
  }
}

// Exactly `digits` hex digits (either case) as an unsigned value, or none.
std::optional<uint64_t> HexValue(const std::string& text, size_t digits) {
  if (text.size() != digits) return std::nullopt;
  uint64_t v = 0;
  for (const char c : text) {
    uint64_t d;
    if (c >= '0' && c <= '9') {
      d = uint64_t(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      d = uint64_t(c - 'a' + 10);
    } else if (c >= 'A' && c <= 'F') {
      d = uint64_t(c - 'A' + 10);
    } else {
      return std::nullopt;
    }
    v = (v << 4) | d;
  }
  return v;
}

std::string LowerHex(uint64_t v, size_t digits) {
  char t[24];
  if (digits == 8) {
    std::snprintf(t, sizeof t, "%08x", unsigned(uint32_t(v)));
  } else {
    std::snprintf(t, sizeof t, "%016llx", static_cast<unsigned long long>(v));
  }
  return t;
}

// "p" and 8 hex digits -> the id.
std::optional<uint32_t> KeyId(const std::string& key) {
  if (key.size() != 9 || key[0] != 'p') return std::nullopt;
  const std::optional<uint64_t> v = HexValue(key.substr(1), 8);
  if (!v) return std::nullopt;
  return uint32_t(*v);
}

std::string Hex32(uint32_t v) { return LowerHex(v, 8); }

detail::StopHook& Hook() {
  static detail::StopHook hook;
  return hook;
}

}  // namespace

namespace detail {
void Stop(const std::string& what) {
  if (const StopHook& h = Hook(); h) {
    h(what);
    return;
  }
  (void)what;
  assert(false && "rpo::stats: stop and report (R34)");
}
void SetStopHookForTest(StopHook hook) { Hook() = std::move(hook); }
}  // namespace detail

std::optional<wire::Prop> ToWireProp(uint32_t view, uint32_t id, const std::string& hex) {
  uint8_t type = 0;
  const Kind kind = KindOf(id, &type);
  if (kind == Kind::kNoValue) return std::nullopt;
  if (kind == Kind::kRefused || (id & 0x0FFFF000u) != 0) {
    detail::Stop("stats: property p" + Hex32(id) + " has no wire id (R122)");
    return std::nullopt;
  }
  const size_t digits = kind == Kind::kFour ? 8 : 16;
  const std::optional<uint64_t> n = HexValue(hex, digits);
  if (!n) {
    detail::Stop("stats: property p" + Hex32(id) + " value is not " + std::to_string(digits) + " hex digits");
    return std::nullopt;
  }
  wire::Prop p;
  p.prop_id = uint16_t(((id >> 28) << 12) | (id & 0xFFFu));
  p.type = type;
  const pstats::TitleColumn* c = pstats::FindTitleProperty(view, id);
  p.op = (c && c->sum) ? 1 : 0;
  for (size_t i = 0; i < digits / 2; ++i) p.raw[i] = uint8_t(*n >> (8 * i));
  return p;
}

std::optional<std::pair<uint32_t, std::string>> FromWireProp(const wire::Prop& prop) {
  const uint32_t id = (uint32_t(prop.prop_id >> 12) << 28) | (prop.prop_id & 0xFFFu);
  uint8_t type = 0;
  const Kind kind = KindOf(id, &type);
  if (kind == Kind::kNoValue || kind == Kind::kRefused || prop.type != type) return std::nullopt;
  uint64_t n = 0;
  for (size_t i = 0; i < 8; ++i) n |= uint64_t(prop.raw[i]) << (8 * i);
  if (kind == Kind::kFour) {
    if ((n >> 32) != 0) return std::nullopt;
    return std::make_pair(id, LowerHex(n, 8));
  }
  return std::make_pair(id, LowerHex(n, 16));
}

void Views::Seed(const std::vector<wire::View>& views) {
  std::lock_guard<std::mutex> l(mu_);
  rows_.clear();
  for (const wire::View& v : views) {
    rp::meet::Record r;
    for (const wire::Prop& p : v.props) {
      if (const auto got = FromWireProp(p)) {
        r[pstats::PropertyKey(got->first)] = got->second;
      } else {
        ++counters_.seed_skipped;
      }
    }
    if (r.empty()) {
      rows_.erase(v.view_id);
    } else {
      rows_[v.view_id] = std::move(r);
    }
  }
}

std::optional<rp::meet::Record> Views::Read(uint32_t view) const {
  std::lock_guard<std::mutex> l(mu_);
  const auto it = rows_.find(view);
  if (it == rows_.end()) return std::nullopt;
  return it->second;
}

wire::StatsWrite Views::Apply(uint64_t xuid, const std::vector<std::pair<uint32_t, rp::meet::Record>>& views) {
  std::lock_guard<std::mutex> l(mu_);
  wire::StatsWrite w;
  w.xuid = xuid;
  if (!crypto::OsRandom(w.write_id)) {
    ++counters_.random_failures;
    const uint64_t a = ++fallback_ids_;
    const uint64_t b = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
    for (size_t i = 0; i < 8; ++i) {
      w.write_id[i] = uint8_t(a >> (8 * i));
      w.write_id[8 + i] = uint8_t(b >> (8 * i));
    }
  }
  for (const auto& [view, record] : views) {
    wire::View wv;
    wv.view_id = view;
    const rp::meet::Combine combine = pstats::SumCombine(view, nullptr);
    const auto row = rows_.find(view);
    const bool had_row = row != rows_.end();
    rp::meet::Record next = had_row ? row->second : rp::meet::Record{};
    for (const auto& [key, value] : record) {
      const std::optional<uint32_t> id = KeyId(key);
      if (!id) {
        ++counters_.left_out;
        detail::Stop("stats: record key " + key.substr(0, 16) + " is not a property key");
        continue;
      }
      uint8_t type = 0;
      if (KindOf(*id, &type) == Kind::kNoValue) continue;  // as the proof: no value, nothing stored
      const std::optional<wire::Prop> p = ToWireProp(view, *id, value);
      if (!p) {
        ++counters_.left_out;
        continue;
      }
      wv.props.push_back(*p);
      const auto old = next.find(key);
      const rp::meet::OldValue why = !had_row ? rp::meet::OldValue::kNoFile
                                     : old == next.end() ? rp::meet::OldValue::kNoKey
                                                         : rp::meet::OldValue::kHeld;
      const std::string old_value = old == next.end() ? std::string() : old->second;
      next[key] = combine(key, value, why, old_value);
    }
    if (wv.props.empty()) continue;
    rows_[view] = std::move(next);
    w.views.push_back(std::move(wv));
  }
  return w;
}

ViewsCounters Views::counters() const {
  std::lock_guard<std::mutex> l(mu_);
  return counters_;
}

void Views::Clear() {
  std::lock_guard<std::mutex> l(mu_);
  rows_.clear();
  counters_ = {};
  fallback_ids_ = 0;
}

}  // namespace doa4::rpo::stats
