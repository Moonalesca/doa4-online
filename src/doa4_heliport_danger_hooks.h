#pragma once

#include <cstdint>

namespace doa4::heliport_danger::hooks {

// Main thread, immediately before SetEvent(g_worker_SharedGateEvent) at 0x824F491C.
void OnMidEvent(const uint8_t* base) noexcept;

// Worker #10, immediately after sub_825FFB30 (or CopyOf_sub_825FFB30) returns.
void OnWorkerPassDone(uint32_t pass) noexcept;

// Shutdown/stop path: wakes any main-thread waiter immediately.
void OnWorkersStop() noexcept;

}  // namespace doa4::heliport_danger::hooks
