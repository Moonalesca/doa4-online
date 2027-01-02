// Guest hooks for DOA4 Online match & spectator chat. See rpo_chat_hooks.h.

#include "rpo_chat_hooks.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <deque>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "../doa4_sdk.h"
#include "../doa4_unlocked_fps.h"
#include "../rollback/rb_announce.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rp_hash.h"
#include "rp_net.h"
#include "rpo_live.h"
#include "rpo_match.h"

extern "C" {
REX_EXTERN(__imp__sub_82430A68);
REX_EXTERN(__imp__sub_824AF148);
REX_EXTERN(__imp__sub_824B2150);
}

namespace {

namespace oc = doa4::online_chat;
namespace mt = doa4::rpo::match;
namespace live = doa4::rpo::live;

constexpr uint32_t kNetmatchAddr = doa4::rp::hash::kNetmatch;  // 0x830C1CB0
constexpr size_t kMaxOutgoingQueue = 8u;

struct SharedChatState {
  std::mutex mu;
  doa4::rpo::chat::LiveSnapshot snap;
  std::deque<std::string> outgoing;
};

SharedChatState& ChatState() {
  // Never destroyed during shutdown so guest threads never race teardown.
  static SharedChatState* s = new SharedChatState;
  return *s;
}

std::atomic<uint64_t> g_frame_counter{0};
std::atomic<uint64_t> g_last_lobby_frame{0};
std::atomic<uint64_t> g_last_ready_frame{0};
std::atomic<bool> g_mask_guest_back{false};

uint32_t LoadU32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint64_t LoadU64(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

void StoreU32(uint8_t* base, uint32_t addr, uint32_t val) {
  DOA4_RB_ANNOUNCE(base + addr, 4u);
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

uint64_t ReadLocalXuid(const uint8_t* base) {
  const std::optional<uint32_t> at = mt::LocalIdAt(LoadU32(base, mt::kLocalIdPointer));
  return at ? LoadU64(base, *at) : 0u;
}

std::vector<oc::ChatMessage> SnapshotGuestRing(const uint8_t* base) {
  const uint32_t head = LoadU32(base, oc::kRingHeadAddr);
  const uint32_t tail = LoadU32(base, oc::kRingTailAddr);
  std::vector<oc::ChatMessage> msgs =
      oc::ReadChatRing(std::span<const uint8_t>(base + oc::kRingBase, oc::kRingBytes), head, tail);
  for (oc::ChatMessage& m : msgs) {
    m.text = oc::CensorChatText(m.text);
  }
  return msgs;
}

void ReadMatchOpponents(const uint8_t* base, const mt::NetmatchView& nm, uint64_t local_id,
                        std::vector<uint64_t>& out_xuids, std::vector<std::string>& out_names) {
  out_xuids.clear();
  out_names.clear();
  const uint32_t limit = std::min<uint32_t>(nm.members, mt::kNmMaxIds);
  for (uint32_t i = 0; i < limit; ++i) {
    const uint64_t id = nm.ids[i];
    if (id != 0u && id != local_id) {
      out_xuids.push_back(id);
    }
  }
  if (out_xuids.empty()) return;

  namespace rn = doa4::rp::net;
  const uint32_t mcount = LoadU32(base, rn::kMemberCountAt);
  if (mcount == 0u || mcount > rn::kMaxMembers) return;
  for (uint32_t i = 0; i < mcount; ++i) {
    const uint32_t entry = rn::kMemberTable + i * rn::kMemberStride;
    const uint64_t mid = rex::memory::load_and_swap<uint64_t>(base + entry + rn::kIdAt);
    bool is_opp = false;
    for (uint64_t opp : out_xuids) {
      if (opp == mid) {
        is_opp = true;
        break;
      }
    }
    if (!is_opp) continue;
    const char* raw = reinterpret_cast<const char*>(base + entry);
    size_t len = 0;
    while (len < rn::kNameBytes && raw[len] != '\0') ++len;
    if (len > 0) {
      out_names.emplace_back(raw, len);
    }
  }
}

bool MessagesEqual(const std::vector<oc::ChatMessage>& a, const std::vector<oc::ChatMessage>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].sender_xuid != b[i].sender_xuid || a[i].type_and_channel != b[i].type_and_channel ||
        a[i].sender != b[i].sender || a[i].text != b[i].text) {
      return false;
    }
  }
  return true;
}

void SubmitToNativeChat(PPCContext& ctx, uint8_t* base, std::string_view utf8_msg) {
  std::array<uint8_t, (oc::kMaxMessageUnits + 1u) * 2u> utf16_be{};
  const size_t units = oc::EncodeUtf8ToBeUtf16(utf8_msg, utf16_be.data(), oc::kMaxMessageUnits);
  if (units == 0u) return;

  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;

  // Allocate 256-byte 16-byte-aligned scratch frame below r1 with back-chain.
  const uint32_t sp = (ctx.r1.u32 - 256u) & ~15u;
  const uint32_t text_guest_addr = sp + 0x40u;
  StoreU32(base, sp, ctx.r1.u32);
  DOA4_RB_ANNOUNCE(base + text_guest_addr, utf16_be.size());
  std::memcpy(base + text_guest_addr, utf16_be.data(), utf16_be.size());

  ctx.r1.u64 = sp;
  ctx.r3.u64 = text_guest_addr;
  ctx.r4.u64 = 0u;  // normal 63-char room chat channel
  sub_8243D228(ctx, base);

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

}  // namespace

// Stamp frame counter while DOA4's 3D Room Chat Lobby scene is actively stepping.
REX_HOOK_RAW(sub_824B2150) {
  g_last_lobby_frame.store(g_frame_counter.load(std::memory_order_relaxed), std::memory_order_relaxed);
  __imp__sub_824B2150(ctx, base);
}

// Stamp frame counter while DOA4's team-mode ready-up screen is actively stepping.
REX_HOOK_RAW(sub_824AF148) {
  if (live::Online()) {
    doa4::rpo::chat::NoteReadyScreenFrame();
  }
  __imp__sub_824AF148(ctx, base);
}

// Snapshot native chat ring and bump monotonic message_seq on every received or locally echoed chat packet.
REX_HOOK_RAW(sub_82430A68) {
  __imp__sub_82430A68(ctx, base);
  if (!live::InRoom()) return;
  const uint32_t head = LoadU32(base, oc::kRingHeadAddr);
  if (head == 0u) return;
  std::vector<oc::ChatMessage> msgs = SnapshotGuestRing(base);
  SharedChatState& st = ChatState();
  std::lock_guard<std::mutex> lk(st.mu);
  st.snap.messages = std::move(msgs);
  ++st.snap.message_seq;
}

namespace doa4::rpo::chat {

LiveSnapshot Snapshot() {
  SharedChatState& st = ChatState();
  std::lock_guard<std::mutex> lk(st.mu);
  return st.snap;
}

bool QueueOutgoingMessage(std::string_view utf8) {
  std::string cleaned = oc::PrepareOutgoingMessage(utf8);
  if (cleaned.empty()) return false;
  SharedChatState& st = ChatState();
  std::lock_guard<std::mutex> lk(st.mu);
  if (!st.snap.in_room || st.outgoing.size() >= kMaxOutgoingQueue) return false;
  st.outgoing.push_back(std::move(cleaned));
  return true;
}

bool ShouldMaskGuestBackButton() { return g_mask_guest_back.load(std::memory_order_relaxed); }

void NoteReadyScreenFrame() {
  g_last_ready_frame.store(g_frame_counter.load(std::memory_order_relaxed), std::memory_order_relaxed);
  if (live::InRoom()) {
    g_mask_guest_back.store(true, std::memory_order_relaxed);
  }
}

void OnFrame(PPCContext& ctx, uint8_t* base) {
  const uint64_t frame = g_frame_counter.fetch_add(1u, std::memory_order_relaxed) + 1u;
  const uint32_t head = LoadU32(base, oc::kRingHeadAddr);
  const uint32_t tail = LoadU32(base, oc::kRingTailAddr);
  const bool in_room = live::InRoom() && (head != 0u);

  if (!in_room) {
    g_last_ready_frame.store(0u, std::memory_order_relaxed);
    g_mask_guest_back.store(false, std::memory_order_relaxed);
    SharedChatState& st = ChatState();
    std::lock_guard<std::mutex> lk(st.mu);
    st.snap.in_room = false;
    st.snap.in_lobby_scene = false;
    st.snap.is_fighter = false;
    st.snap.in_active_fight = false;
    st.snap.messages.clear();
    st.snap.opponent_xuids.clear();
    st.snap.opponent_names.clear();
    st.outgoing.clear();
    return;
  }

  const uint64_t lobby_frame = g_last_lobby_frame.load(std::memory_order_relaxed);
  const bool in_lobby_scene = (lobby_frame != 0u) && (frame >= lobby_frame) && ((frame - lobby_frame) <= 1u);
  const uint64_t ready_frame = g_last_ready_frame.load(std::memory_order_relaxed);
  const bool in_ready_screen = (ready_frame != 0u) && (frame >= ready_frame) && ((frame - ready_frame) <= 1u);

  const mt::NetmatchView nm = mt::ReadNetmatch(base + kNetmatchAddr);
  const uint64_t local_id = ReadLocalXuid(base);
  const bool is_fighter = (nm.state == 3u) && mt::FindLocal(nm, local_id).is_member;
  const bool in_active_fight =
      is_fighter && (base[doa4::unlocked_fps::kSceneStateAddr] == doa4::unlocked_fps::kSceneFight);
  g_mask_guest_back.store(
      oc::ShouldMaskGuestBackButton(true, in_lobby_scene, is_fighter, in_active_fight, in_ready_screen),
      std::memory_order_relaxed);

  std::vector<uint64_t> opp_xuids;
  std::vector<std::string> opp_names;
  if (is_fighter) {
    ReadMatchOpponents(base, nm, local_id, opp_xuids, opp_names);
  }

  std::string to_send;
  {
    SharedChatState& st = ChatState();
    std::lock_guard<std::mutex> lk(st.mu);
    st.snap.in_room = true;
    st.snap.in_lobby_scene = in_lobby_scene;
    st.snap.is_fighter = is_fighter;
    st.snap.in_active_fight = in_active_fight;
    st.snap.opponent_xuids = std::move(opp_xuids);
    st.snap.opponent_names = std::move(opp_names);

    // Reconcile room-reset clears or initial sync if messages arrived before our first snapshot.
    if (head == tail) {
      if (!st.snap.messages.empty()) st.snap.messages.clear();
    } else if (st.snap.messages.empty()) {
      std::vector<oc::ChatMessage> synced = SnapshotGuestRing(base);
      if (!MessagesEqual(st.snap.messages, synced)) {
        st.snap.messages = std::move(synced);
      }
    }

    if (oc::CanSubmitNativeChat(!st.outgoing.empty(), LoadU32(base, oc::kPendingFlagAddr),
                                LoadU32(base, oc::kVerifyOpPtrAddr))) {
      to_send = std::move(st.outgoing.front());
      st.outgoing.pop_front();
    }
  }

  if (!to_send.empty()) {
    SubmitToNativeChat(ctx, base, to_send);
  }
}

oc::ChatRollbackSnapshot CaptureForRollback(const uint8_t* base) {
  return oc::CaptureRollbackSnapshot([base](uint32_t addr, uint8_t* out, uint32_t len) -> bool {
    if (!doa4::sdk::IsGuestMapped(addr, len, false)) return false;
    std::memcpy(out, base + addr, len);
    return true;
  });
}

void RestoreAfterRollback(uint8_t* base, const oc::ChatRollbackSnapshot& snap) {
  oc::RestoreRollbackSnapshot(snap, [base](uint32_t addr, const uint8_t* in, uint32_t len) -> bool {
    if (!doa4::sdk::IsGuestMapped(addr, len, true)) return false;
    DOA4_RB_ANNOUNCE(base + addr, len);
    std::memcpy(base + addr, in, len);
    return true;
  });
}

}  // namespace doa4::rpo::chat
