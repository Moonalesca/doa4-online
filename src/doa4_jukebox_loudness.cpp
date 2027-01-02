#include "doa4_jukebox_loudness.h"

#include <algorithm>
#include <cmath>

namespace doa4::jukebox::loudness {

namespace {

constexpr double kPi = 3.1415926535897932384626433832795;
constexpr double kRelativeGateOffsetLu = -10.0;
constexpr double kLufsOffset = -0.691;
constexpr uint32_t kMinMeterSampleRate = 4000u;

double RunBiquad(double x, const auto& c, auto& st) {
  const double y = c.b0 * x + st.z1;
  st.z1 = c.b1 * x - c.a1 * y + st.z2;
  st.z2 = c.b2 * x - c.a2 * y;
  return y;
}

float HermiteCubic(float y0, float y1, float y2, float y3, float t) {
  const float c0 = y1;
  const float c1 = 0.5f * (y2 - y0);
  const float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
  const float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
  return ((c3 * t + c2) * t + c1) * t + c0;
}

float SanitizeSample(float s) {
  return std::isfinite(s) ? s : 0.0f;
}

}  // namespace

void Meter::Reset(uint32_t sample_rate, uint32_t channels) {
  sample_rate_ = sample_rate;
  channels_ = channels;
  st1_.fill({});
  st2_.fill({});
  weights_.fill(1.0);
  hop_ring_.fill(0.0);
  hop_pos_ = 0;
  current_hop_sum_ = 0.0;
  hop_count_ = 0;
  hop_write_ = 0;
  block_energies_.clear();
  sample_peak_ = 0.0f;

  if (sample_rate < kMinMeterSampleRate || channels == 0u || channels > kMaxChannels) {
    valid_config_ = false;
    hop_frames_ = 0;
    return;
  }

  valid_config_ = true;
  hop_frames_ = std::max<size_t>(1u, size_t(sample_rate / 10u));  // 100 ms hop -> 400 ms block

  // ITU-R BS.1770-4 Table 4 channel weights (L, R, C = 1.0; LFE = 0.0; surrounds = 1.41).
  if (channels == 4u) {
    weights_[2] = 1.41;
    weights_[3] = 1.41;
  } else if (channels >= 5u) {
    weights_[3] = 0.0;  // LFE excluded per BS.1770-4
    weights_[4] = 1.41;
    if (channels >= 6u) weights_[5] = 1.41;
  }

  const double fs = double(sample_rate);

  // Stage 1: pre-filter high shelf (exact ITU-R BS.1770-4 Annex 1 bilinear transform).
  {
    constexpr double kDb = 3.999843853973347;
    constexpr double kF0 = 1681.974450955533;
    constexpr double kQ = 0.7071752369554196;
    const double k = std::tan(kPi * kF0 / fs);
    const double vh = std::pow(10.0, kDb / 20.0);
    const double vb = std::pow(vh, 0.4996667741545416);
    const double a0 = 1.0 + k / kQ + k * k;
    stage1_.b0 = (vh + vb * k / kQ + k * k) / a0;
    stage1_.b1 = 2.0 * (k * k - vh) / a0;
    stage1_.b2 = (vh - vb * k / kQ + k * k) / a0;
    stage1_.a1 = 2.0 * (k * k - 1.0) / a0;
    stage1_.a2 = (1.0 - k / kQ + k * k) / a0;
  }

  // Stage 2: RLB weighting high-pass (ITU-R BS.1770-4 Annex 1 Table 2 specifies b = [1, -2, 1]).
  {
    constexpr double kF0 = 38.13547087602444;
    constexpr double kQ = 0.5003270373238773;
    const double k = std::tan(kPi * kF0 / fs);
    const double a0 = 1.0 + k / kQ + k * k;
    stage2_.b0 = 1.0;
    stage2_.b1 = -2.0;
    stage2_.b2 = 1.0;
    stage2_.a1 = 2.0 * (k * k - 1.0) / a0;
    stage2_.a2 = (1.0 - k / kQ + k * k) / a0;
  }
}

void Meter::Feed(const float* interleaved, size_t frames) {
  if (!valid_config_ || !interleaved || frames == 0u) return;

  for (size_t f = 0; f < frames; ++f) {
    double weighted_sq = 0.0;
    for (uint32_t ch = 0; ch < channels_; ++ch) {
      const float raw = interleaved[f * channels_ + ch];
      const float s = SanitizeSample(raw);
      const float abs_s = std::fabs(s);
      if (abs_s > sample_peak_) sample_peak_ = abs_s;

      const double y1 = RunBiquad(double(s), stage1_, st1_[ch]);
      const double y2 = RunBiquad(y1, stage2_, st2_[ch]);
      weighted_sq += weights_[ch] * (y2 * y2);
    }

    current_hop_sum_ += weighted_sq;
    ++hop_pos_;
    if (hop_pos_ >= hop_frames_) {
      hop_ring_[hop_write_] = current_hop_sum_;
      hop_write_ = (hop_write_ + 1u) % kHopsPerBlock;
      if (hop_count_ < kHopsPerBlock) ++hop_count_;
      current_hop_sum_ = 0.0;
      hop_pos_ = 0u;

      if (hop_count_ == kHopsPerBlock) {
        double block_sum = 0.0;
        for (double h : hop_ring_) block_sum += h;
        const double mean_sq = block_sum / double(hop_frames_ * kHopsPerBlock);
        if (std::isfinite(mean_sq)) block_energies_.push_back(mean_sq);
      }
    }
  }
}

Measurement Meter::Finish() const {
  Measurement out;
  out.sample_peak = std::isfinite(sample_peak_) ? sample_peak_ : 0.0f;
  if (!valid_config_ || block_energies_.empty()) return out;

  // Absolute threshold: -70 LUFS.
  const double abs_thresh = std::pow(10.0, (kAbsoluteGateLufs - kLufsOffset) / 10.0);
  double abs_sum = 0.0;
  size_t abs_count = 0;
  for (double z : block_energies_) {
    if (z > abs_thresh) {
      abs_sum += z;
      ++abs_count;
    }
  }
  if (abs_count == 0u) return out;

  const double abs_mean = abs_sum / double(abs_count);
  const double rel_gate_lufs = kLufsOffset + 10.0 * std::log10(abs_mean) + kRelativeGateOffsetLu;
  const double rel_thresh = std::pow(10.0, (rel_gate_lufs - kLufsOffset) / 10.0);

  double rel_sum = 0.0;
  size_t rel_count = 0;
  for (double z : block_energies_) {
    if (z > abs_thresh && z > rel_thresh) {
      rel_sum += z;
      ++rel_count;
    }
  }
  if (rel_count == 0u) return out;

  const double rel_mean = rel_sum / double(rel_count);
  const double lufs = kLufsOffset + 10.0 * std::log10(rel_mean);
  if (!std::isfinite(lufs)) return out;

  out.integrated_lufs = lufs;
  out.valid = true;
  return out;
}

GainResult ComputeCalibratedGain(const Measurement& m, double reference_lufs) {
  GainResult res;
  if (!m.valid || !std::isfinite(m.integrated_lufs) || !std::isfinite(reference_lufs) ||
      !std::isfinite(m.sample_peak) || m.sample_peak <= 0.0f) {
    return res;
  }

  double gain_db = std::clamp(reference_lufs - m.integrated_lufs, double(kMinGainDb), double(kMaxGainDb));
  double linear = std::pow(10.0, gain_db / 20.0);
  bool clamped = false;

  if (double(m.sample_peak) * linear > double(kPeakCeiling)) {
    linear = double(kPeakCeiling) / double(m.sample_peak);
    gain_db = 20.0 * std::log10(std::max(linear, 1e-12));
    clamped = true;
  }

  if (!std::isfinite(gain_db) || !std::isfinite(linear) || linear <= 0.0) {
    return res;
  }

  float linear_f = static_cast<float>(linear);
  // Guarantee IEEE-754 float product strictly respects peak ceiling after narrowing.
  while (m.sample_peak * linear_f > kPeakCeiling && linear_f > 0.0f) {
    linear_f = std::nextafter(linear_f, 0.0f);
    clamped = true;
  }
  if (clamped) {
    gain_db = 20.0 * std::log10(std::max(double(linear_f), 1e-12));
  }

  const float gain_db_f = static_cast<float>(gain_db);
  if (!std::isfinite(gain_db_f) || !std::isfinite(linear_f)) {
    return res;
  }

  res.gain_db = gain_db_f;
  res.linear_gain = linear_f;
  res.peak_clamped = clamped;
  return res;
}

void StereoResampler::Reset(uint32_t src_rate, uint32_t dst_rate) {
  src_rate_ = src_rate;
  dst_rate_ = dst_rate;
  step_ = (src_rate > 0u && dst_rate > 0u) ? (double(src_rate) / double(dst_rate)) : 0.0;
  phase_ = 0.0;
  for (auto& frame : hist_) frame = {0.0f, 0.0f};
  primed_ = 0;
}

size_t StereoResampler::Process(const float* in_interleaved, size_t in_frames,
                                float* out_interleaved, size_t max_out_frames,
                                size_t* in_frames_consumed) {
  if (in_frames_consumed) *in_frames_consumed = 0u;
  if (src_rate_ == 0u || dst_rate_ == 0u || !in_interleaved || !out_interleaved ||
      in_frames == 0u || max_out_frames == 0u) {
    return 0u;
  }

  if (src_rate_ == dst_rate_) {
    const size_t n = std::min(in_frames, max_out_frames);
    for (size_t i = 0; i < n; ++i) {
      out_interleaved[i * 2u + 0u] = SanitizeSample(in_interleaved[i * 2u + 0u]);
      out_interleaved[i * 2u + 1u] = SanitizeSample(in_interleaved[i * 2u + 1u]);
    }
    if (in_frames_consumed) *in_frames_consumed = n;
    return n;
  }

  size_t consumed = 0u;
  size_t produced = 0u;

  // Prime 3 input frames so phase_ = 0 starts cleanly on input frame 0 (hist_[1])
  // with hist_[0] duplicated from frame 0, hist_[2] = frame 1, hist_[3] = frame 2.
  while (primed_ < 3u && consumed < in_frames) {
    const float l = SanitizeSample(in_interleaved[consumed * 2u + 0u]);
    const float r = SanitizeSample(in_interleaved[consumed * 2u + 1u]);
    ++consumed;
    if (primed_ == 0u) {
      hist_[0] = {l, r};
      hist_[1] = {l, r};
      primed_ = 1u;
    } else if (primed_ == 1u) {
      hist_[2] = {l, r};
      primed_ = 2u;
    } else {
      hist_[3] = {l, r};
      primed_ = 3u;
    }
  }

  if (primed_ < 3u) {
    if (in_frames_consumed) *in_frames_consumed = consumed;
    return 0u;
  }

  while (produced < max_out_frames) {
    while (phase_ >= 1.0) {
      if (consumed >= in_frames) {
        if (in_frames_consumed) *in_frames_consumed = consumed;
        return produced;
      }
      const float l = SanitizeSample(in_interleaved[consumed * 2u + 0u]);
      const float r = SanitizeSample(in_interleaved[consumed * 2u + 1u]);
      ++consumed;
      hist_[0] = hist_[1];
      hist_[1] = hist_[2];
      hist_[2] = hist_[3];
      hist_[3] = {l, r};
      phase_ -= 1.0;
    }

    const float t = float(phase_);
    const float l = HermiteCubic(hist_[0][0], hist_[1][0], hist_[2][0], hist_[3][0], t);
    const float r = HermiteCubic(hist_[0][1], hist_[1][1], hist_[2][1], hist_[3][1], t);
    out_interleaved[produced * 2u + 0u] = SanitizeSample(l);
    out_interleaved[produced * 2u + 1u] = SanitizeSample(r);
    ++produced;
    phase_ += step_;
  }

  if (in_frames_consumed) *in_frames_consumed = consumed;
  return produced;
}

}  // namespace doa4::jukebox::loudness
