// Guest-hook coordination helpers for Create Lobby "Max Ping" row & join-refusal dialog.
#pragma once

#include <cstdint>
#include <optional>

struct PPCContext;

namespace doa4::rpo::max_ping_hooks {

// Called from rpo_economy_hooks.cpp's sub_824AD8C0 hook BEFORE __imp__sub_824AD8C0 so
// rpo::live::CreateMaxPing() and online_create_max_ping reflect the host's selection before
// XSessionCreate triggers BeginCreate.
void OnCreateLobbyConfirm(uint8_t* base);

// Called from rp_board_ui_hooks.cpp's sub_823B2578 hook. When a DOA ONLINE join-failure dialog
// is opening and rpo::live::TakePingRefusal() holds a latched refusal, writes the UTF-16BE
// message into a persistent guest SystemHeapAlloc buffer and returns its guest address (else 0).
uint32_t MaybeSwapJoinRefusalDialog(PPCContext& ctx, uint8_t* base);

// Consumed by dead_or_alive_4_app.h UiTick() to persist online_create_max_ping to dead_or_alive_4.toml.
std::optional<uint16_t> TakePendingMaxPingSave();

}  // namespace doa4::rpo::max_ping_hooks
