// The game's four file-table readers, copied so that every row read goes through file_rows::RowAddress (costume library
// plan, Task 3; the row rule: doa4_file_rows.h).
//
// The game names a file by a global number and reads its 4-byte row {u8 archive, u8 0, be16 entry} from the retail table
// at 0x82C3B2E8 + 4 * file. Four functions read that table (census notes/research/2026-11-24-c250-census.md Q1, Q2), each
// with one caller, all on the game's main thread:
//   sub_82402600  open: starts reading a queued file (caller: the load dispatcher sub_82401CD8)
//   sub_824026E8  poll: the open file's state; on a read error it calls sub_82402910 (caller: the dispatcher)
//   sub_82402910  error path: the archive's read error (caller: sub_824026E8)
//   sub_824029F0  the size of a file (caller: sub_823FC310, boot-time sizes of files 716-719)
// Each CopyOf_ function below is the generated body (generated/default/dead_or_alive_4_recomp.9.cpp, DEFINE_REX_FUNC of
// the same name) copied verbatim, tabs and PowerPC comments included, with one kind of change: each load of a table row
// (seven read sites, 11 loads: the archive byte, and in open and size also the entry halfword) reads at Row(call, file)
// instead of table + 4 * file, into the same register; file is the original's index register >> 2. Those lines, and only
// those, end with the marker comment file_rows. The registers that held the table base and 4 * file keep their original values (their
// lines are unchanged). tests/tools/test_code_copies.py compares each copy with the generated body line for line; after a
// regeneration that changes a body, copy it again and re-apply the rule.
//
// With no second table installed (file_rows::Installed() is Second{}), Row is table + 4 * file for every retail number
// (< 1640), so the copies read the same bytes as the originals. A number from 1640 up reads the second table's row, or
// kSafeFile's row when the second table has none (the originals read past the table).
//
// Counts: per reader, its calls and the calls that read a row for a file >= 1640 (relaxed atomics). One line at start-up
// and one at exit (doa4_file_readers_log, called by the app), and while the game runs one line at each power of two of a
// reader's calls and of its >= 1640 calls (an offline check ends the game with TerminateProcess, so no exit line then).
//
// The poll reader's hook also counts the call for the DOA4_NP_TRACE clock trace (kind "call24026E8"), which
// np_det_trace.cpp's own hook on sub_824026E8 did before: a symbol takes one hook, so that count moved here.

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <string>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include "doa4_file_rows.h"
#include "generated/default/dead_or_alive_4_init.h"
#include "net/np_det_internal.h"

namespace {
namespace fr = doa4::file_rows;

enum Reader : int { kOpen, kPoll, kError, kSize, kReaders };
constexpr const char* kNames[kReaders] = {"open sub_82402600", "poll sub_824026E8", "error sub_82402910",
                                          "size sub_824029F0"};

struct Counts {
  std::atomic<uint64_t> calls{0};
  std::atomic<uint64_t> high{0};  // calls that read a row for a file >= 1640
};
std::array<Counts, kReaders> g_counts;

// One call of a reader: the last file whose row it read, and whether any of them was >= 1640.
struct Call {
  static constexpr uint32_t kNone = 0xFFFFFFFFu;
  uint32_t file = kNone;
  bool high = false;
};

// The guest address of `file`'s row (file = the original's index register >> 2), noted in `call`. REX_LOAD_* may evaluate
// its address twice (REX_PHYS_HOST_OFFSET); both evaluations note the same.
uint32_t Row(Call& call, uint32_t file) {
  file &= 0xFFFFu;  // the halfword the game loaded; RowAddress masks the same way
  call.file = file;
  if (file >= fr::kRetailCount) call.high = true;
  return fr::RowAddress(fr::Installed(), file);
}

uint64_t Begin(Reader r) { return g_counts[r].calls.fetch_add(1, std::memory_order_relaxed) + 1; }

void End(Reader r, uint64_t n, const Call& call) {
  const uint64_t high = call.high ? g_counts[r].high.fetch_add(1, std::memory_order_relaxed) + 1 : 0;
  if (std::has_single_bit(n)) {
    REXLOG_INFO("[doa4][FILES] reader {}: call {} ({}), {} calls with file >= 1640", kNames[r], n,
                call.file == Call::kNone ? std::string("no row read") : "file " + std::to_string(call.file),
                g_counts[r].high.load(std::memory_order_relaxed));
  }
  if (high && std::has_single_bit(high)) {
    REXLOG_INFO("[doa4][FILES] reader {}: call {} read the row of file {} (>= 1640): {} such calls", kNames[r], n,
                call.file, high);
  }
}
}  // namespace

// At start-up and at exit (the app): every reader's counts and the installed second table.
extern "C" void doa4_file_readers_log(const char* when) {
  std::string counts;
  for (int r = 0; r < kReaders; ++r) {
    if (r) counts += "; ";
    counts += std::string(kNames[r]) + " " + std::to_string(g_counts[r].calls.load(std::memory_order_relaxed)) +
              " calls, " + std::to_string(g_counts[r].high.load(std::memory_order_relaxed)) + " with file >= 1640";
  }
  const fr::Second second = fr::Installed();
  REXLOG_INFO("[doa4][FILES] readers at {}: {}; second table: {}", when, counts,
              second.count ? std::to_string(second.count) + " rows at guest " + std::to_string(second.table)
                           : std::string("none"));
}

static void CopyOf_sub_82402600(PPCContext& __restrict ctx, uint8_t* base, Call& call) {
	REX_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82402608;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// mr r26,r5
	ctx.r26.u64 = ctx.r5.u64;
	// addi r31,r11,26492
	ctx.r31.s64 = ctx.r11.s64 + 26492;
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r27,r11
	ctx.r27.u64 = ctx.r11.u64;
loc_82402620:
	// lwz r10,32(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8240263c
	if (ctx.cr6.eq) goto loc_8240263C;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// addi r31,r31,36
	ctx.r31.s64 = ctx.r31.s64 + 36;
	// cmpwi cr6,r27,1
	ctx.cr6.compare<int32_t>(ctx.r27.s32, 1, ctx.xer);
	// blt cr6,0x82402620
	if (ctx.cr6.lt) goto loc_82402620;
loc_8240263C:
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// sth r3,10(r31)
	REX_STORE_U16(ctx.r31.u32 + 10, ctx.r3.u16);
	// rlwinm r30,r3,2,14,29
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0x3FFFC;
	// stw r4,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r4.u32);
	// addi r29,r10,-19736
	ctx.r29.s64 = ctx.r10.s64 + -19736;
	// sth r11,12(r31)
	REX_STORE_U16(ctx.r31.u32 + 12, ctx.r11.u16);
	// stw r6,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r6.u32);
	// addi r28,r29,2
	ctx.r28.s64 = ctx.r29.s64 + 2;
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// stb r11,8(r31)
	REX_STORE_U8(ctx.r31.u32 + 8, ctx.r11.u8);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lbzx r3,r30,r29
	ctx.r3.u64 = REX_LOAD_U8(Row(call, ctx.r30.u32 >> 2));  // file_rows
	// lhzx r4,r30,r28
	ctx.r4.u64 = REX_LOAD_U16(Row(call, ctx.r30.u32 >> 2) + 2);  // file_rows
	// bl 0x829bc1d8
	ctx.lr = 0x82402674;
	sub_829BC1D8(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r3.u32);
	// bne cr6,0x82402698
	if (!ctx.cr6.eq) goto loc_82402698;
loc_82402680:
	// lhzx r4,r30,r28
	ctx.r4.u64 = REX_LOAD_U16(Row(call, ctx.r30.u32 >> 2) + 2);  // file_rows
	// lbzx r3,r30,r29
	ctx.r3.u64 = REX_LOAD_U8(Row(call, ctx.r30.u32 >> 2));  // file_rows
	// bl 0x829bc1d8
	ctx.lr = 0x8240268C;
	sub_829BC1D8(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r3.u32);
	// beq cr6,0x82402680
	if (ctx.cr6.eq) goto loc_82402680;
loc_82402698:
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x829bbd90
	ctx.lr = 0x824026A0;
	sub_829BBD90(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x829bb3c8
	ctx.lr = 0x824026B4;
	sub_829BB3C8(ctx, base);
	// bl 0x829bcd60
	ctx.lr = 0x824026B8;
	sub_829BCD60(ctx, base);
	// bl 0x82790138
	ctx.lr = 0x824026BC;
	sub_82790138(ctx, base);
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// rlwinm r11,r30,11,0,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 11) & 0xFFFFF800;
	// cmplwi cr6,r26,0
	ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
	// stw r3,3076(r10)
	REX_STORE_U32(ctx.r10.u32 + 3076, ctx.r3.u32);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// beq cr6,0x824026dc
	if (ctx.cr6.eq) goto loc_824026DC;
	// stw r11,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r11.u32);
loc_824026DC:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

static void CopyOf_sub_824026E8(PPCContext& __restrict ctx, uint8_t* base, Call& call) {
	REX_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x824026F0;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmpwi cr6,r3,1
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
	// blt cr6,0x82402708
	if (ctx.cr6.lt) goto loc_82402708;
loc_824026FC:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82402708:
	// rlwinm r10,r3,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// add r10,r3,r10
	ctx.r10.u64 = ctx.r3.u64 + ctx.r10.u64;
	// addi r11,r11,26492
	ctx.r11.s64 = ctx.r11.s64 + 26492;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x824026fc
	if (ctx.cr6.eq) goto loc_824026FC;
	// lhz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 12);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// sth r9,12(r31)
	REX_STORE_U16(ctx.r31.u32 + 12, ctx.r9.u16);
	// bl 0x829bb570
	ctx.lr = 0x8240273C;
	sub_829BB570(ctx, base);
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// lhz r7,10(r31)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r31.u32 + 10);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// addi r30,r11,-19736
	ctx.r30.s64 = ctx.r11.s64 + -19736;
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// rotlwi r6,r7,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// addi r29,r11,15752
	ctx.r29.s64 = ctx.r11.s64 + 15752;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lbzx r4,r6,r30
	ctx.r4.u64 = REX_LOAD_U8(Row(call, ctx.r6.u32 >> 2));  // file_rows
	// bl 0x82385160
	ctx.lr = 0x82402764;
	sub_82385160(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82402784
	if (ctx.cr6.eq) goto loc_82402784;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r27,3076(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 3076);
	// bl 0x82790138
	ctx.lr = 0x82402778;
	sub_82790138(ctx, base);
	// subf r5,r27,r3
	ctx.r5.u64 = ctx.r3.u64 - ctx.r27.u64;
	// cmplwi cr6,r5,10000
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 10000, ctx.xer);
	// bge cr6,0x8240278c
	if (!ctx.cr6.lt) goto loc_8240278C;
loc_82402784:
	// cmpwi cr6,r28,4
	ctx.cr6.compare<int32_t>(ctx.r28.s32, 4, ctx.xer);
	// bne cr6,0x82402808
	if (!ctx.cr6.eq) goto loc_82402808;
loc_8240278C:
	// lhz r3,10(r31)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r31.u32 + 10);
	// bl 0x82402910
	ctx.lr = 0x82402794;
	sub_82402910(ctx, base);
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x829bb428
	ctx.lr = 0x8240279C;
	sub_829BB428(ctx, base);
	// lhz r3,10(r31)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r31.u32 + 10);
	// rotlwi r11,r3,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 2);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lbzx r30,r11,r30
	ctx.r30.u64 = REX_LOAD_U8(Row(call, ctx.r11.u32 >> 2));  // file_rows
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82385160
	ctx.lr = 0x824027B4;
	sub_82385160(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x824027c4
	if (ctx.cr6.eq) goto loc_824027C4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x823fce20
	ctx.lr = 0x824027C4;
	sub_823FCE20(ctx, base);
loc_824027C4:
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x829bbd90
	ctx.lr = 0x824027CC;
	sub_829BBD90(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x829bb3c8
	ctx.lr = 0x824027DC;
	sub_829BB3C8(ctx, base);
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// bge cr6,0x8240282c
	if (!ctx.cr6.lt) goto loc_8240282C;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,1
	ctx.r3.s64 = 1;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// stw r10,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r10.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82402808:
	// cmpwi cr6,r28,3
	ctx.cr6.compare<int32_t>(ctx.r28.s32, 3, ctx.xer);
	// bne cr6,0x82402844
	if (!ctx.cr6.eq) goto loc_82402844;
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x829bbcf0
	ctx.lr = 0x82402818;
	sub_829BBCF0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r4,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r4.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_8240282C:
	// lis r10,32767
	ctx.r10.s64 = 2147418112;
	// ori r10,r10,65534
	ctx.r10.u64 = ctx.r10.u64 | 65534;
	// cmpw cr6,r11,r10
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bgt cr6,0x82402840
	if (ctx.cr6.gt) goto loc_82402840;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_82402840:
	// stw r10,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r10.u32);
loc_82402844:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

static void CopyOf_sub_82402910(PPCContext& __restrict ctx, uint8_t* base, Call& call) {
	REX_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// rlwinm r9,r3,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-19736
	ctx.r11.s64 = ctx.r11.s64 + -19736;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r3,r10,15752
	ctx.r3.s64 = ctx.r10.s64 + 15752;
	// lbzx r4,r9,r11
	ctx.r4.u64 = REX_LOAD_U8(Row(call, ctx.r9.u32 >> 2));  // file_rows
	// bl 0x82385160
	ctx.lr = 0x82402940;
	sub_82385160(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x824029d4
	if (!ctx.cr6.eq) goto loc_824029D4;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82402974
	if (ctx.cr6.eq) goto loc_82402974;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r8,472(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 472);
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x82402974
	if (ctx.cr6.eq) goto loc_82402974;
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// bl 0x82449a48
	ctx.lr = 0x82402974;
	sub_82449A48(ctx, base);
loc_82402974:
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r30,-31984
	ctx.r30.s64 = -2096103424;
loc_8240297C:
	// lwz r7,4556(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 4556);
	// cmplw cr6,r7,r31
	ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r31.u32, ctx.xer);
	// beq cr6,0x82402990
	if (ctx.cr6.eq) goto loc_82402990;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824f3448
	ctx.lr = 0x82402990;
	sub_824F3448(ctx, base);
loc_82402990:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplwi cr6,r31,24
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 24, ctx.xer);
	// blt cr6,0x8240297c
	if (ctx.cr6.lt) goto loc_8240297C;
	// li r31,0
	ctx.r31.s64 = 0;
loc_824029A0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x824029A8;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x824029c0
	if (!ctx.cr6.eq) goto loc_824029C0;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplwi cr6,r31,4
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 4, ctx.xer);
	// blt cr6,0x824029a0
	if (ctx.cr6.lt) goto loc_824029A0;
	// b 0x824029c8
	goto loc_824029C8;
loc_824029C0:
	// cmplwi cr6,r31,4
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 4, ctx.xer);
	// blt cr6,0x824029cc
	if (ctx.cr6.lt) goto loc_824029CC;
loc_824029C8:
	// li r31,0
	ctx.r31.s64 = 0;
loc_824029CC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82790110
	ctx.lr = 0x824029D4;
	sub_82790110(ctx, base);
loc_824029D4:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

static void CopyOf_sub_824029F0(PPCContext& __restrict ctx, uint8_t* base, Call& call) {
	REX_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x824029F8;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// rlwinm r31,r3,2,14,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0x3FFFC;
	// addi r29,r11,-19736
	ctx.r29.s64 = ctx.r11.s64 + -19736;
	// addi r28,r29,2
	ctx.r28.s64 = ctx.r29.s64 + 2;
	// lbzx r3,r31,r29
	ctx.r3.u64 = REX_LOAD_U8(Row(call, ctx.r31.u32 >> 2));  // file_rows
	// lhzx r4,r31,r28
	ctx.r4.u64 = REX_LOAD_U16(Row(call, ctx.r31.u32 >> 2) + 2);  // file_rows
	// bl 0x829bc1d8
	ctx.lr = 0x82402A18;
	sub_829BC1D8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82402a3c
	if (!ctx.cr6.eq) goto loc_82402A3C;
loc_82402A24:
	// lhzx r4,r31,r28
	ctx.r4.u64 = REX_LOAD_U16(Row(call, ctx.r31.u32 >> 2) + 2);  // file_rows
	// lbzx r3,r31,r29
	ctx.r3.u64 = REX_LOAD_U8(Row(call, ctx.r31.u32 >> 2));  // file_rows
	// bl 0x829bc1d8
	ctx.lr = 0x82402A30;
	sub_829BC1D8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x82402a24
	if (ctx.cr6.eq) goto loc_82402A24;
loc_82402A3C:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829bbd90
	ctx.lr = 0x82402A44;
	sub_829BBD90(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829bbcf0
	ctx.lr = 0x82402A50;
	sub_829BBCF0(ctx, base);
	// rlwinm r3,r31,11,0,20
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 11) & 0xFFFFF800;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

REX_HOOK_RAW(sub_82402600) {
  const uint64_t n = Begin(kOpen);
  Call call;
  CopyOf_sub_82402600(ctx, base, call);
  End(kOpen, n, call);
}

REX_HOOK_RAW(sub_824026E8) {
  doa4::np::det::TraceRead(doa4::np::det::kRdCall0, uint32_t(ctx.lr));  // DOA4_NP_TRACE only; nothing otherwise
  const uint64_t n = Begin(kPoll);
  Call call;
  CopyOf_sub_824026E8(ctx, base, call);
  End(kPoll, n, call);
}

REX_HOOK_RAW(sub_82402910) {
  const uint64_t n = Begin(kError);
  Call call;
  CopyOf_sub_82402910(ctx, base, call);
  End(kError, n, call);
}

REX_HOOK_RAW(sub_824029F0) {
  const uint64_t n = Begin(kSize);
  Call call;
  CopyOf_sub_824029F0(ctx, base, call);
  End(kSize, n, call);
}
