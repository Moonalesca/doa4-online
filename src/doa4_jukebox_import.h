// Native, cross-platform, SDK-free C++23 music importer for DOA2U, DOA3, and DOAX2.
// Extracts tracks from a folder or Xbox/360 .iso (via doa4::xdvdfs), measures BS.1770-4
// loudness + peak headroom, stages to <user_data>/jukebox/<game>.new/, calls
// before_swap_release(game), and swaps atomically into <user_data>/jukebox/<game>/.
// XMA2 and MP3 decoders are injected via DecodeCallbacks so host tests run SDK-free.
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <thread>
#include <vector>

#include "doa4_jukebox_catalog.h"
#include "doa4_jukebox_loudness.h"

namespace doa4::jukebox_import {

using doa4::jukebox::Game;

struct MusicProgress {
  std::string phase;
  int done = 0;
  int total = 0;
  float fraction = 0.0f;
};

enum class MusicOutcome : uint8_t {
  kReady,
  kCancelled,
  kWrongSource,
  kNoSpace,
  kNoWriteAccess,
  kReadError,
  kFailed,
};

struct MusicResult {
  MusicOutcome outcome = MusicOutcome::kFailed;
  int tracks_imported = 0;
  std::string detail;
};

struct DecodedPcm16 {
  std::vector<int16_t> samples;  // interleaved
  uint32_t sample_rate = 0;
  uint32_t channels = 0;
};

// Streaming float PCM sink used during MP3 loudness calibration.
// Returning false aborts decoding promptly (e.g. cancellation or inconsistent format).
using PcmFloatSink = std::function<bool(const float* interleaved, size_t frames,
                                        uint32_t sample_rate, uint32_t channels)>;

struct DecodeCallbacks {
  // Decodes a complete XMA2 wave buffer (DOAX2 bgm_stream.xwb v40) into interleaved int16 PCM.
  std::function<std::optional<DecodedPcm16>(std::span<const uint8_t> data, uint32_t sample_rate,
                                            uint32_t channels, uint32_t block_size)>
      decode_xma;

  // Streams decoded interleaved float PCM for the staged MP3 file at `mp3_path` into `sink`.
  std::function<bool(const std::filesystem::path& mp3_path, const PcmFloatSink& sink)> decode_mp3;
};

MusicResult ImportGameMusic(Game game, const std::filesystem::path& source,
                            const std::filesystem::path& user_data, double reference_lufs,
                            const DecodeCallbacks& decoders,
                            const std::function<bool()>& cancelled,
                            const std::function<void(const MusicProgress&)>& progress,
                            const std::function<void(Game)>& before_swap_release,
                            const std::function<void(Game)>& after_swap = {});

struct LegacyMusicSummary {
  size_t legacy_tracks = 0;
  uint64_t legacy_bytes = 0;
  std::vector<Game> games;
};

// Scans <user_data>/jukebox/{doa2u,doa3,doax2}/manifest.json for legacy (.adx/.mp3/.wav) tracks
// that can be compacted in-place to 96 kbps VBR Ogg Opus without needing the original ISOs.
LegacyMusicSummary InspectLegacyMusic(const std::filesystem::path& user_data);

// Compacts an already-imported game's legacy (.adx/.mp3/.wav) tracks in-place into 96 kbps VBR
// Ogg Opus (.opus), preserving metadata, loop points, and BS.1770-4 loudness calibration, and
// atomically swaps <user_data>/jukebox/<game>/.
MusicResult CompactGameMusicToOpus(Game game, const std::filesystem::path& user_data,
                                   double reference_lufs, const DecodeCallbacks& decoders,
                                   const std::function<bool()>& cancelled,
                                   const std::function<void(const MusicProgress&)>& progress,
                                   const std::function<void(Game)>& before_swap_release,
                                   const std::function<void(Game)>& after_swap = {});

// Background-thread wrapper around ImportGameMusic with cancellation, bounded shutdown,
// and optional UI-thread callback marshaling via `post`.
class Runner {
 public:
  struct RunRequest {
    Game game = Game::kDoa2u;
    bool compact_all_legacy = false;
    std::filesystem::path source;
    std::filesystem::path user_data;
    double reference_lufs = doa4::jukebox::loudness::kDoa4ReferenceBgmLufs;
    DecodeCallbacks decoders;
    std::function<void(Game)> before_swap_release;
    std::function<void(Game)> after_swap;
    std::function<void(std::function<void()>)> post;
    std::function<void(const MusicProgress&)> on_progress;
    std::function<void(const MusicResult&)> on_result;
  };

  Runner() = default;
  ~Runner();

  Runner(const Runner&) = delete;
  Runner& operator=(const Runner&) = delete;
  Runner(Runner&&) = delete;
  Runner& operator=(Runner&&) = delete;

  // Starts a background import. Returns false if an import is already running.
  bool Start(RunRequest request);
  void Cancel();
  // Signals cancel, disarms future posted callbacks, and waits up to `bound` for the worker
  // to exit. Returns true if the worker joined cleanly, false if detached on timeout.
  bool Shutdown(std::chrono::milliseconds bound = std::chrono::milliseconds(5000));

  bool busy() const;
  MusicProgress progress() const;
  std::optional<MusicResult> result() const;
  void Reset();

 private:
  struct State;

  mutable std::mutex state_mu_;
  std::shared_ptr<State> state_;
  std::thread worker_;
};

}  // namespace doa4::jukebox_import
