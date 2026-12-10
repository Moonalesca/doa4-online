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
  return [](uint32_t, uint64_t, const std::vector<uint16_t>&) -> std::optional<StoredRow> { return std::nullopt; };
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
  uint32_t rows_cut = 0, columns_cut = 0;
  for (size_t v = 0; v < views.size(); ++v) {
    struct Row {
      uint64_t id;
      StoredRow values;
    };
    std::vector<Row> list;
    for (const uint64_t id : ids) {
      if (const std::optional<StoredRow> s = rows ? rows(views[v].id, id, views[v].columns) : std::nullopt) {
        list.push_back({id, *s});
      } else if (shape == Shape::kRowPerId) {
        list.push_back({id, StoredRow{}});
      }
    }
    const size_t at = *view_at + kViewSize * v;
    Put32(b, at, views[v].id);
    Put32(b, at + 4, 0);  // total_view_rows: an empty leaderboard
    const size_t count = std::min(list.size(), a.Available(kRowSize));  // the reference truncates rows
    rows_cut += uint32_t(list.size() - count);
    Put32(b, at + 8, uint32_t(count));
    if (count == 0) continue;
    const size_t rows_at = *a.Allocate(kRowSize * count);  // fits: count <= Available
    Put32(b, at + 12, r.results_ptr + uint32_t(rows_at));
    // Task 11 cols round: one column array per row that has columns, after all of the view's rows, in row order; a
    // row whose array does not fit keeps none, and the allocator does not move (fork: leaderboard_object_json.cc:398-411)
    std::vector<std::optional<size_t>> columns_at(count);
    for (size_t i = 0; i < count; ++i) {
      if (list[i].values.columns.empty()) continue;
      columns_at[i] = a.Allocate(kColumnSize * list[i].values.columns.size());
      if (!columns_at[i]) ++columns_cut;
    }
    for (size_t i = 0; i < count; ++i) {
      const size_t row = rows_at + kRowSize * i;
      Put64(b, row, list[i].id);
      Put32(b, row + 8, list[i].values.rank);
      Put64(b, row + 16, uint64_t(list[i].values.rating));
      // the gamertag (+24): the row's name as ASCII, at most kMaxGamertag bytes, the rest of its 16 bytes 0 (real online
      // Task 16b, a board page's row; the proof's rows have no name: 16 zeros as before)
      const std::string& name = list[i].values.name;
      for (size_t c = 0; c < name.size() && c < kMaxGamertag; ++c) b[row + 24 + c] = uint8_t(name[c]);
      // num_columns (+40) and columns_ptr (+44) stay 0 for a row without columns (:439-441)
      if (!columns_at[i]) continue;
      const std::vector<Column>& cols = list[i].values.columns;
      Put32(b, row + 40, uint32_t(cols.size()));
      Put32(b, row + 44, r.results_ptr + uint32_t(*columns_at[i]));
      for (size_t c = 0; c < cols.size(); ++c) {
        const size_t col = *columns_at[i] + kColumnSize * c;
        b[col] = uint8_t(cols[c].id >> 8);  // column_id, 16-bit (+0)
        b[col + 1] = uint8_t(cols[c].id);
        b[col + 8] = cols[c].type;          // X_USER_DATA's type (+8)
        Put64(b, col + 16, cols[c].value);  // and its value union (+16)
      }
    }
  }
  return Reply{kSuccess, std::move(b), rows_cut, columns_cut};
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

bool InTitleTable(uint32_t view) {
  const auto match = [&](const TitleColumn& c) { return c.view == view; };
  return std::any_of(kTitleColumns.begin(), kTitleColumns.end(), match) ||
         std::any_of(kCustomTitleColumns.begin(), kCustomTitleColumns.end(), match);
}

const TitleColumn* FindTitleColumn(uint32_t view, uint16_t column) {
  for (const TitleColumn& c : kTitleColumns) {
    if (c.view == view && c.column == column) return &c;
  }
  for (const TitleColumn& c : kCustomTitleColumns) {
    if (c.view == view && c.column == column) return &c;
  }
  return nullptr;
}

const AnsweredColumn* FindAnsweredColumn(uint32_t view, uint16_t column) {
  for (const AnsweredColumn& a : kAnsweredColumns) {
    if (a.view == view && a.column == column) return &a;
  }
  return nullptr;
}

// M1 session identity round (R298): {rank=1} for the one view whose answered column is the reset box's mark
std::optional<meet::Record> MadeUpOwnRecord(uint32_t view) {
  if (view != 0x0000000D) return std::nullopt;
  return meet::Record{{"rank", "1"}};
}

const TitleColumn* FindTitleProperty(uint32_t view, uint32_t property) {
  for (const TitleColumn& c : kTitleColumns) {
    if (c.view == view && c.property == property) return &c;
  }
  for (const TitleColumn& c : kCustomTitleColumns) {
    if (c.view == view && c.property == property) return &c;
  }
  return nullptr;
}

namespace {
// The record's value of a property as a signed integer (StoredValue), or no value when it does not hold it as 8 or 16
// hex digits.
std::optional<int64_t> HeldValue(const meet::Record& record, uint32_t property) {
  const std::string* text = Find(record, PropertyKey(property));
  return text ? StoredValue(*text) : std::nullopt;
}
}  // namespace

std::optional<StoredRow> RowFromRecord(uint32_t view, const meet::Record& record,
                                       const std::vector<uint16_t>& columns, bool answered) {
  std::optional<StoredRow> row;
  const auto held_prop = [&](const TitleColumn& c) {
    return c.view == view && HeldValue(record, c.property).has_value();
  };
  if (std::any_of(kTitleColumns.begin(), kTitleColumns.end(), held_prop) ||
      std::any_of(kCustomTitleColumns.begin(), kCustomTitleColumns.end(), held_prop)) {
    const TitleColumn* rating = FindTitleColumn(view, kRatingColumn);
    const std::optional<int64_t> v = rating ? HeldValue(record, rating->property) : std::nullopt;
    row = StoredRow{1, v.value_or(0)};
  }
  const std::string* rank_text = Find(record, "rank");
  const std::string* rating_text = Find(record, "rating");
  const std::optional<uint64_t> rank = rank_text ? Decimal(*rank_text, UINT32_MAX) : std::nullopt;
  const std::optional<int64_t> rating = rating_text ? HandRating(*rating_text) : std::nullopt;
  if (!row && !rank && !rating) return std::nullopt;
  if (!row) row = StoredRow{1, 0};
  if (rank) row->rank = uint32_t(*rank);
  if (rating) row->rating = *rating;
  // Task 11 cols round: the asked columns, in the order asked
  for (const uint16_t id : columns) {
    const bool system = id == kRankColumn || id == kRatingColumn || id == kGamertagColumn;
    const TitleColumn* c = system ? nullptr : FindTitleColumn(view, id);
    const uint32_t prop_type = c ? c->property >> 28 : 0;
    if (!c || prop_type == 4 || prop_type == 6) {  // not the view's, a system id, or a string or binary (never a column)
      row->left_out.push_back(id);
      continue;
    }
    // Context-ID stats columns (0x00000005 Flag, 0x00000006 Character, 0x00000007 Tag Partner) carry
    // X_USER_DATA_TYPE::INT32 (1) in X_USER_STATS_COLUMN: DOA4's property templates write them with type 1 and
    // stats_GetColumnValue (0x824443F0) only reads types 1 (INT32) and 2 (INT64), returning 0 for type 0 (CONTEXT).
    const uint8_t type = prop_type == 0 ? 1 : uint8_t(prop_type);
    const std::optional<int64_t> v = HeldValue(record, c->property);
    const auto encoded = [&](int64_t x) {  // a 4-byte type's value in the first 4 bytes of the 8, the rest zero
      return ValueSize(c->property) == 4 ? uint64_t(uint32_t(x)) << 32 : uint64_t(x);
    };
    // Task 11 mark round (R159): a column the stand-in answers, whatever the record holds; marked for the log unless
    // the record already holds that value with the property's own length (nothing replaced)
    if (const AnsweredColumn* a = answered ? FindAnsweredColumn(view, id) : nullptr) {
      const std::string* text = Find(record, PropertyKey(c->property));
      const bool held = text && text->size() == size_t(ValueSize(c->property)) * 2 && v && *v == a->value;
      row->columns.push_back(Column{id, type, encoded(a->value), false, !held});
      continue;
    }
    if (!v) {  // absent, or present with a value that is not 8 or 16 hex digits (marked for the log)
      row->columns.push_back(Column{id, kTypeUnset, 0, Find(record, PropertyKey(c->property)) != nullptr});
    } else if (ValueSize(c->property) == 4) {
      row->columns.push_back(Column{id, type, uint64_t(uint32_t(*v)) << 32});
    } else {
      row->columns.push_back(Column{id, type, uint64_t(*v)});
    }
  }
  return row;
}

RowsSource StoreRows(ReadRecord read, std::vector<StoredHit>* hits, std::vector<StoredMiss>* misses,
                     StoreOutcome* outcome) {
  if (outcome) *outcome = StoreOutcome::kAnswer;
  return [read = std::move(read), hits, misses, outcome](uint32_t view, uint64_t id,
                                                         const std::vector<uint16_t>& columns) -> std::optional<StoredRow> {
    if (!read) return std::nullopt;
    meet::StatsMiss miss = meet::StatsMiss::kNone;
    const std::optional<meet::Record> record = read(id, view, &miss);
    if (!record) {
      // B4: only a file that could not be read may read differently at a later frame
      if (outcome && miss == meet::StatsMiss::kUnreadable) *outcome = StoreOutcome::kUnreadableRetry;
      if (misses && (miss == meet::StatsMiss::kMalformed || miss == meet::StatsMiss::kUnreadable)) {
        misses->push_back({view, id, miss});
      }
      return std::nullopt;
    }
    const std::optional<StoredRow> row = RowFromRecord(view, *record, columns);
    if (row && hits) hits->push_back({view, id, *row});
    return row;
  };
}

namespace {
// One column for the read line: "<id>:<type>=<value>", "<id>:unset" or "<id>:bad"; "(stand-in)" appended to a column
// the stand-in answered in place of what the record held (Column::answered).
std::string ColumnText(const Column& c) {
  char t[64];
  const uint32_t high = uint32_t(c.value >> 32);
  switch (c.type) {
    case kTypeUnset:
      std::snprintf(t, sizeof t, c.bad ? "%u:bad" : "%u:unset", unsigned(c.id));
      break;
    case 0:
      std::snprintf(t, sizeof t, "%u:0=%u", unsigned(c.id), high);
      break;
    case 1:
      std::snprintf(t, sizeof t, "%u:1=%d", unsigned(c.id), int(int32_t(high)));
      break;
    case 2:
      std::snprintf(t, sizeof t, "%u:2=%lld", unsigned(c.id), static_cast<long long>(int64_t(c.value)));
      break;
    default:
      std::snprintf(t, sizeof t, "%u:%u=0x%016llx", unsigned(c.id), unsigned(c.type),
                    static_cast<unsigned long long>(c.value));
      break;
  }
  return c.answered ? std::string(t) + "(stand-in)" : std::string(t);
}
}  // namespace

std::string DescribeStored(const std::vector<StoredHit>& hits, std::string_view none_why,
                           const std::vector<StoredMiss>& misses) {
  std::string s;
  char t[96];
  if (hits.empty()) {
    s = none_why.empty() ? " from_store=none" : " from_store=none (" + std::string(none_why) + ")";
  } else {
    s = " from_store=[";
    for (size_t i = 0; i < hits.size(); ++i) {
      std::snprintf(t, sizeof t, "%s0x%08X:%016llX rank=%u rating=%lld columns=[", i ? ", " : "", hits[i].view,
                    static_cast<unsigned long long>(hits[i].id), unsigned(hits[i].row.rank),
                    static_cast<long long>(hits[i].row.rating));
      s += t;
      const StoredRow& row = hits[i].row;
      for (size_t c = 0; c < row.columns.size(); ++c) s += (c ? ", " : "") + ColumnText(row.columns[c]);
      s += "]";
      if (!row.left_out.empty()) {
        s += " left_out=[";
        for (size_t c = 0; c < row.left_out.size(); ++c) s += (c ? ", " : "") + std::to_string(row.left_out[c]);
        s += "]";
      }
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

std::string DescribeCut(const Reply& reply) {
  if (reply.rows_cut == 0 && reply.columns_cut == 0) return {};
  return " cut=[rows " + std::to_string(reply.rows_cut) + ", column arrays " + std::to_string(reply.columns_cut) + "]";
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
// Exactly `digits` hex digits (either case) as an unsigned value, or no value.
std::optional<uint64_t> HexDigits(std::string_view text, size_t digits) {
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

// " (<signed decimal>)" for a type 1 property's value of 8 hex digits or a type 2 property's of 16, else "".
std::string TypedDecimal(uint32_t id, const std::string& hex) {
  const uint32_t type = id >> 28;
  if (type == 1) {
    if (const std::optional<uint64_t> v = HexDigits(hex, 8)) return " (" + std::to_string(int32_t(uint32_t(*v))) + ")";
  } else if (type == 2) {
    if (const std::optional<uint64_t> v = HexDigits(hex, 16)) return " (" + std::to_string(int64_t(*v)) + ")";
  }
  return {};
}
}  // namespace

std::optional<std::string> AddHex(std::string_view old, std::string_view written) {
  if (written.size() != 8 && written.size() != 16) return std::nullopt;
  const std::optional<uint64_t> a = HexDigits(old, written.size());
  const std::optional<uint64_t> b = HexDigits(written, written.size());
  if (!a || !b) return std::nullopt;
  char t[24];
  if (written.size() == 8) {
    std::snprintf(t, sizeof t, "%08x", unsigned(uint32_t(uint32_t(*a) + uint32_t(*b))));  // wraps at 32 bits
  } else {
    std::snprintf(t, sizeof t, "%016llx", static_cast<unsigned long long>(*a + *b));  // wraps at 64 bits
  }
  return std::string(t);
}

meet::Combine SumCombine(uint32_t view, std::vector<SumNote>* notes) {
  return [view, notes](const std::string& key, const std::string& written, meet::OldValue why,
                       const std::string& old) -> std::string {
    if (key.size() != 9 || key[0] != 'p') return written;
    const std::optional<uint64_t> property = HexDigits(std::string_view(key).substr(1), 8);
    if (!property) return written;
    const TitleColumn* c = FindTitleProperty(view, uint32_t(*property));
    if (!c || !c->sum) return written;
    SumNote note{uint32_t(*property), written, written, SumCase::kAdded};
    switch (why) {
      case meet::OldValue::kNoFile:
        note.why = SumCase::kNoFile;
        break;
      case meet::OldValue::kNoKey:
        note.why = SumCase::kNoKey;
        break;
      case meet::OldValue::kMalformedFile:
        note.why = SumCase::kReplacedMalformed;
        break;
      case meet::OldValue::kHeld:
        if (const std::optional<std::string> total = AddHex(old, written)) {
          note.stored = *total;
        } else {
          note.why = SumCase::kBadOld;
        }
        break;
    }
    if (notes) notes->push_back(note);
    return note.stored;
  };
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
                          const StoreResult& store, const std::vector<SumNote>& sums) {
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
    s += LowerHex(p.value) + TypedDecimal(p.id, LowerHex(p.value));
    // Task 11 cols round: a summed property's stored total, only when the store stored the record
    if (store.kind != StoreResult::Kind::kStored) continue;
    // a property id written twice in one view: the store keeps (and sums) only the last copy, so only it shows a total
    if (std::any_of(properties.begin() + ptrdiff_t(i) + 1, properties.end(),
                    [&](const Property& later) { return later.id == p.id; })) {
      continue;
    }
    const auto note = std::find_if(sums.begin(), sums.end(), [&](const SumNote& n) { return n.property == p.id; });
    if (note == sums.end()) continue;
    s += " total=" + note->stored + TypedDecimal(p.id, note->stored);
    switch (note->why) {
      case SumCase::kAdded:
        break;
      case SumCase::kNoFile:
        s += " restarted (no file)";
        break;
      case SumCase::kNoKey:
        s += " restarted (no key)";
        break;
      case SumCase::kReplacedMalformed:
        s += " restarted (replaced a malformed file)";
        break;
      case SumCase::kBadOld:
        s += " restarted (old value not " + std::to_string(note->written.size()) + " hex digits)";
        break;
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
    case StoreResult::Kind::kOnline:  // real online Task 16a (R127): never "stored" or "off" under online
      return s + (store.reason.empty() ? std::string("queued") : "not kept (" + store.reason + ")");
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
