// F1: manual input delay in DOA ONLINE rooms (real online M1, F1 plan Task 1): the rules, with no SDK and no game
// memory access. The hooks that read and write the game's words (Task 2) and the Esc menu's Online tab (Task 3) call
// these functions; the host test tests/host/rpo_delay_host_test.cpp pins every one of them.
//
// The rule (design revision 2, D6). A DOA ONLINE room host whose setting is Manual N makes every match it fights play
// at delay N on both PCs, even when N is lower than the game's own choice. The room host on Auto, and every non-host
// copy, never write anything: Auto is exactly the game's rule today. The host's N travels as a marker, MARK(N) =
// kMarkTag | N, in the game's own ready-message wish, so a marked value is never a delay the game itself would wish for
// (the game's wishes are 0-10) and the lead can tell it from one.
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
//    once, after the ready loop exits (9:3588-3608; 20:22204-22225).
// 4. +14616 carries over: written only by the reset sub_8242F060 (11:17838) and the wish sub_824B11E8 (15:54305); the
//    match-end clearers zero +14580..+14596 but not +14616 (11:19131-19137, 19854-19860, 19911-19917, 50340-50346).
// 5. Readers: +14616 is read only by sub_82430730 and sub_824302F8; the words only by sub_824302F8 (the max) and
//    sub_82430730 (a zero test on the lead).
//
// How the hooks use these rules (F1 plan deviations V2, V3):
// - V2: the room host on Manual writes ReadyWish's MARK into +14616 at the entry of EVERY sub_82430730 call (fact 2:
//   each re-send re-reads it), and after the call puts the saved value back with RestoreAfter, which keeps a newer
//   value written during the call.
// - V3: the lead hook acts only when r4 == 0 and the mode bit is clear (fact 3; ModeBitLine otherwise). PlanLead picks
//   N: the room host's own Manual setting, else a marker in its own wish, else the first marked word of the
//   WordCount((netmatch+4)) words. The hook writes N into its own wish and those words, and after the call restores its
//   own wish with RestoreAfter (fact 4: +14616 carries into the next match, where a leftover N would change Auto). The
//   words keep N until the game's match-end clearers zero them; their only later reader is the lead's zero test
//   (fact 5).
//
// Threads: the hooks run on guest threads; NoteMatchDelay is written on a guest thread and LastMatchDelay read on the
// UI thread (one atomic). Everything else is a pure function. Portable: standard library only.
#pragma once

#include <cstdint>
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
// The Manual range, 2-8 (the user's word 2026-11-30: delay 1 runs the game below real time in DOA ONLINE rooms; the
// same range as DOA4 Online's, np::rules::kManualDelayMin/Max, which doa4_online_tab.cpp asserts equal).
inline constexpr int kMinFrames = 2;
inline constexpr int kMaxFrames = 8;
inline constexpr uint32_t kMaxWords = 3;

// The lowest low half a marker can carry: F1 builds before Task 5c marked 1-8, and every F1 build of that time shared the
// build id "m1-dev", so a room host on such a build could still send kMarkTag | 1 (ruling R5c-5). Historical since match
// wait (MW plan Task 6): the default and test builds' id is now "m1-dev2" (rpo_config.h kBuildId), a release build
// (DOA4_RPO_RELEASE) carries kBuildId = DOA4_NETPLAY_VERSION; the value 1 is still read as before.
inline constexpr int kMarkLowest = 1;

// kMarkTag | frames. Precondition: frames in 2-8 (the callers pass ManualFrames' value).
uint32_t Mark(int frames);
// A marker is the tag in the high half and 1-8 (kMarkLowest-kMaxFrames) in the low half: N clamped to 2-8, so a received
// 1 plays as 2 (left alone it would be no marker, the lead would write nothing and the game's unclamped max would play
// the whole marker value). Anything else: no value (low half 0 or 9 and up, another tag, no tag).
std::optional<int> Unmark(uint32_t value);

// The saved setting as frames: no value on Auto; else frames clamped to 2-8 (a hand-edited netplay_delay; a saved 1
// plays as 2).
std::optional<int> ManualFrames(bool automatic, int32_t frames);
// What the ready hook writes into +14616: Mark(*manual) only when online, room host and Manual; else no value (write
// nothing).
std::optional<uint32_t> ReadyWish(bool online, bool room_host, std::optional<int> manual);
// How many words the lead's max reads: participants - 1, at most kMaxWords; 0 for 0 or 1 participants.
uint32_t WordCount(uint32_t participants);

enum class Source { kNone, kHostSelf, kOwnMarker, kWord };
struct LeadPlan {
  std::optional<int> frames;  // the delay the lead writes; no value = leave the game's max alone
  Source source = Source::kNone;
  int word = 0;    // 1-based when source == kWord
  int marked = 0;  // marked values seen, own + words
};
// The lead's choice. Not online: nothing (marked 0, nothing read). Room host on Manual: that N (kHostSelf). A marker in
// its own wish: kOwnMarker. Else the first marked word (kWord, 1-based). Else nothing. `marked` counts every marked
// value among own and words whenever online.
LeadPlan PlanLead(bool online, bool room_host, std::optional<int> manual, uint32_t own,
                  std::span<const uint32_t> words);

// The value to put back after a hooked call: saved when the word still holds what the hook wrote; else the newer value.
uint32_t RestoreAfter(uint32_t saved, uint32_t written, uint32_t now);

// Menu texts (the Esc menu's Online tab).
inline constexpr const char* kNoteWatch = "In DOA ONLINE rooms of 3 or more, a match the host only watches uses Auto.";
// "Last match: delay N frames" ("frame" for 1).
std::string LastMatchText(uint32_t frames);

// Log lines (the hooks append " thread=<id>"). A value that is a marker prints "mark N" in wish=, own=, words= and
// sent=; any other value prints in decimal.
std::string ReadyLine(bool room_host, std::optional<int> manual, uint32_t saved, std::optional<uint32_t> sent);
std::string LeadLine(bool room_host, std::optional<int> manual, uint32_t own, std::span<const uint32_t> words,
                     const LeadPlan& plan);
std::string ModeBitLine();
std::string StartLine(bool lead, uint32_t delay);
std::string AlertLine(uint32_t delay);
// 1 <= delay <= 10 (the game's own range).
bool DelayInRange(uint32_t delay);

// The last match's delay, for the menu: 0 = none.
void NoteMatchDelay(uint32_t frames);
std::optional<uint32_t> LastMatchDelay();

}  // namespace doa4::rpo::delay
