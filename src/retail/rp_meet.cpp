// The retail online proof's meeting store (rp_meet.h). Standard library only: the host test builds this file alone.
#include "rp_meet.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <exception>
#include <fstream>
#include <random>
#include <thread>

namespace doa4::rp::meet {
namespace fs = std::filesystem;

namespace {

const char* const kHex = "0123456789ABCDEF";

std::string IdText(uint64_t id) {
  std::string s(16, '0');
  for (int i = 15; i >= 0; --i, id >>= 4) s[size_t(i)] = kHex[id & 0xF];
  return s;
}
std::string ViewText(uint32_t view) {
  std::string s(8, '0');
  for (int i = 7; i >= 0; --i, view >>= 4) s[size_t(i)] = kHex[view & 0xF];
  return s;
}
int HexDigit(wchar_t c) {  // uppercase only
  if (c >= L'0' && c <= L'9') return int(c - L'0');
  if (c >= L'A' && c <= L'F') return int(c - L'A' + 10);
  return -1;
}
// `name` is exactly <digits uppercase hex digits><ext> (ext may be empty); the value, or none.
std::optional<uint64_t> ParseName(const fs::path::string_type& name, size_t digits, const wchar_t* ext) {
  const size_t ext_len = std::char_traits<wchar_t>::length(ext);
  if (name.size() != digits + ext_len) return std::nullopt;
  uint64_t v = 0;
  for (size_t i = 0; i < digits; ++i) {
    const int d = HexDigit(wchar_t(name[i]));
    if (d < 0) return std::nullopt;
    v = (v << 4) | uint64_t(d);
  }
  for (size_t i = 0; i < ext_len; ++i) {
    if (wchar_t(name[digits + i]) != ext[i]) return std::nullopt;
  }
  return v;
}
fs::path::string_type Wide(const std::string& ascii) { return fs::path::string_type(ascii.begin(), ascii.end()); }

// Whether `dir` lists an entry named exactly `name` (byte for byte, whatever the file system's case rule) of the kind
// asked. A missing folder lists nothing.
bool ListsExactly(const fs::path& dir, const std::string& name, bool want_folder) {
  const fs::path::string_type wanted = Wide(name);
  std::error_code ec;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    if (it->path().filename().native() != wanted) continue;
    std::error_code ec2;
    return want_folder ? it->is_directory(ec2) : it->is_regular_file(ec2);
  }
  return false;
}

std::string Printable(std::string_view s) {  // a key for a reason line
  std::string out;
  for (char c : s.substr(0, 40)) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u >= 0x20 && u <= 0x7E) {
      out += c;
    } else {
      char b[8];
      std::snprintf(b, sizeof b, "\\x%02X", u);
      out += b;
    }
  }
  return s.size() > 40 ? out + "..." : out;
}
bool KeyChar(char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'; }
bool ValidKey(std::string_view k) {
  if (k.empty() || k.size() > kMaxKeyLength) return false;
  return std::all_of(k.begin(), k.end(), KeyChar);
}
// The first byte of `v` outside 0x20..0x7E, or none.
std::optional<size_t> BadByte(std::string_view v) {
  for (size_t i = 0; i < v.size(); ++i) {
    const unsigned char u = static_cast<unsigned char>(v[i]);
    if (u < 0x20 || u > 0x7E) return i;
  }
  return std::nullopt;
}
std::string ByteText(unsigned char u) {
  char b[8];
  std::snprintf(b, sizeof b, "0x%02X", u);
  return b;
}

// A caller's record: empty when it may be written, else why not.
std::string CheckRecord(const Record& r) {
  if (r.size() > kMaxKeys) return "more than 64 keys (" + std::to_string(r.size()) + ")";
  for (const auto& [k, v] : r) {
    if (!ValidKey(k)) return "key '" + Printable(k) + "' is not 1 to 32 characters of a-z, 0-9 and _";
    if (k[0] == '_') return "key '" + k + "' begins with _ (the store's own)";
    if (v.size() > kMaxValueLength) {
      return "value of '" + k + "' is longer than 8192 characters (" + std::to_string(v.size()) + ")";
    }
    if (const std::optional<size_t> at = BadByte(v)) {
      return "value of '" + k + "' holds byte " + ByteText(static_cast<unsigned char>(v[*at])) + " at " +
             std::to_string(*at) + " (outside 0x20 to 0x7E)";
    }
  }
  return {};
}

std::string Hex(std::span<const uint8_t> bytes) {
  std::string s;
  s.reserve(bytes.size() * 2);
  for (uint8_t b : bytes) {
    s += kHex[b >> 4];
    s += kHex[b & 0xF];
  }
  return s;
}
std::optional<std::vector<uint8_t>> Unhex(std::string_view s) {
  if (s.size() % 2 != 0) return std::nullopt;
  std::vector<uint8_t> out(s.size() / 2);
  for (size_t i = 0; i < out.size(); ++i) {
    const int hi = HexDigit(wchar_t(s[2 * i])), lo = HexDigit(wchar_t(s[2 * i + 1]));
    if (hi < 0 || lo < 0) return std::nullopt;
    out[i] = uint8_t((hi << 4) | lo);
  }
  return out;
}

std::string Serialize(const Record& caller, const Record& own) {
  Record all = caller;
  for (const auto& [k, v] : own) all[k] = v;
  std::string out;
  for (const auto& [k, v] : all) {
    out += k;
    out += '=';
    out += v;
    out += '\n';
  }
  return out;
}

// Turns any exception into a reason (the store never throws).
std::string What(const std::exception& e) { return std::string("internal error: ") + e.what(); }

// Round 3a (review m5): whether a refused rename or removal of `target` can pass when tried again. On Windows the codes
// another handle on the file gives (winerror.h): ERROR_ACCESS_DENIED 5 (a handle without delete sharing, a delete or
// rename in flight), ERROR_SHARING_VIOLATION 32, ERROR_LOCK_VIOLATION 33; but not when `target` is a folder (a rename
// over a folder is ERROR_ACCESS_DENIED for good). Every other code returns at once, for example ERROR_FILE_NOT_FOUND 2
// and ERROR_PATH_NOT_FOUND 3 (the temporary file or its folder gone). Elsewhere: EBUSY and EACCES.
bool Transient(const std::error_code& ec, const fs::path& target) {
#ifdef _WIN32
  if (ec.category() != std::system_category()) return false;
  if (ec.value() != 5 && ec.value() != 32 && ec.value() != 33) return false;
#else
  if (ec != std::errc::device_or_resource_busy && ec != std::errc::permission_denied) return false;
#endif
  std::error_code ec2;
  return !fs::is_directory(target, ec2);
}

// The store's one retry rule (rp_meet.h): `once` is tried (true: done); after each refused try `hook` is told its
// 1-based number, and the try is made again only while `again` says the failure can pass, at most kRenameTries tries,
// about kRenameSpacingMs apart (a yield loop: a sleep on Windows can last a whole 15.6 ms timer tick), never after
// kRenameBudgetMs from the first, the last at the budget. Returns the number of tries made.
template <class Once, class Again>
int Retry(Once&& once, Again&& again, const std::function<void(int)>& hook) {
  const auto start = std::chrono::steady_clock::now();
  const auto budget = std::chrono::milliseconds(kRenameBudgetMs);
  for (int attempt = 1;; ++attempt) {
    if (once()) return attempt;
    if (hook) hook(attempt);
    const auto now = std::chrono::steady_clock::now();
    if (!again() || attempt >= kRenameTries || now - start >= budget) return attempt;
    const auto next = std::min(now + std::chrono::milliseconds(kRenameSpacingMs), start + budget);
    while (std::chrono::steady_clock::now() < next) std::this_thread::yield();
  }
}

constexpr size_t kReadChunk = 65536;

}  // namespace

enum class State { kAbsent, kUnreadable, kMalformed, kOk };
struct Store::Read {
  State state = State::kAbsent;
  Record caller;
  Record own;
};

Store::Store(fs::path folder, bool stats_empty, Sink sink)
    : root_(std::move(folder)), stats_empty_(stats_empty), sink_(std::move(sink)) {
  try {
    std::random_device rd;
    tag_ = IdText((uint64_t(rd()) << 32) ^ uint64_t(rd()));
  } catch (...) {
    tag_ = IdText(uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()));
  }
}

void Store::SetTestHooks(TestHooks hooks) {
  std::lock_guard<std::mutex> g(mu_);
  hooks_ = std::move(hooks);
}

void Store::Report(const std::string& line) {
  if (!sink_) return;
  try {
    sink_("rp_meet: " + line);
  } catch (...) {
  }
}

// Parses the file `dir`/`name`, which the caller has seen listed under exactly that name. `label` names it in reasons.
Store::Read Store::ReadFile(const fs::path& dir, const std::string& name, Kind kind, const std::string& label) {
  Read r;
  const fs::path p = dir / name;
  std::ifstream f;
  // Round 3a (review I1): an open refused while the file is still there as a regular file (another copy's rename
  // replacing it, another handle holding it) is tried again by the retry rule; a file gone is "no file" at once.
  // std::ifstream does not give the open's error code, so "can pass" is read from the file's state, not the code.
  Retry(
      [&] {
        f.open(p, std::ios::binary);
        if (f.is_open()) return true;
        f.clear();
        return false;
      },
      [&] {
        std::error_code ec;
        return fs::is_regular_file(p, ec);
      },
      hooks_.after_failed_open);
  if (!f.is_open()) {
    std::error_code ec;
    if (!fs::exists(p, ec)) return r;  // gone since it was listed (a removal by the other copy): no file
    Report(label + ": cannot be opened");
    r.state = State::kUnreadable;
    return r;
  }
  // Task 2b fix round 1 (I1, ruling R-h): the size of the opened file, taken from the opened stream (its own handle:
  // the very file whose bytes are read next, with no second lookup of the path). A read that then gets a different
  // number of bytes failed after the open (MSVC's istream::read reports a failed read as a short one, eof and fail, not
  // bad: a byte-range lock held by another handle gives 0 bytes, or the lines before the locked range); it is
  // unreadable, never parsed.
  f.seekg(0, std::ios::end);
  const std::streamoff size = f.tellg();
  f.seekg(0, std::ios::beg);
  if (!f || size < 0) {
    Report(label + ": cannot be read (its size cannot be taken)");
    r.state = State::kUnreadable;
    return r;
  }
  std::string text;
  std::vector<char> buf(kReadChunk);  // round 3a (review m8): on the heap, not on the calling (guest) thread's stack
  while (f) {
    f.read(buf.data(), std::streamsize(buf.size()));
    text.append(buf.data(), size_t(f.gcount()));
    if (text.size() > kMaxFileBytes) {
      Report(label + ": malformed: larger than 1 MiB");
      r.state = State::kMalformed;
      return r;
    }
  }
  if (f.bad() || text.size() != uint64_t(size)) {
    Report(label + ": cannot be read" +
           (f.bad() ? std::string()
                    : " (read " + std::to_string(text.size()) + " of " + std::to_string(size) + " bytes)"));
    r.state = State::kUnreadable;
    return r;
  }
  auto bad = [&](const std::string& why) {
    Report(label + ": malformed: " + why);
    r.state = State::kMalformed;
    r.caller.clear();
    r.own.clear();
    return r;
  };
  if (!text.empty() && text.back() != '\n') return bad("no final LF");
  size_t pos = 0;
  int line = 0;
  while (pos < text.size()) {
    const size_t eol = text.find('\n', pos);
    const std::string_view l(text.data() + pos, eol - pos);
    pos = eol + 1;
    ++line;
    const std::string at = "line " + std::to_string(line) + ": ";
    const size_t eq = l.find('=');
    if (eq == std::string_view::npos) return bad(at + "no '='");
    const std::string_view key = l.substr(0, eq), value = l.substr(eq + 1);
    if (!ValidKey(key)) return bad(at + "key '" + Printable(key) + "' is not 1 to 32 characters of a-z, 0-9 and _");
    if (value.size() > kMaxValueLength) return bad(at + "value longer than 8192 characters");
    if (const std::optional<size_t> b = BadByte(value)) {
      return bad(at + "byte " + ByteText(static_cast<unsigned char>(value[*b])) + " outside 0x20 to 0x7E");
    }
    Record* target = &r.caller;
    if (key[0] == '_') {
      if (kind != Kind::kSession || (key != "_session" && key != "_qos")) {
        return bad(at + "key '" + std::string(key) + "' is not one of the store's own");
      }
      target = &r.own;
    }
    if (!target->emplace(std::string(key), std::string(value)).second) {
      return bad(at + "key '" + std::string(key) + "' twice");
    }
  }
  if (r.caller.size() > kMaxKeys) return bad("more than 64 keys (" + std::to_string(r.caller.size()) + ")");
  if (const auto s = r.own.find("_session"); s != r.own.end() && s->second != "1") return bad("_session is not 1");
  if (const auto q = r.own.find("_qos"); q != r.own.end()) {
    const std::optional<std::vector<uint8_t>> bytes = Unhex(q->second);
    if (!bytes) return bad("_qos is not uppercase hex, 2 digits a byte");
  }
  r.state = State::kOk;
  return r;
}

// The two-step write of `content` as `dir`/`name`.
Status Store::WriteFile(const fs::path& dir, const std::string& name, const std::string& content,
                        const std::string& label) {
  std::error_code ec;
  if (!fs::is_directory(root_, ec)) return {false, "the store's folder is missing or not a folder: " + root_.string()};
  fs::create_directories(dir, ec);
  if (ec || !fs::is_directory(dir, ec)) {
    return {false, label + ": cannot make its folder: " + (ec ? ec.message() : std::string("a file is in its place"))};
  }
  const fs::path final_file = dir / name;
  const fs::path temp = dir / (name + "." + tag_ + "-" + std::to_string(++count_) + ".tmp");
  {
    std::ofstream f(temp, std::ios::binary | std::ios::trunc);
    if (!f) return {false, label + ": cannot create its temporary file"};
    f.write(content.data(), std::streamsize(content.size()));
    f.close();
    if (f.fail()) {
      fs::remove(temp, ec);
      return {false, label + ": cannot write its temporary file"};
    }
  }
  if (hooks_.before_rename) hooks_.before_rename(temp, final_file);
  const auto start = std::chrono::steady_clock::now();
  std::error_code rename_ec;
  const int attempt = Retry(
      [&] {
        rename_ec.clear();
        fs::rename(temp, final_file, rename_ec);
        return !rename_ec;
      },
      [&] { return Transient(rename_ec, final_file); }, hooks_.after_failed_rename);
  if (!rename_ec) return {true, {}};
  const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
  std::error_code remove_ec;
  fs::remove(temp, remove_ec);
  char took[32];
  std::snprintf(took, sizeof took, "%.1f", ms);
  std::string why = label + ": cannot replace it after " + std::to_string(attempt) + " tries in " + took +
                    " ms: " + rename_ec.message();
  if (remove_ec) why += "; its temporary file could not be removed: " + remove_ec.message();
  return {false, why};
}

std::vector<Entry> Store::List(const fs::path& dir, Kind kind, const Filter* filter) {
  std::vector<uint64_t> ids;
  std::error_code ec;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code ec2;
    if (!it->is_regular_file(ec2)) continue;
    if (const std::optional<uint64_t> id = ParseName(it->path().filename().native(), 16, L".txt")) ids.push_back(*id);
  }
  std::sort(ids.begin(), ids.end());
  const std::string sub = kind == Kind::kSession ? "sessions/" : "players/";
  std::vector<Entry> out;
  for (uint64_t id : ids) {
    const std::string name = IdText(id) + ".txt";
    Read r = ReadFile(dir, name, kind, sub + name);
    if (r.state != State::kOk) continue;
    if (kind == Kind::kSession && r.own.count("_session") == 0) continue;
    if (filter) {
      bool match = true;
      for (const auto& [k, v] : *filter) {
        const auto f = r.caller.find(k);
        if (f == r.caller.end() || f->second != v) {
          match = false;
          break;
        }
      }
      if (!match) continue;
    }
    out.push_back(Entry{id, std::move(r.caller)});
  }
  return out;
}

Status Store::PutPlayer(uint64_t id, const Record& record) {
  try {
    if (std::string why = CheckRecord(record); !why.empty()) return {false, why};
    std::lock_guard<std::mutex> g(mu_);
    const std::string name = IdText(id) + ".txt";
    return WriteFile(root_ / "players", name, Serialize(record, {}), "players/" + name);
  } catch (const std::exception& e) {
    return {false, What(e)};
  } catch (...) {
    return {false, "internal error"};
  }
}

std::optional<Record> Store::GetPlayer(uint64_t id) {
  try {
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "players";
    const std::string name = IdText(id) + ".txt";
    if (!ListsExactly(dir, name, false)) return std::nullopt;
    Read r = ReadFile(dir, name, Kind::kPlayer, "players/" + name);
    if (r.state != State::kOk) return std::nullopt;
    return std::move(r.caller);
  } catch (const std::exception& e) {
    Report(What(e));
    return std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

std::vector<Entry> Store::Players() {
  try {
    std::lock_guard<std::mutex> g(mu_);
    return List(root_ / "players", Kind::kPlayer, nullptr);
  } catch (const std::exception& e) {
    Report(What(e));
    return {};
  } catch (...) {
    return {};
  }
}

Status Store::PutSession(uint64_t id, const Record& record) {
  try {
    if (std::string why = CheckRecord(record); !why.empty()) return {false, why};
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "sessions";
    const std::string name = IdText(id) + ".txt", label = "sessions/" + name;
    Record own = {{"_session", "1"}};
    if (ListsExactly(dir, name, false)) {
      const Read old = ReadFile(dir, name, Kind::kSession, label);
      if (old.state == State::kUnreadable) return {false, label + ": cannot read it to keep its QoS data"};
      if (old.state == State::kOk) {
        if (const auto q = old.own.find("_qos"); q != old.own.end()) own["_qos"] = q->second;
      }  // malformed: replaced whole (the reason went to the sink)
    }
    return WriteFile(dir, name, Serialize(record, own), label);
  } catch (const std::exception& e) {
    return {false, What(e)};
  } catch (...) {
    return {false, "internal error"};
  }
}

std::optional<Record> Store::GetSession(uint64_t id) {
  try {
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "sessions";
    const std::string name = IdText(id) + ".txt";
    if (!ListsExactly(dir, name, false)) return std::nullopt;
    Read r = ReadFile(dir, name, Kind::kSession, "sessions/" + name);
    if (r.state != State::kOk || r.own.count("_session") == 0) return std::nullopt;
    return std::move(r.caller);
  } catch (const std::exception& e) {
    Report(What(e));
    return std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

std::vector<Entry> Store::FindSessions(const Filter& filter) {
  try {
    std::lock_guard<std::mutex> g(mu_);
    return List(root_ / "sessions", Kind::kSession, &filter);
  } catch (const std::exception& e) {
    Report(What(e));
    return {};
  } catch (...) {
    return {};
  }
}

Removed Store::RemoveSession(uint64_t id) {
  try {
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "sessions";
    const std::string name = IdText(id) + ".txt", label = "sessions/" + name;
    if (!ListsExactly(dir, name, false)) return {true, false, {}};
    const Read old = ReadFile(dir, name, Kind::kSession, label);
    const bool existed = old.state == State::kOk && old.own.count("_session") == 1;
    const fs::path p = dir / name;
    std::error_code ec;
    const int attempt = Retry(
        [&] {
          ec.clear();
          fs::remove(p, ec);
          return !ec;
        },
        [&] { return Transient(ec, p); }, hooks_.after_failed_rename);
    if (!ec) return {true, existed, {}};
    return {false, existed, label + ": cannot remove it after " + std::to_string(attempt) + " tries: " + ec.message()};
  } catch (const std::exception& e) {
    return {false, false, What(e)};
  } catch (...) {
    return {false, false, "internal error"};
  }
}

// The look-around fix round (B1): FindSessions and RemoveSession each take the Store's mutex for their own call (the
// mutex is not recursive), so this method holds none itself between them. A session another copy puts between the
// listing and the removals is not removed (NOT PROMISED above covers two processes on one file).
int Store::RemoveSessionsOfHost(uint32_t index) {
  int removed = 0;
  try {
    for (const Entry& e : FindSessions({{"host", std::to_string(index)}})) {
      const Removed r = RemoveSession(e.id);
      if (r.ok && r.existed) {
        ++removed;  // (ok and not existed: gone since the listing, removed by someone else)
      } else if (!r.ok) {
        Report(r.reason);
      }
    }
  } catch (...) {  // an allocation of the filter or the listing: nothing more is removed
  }
  return removed;
}

Status Store::PutQos(uint64_t id, std::span<const uint8_t> data) {
  try {
    if (data.size() > kMaxQosBytes) {
      return {false, "QoS data longer than 4096 bytes (" + std::to_string(data.size()) + ")"};
    }
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "sessions";
    const std::string name = IdText(id) + ".txt", label = "sessions/" + name;
    Record caller, own;
    if (ListsExactly(dir, name, false)) {
      Read old = ReadFile(dir, name, Kind::kSession, label);
      if (old.state == State::kUnreadable) return {false, label + ": cannot read it to keep its record"};
      if (old.state == State::kOk) {
        caller = std::move(old.caller);
        if (old.own.count("_session")) own["_session"] = "1";
      }  // malformed: replaced whole (the reason went to the sink)
    }
    own["_qos"] = Hex(data);
    return WriteFile(dir, name, Serialize(caller, own), label);
  } catch (const std::exception& e) {
    return {false, What(e)};
  } catch (...) {
    return {false, "internal error"};
  }
}

std::optional<std::vector<uint8_t>> Store::GetQos(uint64_t id) {
  try {
    std::lock_guard<std::mutex> g(mu_);
    const fs::path dir = root_ / "sessions";
    const std::string name = IdText(id) + ".txt";
    if (!ListsExactly(dir, name, false)) return std::nullopt;
    const Read r = ReadFile(dir, name, Kind::kSession, "sessions/" + name);
    if (r.state != State::kOk) return std::nullopt;
    const auto q = r.own.find("_qos");
    if (q == r.own.end()) return std::nullopt;
    return Unhex(q->second);
  } catch (const std::exception& e) {
    Report(What(e));
    return std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

Status Store::WriteStats(uint64_t id, uint32_t view, const Record& record, bool* replaced_malformed,
                         const Combine& combine) {
  if (replaced_malformed) *replaced_malformed = false;
  try {
    if (std::string why = CheckRecord(record); !why.empty()) return {false, why};
    std::lock_guard<std::mutex> g(mu_);  // held from the read of the old file to the rename: one step (rp_meet.h)
    const std::string folder = IdText(id), name = ViewText(view) + ".txt";
    const fs::path dir = root_ / "stats" / folder;
    const std::string label = "stats/" + folder + "/" + name;
    Record merged;
    bool malformed = false, had_file = false;
    if (ListsExactly(root_ / "stats", folder, true) && ListsExactly(dir, name, false)) {
      Read old = ReadFile(dir, name, Kind::kStats, label);
      if (old.state == State::kUnreadable) return {false, label + ": cannot read it to merge into it"};
      if (old.state == State::kOk) merged = std::move(old.caller), had_file = true;
      malformed = old.state == State::kMalformed;  // replaced whole by the record (Task 11 fix round: said so)
    }
    // Task 11 cols round: the values to write, each through the combine when there is one (under the lock)
    Record values;
    for (const auto& [k, v] : record) {
      if (!combine) {
        values[k] = v;
        continue;
      }
      const auto it = merged.find(k);
      const OldValue why = malformed   ? OldValue::kMalformedFile
                           : !had_file ? OldValue::kNoFile
                           : it == merged.end() ? OldValue::kNoKey
                                                : OldValue::kHeld;
      values[k] = combine(k, v, why, why == OldValue::kHeld ? it->second : std::string());
    }
    if (combine) {
      if (std::string why = CheckRecord(values); !why.empty()) return {false, label + ": combined: " + why};
    }
    for (const auto& [k, v] : values) merged[k] = v;
    if (merged.size() > kMaxKeys) {
      return {false, label + ": the merged view would hold more than 64 keys (" + std::to_string(merged.size()) + ")"};
    }
    Status put = WriteFile(dir, name, Serialize(merged, {}), label);
    if (put.ok && malformed && replaced_malformed) *replaced_malformed = true;
    return put;
  } catch (const std::exception& e) {
    return {false, What(e)};
  } catch (...) {
    return {false, "internal error"};
  }
}

std::optional<Record> Store::ReadStats(uint64_t id, uint32_t view, StatsMiss* miss) {
  StatsMiss local = StatsMiss::kUnreadable;
  StatsMiss& why = miss ? *miss : local;
  why = StatsMiss::kUnreadable;  // what an exception below leaves
  try {
    if (stats_empty_) {
      why = StatsMiss::kEmpty;
      return std::nullopt;
    }
    std::lock_guard<std::mutex> g(mu_);
    const std::string folder = IdText(id), name = ViewText(view) + ".txt";
    const fs::path dir = root_ / "stats" / folder;
    if (!ListsExactly(root_ / "stats", folder, true) || !ListsExactly(dir, name, false)) {
      why = StatsMiss::kNoFile;
      return std::nullopt;
    }
    Read r = ReadFile(dir, name, Kind::kStats, "stats/" + folder + "/" + name);
    switch (r.state) {
      case State::kOk:
        why = StatsMiss::kNone;
        return std::move(r.caller);
      case State::kAbsent:  // gone since it was listed
        why = StatsMiss::kNoFile;
        return std::nullopt;
      case State::kMalformed:
        why = StatsMiss::kMalformed;
        return std::nullopt;
      case State::kUnreadable:
        break;
    }
    why = StatsMiss::kUnreadable;
    return std::nullopt;
  } catch (const std::exception& e) {
    Report(What(e));
    return std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

}  // namespace doa4::rp::meet
