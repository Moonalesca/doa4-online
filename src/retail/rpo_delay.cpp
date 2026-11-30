// The F1 input delay rules (rpo_delay.h). Standard library only.
#include "rpo_delay.h"

#include <algorithm>
#include <atomic>
#include <cstddef>

namespace doa4::rpo::delay {

namespace {

std::atomic<uint32_t> g_last_delay{0};  // 0 = none; written on a guest thread, read on the UI thread

// A marker prints "mark N", any other value in decimal (wish=, own=, words=, sent=).
std::string Value(uint32_t value) {
  if (std::optional<int> n = Unmark(value)) return "mark " + std::to_string(*n);
  return std::to_string(value);
}

std::string Setting(std::optional<int> manual) {
  return manual ? "manual " + std::to_string(*manual) : std::string("auto");
}

const char* SourceText(Source source) {
  switch (source) {
    case Source::kHostSelf:
      return "host";
    case Source::kOwnMarker:
      return "own";
    case Source::kWord:
      return "word";
    case Source::kNone:
      break;
  }
  return "none";
}

}  // namespace

uint32_t Mark(int frames) { return kMarkTag | static_cast<uint32_t>(frames); }

std::optional<int> Unmark(uint32_t value) {
  if ((value & kMarkTagMask) != kMarkTag) return std::nullopt;
  const uint32_t low = value & ~kMarkTagMask;
  if (low < static_cast<uint32_t>(kMarkLowest) || low > static_cast<uint32_t>(kMaxFrames)) return std::nullopt;
  return std::clamp<int>(static_cast<int>(low), kMinFrames, kMaxFrames);  // an older F1 build's 1 plays as 2 (R5c-5)
}

std::optional<int> ManualFrames(bool automatic, int32_t frames) {
  if (automatic) return std::nullopt;
  return std::clamp<int>(frames, kMinFrames, kMaxFrames);
}

std::optional<uint32_t> ReadyWish(bool online, bool room_host, std::optional<int> manual) {
  if (!online || !room_host || !manual) return std::nullopt;
  return Mark(*manual);
}

uint32_t WordCount(uint32_t participants) {
  if (participants <= 1) return 0;
  return std::min(participants - 1, kMaxWords);
}

LeadPlan PlanLead(bool online, bool room_host, std::optional<int> manual, uint32_t own,
                  std::span<const uint32_t> words) {
  LeadPlan plan;
  if (!online) return plan;
  const std::optional<int> own_mark = Unmark(own);
  if (own_mark) ++plan.marked;
  std::optional<int> first_word;
  int first_index = 0;
  for (std::size_t i = 0; i < words.size(); ++i) {
    const std::optional<int> n = Unmark(words[i]);
    if (!n) continue;
    ++plan.marked;
    if (!first_word) {
      first_word = n;
      first_index = static_cast<int>(i) + 1;
    }
  }
  if (room_host && manual) {
    plan.frames = manual;
    plan.source = Source::kHostSelf;
  } else if (own_mark) {
    plan.frames = own_mark;
    plan.source = Source::kOwnMarker;
  } else if (first_word) {
    plan.frames = first_word;
    plan.source = Source::kWord;
    plan.word = first_index;
  }
  return plan;
}

uint32_t RestoreAfter(uint32_t saved, uint32_t written, uint32_t now) { return now == written ? saved : now; }

std::string LastMatchText(uint32_t frames) {
  return "Last match: delay " + std::to_string(frames) + (frames == 1 ? " frame" : " frames");
}

std::string ReadyLine(bool room_host, std::optional<int> manual, uint32_t saved, std::optional<uint32_t> sent) {
  return std::string("[doa4][F1] ready: host=") + (room_host ? "yes" : "no") + " setting=" + Setting(manual) +
         " wish=" + Value(saved) + " sent=" + (sent ? Value(*sent) : std::string("left"));
}

std::string LeadLine(bool room_host, std::optional<int> manual, uint32_t own, std::span<const uint32_t> words,
                     const LeadPlan& plan) {
  std::string list;
  for (std::size_t i = 0; i < words.size(); ++i) {
    if (i != 0) list += ',';
    list += Value(words[i]);
  }
  if (list.empty()) list = "-";
  std::string source = SourceText(plan.source);
  if (plan.source == Source::kWord) source += " " + std::to_string(plan.word);
  return std::string("[doa4][F1] lead: host=") + (room_host ? "yes" : "no") + " setting=" + Setting(manual) +
         " own=" + Value(own) + " words=" + list + " marked=" + std::to_string(plan.marked) + " source=" + source +
         " -> " + (plan.frames ? std::to_string(*plan.frames) : std::string("left"));
}

std::string ModeBitLine() { return "[doa4][F1] lead: mode bit set, left"; }

std::string StartLine(bool lead, uint32_t delay) {
  return std::string("[doa4][F1] start: role=") + (lead ? "lead" : "joiner") + " delay=" + std::to_string(delay);
}

std::string AlertLine(uint32_t delay) {
  return "[doa4][F1] ALERT: match delay " + std::to_string(delay) + " is outside 1-10";
}

bool DelayInRange(uint32_t delay) { return delay >= 1 && delay <= 10; }

void NoteMatchDelay(uint32_t frames) { g_last_delay.store(frames, std::memory_order_relaxed); }

std::optional<uint32_t> LastMatchDelay() {
  const uint32_t v = g_last_delay.load(std::memory_order_relaxed);
  if (v == 0) return std::nullopt;
  return v;
}

}  // namespace doa4::rpo::delay
