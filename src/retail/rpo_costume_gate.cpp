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

// Written once before guest code (SetRetailMax / SetLoadFacts) and published through the pointers; read by the hooks.
RetailMax g_max_storage;
std::atomic<const RetailMax*> g_max{nullptr};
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

void ResetForTest() {
  g_max.store(nullptr, std::memory_order_release);
  g_max_storage = RetailMax{};
  g_facts.store(nullptr, std::memory_order_release);
  g_facts_storage = LoadFacts{};
  g_retail_only.store(false, std::memory_order_release);
  g_entered_once.store(false, std::memory_order_release);
  g_overlay.store(false, std::memory_order_release);
}

}  // namespace doa4::rpo::gate
