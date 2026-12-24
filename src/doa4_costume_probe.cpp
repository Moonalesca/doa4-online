// Headless persistent costume probe server inside dead_or_alive_4.
// Executes DOA4's exact compiled PPC skeleton solver (sub_8241AEA8) and matrix
// slerp (sub_827321A8) natively on both Windows and Linux with zero GUI/GPU/audio
// initialization, serving framed binary batches over stdin/stdout.

#include "doa4_costume_probe.h"
#include "doa4_costumes.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <io.h>
#include <windows.h>
#else
#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <unistd.h>
#if defined(__linux__)
#include <sys/prctl.h>
#endif
#endif

#include <rex/app/app.h>
#include <rex/kernel/heap.h>
#include <rex/kernel/title_paths.h>
#include <rex/kernel/title_runtime.h>
#include <rex/ppc/context.h>
#include <rex/ppc/recompiled_code.h>
#if defined(DOA4_ROLLBACK)
#include <rex/kernel/savestate_glue.h>
#include <rex/savestate.h>
#endif

#include "generated/default/dead_or_alive_4_init.h"

namespace doa4::costume_probe {

namespace {

constexpr uint32_t kOpQuit = 0;
constexpr uint32_t kOpSkeletonBatch = 1;
constexpr uint32_t kOpPaletteBatch = 2;

constexpr uint32_t kStatusOk = 0;
constexpr uint32_t kStatusError = 1;

// Max single request payload (64 MiB — far above any costume batch).
constexpr uint32_t kMaxPayloadBytes = 64u * 1024u * 1024u;

// DOA4 Rev 1 (DOA4.1) guest addresses matching generated/default/dead_or_alive_4_recomp.2.cpp & .95.cpp.
constexpr uint32_t kFnSkeletonSolve = 0x8241AEA8u;
constexpr uint32_t kFnPaletteMid = 0x823503A0u;

constexpr uint32_t kAddrGameModeByte = 0x82FCC952u;
constexpr uint32_t kAddrSpecialFloorFlag = 0x831019ECu;
constexpr uint32_t kAddrBonesBase = 0x8302F090u;       // 32 * 64 = 0x800 bytes for side 0
constexpr uint32_t kAddrForearmTwist = 0x830318E8u;    // u8[character]
constexpr uint32_t kAddrCharSlotSide0 = 0x83033B61u;   // u8 character id for side 0
constexpr uint32_t kAddrUpperTwist = 0x830369ECu;      // u8[character]
constexpr uint32_t kAddrPosePtrTable = 0x830BB4CCu;    // BE u32[side]
constexpr uint32_t kAddrLimbsBase = 0x830BB8A8u;       // 0x480 bytes for side 0

// skeleton-cases.bin record layout (prepare_doa2u_arm_skeleton.py):
//   0x0000..0x0010 (  16 B): BE u32 pose_idx, character, dimptr, flags (0x10000 | upper<<8 | forearm)
//   0x0010..0x0490 (1152 B): initialized limbs (0x480)
//   0x0490..0x0910 (1152 B): configured limbs (0x480)
//   0x0910..0x1110 (2048 B): initial bones (0x800)
//   0x1110..0x1210 ( 256 B): pose (0x100)
//   0x1210..0x1A10 (2048 B): expected bones (0x800)
constexpr size_t kSkeletonRecordSize = 16 + 0x480 + 0x480 + 0x800 + 0x100 + 0x800;
constexpr size_t kOffConfiguredLimbs = 16 + 0x480;
constexpr size_t kOffInitialBones = 16 + 0x480 + 0x480;
constexpr size_t kOffPose = 16 + 0x480 + 0x480 + 0x800;
constexpr size_t kBonesBytes = 0x800;
constexpr size_t kLimbsBytes = 0x480;
constexpr size_t kPoseBytes = 0x100;

constexpr size_t kPalettePairBytes = 128;  // two 4x4 BE float matrices (other, base)
constexpr size_t kMatrixBytes = 64;

inline uint32_t ReadBE32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

inline void WriteBE32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t((v >> 24) & 0xFFu);
  p[1] = uint8_t((v >> 16) & 0xFFu);
  p[2] = uint8_t((v >> 8) & 0xFFu);
  p[3] = uint8_t(v & 0xFFu);
}

inline uint32_t ReadLE32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

inline void WriteLE32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v & 0xFFu);
  p[1] = uint8_t((v >> 8) & 0xFFu);
  p[2] = uint8_t((v >> 16) & 0xFFu);
  p[3] = uint8_t((v >> 24) & 0xFFu);
}

class BinaryPipe {
 public:
  bool Init() {
#if defined(_WIN32)
    in_ = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE raw_out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (in_ == INVALID_HANDLE_VALUE || in_ == nullptr || raw_out == INVALID_HANDLE_VALUE || raw_out == nullptr) {
      return false;
    }
    // Duplicate stdout for our binary protocol and redirect STD_OUTPUT_HANDLE to stderr so any
    // library/runtime log writes cannot corrupt our framed binary stream.
    if (!DuplicateHandle(GetCurrentProcess(), raw_out, GetCurrentProcess(), &out_, 0, FALSE, DUPLICATE_SAME_ACCESS)) {
      return false;
    }
    HANDLE err = GetStdHandle(STD_ERROR_HANDLE);
    if (err != INVALID_HANDLE_VALUE && err != nullptr) {
      SetStdHandle(STD_OUTPUT_HANDLE, err);
    }
    std::fflush(stdout);
    (void)_dup2(_fileno(stderr), _fileno(stdout));
    return true;
#else
    std::signal(SIGPIPE, SIG_IGN);
#if defined(__linux__)
    (void)::prctl(PR_SET_PDEATHSIG, SIGKILL);
#endif
    in_ = STDIN_FILENO;
    std::fflush(stdout);
    out_ = dup(STDOUT_FILENO);
    if (out_ < 0) return false;
    (void)::fcntl(out_, F_SETFD, FD_CLOEXEC);
    (void)dup2(STDERR_FILENO, STDOUT_FILENO);
    return true;
#endif
  }

  ~BinaryPipe() {
#if defined(_WIN32)
    if (out_ != INVALID_HANDLE_VALUE && out_ != nullptr) {
      CloseHandle(out_);
    }
#else
    if (out_ >= 0) {
      close(out_);
    }
#endif
  }

  bool ReadExact(uint8_t* dst, size_t n) {
    size_t off = 0;
    while (off < n) {
#if defined(_WIN32)
      DWORD chunk = static_cast<DWORD>(std::min<size_t>(n - off, 0x40000000u));
      DWORD got = 0;
      if (!ReadFile(in_, dst + off, chunk, &got, nullptr) || got == 0) {
        return false;
      }
      off += got;
#else
      ssize_t got = read(in_, dst + off, n - off);
      if (got < 0) {
        if (errno == EINTR) continue;
        return false;
      }
      if (got == 0) return false;
      off += static_cast<size_t>(got);
#endif
    }
    return true;
  }

  bool WriteExact(const uint8_t* src, size_t n) {
    size_t off = 0;
    while (off < n) {
#if defined(_WIN32)
      DWORD chunk = static_cast<DWORD>(std::min<size_t>(n - off, 0x40000000u));
      DWORD put = 0;
      if (!WriteFile(out_, src + off, chunk, &put, nullptr) || put == 0) {
        return false;
      }
      off += put;
#else
      ssize_t put = write(out_, src + off, n - off);
      if (put < 0) {
        if (errno == EINTR) continue;
        return false;
      }
      if (put == 0) return false;
      off += static_cast<size_t>(put);
#endif
    }
    return true;
  }

  bool WriteReply(uint32_t status, const uint8_t* data, size_t size) {
    uint8_t hdr[8];
    WriteLE32(hdr + 0, status);
    WriteLE32(hdr + 4, static_cast<uint32_t>(size));
    if (!WriteExact(hdr, sizeof(hdr))) return false;
    return size == 0 || WriteExact(data, size);
  }

  bool WriteError(std::string_view msg) {
    return WriteReply(kStatusError, reinterpret_cast<const uint8_t*>(msg.data()), msg.size());
  }

 private:
#if defined(_WIN32)
  HANDLE in_ = INVALID_HANDLE_VALUE;
  HANDLE out_ = INVALID_HANDLE_VALUE;
#else
  int in_ = -1;
  int out_ = -1;
#endif
};

bool ParseGameRoot(const rex::CLIArgList& args, std::filesystem::path& out_game_root) {
  if (auto val = args.Get("game-root"); val && !val->empty()) {
    out_game_root = std::filesystem::path(*val);
    return true;
  }
  if (auto val = args.Get("costume-probe-server"); val && !val->empty()) {
    out_game_root = std::filesystem::path(*val);
    return true;
  }
  auto pos = args.GetPositionals();
  if (!pos.empty() && !pos[0].empty()) {
    out_game_root = std::filesystem::path(pos[0]);
    return true;
  }
  return false;
}

}  // namespace

bool IsProbeServerMode(const rex::CLIArgList& args) {
  return args.Has("costume-probe-server");
}

class HeadlessProbeApp final : public rex::app::App {
 public:
  HeadlessProbeApp() : App("doa4_costume_probe") {}
};

int RunServer(const rex::CLIArgList& args) {
  BinaryPipe pipe;
  if (!pipe.Init()) {
    std::fprintf(stderr, "costume-probe-server: failed to initialize stdio pipes\n");
    return 2;
  }

  std::filesystem::path game_root;
  if (!ParseGameRoot(args, game_root) || game_root.empty()) {
    std::fprintf(stderr, "costume-probe-server: missing --game-root <dir>\n");
    return 2;
  }

  HeadlessProbeApp probe_app;
  // Pass --log_level=off (no GPU/window/audio/log file) to bring up only the core & kernel module.
  const std::vector<std::string> init_args = {"--log_level=off", "--log_to_file=false"};
  if (!probe_app.Init(rex::CLIArgList::Parse(init_args))) {
    std::fprintf(stderr, "costume-probe-server: headless app Init failed\n");
    return 3;
  }

  rex::kernel::TitleRuntime runtime(kPPCImageConfig);
  if (auto set_res = runtime.GetTitlePaths().game_root.Set(game_root); !set_res) {
    std::fprintf(stderr, "costume-probe-server: failed to set game_root: %s\n",
                 set_res.error().message.c_str());
    probe_app.Shutdown();
    return 2;
  }
  auto loaded = runtime.Load();
  if (!loaded) {
    std::fprintf(stderr, "costume-probe-server: TitleRuntime::Load failed for %s: %s\n",
                 game_root.string().c_str(), loaded.error().message.c_str());
    probe_app.Shutdown();
    return 3;
  }
#if defined(DOA4_ROLLBACK)
  if (!rex::savestate::EnableFor(runtime)) {
    std::fprintf(stderr, "costume-probe-server: rex::savestate::EnableFor failed\n");
    runtime.Unload();
    probe_app.Shutdown();
    return 3;
  }
#endif

  auto fn_skel_res = runtime.FindFunction(kFnSkeletonSolve);
  auto fn_pal_res = runtime.FindFunction(kFnPaletteMid);
  if (!fn_skel_res || !fn_pal_res) {
    std::fprintf(stderr, "costume-probe-server: missing required PPC functions\n");
    runtime.Unload();
    probe_app.Shutdown();
    return 4;
  }
  ::PPCFunc* fn_skeleton = *fn_skel_res;
  ::PPCFunc* fn_palette_mid = *fn_pal_res;

  constexpr uint32_t kStackSize = 64u * 1024u;
  constexpr uint32_t kScratchSize = 4096u;
  const uint32_t stack_base = runtime.GetGuestHeap().SystemHeapAlloc(kStackSize, 0x100);
  const uint32_t scratch_base = runtime.GetGuestHeap().SystemHeapAlloc(kScratchSize, 0x100);
  if (stack_base == 0 || scratch_base == 0) {
    std::fprintf(stderr, "costume-probe-server: guest scratch allocation failed\n");
    runtime.Unload();
    probe_app.Shutdown();
    return 5;
  }
  const uint32_t stack_top = stack_base + kStackSize - 0x200u;
  const uint32_t scratch_pose = scratch_base;
  const uint32_t scratch_mat_a = scratch_base + 0x200u;
  const uint32_t scratch_mat_b = scratch_base + 0x240u;
  const uint32_t scratch_mat_out = scratch_base + 0x280u;
  const uint32_t scratch_mat_extra = scratch_base + 0x2C0u;

  uint8_t* const base = runtime.GetMembase().GetBase();
  if (base == nullptr) {
    runtime.Unload();
    probe_app.Shutdown();
    return 5;
  }

  // Emit 8-byte ready banner so the client can resync past any early startup log lines.
  static constexpr uint8_t kReadyMagic[8] = {'D', 'O', 'A', '4', 'P', 'R', 'B', '1'};
  if (!pipe.WriteExact(kReadyMagic, sizeof(kReadyMagic))) {
    runtime.Unload();
    probe_app.Shutdown();
    return 6;
  }

  std::vector<uint8_t> payload;
  std::vector<uint8_t> reply;
  uint8_t req_hdr[8];

  while (pipe.ReadExact(req_hdr, sizeof(req_hdr))) {
    const uint32_t op = ReadLE32(req_hdr + 0);
    const uint32_t len = ReadLE32(req_hdr + 4);
    if (op == kOpQuit) {
      break;
    }
    if (len > kMaxPayloadBytes) {
      pipe.WriteError("payload exceeds limit");
      break;
    }
    try {
      payload.resize(len);
    } catch (const std::bad_alloc&) {
      pipe.WriteError("out of memory");
      break;
    }
    if (len > 0 && !pipe.ReadExact(payload.data(), len)) {
      break;
    }

    if (op == kOpSkeletonBatch) {
      if (len < 4) {
        if (!pipe.WriteError("skeleton batch truncated header")) break;
        continue;
      }
      const uint32_t count = ReadBE32(payload.data());
      if (count > kMaxPayloadBytes / kSkeletonRecordSize ||
          size_t(len) != 4u + size_t(count) * kSkeletonRecordSize) {
        if (!pipe.WriteError("skeleton batch size mismatch")) break;
        continue;
      }
      try {
        reply.resize(size_t(count) * kBonesBytes);
      } catch (const std::bad_alloc&) {
        pipe.WriteError("out of memory");
        break;
      }
      for (uint32_t i = 0; i < count; ++i) {
        const uint8_t* rec = payload.data() + 4u + size_t(i) * kSkeletonRecordSize;
        const uint32_t character = ReadBE32(rec + 4);
        const uint32_t flags = ReadBE32(rec + 12);
        if (character >= doa4::costumes::kCharCount) {
          if (!pipe.WriteError("skeleton batch character out of range")) {
            runtime.Unload();
            probe_app.Shutdown();
            return 1;
          }
          goto next_req;
        }
        const uint8_t forearm = static_cast<uint8_t>(flags & 0xFFu);
        const uint8_t upper = static_cast<uint8_t>((flags >> 8) & 0xFFu);

        std::memcpy(base + kAddrLimbsBase, rec + kOffConfiguredLimbs, kLimbsBytes);
        std::memcpy(base + kAddrBonesBase, rec + kOffInitialBones, kBonesBytes);
        std::memcpy(base + scratch_pose, rec + kOffPose, kPoseBytes);
        WriteBE32(base + kAddrPosePtrTable, scratch_pose);

        base[kAddrGameModeByte] = 0;
        base[kAddrSpecialFloorFlag] = 1;
        base[kAddrCharSlotSide0] = static_cast<uint8_t>(character);
        base[kAddrForearmTwist + character] = forearm;
        base[kAddrUpperTwist + character] = upper;

        PPCContext ctx{};
        ctx.r1.u32 = stack_top;
        ctx.r3.u32 = 0;  // side 0
        fn_skeleton(ctx, base);

        std::memcpy(reply.data() + size_t(i) * kBonesBytes, base + kAddrBonesBase, kBonesBytes);
      }
      if (!pipe.WriteReply(kStatusOk, reply.data(), reply.size())) break;
    } else if (op == kOpPaletteBatch) {
      if ((len % kPalettePairBytes) != 0) {
        if (!pipe.WriteError("palette batch length not a multiple of 128")) break;
        continue;
      }
      const size_t count = len / kPalettePairBytes;
      try {
        reply.resize(count * kMatrixBytes);
      } catch (const std::bad_alloc&) {
        pipe.WriteError("out of memory");
        break;
      }
      for (size_t i = 0; i < count; ++i) {
        const uint8_t* pair = payload.data() + i * kPalettePairBytes;
        std::memcpy(base + scratch_mat_a, pair, kMatrixBytes);
        std::memcpy(base + scratch_mat_b, pair + kMatrixBytes, kMatrixBytes);

        PPCContext ctx{};
        ctx.r1.u32 = stack_top;
        ctx.r3.u32 = 0;
        ctx.r4.u32 = scratch_mat_a;
        ctx.r5.u32 = scratch_mat_b;
        ctx.r6.u32 = scratch_mat_out;
        ctx.r7.u32 = scratch_mat_extra;
        fn_palette_mid(ctx, base);

        std::memcpy(reply.data() + i * kMatrixBytes, base + scratch_mat_out, kMatrixBytes);
      }
      if (!pipe.WriteReply(kStatusOk, reply.data(), reply.size())) break;
    } else {
      if (!pipe.WriteError("unknown opcode")) break;
    }
  next_req:
    continue;
  }

  runtime.Unload();
  probe_app.Shutdown();
  return 0;
}

}  // namespace doa4::costume_probe
