// Host test for DOA Online Avatar Lobby TV 60 fps single-frame capture (src/doa4_lobby_tv.h).
// Built and run by run_lobby_tv_test.bat.

#include "../../src/doa4_lobby_tv.h"

#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace tv = doa4::lobby_tv;

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

struct TraceCallbacks {
  std::vector<std::string> calls;
  int begin_tiling_count = 0;
  bool tiling_active = false;
  bool tiling_was_active_at_capture = false;
  bool tv_rt_bound = false;
  bool tv_rt_bound_at_stage_update = false;
  bool tv_rt_bound_at_capture = false;
  bool tv_rt_bound_at_alpha = false;
  bool committed_after_vfunc18 = false;
  int32_t scheduled_idle_skip = -1;

  void setup_viewport() {
    calls.emplace_back("setup_viewport");
    tv_rt_bound = true;
  }
  void clear_target() { calls.emplace_back("clear_target"); }
  void stage_vfunc18() {
    calls.emplace_back("stage_vfunc18");
    // Mirrors stages whose pre-pass (shadow map / reflection) switches RTs and restores default.
    tv_rt_bound = false;
  }
  void commit_frame() {
    calls.emplace_back("commit_frame");
    tv_rt_bound = false;
    committed_after_vfunc18 = true;
  }
  void stage_update() {
    calls.emplace_back("stage_update");
    tv_rt_bound_at_stage_update = tv_rt_bound;
  }
  void draw_fighters() { calls.emplace_back("draw_fighters"); }
  void run_effects() { calls.emplace_back("run_effects"); }
  void flush_draw_lists() { calls.emplace_back("flush_draw_lists"); }
  void draw_alpha() {
    calls.emplace_back("draw_alpha");
    tv_rt_bound_at_alpha = tv_rt_bound;
  }
  void capture_frame() {
    calls.emplace_back("capture_frame");
    tiling_was_active_at_capture = tiling_active;
    tv_rt_bound_at_capture = tv_rt_bound;
    tv_rt_bound = false;
  }
  void render_split_banner() { calls.emplace_back("render_split_banner"); }
  void begin_frame_tiling() {
    calls.emplace_back("begin_frame_tiling");
    ++begin_tiling_count;
    tiling_active = true;
  }
  void schedule_idle_skip(int32_t n) {
    calls.emplace_back("schedule_idle_skip");
    scheduled_idle_skip = n;
  }
};

// Alpha-152 on the TV: guest words in a map; a word nobody set reads 0.
struct Words {
  std::map<uint32_t, uint32_t> m;
  uint32_t at(uint32_t a) const {
    const auto it = m.find(a);
    return it == m.end() ? 0 : it->second;
  }
};

static Words Frame(uint32_t capture_index, uint32_t screen_index) {
  Words w;
  w.m[tv::kTvObjAddr + tv::kTex0Offset] = 0x40001000u;
  w.m[tv::kTvObjAddr + tv::kTex1Offset] = 0x40002000u;
  w.m[tv::kTvObjAddr + 0x18] = capture_index;
  w.m[tv::kTvObjAddr + 0x1C] = 640;
  w.m[tv::kTvObjAddr + 0x20] = 360;
  w.m[tv::kTvObjAddr + 0x30] = 0x50000100u;  // the TV's colour and depth targets
  w.m[tv::kTvObjAddr + 0x34] = 0x50000200u;
  w.m[0x83579C28u + 1308] = 0x82F52800u;  // the screen's targets
  w.m[0x82F52800u + 256] = 0x50000300u;
  w.m[0x82F52800u + 280] = 0x50000400u;
  w.m[0x83579C28u + 1296] = 0x40003000u;  // the screen's two textures
  w.m[0x83579C28u + 1300] = 0x40004000u;
  w.m[0x83579C28u + 1304] = screen_index;
  w.m[0x831A7ABCu] = 1;
  w.m[0x831A61F0u] = 0x830C5CECu;                       // the scene's depth texture, 1280 x 720
  w.m[0x830C5CECu + 0x18] = 0x04000000u | 719u << 13 | 1279u;
  w.m[0x830364F4u] = 0xE1000000u;  // the room's block, and her textures in it
  w.m[0x830C6060u + 0x14] = 0xE13A0000u | 0x44u;
  w.m[0x830C5C48u + 0x14] = 0xE1420000u | 0x44u;
  w.m[0x830C6038u + 0x14] = 0xE14A0000u | 0x44u;
  for (uint32_t i = 0; i < 20; ++i) w.m[0x830C5D18u + 40 * i + 0x14] = (0xE1520000u + 0x1000 * i) | 0x86u;
  w.m[0x830C60B0u] = 0x50000500u;
  w.m[0x82E6EC2Cu] = 0x50000600u;
  w.m[0x82E6EC44u] = 0x50000700u;
  return w;
}

static void TestAlphaOnTv() {
  // In the room only the TV pass may ask for her body; in a match the stage draw always may.
  CHECK(tv::KeepAlphaOffTheRoom(1, false));
  CHECK(!tv::KeepAlphaOffTheRoom(1, true));
  CHECK(!tv::KeepAlphaOffTheRoom(0, false));
  CHECK(!tv::KeepAlphaOffTheRoom(0, true));

  for (uint32_t capture = 0; capture < 2; ++capture) {
    for (uint32_t screen = 0; screen < 2; ++screen) {
      Words w = Frame(capture, screen);
      const std::map<uint32_t, uint32_t> before = w.m;
      const auto get = [&w](uint32_t a) { return w.at(a); };
      const auto put = [&w](uint32_t a, uint32_t v) { w.m[a] = v; };
      CHECK(tv::AlphaTvReady(get, tv::kTvObjAddr));
      {
        const tv::AlphaTvTargets targets(get, put, tv::kTvObjAddr, 0xE0100000u);
        CHECK(w.at(0x82F52800u + 256) == 0x50000100u);
        CHECK(w.at(0x82F52800u + 280) == 0x50000200u);
        CHECK(w.at(0x831A7ABCu) == 0);
        CHECK(w.at(0x83579C28u + 1296 + 4 * screen) == (capture ? 0x40002000u : 0x40001000u));  // seen through her
        CHECK(w.at(0x83579C28u + 1296 + 4 * (screen ^ 1)) == (screen ? 0x40003000u : 0x40004000u));  // left alone
        CHECK(w.at(0x830C5CECu + 0x18) == (0x04000000u | 359u << 13 | 639u));
        CHECK(w.at(0x830C60B0u) == 0x50000200u);
        CHECK(w.at(0x82E6EC2Cu) == 0x50000600u);  // her body's own picture stays
        CHECK(w.at(0x830C6060u + 0x14) == (0xE0100000u | 0x44u));  // her textures: out of the room's block
        CHECK(w.at(0x830C5C48u + 0x14) == (0xE0180000u | 0x44u));
        CHECK(w.at(0x830C6038u + 0x14) == (0xE0200000u | 0x44u));
        bool noise = true;
        for (uint32_t i = 0; i < 20; ++i) noise = noise && w.at(0x830C5D18u + 40 * i + 0x14) == (0xE0280000u | 0x86u);
        CHECK(noise);
      }
      CHECK(w.m == before);  // everything put back
    }
  }

  // A pointer that is missing: not ready, one by one.
  for (const uint32_t a : {tv::kTvObjAddr + 0x30, tv::kTvObjAddr + 0x34, tv::kTvObjAddr + 0x1C, tv::kTvObjAddr + 0x20,
                           0x83579C28u + 1308, 0x831A61F0u, 0x830C60B0u, 0x82E6EC2Cu, 0x82E6EC44u}) {
    Words w = Frame(0, 0);
    w.m[a] = 0;
    CHECK(!tv::AlphaTvReady([&w](uint32_t x) { return w.at(x); }, tv::kTvObjAddr));
  }

  // Her textures where the game puts them, or not: every one of the 23 counts.
  {
    const Words good = Frame(0, 0);
    CHECK(tv::AlphaTexturesAsExpected([&good](uint32_t x) { return good.at(x); }));
    bool each = true;
    for (const auto& [address, value] : good.m) {
      if ((value & 0xFF000000u) != 0xE1000000u) continue;
      Words w = good;
      w.m[address] = value + 0x1000;
      each = each && !tv::AlphaTexturesAsExpected([&w](uint32_t x) { return w.at(x); });
    }
    CHECK(each);
  }
  CHECK(tv::kSharedFirst + tv::kSharedBytes <= tv::kRoomBlockBytes);
  CHECK(tv::kAlphaTvBytes == 0x181000u);

  // Places in the picture memory: 640 x 360 is 8 x 23 tiles; one tile more or less at the edge decides.
  Words w;
  w.m[0x50000100u + 0x34] = 0x000A0000u | 100u;
  w.m[0x50000100u + 0x28] = 184 * 0x1400;
  const tv::EdramSpan s = tv::SpanOf([&w](uint32_t x) { return w.at(x); }, 0x50000100u);
  CHECK(s.first == 100 && s.tiles == 184);
  CHECK(!tv::Overlap(s, {284, 224}));
  CHECK(tv::Overlap(s, {283, 224}));
  CHECK(!tv::Overlap(s, {0, 100}));
  CHECK(tv::Overlap(s, {0, 101}));
  CHECK(tv::Overlap(s, {120, 4}));
  CHECK(!tv::Overlap(s, {120, 0}));
}

int main() {
  TestAlphaOnTv();
  // 1. sub_823EAE20 enablement gate.
  CHECK(tv::ShouldEnableSingleFrameMode(2u, 2u, 3u));
  CHECK(!tv::ShouldEnableSingleFrameMode(0u, 2u, 3u));
  CHECK(!tv::ShouldEnableSingleFrameMode(1u, 2u, 3u));
  CHECK(!tv::ShouldEnableSingleFrameMode(2u, 0u, 3u));
  CHECK(!tv::ShouldEnableSingleFrameMode(2u, 1u, 3u));
  CHECK(!tv::ShouldEnableSingleFrameMode(2u, 2u, 1u));
  CHECK(!tv::ShouldEnableSingleFrameMode(2u, 2u, 4u));

  // 2. sub_824F4E90 single-frame pass gate (mirrors retail's state/tex/phase checks).
  CHECK(tv::ShouldRunFixedSingleFramePass(1u, 1u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(0u, 1u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(2u, 1u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(3u, 1u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(1u, 0u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(1u, 3u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(1u, 4u, 0x40001000u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(1u, 1u, 0u, 0x40002000u));
  CHECK(!tv::ShouldRunFixedSingleFramePass(1u, 1u, 0x40001000u, 0u));

  // 3. Exact call order and tiling invariants for idle_skip == 0 (60 fps).
  {
    TraceCallbacks cb;
    tv::RunSingleFrameTvPass(cb, 0);

    const std::vector<std::string> expected = {
        "setup_viewport",
        "clear_target",
        "stage_vfunc18",
        "commit_frame",
        "setup_viewport",
        "clear_target",
        "stage_update",
        "draw_fighters",
        "run_effects",
        "flush_draw_lists",
        "draw_alpha",
        "capture_frame",
        "render_split_banner",
        "begin_frame_tiling",
    };
    CHECK(cb.calls == expected);
    CHECK(cb.begin_tiling_count == 1);
    CHECK(!cb.tiling_was_active_at_capture);
    CHECK(cb.committed_after_vfunc18);
    CHECK(cb.tv_rt_bound_at_stage_update);
    CHECK(cb.tv_rt_bound_at_capture);
    CHECK(cb.tv_rt_bound_at_alpha);
    CHECK(cb.scheduled_idle_skip == -1);
  }

  // 4. Positive idle_skip schedules phase 0 countdown exactly as retail case 1 does.
  {
    TraceCallbacks cb;
    tv::RunSingleFrameTvPass(cb, 2);
    CHECK(cb.begin_tiling_count == 1);
    CHECK(!cb.tiling_was_active_at_capture);
    CHECK(cb.scheduled_idle_skip == 2);
    CHECK(!cb.calls.empty() && cb.calls.back() == "schedule_idle_skip");
  }

  // 5. Negative idle_skip does not schedule countdown (signed ble check in retail case 1).
  {
    TraceCallbacks cb;
    tv::RunSingleFrameTvPass(cb, -1);
    CHECK(cb.scheduled_idle_skip == -1);
  }

  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
