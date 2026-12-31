// Phase 4's test moves on Kasumi (Extras tab, cvar doa4_phase4_test, off by default): the file and the links.
//
// The moves are in a file made on the player's own PC from their own DOA4 and DOA6 Last Round, phase4/kasumi_test.p4t
// in the user data folder. Without it nothing here does anything. The file holds a larger copy of Kasumi's fighter
// pack (anm.afs entry 6): everything DOA4 has at its old place, the new moves behind it. It also holds the new
// animations and a small table, the links.
//
// The packs. Every load slot (0-3) has 33 pointers into the pack the game loaded for it (0x830AD870). Install() puts
// one copy of the new pack a slot in memory of our own; the game's sub_823FB900 turns its offsets into addresses the
// first time a slot needs it. StepSide() runs before each step of the two fighters and points a Kasumi's slot at that
// copy or back at the game's. Pointer 22, the animation table, always stays the game's: the new animations go into
// entries of it that no move uses (empty, or sharing one dummy animation with many others). No state is kept about what
// a slot holds: its pointers say it, so a slot the game loads again is simply DOA4's again.
//
// The links. "In move A, the player has asked for move B" is the game's own string: a command of the pack puts B in
// the fighter's next-move field. Step() decides when a link's B starts: from its frame on, and mostly only after
// the strike hit (the byte the game itself asks for moves that follow only on a hit, 0 when it was guarded). A link
// may also accept a guarded strike: Guarded() reads that from the opponent. Until then the game leaves a waiting
// move alone. When A ends without the contact its link needs, B is dropped. A kick of two hits is two moves, and
// the game forgets a waiting move when the second starts: a link with `carry` never starts B from A but hands it on
// to that second move (Hold() and Release() around the game's step). Her teleports are ordinary moves: the travel
// is in the animation, as in DOA4's own, so the game keeps her inside the stage.
//
// Header-only and free of the SDK, for tests/host/phase4_test_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "doa4_guest.h"

namespace doa4::phase4_test {

inline constexpr uint32_t kFields = 33;       // header fields of a fighter pack
inline constexpr uint32_t kAnimField = 22;    // the slot's animation table; not from the pack (sub_823FE150)
inline constexpr uint32_t kMoveSize = 10;
inline constexpr uint32_t kSlots = 4;
inline constexpr uint32_t kSides = 2;
inline constexpr uint32_t kAnimChannels = 44;
inline constexpr uint32_t kAnimTableSize = 1024;
inline constexpr uint32_t kRowSize = 12;  // an animation row, a link row
inline constexpr uint32_t kFileHeaderSize = 0xC0;
inline constexpr uint32_t kMaxFileSize = 8u << 20;
inline constexpr uint16_t kNone = 0xFFFF;

inline constexpr uint32_t kPackPointers = 0x830AD870, kPackPointersStride = 132;
inline constexpr uint32_t kPackBuffers = 0x83035D5C, kPackBuffersStride = 56;  // be32: where a slot's pack is loaded
inline constexpr uint32_t kFighters = 0x83033B40, kFighterStride = 156;
inline constexpr uint32_t kCharacterOffset = 0x01;  // u8
inline constexpr uint32_t kActiveOffset = 0x20;     // u8
inline constexpr uint32_t kMoveOffset = 0x32;       // be16: the move she is in
inline constexpr uint32_t kNextMoveOffset = 0x34;   // be16: the move asked for, 0xFFFF = none
inline constexpr uint32_t kBorrowedOffset = 0x36;   // u8: 1 = the move is from the opponent's pack
inline constexpr uint32_t kStateOffset = 0x37;      // u8: 0 = neutral
inline constexpr uint32_t kPhaseOffset = 0x3F;      // u8: 1 = the move has ended, 2 = the next move may start
inline constexpr uint32_t kSlotOffset = 0x98;       // u8
inline constexpr uint32_t kSideBlocks = 0x83101918, kSideBlockStride = 592;
inline constexpr uint32_t kElapsedOffset = 0x1E;    // be16: frames into the move
inline constexpr uint32_t kStrikeHitOffset = 0x37;  // u8: 1 = her strike hit and was not guarded
inline constexpr uint32_t kStruckByOffset = 0x46;   // be16: the opponent's move that last touched this side
inline constexpr uint32_t kReactionOffset = 0x5D;   // u8: how it met it
inline constexpr uint8_t kStateGuard = 7;           // in kStateOffset
inline constexpr uint8_t kReactionGuard = 2, kReactionCrouchGuard = 7;  // in kReactionOffset

// What a link waits for before its move may start. In the file one byte; a loader from before kHitOrGuard takes it for
// kHit.
enum class Needs : uint8_t { kNothing = 0, kHit = 1, kHitOrGuard = 2 };

struct Anim {
  uint16_t id;
  uint16_t dummy;  // an id whose entry this one shares while it is free, 0 = its entry is empty
  uint32_t offset, size;
};

struct Link {
  uint16_t from, to, earliest, latest;
  Needs needs;
  uint16_t carry;  // the second move of A's kick, 0 = an ordinary link
};

struct File {
  std::vector<uint8_t> bytes;
  std::array<uint32_t, kFields> game_header{};  // DOA4's own pack
  std::array<uint32_t, kFields> header{};       // the larger one
  uint32_t pack = 0, pack_size = 0;
  uint32_t first_new_move = 0;
  std::vector<Anim> anims;
  std::vector<Link> links;
};

inline uint32_t Be16At(std::span<const uint8_t> b, size_t o) { return (uint32_t(b[o]) << 8) | b[o + 1]; }
inline uint32_t Be32At(std::span<const uint8_t> b, size_t o) { return (Be16At(b, o) << 16) | Be16At(b, o + 2); }

inline uint32_t Crc32(std::span<const uint8_t> bytes) {
  uint32_t crc = 0xFFFFFFFFu;
  for (const uint8_t b : bytes) {
    crc ^= b;
    for (int i = 0; i < 8; ++i) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}

// Reads a kasumi_test.p4t (every value big-endian). Returns what is wrong with it, empty when it is good.
inline std::string Parse(std::vector<uint8_t> bytes, File& out) {
  File f;
  f.bytes = std::move(bytes);
  const std::span<const uint8_t> b(f.bytes);
  const uint32_t size = uint32_t(b.size());
  if (b.size() < kFileHeaderSize || b.size() > kMaxFileSize) return "wrong size";
  if (b[0] != 'P' || b[1] != '4' || b[2] != 'T' || b[3] != '1') return "not a Phase 4 test file";
  if (Be32At(b, 0x0C) != 1) return "made for another version";
  if (Be32At(b, 0x04) != size) return "incomplete";
  if (Be32At(b, 0x08) != Crc32(b.subspan(0x10))) return "damaged";
  const auto inside = [size](uint32_t offset, uint64_t length) {
    return offset >= kFileHeaderSize && offset % 4 == 0 && offset + length <= size;
  };

  const uint32_t game_size = Be32At(b, 0x94);
  f.pack = Be32At(b, 0x9C);
  f.pack_size = Be32At(b, 0xA0);
  if (f.pack_size < kFields * 4 || !inside(f.pack, f.pack_size)) return "bad pack";
  for (uint32_t i = 0; i < kFields; ++i) {
    f.game_header[i] = Be32At(b, 0x10 + 4 * i);
    f.header[i] = Be32At(b, f.pack + 4 * i);
    if (f.game_header[i] >= game_size || f.header[i] >= f.pack_size) return "bad pack header";
    if (i != kAnimField && (f.game_header[i] == 0) != (f.header[i] == 0)) return "pack headers do not match";
  }
  // doa4_move_guard.h measures the move table up to field 2.
  if (f.header[0] < kFields * 4 || f.header[2] <= f.header[0]) return "bad move table";
  const uint32_t moves = (f.header[2] - f.header[0]) / kMoveSize;
  f.first_new_move = Be32At(b, 0xB4);
  if (f.first_new_move == 0 || f.first_new_move >= moves) return "no new moves";

  const uint32_t anim_count = Be32At(b, 0xA4), anims = Be32At(b, 0xA8);
  if (anim_count > kAnimTableSize || !inside(anims, uint64_t(anim_count) * kRowSize)) return "bad animation list";
  for (uint32_t i = 0; i < anim_count; ++i) {
    const uint32_t o = anims + kRowSize * i;
    const Anim a{uint16_t(Be16At(b, o)), uint16_t(Be16At(b, o + 2)), Be32At(b, o + 4), Be32At(b, o + 8)};
    if (a.id == 0 || a.id >= kAnimTableSize || a.dummy >= kAnimTableSize || a.size < kAnimChannels * 4 ||
        !inside(a.offset, a.size)) {
      return "bad animation";
    }
    for (const Anim& other : f.anims) {
      if (other.id == a.id) return "two animations with one number";
    }
    for (uint32_t c = 0; c < kAnimChannels; ++c) {
      const uint32_t channel = Be32At(b, a.offset + 4 * c);
      if (channel < kAnimChannels * 4 || channel >= a.size || channel % 4 != 0) return "bad animation channel";
    }
    f.anims.push_back(a);
  }

  for (const Anim& a : f.anims) {
    for (const Anim& other : f.anims) {
      if (a.dummy == other.id) return "an animation's dummy is a new animation";
    }
  }

  const uint32_t link_count = Be32At(b, 0xAC), links = Be32At(b, 0xB0);
  if (link_count == 0 || link_count > 1024 || !inside(links, uint64_t(link_count) * kRowSize)) return "bad link list";
  for (uint32_t i = 0; i < link_count; ++i) {
    const uint32_t o = links + kRowSize * i;
    if (b[o + 8] > uint8_t(Needs::kHitOrGuard)) return "bad link";
    const Link l{uint16_t(Be16At(b, o)),     uint16_t(Be16At(b, o + 2)), uint16_t(Be16At(b, o + 4)),
                 uint16_t(Be16At(b, o + 6)), Needs(b[o + 8]),          uint16_t(Be16At(b, o + 10))};
    if (l.from == 0 || l.to == 0 || l.from >= moves || l.to >= moves || l.carry >= moves || l.earliest > l.latest) {
      return "bad link";
    }
    f.links.push_back(l);
  }
  out = std::move(f);
  return {};
}

// What the test asks of the game while a fight runs.
struct Calls {
  std::function<void(uint32_t pack)> rebase;                               // sub_823FB900
  std::function<void(uint32_t side, uint32_t move, uint32_t flag)> start;  // sub_82504020
};

// A waiting move that Hold() has taken out of a fighter's next-move field for one step of the game.
struct Held {
  uint16_t from = 0, carry = 0, next = kNone;
};

enum class Pack : uint8_t { kOther, kGame, kTest };
enum class Result : uint8_t { kNothing, kToTest, kToGame, kAnimationInUse };

class Test {
 public:
  static uint32_t BlockSize(const File& f) {
    uint32_t size = kSlots * Align(f.pack_size);
    for (const Anim& a : f.anims) size += Align(a.size);
    return size;
  }

  // Copies the file into `block` (BlockSize() bytes of guest memory).
  void Install(const GuestBytes& g, uint32_t block, File file) {
    file_ = std::move(file);
    const auto copy = [&](uint32_t to, uint32_t from, uint32_t size) {
      for (uint32_t i = 0; i < size; ++i) g.Write(to + i, file_.bytes[from + i]);
    };
    uint32_t at = block;
    for (uint32_t s = 0; s < kSlots; ++s) {
      packs_[s] = at;
      rebased_[s] = false;
      copy(at, file_.pack, file_.pack_size);
      at += Align(file_.pack_size);
    }
    anims_.clear();
    for (const Anim& a : file_.anims) {
      copy(at, a.offset, a.size);
      for (uint32_t c = 0; c < kAnimChannels; ++c) {
        WriteBe32(g, at + 4 * c, at + Be32At(file_.bytes, a.offset + 4 * c));
      }
      anims_.push_back(at);
      at += Align(a.size);
    }
    ready_ = true;
  }

  bool ready() const { return ready_; }

  // Which pack a slot points at. kOther: another fighter's, or not one we know.
  Pack Classify(const GuestBytes& g, uint32_t slot) const {
    if (!ready_ || slot >= kSlots) return Pack::kOther;
    if (Points(g, slot, packs_[slot], file_.header)) return Pack::kTest;
    const uint32_t loaded = g.ReadBe32(kPackBuffers + slot * kPackBuffersStride);
    return loaded != 0 && Points(g, slot, loaded, file_.game_header) ? Pack::kGame : Pack::kOther;
  }

  // Before each step of the fighters. `now`: give DOA4's moves back even in the middle of a move.
  Result StepSide(const GuestBytes& g, const Calls& calls, uint32_t side, bool on, bool now) {
    const uint32_t fighter = kFighters + side * kFighterStride;
    if (!ready_ || g.Read(fighter + kActiveOffset) == 0) return Result::kNothing;
    const uint32_t slot = g.Read(fighter + kSlotOffset);
    const Pack pack = Classify(g, slot);
    if (pack == Pack::kOther) return Result::kNothing;
    if (!on) {
      if (pack == Pack::kGame || !(now || BothNeutral(g))) return Result::kNothing;
      Point(g, slot, g.ReadBe32(kPackBuffers + slot * kPackBuffersStride), file_.game_header);
      if (!now) RestartIdle(g, calls, side);
      return Result::kToGame;
    }
    if (!PutAnimations(g, slot)) {
      if (pack == Pack::kTest) {
        Point(g, slot, g.ReadBe32(kPackBuffers + slot * kPackBuffersStride), file_.game_header);
      }
      return Result::kAnimationInUse;
    }
    if (pack == Pack::kTest) return Result::kNothing;
    if (!rebased_[slot]) {
      calls.rebase(packs_[slot]);
      rebased_[slot] = true;
    }
    Point(g, slot, packs_[slot], file_.header);
    RestartIdle(g, calls, side);
    return Result::kToTest;
  }

  // In the step of fighter `side`. True: a link's move has started, and the game's own step is left out this frame.
  bool Step(const GuestBytes& g, const Calls& calls, uint32_t side) const {
    if (!ready_ || side >= kSides) return false;
    const uint32_t fighter = kFighters + side * kFighterStride;
    const Link* link = Waiting(g, fighter);
    if (link == nullptr || link->carry != 0) return false;

    const uint8_t phase = g.Read(fighter + kPhaseOffset);
    const bool ending = phase == 1 || phase == 2;
    const uint32_t block = kSideBlocks + side * kSideBlockStride;
    const uint32_t elapsed = ReadBe16(g, block + kElapsedOffset);
    const bool met = link->needs == Needs::kNothing || g.Read(block + kStrikeHitOffset) == 1 ||
                     (link->needs == Needs::kHitOrGuard && Guarded(g, side));
    if (elapsed > link->latest || (ending && !met)) {
      Drop(g, fighter);
      return false;
    }
    if (!met || (elapsed < link->earliest && !ending)) return false;

    calls.start(side, link->to, phase == 2 ? 3 : 0);  // the flag the game's own steps give in each case
    return true;
  }

  // Before the game's step of fighter `side`: takes out a waiting move that a carry link keeps from starting here.
  Held Hold(const GuestBytes& g, uint32_t side) const {
    if (!ready_ || side >= kSides) return {};
    const uint32_t fighter = kFighters + side * kFighterStride;
    const Link* link = Waiting(g, fighter);
    if (link == nullptr || link->carry == 0) return {};
    Drop(g, fighter);
    return {link->from, link->carry, link->to};
  }

  // After it: puts the move back when she is still in the kick, in its first move or by now in its second.
  void Release(const GuestBytes& g, uint32_t side, const Held& held) const {
    if (held.next == kNone) return;
    const uint32_t fighter = kFighters + side * kFighterStride;
    const uint32_t move = ReadBe16(g, fighter + kMoveOffset);
    if ((move != held.from && move != held.carry) || g.Read(fighter + kBorrowedOffset) != 0) return;
    if (ReadBe16(g, fighter + kNextMoveOffset) != kNone) return;
    g.Write(fighter + kNextMoveOffset, uint8_t(held.next >> 8));
    g.Write(fighter + kNextMoveOffset + 1, uint8_t(held.next));
  }

 private:
  static constexpr uint32_t Align(uint32_t size) { return (size + 15u) & ~15u; }

  static uint32_t ReadBe16(const GuestBytes& g, uint32_t a) { return (uint32_t(g.Read(a)) << 8) | g.Read(a + 1); }

  static void WriteBe32(const GuestBytes& g, uint32_t a, uint32_t v) {
    if (g.write_be32) {
      g.write_be32(a, v);
      return;
    }
    for (uint32_t i = 0; i < 4; ++i) g.Write(a + i, uint8_t(v >> (24 - 8 * i)));
  }

  // Whether the opponent is guarding the strike of the move fighter `side` is in. The game keeps the last contact in the
  // block of the one who was touched and does not clear it, so the move and the opponent's state are asked too.
  static bool Guarded(const GuestBytes& g, uint32_t side) {
    const uint32_t opponent = side ^ 1u;
    if (g.Read(kFighters + opponent * kFighterStride + kStateOffset) != kStateGuard) return false;
    const uint32_t block = kSideBlocks + opponent * kSideBlockStride;
    const uint8_t reaction = g.Read(block + kReactionOffset);
    return (reaction == kReactionGuard || reaction == kReactionCrouchGuard) &&
           ReadBe16(g, block + kStruckByOffset) == ReadBe16(g, kFighters + side * kFighterStride + kMoveOffset);
  }

  static void Drop(const GuestBytes& g, uint32_t fighter) {
    g.Write(fighter + kNextMoveOffset, 0xFF);
    g.Write(fighter + kNextMoveOffset + 1, 0xFF);
  }

  // The two packs may stand differently, and an idle that already plays goes on until she moves: starts it again.
  static void RestartIdle(const GuestBytes& g, const Calls& calls, uint32_t side) {
    const uint32_t fighter = kFighters + side * kFighterStride;
    if (g.Read(fighter + kStateOffset) == 0 && g.Read(fighter + kBorrowedOffset) == 0 &&
        ReadBe16(g, fighter + kMoveOffset) == 0) {
      calls.start(side, 0, 0);
    }
  }

  static bool BothNeutral(const GuestBytes& g) {
    for (uint32_t s = 0; s < kSides; ++s) {
      if (g.Read(kFighters + s * kFighterStride + kStateOffset) != 0) return false;
    }
    return true;
  }

  // sub_823FE150 adds the pack's start to every field, the empty ones too.
  static bool Points(const GuestBytes& g, uint32_t slot, uint32_t pack, const std::array<uint32_t, kFields>& header) {
    for (uint32_t i = 0; i < kFields; ++i) {
      if (i == kAnimField) continue;
      if (g.ReadBe32(kPackPointers + slot * kPackPointersStride + 4 * i) != pack + header[i]) return false;
    }
    return true;
  }

  static void Point(const GuestBytes& g, uint32_t slot, uint32_t pack, const std::array<uint32_t, kFields>& header) {
    for (uint32_t i = 0; i < kFields; ++i) {
      if (i != kAnimField) WriteBe32(g, kPackPointers + slot * kPackPointersStride + 4 * i, pack + header[i]);
    }
  }

  // Puts the new animations into the slot's table. Writes nothing when one of the entries holds another animation.
  bool PutAnimations(const GuestBytes& g, uint32_t slot) const {
    const uint32_t table = g.ReadBe32(kPackPointers + slot * kPackPointersStride + 4 * kAnimField);
    if (table == 0) return false;
    bool missing = false;
    for (size_t i = 0; i < anims_.size(); ++i) {
      const uint32_t entry = g.ReadBe32(table + 4u * file_.anims[i].id);
      if (entry == anims_[i]) continue;
      const uint32_t dummy = file_.anims[i].dummy;
      if (entry != (dummy == 0 ? 0 : g.ReadBe32(table + 4 * dummy))) return false;
      missing = true;
    }
    if (!missing) return true;
    for (size_t i = 0; i < anims_.size(); ++i) WriteBe32(g, table + 4u * file_.anims[i].id, anims_[i]);
    return true;
  }

  // The link of the move a fighter is in and the move that waits, if there is one.
  const Link* Waiting(const GuestBytes& g, uint32_t fighter) const {
    const uint32_t next = ReadBe16(g, fighter + kNextMoveOffset);
    if (next == kNone || g.Read(fighter + kBorrowedOffset) != 0) return nullptr;
    if (Classify(g, g.Read(fighter + kSlotOffset)) != Pack::kTest) return nullptr;
    return Find(ReadBe16(g, fighter + kMoveOffset), next);
  }

  const Link* Find(uint32_t from, uint32_t to) const {
    for (const Link& l : file_.links) {
      if (l.from == from && l.to == to) return &l;
    }
    return nullptr;
  }

  File file_;
  bool ready_ = false;
  std::array<uint32_t, kSlots> packs_{};
  std::array<bool, kSlots> rebased_{};
  std::vector<uint32_t> anims_;
};

// The process's one instance: filled at start (dead_or_alive_4_app.h), used by doa4_phase4_test_hooks.cpp.
Test& Global();

}  // namespace doa4::phase4_test
