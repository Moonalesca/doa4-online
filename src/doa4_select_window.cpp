// doa4_select_window.cpp: see doa4_select_window.h.

#include "doa4_select_window.h"

#include <algorithm>

namespace doa4::select_window {

namespace {
constexpr uint32_t kSpriteSheet = labels::kSheet << 16;
constexpr uint32_t kGameIdBase = kSpriteSheet | labels::kFirstOldLabel;  // 0x6007B: COS. 1
constexpr uint32_t kGameIds = labels::kRecords - labels::kFirstOldLabel;  // 74: records 123..196
}  // namespace

uint32_t First(uint32_t cursor, uint32_t count, uint32_t previous_first) {
  if (count <= kRows) return 0;
  const uint32_t c = std::min(cursor, count - 1);
  const uint32_t f = std::min(previous_first, count - kRows);
  if (c < f) return c;                  // above the window: the cursor's row becomes the top one
  if (c >= f + kRows) return c - (kRows - 1);  // below it: the cursor's row becomes the bottom one
  return f;
}

uint32_t End(uint32_t first, uint32_t count) { return std::min(first + kRows, count); }

std::string ModeText(Mode mode) {
  switch (mode) {
    case Mode::kButtonDigits:
      return "a 15-row window, rows = the button + digits";
    case Mode::kBlankCell:
      return "a 15-row window, rows = the blank cell";
    case Mode::kGameIds:
      break;
  }
  return "a 15-row window, rows = the game's labels up to COS. 74";
}

std::optional<uint32_t> GameId(uint32_t costume) {
  if (costume >= kGameIds) return std::nullopt;
  return kGameIdBase + costume;
}

Columns DigitColumns(uint32_t number, const labels::DigitInk& ink) {
  Columns out;
  const std::array<int, 3> places = labels::DigitsOf(number);
  std::array<labels::Glyph, 3> glyphs{};
  for (int place : places) {
    if (place < 0) continue;
    out.digit[out.count] = place;
    glyphs[out.count] = labels::GlyphOf(ink, uint32_t(place));
    ++out.count;
  }
  if (out.count == 0) return out;
  int x = kPenX + glyphs[0].first;
  for (uint32_t k = 0; k < out.count; ++k) {
    out.x[k] = x;
    x += glyphs[k].last - glyphs[k].first + 1 + kGap;
  }
  const int last = x - 1 - kGap;  // the last ink column
  const int shift = std::min(std::max(last - kPlainLast, 0), std::max(out.x[0] - kPlainFirst, 0));
  for (uint32_t k = 0; k < out.count; ++k) out.x[k] -= shift;
  return out;
}

Row PlaceRow(uint32_t costume, float x, float y, float sx, float sy, const labels::DigitInk* ink) {
  Row row;
  row.sprites[0] = {kSpriteSheet | labels::kButtonRecord, x, y};
  row.count = 1;
  if (!ink) return row;
  // A digit's 15 rows start at the button's row kDigitY: its centre sits this far below the button's.
  const float dy = float(labels::kDigitY) + float(labels::kDigitHeight) / 2.0f - float(kButtonHeight) / 2.0f;
  const Columns columns = DigitColumns(costume + 1, *ink);
  for (uint32_t k = 0; k < columns.count; ++k) {
    row.sprites[row.count++] = {kSpriteSheet | (labels::kFirstDigitRecord + uint32_t(columns.digit[k])),
                                x + sx * float(columns.x[k]), y + sy * dy};
  }
  return row;
}

}  // namespace doa4::select_window
