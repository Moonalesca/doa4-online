// The hooks of PC SETTINGS as page 7 of the game's OPTIONS screen (doa4_pc_settings.h). MODE SELECT's PC SETTINGS item
// enters it (doa4_mode_select_hooks.cpp).

#include <bit>
#include <cstdint>
#include <optional>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>

#include "doa4_pc_settings.h"
#include "generated/default/dead_or_alive_4_init.h"

extern "C" {
REX_EXTERN(__imp__sub_82520DA8);
REX_EXTERN(__imp__sub_82520E68);
REX_EXTERN(__imp__sub_82520EC8);
REX_EXTERN(__imp__sub_825208D8);
REX_EXTERN(__imp__sub_823A10D8);
REX_EXTERN(__imp__sub_823A2E18);
REX_EXTERN(__imp__sub_823A2E30);
REX_EXTERN(__imp__sub_823A1DE0);
REX_EXTERN(__imp__sub_8251EBC0);
REX_EXTERN(__imp__sub_8251E5F0);
}

namespace {
namespace ps = doa4::pc_settings;

doa4::GuestBytes GuestOf(uint8_t* base) {
  return doa4::GuestBytes{
      [base](uint32_t a) { return *(const uint8_t*)REX_RAW_ADDR(a); },
      [base](uint32_t a, uint8_t v) { *(uint8_t*)REX_RAW_ADDR(a) = v; },
  };
}

uint32_t Half(uint8_t* base, uint32_t a) { return REX_LOAD_U16(a); }
void SetHalf(uint8_t* base, uint32_t a, uint32_t v) { REX_STORE_U16(a, uint16_t(v)); }
uint32_t Word(uint8_t* base, uint32_t a) { return REX_LOAD_U32(a); }
void SetWord(uint8_t* base, uint32_t a, uint32_t v) { REX_STORE_U32(a, v); }
float Float(uint8_t* base, uint32_t a) { return std::bit_cast<float>(uint32_t(REX_LOAD_U32(a))); }

uint32_t CursorAddress(uint8_t* base) { return ps::kCursors + 2 * (Half(base, ps::kDepth) & 0xFF); }

}  // namespace

// The row count of a page (r3): page 7's from the list shown.
REX_HOOK_RAW(sub_82520DA8) {
  if (ps::Installed() && ctx.r3.u32 == ps::kPcPage) {
    ctx.r3.u64 = ps::RowCount();
    return;
  }
  __imp__sub_82520DA8(ctx, base);
}

// The rows of a page (r3) that show a value: page 7's rows with choices.
REX_HOOK_RAW(sub_82520E68) {
  if (ps::Installed() && ctx.r3.u32 == ps::kPcPage) {
    ctx.r3.u64 = ps::ValueMask();
    return;
  }
  __imp__sub_82520E68(ctx, base);
}

// A valued row's kind (r3 page, r4 index, r5 page - 3): page 7's are all kKind.
REX_HOOK_RAW(sub_82520EC8) {
  if (ps::Installed() && ctx.r5.u32 == ps::kPcPage - 3) {
    ctx.r3.u64 = ps::kKind;
    return;
  }
  __imp__sub_82520EC8(ctx, base);
}

// A text (r3 index or value, r4 page - 1 or kind - 1): page 7's labels (r4 6) and the values of kind kKind (r4 4) while
// page 7 is drawn. Page 5, whose labels would be r4 4, has no rows the game draws.
REX_HOOK_RAW(sub_825208D8) {
  if (ps::Installed()) {
    if (ctx.r4.u32 == ps::kPcPage - 1) {
      ctx.r3.u64 = ps::LabelText(ctx.r3.u32);
      return;
    }
    if (ctx.r4.u32 == ps::kKind - 1 && ps::DrawsPage7(GuestOf(base))) {
      ctx.r3.u64 = ps::ValueText(ctx.r3.u32);
      return;
    }
  }
  __imp__sub_825208D8(ctx, base);
}

// The widget of a page (r3), which the label and value drawers (sub_823A1548, sub_823A1738) read their position and
// fade from: the game's table has none for page 7 (it returns 0, and the drawers then read guest address 16), so page 7
// gets its own copy of page 8's.
REX_HOOK_RAW(sub_823A10D8) {
  if (ps::Installed() && ctx.r3.u32 == ps::kPcPage) {
    ctx.r3.u64 = ps::Widget();
    return;
  }
  __imp__sub_823A10D8(ctx, base);
}

// Page 8's enter / leave drawer, also page 7's: page 7's resets its own widget's counter.
REX_HOOK_RAW(sub_823A2E18) {
  if (!ps::DrawsPage7(GuestOf(base))) {
    __imp__sub_823A2E18(ctx, base);
    return;
  }
  SetWord(base, ps::Widget() + 16, 0);
}

// Page 8's drawer (r3 the draw context, r4 the state; 3 = the page has the input), also page 7's: the row bars, the values
// and the labels, as page 8's own body draws them, with page 7's widget, values and cursor.
REX_HOOK_RAW(sub_823A2E30) {
  const doa4::GuestBytes guest = GuestOf(base);
  if (!ps::DrawsPage7(guest)) {
    __imp__sub_823A2E30(ctx, base);
    return;
  }
  const uint32_t draw = ctx.r3.u32;
  const uint32_t active = ctx.r4.u32 == 3 ? 1 : 0;
  const uint32_t cursor = Half(base, CursorAddress(base));
  const uint64_t lr = ctx.lr;
  ps::WriteValues(guest);
  ctx.r3.u64 = draw;
  ctx.r4.u64 = ps::Widget();
  ctx.r5.u64 = cursor;
  ctx.r6.u64 = active;
  sub_823A1388(ctx, base);
  const uint64_t result = ctx.r3.u64;
  ctx.r3.u64 = ps::kPcPage;
  ctx.r4.u64 = cursor;
  ctx.r6.u64 = ps::Values();
  ctx.r7.u64 = active;
  ctx.r8.u64 = 3;  // both arrows
  ctx.f1.f64 = double(Float(base, draw + 16));
  sub_823A1738(ctx, base);
  ctx.r3.u64 = ps::kPcPage;
  ctx.r4.u64 = cursor;
  ctx.r6.u64 = active;
  ctx.f1.f64 = double(Float(base, draw + 16));
  sub_823A1548(ctx, base);
  ctx.lr = lr;
  ctx.r3.u64 = result;
}

// The help line (r3 page, r4 cursor): page 7's legend "(A) Select (B) Back" and the row's help, when the game's own test
// lets a page's help show (no input lock, draw state 2).
REX_HOOK_RAW(sub_823A1DE0) {
  if (!ps::Installed() || ctx.r3.u32 != ps::kPcPage) {
    __imp__sub_823A1DE0(ctx, base);
    return;
  }
  const uint32_t row = ctx.r4.u32 & 0xFFFF;
  const uint64_t lr = ctx.lr;
  ctx.r3.u64 = 0;
  ctx.r4.u64 = 65;
  ctx.r5.u64 = ps::kSelectText;
  ctx.r6.u64 = 66;
  ctx.r7.u64 = ps::kBackText;
  sub_823B2CD0(ctx, base);
  const uint32_t legend = ctx.r3.u32;
  uint32_t text = 0;
  if (Word(base, ps::kInputLock) == 0 && Word(base, ps::kDrawState) == 2) text = ps::HelpText(row);
  ctx.r3.u64 = 0;
  ctx.r4.u64 = 1;
  ctx.r5.u64 = text;
  ctx.r6.u64 = legend;
  ctx.r7.u64 = 0;
  sub_823B26D8(ctx, base);
  ctx.lr = lr;
}

// OPTIONS' update: page 7's handler while page 7 is open (the game's own update has nothing for page 7).
REX_HOOK_RAW(sub_8251EBC0) {
  const doa4::GuestBytes guest = GuestOf(base);
  if (!ps::Open(guest) || (Half(base, ps::kDepth) & 0xFFFF) == 0) {
    __imp__sub_8251EBC0(ctx, base);
    return;
  }
  const uint64_t lr = ctx.lr;
  const uint32_t cursor_at = CursorAddress(base);
  const uint32_t rows = ps::RowCount();
  ctx.r3.u64 = cursor_at;
  ctx.r4.u64 = rows;
  sub_8251C2D0(ctx, base);
  ps::Input in;
  in.cursor = Half(base, cursor_at);
  ctx.r3.u64 = in.cursor;
  ctx.r4.u64 = rows;
  sub_8251CA28(ctx, base);
  in.back = (ctx.r3.u32 & 0xFF) != 0;
  if (!in.back) {
    ctx.r3.u64 = 1;
    sub_8251CF68(ctx, base);
    in.confirm = (ctx.r3.u32 & 0xFF) != 0;
    const uint32_t choices = ps::Choices(in.cursor);
    if (choices > 1) {
      const uint32_t now = ps::Current(in.cursor);
      SetHalf(base, ps::Scratch(), now);
      ctx.r3.u64 = ps::Scratch();
      ctx.r4.u64 = choices;
      ctx.r5.u64 = 1;
      ctx.r6.u64 = 0;
      sub_8251C4F0(ctx, base);
      const uint32_t next = Half(base, ps::Scratch());
      if (next != now) in.value = next;
    }
  }
  const ps::Result result = ps::Step(in);
  switch (result.outcome) {
    case ps::Outcome::kEnterPage:
    case ps::Outcome::kLeavePage:
      SetHalf(base, cursor_at, result.cursor);
      break;
    case ps::Outcome::kLeaveOptions:
      // As OPTIONS' own B on its category list: back to depth 0, then the game's way out (MODE SELECT).
      REXLOG_INFO("[doa4][PC] PC SETTINGS: back to MODE SELECT");
      SetHalf(base, ps::kDepth, 0);
      SetWord(base, ps::kPage, 0);
      ctx.r3.u64 = 1;
      sub_82536C88(ctx, base);
      ctx.r3.u64 = Word(base, ps::kLeaveArg);
      sub_8230E930(ctx, base);
      break;
    default:
      break;
  }
  ctx.lr = lr;
  ctx.r3.u64 = 1;
}

// OPTIONS' init: after MODE SELECT's PC SETTINGS, OPTIONS opens on page 7 (depth 1, first row).
REX_HOOK_RAW(sub_8251E5F0) {
  __imp__sub_8251E5F0(ctx, base);
  if (!ps::Installed() || !ps::TakeOpening()) return;
  REXLOG_INFO("[doa4][PC] PC SETTINGS: OPTIONS opened on its page");
  SetWord(base, ps::kPage, ps::kPcPage);
  SetHalf(base, ps::kDepth, 1);
  SetHalf(base, ps::kCursors + 2, 0);
}
