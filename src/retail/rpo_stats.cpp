// The player's own stats rows and the wire's stats write (rpo_stats.h). No SDK: the host test builds this file with
// rp_stats.cpp (the title table and the sum), rpo_wire.cpp and rpo_crypto.cpp.
#include "rpo_stats.h"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <memory>

#include "rp_stats.h"
#include "rpo_crypto.h"
#include "rpo_identity.h"  // Task 16b: SanitiseName (Boards::Put)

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

// ======== Boards (Task 16b; rpo_stats.h) ========

std::optional<uint16_t> WirePropId(uint32_t id) {
  uint8_t type = 0;
  const Kind kind = KindOf(id, &type);
  if (kind == Kind::kNoValue || kind == Kind::kRefused || (id & 0x0FFFF000u) != 0) return std::nullopt;
  return uint16_t(((id >> 28) << 12) | (id & 0xFFFu));
}

std::optional<uint16_t> RatingPropOf(uint32_t view) {
  const pstats::TitleColumn* c = pstats::FindTitleColumn(view, pstats::kRatingColumn);
  if (!c) return std::nullopt;
  return WirePropId(c->property);
}

BoardAsk AskFor(uint32_t type, uint64_t pivot, uint32_t rows, const std::vector<pstats::View>& views) {
  BoardAsk a;
  if (type == 3) {  // BY_RATING: no wire mode
    a.reason = "by rating";
    return a;
  }
  if (views.size() != 1) {
    a.reason = "specs not 1";
    return a;
  }
  const uint32_t view = views[0].id;
  if (std::find(kVoteTotalViews.begin(), kVoteTotalViews.end(), view) != kVoteTotalViews.end()) {
    a.reason = "vote totals";
    return a;
  }
  if (!pstats::FindTitleColumn(view, pstats::kRatingColumn)) {
    a.reason = "no rating column";
    return a;
  }
  if (!RatingPropOf(view)) {
    a.reason = "no wire rating";
    return a;
  }
  BoardKey k;
  k.view = view;
  k.rows = uint8_t(std::min<uint32_t>(rows, uint32_t(wire::kMaxBoardRows)));
  if (type == 0) {  // by id: the page around the pivot's player
    k.mode = kModeAround;
    k.xuid = pivot;
  } else {  // 1 (rank), 2 (rank per spec): from the pivot's rank (rp_enum.h CheckRequest refuses a type above 3)
    k.mode = kModeFromRank;
    k.start_rank = pivot > UINT32_MAX ? UINT32_MAX : uint32_t(pivot);
  }
  a.key = k;
  return a;
}

namespace {
// Stale by the header's rule: marked, or an unsigned age of kBoardFreshMs or more.
bool StaleAt(bool marked, uint32_t stamp, uint32_t now_ms) { return marked || uint32_t(now_ms - stamp) >= kBoardFreshMs; }
}  // namespace

std::optional<wire::BoardPage> Boards::Get(const BoardKey& key, uint32_t now_ms) const {
  std::lock_guard<std::mutex> l(mu_);
  for (const Page& p : pages_) {
    if (p.key == key) {
      if (StaleAt(p.stale, p.stamp, now_ms)) return std::nullopt;
      return p.page;
    }
  }
  return std::nullopt;
}

bool Boards::Stale(const BoardKey& key, uint32_t now_ms) const {
  std::lock_guard<std::mutex> l(mu_);
  for (const Page& p : pages_) {
    if (p.key == key) return StaleAt(p.stale, p.stamp, now_ms);
  }
  return true;
}

bool Boards::Held(const BoardKey& key) const {
  std::lock_guard<std::mutex> l(mu_);
  return std::any_of(pages_.begin(), pages_.end(), [&](const Page& p) { return p.key == key; });
}

bool Boards::Put(const BoardKey& key, wire::BoardPage page, uint32_t now_ms, std::string* why) {
  // before the lock: pure functions of the key and the page (no call out under the mutex)
  const std::optional<uint16_t> rating = RatingPropOf(key.view);
  for (wire::BoardRow& r : page.rows) r.name = SanitiseName(r.name);
  std::lock_guard<std::mutex> l(mu_);
  if (page.view_id != key.view || !rating || page.rating_prop != *rating) {
    ++counters_.dropped;
    if (why) *why = "mismatch";
    return false;
  }
  // fix round 1 (R2): the server ranks from 1
  if (std::any_of(page.rows.begin(), page.rows.end(), [](const wire::BoardRow& r) { return r.rank == 0; })) {
    ++counters_.dropped;
    if (why) *why = "rank 0";
    return false;
  }
  ++counters_.puts;
  // fix round 1 (F1): a write of the view pending, or a fetch sent at an older generation: stored stale
  const auto flight = std::find_if(flying_.begin(), flying_.end(), [&](const Flight& f) { return f.key == key; });
  const uint32_t gen = gen_[key.view];
  const bool stale = pending_[key.view] != 0 || (flight != flying_.end() && flight->gen != gen);
  if (stale) ++counters_.stale_puts;
  for (Page& p : pages_) {
    if (p.key == key) {
      p.page = std::move(page);
      p.stamp = now_ms;
      p.stale = stale;
      return true;
    }
  }
  if (pages_.size() >= kMaxBoardPages) {  // the oldest stamp: the largest unsigned age at now
    const auto oldest = std::max_element(pages_.begin(), pages_.end(), [now_ms](const Page& a, const Page& b) {
      return uint32_t(now_ms - a.stamp) < uint32_t(now_ms - b.stamp);
    });
    pages_.erase(oldest);
    ++counters_.evicted;
  }
  pages_.push_back(Page{key, std::move(page), now_ms, stale});
  return true;
}

// M1 B3 (R314): called with mu_ held
void Boards::ClearFateLocked(const BoardKey& key) {
  failed_.erase(std::remove(failed_.begin(), failed_.end(), key), failed_.end());
  sent_.erase(std::remove_if(sent_.begin(), sent_.end(), [&](const SentTime& s) { return s.key == key; }), sent_.end());
}

bool Boards::Want(const BoardKey& key) {
  std::lock_guard<std::mutex> l(mu_);
  const bool known = std::find(wants_.begin(), wants_.end(), key) != wants_.end() ||
                     std::any_of(flying_.begin(), flying_.end(), [&](const Flight& f) { return f.key == key; });
  if (known || wants_.size() >= kMaxBoardWants) {
    ++counters_.wants_refused;
    return false;
  }
  wants_.push_back(key);
  ClearFateLocked(key);  // M1 B3: a new fetch: the last drop and send time no longer describe it
  return true;
}

WantResult Boards::WantFirst(const BoardKey& key) {
  std::lock_guard<std::mutex> l(mu_);
  if (std::any_of(flying_.begin(), flying_.end(), [&](const Flight& f) { return f.key == key; })) {
    return WantResult::kInFlight;
  }
  const auto it = std::find(wants_.begin(), wants_.end(), key);
  if (it != wants_.end()) {  // already wanted (and counted): to the front
    std::rotate(wants_.begin(), it, it + 1);
    return WantResult::kPromoted;
  }
  if (wants_.size() >= kMaxBoardWants) {
    ++counters_.wants_refused;
    return WantResult::kRefusedFull;
  }
  wants_.insert(wants_.begin(), key);
  ClearFateLocked(key);
  return WantResult::kQueued;
}

std::optional<BoardKey> Boards::NextWant(uint32_t now_ms) {
  std::lock_guard<std::mutex> l(mu_);
  // fix round 2 (D1, R164): the first wanted key whose view has no own write pending; a held key keeps its place
  const auto it = std::find_if(wants_.begin(), wants_.end(), [&](const BoardKey& w) {
    const auto p = pending_.find(w.view);
    return p == pending_.end() || p->second == 0;
  });
  if (it == wants_.end()) return std::nullopt;
  const BoardKey k = *it;
  wants_.erase(it);
  flying_.push_back(Flight{k, gen_[k.view]});  // F1: the view's generation at send
  // M1 B3: the send time (a want cleared the key's old one; bounded: the oldest forgotten first)
  sent_.erase(std::remove_if(sent_.begin(), sent_.end(), [&](const SentTime& s) { return s.key == k; }), sent_.end());
  if (sent_.size() >= kMaxBoardPages) sent_.erase(sent_.begin());
  sent_.push_back(SentTime{k, now_ms});
  return k;
}

void Boards::Done(const BoardKey& key, bool dropped) {
  std::lock_guard<std::mutex> l(mu_);
  flying_.erase(std::remove_if(flying_.begin(), flying_.end(), [&](const Flight& f) { return f.key == key; }),
                flying_.end());
  // M1 B3: a drop is kFailed until the next accepted Want or WantFirst (bounded: the oldest forgotten first)
  if (dropped && std::find(failed_.begin(), failed_.end(), key) == failed_.end()) {
    if (failed_.size() >= kMaxBoardPages) failed_.erase(failed_.begin());
    failed_.push_back(key);
  }
}

FetchFate Boards::Fate(const BoardKey& key) const {
  std::lock_guard<std::mutex> l(mu_);
  if (std::any_of(flying_.begin(), flying_.end(), [&](const Flight& f) { return f.key == key; })) {
    return FetchFate::kInFlight;
  }
  if (std::find(wants_.begin(), wants_.end(), key) != wants_.end()) {
    const auto p = pending_.find(key.view);
    return p != pending_.end() && p->second != 0 ? FetchFate::kWaitingWrite : FetchFate::kWanted;  // R164's hold
  }
  if (std::find(failed_.begin(), failed_.end(), key) != failed_.end()) return FetchFate::kFailed;
  return FetchFate::kNone;
}

std::optional<uint32_t> Boards::SentAt(const BoardKey& key) const {
  std::lock_guard<std::mutex> l(mu_);
  for (const SentTime& s : sent_) {
    if (s.key == key) return s.at;
  }
  return std::nullopt;
}

void Boards::MarkStale(uint32_t view) {
  std::lock_guard<std::mutex> l(mu_);
  for (Page& p : pages_) {
    if (p.key.view == view) p.stale = true;
  }
  ++gen_[view];  // F1: a fetch in flight now was sent before the mark
}

void Boards::WriteQueued(uint32_t view) {
  std::lock_guard<std::mutex> l(mu_);
  for (Page& p : pages_) {
    if (p.key.view == view) p.stale = true;
  }
  ++gen_[view];
  ++pending_[view];
  ++counters_.writes_queued;
}

void Boards::WriteAcked(uint32_t view) {
  std::lock_guard<std::mutex> l(mu_);
  uint32_t& n = pending_[view];
  if (n != 0) --n;
  ++gen_[view];  // F1: a fetch sent before this ACK may have been answered before the server applied the write
  ++counters_.writes_acked;
}

uint32_t Boards::PendingWrites(uint32_t view) const {
  std::lock_guard<std::mutex> l(mu_);
  const auto it = pending_.find(view);
  return it == pending_.end() ? 0 : it->second;
}

size_t Boards::InFlight() const {
  std::lock_guard<std::mutex> l(mu_);
  return flying_.size();
}

size_t Boards::Pages() const {
  std::lock_guard<std::mutex> l(mu_);
  return pages_.size();
}

BoardsCounters Boards::counters() const {
  std::lock_guard<std::mutex> l(mu_);
  return counters_;
}

void Boards::Clear() {
  std::lock_guard<std::mutex> l(mu_);
  pages_.clear();
  wants_.clear();
  flying_.clear();
  gen_.clear();
  pending_.clear();
  failed_.clear();  // M1 B3
  sent_.clear();
  counters_ = {};
}

GuestPage GuestRows(const wire::BoardPage& page, uint32_t* skipped) {
  struct Kept {
    uint64_t xuid;
    uint32_t rank;
    std::string name;
    rp::meet::Record record;
  };
  auto kept = std::make_shared<std::vector<Kept>>();
  auto used = std::make_shared<std::vector<bool>>(page.rows.size(), false);
  GuestPage g;
  for (const wire::BoardRow& r : page.rows) {
    Kept k{r.xuid, r.rank, r.name, {}};
    for (const wire::Prop& p : r.props) {
      if (const auto got = FromWireProp(p)) {
        k.record[pstats::PropertyKey(got->first)] = got->second;
      } else if (skipped) {
        ++*skipped;
      }
    }
    g.ids.push_back(r.xuid);
    kept->push_back(std::move(k));
  }
  const uint32_t view = page.view_id;
  g.rows = [kept, used, view](uint32_t asked_view, uint64_t id,
                              const std::vector<uint16_t>& columns) -> std::optional<pstats::StoredRow> {
    if (asked_view != view) return std::nullopt;
    for (size_t i = 0; i < kept->size(); ++i) {
      const Kept& k = (*kept)[i];
      if (k.xuid != id || (*used)[i]) continue;
      (*used)[i] = true;
      // fix round 1 (R1): another player's server data: no stand-in answered column
      std::optional<pstats::StoredRow> row = pstats::RowFromRecord(view, k.record, columns, false);
      if (!row) row = pstats::StoredRow{};
      row->rank = k.rank;
      row->name = k.name;
      return row;
    }
    return std::nullopt;
  };
  return g;
}

}  // namespace doa4::rpo::stats
