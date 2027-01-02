#include "doa4_jukebox_containers.h"

#include <algorithm>
#include <array>
#include <cstring>

namespace doa4::jukebox::containers {

namespace {

constexpr uint32_t kAfsFilenameEntryBytes = 48u;
constexpr uint32_t kAfsFilenameMaxLen = 32u;
constexpr uint32_t kMaxAfsEntries = 262144u;

constexpr uint32_t kXwbCompactFlag = 0x00020000u;
constexpr uint32_t kXwbMinBankDataBytes = 80u;
constexpr uint32_t kXwbMinEntryBytes = 24u;
constexpr uint32_t kXwbMaxEntryBytes = 4096u;
constexpr uint32_t kXwbSegmentCount = 5u;

uint16_t LoadLe16(const uint8_t* p) {
  return uint16_t(uint16_t(p[0]) | (uint16_t(p[1]) << 8));
}

uint32_t LoadLe32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

int16_t LoadLeS16(const uint8_t* p) {
  return static_cast<int16_t>(LoadLe16(p));
}

uint32_t LoadBe24(const uint8_t* p) {
  return (uint32_t(p[0]) << 16) | (uint32_t(p[1]) << 8) | uint32_t(p[2]);
}

uint32_t LoadBe32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

uint16_t LoadBe16(const uint8_t* p) {
  return uint16_t((uint16_t(p[0]) << 8) | uint16_t(p[1]));
}

void StoreLe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v & 0xFFu);
  p[1] = uint8_t((v >> 8) & 0xFFu);
}

void StoreLe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v & 0xFFu);
  p[1] = uint8_t((v >> 8) & 0xFFu);
  p[2] = uint8_t((v >> 16) & 0xFFu);
  p[3] = uint8_t((v >> 24) & 0xFFu);
}

bool RangeValid(uint64_t off, uint64_t len, uint64_t total) {
  return off <= total && len <= total - off;
}

bool IsSynchsafe4(const uint8_t* p) {
  return ((p[0] | p[1] | p[2] | p[3]) & 0x80u) == 0u;
}

uint32_t LoadSynchsafe32(const uint8_t* p) {
  return (uint32_t(p[0]) << 21) | (uint32_t(p[1]) << 14) | (uint32_t(p[2]) << 7) | uint32_t(p[3]);
}

void AppendUtf8(std::string& out, uint32_t cp) {
  if (cp <= 0x7Fu) {
    out.push_back(char(cp));
  } else if (cp <= 0x7FFu) {
    out.push_back(char(0xC0u | (cp >> 6)));
    out.push_back(char(0x80u | (cp & 0x3Fu)));
  } else if (cp <= 0xFFFFu) {
    out.push_back(char(0xE0u | (cp >> 12)));
    out.push_back(char(0x80u | ((cp >> 6) & 0x3Fu)));
    out.push_back(char(0x80u | (cp & 0x3Fu)));
  } else if (cp <= 0x10FFFFu) {
    out.push_back(char(0xF0u | (cp >> 18)));
    out.push_back(char(0x80u | ((cp >> 12) & 0x3Fu)));
    out.push_back(char(0x80u | ((cp >> 6) & 0x3Fu)));
    out.push_back(char(0x80u | (cp & 0x3Fu)));
  }
}

std::string TrimTrailingSpaces(std::string s) {
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n')) {
    s.pop_back();
  }
  return s;
}

std::string DecodeLatin1(std::span<const uint8_t> bytes) {
  std::string out;
  out.reserve(bytes.size());
  for (uint8_t b : bytes) {
    if (b == 0u) break;
    AppendUtf8(out, b);
  }
  return TrimTrailingSpaces(std::move(out));
}

std::string DecodeUtf16(std::span<const uint8_t> bytes, bool big_endian) {
  std::string out;
  size_t i = 0;
  while (i + 1u < bytes.size()) {
    const uint16_t u = big_endian ? LoadBe16(bytes.data() + i) : LoadLe16(bytes.data() + i);
    i += 2u;
    if (u == 0u) break;
    if (u >= 0xD800u && u <= 0xDBFFu) {
      if (i + 1u < bytes.size()) {
        const uint16_t low = big_endian ? LoadBe16(bytes.data() + i) : LoadLe16(bytes.data() + i);
        if (low >= 0xDC00u && low <= 0xDFFFu) {
          i += 2u;
          const uint32_t cp = 0x10000u + (uint32_t(u - 0xD800u) << 10) + uint32_t(low - 0xDC00u);
          AppendUtf8(out, cp);
        }
      }
      continue;
    }
    if (u >= 0xDC00u && u <= 0xDFFFu) continue;
    AppendUtf8(out, u);
  }
  return TrimTrailingSpaces(std::move(out));
}

std::string DecodeId3TextFrame(std::span<const uint8_t> payload) {
  if (payload.empty()) return {};
  const uint8_t enc = payload[0];
  const auto text = payload.subspan(1);
  switch (enc) {
    case 0:
      return DecodeLatin1(text);
    case 1: {
      if (text.size() < 2u) return {};
      if (text[0] == 0xFFu && text[1] == 0xFEu) return DecodeUtf16(text.subspan(2), false);
      if (text[0] == 0xFEu && text[1] == 0xFFu) return DecodeUtf16(text.subspan(2), true);
      return DecodeUtf16(text, false);
    }
    case 2:
      return DecodeUtf16(text, true);
    case 3: {
      std::string s;
      for (uint8_t b : text) {
        if (b == 0u) break;
        s.push_back(char(b));
      }
      return TrimTrailingSpaces(std::move(s));
    }
    default:
      return {};
  }
}

std::vector<uint8_t> Unsynchronize(std::span<const uint8_t> in) {
  std::vector<uint8_t> out;
  out.reserve(in.size());
  for (size_t i = 0; i < in.size(); ++i) {
    out.push_back(in[i]);
    if (in[i] == 0xFFu && i + 1u < in.size() && in[i + 1u] == 0x00u) {
      ++i;
    }
  }
  return out;
}

}  // namespace

bool ParseAfsTable(const ReadAtFn& read_at, uint64_t file_size, std::vector<AfsEntry>& out) {
  if (!read_at || file_size < 8u) return false;

  std::array<uint8_t, 8> hdr{};
  if (!read_at(0u, hdr.data(), hdr.size())) return false;
  if (hdr[0] != 'A' || hdr[1] != 'F' || hdr[2] != 'S' || hdr[3] != 0u) return false;

  const uint32_t count = LoadLe32(hdr.data() + 4);
  if (count == 0u || count > kMaxAfsEntries) return false;

  const uint64_t table_bytes = uint64_t(count) * 8u;
  if (!RangeValid(8u, table_bytes, file_size)) return false;

  std::vector<AfsEntry> tmp(count);
  std::array<uint8_t, 8> rec{};
  for (uint32_t i = 0; i < count; ++i) {
    if (!read_at(8u + uint64_t(i) * 8u, rec.data(), rec.size())) return false;
    const uint32_t off = LoadLe32(rec.data());
    const uint32_t sz = LoadLe32(rec.data() + 4);
    if (!RangeValid(off, sz, file_size)) return false;
    tmp[i].offset = off;
    tmp[i].size = sz;
  }

  // Locate optional filename directory descriptor: immediately after entries, or fallback
  // to the 8 bytes preceding entry[0] when the slot after entries is zero.
  uint32_t dir_off = 0u;
  uint32_t dir_sz = 0u;
  const uint64_t dir_slot = 8u + table_bytes;
  if (RangeValid(dir_slot, 8u, file_size) && read_at(dir_slot, rec.data(), rec.size())) {
    dir_off = LoadLe32(rec.data());
    dir_sz = LoadLe32(rec.data() + 4);
  }
  if (dir_off == 0u && tmp[0].offset >= dir_slot + 16u && tmp[0].offset <= file_size) {
    if (read_at(uint64_t(tmp[0].offset) - 8u, rec.data(), rec.size())) {
      dir_off = LoadLe32(rec.data());
      dir_sz = LoadLe32(rec.data() + 4);
    }
  }

  const uint64_t need_name_bytes = uint64_t(count) * kAfsFilenameEntryBytes;
  if (dir_off != 0u && dir_sz >= need_name_bytes && RangeValid(dir_off, dir_sz, file_size)) {
    std::array<char, kAfsFilenameMaxLen> name_buf{};
    for (uint32_t i = 0; i < count; ++i) {
      const uint64_t name_pos = uint64_t(dir_off) + uint64_t(i) * kAfsFilenameEntryBytes;
      if (!read_at(name_pos, name_buf.data(), name_buf.size())) return false;
      size_t len = 0;
      while (len < kAfsFilenameMaxLen && name_buf[len] != '\0') ++len;
      tmp[i].name.assign(name_buf.data(), len);
    }
  }

  out = std::move(tmp);
  return true;
}

std::optional<XwbInfo> ParseXwbHeader(const ReadAtFn& read_at, uint64_t file_size) {
  if (!read_at || file_size < 48u) return std::nullopt;

  std::array<uint8_t, 8> head{};
  if (!read_at(0u, head.data(), head.size())) return std::nullopt;
  if (std::memcmp(head.data(), "DNBW", 4) != 0) return std::nullopt;

  const uint32_t version = LoadBe32(head.data() + 4);
  const uint64_t seg_start = (version < 42u) ? 8u : 12u;
  if (!RangeValid(seg_start, kXwbSegmentCount * 8u, file_size)) return std::nullopt;

  struct Segment {
    uint32_t offset = 0;
    uint32_t length = 0;
  };
  std::array<Segment, kXwbSegmentCount> segs{};
  std::array<uint8_t, kXwbSegmentCount * 8u> seg_bytes{};
  if (!read_at(seg_start, seg_bytes.data(), seg_bytes.size())) return std::nullopt;
  for (uint32_t i = 0; i < kXwbSegmentCount; ++i) {
    segs[i].offset = LoadBe32(seg_bytes.data() + i * 8u);
    segs[i].length = LoadBe32(seg_bytes.data() + i * 8u + 4u);
    if (segs[i].length > 0u && !RangeValid(segs[i].offset, segs[i].length, file_size)) {
      return std::nullopt;
    }
  }

  if (segs[0].length < kXwbMinBankDataBytes) return std::nullopt;
  std::array<uint8_t, kXwbMinBankDataBytes> bank_data{};
  if (!read_at(segs[0].offset, bank_data.data(), bank_data.size())) return std::nullopt;

  const uint32_t flags = LoadBe32(bank_data.data() + 0);
  const uint32_t entry_count = LoadBe32(bank_data.data() + 4);
  const uint32_t meta_elem_size = LoadBe32(bank_data.data() + 72);

  if ((flags & kXwbCompactFlag) != 0u) return std::nullopt;
  if (meta_elem_size < kXwbMinEntryBytes || meta_elem_size > kXwbMaxEntryBytes) return std::nullopt;
  if (uint64_t(entry_count) * uint64_t(meta_elem_size) > uint64_t(segs[1].length)) {
    return std::nullopt;
  }

  XwbInfo info;
  info.version = version;
  info.data_segment_offset = segs[4].offset;
  info.entries.reserve(entry_count);

  std::array<uint8_t, kXwbMinEntryBytes> ent{};
  for (uint32_t i = 0; i < entry_count; ++i) {
    const uint64_t pos = uint64_t(segs[1].offset) + uint64_t(i) * uint64_t(meta_elem_size);
    if (!read_at(pos, ent.data(), ent.size())) return std::nullopt;

    const uint32_t flags_and_dur = LoadBe32(ent.data() + 0);
    const uint32_t mini_fmt = LoadBe32(ent.data() + 4);
    const uint32_t play_offset = LoadBe32(ent.data() + 8);
    const uint32_t play_length = LoadBe32(ent.data() + 12);
    const uint32_t loop_start = LoadBe32(ent.data() + 16);
    const uint32_t loop_length = LoadBe32(ent.data() + 20);

    if (!RangeValid(play_offset, play_length, segs[4].length)) return std::nullopt;

    XwbEntry e;
    e.duration_samples = flags_and_dur >> 4;
    if (version < 34u) {
      // Pre-XACT2 layout verified on DOA4 XWB v23: 1-bit format tag, 3-bit channels, 18-bit rate.
      e.format_tag = uint8_t(mini_fmt & 0x1u);
      e.channels = uint8_t((mini_fmt >> 1) & 0x7u);
      e.sample_rate = (mini_fmt >> 4) & 0x3FFFFu;
    } else {
      // XACT2/3 layout verified on DOAX2 XWB v40 (and v42+): 2-bit format tag, 3-bit channels, 18-bit rate.
      e.format_tag = uint8_t(mini_fmt & 0x3u);
      e.channels = uint8_t((mini_fmt >> 2) & 0x7u);
      e.sample_rate = (mini_fmt >> 5) & 0x3FFFFu;
    }
    e.play_offset = play_offset;
    e.play_length = play_length;
    e.loop_start = loop_start;
    e.loop_length = loop_length;
    info.entries.push_back(e);
  }

  return info;
}

Id3Tags ParseId3Tags(std::span<const uint8_t> head, std::span<const uint8_t> tail) {
  Id3Tags tags;

  // ID3v2 header at start of file.
  if (head.size() >= 10u && head[0] == 'I' && head[1] == 'D' && head[2] == '3') {
    const uint8_t ver_major = head[3];
    const uint8_t ver_rev = head[4];
    const uint8_t hdr_flags = head[5];
    if (ver_major >= 2u && ver_major <= 4u && ver_rev < 0xFFu && IsSynchsafe4(head.data() + 6)) {
      const uint32_t tag_body_size = LoadSynchsafe32(head.data() + 6);
      const bool has_footer = (ver_major == 4u) && ((hdr_flags & 0x10u) != 0u);
      tags.id3v2_size = 10u + size_t(tag_body_size) + (has_footer ? 10u : 0u);

      const size_t body_avail = std::min<size_t>(size_t(tag_body_size), head.size() - 10u);
      std::vector<uint8_t> decoded_body;
      std::span<const uint8_t> body = head.subspan(10u, body_avail);
      if (ver_major <= 3u && (hdr_flags & 0x80u) != 0u) {
        decoded_body = Unsynchronize(body);
        body = decoded_body;
      }

      size_t pos = 0u;
      if ((hdr_flags & 0x40u) != 0u && ver_major >= 3u) {
        if (ver_major == 3u && body.size() >= 4u) {
          const uint32_t ext_sz = LoadBe32(body.data());
          pos = (size_t(ext_sz) <= body.size() - 4u) ? (4u + size_t(ext_sz)) : body.size();
        } else if (ver_major == 4u && body.size() >= 4u && IsSynchsafe4(body.data())) {
          const uint32_t ext_sz = LoadSynchsafe32(body.data());
          pos = (ext_sz >= 4u && size_t(ext_sz) <= body.size()) ? size_t(ext_sz) : body.size();
        } else {
          pos = body.size();
        }
      }

      const size_t frame_hdr_sz = (ver_major == 2u) ? 6u : 10u;
      while (pos + frame_hdr_sz <= body.size()) {
        if (body[pos] == 0u) break;  // padding

        std::string_view frame_id;
        uint32_t frame_sz = 0u;
        bool frame_unsync = false;
        if (ver_major == 2u) {
          frame_id = std::string_view(reinterpret_cast<const char*>(body.data() + pos), 3u);
          frame_sz = LoadBe24(body.data() + pos + 3u);
        } else {
          frame_id = std::string_view(reinterpret_cast<const char*>(body.data() + pos), 4u);
          if (ver_major == 4u) {
            if (!IsSynchsafe4(body.data() + pos + 4u)) break;
            frame_sz = LoadSynchsafe32(body.data() + pos + 4u);
            frame_unsync = (body[pos + 9u] & 0x02u) != 0u;
          } else {
            frame_sz = LoadBe32(body.data() + pos + 4u);
          }
        }
        pos += frame_hdr_sz;
        if (frame_sz > body.size() - pos) break;

        std::span<const uint8_t> payload = body.subspan(pos, frame_sz);
        std::vector<uint8_t> frame_decoded;
        if (frame_unsync || (ver_major == 4u && (hdr_flags & 0x80u) != 0u)) {
          frame_decoded = Unsynchronize(payload);
          payload = frame_decoded;
        }

        if (frame_id == "TIT2" || frame_id == "TT2") {
          if (tags.title.empty()) tags.title = DecodeId3TextFrame(payload);
        } else if (frame_id == "TPE1" || frame_id == "TP1") {
          if (tags.artist.empty()) tags.artist = DecodeId3TextFrame(payload);
        }

        pos += frame_sz;
      }
    }
  }

  // ID3v1 fallback from last 128 bytes.
  if (tail.size() >= 128u) {
    const auto v1 = tail.subspan(tail.size() - 128u, 128u);
    if (v1[0] == 'T' && v1[1] == 'A' && v1[2] == 'G') {
      if (tags.title.empty()) tags.title = DecodeLatin1(v1.subspan(3u, 30u));
      if (tags.artist.empty()) tags.artist = DecodeLatin1(v1.subspan(33u, 30u));
    }
  }

  return tags;
}

bool WriteWavPcm16(const std::filesystem::path& path, const int16_t* pcm, size_t frames,
                   uint32_t sample_rate, uint32_t channels) {
  if (sample_rate == 0u || channels == 0u || channels > 8u) return false;
  if (frames > 0u && !pcm) return false;

  const uint64_t data_bytes64 = uint64_t(frames) * uint64_t(channels) * 2u;
  if (data_bytes64 > 0xFFFFFFFFull - 36ull) return false;
  const uint32_t data_bytes = uint32_t(data_bytes64);
  const uint32_t byte_rate = sample_rate * channels * 2u;
  const uint16_t block_align = uint16_t(channels * 2u);

  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  if (!ofs.is_open()) return false;

  std::array<uint8_t, 44> hdr{};
  std::memcpy(hdr.data() + 0, "RIFF", 4);
  StoreLe32(hdr.data() + 4, 36u + data_bytes);
  std::memcpy(hdr.data() + 8, "WAVE", 4);
  std::memcpy(hdr.data() + 12, "fmt ", 4);
  StoreLe32(hdr.data() + 16, 16u);
  StoreLe16(hdr.data() + 20, 1u);  // PCM
  StoreLe16(hdr.data() + 22, uint16_t(channels));
  StoreLe32(hdr.data() + 24, sample_rate);
  StoreLe32(hdr.data() + 28, byte_rate);
  StoreLe16(hdr.data() + 32, block_align);
  StoreLe16(hdr.data() + 34, 16u);
  std::memcpy(hdr.data() + 36, "data", 4);
  StoreLe32(hdr.data() + 40, data_bytes);

  ofs.write(reinterpret_cast<const char*>(hdr.data()), std::streamsize(hdr.size()));
  if (data_bytes > 0u) {
    // Write explicit little-endian 16-bit samples in chunks (no-op on LE, safe on BE).
    std::array<uint8_t, 4096> chunk{};
    const size_t total_samples = frames * size_t(channels);
    size_t idx = 0u;
    while (idx < total_samples) {
      const size_t n = std::min<size_t>(chunk.size() / 2u, total_samples - idx);
      for (size_t i = 0; i < n; ++i) {
        StoreLe16(chunk.data() + i * 2u, static_cast<uint16_t>(pcm[idx + i]));
      }
      ofs.write(reinterpret_cast<const char*>(chunk.data()), std::streamsize(n * 2u));
      idx += n;
    }
  }
  ofs.flush();
  return ofs.good();
}

bool WavStreamReader::Open(const std::filesystem::path& path, uint32_t loop_start, uint32_t loop_end) {
  Close();

  std::ifstream ifs(path, std::ios::binary | std::ios::ate);
  if (!ifs.is_open()) return false;
  const std::streampos end_pos = ifs.tellg();
  if (end_pos < std::streampos(44)) return false;
  const uint64_t file_size = uint64_t(end_pos);

  ifs.seekg(0, std::ios::beg);
  std::array<uint8_t, 12> riff{};
  if (!ifs.read(reinterpret_cast<char*>(riff.data()), std::streamsize(riff.size()))) return false;
  if (std::memcmp(riff.data(), "RIFF", 4) != 0 || std::memcmp(riff.data() + 8, "WAVE", 4) != 0) {
    return false;
  }

  bool got_fmt = false;
  bool got_data = false;
  uint32_t sr = 0u;
  uint32_t ch = 0u;
  uint64_t data_off = 0u;
  uint64_t data_sz = 0u;

  uint64_t pos = 12u;
  while (RangeValid(pos, 8u, file_size) && (!got_fmt || !got_data)) {
    std::array<uint8_t, 8> chdr{};
    ifs.seekg(std::streamoff(pos), std::ios::beg);
    if (!ifs.read(reinterpret_cast<char*>(chdr.data()), std::streamsize(chdr.size()))) return false;
    const uint32_t chunk_sz = LoadLe32(chdr.data() + 4);
    const uint64_t payload_off = pos + 8u;
    if (!RangeValid(payload_off, chunk_sz, file_size)) return false;

    if (std::memcmp(chdr.data(), "fmt ", 4) == 0) {
      if (chunk_sz < 16u) return false;
      std::array<uint8_t, 40> fmt{};
      const size_t read_n = std::min<size_t>(fmt.size(), chunk_sz);
      if (!ifs.read(reinterpret_cast<char*>(fmt.data()), std::streamsize(read_n))) return false;
      const uint16_t audio_fmt = LoadLe16(fmt.data() + 0);
      const uint16_t num_ch = LoadLe16(fmt.data() + 2);
      const uint32_t rate = LoadLe32(fmt.data() + 4);
      const uint16_t bps = LoadLe16(fmt.data() + 14);

      bool is_pcm16 = (audio_fmt == 1u && bps == 16u);
      if (audio_fmt == 0xFFFEu && read_n >= 40u && bps == 16u) {
        static constexpr std::array<uint8_t, 16> kPcmSubformat = {
            0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
            0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71};
        is_pcm16 = std::memcmp(fmt.data() + 24, kPcmSubformat.data(), 16) == 0;
      }
      if (!is_pcm16 || num_ch == 0u || num_ch > 8u || rate == 0u) return false;
      sr = rate;
      ch = num_ch;
      got_fmt = true;
    } else if (std::memcmp(chdr.data(), "data", 4) == 0) {
      data_off = payload_off;
      data_sz = chunk_sz;
      got_data = true;
    }

    const uint64_t padded = uint64_t(chunk_sz) + (chunk_sz & 1u);
    if (padded > file_size - payload_off) break;
    pos = payload_off + padded;
  }

  if (!got_fmt || !got_data) return false;
  const uint64_t frame_bytes = uint64_t(ch) * 2u;
  const uint64_t total_frames64 = data_sz / frame_bytes;
  if (total_frames64 > 0xFFFFFFFFull) return false;

  file_ = std::move(ifs);
  is_open_ = true;
  data_offset_ = data_off;
  sample_rate_ = sr;
  channels_ = ch;
  total_frames_ = uint32_t(total_frames64);
  loop_start_ = std::min(loop_start, total_frames_);
  loop_end_ = (loop_end == 0u || loop_end > total_frames_) ? total_frames_ : loop_end;
  if (loop_end_ <= loop_start_) {
    loop_start_ = 0u;
    loop_end_ = total_frames_;
  }

  Reset();
  return true;
}

void WavStreamReader::Close() {
  if (file_.is_open()) file_.close();
  is_open_ = false;
  data_offset_ = 0;
  sample_rate_ = 0;
  channels_ = 0;
  total_frames_ = 0;
  loop_start_ = 0;
  loop_end_ = 0;
  current_frame_ = 0;
  eof_ = true;
}

void WavStreamReader::Reset() {
  current_frame_ = 0u;
  eof_ = !is_open_ || (total_frames_ == 0u);
  if (is_open_) {
    file_.clear();
    file_.seekg(std::streamoff(data_offset_), std::ios::beg);
  }
}

size_t WavStreamReader::ReadStereoFloat(float* out, size_t max_frames, bool loop) {
  if (!is_open_ || !out || max_frames == 0u || eof_ || total_frames_ == 0u) return 0u;

  const uint32_t frame_bytes = channels_ * 2u;
  std::array<uint8_t, 512u * 16u> raw{};  // up to 512 frames * 8ch * 2 bytes
  size_t written = 0u;
  bool wrapped_without_progress = false;

  while (written < max_frames) {
    const uint32_t limit_frame = loop ? loop_end_ : total_frames_;
    if (current_frame_ >= limit_frame) {
      if (!loop || wrapped_without_progress || loop_end_ <= loop_start_) {
        eof_ = true;
        break;
      }
      current_frame_ = loop_start_;
      wrapped_without_progress = true;
      continue;
    }

    const size_t max_chunk = std::min<size_t>(512u, max_frames - written);
    const size_t take = std::min<size_t>(max_chunk, size_t(limit_frame - current_frame_));
    const uint64_t seek_off = data_offset_ + uint64_t(current_frame_) * uint64_t(frame_bytes);
    const size_t need_bytes = take * size_t(frame_bytes);

    file_.clear();
    file_.seekg(std::streamoff(seek_off), std::ios::beg);
    if (!file_.read(reinterpret_cast<char*>(raw.data()), std::streamsize(need_bytes))) {
      eof_ = true;
      break;
    }

    for (size_t i = 0; i < take; ++i) {
      const uint8_t* fp = raw.data() + i * size_t(frame_bytes);
      const float l = float(LoadLeS16(fp)) / 32768.0f;
      const float r = (channels_ == 1u) ? l : (float(LoadLeS16(fp + 2u)) / 32768.0f);
      out[(written + i) * 2u + 0u] = l;
      out[(written + i) * 2u + 1u] = r;
    }
    current_frame_ += uint32_t(take);
    written += take;
    if (take > 0u) wrapped_without_progress = false;
  }

  return written;
}

}  // namespace doa4::jukebox::containers
