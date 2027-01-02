// Local-only Easy Mode leaderboards implementation (doa4_easy_leaderboard.h).
#include "doa4_easy_leaderboard.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <limits>
#include <mutex>

namespace doa4::easy_lb {

namespace {

constexpr uint8_t kFileMagic[8] = {'D', 'O', 'A', '4', 'E', 'Z', 'L', '1'};
constexpr uint32_t kFileVersion = 1u;
constexpr size_t kFileHeaderSize = 20u;  // 8 magic + 4 version + 4 payload_size + 4 fnv1a_32
constexpr size_t kMaxFileBytes = 2u * 1024u * 1024u;
constexpr size_t kMaxGamertagLen = 15u;
constexpr size_t kMaxPropsPerEntry = 16u;
constexpr size_t kMaxKeyLen = 16u;
constexpr size_t kMaxValLen = 32u;

std::mutex g_mu;
std::filesystem::path g_storage_dir;
bool g_loaded = false;
Store g_store;

void AppendU8(std::vector<uint8_t>& out, uint8_t v) { out.push_back(v); }

void AppendLe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(uint8_t(v & 0xFFu));
  out.push_back(uint8_t((v >> 8) & 0xFFu));
  out.push_back(uint8_t((v >> 16) & 0xFFu));
  out.push_back(uint8_t((v >> 24) & 0xFFu));
}

void AppendLe64(std::vector<uint8_t>& out, uint64_t v) {
  for (int i = 0; i < 8; ++i) out.push_back(uint8_t((v >> (i * 8)) & 0xFFu));
}

uint32_t Fnv1a32(std::span<const uint8_t> data) {
  uint32_t h = 2166136261u;
  for (uint8_t b : data) {
    h ^= b;
    h *= 16777619u;
  }
  return h;
}

class Reader {
 public:
  explicit Reader(std::span<const uint8_t> buf) : buf_(buf) {}
  size_t Remaining() const { return buf_.size() - pos_; }

  bool ReadU8(uint8_t& out) {
    if (Remaining() < 1u) return false;
    out = buf_[pos_++];
    return true;
  }
  bool ReadLe32(uint32_t& out) {
    if (Remaining() < 4u) return false;
    out = uint32_t(buf_[pos_]) | (uint32_t(buf_[pos_ + 1]) << 8) | (uint32_t(buf_[pos_ + 2]) << 16) |
          (uint32_t(buf_[pos_ + 3]) << 24);
    pos_ += 4u;
    return true;
  }
  bool ReadLe64(uint64_t& out) {
    if (Remaining() < 8u) return false;
    out = 0;
    for (int i = 0; i < 8; ++i) out |= uint64_t(buf_[pos_ + i]) << (i * 8);
    pos_ += 8u;
    return true;
  }
  bool ReadString(size_t len, std::string& out) {
    if (Remaining() < len) return false;
    out.assign(reinterpret_cast<const char*>(buf_.data() + pos_), len);
    pos_ += len;
    return true;
  }

 private:
  std::span<const uint8_t> buf_;
  size_t pos_ = 0;
};

int HexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
  if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
  return -1;
}

bool ParseHexU64(std::string_view hex, size_t expected_len, uint64_t& out) {
  if (hex.size() != expected_len) return false;
  uint64_t v = 0;
  for (char c : hex) {
    const int d = HexDigit(c);
    if (d < 0) return false;
    v = (v << 4) | uint64_t(d);
  }
  out = v;
  return true;
}

std::string SanitizeGamertag(std::string_view raw) {
  std::string out;
  out.reserve(kMaxGamertagLen);
  for (unsigned char c : raw) {
    if (c < 0x20u || c > 0x7Eu) continue;
    if (c == ' ' && out.empty()) continue;
    out.push_back(char(c));
    if (out.size() == kMaxGamertagLen) break;
  }
  while (!out.empty() && out.back() == ' ') out.pop_back();
  return out.empty() ? std::string("Player") : out;
}

std::string_view RatingKeyForEasyView(uint32_t view_id) {
  switch (view_id) {
    case kViewTimeAttackSingle:
    case kViewTimeAttackTag:
    case kViewTimeAttackTagAll:
      return "p20000006";
    case kViewSurvivalSingle:
    case kViewSurvivalTag:
      return "p20000007";
    default:
      return {};
  }
}

std::optional<int64_t> ExtractRating(uint32_t view_id, const rp::meet::Record& record) {
  const std::string_view key = RatingKeyForEasyView(view_id);
  if (key.empty()) return std::nullopt;
  const auto it = record.find(std::string(key));
  if (it == record.end()) return std::nullopt;
  uint64_t raw = 0;
  if (!ParseHexU64(it->second, 16u, raw)) return std::nullopt;
  return static_cast<int64_t>(raw);
}

std::optional<rpo::wire::Prop> RecordPropToWire(const std::string& key, const std::string& val) {
  if (key.size() != 9u || key[0] != 'p') return std::nullopt;
  uint64_t id64 = 0;
  if (!ParseHexU64(std::string_view(key).substr(1), 8u, id64)) return std::nullopt;
  const uint32_t id = uint32_t(id64);
  if ((id & 0x0FFFF000u) != 0u) return std::nullopt;
  const uint32_t top = id >> 28;
  uint8_t wire_type = 0;
  size_t hex_len = 0;
  if (top == 0u || top == 1u || top == 5u) {
    wire_type = 1u;
    hex_len = 8u;
  } else if (top == 2u || top == 7u) {
    wire_type = 2u;
    hex_len = 16u;
  } else if (top == 3u) {
    wire_type = 3u;
    hex_len = 16u;
  } else {
    return std::nullopt;
  }
  uint64_t num = 0;
  if (!ParseHexU64(val, hex_len, num)) return std::nullopt;
  rpo::wire::Prop p;
  p.prop_id = uint16_t((top << 12) | (id & 0xFFFu));
  p.op = 0u;
  p.type = wire_type;
  p.raw.fill(0u);
  const size_t nbytes = (wire_type == 1u) ? 4u : 8u;
  for (size_t i = 0; i < nbytes; ++i) p.raw[i] = uint8_t((num >> (i * 8)) & 0xFFu);
  return p;
}

bool EntryBetter(const Entry& a, const Entry& b) {
  if (a.rating != b.rating) return a.rating > b.rating;
  return a.entry_id < b.entry_id;
}

std::filesystem::path StoragePathLocked() {
  if (g_storage_dir.empty()) return {};
  return g_storage_dir / kFileName;
}

void EnsureLoadedLocked() {
  if (g_loaded) return;
  g_loaded = true;
  const std::filesystem::path path = StoragePathLocked();
  if (path.empty()) return;
  std::ifstream in(path, std::ios::binary | std::ios::ate);
  if (!in.is_open()) return;
  const std::streampos end = in.tellg();
  if (end <= 0 || static_cast<size_t>(end) > kMaxFileBytes) return;
  in.seekg(0, std::ios::beg);
  std::vector<uint8_t> raw(static_cast<size_t>(end));
  in.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(raw.size()));
  if (!in || static_cast<size_t>(in.gcount()) != raw.size()) return;
  g_store.Deserialize(raw);
}

bool SaveBytesAtomically(const std::filesystem::path& path, std::span<const uint8_t> data) {
  if (path.empty()) return false;
  std::error_code ec;
  if (!path.parent_path().empty()) {
    std::filesystem::create_directories(path.parent_path(), ec);
    if (ec) return false;
  }
  std::filesystem::path tmp = path;
  tmp += ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    out.flush();
    if (!out.good()) {
      out.close();
      std::filesystem::remove(tmp, ec);
      return false;
    }
  }
  std::filesystem::rename(tmp, path, ec);
  if (ec) {
    std::error_code rm_ec;
    std::filesystem::remove(path, rm_ec);
    ec.clear();
    std::filesystem::rename(tmp, path, ec);
    if (ec) {
      std::filesystem::remove(tmp, rm_ec);
      return false;
    }
  }
  return true;
}

}  // namespace

const char16_t* EasyPillLabel(bool all_stages) {
  return all_stages ? u"Easy (All / Local)" : u"Easy (Local)";
}

bool Store::RecordRun(uint32_t view_id, std::string_view gamertag, const rp::meet::Record& record,
                      uint32_t* out_rank) {
  if (!IsEasyView(view_id)) return false;
  const std::optional<int64_t> rating = ExtractRating(view_id, record);
  if (!rating) return false;

  auto& entries = boards_[view_id];
  if (entries.size() >= kMaxEntriesPerView && *rating <= entries.back().rating) {
    return false;
  }

  Entry e;
  e.entry_id = ++next_entry_id_;
  e.rating = *rating;
  e.gamertag = SanitizeGamertag(gamertag);
  e.record = record;

  entries.push_back(std::move(e));
  std::sort(entries.begin(), entries.end(), EntryBetter);
  if (entries.size() > kMaxEntriesPerView) {
    entries.resize(kMaxEntriesPerView);
  }

  for (size_t i = 0; i < entries.size(); ++i) {
    if (entries[i].entry_id == next_entry_id_) {
      last_written_[view_id] = next_entry_id_;
      if (out_rank) *out_rank = uint32_t(i + 1u);
      return true;
    }
  }
  return false;
}

std::optional<rp::meet::Record> Store::ReadForStatsRead(uint32_t view_id, bool threshold_check) const {
  if (!IsEasyView(view_id)) return std::nullopt;
  const auto it = boards_.find(view_id);
  if (it == boards_.end() || it->second.empty()) return std::nullopt;
  const auto& entries = it->second;
  if (threshold_check) {
    if (entries.size() < kMaxEntriesPerView) return std::nullopt;
    return entries.back().record;
  }
  return entries.front().record;
}

std::optional<rpo::wire::BoardPage> Store::BuildBoardPage(uint32_t view_id, uint32_t type, uint64_t pivot,
                                                          uint32_t rows, uint64_t own_xuid,
                                                          bool prefer_last_written) const {
  if (!IsEasyView(view_id)) return std::nullopt;
  const auto it = boards_.find(view_id);
  if (it == boards_.end() || it->second.empty()) return std::nullopt;
  const auto& entries = it->second;
  const uint32_t total = uint32_t(entries.size());

  const uint32_t clamped_rows =
      std::clamp<uint32_t>(rows, 1u, static_cast<uint32_t>(rpo::wire::kMaxBoardRows));

  size_t highlight_idx = 0u;
  if (prefer_last_written) {
    if (const auto lit = last_written_.find(view_id); lit != last_written_.end()) {
      for (size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].entry_id == lit->second) {
          highlight_idx = i;
          break;
        }
      }
    }
  }

  uint32_t start_rank = 0u;
  if (type == 0u) {
    const uint32_t own_rank = uint32_t(highlight_idx + 1u);
    start_rank = ((own_rank - 1u) / clamped_rows) * clamped_rows + 1u;
  } else if (type == 1u || type == 2u) {
    start_rank = (pivot == 0u) ? 1u : uint32_t(std::min<uint64_t>(pivot, std::numeric_limits<uint32_t>::max()));
  } else {
    return std::nullopt;
  }
  if (start_rank == 0u || start_rank > total) return std::nullopt;

  rpo::wire::BoardPage page;
  page.view_id = view_id;
  page.rating_prop = RatingPropForEasyView(view_id);
  page.total = total;

  const uint32_t start_idx = start_rank - 1u;
  const uint32_t end_idx = std::min<uint32_t>(total, start_idx + clamped_rows);
  page.rows.reserve(end_idx - start_idx);
  for (uint32_t idx = start_idx; idx < end_idx; ++idx) {
    const Entry& e = entries[idx];
    rpo::wire::BoardRow row;
    row.rank = idx + 1u;
    row.xuid = (idx == highlight_idx) ? own_xuid : (kSyntheticXuidBase | e.entry_id);
    row.name = e.gamertag;
    for (const auto& [k, v] : e.record) {
      if (const auto wp = RecordPropToWire(k, v)) {
        row.props.push_back(*wp);
      }
    }
    page.rows.push_back(std::move(row));
  }
  return page;
}

std::vector<Entry> Store::EntriesFor(uint32_t view_id) const {
  const auto it = boards_.find(view_id);
  if (it == boards_.end()) return {};
  return it->second;
}

void Store::Clear() {
  next_entry_id_ = 0;
  boards_.clear();
  last_written_.clear();
}

std::vector<uint8_t> Store::Serialize() const {
  std::vector<uint8_t> payload;
  AppendLe64(payload, next_entry_id_);

  uint32_t non_empty_views = 0;
  for (const auto& [view_id, entries] : boards_) {
    if (IsEasyView(view_id) && !entries.empty()) ++non_empty_views;
  }
  AppendLe32(payload, non_empty_views);

  for (const auto& [view_id, entries] : boards_) {
    if (!IsEasyView(view_id) || entries.empty()) continue;
    const size_t count = std::min(entries.size(), kMaxEntriesPerView);
    AppendLe32(payload, view_id);
    AppendLe32(payload, uint32_t(count));
    for (size_t i = 0; i < count; ++i) {
      const Entry& e = entries[i];
      AppendLe64(payload, e.entry_id);
      AppendLe64(payload, static_cast<uint64_t>(e.rating));
      const size_t tag_len = std::min(e.gamertag.size(), kMaxGamertagLen);
      AppendU8(payload, uint8_t(tag_len));
      payload.insert(payload.end(), e.gamertag.begin(), e.gamertag.begin() + std::ptrdiff_t(tag_len));

      std::vector<std::pair<std::string_view, std::string_view>> props;
      props.reserve(e.record.size());
      for (const auto& [k, v] : e.record) {
        if (k.size() <= kMaxKeyLen && v.size() <= kMaxValLen && props.size() < kMaxPropsPerEntry) {
          props.emplace_back(k, v);
        }
      }
      AppendU8(payload, uint8_t(props.size()));
      for (const auto& [k, v] : props) {
        AppendU8(payload, uint8_t(k.size()));
        payload.insert(payload.end(), k.begin(), k.end());
        AppendU8(payload, uint8_t(v.size()));
        payload.insert(payload.end(), v.begin(), v.end());
      }
    }
  }

  std::vector<uint8_t> out;
  out.reserve(kFileHeaderSize + payload.size());
  out.insert(out.end(), std::begin(kFileMagic), std::end(kFileMagic));
  AppendLe32(out, kFileVersion);
  AppendLe32(out, uint32_t(payload.size()));
  AppendLe32(out, Fnv1a32(payload));
  out.insert(out.end(), payload.begin(), payload.end());
  return out;
}

bool Store::Deserialize(std::span<const uint8_t> bytes) {
  if (bytes.size() < kFileHeaderSize || bytes.size() > kMaxFileBytes) return false;
  if (std::memcmp(bytes.data(), kFileMagic, sizeof(kFileMagic)) != 0) return false;

  Reader hdr(bytes.subspan(sizeof(kFileMagic), kFileHeaderSize - sizeof(kFileMagic)));
  uint32_t version = 0, payload_size = 0, expected_crc = 0;
  if (!hdr.ReadLe32(version) || !hdr.ReadLe32(payload_size) || !hdr.ReadLe32(expected_crc)) return false;
  if (version != kFileVersion) return false;
  if (kFileHeaderSize + size_t(payload_size) != bytes.size()) return false;

  const std::span<const uint8_t> payload = bytes.subspan(kFileHeaderSize, payload_size);
  if (Fnv1a32(payload) != expected_crc) return false;

  Reader r(payload);
  uint64_t next_id = 0;
  uint32_t view_count = 0;
  if (!r.ReadLe64(next_id) || !r.ReadLe32(view_count)) return false;
  if (view_count > kEasyViews.size()) return false;

  std::map<uint32_t, std::vector<Entry>> parsed_boards;
  uint64_t max_seen_id = next_id;
  for (uint32_t vi = 0; vi < view_count; ++vi) {
    uint32_t view_id = 0, entry_count = 0;
    if (!r.ReadLe32(view_id) || !r.ReadLe32(entry_count)) return false;
    if (!IsEasyView(view_id) || entry_count > kMaxEntriesPerView) return false;
    if (parsed_boards.contains(view_id)) return false;

    std::vector<Entry> entries;
    entries.reserve(entry_count);
    for (uint32_t ei = 0; ei < entry_count; ++ei) {
      Entry e;
      uint64_t rating_u64 = 0;
      uint8_t tag_len = 0, prop_count = 0;
      if (!r.ReadLe64(e.entry_id) || !r.ReadLe64(rating_u64) || !r.ReadU8(tag_len)) return false;
      if (tag_len > kMaxGamertagLen) return false;
      std::string raw_tag;
      if (!r.ReadString(tag_len, raw_tag)) return false;
      e.rating = static_cast<int64_t>(rating_u64);
      e.gamertag = SanitizeGamertag(raw_tag);

      if (!r.ReadU8(prop_count) || prop_count > kMaxPropsPerEntry) return false;
      for (uint8_t pi = 0; pi < prop_count; ++pi) {
        uint8_t klen = 0, vlen = 0;
        std::string k, v;
        if (!r.ReadU8(klen) || klen > kMaxKeyLen || !r.ReadString(klen, k)) return false;
        if (!r.ReadU8(vlen) || vlen > kMaxValLen || !r.ReadString(vlen, v)) return false;
        e.record[std::move(k)] = std::move(v);
      }
      if (e.entry_id > max_seen_id) max_seen_id = e.entry_id;
      entries.push_back(std::move(e));
    }
    std::sort(entries.begin(), entries.end(), EntryBetter);
    parsed_boards[view_id] = std::move(entries);
  }
  if (r.Remaining() != 0u) return false;

  next_entry_id_ = max_seen_id;
  boards_ = std::move(parsed_boards);
  last_written_.clear();
  return true;
}

void SetStorageDir(std::filesystem::path dir) {
  std::lock_guard<std::mutex> lock(g_mu);
  g_storage_dir = std::move(dir);
  g_loaded = false;
  g_store.Clear();
}

std::filesystem::path StoragePath() {
  std::lock_guard<std::mutex> lock(g_mu);
  return StoragePathLocked();
}

bool RecordRun(uint32_t view_id, std::string_view gamertag, const rp::meet::Record& record, uint32_t* out_rank) {
  std::vector<uint8_t> encoded;
  std::filesystem::path path;
  bool recorded = false;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    EnsureLoadedLocked();
    recorded = g_store.RecordRun(view_id, gamertag, record, out_rank);
    if (recorded) {
      path = StoragePathLocked();
      if (!path.empty()) encoded = g_store.Serialize();
    }
  }
  if (recorded && !path.empty() && !encoded.empty()) {
    SaveBytesAtomically(path, encoded);
  }
  return recorded;
}

std::optional<rp::meet::Record> ReadForStatsRead(uint32_t view_id, bool threshold_check) {
  std::lock_guard<std::mutex> lock(g_mu);
  EnsureLoadedLocked();
  return g_store.ReadForStatsRead(view_id, threshold_check);
}

std::optional<rpo::wire::BoardPage> BuildBoardPage(uint32_t view_id, uint32_t type, uint64_t pivot, uint32_t rows,
                                                   uint64_t own_xuid, bool prefer_last_written) {
  std::lock_guard<std::mutex> lock(g_mu);
  EnsureLoadedLocked();
  return g_store.BuildBoardPage(view_id, type, pivot, rows, own_xuid, prefer_last_written);
}

void ResetGlobalForTest() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_storage_dir.clear();
  g_loaded = false;
  g_store.Clear();
}

}  // namespace doa4::easy_lb
