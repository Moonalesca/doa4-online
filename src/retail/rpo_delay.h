// F1: manual input delay in DOA ONLINE rooms (real online M1, F1 plan Task 1): the rules, with no SDK and no game
// memory access. The hooks that read and write the game's words (Task 2) and the Esc menu's Online tab (Task 3) call
// these functions; the host test tests/host/rpo_delay_host_test.cpp pins every one of them.
//
// The rule (F1 design revision 2, D6; widened by the release design's item 7, the delay rule, which replaces D6's "Auto
// stays exactly the game's" and D1's "other players' settings do nothing"). A = RoomAutoDelay (np_rules.h) of the lead's
// largest ping to the other fighters, 2-8:
//   - a DOA ONLINE room host whose setting is Manual N makes every match it fights play at delay N on both PCs (F1);
//   - the room host fighting on Auto: A, whatever the others have set;
//   - the room host watching, every fighter on Manual and every one of those numbers below A: the highest of them;
//   - else A; and when A is unknown (no ping to some fighter yet), the game's own max, as before.
// The host's N travels as a marker, MARK(N) = kMarkTag | N, in the game's own ready-message wish, so a marked value is
// never a delay the game itself would wish for (the game's wishes are 0-10) and the lead can tell it from one. A fighter
// that is not the room host and is on Manual sends its number the same way in a second marker, FighterMark (kFighterTag),
// which also carries the wish it replaced, so the lead can give the game that wish back when A is unknown. Only the lead
// decides; the game's own start message carries its number to everyone.
//
// The game's code this rests on (recon facts, F1 plan; <file>:<line> are lines of the generated recomp sources):
// 1. MARK travels whole: sub_82430730 reads the wish with lwz 14616 and stores both halves at message +22/+24
//    (11:21009-21018); the receiver sub_824308A0 does lwz 22 then stw into +14584+4*(i-1) (11:21191-21194).
// 2. The ready message is re-sent: sub_82430730 is called before each loop and polled once per frame in it (9:3420,
//    9:3435-3472; 20:22151, 20:22166-22202); it sends when the countdown +14596 is 0, then sets it to 60
//    (11:21038-21041, 21093-21097); each send re-reads +14616 (sub_8244AF20, 11:21031-21037). Non-leads stop once
//    netmatch+0 != 0 (11:20976-20981); the lead (index 0) never sends (11:21044-21073); it returns 1 at once, with no
//    send, when (0x830C1B70 & 0x80000001) != 0 (11:20914-20927) or this copy is not in the netmatch+24 list
//    (11:20972-20975).
// 3. The lead's max: sub_824302F8 with r4 == 0 reads (netmatch+4) - 1 words from +14584 ascending (11:20347-20376),
//    starts from +14616 (11:20349), compares unsigned (cmplw) with no clamp, and stores +14612 (11:20378). With
//    r4 != 0 it is the joiner's start-message handler (11:19597-19611; it sets +14612 from the message,
//    11:20663-20685). r4 is tested first (11:20323-20328); the mode bit 0x830C1B70 & 0x80000001 (11:20329-20338) skips
//    only the lead path. Nothing between entry and the max writes +14616 or the words (11:20329-20348). The max runs
//    after the ready loop exits (9:3588-3608; 20:22204-22225), once per start: three times per match (character
//    select, stage select, fight; f1_judge.py:8), the words cleared between them; the LAST run's number is the match's
//    delay, and each run's number travels in its own start message.
// 4. +14616 carries over: written only by the reset sub_8242F060 (11:17838) and the wish sub_824B11E8 (15:54305); the
//    match-end clearers zero +14580..+14596 but not +14616 (11:19131-19137, 19854-19860, 19911-19917, 50340-50346).
// 5. Readers: +14616 is read only by sub_82430730 and sub_824302F8; the words only by sub_824302F8 (the max) and
//    sub_82430730 (a zero test on the lead).
//
// How the hooks use these rules (F1 plan deviations V2, V3):
// - V2: a copy on Manual (the room host's MARK, a fighter's FighterMark) writes ReadyWish's value into +14616 at the
//   entry of EVERY sub_82430730 call (fact 2: each re-send re-reads it), and after the call puts the saved value back
//   with RestoreAfter, which keeps a newer value written during the call.
// - V3: the lead hook acts only when r4 == 0 and the mode bit is clear (fact 3; ModeBitLine otherwise). PlanLead picks
//   N from its own setting, its own wish, the WordCount((netmatch+4)) words and A (the decision order is PlanLead's).
//   The hook writes N into its own wish and those words, or for kGame each marker's decoded wish, and after the call
//   restores its own wish with RestoreAfter (fact 4: +14616 carries into the next match, where a leftover N would
//   change Auto). The words keep what was written until the game clears them (between the starts of a match, and at
//   its end); their only later reader is the lead's zero test (fact 5).
//
// Threads: the hooks run on guest threads; NoteMatchDelay is written on a guest thread and LastMatchDelay read on the
// UI thread (one atomic). Everything else is a pure function. Portable: standard library only.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>

namespace doa4::rpo::delay {

// Offsets from netmatch (rp::hash::kNetmatch = 0x830C1CB0).
inline constexpr uint32_t kWishAt = 14616;   // this copy's wish (fact 1, 3)
inline constexpr uint32_t kWordsAt = 14584;  // the other participants' wishes, one word each (fact 1, 3)
inline constexpr uint32_t kDelayAt = 14612;  // the match delay the max stores (fact 3)
inline constexpr uint32_t kCountAt = 4;      // the participant count (fact 3)
// The mode word and bit that make the lead skip the max (fact 2, 3).
inline constexpr uint32_t kModeWord = 0x830C1B70;
inline constexpr uint32_t kModeMask = 0x80000001;
// The marker: "F1" in the high half, N in the low half.
inline constexpr uint32_t kMarkTag = 0x46310000;
inline constexpr uint32_t kMarkTagMask = 0xFFFF0000;
// The Manual range, 1-8: with send-before-wait in sub_8242F6E0 (DOA ONLINE) and early-send in GekkoNet (DOA4 Online),
// delay 1 gives ~(2 * 16.67 - W_sim) ~= 28 ms one-way budget (full 60 fps on low-ping fiber/LAN links).
inline constexpr int kMinFrames = 1;
inline constexpr int kMaxFrames = 8;
inline constexpr uint32_t kMaxWords = 3;

// The lowest low half a marker can carry: F1 builds before Task 5c marked 1-8, and every F1 build of that time shared the
// build id "m1-dev", so a room host on such a build could still send kMarkTag | 1 (ruling R5c-5). Historical since match
// wait (MW plan Task 6): the default and test builds' id is now "m1-dev5" (rpo_config.h kBuildId), a release build
// (DOA4_RPO_RELEASE) carries kBuildId = DOA4_NETPLAY_VERSION; the value 1 is still read as before.
inline constexpr int kMarkLowest = 1;

// kMarkTag | frames. Precondition: frames in 2-8 (the callers pass ManualFrames' value).
uint32_t Mark(int frames);
// A marker is the tag in the high half and 1-8 (kMarkLowest-kMaxFrames) in the low half: N clamped to 2-8, so a received
// 1 plays as 2 (left alone it would be no marker, the lead would write nothing and the game's unclamped max would play
// the whole marker value). Anything else: no value (low half 0 or 9 and up, another tag, no tag).
std::optional<int> Unmark(uint32_t value);

// The delay rule's fighter marker (release design item 7, DV2): "F2" in the high half, the wish it replaced in bits
// 8-15 (1..kGameWishMax), the frames in bits 0-7 (kMinFrames..kMaxFrames). Sent only by a copy that is not the room host
// and is on Manual. Like MARK, never a wish the game itself makes, never 0, and never an F1 marker.
inline constexpr uint32_t kFighterTag = 0x46320000;
inline constexpr uint32_t kGameWishMax = 10;  // the game's highest wish (rpo_match.h kReadyWishMax, asserted equal there)

// kFighterTag | clamp(wish, 1, kGameWishMax) << 8 | frames. Precondition: frames in 2-8 (ManualFrames' value). A wish
// of 0 is clamped to 1 here, but ReadyWish never sends one (0 reads "not ready").
inline constexpr uint32_t FighterMark(int frames, uint32_t wish) {
  const uint32_t w = wish < 1 ? 1 : (wish > kGameWishMax ? kGameWishMax : wish);
  return kFighterTag | (w << 8) | static_cast<uint32_t>(frames);
}
struct FighterMarked {
  int frames;
  uint32_t wish;
  bool operator==(const FighterMarked&) const = default;
};
// A legal fighter marker: kFighterTag in the high half, frames 2-8 and wish 1-10. Anything else: no value (another or
// no tag, either field out of range).
inline constexpr std::optional<FighterMarked> UnmarkFighter(uint32_t value) {
  if ((value & kMarkTagMask) != kFighterTag) return std::nullopt;
  const uint32_t wish = (value >> 8) & 0xFFu;
  const uint32_t frames = value & 0xFFu;
  if (frames < static_cast<uint32_t>(kMinFrames) || frames > static_cast<uint32_t>(kMaxFrames)) return std::nullopt;
  if (wish < 1 || wish > kGameWishMax) return std::nullopt;
  return FighterMarked{static_cast<int>(frames), wish};
}
// kFighterTag in the high half, legal or not.
inline constexpr bool IsFighterTagged(uint32_t value) { return (value & kMarkTagMask) == kFighterTag; }
// The wish the game's max should see for a value: a legal fighter marker's wish; a fighter-tagged value that is not
// legal, kGameWishMax (the game's own highest wish, never the huge marker); anything else, an F1 marker included,
// unchanged.
inline constexpr uint32_t DecodeWord(uint32_t value) {
  if (const std::optional<FighterMarked> f = UnmarkFighter(value)) return f->wish;
  if (IsFighterTagged(value)) return kGameWishMax;
  return value;
}

// The saved setting as frames: no value on Auto; else frames clamped to 2-8 (a hand-edited netplay_delay; a saved 1
// plays as 2).
std::optional<int> ManualFrames(bool automatic, int32_t frames);
// What the ready hook writes into +14616 in place of `wish` (the game's value there): Mark(*manual) when online, room
// host and Manual; FighterMark(*manual, wish) when online, not the room host, Manual and wish != 0 (a wish of 0 reads
// "not ready": the game's value stays); else no value (write nothing).
std::optional<uint32_t> ReadyWish(bool online, bool room_host, std::optional<int> manual, uint32_t wish);
// How many words the lead's max reads: participants - 1, at most kMaxWords; 0 for 0 or 1 participants.
uint32_t WordCount(uint32_t participants);

// The ping A is picked for (ruling DR-T1l): the largest of this copy's pings to the other participants. ids are the
// netmatch ids (ids[0] the lead, this copy); n = min(participants, ids.size()). No value when n < 2; when any of
// ids[1 .. n-1] is 0 (the reset zeroes the ids but not the count) or number_of gives it no player number; and, only after
// every one of those ids has its number, when ping_of gives some number no ping. Else the largest ping, 0 included.
// ping_of is not called at all when the ids give no A. The hook passes NumberOfXuid and a lookup in one RoomPings().
std::optional<uint32_t> LargestPing(uint32_t participants, std::span<const uint64_t> ids,
                                    const std::function<std::optional<uint32_t>(uint64_t)>& number_of,
                                    const std::function<std::optional<uint32_t>(uint32_t)>& ping_of);

enum class Source { kNone, kHostSelf, kOwnMarker, kWord, kAuto, kFighters, kGame };
// The lead's inputs at its max. room_host_me: this copy is the room's host; manual: its own setting (ManualFrames);
// own: its wish +14616; words: the other participants' words; auto_pick: A, no value when this copy has no ping to some
// other fighter (the hook's rule).
struct LeadIn {
  bool online = false, room_host_me = false;
  std::optional<int> manual;
  uint32_t own = 0;
  std::span<const uint32_t> words;
  std::optional<int> auto_pick;
};
struct LeadPlan {
  std::optional<int> frames;  // the delay the lead writes; no value = leave the game's max alone (kGame: see below)
  Source source = Source::kNone;
  int word = 0;    // 1-based when source == kWord; else 0
  int marked = 0;  // values holding either tag (kMarkTag, kFighterTag; legal or not) among own and words
};
// The lead's choice, in this order:
//   1. not online: nothing (marked 0, nothing read);
//   2. F1, unchanged: room host on Manual: that N (kHostSelf); an F1 marker in its own wish (kOwnMarker); the first
//      F1-marked word (kWord, 1-based);
//   3. A known and every participant on Manual with a number below A: the highest of them (kFighters). The numbers are
//      the lead's own `manual` and each word's UnmarkFighter frames; no own manual, or a word without a legal fighter
//      marker, is Auto (a room host here is on Auto, as step 2 took its Manual);
//   4. A known: A (kAuto);
//   5. A unknown: a fighter-tagged value in own or the words: kGame, no frames (the hook writes DecodeWord of each such
//      value, so the game's own max runs over the wishes the markers replaced); else nothing.
LeadPlan PlanLead(const LeadIn& in);

// The value to put back after a hooked call: saved when the word still holds what the hook wrote; else the newer value.
uint32_t RestoreAfter(uint32_t saved, uint32_t written, uint32_t now);

// Menu texts (the Esc menu's Online tab). kNoteWatch: the delay rule for a match the room host watches (DV7).
inline constexpr const char* kNoteWatch =
    "In Retail DOA Online rooms of 3 or more players, a match the host watches is set to Auto unless both fighters "
    "in a 1v1 singles match, or all fighters in a tag match of 2+ players, have set a lower Manual delay.";
// "Last match: delay N frames" ("frame" for 1).
std::string LastMatchText(uint32_t frames);

// Log lines (the hooks append " thread=<id>"). In wish=, own=, words= and sent=, an F1 marker prints "mark N", a legal
// fighter marker "fighter N (wish W)"; any other value prints in decimal. A watcher's ready line may show a sent= that
// the game never sends (sub_82430730 sends nothing for a copy outside the match).
std::string ReadyLine(bool room_host, std::optional<int> manual, uint32_t saved, std::optional<uint32_t> sent);
// "[doa4][F1] lead: host= setting= own= words= marked= auto=<A|none> source=<..> -> <frames|game|left>"; host= from
// in.room_host_me, setting= from in.manual.
std::string LeadLine(const LeadIn& in, const LeadPlan& plan);
std::string ModeBitLine();
std::string StartLine(bool lead, uint32_t delay);
std::string AlertLine(uint32_t delay);
// 1 <= delay <= 10 (the game's own range).
bool DelayInRange(uint32_t delay);

// Auto delay selection: uses rollback auto delay only on fight scenes when every participant supports rollback;
// select screens and mixed lockstep rooms keep RoomAutoDelay.
int PickAutoDelay(bool fight_scene, bool all_rollback, int room_auto_delay, int rb_auto_delay);

// The last match's delay, for the menu: 0 = none.
void NoteMatchDelay(uint32_t frames);
std::optional<uint32_t> LastMatchDelay();

// sub_82430730 (match_SendReady): countdown before resending a ready packet (netmatch + 14596 = 0x830C55B4).
// The guest reloads it to 0x3C (60 frames = 1000 ms) on every send; clamping to 12 frames (200 ms) matches the
// game's other reliable resend timers and avoids 1-2 s screen-transition stalls on a single dropped UDP packet.
inline constexpr uint32_t kReadyResendAt = 0x830C55B4u;
inline constexpr uint32_t kReadyResendCap = 12u;
inline constexpr uint32_t ClampReadyResend(uint32_t frames) {
  return frames > kReadyResendCap ? kReadyResendCap : frames;
}

}  // namespace doa4::rpo::delay
