// Guest hooks for DOA ONLINE post-match ready-up & back-out.
//
// Hooks:
// - sub_824AFE60 (recomp.15.cpp:51198): post-match screen update.
//   Runs only when rpo::live::Online() is true and no online dialog is open (*(u32*)0x830CA810 == 0).
//   Reads queue state from 0x833FBF68 and member names from 0x833F81D0, ticks rpo::ready::State,
//   sends 0xFFB2 WAIT/READY packets over rpo::live::SendReadyPacket, calls DOA4's native
//   sub_8243D4C0() on challenger B press or 20s timeout, and publishes HudState for NetOverlay.
// - sub_824A6388 (recomp.15.cpp:28593): button check (0x821B7458 = A).
//   Only active while inside sub_824AFE60 (t_in_postmatch). Suppresses leader A while any required
//   challenger has announced WAIT, records leader_wants_continue, and fires A once all are READY.
// - sub_824A68D0: leader auto-continue timer check.
//   Only active while inside sub_824AFE60 (t_in_postmatch). Suppresses auto-continue (returns 1)
//   while gated and records leader_wants_continue.

#include "rpo_ready_hooks.h"

#include <chrono>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <span>
#include <string>
#include <vector>

#include <rex/ppc/hook.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>

#include "generated/default/dead_or_alive_4_funcs.h"
#include "rpo_addr.h"
#include "rpo_chat_hooks.h"
#include "rpo_live.h"
#include "rpo_ready.h"

extern "C" {
REX_EXTERN(__imp__sub_824AFE60);
REX_EXTERN(__imp__sub_824AF790);
REX_EXTERN(__imp__sub_824A6388);
REX_EXTERN(__imp__sub_824A68D0);
}

namespace {

constexpr uint32_t kRoomObj = 0x833FBF68u;
constexpr uint32_t kMemberTable = 0x833F81D0u;
constexpr uint32_t kMemberStride = 396u;
constexpr uint32_t kMemberCountOffset = 6336u;
constexpr uint32_t kMgrPtrAddr = 0x82E6EC10u;
constexpr uint32_t kDialogFlagAddr = 0x830CA810u;
constexpr uint32_t kBtnDescA = 0x821B7458u;
constexpr uint32_t kBtnDescB = 0x821B7460u;

std::mutex g_state_mu;
doa4::rpo::ready::State g_state;
std::once_flag g_sink_once;

thread_local bool t_in_postmatch = false;
thread_local bool t_gate_leader_continue = false;
thread_local bool t_fire_leader_continue = false;

uint64_t NowMs() {
  return static_cast<uint64_t>(
      std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
          .count());
}

uint32_t LoadU32(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint16_t LoadU16(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint16_t>(base + addr);
}

uint64_t LoadU64(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

std::string LookupMemberName(uint8_t* base, uint64_t xuid) {
  const uint32_t count = LoadU32(base, kMemberTable + kMemberCountOffset);
  const uint32_t clamped = count > 16u ? 16u : count;
  for (uint32_t i = 0; i < clamped; ++i) {
    const uint32_t entry = kMemberTable + i * kMemberStride;
    if (LoadU64(base, entry + 18u) == xuid) {
      char buf[17]{};
      std::memcpy(buf, base + entry, 16);
      buf[16] = '\0';
      return std::string(buf);
    }
  }
  return {};
}

bool PollNativeButton(PPCContext& ctx, uint8_t* base, uint32_t desc_addr, uint32_t pad_slot) {
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  ctx.r3.u64 = desc_addr;
  ctx.r4.u64 = pad_slot;
  __imp__sub_824A6388(ctx, base);
  const bool pressed = (ctx.r3.u32 & 0xFFu) != 0;
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  return pressed;
}

int CallRole(PPCContext& ctx, uint8_t* base) {
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  sub_8243C3B0(ctx, base);
  const int role = ctx.r3.s32;
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  return role;
}

uint32_t CallRequiredCount(PPCContext& ctx, uint8_t* base) {
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  sub_824B10C8(ctx, base);
  const uint32_t min_q = ctx.r3.u32;
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  sub_8243D6C8(ctx, base);
  const uint32_t active_fighters = ctx.r3.u32;
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  return active_fighters > min_q ? active_fighters : min_q;
}

void CallNativeLeaveQueue(PPCContext& ctx, uint8_t* base) {
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  sub_8243D4C0(ctx, base);
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

}  // namespace

void doa4::rpo::ready::InstallSink() {
  std::call_once(g_sink_once, [] {
    doa4::rpo::live::SetReadyPacketSink([](uint32_t from, std::span<const uint8_t> payload) {
      const auto pkt = doa4::rpo::ready::Decode(payload);
      if (!pkt) return;
      // Authenticate payload sender_xuid against the carrier-verified sender player number.
      const auto sender_num = doa4::rpo::NumberOfXuid(pkt->sender_xuid);
      if (!sender_num || *sender_num != from) return;
      std::lock_guard<std::mutex> lock(g_state_mu);
      g_state.OnPacket(*pkt, NowMs());
    });
  });
}

namespace {

void RunPostMatchHook(PPCContext& ctx, uint8_t* base, void (*orig)(PPCContext&, uint8_t*)) {
  if (!doa4::rpo::live::Online()) {
    orig(ctx, base);
    return;
  }

  doa4::rpo::chat::NoteReadyScreenFrame();
  doa4::rpo::ready::InstallSink();

  const uint64_t now = NowMs();
  const bool dialog_open = LoadU32(base, kDialogFlagAddr) != 0;
  const uint32_t mgr = LoadU32(base, kMgrPtrAddr);

  if (dialog_open || mgr == 0 || doa4::rpo::live::CurrentRoomCrossplay()) {
    doa4::rpo::ready::PublishHud(doa4::rpo::ready::HudState{}, now);
    orig(ctx, base);
    return;
  }

  const uint64_t local_xuid = LoadU64(base, mgr + 4336u);
  const uint32_t pad_slot = LoadU32(base, mgr + 4380u);
  const uint8_t room_mode = rex::memory::load<uint8_t>(base + kRoomObj + 4u);
  const uint8_t queue_gen = rex::memory::load<uint8_t>(base + kRoomObj + 57u);
  const uint32_t queue_count =
      (static_cast<uint32_t>(LoadU16(base, kRoomObj + 58u)) << 16) | static_cast<uint32_t>(LoadU16(base, kRoomObj + 60u));
  const bool leaving = LoadU32(base, kRoomObj + 912u) == 2u;

  const int role = CallRole(ctx, base);
  const uint32_t req_count = CallRequiredCount(ctx, base);

  doa4::rpo::ready::TickInput in;
  in.now_ms = now;
  in.room_mode = room_mode;
  in.queue_gen = queue_gen;
  in.local_xuid = local_xuid;
  in.role = role;
  in.required_count = req_count;
  in.leaving = leaving;

  const uint32_t clamped_q = queue_count > 16u ? 16u : queue_count;
  in.queue.reserve(clamped_q);
  for (uint32_t i = 0; i < clamped_q; ++i) {
    const uint64_t xuid = LoadU64(base, kRoomObj + 62u + i * 12u);
    in.queue.push_back(doa4::rpo::ready::QueueSlot{xuid, LookupMemberName(base, xuid)});
  }

  // Only poll A/B for non-leader challengers (leader uses DOA4's own A/B checks inside orig).
  if (role != 1 && room_mode != 1 && room_mode != 2 && !leaving) {
    const size_t req_end = in.queue.size() < req_count ? in.queue.size() : req_count;
    bool is_challenger = false;
    for (size_t i = 1; i < req_end; ++i) {
      if (in.queue[i].xuid == local_xuid) {
        is_challenger = true;
        break;
      }
    }
    if (is_challenger) {
      in.press_a = PollNativeButton(ctx, base, kBtnDescA, pad_slot);
      in.press_b = PollNativeButton(ctx, base, kBtnDescB, pad_slot);
    }
  }

  doa4::rpo::ready::TickOutput out;
  {
    std::lock_guard<std::mutex> lock(g_state_mu);
    out = g_state.Tick(in);
  }

  if (out.send_to_leader && out.leader_xuid != 0) {
    const auto bytes = doa4::rpo::ready::Encode(*out.send_to_leader);
    doa4::rpo::live::SendReadyPacket(out.leader_xuid, bytes);
  }
  if (out.trigger_back_out) {
    CallNativeLeaveQueue(ctx, base);
  }
  if (out.notify_challenger_turn) {
    doa4::rpo::ready::NoteChallengerTurn();
  }
  doa4::rpo::ready::PublishHud(out.hud, now);

  t_in_postmatch = true;
  t_gate_leader_continue = out.gate_leader_continue;
  t_fire_leader_continue = out.fire_leader_continue;
  orig(ctx, base);
  t_in_postmatch = false;
  t_gate_leader_continue = false;
  t_fire_leader_continue = false;
}

}  // namespace

REX_HOOK_RAW(sub_824AFE60) { RunPostMatchHook(ctx, base, __imp__sub_824AFE60); }

REX_HOOK_RAW(sub_824AF790) { RunPostMatchHook(ctx, base, __imp__sub_824AF790); }

REX_HOOK_RAW(sub_824A6388) {
  if (t_in_postmatch && ctx.r3.u32 == kBtnDescA) {
    if (t_fire_leader_continue) {
      t_fire_leader_continue = false;
      ctx.r3.u64 = 1;
      return;
    }
    __imp__sub_824A6388(ctx, base);
    if ((ctx.r3.u32 & 0xFFu) != 0 && t_gate_leader_continue) {
      std::lock_guard<std::mutex> lock(g_state_mu);
      g_state.NoteLeaderWantsContinue();
      ctx.r3.u64 = 0;
    }
    return;
  }
  __imp__sub_824A6388(ctx, base);
}

REX_HOOK_RAW(sub_824A68D0) {
  __imp__sub_824A68D0(ctx, base);
  if (t_in_postmatch && ctx.r3.u32 == 0 && t_gate_leader_continue) {
    std::lock_guard<std::mutex> lock(g_state_mu);
    g_state.NoteLeaderWantsContinue();
    ctx.r3.u64 = 1;  // non-zero suppresses auto-continue until challengers are ready
  }
}
