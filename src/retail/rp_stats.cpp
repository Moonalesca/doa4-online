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

}  // namespace doa4::rp::stats
