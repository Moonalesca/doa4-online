// Guest hooks for DOA4 Online match & spectator chat:
// - sub_82430A68 (chat_OnPkt22_Receive): snapshots the native 32-entry chat ring (0x833FA968) and
//   increments monotonic message_seq on every remote message and local echo.
// - sub_824B2150 (ui_RoomChatLobbyScene): stamps the frame counter while on the 3D avatar lobby screen.
// - OnFrame(ctx, base): runs on live main-thread frames only (outside rollback resim), updates
//   in_room / in_lobby_scene / is_fighter / in_active_fight, clears or syncs the ring snapshot on
//   room transitions, and submits queued outgoing messages via DOA4's native sub_8243D228.
// - CaptureForRollback / RestoreAfterRollback: preserves 0x833FA968..0x833FBE08 and *DAT_833FBE00
//   (plus its two XStringVerify result buffers) across LoadRpoCut in rpo_rollback_runtime.cpp.
#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

#include "../doa4_online_chat.h"

struct PPCContext;

namespace doa4::rpo::chat {

struct LiveSnapshot {
  bool in_room = false;
  bool in_lobby_scene = false;
  bool is_fighter = false;
  bool in_active_fight = false;
  uint64_t message_seq = 0;
  std::vector<doa4::online_chat::ChatMessage> messages;
  std::vector<uint64_t> opponent_xuids;
  std::vector<std::string> opponent_names;
};

// Thread-safe snapshot for the UI thread.
LiveSnapshot Snapshot();

// Thread-safe: trims/validates and enqueues a UTF-8 message for native sub_8243D228 submission.
// Returns false if empty after trimming or if the outgoing queue is full.
bool QueueOutgoingMessage(std::string_view utf8);

// Lock-free: true on online Character/Stage Select and Ready-Up screens so sub_82792040 masks
// Xbox Back (0x0020) from the guest pad read (preventing Back from acting as Kick / B Cancel /
// Back to Lobby while toggling chat).
bool ShouldMaskGuestBackButton();

// Called while on DOA4's online ready-up screens (sub_824AFE60, sub_824AF790, sub_824AF148) so
// Xbox Back (0x0020) only toggles chat and cannot back the user out into the lobby.
void NoteReadyScreenFrame();

// Called from REX_HOOK_RAW(sub_824F4498) on live main guest frames (never during rollback resim).
void OnFrame(::PPCContext& ctx, uint8_t* base);

// Called from rpo_rollback_runtime.cpp immediately before / after LoadRpoCut.
doa4::online_chat::ChatRollbackSnapshot CaptureForRollback(const uint8_t* base);
void RestoreAfterRollback(uint8_t* base, const doa4::online_chat::ChatRollbackSnapshot& snap);

}  // namespace doa4::rpo::chat
