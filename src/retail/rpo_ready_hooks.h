// Guest hooks for DOA ONLINE post-match ready-up & back-out (sub_824AFE60, sub_824A6388, sub_824A68D0).
#pragma once

namespace doa4::rpo::ready {

// Registers the incoming 0xFFB2 packet sink on rpo::live. Safe to call multiple times (idempotent).
void InstallSink();

}  // namespace doa4::rpo::ready
