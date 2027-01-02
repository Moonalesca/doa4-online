// Guest audio safety hooks for Avatar TV spectating and all stages (see doa4_audio_guard.h).
#include "doa4_audio_guard.h"
#include "doa4_sdk.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__RtlEnterCriticalSection);
REX_EXTERN(__imp__RtlLeaveCriticalSection);
REX_EXTERN(__imp__sub_8277A998);
REX_EXTERN(__imp__sub_82541B80);
REX_EXTERN(__imp__sub_823EB380);
REX_EXTERN(__imp__sub_82566E80);
REX_EXTERN(__imp__sub_8296C020);
REX_EXTERN(sub_8277C718);
REX_EXTERN(sub_8277DAE0);
REX_EXTERN(sub_8277AAD8);
REX_EXTERN(sub_8277B888);
REX_EXTERN(sub_82541F00);
REX_EXTERN(sub_82973248);
REX_EXTERN(sub_829723B0);
}

namespace {

using namespace doa4::audio_guard;

// Xbox 360 flat guest address space spans up to 0xFFFFFFFF (0xE0000000..0xFFFFFFFF is the 64 KB
// physical heap where DOA4 allocates the 0x11000 voice-node arena DAT_8310b834 and XAudio buffers).
constexpr uint64_t kGuestFlatEnd = 0xFFFFF000ull;
constexpr uint32_t kVoiceArenaAddr = 0x82F52E84u;
constexpr uint32_t kVoiceNodeSize = 0x220u;
constexpr uint32_t kReverbThresholdAddr = 0x8217E8F4u;  // 0.01f

constexpr uint32_t kSndEnginePtrAddr = 0x831A7AC8u;
constexpr uint32_t kSndEngineVoiceBankOff = 0x60u;
constexpr uint32_t kVoiceBankListHeadOff = 0x0Cu;
constexpr uint32_t kVoiceBankCsOff = 0x10u;

constexpr uint32_t kVoiceNodeHandleOff = 0x10u;
constexpr uint32_t kVoiceNodeStateOff = 0x1Cu;
constexpr uint32_t kVoiceNodeStereo3DOff = 0x90u;
constexpr uint32_t kVoiceNodeNextOff = 0x120u;
constexpr uint32_t kVoiceNodePrevOff = 0x124u;
constexpr uint32_t kVoiceNodeWaveBankOff = 0x1F0u;
constexpr uint32_t kVoiceNodeSpreadOff = 0x218u;

constexpr uint32_t kAvatarTvFlagAddr = 0x830335E8u;
constexpr uint32_t kPrevPhaseByteAddr = 0x830AD3BEu;
constexpr uint32_t kStageDspStateAddr = 0x8310B830u;

// AudioDspReverb layout (verified from audiodsp_ReverbInitDefaults 0x82973248 & ApplyParameters 0x829723B0).
constexpr uint32_t kReverbParamsOff = 0x04u;
constexpr uint32_t kReverbParamsBytes = 21u * 4u;  // 21 words (+0x04..+0x57)
constexpr uint32_t kReverbSampleRateOff = 0x58u;
constexpr uint32_t kReverbWetMixOff = 0x5Cu;
constexpr uint32_t kReverbInputModeOff = 0x64u;

std::atomic<uint64_t> g_init_fail_caught{0};
std::atomic<uint64_t> g_pending_reap_marked{0};
std::atomic<uint64_t> g_reverb_nan_caught{0};

bool ValidRange(uint32_t addr, uint32_t size, bool write = false) {
  return addr >= 0x00010000u && size != 0u &&
         uint64_t(addr) + size <= kGuestFlatEnd &&
         doa4::sdk::IsGuestMapped(addr, size, write);
}

bool ValidPtr(uint32_t addr) {
  return ValidRange(addr, 1);
}

// Match the recompiler's address translation, which adds the physical alias
// offset on ARM64 hosts with 16 KiB pages. On other hosts GuestPtr is base+addr.
uint8_t* AudioGuestPtr(uint8_t* base, uint32_t addr) {
  return rex::memory::GuestPtr(base, addr);
}

uint32_t LoadU32(uint8_t* base, uint32_t addr) {
  if (!ValidRange(addr, 4)) return 0u;
  return rex::memory::load_and_swap<uint32_t>(AudioGuestPtr(base, addr));
}

void StoreU32(uint8_t* base, uint32_t addr, uint32_t v) {
  if (!ValidRange(addr, 4, true)) return;
  auto* ptr = AudioGuestPtr(base, addr);
  DOA4_RB_ANNOUNCE(ptr, 4);
  rex::memory::store_and_swap<uint32_t>(ptr, v);
}

float LoadF32(uint8_t* base, uint32_t addr) {
  if (!ValidRange(addr, 4)) return 0.0f;
  return rex::memory::load_and_swap<float>(AudioGuestPtr(base, addr));
}

void StoreF32(uint8_t* base, uint32_t addr, float v) {
  if (!ValidRange(addr, 4, true)) return;
  auto* ptr = AudioGuestPtr(base, addr);
  DOA4_RB_ANNOUNCE(ptr, 4);
  rex::memory::store_and_swap<float>(ptr, v);
}

void SanitizeVoiceNodeSpread(uint8_t* base, uint32_t node) {
  if (!ValidPtr(node)) return;
  const uint32_t is_stereo = LoadU32(base, node + kVoiceNodeStereo3DOff);
  if (is_stereo == 0u) return;
  const float cur = LoadF32(base, node + kVoiceNodeSpreadOff);
  const float clean = SanitizeStereoSpread(is_stereo, cur);
  if (clean != cur) {
    StoreF32(base, node + kVoiceNodeSpreadOff, clean);
  }
}

void CallLeaveCs(PPCContext& ctx, uint8_t* base, uint32_t cs_addr) {
  ctx.r3.u64 = cs_addr;
  __imp__RtlLeaveCriticalSection(ctx, base);
}

}  // namespace

// Hook 1: snd_AllocVoiceNodesForSource (0x8277A998).
// Prevents linking freed SndVoiceNodes into voiceBank->listHead when snd_InitVoiceNodeFromRequest
// returns 0x80004005 (E_FAIL != -1), prevents reverb-node writes into a freed primary node, and
// sanitizes stereo 3D spread == 0.0f before snd_UpdateVoices3DAndVolume computes 1.0f / spread.
REX_HOOK_RAW(sub_8277A998) {
  const uint32_t voice_bank = ctx.r3.u32;
  const uint32_t req = ctx.r4.u32;
  if (!base || !ValidRange(voice_bank, 0x20, true) || !ValidRange(req, 0x7C)) {
    // The original routine dereferences both arguments too; a fallback
    // would repeat the same invalid memory access.
    ctx.r3.s64 = -1;
    return;
  }

  const uint64_t saved_lr = ctx.lr;
  const uint32_t cs_addr = voice_bank + kVoiceBankCsOff;
  ctx.r3.u64 = cs_addr;
  __imp__RtlEnterCriticalSection(ctx, base);

  uint32_t tail = LoadU32(base, voice_bank + kVoiceBankListHeadOff);
  // Only a null next link marks a valid tail. Do not turn an invalid or
  // cyclic link into a new voice, which would overwrite unrelated memory.
  bool found_tail = false;
  for (uint32_t guard = 0; guard < 4096u; ++guard) {
    if ((tail & 3u) != 0u || !ValidRange(tail, kVoiceNodeNextOff + 4u, true)) break;
    const uint32_t next = LoadU32(base, tail + kVoiceNodeNextOff);
    if (next == 0u) {
      found_tail = true;
      break;
    }
    tail = next;
  }
  if (!found_tail) {
    static std::atomic<uint32_t> invalid_voice_lists{0};
    if (invalid_voice_lists.fetch_add(1, std::memory_order_relaxed) < 8u) {
      REXLOG_WARN("[doa4][AUDIO] invalid or cyclic voice list at {:08X}; rejecting unsafe allocation", tail);
    }
    CallLeaveCs(ctx, base, cs_addr);
    ctx.r3.s64 = -1;
    ctx.lr = saved_lr;
    return;
  }

  // Allocate and construct primary voice node.
  ctx.r3.u64 = kVoiceArenaAddr;
  ctx.r4.u64 = kVoiceNodeSize;
  ctx.r5.u64 = 2u;
  sub_8277C718(ctx, base);
  uint32_t n1 = ctx.r3.u32;
  if (ValidRange(n1, kVoiceNodeSize, true)) {
    ctx.r3.u64 = n1;
    sub_8277DAE0(ctx, base);
    n1 = ctx.r3.u32;
  }
  if (!ValidRange(n1, kVoiceNodeSize, true)) {
    CallLeaveCs(ctx, base, cs_addr);
    ctx.r3.s64 = -1;
    ctx.lr = saved_lr;
    return;
  }

  // Ensure unlinked pointers before init so failure frees cleanly without touching neighbors.
  StoreU32(base, n1 + kVoiceNodeNextOff, 0u);
  StoreU32(base, n1 + kVoiceNodePrevOff, 0u);

  ctx.r3.u64 = voice_bank;
  ctx.r4.u64 = req;
  ctx.r5.u64 = 2u;
  ctx.r6.u64 = n1;
  ctx.r7.u64 = 1u;
  sub_8277AAD8(ctx, base);
  const uint32_t rc1 = ctx.r3.u32;

  if (!VoiceInitSucceeded(rc1)) {
    const uint64_t n = g_init_fail_caught.fetch_add(1, std::memory_order_relaxed) + 1;
    if (n == 1 || (n % 200u) == 0u) {
      REXLOG_WARN("[doa4][AUDIO] caught voice init failure hr={:#x} (count={}); skipped linking freed node", rc1, n);
    }
    CallLeaveCs(ctx, base, cs_addr);
    // Normalize E_FAIL to -1 so callers checking `handle == -1` never treat a failed init as a live handle.
    ctx.r3.s64 = -1;
    ctx.lr = saved_lr;
    return;
  }

  // Link primary node and sanitize stereo spread.
  StoreU32(base, tail + kVoiceNodeNextOff, n1);
  StoreU32(base, n1 + kVoiceNodeNextOff, 0u);
  StoreU32(base, n1 + kVoiceNodePrevOff, tail);
  SanitizeVoiceNodeSpread(base, n1);

  // Optional reverb send voice node (request +0x70/+0x74/+0x78 > 0.01f).
  float reverb_send = 0.0f;
  if (LoadU32(base, req + 112u) != 0u) {
    const uint32_t ptr = LoadU32(base, req + 116u);
    if (ValidRange(ptr, 4)) reverb_send = LoadF32(base, ptr);
  } else {
    reverb_send = LoadF32(base, req + 120u);
  }
  const float threshold = LoadF32(base, kReverbThresholdAddr);
  if (reverb_send > threshold) {
    ctx.r3.u64 = kVoiceArenaAddr;
    ctx.r4.u64 = kVoiceNodeSize;
    ctx.r5.u64 = 2u;
    sub_8277C718(ctx, base);
    uint32_t n2 = ctx.r3.u32;
    if (ValidRange(n2, kVoiceNodeSize, true)) {
      ctx.r3.u64 = n2;
      sub_8277DAE0(ctx, base);
      n2 = ctx.r3.u32;
    }
    // If optional reverb-node allocation fails, keep the already-linked primary handle (rc1) rather than
    // returning -1 and orphaning the primary voice.
    if (ValidRange(n2, kVoiceNodeSize, true)) {
      StoreU32(base, n2 + kVoiceNodeNextOff, 0u);
      StoreU32(base, n2 + kVoiceNodePrevOff, 0u);
      ctx.r3.u64 = voice_bank;
      ctx.r4.u64 = req;
      ctx.r5.u64 = 3u;
      ctx.r6.u64 = n2;
      ctx.r7.u64 = 0u;
      sub_8277AAD8(ctx, base);
      const uint32_t rc2 = ctx.r3.u32;
      if (VoiceInitSucceeded(rc2)) {
        StoreU32(base, n1 + kVoiceNodeNextOff, n2);
        StoreU32(base, n2 + kVoiceNodeNextOff, 0u);
        StoreU32(base, n2 + kVoiceNodePrevOff, n1);
        SanitizeVoiceNodeSpread(base, n2);
      } else {
        const uint64_t n = g_init_fail_caught.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n == 1 || (n % 200u) == 0u) {
          REXLOG_WARN("[doa4][AUDIO] caught reverb voice init failure hr={:#x} (count={})", rc2, n);
        }
      }
    }
  }

  CallLeaveCs(ctx, base, cs_addr);
  ctx.r3.u64 = rc1;
  ctx.lr = saved_lr;
}

// Hook 2: snd_DestroyWaveBank (0x82541B80).
// Marks pending-start (state == 2) voice nodes referencing the wavebank being destroyed with
// handle = -1 so snd_ReapStoppedVoices / snd_ReapFinishedVoices reclaim them instead of leaking
// slots permanently from the 0x11000-byte arena.
REX_HOOK_RAW(sub_82541B80) {
  const uint32_t wave_bank = ctx.r3.u32;
  if (base && ValidPtr(wave_bank)) {
    const uint32_t eng = LoadU32(base, kSndEnginePtrAddr);
    const uint32_t voice_bank = ValidPtr(eng) ? LoadU32(base, eng + kSndEngineVoiceBankOff) : 0u;
    if (ValidPtr(voice_bank)) {
      const uint64_t saved_r3 = ctx.r3.u64;
      const uint64_t saved_lr = ctx.lr;
      const uint32_t cs_addr = voice_bank + kVoiceBankCsOff;
      ctx.r3.u64 = cs_addr;
      __imp__RtlEnterCriticalSection(ctx, base);

      uint32_t head = LoadU32(base, voice_bank + kVoiceBankListHeadOff);
      uint32_t cur = ValidPtr(head) ? LoadU32(base, head + kVoiceNodeNextOff) : 0u;
      uint32_t guard = 0;
      uint32_t marked = 0;
      while (ValidPtr(cur) && guard++ < 4096u) {
        const uint32_t node_wb = LoadU32(base, cur + kVoiceNodeWaveBankOff);
        const uint32_t node_state = LoadU32(base, cur + kVoiceNodeStateOff);
        if (ShouldMarkPendingVoiceForReap(node_wb, wave_bank, node_state)) {
          StoreU32(base, cur + kVoiceNodeHandleOff, kVoiceHandleInvalid);
          ++marked;
        }
        cur = LoadU32(base, cur + kVoiceNodeNextOff);
      }

      CallLeaveCs(ctx, base, cs_addr);
      ctx.r3.u64 = saved_r3;
      ctx.lr = saved_lr;
      if (marked != 0u) {
        const uint64_t total = g_pending_reap_marked.fetch_add(marked, std::memory_order_relaxed) + marked;
        if (total == marked || (total % 50u) == 0u) {
          REXLOG_INFO("[doa4][AUDIO] marked {} pending state==2 voice(s) for reap on wavebank destroy (total={})",
                      marked, total);
        }
      }
    }
  }
  __imp__sub_82541B80(ctx, base);
}

// Hook 3: fight_ApplyRecordHeader (0x823EB380).
// In Avatar TV spectating (DAT_830335e8 != 0), DOA4 skips stopping stage cues on phase-1 resets
// because its normal mode-6 call on 0x30000000..0x3FFFFFFF is exclusive (stops everything outside
// 0x3xxxxxxx, which would kill lobby avatar SFX in 0x7xxxxxxx and lobby BGM/ambient in 0x9xxxxxxx).
// Stop stage/fight cues with inclusive mode-5 ranges BEFORE calling __imp__sub_823EB380 while
// preserving 0x3xxxxxxx, 0x7xxxxxxx, 0x9xxxxxxx, and 0xFxxxxxxx.
REX_HOOK_RAW(sub_823EB380) {
  if (base && ValidPtr(ctx.r3.u32)) {
    const uint8_t rec_phase = *AudioGuestPtr(base, ctx.r3.u32) & 0x7u;
    const uint8_t prev_phase = *AudioGuestPtr(base, kPrevPhaseByteAddr);
    const uint32_t tv_flag = LoadU32(base, kAvatarTvFlagAddr);
    if (ShouldStopAvatarTvStageVoices(rec_phase, prev_phase, tv_flag)) {
      const uint32_t eng = LoadU32(base, kSndEnginePtrAddr);
      const uint32_t voice_bank = ValidPtr(eng) ? LoadU32(base, eng + kSndEngineVoiceBankOff) : 0u;
      if (ValidPtr(voice_bank)) {
        const uint64_t saved_r3 = ctx.r3.u64;
        const uint64_t saved_r4 = ctx.r4.u64;
        const uint64_t saved_r5 = ctx.r5.u64;
        const uint64_t saved_r6 = ctx.r6.u64;
        const uint64_t saved_lr = ctx.lr;
        for (const auto& r : kAvatarTvStopRanges) {
          ctx.r3.u64 = voice_bank;
          ctx.r4.u64 = r.min_id;
          ctx.r5.u64 = r.max_id;
          ctx.r6.u64 = kAvatarTvStopFilterMode;
          sub_8277B888(ctx, base);
        }
        ctx.r3.u64 = saved_r3;
        ctx.r4.u64 = saved_r4;
        ctx.r5.u64 = saved_r5;
        ctx.r6.u64 = saved_r6;
        ctx.lr = saved_lr;
      }
    }
  }
  __imp__sub_823EB380(ctx, base);
}

// Hook 4: stage_LoadObjectForCurrentSlot (0x82566E80).
// Clears stale stage reverb DSP left enabled by a prior reverb stage (0x0C/0x0D/0x13/0x1C)
// when loading a stage for Avatar TV spectating.
REX_HOOK_RAW(sub_82566E80) {
  __imp__sub_82566E80(ctx, base);
  if (base && ShouldResetStaleAvatarTvReverb(LoadU32(base, kAvatarTvFlagAddr),
                                             LoadU32(base, kStageDspStateAddr))) {
    const uint32_t eng = LoadU32(base, kSndEnginePtrAddr);
    if (ValidPtr(eng)) {
      const uint64_t saved_r3 = ctx.r3.u64;
      const double saved_f1 = ctx.f1.f64;
      const uint64_t saved_lr = ctx.lr;
      ctx.r3.u64 = 0u;
      ctx.f1.f64 = 1.0;
      sub_82541F00(ctx, base);
      ctx.r3.u64 = saved_r3;
      ctx.f1.f64 = saved_f1;
      ctx.lr = saved_lr;
    }
  }
}

// Hook 5: audiodsp_ProcessReverbBlock (0x8296C020).
// Prevents a non-finite sample in the wet-only reverb IIR from permanently poisoning the reverb
// submix (which sums into mastering and triggers silent StreamGuard zeroing across stages).
// On detection, zeroes the 5 wet output buffers and resets the poisoned AudioDspReverb delay lines
// & damping filters while preserving the active stage reverb parameters.
REX_HOOK_RAW(sub_8296C020) {
  uint32_t out_ptrs[5]{};
  const uint32_t reverb = ctx.r3.u32;
  const uint32_t out_arr = ctx.r5.u32;
  const uint32_t sample_count = ctx.r6.u32;
  const bool have_out = base != nullptr && ValidRange(out_arr, 5u * 4u) && sample_count > 0u && sample_count <= 4096u;
  if (have_out) {
    for (int ch = 0; ch < 5; ++ch) {
      out_ptrs[ch] = LoadU32(base, out_arr + uint32_t(ch) * 4u);
    }
  }
  __imp__sub_8296C020(ctx, base);
  uint8_t* out_channels[5]{};
  if (have_out) {
    for (int ch = 0; ch < 5; ++ch) {
      if (ValidRange(out_ptrs[ch], sample_count * 4u, true)) {
        out_channels[ch] = AudioGuestPtr(base, out_ptrs[ch]);
      }
    }
  }
  if (have_out && SanitizeBigEndianReverbChannels(out_channels, sample_count,
        [](uint8_t* ptr, size_t bytes) {
          DOA4_RB_ANNOUNCE(ptr, bytes);
          (void)ptr;
          (void)bytes;
        })) {
    if (ValidRange(reverb, 0x68u, true)) {
      const uint32_t saved_vtable = LoadU32(base, reverb);
      uint8_t saved_params[kReverbParamsBytes]{};
      std::memcpy(saved_params, AudioGuestPtr(base, reverb + kReverbParamsOff), kReverbParamsBytes);
      const float saved_sample_rate = LoadF32(base, reverb + kReverbSampleRateOff);
      const float saved_wet_mix = LoadF32(base, reverb + kReverbWetMixOff);
      const uint32_t saved_input_mode = LoadU32(base, reverb + kReverbInputModeOff);

      const uint64_t saved_r3 = ctx.r3.u64;
      const uint64_t saved_r4 = ctx.r4.u64;
      const uint64_t saved_r5 = ctx.r5.u64;
      const uint64_t saved_r6 = ctx.r6.u64;
      const uint64_t saved_r7 = ctx.r7.u64;
      const uint64_t saved_r8 = ctx.r8.u64;
      const uint64_t saved_r9 = ctx.r9.u64;
      const uint64_t saved_r10 = ctx.r10.u64;
      const uint64_t saved_r11 = ctx.r11.u64;
      const uint64_t saved_r12 = ctx.r12.u64;
      const uint64_t saved_lr = ctx.lr;
      const PPCRegister saved_fprs[14] = {ctx.f0, ctx.f1, ctx.f2,  ctx.f3,  ctx.f4,  ctx.f5,  ctx.f6,
                                          ctx.f7, ctx.f8, ctx.f9,  ctx.f10, ctx.f11, ctx.f12, ctx.f13};

      // Clear all 40+ delay lines and damping filter histories.
      ctx.r3.u64 = reverb;
      sub_82973248(ctx, base);

      // Restore runtime vtable, input mode, and active parameters if finite.
      StoreU32(base, reverb, saved_vtable);
      StoreU32(base, reverb + kReverbInputModeOff, saved_input_mode);
      if (std::isfinite(saved_sample_rate) && saved_sample_rate > 0.0f && std::isfinite(saved_wet_mix)) {
        StoreF32(base, reverb + kReverbSampleRateOff, saved_sample_rate);
        StoreF32(base, reverb + kReverbWetMixOff, saved_wet_mix);
        auto* params = AudioGuestPtr(base, reverb + kReverbParamsOff);
        DOA4_RB_ANNOUNCE(params, kReverbParamsBytes);
        std::memcpy(params, saved_params, kReverbParamsBytes);
        ctx.r3.u64 = reverb;
        ctx.r4.u64 = reverb + kReverbParamsOff;
        sub_829723B0(ctx, base);
      }

      ctx.r3.u64 = saved_r3;
      ctx.r4.u64 = saved_r4;
      ctx.r5.u64 = saved_r5;
      ctx.r6.u64 = saved_r6;
      ctx.r7.u64 = saved_r7;
      ctx.r8.u64 = saved_r8;
      ctx.r9.u64 = saved_r9;
      ctx.r10.u64 = saved_r10;
      ctx.r11.u64 = saved_r11;
      ctx.r12.u64 = saved_r12;
      ctx.lr = saved_lr;
      ctx.f0 = saved_fprs[0];   ctx.f1 = saved_fprs[1];   ctx.f2 = saved_fprs[2];   ctx.f3 = saved_fprs[3];
      ctx.f4 = saved_fprs[4];   ctx.f5 = saved_fprs[5];   ctx.f6 = saved_fprs[6];   ctx.f7 = saved_fprs[7];
      ctx.f8 = saved_fprs[8];   ctx.f9 = saved_fprs[9];   ctx.f10 = saved_fprs[10]; ctx.f11 = saved_fprs[11];
      ctx.f12 = saved_fprs[12]; ctx.f13 = saved_fprs[13];
    }
    const uint64_t n = g_reverb_nan_caught.fetch_add(1, std::memory_order_relaxed) + 1;
    if (n == 1 || (n % 500u) == 0u) {
      REXLOG_WARN("[doa4][AUDIO] sanitized non-finite reverb output block and reset reverb DSP state (count={})", n);
    }
  }
}
