// Alpha-152's Dead or Alive Dimensions attacks for a player's Alpha-152: a part of the Dimensions balance
// (doa4_alpha_balance.h), under the same box.
//
// What she gets: Dimensions' command lists (kick strings that end in place of DOA4's endless ones, follow-up kicks
// on K alone, a low kick on down + F+K, F (the guard button) out of her float to come down at once, P out of her float
// for a dive attack, another strike on plain P+K, a new strike on back + P, other throw inputs, and a new throw), and
// the moves those lists need and DOA4 has not. The dive and that strike play two animations that only Dimensions' files
// have. They come from a file made of the player's own copy (tools/alpha152_dimensions.py); without it those two
// attacks stay out and the rest works.
//
// Where it goes: new command lists, programs, grab rows and move scripts are written to a buffer of our own (one a
// load slot), and the pointers of the loaded pack are set to them. The new moves take the ids of DOA4 strikes that
// nothing starts (kNewMoves), and attack rows that no strike uses, so no table of the pack grows. The two animations
// are in one block all slots share, and the slot's table of animations is pointed at it.
//
// The state lives in guest memory only: a pack has the attacks when its command list 18 points into the slot's buffer,
// and the bytes that were replaced are kept in that buffer. A pack the game loads again is simply seen as DOA4's.
//
// The tables were read from both games' packs. Offsets are from the pack's start; a program's offset is its last byte,
// because the game runs programs backwards (sub_82301EC8). `{n}` in a program is Dimensions' move n, one of kNewMoves.
//
// Header-only and free of the SDK, for tests/host/alpha_attacks_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string_view>
#include <vector>

#include "doa4_alpha_balance.h"
#include "doa4_guest.h"

namespace doa4::alpha_attacks {

namespace ab = doa4::alpha_balance;

inline constexpr uint32_t kSlotBufferSize = 0x3000;
inline constexpr uint32_t kBufferSize = kSlotBufferSize * ab::kSlots;

// Header fields, as indices in the slot's table of pointers.
inline constexpr uint32_t kGrabRowsField = 32;
inline constexpr uint32_t kCommandCells = 0x8098;  // field 1: a pointer to each command list
inline constexpr uint32_t kAttackRows = 0x2170, kAttackRowSize = 0x40;
inline constexpr uint32_t kThrowRecords = 0x58F8, kThrowRecordSize = 24;  // field 6: move type 10 (the thrown one)
inline constexpr uint32_t kScriptCells = 0x11110;                         // field 21: a pointer for each animation id
inline constexpr uint32_t kGrabRowSize = 38, kGrabRowCount = 17;

// Dimensions' move id -> the DOA4 id that carries it here: one that no command, link, script or table of hers leads to.
// Scripts count too: their command 48 goes to the next id, which is how a kick with several hits goes on. The thrown
// one (751) must come right after the thrower (750): sub_82504418 reads the row index of the entry before.
struct NewMove {
  uint16_t dimensions;
  uint16_t doa4;
};
inline constexpr std::array<NewMove, 13> kNewMoves = {{
    {636, 408}, {637, 412}, {595, 414}, {596, 422}, {598, 441}, {653, 446}, {750, 606}, {751, 607},
    // the dive
    {632, 448}, {633, 420}, {634, 421}, {635, 424},
    // the last kick of 6KKKK: a copy of the second one (535) that nothing follows, so the string ends
    {556, 510},
}};
constexpr uint16_t NewId(uint16_t dimensions) {
  for (const NewMove& m : kNewMoves) {
    if (m.dimensions == dimensions) return m.doa4;
  }
  return 0;
}

inline constexpr uint32_t kChainRow = 89, kChainEndRow = 90, kDiveRow = 91;  // attack rows no strike of hers uses
inline constexpr uint32_t kThrowRow = 38;                     // a throw record no throw of hers uses
inline constexpr uint32_t kGrabRow = kGrabRowCount;           // the row added at the end

// The new command lists. Four hex digits: a program DOA4 has, by its offset; anything longer: a new program's bytes.
struct List {
  uint32_t index;
  std::string_view programs;
};
inline constexpr std::array<List, 15> kLists = {{
    // P out of the pose after a caught hold, to 494: gone
    {5, "6b64 6b54 6b74 6b84 6b94 6ba4 6bb4 6bc4 6bd4 6bf4 6c04 6c14 6c24"},
    {8, "7ac0 7b45 7b59 791d 7b25 63f6"},  // the F motion to 547: gone, here and in list 20
    {12, ""},                              // K commands 208-210: gone, here and in 13-15
    {13, ""},
    {14, "660e"},
    {15, ""},
    {20,
     "7aac 960022200002020040000206000100020c00 960022400002020020000206000100020c00 7ad4 "
     "970022100002020040000206000100020c00 970022400002020010000206000100020c00"},
    // Plain P+K leaves lists 21 and 25; list 25 gives move 328.
    {21,
     "66e1 66f3 de02220000040200100906000200021a 6d30 6412 6363 b10022000004020010000202004000020600020002 "
     "b10022000004020040000202001000020600020002 6d44 641e 639f 63ab"},
    {22, "6701 6701 652f 6543 1302221c4000030000020800500002060004000225 65a0 65b8 655a 661e 662a 6d96 6da2"},
    // Throws
    {23,
     "790d 6d0222100990098009900910095009400923000306 6d02221000028000021000024000021a000306 "
     "6e022210095009400910095009400923000306 6e02221000024000021000024000021a000306 "
     "6302225000020000020c0050000220000306 6302221000140a000306 6302224000030000020c005000022000030625 "
     "63022240000300000219005000040100030625 63022290500d1000020c005000022000030625 "
     "63022290400d1000020c005000022000030625 781c 794b 7958 78f3 7903 {653}220000040200500a06000306 "
     "{653}22100002020040000206000306 {653}22400002020010000206000306 {653}22500b01000306 7975 "
     "690222100c01000306 6102220306"},
    {24, "6401 490122100002020040000206000506 490122400002020010000206000506 6857 66d0"},
    {25, "7b32 67bd 67c9 4801221b0606"},
    // P after a caught hold, to 549: gone
    {29, "72d9 72f9 7319 70f9 7109 7119 7541 6cfd 6d0d 6d1d 76e5 76f5 6d65 6d75 6d85 7745 7755 7765"},
    // Kicks: the chain, and K alone after 454 455 476 477 492 493
    {30,
     "6fed 460222440214640020000202008000020600040002 460222440214640080000202002000020600040002 6ffd "
     "4602223f0214640020000202008000020600040002 4602223f0214640080000202002000020600040002 "
     "460222{595}146400a00004040002 460222{595}14640020000202008000020600040002 "
     "460222{595}14640080000202002000020600040002 6a40 6a2c 6a54 e40122dc01146400040002 e40122dd01146400040002 "
     "ce0122c701146400040002 d40122c601146400040002 6b24 6b10 f90122ed01146400040002 f40122ec01146400040002 "
     "7564 7578 758c 75a0 687c 6890 76a0 76d4 780c 68a4 68b8 68dd 4c0222{595}146400100004040002 "
     "4c02223f02146400100004040002 4c02224402146400100004040002 4b02224302146400100004040002 "
     "4b02224102146400100004040002 6e64 6e53 6e41 6e89 6e9b 6eac 6ec0 6e0b 6e1c 751e 7530 7420 7498 74ac 72e9 "
     "7309 7329 71b9 7359 7369 71c9 767d 768d 76b1 76c1 70d4 70e8 73c5 726d {595}227a011264000400027a0113 7339 "
     "740d 72b9 75b1 6cd5 6ce2 {556}221802146400040002 7725 77c9 77d9 77e9 77f9 7705 7715 6cc5 "
     "{595}22b300126400040002b30013 {596}22{595}146400040002 3f0222{596}146400040002 {598}223f02146400040002 {595}224102146400040002 "
     "{595}224302146400040002 6df9 {595}223c02146400040002 6efe 69d5 69f2 6ac9 6ad6 6d55 7735"},
    // F+K, with down after 490-492
    {32,
     "7433 72c8 75e7 760b 75c0 eb0122ea011264001000050506ea0113 ec0122eb011464001000050506 "
     "ed0122ec011464001000050506 f90122ed011464000506"},
}};

// Lists built in code: 18 = these, then the ways out of the float; 31 (F+P to 623 after a caught hold) = nothing.
inline constexpr std::string_view kList18 = "66ca 678d 67d9 67e9";
inline constexpr uint32_t kFloatList = 18, kEmptyList = 31;

// The moves she floats in after some of her attacks and throws. Out of the first group P gives 632 and F 636 when she
// faces her opponent, 633 and 637 (the same with a half turn) when she has her back to it; out of the second the other
// way round. The second also has 634, the end of the dive itself.
inline constexpr std::array<uint16_t, 16> kFloatsFacing = {418, 466, 472, 488, 503, 508, 540, 545,
                                                           554, 561, 584, 594, 598, 676, 696, 710};
inline constexpr std::array<uint16_t, 10> kFloatsTurned = {457, 460, 479, 482, 495, 498, 642, 646, 684, 638};

// Bytes written into the pack.
struct Patch {
  uint32_t offset;
  std::string_view bytes;  // hex
};
constexpr uint32_t MoveAt(uint32_t id) { return ab::kMoves + id * ab::kMoveSize; }
constexpr uint32_t TimingAt(uint32_t id) { return ab::kTiming + id * ab::kTimingSize; }
constexpr uint32_t RowAt(uint32_t row) { return kAttackRows + row * kAttackRowSize; }

inline constexpr std::array<Patch, 27> kPatches = {{
    // Move entries: animation, next move, type, row, four flags.
    {MoveAt(NewId(636)), "012e00000d0001010000"},
    {MoveAt(NewId(637)), "013200000d0001010000"},
    {MoveAt(NewId(595)), "025c0000035916160400"},
    {MoveAt(NewId(596)), "025d0000035a160d0400"},
    {MoveAt(NewId(598)), "025d0000035a160d0400"},
    {MoveAt(NewId(653)), "016f3fff101119190000"},
    {MoveAt(NewId(750)), "019c0000042600000000"},
    {MoveAt(NewId(751)), "019d00830a2600000000"},
    {MoveAt(NewId(556)), "009a0000020f1e1e0400"},
    // Two throws play another animation.
    {MoveAt(609), "016c"},
    {MoveAt(611), "0171"},
    // The third and last hit of 484 is DOA4's fourth (487).
    {MoveAt(486), "030901e802c516160200"},
    // Timing: startup, active, recovery, ...
    {TimingAt(486), "00000004000a00000000002f000e0000"},
    {TimingAt(NewId(636)), "00000000000000000000000100150000"},
    {TimingAt(NewId(637)), "00000000000000000000000100150000"},
    {TimingAt(NewId(595)), "000a0002001b00040000000000270000"},
    {TimingAt(NewId(596)), "000a0002001d00040000000000290000"},
    {TimingAt(NewId(598)), "000a0002001d00040000000000290000"},
    {TimingAt(NewId(556)), "000d0004001b000400000006002d0000"},
    {TimingAt(NewId(653)), "000a0003001e000400000000002b0000"},
    {TimingAt(NewId(750)), "00520000000000040000000000520000"},
    {TimingAt(609), "00070002001800040000000000210000"},
    {TimingAt(611), "000c0002001a00040000000000280000"},
    // Damage of the kicks on rows 173 and 174: 12 for DOA4's 20. The chain's third kick (575) is one of them.
    {RowAt(173) + 0x2B, "0c"},
    {RowAt(174) + 0x2B, "0c"},
    // Attack rows of the chain.
    {RowAt(kChainRow),
     "404a400b44a7404a40ce404a400e404a404a400e43574358ffffffffffffffff"
     "00030a00ffff00140b00000c000000003e99999a000003e703ea000103ed0000"},
    {RowAt(kChainEndRow),
     "40d2400944a540404042ffffffffffffffffffff43574358ffffffffffffffff"
     "00010900ffff000f0000000c000000003e99999a000003e703ea000103ed0000"},
}};
inline constexpr Patch kVictimTiming = {TimingAt(NewId(751)), "00520000000000000025000000520000"};

// Values of moves both games have, found by comparing the two games input by input: what the balance's tables
// (doa4_alpha_balance.h) do not have. Each is written only when DOA4's old bytes are there. The numbers are the moves
// (or the hold row). Read from both files: animation, timing, damage, advantage on block, hold rows. The others follow
// a rule that fits other fighters' moves: the reaction ids (+0x00), the hold that catches it (+0x20), the height
// (+0x22). What +0x2C (push) and +0x29 do is not known; the bytes are Dimensions'.
// Left out: reactions 40f6 and 4100, which no DOA4 move uses, and with them the other reactions of moves 180, 521, 526,
// 537 and 542. Also +0x24, the move she goes on with when the strike hits: Dimensions has the same moves there under
// its own numbers, so DOA4's value is the right one.
struct Fix {
  uint32_t offset;
  std::string_view doa4;
  std::string_view dimensions;
};
inline constexpr std::array<Fix, 102> kFixes = {{
    {0x00664, "0108", "0126"},  // 150: animation
    {0x0066E, "0126", "0108"},  // 151: animation
    {0x01870, "016b", "016d"},  // 612: animation
    {0x0188E, "016b", "016d"},  // 615: animation
    {0x02176, "4000", "40a0"},  // 176: reaction
    {0x021BA, "43d7", "4022"},  // 177: reaction
    {0x021BE, "43d7", "4022"},  // 177: reaction
    {0x021F8, "400b", "40a2"},  // 178: reaction
    {0x02202, "400d", "40a2"},  // 178: reaction
    {0x02236, "4072", "4040"},  // 179: reaction
    {0x022F6, "4000", "40a0"},  // 182: reaction
    {0x02378, "4007", "40a2"},  // 184: reaction
    {0x02382, "400e", "40a2"},  // 184: reaction
    {0x026F0, "43de43df", "44d344d4"},  // 193: reaction
    {0x026F6, "43de43de43de43de43de43de43de43454345", "44d344d444d344d444d344d344d443da43da"},  // 193: reaction
    {0x0271C, "4099999a", "40000000"},  // 193: push
    {0x028F6, "403c", "405e"},  // 181: reaction
    {0x02900, "403c", "405e"},  // 181: reaction
    {0x02976, "4001", "40a0"},  // 319: reaction
    {0x02B30, "4022", "4002"},  // 326: reaction
    // 328: reaction
    {0x02BB0, "405a404244a2405a4042ffffffffffffffffffff",
     "409c404844a340224048409c4048409c40224048"},
    {0x033FA, "43d7", "4022"},  // 320: reaction
    {0x033FE, "43d7", "4022"},  // 320: reaction
    {0x03536, "403c", "405e"},  // 381: reaction
    {0x03540, "403c", "405e"},  // 381: reaction
    {0x040DC, "4099999a", "40000000"},  // 582: push
    {0x04136, "404a", "4032"},  // 431: reaction
    {0x04140, "404a", "4032"},  // 431: reaction
    {0x0419C, "00000000", "3f800000"},  // 432: push
    {0x04710, "ffeb", "0003"},  // 452: the hold that catches it
    {0x04750, "ffeb", "0003"},  // 453: the hold that catches it
    {0x04790, "ffeb", "0003"},  // 454: the hold that catches it
    {0x047F6, "43104319", "40304042"},  // 189,191: reaction
    {0x04810, "ffeb", "0001"},  // 189,191: the hold that catches it
    {0x04836, "43104319", "40304042"},  // 475: reaction
    {0x04850, "ffeb", "0001"},  // 475: the hold that catches it
    {0x04870, "40c4", "4030"},  // 476: reaction
    {0x04890, "ffeb", "0001"},  // 476: the hold that catches it
    {0x048F6, "4056", "4074"},  // 490,568: reaction
    {0x04900, "4056", "4074"},  // 490,568: reaction
    // 491: reaction
    {0x04930, "404a404844a3404a4048404a4048404a404a404844d544d6ffffffffffffffff",
     "4074405640744074427c4074407444a94074427c4351435142a842aa42b842ba"},
    {0x04950, "ffeb", "0005"},  // 491: the hold that catches it
    {0x04952, "06", "07"},  // 491: height
    {0x04957, "1e", "19"},  // 491: advantage on block
    {0x0495C, "3f800000", "00000000"},  // 491: push
    {0x04970, "427e", "4074"},  // 492: reaction
    {0x04974, "427e427e427e427e", "40744074427c4074"},  // 492: reaction
    {0x04980, "427e427e4336433f", "4074427c43514351"},  // 492: reaction
    {0x04997, "1e", "19"},  // 492: advantage on block
    // 493: reaction
    {0x049B0, "404a404844a340444048404a4048404a4044404844d544d6ffffffffffffffff",
     "4074405640744074427c4074407444a94074427c4351435142a842aa42b842ba"},
    {0x049D0, "ffeb", "0005"},  // 493: the hold that catches it
    {0x049D2, "06", "07"},  // 493: height
    {0x049D7, "1e", "19"},  // 493: advantage on block
    {0x04A50, "ffeb", "0003"},  // 531: the hold that catches it
    {0x04B10, "0002", "0000"},  // 537: the hold that catches it
    {0x04B12, "02", "01"},  // 537: height
    {0x04B50, "0002", "0000"},  // 542: the hold that catches it
    {0x04B52, "02", "01"},  // 542: height
    {0x04CB6, "40d2", "4040"},  // 572,577: reaction
    {0x04CF0, "40d4", "404a"},  // 573,575: reaction
    {0x04CF6, "40d4", "404a"},  // 573,575: reaction
    {0x04CFA, "40d4", "404a"},  // 573,575: reaction
    {0x04CFE, "40d440d4", "404a404a"},  // 573,575: reaction
    // 500,505: reaction
    {0x04E70, "407440564074427e427e407440744084427e427e4336433f",
     "4310431944a34310431943104319431043104319434b434c"},
    {0x04E90, "0005", "0003"},  // 500,505: the hold that catches it
    {0x04E92, "07", "06"},  // 500,505: height
    {0x04E99, "00", "01"},  // 500,505: byte +0x29
    {0x04F30, "40304042408640304042", "4310431944a343104319"},  // 484: reaction
    {0x04F44, "434b434c", "4336433f"},  // 484: reaction
    {0x04F50, "ffeb", "0001"},  // 484: the hold that catches it
    {0x04F59, "00", "01"},  // 484: byte +0x29
    {0x04F5B, "14", "0a"},  // 484: damage
    // 462: reaction
    {0x04FF0, "42f442f5408642f442f542f442f542f442f442f5",
     "43af44e244a343b144e243af44e243af43b144e2"},
    // 468: reaction
    {0x05130, "40d640d8408640d640d840d640d840d640d640d8",
     "43af44e244a343b144e243af44e243af43b144e2"},
    {0x05310, "ffeb", "0003"},  // 521: the hold that catches it
    {0x05350, "ffeb", "0003"},  // 526: the hold that catches it
    // 0: hold row
    {0x053B0, "83068306ffffffffffffffff83068306ffffffffffffffff",
     "8306830683068306ffffffff83068306ffffffffffffffff"},
    // 1: hold row
    {0x053C8, "ffffffff83068306ffffffffffffffff83068306ffffffff",
     "ffffffffffffffff83068306ffffffff83068306ffffffff"},
    {0x0FAF0, "000a0004002600040000000000340000", "001200040025000400000000003b0000"},  // 491: timing
    {0x0FB00, "000a0004002600040000000000340000", "001200040026000400000000003c0000"},  // 492: timing
    {0x0FB10, "000a0004002600040000000000340000", "001200040025000400000000003b0000"},  // 493: timing
    {0x0FB80, "000d0002000500040000000000140000", "00140000000000040000000000140000"},  // 500: timing
    {0x10280, "000500020017000400000000001e0000", "000a0002001900000000000000250000"},  // 612: timing
    {0x10290, "00110003002d00040000000600410000", "001e0003002e00040000000b004f0000"},  // 613: timing
    {0x102B0, "000500020017000400000000001e0000", "000a0002001900000000000000250000"},  // 615: timing
    {0x10310, "001400020017000400000000002d0000", "00190002001700040000000000320000"},  // 621: timing
    {0x10320, "000d0002000d000400000000001c0000", "00140002000d00040000000000230000"},  // 622: timing
    {0x04EB4, "4086", "44a3"},  // 501,506: reaction
    {0x04ED0, "ffeb", "0003"},  // 501,506: the hold that catches it
    {0x04F10, "ffeb", "0001"},  // 502,507: the hold that catches it
    {0x04F74, "4086", "44a3"},  // 485: reaction
    {0x04F90, "ffeb", "0003"},  // 485: the hold that catches it
    {0x04F9B, "14", "05"},  // 485: damage
    {0x05034, "4086", "44a3"},  // 463: reaction
    {0x05074, "4086", "44a3"},  // 464: reaction
    {0x050BA, "ffffffffffffffffffff", "42724274427242724274"},  // 465: reaction
    {0x05174, "4086", "44a3"},  // 469: reaction
    {0x051BA, "ffffffffffffffffffff", "42724274427242724274"},  // 470,471: reaction
    {0x051D2, "09", "0a"},  // 470,471: height
    {0x0FA90, "000000020009000000000000000b0000", "00000002001300000000000000150000"},  // 485: timing
    {0x1019C, "0038", "0032"},  // 597: timing
    {0x101AC, "001a", "0020"},  // 598: timing
}};

// The dive, and the back + P strike that takes the place of 442 (same commands). Only with their animations.
inline constexpr std::array<Patch, 11> kAnimationPatches = {{
    {MoveAt(NewId(632)), "012d{634}025b16160400"},
    {MoveAt(NewId(633)), "012f{634}025b16160400"},
    {MoveAt(NewId(634)), "0361{635}0d0016160400"},
    {MoveAt(NewId(635)), "0362000000ff16160400"},
    {TimingAt(NewId(632)), "00090014003500040000000100520000"},
    {TimingAt(NewId(633)), "00090014003500040000000100520000"},
    {TimingAt(NewId(634)), "000000000000000000000001002d0000"},
    {TimingAt(NewId(635)), "00000000000000000000000000510000"},
    {MoveAt(442), "027d0000038a16160200"},
    {TimingAt(442), "00140003002200040000001300390000"},
    {RowAt(138),
     "40c443a444ad40c443a440c443a440c440c443a443cf43cfffffffffffffffff"
     "00020200ffff000b0000001e400000003e99999a000002b903e9000003ec0000"},
}};
inline constexpr Patch kDiveAttackRow = {
    RowAt(kDiveRow),
    "43bb43bb408643bb43bb43bb43bb43bb43bb43bb4345434542a642a442b442b6"
    "fff50200ffff000b0000001e000000003e99999a000002b903e9000003ec0000"};

// The new throw: its record (the hit list's address goes in at +8), one hit of 50, and its grab row.
inline constexpr std::string_view kThrowRecord = "3f8ccccd01010000000000000000000040a0000000000000";
inline constexpr std::string_view kThrowHits = "32ff";
inline constexpr std::string_view kNewGrabRow =
    "ffffffffffffffff{750}{750}02a202a2ffffffffffffffffffffffffffffffff000100030075";
// Grab rows that lead to other throws: plain F+P to 666, F+P with up held to the long throw that ends in her float (694
// and 708), and F+P after forward, forward to the throw with a follow-up from both sides (640).
struct GrabFix {
  uint8_t row;
  uint8_t column;
  uint16_t doa4;
  uint16_t dimensions;
};
inline constexpr std::array<GrabFix, 7> kGrabFixes = {{
    {0, 0, 170, 666}, {0, 1, 170, 666}, {3, 1, 644, 640}, {4, 0, 692, 694},
    {4, 1, 692, 694}, {4, 2, 706, 708}, {4, 3, 706, 708},
}};

// A move script, by animation id.
struct Script {
  uint32_t animation;
  std::string_view words;
};

// The scripts of her floats' animations, with the moves that play them. A script opens (39) and closes (3a) the time in
// which a command may take over from the move (+0x3F of the fighter = 2, sub_82513118). DOA4's floats have no such
// time: for the move type they have there, they open and close the one in which they catch attacks. These are the scripts of
// Dimensions in DOA4's codes. After the P string and 4KKKK the time is on the way down, not the whole float. The
// commands for 646 never work, in Dimensions either: its script has no such time.
inline constexpr std::array<Script, 23> kFloatScripts = {{
    {802,  // 594
     "001e00000314001a001f00030002000a00031002004200040001003d00390001005b005100020001005e001f0000003a"
     "00010064002c000a0000000fffff"},
    {804,  // 554
     "001e0000013a001a0002000a001f0003000310020042000400390001005200510001001f0000003a000a000000010059"
     "002c000fffff"},
    {808,  // 545
     "001e0000030500280002000a001f0003000310020042000400390001006100510001001f0000002c003a000a0000000f"
     "ffff"},
    {814,  // 540
     "001e0000006000290002000a001f00030003100200420004003900010072003a001f0000000100740051000100010078"
     "00510001002c000fffff"},
    {816,  // 598
     "001e000002ff00330002000a001f00030039000100400024000300510002002a00010001004c001f0000003a000a0000"
     "000100500051000100010052002c000fffff"},
    {820,  // 418, 561
     "001e000002e5000d0002000a004c000100010000004c0000000000000003100200420004001f00030001003c004c0002"
     "0000001e0001003f003900010061003a001f00000051000100240003000a000000010064002c000fffff"},
    {822,  // 638
     "001e000001aa00670002000a0003100200420004002800b4001f0003003900010076005100010001007f001f0000003a"
     "000100810051000100010085002c000fffff"},
    {824,  // 684
     "001e000001c000500002000a001f00030003100200420004002800b400390001006e005100010001007200510001001f"
     "0000003a00010078002c000fffff"},
    {827,  // 676
     "001e000001ae00510002000a001f00030003100200420004003900010068002800b40001006d00510001000a0000003a"
     "0001006e002c001f0000000fffff"},
    {828,  // 696
     "001e0000022000e70002000a001f000300031002004200040039000100ff0051000100010112001f0000003a00010114"
     "00510001000a0000000101180060002c00620083002cffff"},
    {829,  // 710
     "001e0000022400e70002000a001f000300031002004200040039000100ff0051000100010112001f0000003a00010113"
     "00510001000a0000000101180060002c00620083ffff"},
    {832,  // 428, 584
     "001e0000034000010002000a001f00030003100200420004000a00000001003100390001003e00010042005100020001"
     "004f0051000200010052002c003a000fffff"},
    {836,  // 457
     "001e000002b5001e0002000a0003100200420004002800b4001f0003003900010033001f0000003a0001003700510001"
     "002a000100010039002c000fffff"},
    {838,  // 460
     "001e000002b600150002000a0003100200420004002800b4001f000300390001002a001f0000003a0001003000510001"
     "002c000fffff"},
    {842,  // 466
     "001e0000030700640002000a0003100200420004001f0003000a0000000100960039000100bd00510001001f0000003a"
     "002c000fffff"},
    {844,  // 472
     "001e0000030800580002000a0003100200420004001f0003000a00000001006b0039000100b100510001001f0000003a"
     "002c000fffff"},
    {846,  // 495
     "001e000002b4001f0002000a001f00030003100200420004002800b4003900010047005100010001004f001f0000003a"
     "00010055002c000fffff"},
    {847,  // 498
     "001e000002b1001f0002000a001f00030003100200420004002800b4003900010047005100010001004f001f0000003a"
     "00010055002c000fffff"},
    {848,  // 503
     "001e0000030a00380002000a0003100200420004001f00030001006a00390001008200510001001f0000003a002c000f"
     "ffff"},
    {850,  // 508
     "001e0000030b00380002000a0003100200420004001f00030001006a00390001008200510001001f0000003a002c000f"
     "ffff"},
    {852,  // 488
     "001e00000309003d0002000a0003100200420004001f00030001006f00390001008e00510001003a000a000000010092"
     "001f0000002c000fffff"},
    {856,  // 479, 482
     "001e000002b7001e0002000a0003100200420004001f0003002800b40039000100640051000100010067001f0000003a"
     "002c000fffff"},
    {861,  // 642
     "001e000001b4004c0002000a0003100200420004001f0003002800b4003900010069001f000000510001003a002c000f"
     "ffff"},
}};

// Scripts of attacks and holds both games have, where Dimensions' plays differently. 0002 is the speed: 5 is half. It
// stands in for the longer start of Dimensions' own animations, so that the hit comes when the timing says.
inline constexpr std::array<Script, 15> kAttackScripts = {{
    {777,  // 484-486: three hits for DOA4's four
     "001e0000030900010002000a003b0002002500040022003e002d00360001000a009f00020001000e0003101d00420004"
     "00010010000300380001001200210006001a000100140005001b00010019000300380001001b004800210006001a0001"
     "001d0005001b00010023000300380001002f0048001f000300210002001a000100330005001b0001003c009f0000002c"
     "000fffff"},
    {778,  // 500-502: the first part does not hit
     "001e0000030a00010002000a0022003e002d0037003b000200250004004c0002000200030001000a00031014009f0002"
     "0001000c00030038000100120003003800010014004800210006001a000100160005001b00010018000300380001001a"
     "004800210006001a0001001c0005001b0001001d001f000300010028009f000000010037009f0000002c000fffff"},
    {622,  // 491, 493: slower start, as in their timing
     "001e0000026e0001000200050022003e002d0036003b00020025000400010003009f0002000100060003003800010009"
     "0002000a0001000b00210006001a0001000e00390001000f0005001b0001001a003a0001001c009f000000010023002a"
     "0001000100330051000100010034005f00620083ffff"},
    {688,  // 492: the same
     "001e000002b00001000200050022003e002d0036003b0002002500040010000100060003003800010007009f00020001"
     "00090002000a0001000b00210006001a0001000e00390001000f0005001b00010011003a0001001c009f000000010023"
     "002a00010010000100330051000100010034005f00620083ffff"},
    {109,  // 613: the same
     "0000006d000100020005000100030003102500420005000100040003003400010006001f0003002400010001000a0003"
     "00040001000c000c00010001000e0002000a00010011000c00000001001200210013001a000100150005001b00240002"
     "0001001e001f0000005100020024000300010021005100020001003e002a000100010041005f00620083ffff"},
    {378,  // 622: the same
     "0000017a000100020005004c0002000200040003100d00420005000100080002000a0001000e00210004000300620001"
     "001000050001001c002a000100450000000a00470002ffff"},
    {379,  // 621: the same
     "0000017b000100020005004c0002000200040003100d0042000500010002004c00020001000f000100060002000a0001"
     "00090051000100010013000a00000001001500510001004c00020000001e002100040001001700050001001e002a0001"
     "00450000000affff"},
    {179,  // 152, 153: the hold catches for two frames less
     "000000b300010002000a0021001a0003100d00420005004c000200020004000100150005002a000100450000000affff"},
    {180,  // 154, 155: the same
     "000000b400010002000a0021001b0003100d00420005004c000200020004000100150005002a000100450000000affff"},
    {325,  // 156, 157: the same
     "000000b500010002000a00100003100d004200050021001c004c000200020004000100150005002a000100450000000a"
     "ffff"},
    {264,  // 151: the same
     "0000010800010002000a003800010021001b0003100d00420005004c0002000200040001000a002a0001000100150005"
     "00450000000a00470002ffff"},
    {294,  // 150: the same
     "0000012600010002000a003800010021001b0003100d00420005004c0002000200040001000a002a0001000100150005"
     "00450000000a00470002ffff"},
    {79,  // 214
     "0000004f00010002000a0020000000031018004200050001000600030034001f00030001000c000c0001000100140009"
     "00010016000c0000000100230051000200090001002e00450000000a00470002ffff"},
    {767,  // 597: the way into the float of 598 is six frames shorter
     "001e000002ff00010002000a004c000200020003000c000100240002001f00030001000a000310020042000400010028"
     "000c000000010032002c000fffff"},
    {823,  // 639
     "001e000001aa00860002000a00380002002800b400620083ffff"},
}};

// Move scripts by animation id: F out of the float, then the dive (301, 303, 865, 866) and the back + P strike (637).
inline constexpr std::array<Script, 2> kScripts = {{
    {302,
     "0000025900010002000a001f0003002000000003105f004b0000002a0001000100020000026200010002000a004a000a"
     "004c00000008000000010009002000020001000b001f000000510001002b0001000e0051000100450000000affff"},
    {306,
     "0000025900010002000a001f0003002000000003105f004b0000003200b4002a0001000100020000026200010002000a"
     "004a000a004c00000008000000010009002000020001000b001f000000510001002b0001000e0051000100450000000a"
     "ffff"},
}};
inline constexpr std::array<Script, 5> kAnimationScripts = {{
    {301,
     "0000012d00010002000a00220036002d0061001f0003003400040003105f004b0000002a000100010002004a000a0001"
     "0005000300340001000a00210001001a0001001e0005001b002b00010027002800b400010052002c000fffff"},
    {303,
     "0000012d00010002000a002700b400220036002d0061001f0003003400040003105f004b0000002a0001003200b40001"
     "0002004a000a000100040002000a00010005000300340001000a00210001001a0001001e0005001b002b000100270028"
     "00b400010052002c000fffff"},
    {865,
     "001e0000012d00530002000a0003100200420004002800b4001f0003002c003900010074001f0000003a0001007e0051"
     "00010001007f000fffff"},
    {866,
     "001e0000012d00800002000a0038000200620083002800b4005900b40001008600510001ffff"},
    {637,
     "0000027d00010002000a004c0000000a000a00220060002d000a00100001000a00031027004200050051000100010010"
     "0003006200030034000100130010001f00030001001500210002001a000100180005001b0001002a001f000000510001"
     "00450000000a00470002ffff"},
}};

// The animations of the player's own Dimensions copy: the guest address of each one's table of 44 channels, 0 = none.
inline constexpr uint32_t kDiveAnimation = 301, kStrikeAnimation = 637, kAnimationField = 22;
struct Animations {
  uint32_t dive = 0;
  uint32_t strike = 0;
  bool Ready() const { return dive != 0 && strike != 0; }
};

// The file tools/alpha152_dimensions.py writes, big-endian: "A152DIM1", then for 301 and 637 in this order the id, the
// size of its block, the offset in the block of its table of 44 channel offsets, and the block, padded to 4 bytes.
// Channel offsets are from the block's start; kNoChannel = none.
inline constexpr std::string_view kFileMagic = "A152DIM1";
inline constexpr uint32_t kChannels = 44, kNoChannel = 0xFFFFFFFF;
inline constexpr size_t kMaxFileSize = 0x10000;

// Turns the file's channel offsets into addresses for a copy of it at `address`. False (and nothing useful in `file`)
// when it is not such a file.
inline bool Relocate(std::vector<uint8_t>& file, uint32_t address, Animations* out) {
  const auto word = [&](size_t at) {
    return (uint32_t(file[at]) << 24) | (uint32_t(file[at + 1]) << 16) | (uint32_t(file[at + 2]) << 8) | file[at + 3];
  };
  if (file.size() < kFileMagic.size() || file.size() > kMaxFileSize) return false;
  for (size_t i = 0; i < kFileMagic.size(); ++i) {
    if (file[i] != uint8_t(kFileMagic[i])) return false;
  }
  size_t at = kFileMagic.size();
  std::array<uint32_t, 2> tables{};
  for (size_t n = 0; n < tables.size(); ++n) {
    if (file.size() - at < 12) return false;
    const uint32_t id = word(at), size = word(at + 4), table = word(at + 8);
    at += 12;
    if (id != (n == 0 ? kDiveAnimation : kStrikeAnimation) || size > file.size() - at || size % 4 != 0) return false;
    if (table % 4 != 0 || size < 4 * kChannels || table > size - 4 * kChannels) return false;
    for (uint32_t c = 0; c < kChannels; ++c) {
      const uint32_t offset = word(at + table + 4 * c);
      if (offset != kNoChannel && offset >= size) return false;
      const uint32_t value = offset == kNoChannel ? 0 : address + uint32_t(at) + offset;
      for (uint32_t i = 0; i < 4; ++i) file[at + table + 4 * c + i] = uint8_t(value >> (24 - 8 * i));
    }
    tables[n] = address + uint32_t(at) + table;
    at += size;
  }
  if (at != file.size()) return false;
  *out = {tables[0], tables[1]};
  return true;
}

namespace detail {

constexpr int Hex(char c) {
  return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

// `{n}` becomes the new move's id, low byte first in programs and high byte first elsewhere. Empty when malformed.
inline std::vector<uint8_t> Bytes(std::string_view text, bool low_first) {
  std::vector<uint8_t> out;
  for (size_t i = 0; i < text.size();) {
    if (text[i] == '{') {
      uint32_t n = 0;
      for (++i; i < text.size() && text[i] != '}'; ++i) n = n * 10 + uint32_t(text[i] - '0');
      ++i;
      const uint16_t id = NewId(uint16_t(n));
      if (id == 0) return {};
      out.push_back(uint8_t(low_first ? id : id >> 8));
      out.push_back(uint8_t(low_first ? id >> 8 : id));
      continue;
    }
    if (i + 1 >= text.size() || Hex(text[i]) < 0 || Hex(text[i + 1]) < 0) return {};
    out.push_back(uint8_t(Hex(text[i]) * 16 + Hex(text[i + 1])));
    i += 2;
  }
  return out;
}

inline void AppendBe32(std::vector<uint8_t>& out, uint32_t v) {
  for (int shift = 24; shift >= 0; shift -= 8) out.push_back(uint8_t(v >> shift));
}

}  // namespace detail

struct Write {
  uint32_t address;
  std::vector<uint8_t> bytes;
};

// Everything for one slot: the buffer's contents and the writes that make the pack use them.
struct Plan {
  bool ok = false;
  std::vector<uint8_t> buffer;  // from the slot buffer's start
  uint32_t saved = 0;           // offset in the buffer where the replaced bytes are kept
  std::vector<Write> writes;
};

// `grab_rows`: the pack's own grab rows (kGrabRowCount rows). `animation_cells`: the slot's table of animations.
inline Plan Build(uint32_t slot, uint32_t pack, uint32_t buffer, const std::vector<uint8_t>& grab_rows,
                  uint32_t animation_cells, const Animations& animations) {
  Plan plan;
  std::vector<uint8_t>& out = plan.buffer;
  bool good = grab_rows.size() == kGrabRowSize * kGrabRowCount;
  const auto here = [&] { return buffer + uint32_t(out.size()); };
  const auto align = [&] {
    while (out.size() % 4 != 0) out.push_back(0);
  };
  const auto pointer = [&](uint32_t address, uint32_t value) {
    Write w{address, {}};
    detail::AppendBe32(w.bytes, value);
    plan.writes.push_back(std::move(w));
  };
  const auto add = [&](const std::vector<uint8_t>& bytes) {
    good = good && !bytes.empty();
    const uint32_t at = here();
    out.insert(out.end(), bytes.begin(), bytes.end());
    return at;
  };

  // A list's new programs first, then the list itself: addresses of the programs' last bytes, ended by a 0.
  const auto parse = [&](std::string_view text) {
    std::vector<uint32_t> entries;
    while (!text.empty()) {
      const size_t end = text.find(' ');
      const std::string_view word = text.substr(0, end);
      text = end == std::string_view::npos ? std::string_view{} : text.substr(end + 1);
      const std::vector<uint8_t> bytes = detail::Bytes(word, true);
      if (bytes.size() == 2 && word.size() == 4) {
        entries.push_back(pack + bytes[0] * 256u + bytes[1]);
      } else {
        entries.push_back(add(bytes) + uint32_t(bytes.size()) - 1);
      }
    }
    return entries;
  };
  const auto finish = [&](uint32_t index, const std::vector<uint32_t>& entries) {
    align();
    pointer(pack + kCommandCells + 4 * index, here());
    for (const uint32_t e : entries) detail::AppendBe32(out, e);
    detail::AppendBe32(out, 0);
  };
  for (const List& list : kLists) finish(list.index, parse(list.programs));
  finish(kEmptyList, {});

  std::vector<uint32_t> floats = parse(kList18);
  const auto out_of = [&](uint16_t source, uint16_t result, uint8_t button, bool facing) {
    // result; now in move `source`; window; button newly pressed; facing the opponent (0x23) or not (0x19)
    const std::vector<uint8_t> program = {uint8_t(result),
                                          uint8_t(result >> 8),
                                          0x22,
                                          uint8_t(source),
                                          uint8_t(source >> 8),
                                          0x14,
                                          uint8_t(source == 457 ? 0x64 : 0xFF),
                                          0x00,
                                          button,
                                          0x00,
                                          0x02,
                                          uint8_t(facing ? 0x23 : 0x19)};
    floats.push_back(add(program) + uint32_t(program.size()) - 1);
  };
  const auto ways_out = [&](uint8_t button, uint16_t ahead, uint16_t around) {
    for (const bool facing : {true, false}) {
      for (const uint16_t source : kFloatsFacing) out_of(source, facing ? ahead : around, button, facing);
    }
    for (const bool facing : {true, false}) {
      const uint16_t result = facing ? around : ahead;
      if (animations.Ready()) out_of(NewId(634), result, button, facing);
      for (const uint16_t source : kFloatsTurned) out_of(source, result, button, facing);
    }
  };
  if (animations.Ready()) ways_out(0x02, NewId(632), NewId(633));  // P: the dive
  ways_out(0x01, NewId(636), NewId(637));                          // F: down at once
  finish(kFloatList, floats);

  // Grab rows: the pack's, with kGrabFixes and a row added.
  align();
  pointer(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * kGrabRowsField, here());
  std::vector<uint8_t> rows = grab_rows;
  for (const GrabFix& f : kGrabFixes) {
    const uint32_t at = f.row * kGrabRowSize + 2 * f.column;
    if (!good || rows[at] * 256u + rows[at + 1] != f.doa4) {
      good = false;
      break;
    }
    rows[at] = uint8_t(f.dimensions >> 8);
    rows[at + 1] = uint8_t(f.dimensions);
  }
  const std::vector<uint8_t> new_row = detail::Bytes(kNewGrabRow, false);
  good = good && new_row.size() == kGrabRowSize;
  rows.insert(rows.end(), new_row.begin(), new_row.end());
  add(rows);

  align();
  const uint32_t hits = add(detail::Bytes(kThrowHits, false));
  Write record{pack + kThrowRecords + kThrowRow * kThrowRecordSize, detail::Bytes(kThrowRecord, false)};
  good = good && record.bytes.size() == kThrowRecordSize;
  for (uint32_t i = 0; good && i < 4; ++i) record.bytes[8 + i] = uint8_t(hits >> (24 - 8 * i));
  plan.writes.push_back(std::move(record));

  const auto script = [&](const Script& s) {
    align();
    pointer(pack + kScriptCells + 4 * s.animation, here());
    add(detail::Bytes(s.words, false));
  };
  const auto patch = [&](const Patch& p) {
    plan.writes.push_back({pack + p.offset, detail::Bytes(p.bytes, false)});
    good = good && !plan.writes.back().bytes.empty();
  };
  for (const Script& s : kFloatScripts) script(s);
  for (const Script& s : kAttackScripts) script(s);
  for (const Script& s : kScripts) script(s);
  for (const Patch& p : kPatches) patch(p);
  patch(kVictimTiming);
  for (const Fix& f : kFixes) patch({f.offset, f.dimensions});
  if (animations.Ready()) {
    for (const Script& s : kAnimationScripts) script(s);
    for (const Patch& p : kAnimationPatches) patch(p);
    patch(kDiveAttackRow);
    good = good && animation_cells != 0;
    pointer(animation_cells + 4 * kDiveAnimation, animations.dive);
    pointer(animation_cells + 4 * kStrikeAnimation, animations.strike);
  }

  align();
  plan.saved = uint32_t(out.size());
  uint32_t saved_size = 0;
  for (const Write& w : plan.writes) saved_size += uint32_t(w.bytes.size());
  plan.ok = good && plan.saved + saved_size <= kSlotBufferSize;
  return plan;
}

enum class Result : uint8_t { kNothing, kAdded, kRemoved, kFailed };

inline bool Has(const GuestBytes& g, uint32_t pack, uint32_t buffer) {
  const uint32_t list = g.ReadBe32(pack + kCommandCells + 4 * kFloatList);
  return list >= buffer && list < buffer + kSlotBufferSize;
}

// Gives the pack of `slot` the attacks when it has the Dimensions balance, and takes them away when it has not.
// `buffers`: kBufferSize bytes of guest memory, 4-aligned; 0 = none. `animations` must stay the same for the
// life of the buffers: what is taken away is worked out from it again.
inline Result StepSlot(const GuestBytes& g, uint32_t slot, uint32_t buffers, const Animations& animations = {}) {
  if (buffers == 0) return Result::kNothing;
  const ab::Pack state = ab::Classify(g, slot);
  if (state != ab::Pack::kDoa4 && state != ab::Pack::kDimensions) return Result::kNothing;
  const uint32_t pack = g.ReadBe32(ab::kPackBuffers + slot * ab::kPackBuffersStride);
  const uint32_t buffer = buffers + slot * kSlotBufferSize;
  const bool has = Has(g, pack, buffer), want = state == ab::Pack::kDimensions;
  if (has == want) return Result::kNothing;

  // While the pack has the attacks its first kGrabRowCount grab rows are ours: kGrabFixes tells them from the pack's.
  const uint32_t grabs = g.ReadBe32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * kGrabRowsField);
  std::vector<uint8_t> rows(kGrabRowSize * kGrabRowCount);
  for (uint32_t i = 0; i < rows.size(); ++i) rows[i] = g.Read(grabs + i);
  if (has) {
    for (const GrabFix& f : kGrabFixes) {
      rows[f.row * kGrabRowSize + 2 * f.column] = uint8_t(f.doa4 >> 8);
      rows[f.row * kGrabRowSize + 2 * f.column + 1] = uint8_t(f.doa4);
    }
  }
  const uint32_t cells = g.ReadBe32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * kAnimationField);
  const Plan plan = Build(slot, pack, buffer, rows, cells, animations);
  if (!plan.ok) return Result::kFailed;

  if (want) {
    for (const Fix& f : kFixes) {
      const std::vector<uint8_t> old = detail::Bytes(f.doa4, false);
      for (uint32_t i = 0; i < old.size(); ++i) {
        if (g.Read(pack + f.offset + i) != old[i]) return Result::kFailed;
      }
    }
  }

  uint32_t saved = buffer + plan.saved;
  if (want) {
    for (uint32_t i = 0; i < plan.buffer.size(); ++i) g.Write(buffer + i, plan.buffer[i]);
    for (const Write& w : plan.writes) {
      for (uint32_t i = 0; i < w.bytes.size(); ++i) g.Write(saved++, g.Read(w.address + i));
    }
    for (const Write& w : plan.writes) {
      for (uint32_t i = 0; i < w.bytes.size(); ++i) g.Write(w.address + i, w.bytes[i]);
    }
    return Result::kAdded;
  }
  for (const Write& w : plan.writes) {
    for (uint32_t i = 0; i < w.bytes.size(); ++i) g.Write(w.address + i, g.Read(saved++));
  }
  return Result::kRemoved;
}

}  // namespace doa4::alpha_attacks
