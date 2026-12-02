// The DOA ONLINE costume gate (rpo_costume_gate.h). Standard library only.
#include "rpo_costume_gate.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <random>
#include <utility>

namespace doa4::rpo::gate {

namespace {

// Written once before guest code (SetRetailMax / SetRetailSelect / SetLoadFacts) and published through the pointers;
// read by the hooks.
RetailMax g_max_storage;
std::atomic<const RetailMax*> g_max{nullptr};
RetailSelect g_select_storage;
std::atomic<const RetailSelect*> g_select{nullptr};
LoadFacts g_facts_storage;
std::atomic<const LoadFacts*> g_facts{nullptr};

std::atomic<bool> g_retail_only{false};  // R257: written by OnRoomEntered / OnRoomLeft, read by hooks on any thread
std::atomic<bool> g_entered_once{false};  // a room was entered in this program run
std::atomic<bool> g_overlay{false};       // the overlay is owed (set at the first entry, taken once)

// B2: the host generator (HostDraw31). Both fields only under g_host_mutex; ResetForTest never touches them.
std::mutex g_host_mutex;
std::mt19937 g_host_engine;
bool g_host_seeded = false;

// The first-use seed: std::random_device mixed with the steady clock; the clock value alone if random_device throws.
void SeedHostFromOsLocked() {
  const uint64_t clock = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
  const uint32_t clock_lo = uint32_t(clock);
  const uint32_t clock_hi = uint32_t(clock >> 32);
  try {
    std::random_device device;
    std::seed_seq seq{device(), device(), clock_lo, clock_hi};
    g_host_engine.seed(seq);
  } catch (...) {
    std::seed_seq seq{clock_lo, clock_hi};
    g_host_engine.seed(seq);
  }
  g_host_seeded = true;
}

}  // namespace

uint32_t HostDraw31() {
  const std::lock_guard<std::mutex> lock(g_host_mutex);
  if (!g_host_seeded) SeedHostFromOsLocked();
  return uint32_t(g_host_engine()) & 0x7FFFFFFFu;
}

void SeedHostDrawForTest(uint32_t seed) {
  const std::lock_guard<std::mutex> lock(g_host_mutex);
  g_host_engine.seed(seed);
  g_host_seeded = true;
}

std::optional<RetailMax> CaptureRetailMax(std::span<const uint8_t> kmax_bytes) {
  if (kmax_bytes.empty() || kmax_bytes.size() > kMaxCharacters) return std::nullopt;
  RetailMax m;
  std::copy(kmax_bytes.begin(), kmax_bytes.end(), m.by_character.begin());
  m.count = uint8_t(kmax_bytes.size());
  return m;
}

void SetRetailMax(std::optional<RetailMax> max) {
  if (!max) {
    g_max.store(nullptr, std::memory_order_release);
    return;
  }
  g_max_storage = *max;
  g_max.store(&g_max_storage, std::memory_order_release);
}

bool RetailMaxCaptured() { return g_max.load(std::memory_order_acquire) != nullptr; }

const RetailMax* CapturedRetailMax() { return g_max.load(std::memory_order_acquire); }

void OnRoomEntered() {
  g_retail_only.store(true, std::memory_order_release);
  if (!g_entered_once.exchange(true, std::memory_order_acq_rel)) g_overlay.store(true, std::memory_order_release);
}

void OnRoomLeft() { g_retail_only.store(false, std::memory_order_release); }

bool RetailOnly() { return g_retail_only.load(std::memory_order_acquire); }

// Fix round 2 (review F7): taken only while the game is in a room, so a first entry that was undone (an undelivered
// create or join, R259) leaves it owed to the next room the game really enters.
bool TakeOverlay() {
  if (!g_retail_only.load(std::memory_order_acquire)) return false;
  return g_overlay.exchange(false, std::memory_order_acq_rel);
}

uint8_t ClampCount(uint8_t character, uint8_t count, const RetailMax& max) {
  if (character >= max.count || character >= kMaxCharacters) return 0;
  return std::min(count, max.by_character[character]);
}

void ApplyRow(std::span<uint8_t> row, const RetailMax& max, bool retail_only,
              const std::function<void(std::span<uint8_t>)>& raise) {
  if (!retail_only) {
    if (raise) raise(row);
    return;
  }
  for (size_t i = 0; i < row.size(); ++i) {
    row[i] = i < 256 ? ClampCount(uint8_t(i), row[i], max) : uint8_t(0);
  }
}

uint32_t RandomPool(uint8_t character, uint32_t count, const RetailMax& max) {
  const uint8_t c = uint8_t(std::min<uint32_t>(count, 255));
  return std::max<uint32_t>(ClampCount(character, c, max), 1);
}

void SetLoadFacts(std::optional<LoadFacts> facts) {
  if (!facts) {
    g_facts.store(nullptr, std::memory_order_release);
    return;
  }
  g_facts_storage = std::move(*facts);
  g_facts.store(&g_facts_storage, std::memory_order_release);
}

const LoadFacts* CapturedLoadFacts() { return g_facts.load(std::memory_order_acquire); }

bool IsCustomModel(uint8_t character, uint32_t model, const LoadFacts& facts) {
  if (character >= kMaxCharacters || model == 255) return false;
  const uint32_t records = facts.image_records[character];
  return records != 0 && model >= records;
}

namespace {

// The `before` of this character's replacing record for `model`, or -1.
int32_t BeforeOf(uint8_t character, uint32_t model, const LoadFacts& facts) {
  for (const costumes::Applied& a : facts.applied) {
    if (a.character == character && a.model == model && a.before >= 0) return a.before;
  }
  return -1;
}

}  // namespace

uint32_t RedirectLoad(uint8_t character, uint32_t requested_model, const LoadFacts& facts,
                      const std::function<uint32_t()>& first_listed) {
  if (!IsCustomModel(character, requested_model, facts)) return requested_model;
  if (const int32_t before = BeforeOf(character, requested_model, facts); before >= 0) return uint32_t(before);
  const uint32_t first = first_listed ? first_listed() : requested_model;
  if (IsCustomModel(character, first, facts)) {
    if (const int32_t before = BeforeOf(character, first, facts); before >= 0) return uint32_t(before);
  }
  return first;
}

uint32_t RetailLookup(uint8_t character, uint32_t model, bool retail_only, const LoadFacts& facts) {
  if (!retail_only || !IsCustomModel(character, model, facts)) return model;
  const int32_t before = BeforeOf(character, model, facts);
  return before >= 0 ? uint32_t(before) : model;
}

std::optional<RetailSelect> CaptureRetailSelect(std::span<const uint8_t> cells23, std::span<const uint8_t> stand_in,
                                                std::span<const uint8_t> profile_char) {
  constexpr size_t kImageBytes = kGridBytes - kCellBytes;  // the image's 23 cells
  if (cells23.size() != kImageBytes || stand_in.size() != kCellBytes || profile_char.size() != kProfileChars) {
    return std::nullopt;
  }
  RetailSelect s;
  std::copy(cells23.begin(), cells23.end(), s.cells.begin());
  std::copy(stand_in.begin(), stand_in.end(), s.cells.begin() + kImageBytes);
  std::copy(profile_char.begin(), profile_char.end(), s.profile_char.begin());
  return s;
}

void SetRetailSelect(std::optional<RetailSelect> select) {
  if (!select) {
    g_select.store(nullptr, std::memory_order_release);
    return;
  }
  g_select_storage = *select;
  g_select.store(&g_select_storage, std::memory_order_release);
}

const RetailSelect* CapturedRetailSelect() { return g_select.load(std::memory_order_acquire); }

bool FixedOpen(uint8_t character, const RetailSelect& s) {
  if (character >= 25 || character == kAlpha152Char) return false;
  for (size_t i = 0; i < kGridCells; ++i) {
    if (s.cells[i * kCellBytes] == character) return true;
  }
  return false;
}

uint8_t FixedCount(uint8_t character, const RetailSelect& s, const RetailMax& max) {
  if (character >= max.count || character >= kMaxCharacters) return 0;
  const uint8_t own = max.by_character[character];
  return FixedOpen(character, s) ? own : std::min<uint8_t>(own, 1);
}

bool WriteFixedGrid(std::span<uint8_t> grid, const RetailSelect& s) {
  if (grid.size() != kGridBytes) return false;
  constexpr size_t kStateAt = 36;
  for (size_t i = 0; i < kGridCells; ++i) {
    const auto cell = grid.subspan(i * kCellBytes, kCellBytes);
    std::copy_n(s.cells.begin() + i * kCellBytes, kStateAt, cell.begin());
    const uint8_t id = s.cells[i * kCellBytes];
    cell[kStateAt] = cell[kStateAt + 1] = cell[kStateAt + 2] = 0;  // big-endian
    cell[kStateAt + 3] = FixedOpen(id, s) || id == kRandomCellId ? 3 : 1;
  }
  return true;
}

void WriteFixedRow(std::span<uint8_t> row, const RetailSelect& s, const RetailMax& max) {
  for (size_t i = 0; i < row.size(); ++i) {
    row[i] = i < 256 ? FixedCount(uint8_t(i), s, max) : uint8_t(0);
  }
}

bool WriteFixedSnapshot(std::span<uint8_t> snap, const RetailSelect& s, const RetailMax& max) {
  if (snap.size() != kSnapshotBytes) return false;
  for (size_t i = 0; i < kProfileChars; ++i) {
    const uint8_t c = s.profile_char[i];
    snap[2 + i] = FixedOpen(c, s) ? FixedCount(c, s, max) : uint8_t(0);
  }
  snap[25] = 1;
  snap[26] = 1;
  return true;
}

FixedPick FixedRandomPick(const RetailSelect& s, const RetailMax& max, const std::function<uint32_t()>& draw) {
  for (int k = 0; k < 10000; ++k) {
    const uint32_t cell = (draw() & 0x7FFFFFFFu) % kGridCells;
    const uint8_t c = s.cells[cell * kCellBytes];
    if (!FixedOpen(c, s)) continue;
    const uint8_t count = FixedCount(c, s, max);
    if (count == 0) continue;
    return {c, (draw() & 0x7FFFFFFFu) % count};
  }
  return {5, 0};
}

uint64_t ParityDigest(std::span<const uint8_t> bytes) {
  uint64_t h = 0xcbf29ce484222325ull;
  for (const uint8_t b : bytes) h = (h ^ b) * 0x100000001b3ull;
  return h;
}

bool FixedGridFits(uint32_t cell_count) { return cell_count == kGridCells; }

uint8_t SwitchByte(bool retail_only) { return retail_only ? 0 : 1; }

namespace {
constexpr size_t kTagEntries = 17;
}  // namespace

uint32_t OpenTagWindow(std::span<uint8_t> allowed17) {
  if (allowed17.size() != kTagEntries) return 0;
  uint32_t opened = 0;
  for (size_t k = 0; k < kTagEntries; ++k) {
    if (allowed17[k] != 0) continue;
    allowed17[k] = 1;
    opened |= 1u << k;
  }
  return opened;
}

void CloseTagWindow(std::span<uint8_t> allowed17, uint32_t opened) {
  if (allowed17.size() != kTagEntries) return;
  for (size_t k = 0; k < kTagEntries; ++k) {
    if (((opened >> k) & 1u) != 0 && allowed17[k] == 1) allowed17[k] = 0;
  }
}

void ResetForTest() {
  g_max.store(nullptr, std::memory_order_release);
  g_max_storage = RetailMax{};
  g_select.store(nullptr, std::memory_order_release);
  g_select_storage = RetailSelect{};
  g_facts.store(nullptr, std::memory_order_release);
  g_facts_storage = LoadFacts{};
  g_retail_only.store(false, std::memory_order_release);
  g_entered_once.store(false, std::memory_order_release);
  g_overlay.store(false, std::memory_order_release);
}

}  // namespace doa4::rpo::gate
