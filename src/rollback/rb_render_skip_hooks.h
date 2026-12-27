// Runtime bridge for rollback pure-render skipping & optional per-phase profiling (DOA4_RB_PROFILE=1).
// Compiles cleanly on both DOA4_ROLLBACK and plain builds (no-op inline stubs when !DOA4_ROLLBACK).
#pragma once

#include <cstdint>

#include "rollback/rb_render_skip.h"

namespace doa4::rb::render_skip::hooks {

#if defined(DOA4_ROLLBACK)

bool ProfileEnabled();
uint32_t ActiveSkipMask();
bool ShouldSkipNow(uint32_t bit);
// Rung 2's sweep only: this mask stands in for every other source until ClearMaskOverrideForTest.
void SetMaskOverrideForTest(uint32_t mask);
void ClearMaskOverrideForTest();
uint64_t NowUs();
void RecordPhase(Phase phase, bool is_discard, uint64_t us);
void LogSummary();
// A job worker's work section (np_det_workers.cpp), both on that worker: Begin after its turn came, End before it signals.
// lane 0 or 1 = kLaneA / kLaneB, -1 = kFreeWorkers. SectionPause: a wait inside the section that is not work.
void SectionBegin();
void SectionPause(uint64_t us);
void SectionEnd(int lane);

struct ScopedPhase {
  Phase phase;
  bool active;
  bool is_discard;
  uint64_t t0;
  ScopedPhase(Phase p, bool discard);
  ~ScopedPhase();
  ScopedPhase(const ScopedPhase&) = delete;
  ScopedPhase& operator=(const ScopedPhase&) = delete;
};

#else

inline bool ProfileEnabled() { return false; }
inline uint32_t ActiveSkipMask() { return 0u; }
inline bool ShouldSkipNow(uint32_t) { return false; }
inline uint64_t NowUs() { return 0u; }
inline void RecordPhase(Phase, bool, uint64_t) {}
inline void LogSummary() {}
inline void SectionBegin() {}
inline void SectionPause(uint64_t) {}
inline void SectionEnd(int) {}

struct ScopedPhase {
  ScopedPhase(Phase, bool) {}
  ~ScopedPhase() = default;
};

#endif

}  // namespace doa4::rb::render_skip::hooks
