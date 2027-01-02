// Pure, SDK-free ITU-R BS.1770-4 loudness calibration and cubic stereo resampler.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace doa4::jukebox::loudness {

inline constexpr double kDefaultDoa4ReferenceLufs = -18.0;
// Empirically measured retail DOA4 40-track battle-pool median integrated LUFS at bgmVolume=100
// (bankRec[0].vol=0.21 * tbl[180]^2 * tbl[xsb_vol]; exact live planar match within 0.0002 dB).
inline constexpr double kDoa4ReferenceBgmLufs = -25.4;

inline constexpr float kMinGainDb = -24.0f;
inline constexpr float kMaxGainDb = 12.0f;
inline constexpr float kPeakCeiling = 0.89f;

inline constexpr double kAbsoluteGateLufs = -70.0;

struct Measurement {
  // Defaults to the BS.1770 absolute gate floor (-70 LUFS) so invalid/silent
  // measurements never emit non-finite values into callers or JSON manifests.
  double integrated_lufs = kAbsoluteGateLufs;
  float sample_peak = 0.0f;
  bool valid = false;
};

struct GainResult {
  float gain_db = 0.0f;
  float linear_gain = 1.0f;
  bool peak_clamped = false;
};

// ITU-R BS.1770-4 integrated loudness meter (K-weighting analytical bilinear transform,
// 400 ms blocks with 100 ms hop, -70 LUFS absolute gate, -10 LU relative gate).
class Meter {
 public:
  void Reset(uint32_t sample_rate, uint32_t channels);
  void Feed(const float* interleaved, size_t frames);
  Measurement Finish() const;

 private:
  struct BiquadCoeffs {
    double b0 = 1.0;
    double b1 = 0.0;
    double b2 = 0.0;
    double a1 = 0.0;
    double a2 = 0.0;
  };
  struct BiquadState {
    double z1 = 0.0;
    double z2 = 0.0;
  };

  static constexpr size_t kMaxChannels = 8u;
  static constexpr size_t kHopsPerBlock = 4u;

  uint32_t sample_rate_ = 0;
  uint32_t channels_ = 0;
  bool valid_config_ = false;
  BiquadCoeffs stage1_{};
  BiquadCoeffs stage2_{};
  std::array<BiquadState, kMaxChannels> st1_{};
  std::array<BiquadState, kMaxChannels> st2_{};
  std::array<double, kMaxChannels> weights_{};
  size_t hop_frames_ = 0;
  size_t hop_pos_ = 0;
  double current_hop_sum_ = 0.0;
  std::array<double, kHopsPerBlock> hop_ring_{};
  size_t hop_count_ = 0;
  size_t hop_write_ = 0;
  std::vector<double> block_energies_;
  float sample_peak_ = 0.0f;
};

// Computes calibrated gain targeting reference_lufs with gain clamped to [-24, +12] dB
// and peak ceiling <= 0.89f. Invalid, silent, or non-finite inputs safely yield unity gain.
GainResult ComputeCalibratedGain(const Measurement& m, double reference_lufs);

// Streaming Catmull-Rom cubic Hermite resampler for interleaved stereo float PCM.
class StereoResampler {
 public:
  void Reset(uint32_t src_rate, uint32_t dst_rate);

  // Resamples interleaved stereo float input frames into out_interleaved.
  // Returns output frames written; sets *in_frames_consumed if non-null.
  size_t Process(const float* in_interleaved, size_t in_frames, float* out_interleaved,
                 size_t max_out_frames, size_t* in_frames_consumed = nullptr);

  double ratio() const { return step_; }

 private:
  uint32_t src_rate_ = 0;
  uint32_t dst_rate_ = 0;
  double step_ = 1.0;
  double phase_ = 0.0;
  std::array<std::array<float, 2>, 4> hist_{};
  uint8_t primed_ = 0;
};

}  // namespace doa4::jukebox::loudness
