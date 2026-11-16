// The retail proof's fight hash (rp_hash.h). No SDK: tests/host/rp_hash_host_test.cpp builds this file with rp_switch.cpp
// and rp_answers.cpp; the hash is xxHash's XXH3 (header only), the hash np_session.cpp HashRows uses.
#include "rp_hash.h"

#include <atomic>
#include <cstring>
#include <exception>
#include <filesystem>
#include <memory>

#ifdef _WIN32
#include <share.h>
#endif

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

namespace doa4::rp::hash {
namespace {

uint8_t U8(Memory& m, uint32_t a) {
  uint8_t b = 0;
  m.Read(a, &b, 1);
  return b;
}
uint16_t U16(Memory& m, uint32_t a) {
  uint8_t b[2] = {};
  m.Read(a, b, 2);
  return uint16_t(b[0] << 8 | b[1]);
}
uint32_t U32(Memory& m, uint32_t a) {
  uint8_t b[4] = {};
  m.Read(a, b, 4);
  return uint32_t(b[0]) << 24 | uint32_t(b[1]) << 16 | uint32_t(b[2]) << 8 | b[3];
}

std::string Hex16(uint64_t v) {
  char b[17];
  std::snprintf(b, sizeof b, "%016llx", static_cast<unsigned long long>(v));
  return b;
}
std::string Hex8(uint32_t v) {
  char b[9];
  std::snprintf(b, sizeof b, "%08x", v);
  return b;
}
std::string HexBytes(const uint8_t* p, size_t n) {
  static const char kHex[] = "0123456789abcdef";
  std::string s;
  s.reserve(n * 2);
  for (size_t i = 0; i < n; ++i) s += kHex[p[i] >> 4], s += kHex[p[i] & 0xF];
  return s;
}
std::string Dec(uint64_t v) { return std::to_string(v); }

}  // namespace

uint64_t RegionHash(const uint8_t* bytes, size_t length) { return XXH3_64bits(bytes, length); }

uint64_t TotalHash(const uint64_t hashes[3]) {
  uint8_t be[24];
  for (int k = 0; k < 3; ++k) {
    for (int i = 0; i < 8; ++i) be[k * 8 + i] = uint8_t(hashes[k] >> (56 - 8 * i));
  }
  return RegionHash(be, sizeof be);
}

Config ConfigFrom(const Switch& s) {
  Config c;
  c.retail = s.mode == Mode::kOn;  // a refused switch is kOff
  c.session = s.hash_session;
  c.diag = s.diag;
  if (!c.session) c.poke_frame = s.poke_frame;  // the equality control never pokes
  return c;
}

Writer::Writer(Config config, Sink* sink) : config_(config), sink_(sink) {}

void Writer::Put(const std::string& line) { sink_->FileLine(line); }

bool Writer::WriteH(uint32_t frame, const Regions& r, const std::string& keys, std::vector<std::string>* logs) {
  if (h_in_match_ > 0 && frame <= last_frame_) {  // the format: (match, frame) strictly ascending within a file
    ++dropped_;  // every one, past the log's limit too: the match-end line's dropped= key
    if (not_after_logged_ < kNotAfterLogLimit) {
      ++not_after_logged_;
      logs->push_back("[doa4][RP] hash: match " + Dec(match_) + " frame " + Dec(frame) + " not after frame " +
                      Dec(last_frame_) + ": not written");
    }
    return false;
  }
  if (!started_) {
    started_ = true;
    Put("regions side0 side1 gen\n");
  }
  Put("h " + Dec(match_) + " " + Dec(frame) + " " + Hex16(r.total) + " " + Hex16(r.hash[0]) + " " + Hex16(r.hash[1]) +
      " " + Hex16(r.hash[2]) + keys + "\n");
  if (config_.diag) {
    Put("raw " + Dec(match_) + " " + Dec(frame) + " " + HexBytes(r.side0, kSideLength) + " " +
        HexBytes(r.side1, kSideLength) + "\n");
  }
  ++h_in_match_;
  ++h_since_end_;
  last_frame_ = frame;
  return true;
}

namespace {
// The three regions' bytes and hashes, as memory holds them now.
template <typename R>
void ReadRegions(Memory& m, R* r) {
  m.Read(kSide0, r->side0, kSideLength);
  m.Read(kSide1, r->side1, kSideLength);
  std::vector<uint8_t> gen(kGeneratorLength);
  m.Read(kGenerator, gen.data(), kGeneratorLength);
  r->hash[0] = RegionHash(r->side0, kSideLength);
  r->hash[1] = RegionHash(r->side1, kSideLength);
  r->hash[2] = RegionHash(gen.data(), gen.size());
  r->total = TotalHash(r->hash);
}
// The gate keys every h line carries (R110 (4), R113).
std::string GateKeys(Memory& m) {
  return " nm0=" + Dec(U32(m, kNetmatch)) + " g1=" + Dec(U32(m, kGate1Word) & 1u) + " g2=" + Hex8(U32(m, kGate2Word));
}
}  // namespace

void Writer::OnReseed(uint32_t state, uint32_t seed, uint32_t return_address, Memory& memory) {
  if (return_address != kFightSite || state != kGenerator || !config_.retail || config_.session) return;
  std::vector<std::string> logs;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    // Before the original function: the generator as frame N-1's draws left it (R110 (2)).
    Regions r;
    ReadRegions(memory, &r);
    const uint32_t frame = U32(memory, kNetmatchFrame);
    const bool first = h_in_match_ == 0;
    std::string keys = GateKeys(memory);
    if (first) keys += " mode=" + Dec(U8(memory, kModeByte)) + " seed=" + Hex8(seed);
    const uint16_t life_now = uint16_t(r.side0[kLifeOffset] << 8 | r.side0[kLifeOffset + 1]);
    if (WriteH(frame, r, keys, &logs)) {
      if (first) logs.push_back("[doa4][RP] delay " + Dec(U32(memory, kNetmatchDelay)));
      if (report_next_) {
        report_next_ = false;
        logs.push_back("[doa4][RP] poke: next hashed frame " + Dec(frame) + " reads " + Dec(life_now));
      }
      if (config_.poke_frame && !poked_ && match_ == 1 && frame == *config_.poke_frame) {
        // After the line's hashes: XOR bit 0 of side record 0's life (u16, big-endian), once.
        const uint16_t now = U16(memory, kSide0 + kLifeOffset);
        const uint16_t poked = uint16_t(now ^ 1u);
        const uint8_t be[2] = {uint8_t(poked >> 8), uint8_t(poked)};
        memory.Write(kSide0 + kLifeOffset, be, 2);
        poked_ = true;
        report_next_ = true;
        logs.push_back("[doa4][RP] poke: match 1 frame " + Dec(frame) + " side0 life " + Dec(now) + " -> " +
                       Dec(poked));
      }
    }
  }
  for (const std::string& l : logs) sink_->GameLog(l);
}

void Writer::OnSessionFrame(uint32_t session_frame, Memory& memory) {
  if (!config_.session) return;
  std::vector<std::string> logs;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    if (U8(memory, kFightStateByte) != 2) return;
    Regions r;
    ReadRegions(memory, &r);
    std::string keys = GateKeys(memory);
    if (h_in_match_ == 0) keys += " mode=" + Dec(U8(memory, kModeByte)) + " src=session";
    WriteH(session_frame, r, keys, &logs);
  }
  for (const std::string& l : logs) sink_->GameLog(l);
}

void Writer::OnFrame(Memory& memory) {
  std::vector<std::string> logs;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    // Rule 5: the round's end, the first frame that sees the fight state at 3 after 2.
    const uint8_t state = U8(memory, kFightStateByte);
    if (state == 2) {
      seen_round_ = true;
    } else if (state == 3 && seen_round_) {
      seen_round_ = false;
      if (h_since_end_ > 0) {
        ++round_;
        h_since_end_ = 0;
        Put("end " + Dec(match_) + " " + Dec(round_) + " winner=" + Dec(U8(memory, kRoundWinnerByte)) + " life=" +
            Dec(U16(memory, kSide0 + kLifeOffset)) + "," + Dec(U16(memory, kSide1 + kLifeOffset)) +
            " timer=" + Dec(U16(memory, kRoundTimer)) + " rounds=" + Dec(U8(memory, kRoundCountByte)) + "\n");
      }
    }
    // Rule 6: the match's end, the first frame that sees netmatch +0 at 0 after non-zero.
    const uint32_t netmatch = U32(memory, kNetmatch);
    if (netmatch != 0) {
      seen_netmatch_ = true;
    } else if (seen_netmatch_) {
      seen_netmatch_ = false;
      if (h_in_match_ > 0) {
        const uint8_t won0 = U8(memory, kSide0 + kWonOffset), won1 = U8(memory, kSide1 + kWonOffset);
        const uint8_t towin = U8(memory, kRoundsToWin);
        const bool w0 = won0 >= towin, w1 = won1 >= towin;
        const int winner = (w0 && !w1) ? 0 : (w1 && !w0) ? 1 : 2;
        Put("match-end " + Dec(match_) + " winner=" + Dec(winner) + " frames=" + Dec(U32(memory, kNetmatchFrame)) +
            " won=" + Dec(won0) + "," + Dec(won1) + " towin=" + Dec(towin) + " cand=" +
            Dec(U8(memory, kMatchWinnerCandidate)) + " dropped=" + Dec(dropped_) + "\n");
        dropped_ = 0;
        if (match_ == 1 && config_.poke_frame && !poked_) {
          logs.push_back("[doa4][RP] poke: frame " + Dec(*config_.poke_frame) + " was not hashed");
        }
        ++match_;
        round_ = 0;
        h_in_match_ = 0;
        h_since_end_ = 0;
        report_next_ = false;
      }
    }
  }
  for (const std::string& l : logs) sink_->GameLog(l);
}

// ---- BaseMemory, FileSink ----

void BaseMemory::Read(uint32_t address, uint8_t* out, uint32_t length) { std::memcpy(out, base_ + address, length); }
void BaseMemory::Write(uint32_t address, const uint8_t* bytes, uint32_t length) {
  std::memcpy(base_ + address, bytes, length);
}

FileSink::FileSink(std::string np_dir, std::function<void(std::string_view)> log)
    : np_dir_(std::move(np_dir)), log_(std::move(log)) {}

FileSink::~FileSink() {
  if (file_) std::fclose(file_);
}

void FileSink::FileLine(std::string_view line) {
  if (!file_) {
    if (tried_) return;
    tried_ = true;
    std::string why;
    if (np_dir_.empty()) {
      why = "DOA4_NP_DIR not set";
    } else {
      try {
        // As rp_log.cpp builds live_calls.log's path: the variable's bytes in the process code page.
        const std::filesystem::path path = std::filesystem::path(np_dir_) / "rp_fight_hash.txt";
#ifdef _WIN32
        // Shared for reading (a tool may read the file while the game runs), not for writing.
        file_ = _wfsopen(path.c_str(), L"wb", _SH_DENYWR);
#else
        file_ = std::fopen(path.c_str(), "wb");
#endif
        if (!file_) why = "DOA4_NP_DIR=" + Printable(np_dir_) + ": the file cannot be created";
      } catch (const std::exception&) {
        file_ = nullptr;
        why = "DOA4_NP_DIR=" + Printable(np_dir_) + " is not a path";
      }
    }
    if (!file_) {
      GameLog("[doa4][RP] rp_fight_hash.txt not opened: " + why);
      return;
    }
  }
  // One fwrite of the whole line into the empty buffer, then one flush: the line reaches the file whole in one write.
  std::fwrite(line.data(), 1, line.size(), file_);
  std::fflush(file_);
}

void FileSink::GameLog(std::string_view text) {
  if (log_) log_(text);
}

// ---- The game's side ----
namespace {
std::atomic<uint32_t> g_reseed_site{0};  // kFightSite when OnReseed is armed, else 0 (no return address is 0)
std::atomic<Writer*> g_writer{nullptr};
std::unique_ptr<FileSink> g_sink;
std::unique_ptr<Writer> g_owned;
}  // namespace

void Start(const Switch& s, std::string np_dir, std::function<void(std::string_view)> log) {
  const Config c = ConfigFrom(s);
  if (!c.retail && !c.session) return;  // both switches unset: nothing is made, nothing is armed
  g_sink = std::make_unique<FileSink>(std::move(np_dir), std::move(log));
  g_owned = std::make_unique<Writer>(c, g_sink.get());
  g_writer.store(g_owned.get(), std::memory_order_release);
  if (c.retail && !c.session) g_reseed_site.store(kFightSite, std::memory_order_release);
}

void OnReseed(uint32_t state, uint32_t seed, uint32_t return_address, uint8_t* base) {
  if (return_address != g_reseed_site.load(std::memory_order_relaxed)) return;  // one comparison
  BaseMemory memory(base);
  g_writer.load(std::memory_order_acquire)->OnReseed(state, seed, return_address, memory);
}

void OnFrame(uint8_t* base) {
  Writer* w = g_writer.load(std::memory_order_acquire);
  if (!w) return;
  BaseMemory memory(base);
  w->OnFrame(memory);
}

void OnSessionFrame(uint32_t session_frame, uint8_t* base) {
  Writer* w = g_writer.load(std::memory_order_acquire);
  if (!w) return;
  BaseMemory memory(base);
  w->OnSessionFrame(session_frame, memory);
}

void StopForTest() {
  g_reseed_site.store(0);
  g_writer.store(nullptr);
  g_owned.reset();
  g_sink.reset();
}

}  // namespace doa4::rp::hash
