// The retail online proof's stats read answer (rp_stats.h). Standard library only: the host test builds this file alone.
#include "rp_stats.h"

#include <algorithm>
#include <cstdio>

namespace doa4::rp::stats {
namespace {

uint32_t Get32(std::span<const uint8_t> b, size_t at) {
  return (uint32_t(b[at]) << 24) | (uint32_t(b[at + 1]) << 16) | (uint32_t(b[at + 2]) << 8) | uint32_t(b[at + 3]);
}
uint16_t Get16(std::span<const uint8_t> b, size_t at) { return uint16_t((uint16_t(b[at]) << 8) | b[at + 1]); }

void Put32(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
void Put64(std::vector<uint8_t>& b, size_t at, uint64_t v) {
  Put32(b, at, uint32_t(v >> 32));
  Put32(b, at + 4, uint32_t(v));
}

// WriteResults' bump allocator (fork: src/xenia/kernel/json/leaderboard_object_json.cc:25-65): offsets from the
// buffer's start, each block at the next multiple of 8.
class Allocator {
 public:
  explicit Allocator(uint32_t size) : size_(size) {}
  // The block's offset, or no value when it does not fit (or is empty).
  std::optional<size_t> Allocate(size_t size) {
    const size_t at = (offset_ + 7) & ~size_t(7);
    if (size == 0 || at + size > size_) return std::nullopt;
    offset_ = at + size;
    return at;
  }
  size_t Available(size_t size) const {
    const size_t at = (offset_ + 7) & ~size_t(7);
    return at >= size_ ? 0 : (size_ - at) / size;
  }

 private:
  size_t size_;
  size_t offset_ = 0;
};

}  // namespace

Request DecodeRequest(std::span<const uint8_t, kRequestSize> bytes) {
  Request r;
  r.title_id = Get32(bytes, 0);
  r.xuids_count = Get32(bytes, 4);
  r.xuids_ptr = Get32(bytes, 8);
  r.specs_count = Get32(bytes, 12);
  r.specs_ptr = Get32(bytes, 16);
  r.results_size = Get32(bytes, 20);
  r.results_ptr = Get32(bytes, 24);
  return r;
}

uint32_t CheckRequest(const Request& r, bool logged_on) {
  if (r.xuids_count == 0 || r.xuids_count > kMaxIds) return kInvalidArg;
  if (r.xuids_ptr == 0) return kInvalidArg;
  if (r.specs_ptr == 0) return kInvalidArg;
  if (r.specs_count == 0 || r.specs_count > kMaxSpecs) return kInvalidArg;
  if (r.results_ptr == 0) return kInvalidArg;
  if (!logged_on) return kNotLoggedOn;
  return kSuccess;
}

std::vector<uint64_t> DecodeIds(std::span<const uint8_t> bytes, uint32_t count) {
  std::vector<uint64_t> ids;
  for (uint32_t i = 0; i < count && size_t(i) * 8 + 8 <= bytes.size(); ++i) {
    ids.push_back((uint64_t(Get32(bytes, size_t(i) * 8)) << 32) | Get32(bytes, size_t(i) * 8 + 4));
  }
  return ids;
}

std::vector<View> DecodeSpecs(std::span<const uint8_t> bytes, uint32_t count) {
  std::vector<View> views;
  for (uint32_t i = 0; i < count && size_t(i + 1) * kSpecSize <= bytes.size(); ++i) {
    const size_t at = size_t(i) * kSpecSize;
    View v;
    v.id = Get32(bytes, at);
    const uint32_t n = std::min(Get32(bytes, at + 4), kMaxColumns);
    for (uint32_t c = 0; c < n; ++c) v.columns.push_back(Get16(bytes, at + 8 + 2 * size_t(c)));
    views.push_back(std::move(v));
  }
  return views;
}

std::optional<Shape> ShapeFor(bool skip_stats_read, bool skip_stats_rows) {
  if (skip_stats_read) return std::nullopt;
  return skip_stats_rows ? Shape::kNoRows : Shape::kRowPerId;
}

RowsSource EmptyRows() {
  return [](uint32_t, uint64_t) -> std::optional<StoredRow> { return std::nullopt; };
}

Reply BuildReply(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views, Shape shape,
                 const RowsSource& rows) {
  Reply fail;  // kInvalidArg, nothing written
  if (r.results_ptr == 0 || r.results_size < kResultsSize) return fail;
  if (uint64_t(r.results_ptr) + r.results_size > 0x100000000ull) return fail;  // the range would wrap
  std::vector<uint8_t> b(r.results_size, 0);
  Allocator a(r.results_size);
  const size_t header = *a.Allocate(kResultsSize);  // 0: the size was checked above
  if (views.empty()) return Reply{kSuccess, std::move(b)};
  const std::optional<size_t> view_at = a.Allocate(size_t(kViewSize) * views.size());
  if (!view_at) return fail;  // the views do not fit
  Put32(b, header, uint32_t(views.size()));
  Put32(b, header + 4, r.results_ptr + uint32_t(*view_at));
  for (size_t v = 0; v < views.size(); ++v) {
    struct Row {
      uint64_t id;
      StoredRow values;
    };
    std::vector<Row> list;
    for (const uint64_t id : ids) {
      if (const std::optional<StoredRow> s = rows ? rows(views[v].id, id) : std::nullopt) {
        list.push_back({id, *s});
      } else if (shape == Shape::kRowPerId) {
        list.push_back({id, StoredRow{}});
      }
    }
    const size_t at = *view_at + kViewSize * v;
    Put32(b, at, views[v].id);
    Put32(b, at + 4, 0);  // total_view_rows: an empty leaderboard
    const size_t count = std::min(list.size(), a.Available(kRowSize));  // the reference truncates rows
    Put32(b, at + 8, uint32_t(count));
    if (count == 0) continue;
    const size_t rows_at = *a.Allocate(kRowSize * count);  // fits: count <= Available
    Put32(b, at + 12, r.results_ptr + uint32_t(rows_at));
    for (size_t i = 0; i < count; ++i) {
      const size_t row = rows_at + kRowSize * i;
      Put64(b, row, list[i].id);
      Put32(b, row + 8, list[i].values.rank);
      Put64(b, row + 16, uint64_t(list[i].values.rating));
      // gamertag (+24), num_columns (+40) and columns_ptr (+44) stay 0
    }
  }
  return Reply{kSuccess, std::move(b)};
}

std::string Describe(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views) {
  char t[64];
  std::snprintf(t, sizeof t, "title=0x%08X ids=%zu [", r.title_id, ids.size());
  std::string s = t;
  for (size_t i = 0; i < ids.size(); ++i) {
    std::snprintf(t, sizeof t, "%s%016llX", i ? "," : "", static_cast<unsigned long long>(ids[i]));
    s += t;
  }
  std::snprintf(t, sizeof t, "] views=%zu", views.size());
  s += t;
  for (const View& v : views) {
    std::snprintf(t, sizeof t, " [0x%08X:", v.id);
    s += t;
    if (v.columns.empty()) s += '-';
    for (size_t c = 0; c < v.columns.size(); ++c) {
      std::snprintf(t, sizeof t, "%s%u", c ? "," : "", unsigned(v.columns[c]));
      s += t;
    }
    s += ']';
  }
  std::snprintf(t, sizeof t, " size=0x%X at=@%08X", r.results_size, r.results_ptr);
  s += t;
  return s;
}

// ---- Task 11: the read's rows from the store ----

namespace {

// Exactly 8 or 16 hex digits (either case) as a signed value: 16 digits as they are, 8 digits sign-extended.
std::optional<int64_t> StoredValue(const std::string& text) {
  if (text.size() != 8 && text.size() != 16) return std::nullopt;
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
  if (text.size() == 8) return int64_t(int32_t(uint32_t(v)));
  return int64_t(v);
}

// Canonical decimal digits (no sign, no leading zero but the single 0) within `max`, or no value.
std::optional<uint64_t> Decimal(std::string_view text, uint64_t max) {
  if (text.empty() || (text.size() > 1 && text[0] == '0')) return std::nullopt;
  uint64_t v = 0;
  for (const char c : text) {
    if (c < '0' || c > '9') return std::nullopt;
    const uint64_t d = uint64_t(c - '0');
    if (v > (max - d) / 10) return std::nullopt;  // v * 10 + d would pass max
    v = v * 10 + d;
  }
  return v;
}

// The hand key `rating`: an optional - before a non-zero canonical decimal, within int64_t.
std::optional<int64_t> HandRating(const std::string& text) {
  if (!text.empty() && text[0] == '-') {
    const std::optional<uint64_t> v = Decimal(std::string_view(text).substr(1), uint64_t(INT64_MAX) + 1);
    if (!v || *v == 0) return std::nullopt;  // "-0" is not canonical
    return *v == uint64_t(INT64_MAX) + 1 ? INT64_MIN : -int64_t(*v);
  }
  const std::optional<uint64_t> v = Decimal(text, uint64_t(INT64_MAX));
  if (!v) return std::nullopt;
  return int64_t(*v);
}

const std::string* Find(const meet::Record& record, const std::string& key) {
  const auto it = record.find(key);
  return it == record.end() ? nullptr : &it->second;
}

}  // namespace

std::optional<StoredRow> RowFromRecord(uint32_t view, const meet::Record& record) {
  std::optional<StoredRow> row;
  for (const RatingProperty& r : kRatingProperty) {
    if (r.view != view) continue;
    if (const std::string* text = Find(record, PropertyKey(r.property))) {
      if (const std::optional<int64_t> v = StoredValue(*text)) row = StoredRow{1, *v};
    }
    break;
  }
  const std::string* rank_text = Find(record, "rank");
  const std::string* rating_text = Find(record, "rating");
  const std::optional<uint64_t> rank = rank_text ? Decimal(*rank_text, UINT32_MAX) : std::nullopt;
  const std::optional<int64_t> rating = rating_text ? HandRating(*rating_text) : std::nullopt;
  if (!row && !rank && !rating) return std::nullopt;
  if (!row) row = StoredRow{1, 0};
  if (rank) row->rank = uint32_t(*rank);
  if (rating) row->rating = *rating;
  return row;
}

RowsSource StoreRows(ReadRecord read, std::vector<StoredHit>* hits, std::vector<StoredMiss>* misses) {
  return [read = std::move(read), hits, misses](uint32_t view, uint64_t id) -> std::optional<StoredRow> {
    if (!read) return std::nullopt;
    meet::StatsMiss miss = meet::StatsMiss::kNone;
    const std::optional<meet::Record> record = read(id, view, &miss);
    if (!record) {
      if (misses && (miss == meet::StatsMiss::kMalformed || miss == meet::StatsMiss::kUnreadable)) {
        misses->push_back({view, id, miss});
      }
      return std::nullopt;
    }
    const std::optional<StoredRow> row = RowFromRecord(view, *record);
    if (row && hits) hits->push_back({view, id, *row});
    return row;
  };
}

std::string DescribeStored(const std::vector<StoredHit>& hits, std::string_view none_why,
                           const std::vector<StoredMiss>& misses) {
  std::string s;
  char t[96];
  if (hits.empty()) {
    s = none_why.empty() ? " from_store=none" : " from_store=none (" + std::string(none_why) + ")";
  } else {
    s = " from_store=[";
    for (size_t i = 0; i < hits.size(); ++i) {
      std::snprintf(t, sizeof t, "%s0x%08X:%016llX rank=%u rating=%lld", i ? ", " : "", hits[i].view,
                    static_cast<unsigned long long>(hits[i].id), unsigned(hits[i].row.rank),
                    static_cast<long long>(hits[i].row.rating));
      s += t;
    }
    s += "]";
  }
  if (misses.empty()) return s;
  s += " bad_files=[";
  for (size_t i = 0; i < misses.size(); ++i) {
    std::snprintf(t, sizeof t, "%s0x%08X:%016llX %s", i ? ", " : "", misses[i].view,
                  static_cast<unsigned long long>(misses[i].id),
                  misses[i].why == meet::StatsMiss::kMalformed ? "malformed" : "unreadable");
    s += t;
  }
  return s + "]";
}

// ---- Task 11: the stats write and flush ----

WriteRequest DecodeWriteRequest(std::span<const uint8_t, kWriteRequestSize> bytes) {
  WriteRequest r;
  r.obj = Get32(bytes, 0);
  r.xuid = (uint64_t(Get32(bytes, 8)) << 32) | Get32(bytes, 12);  // +4 is padding: the xuid is 8-aligned
  r.num_views = Get32(bytes, 16);
  r.views_ptr = Get32(bytes, 20);
  return r;
}

uint32_t TakenViews(uint32_t asked) { return std::min(asked, kMaxWriteViews); }
uint32_t TakenProperties(uint32_t asked) { return std::min(asked, kMaxViewProperties); }

std::vector<WriteView> DecodeWriteViews(std::span<const uint8_t> bytes, uint32_t asked) {
  std::vector<WriteView> views;
  const uint32_t n = TakenViews(asked);
  for (uint32_t i = 0; i < n && size_t(i + 1) * kWriteViewSize <= bytes.size(); ++i) {
    const size_t at = size_t(i) * kWriteViewSize;
    views.push_back(WriteView{Get32(bytes, at), Get32(bytes, at + 4), Get32(bytes, at + 8)});
  }
  return views;
}

uint32_t ValueSize(uint32_t id) {
  switch (id >> 28) {
    case 4:  // WSTRING
    case 6:  // BINARY
      return 0;
    case 0:  // CONTEXT
    case 1:  // INT32
    case 5:  // FLOAT
      return 4;
    default:  // INT64, DOUBLE, DATETIME and the undefined types (fork: user_data.h:184-190)
      return 8;
  }
}

std::vector<Property> DecodeProperties(std::span<const uint8_t> bytes, uint32_t asked) {
  std::vector<Property> properties;
  const uint32_t n = TakenProperties(asked);
  for (uint32_t i = 0; i < n && size_t(i + 1) * kPropertySize <= bytes.size(); ++i) {
    const size_t at = size_t(i) * kPropertySize;
    Property p;
    p.id = Get32(bytes, at);
    p.type_byte = bytes[at + 8];
    const uint32_t size = ValueSize(p.id);
    p.value.assign(bytes.begin() + ptrdiff_t(at + 16), bytes.begin() + ptrdiff_t(at + 16 + size));
    properties.push_back(std::move(p));
  }
  return properties;
}

std::string PropertyKey(uint32_t id) {
  char t[16];
  std::snprintf(t, sizeof t, "p%08x", id);
  return t;
}

namespace {
std::string LowerHex(std::span<const uint8_t> bytes) {
  static const char kDigits[] = "0123456789abcdef";
  std::string s;
  for (const uint8_t b : bytes) {
    s += kDigits[b >> 4];
    s += kDigits[b & 0xF];
  }
  return s;
}
}  // namespace

meet::Record ViewRecord(const std::vector<Property>& properties) {
  meet::Record record;
  for (const Property& p : properties) {
    if (!p.value.empty()) record[PropertyKey(p.id)] = LowerHex(p.value);
  }
  return record;
}

std::string NotStoredWhy(uint64_t xuid, const meet::Record& record) {
  if (xuid == 0) return "xuid 0: the reference stores nothing for it";
  if (record.empty()) return "no stored property";
  return {};
}

namespace {

std::string Code(uint32_t code, std::string_view why) {
  char t[32];
  std::snprintf(t, sizeof t, " -> 0x%x", code);
  return why.empty() ? std::string(t) : std::string(t) + " (" + std::string(why) + ")";
}

// "raw=<48 hex> obj=@<8 hex> xuid=<16 hex> views=<asked>" for a request, "raw=-" without one.
std::string RequestText(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, WriteRequest* decoded) {
  if (!raw) return "raw=-";
  const WriteRequest r = DecodeWriteRequest(*raw);
  if (decoded) *decoded = r;
  char t[96];
  std::snprintf(t, sizeof t, " obj=@%08X xuid=%016llX views=%u", r.obj, static_cast<unsigned long long>(r.xuid),
                r.num_views);
  return "raw=" + LowerHex(*raw) + t;
}

}  // namespace

std::string WriteLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t views_taken,
                      uint32_t started, uint32_t code, std::string_view why) {
  WriteRequest r;
  std::string s = "stand-in stats_write: " + RequestText(raw, &r);
  char t[64];
  if (raw) {
    std::snprintf(t, sizeof t, " taken=%u at=@%08X", views_taken, r.views_ptr);
    s += t;
  }
  std::snprintf(t, sizeof t, " started=%u", started);
  return s + t + Code(code, why);
}

std::string WriteViewLine(uint64_t xuid, const WriteView& view, const std::vector<Property>& properties,
                          const StoreResult& store) {
  char t[160];
  std::snprintf(t, sizeof t, "stand-in stats_write view: xuid=%016llX view=0x%08X properties=%u taken=%u at=@%08X [",
                static_cast<unsigned long long>(xuid), view.id, view.properties_count,
                TakenProperties(view.properties_count), view.properties_ptr);
  std::string s = t;
  for (size_t i = 0; i < properties.size(); ++i) {
    const Property& p = properties[i];
    if (i) s += ", ";
    s += PropertyKey(p.id) + ":" + std::to_string(p.id >> 28) + "=";
    if (p.value.empty()) {
      s += "not-stored";
      continue;
    }
    s += LowerHex(p.value);
    const uint32_t type = p.id >> 28;
    if (type == 1 && p.value.size() == 4) {
      s += " (" + std::to_string(int32_t(Get32(p.value, 0))) + ")";
    } else if (type == 2 && p.value.size() == 8) {
      s += " (" + std::to_string(int64_t((uint64_t(Get32(p.value, 0)) << 32) | Get32(p.value, 4))) + ")";
    }
  }
  s += "] store=";
  switch (store.kind) {
    case StoreResult::Kind::kStored:
      return s + (store.replaced_malformed ? "stored (replaced a malformed file)" : "stored");
    case StoreResult::Kind::kRefused:
      return s + "refused (" + store.reason + ")";
    case StoreResult::Kind::kOff:
      return s + "off (no store)";
    case StoreResult::Kind::kNotAttempted:
      break;
  }
  return s + "not attempted (" + store.reason + ")";
}

// Task 11 fix round (S1, R148 (1)): the raw bytes and the object only. The game writes only the object (+0) into its
// 24-byte flush request; the other bytes are stack left-overs, so no xuid, view count or address is decoded from them.
std::string FlushLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t started,
                      uint32_t code, std::string_view why) {
  std::string s = "stand-in stats_flush: ";
  char t[64];
  if (raw) {
    std::snprintf(t, sizeof t, " obj=@%08X", DecodeWriteRequest(*raw).obj);
    s += "raw=" + LowerHex(*raw) + t;
  } else {
    s += "raw=-";
  }
  std::snprintf(t, sizeof t, " started=%u", started);
  return s + t + Code(code, why);
}

}  // namespace doa4::rp::stats
