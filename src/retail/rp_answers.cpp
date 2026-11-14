// The retail online proof's answers (rp_answers.h). Standard library only: the host test builds this file alone.
#include "rp_answers.h"

#include <algorithm>
#include <optional>
#include <vector>

namespace doa4::rp {
namespace {

bool Blank(char c) { return c == ' ' || c == '\t'; }

std::optional<uint32_t> Hex(std::string_view v) {
  if (v.size() < 3 || v.size() > 10 || v[0] != '0' || v[1] != 'x') return std::nullopt;
  uint32_t n = 0;
  for (char c : v.substr(2)) {
    uint32_t d;
    if (c >= '0' && c <= '9') {
      d = uint32_t(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      d = uint32_t(c - 'a' + 10);
    } else if (c >= 'A' && c <= 'F') {
      d = uint32_t(c - 'A' + 10);
    } else {
      return std::nullopt;
    }
    n = (n << 4) | d;
  }
  return n;
}

// The built-in answer that covers `export_name` through `hook`, or nullptr.
const BuiltIn* CoveredBy(std::string_view hook, std::string_view export_name) {
  for (const BuiltIn& b : kBuiltIns) {
    for (std::string_view e : b.exports) {
      if (!e.empty() && e == export_name && (b.hook == hook || b.hook == "address")) return &b;
    }
  }
  return nullptr;
}

template <size_t N>
bool Listed(const std::array<std::string_view, N>& list, std::string_view name) {
  return std::find(list.begin(), list.end(), name) != list.end();
}

// One line's problem, or "" when it was taken into `a`.
std::string Line(std::string_view line, Answers& a) {
  for (char c : line) {
    const unsigned char b = static_cast<unsigned char>(c);
    if (!Blank(c) && (b < 0x21 || b > 0x7E)) return "a byte that is not printable ASCII";
  }
  std::vector<std::string_view> f;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && Blank(line[i])) ++i;
    const size_t start = i;
    while (i < line.size() && !Blank(line[i])) ++i;
    if (i > start) f.push_back(line.substr(start, i - start));
  }
  const std::string_view kind = f[0];  // the line is not empty: the caller dropped those
  if (kind == "skip") {
    if (f.size() != 2) return "skip takes one answer name";
    const BuiltIn* b = FindBuiltIn(f[1]);
    if (!b) return "unknown answer name " + std::string(f[1]);
    if (!b->skippable) return "the answer " + std::string(f[1]) + " cannot be skipped";
    if (!a.skipped.insert(std::string(f[1])).second) return "skip " + std::string(f[1]) + " is repeated";
    return {};
  }
  if (kind == "xmsg") {
    if (f.size() != 4) return "xmsg takes <app> <message> <result>";
    const auto app = Hex(f[1]), message = Hex(f[2]), result = Hex(f[3]);
    if (!app || !message || !result) return "xmsg numbers are 0x and 1 to 8 hex digits";
    for (const BuiltIn& b : kBuiltIns) {
      if ((b.app != 0 || b.message != 0) && b.app == *app && b.message == *message) {
        return std::string(f[1]) + " " + std::string(f[2]) + " is covered by the built-in answer " + std::string(b.name);
      }
    }
    if (!a.xmsg.emplace(std::make_pair(*app, *message), *result).second) return "xmsg key is repeated";
    return {};
  }
  if (kind == "net" || kind == "ui") {
    if (f.size() != 3) return std::string(kind) + " takes <export name> <result>";
    const bool net = kind == "net";
    if (net ? !Listed(kNetExports, f[1]) : !Listed(kUiExports, f[1])) {
      return std::string(f[1]) + " does not consult the " + std::string(kind) + " hook";
    }
    if (const BuiltIn* b = CoveredBy(kind, f[1])) {
      return std::string(f[1]) + " is covered by the built-in answer " + std::string(b->name);
    }
    const auto result = Hex(f[2]);
    if (!result) return std::string(kind) + " result is 0x and 1 to 8 hex digits";
    auto& map = net ? a.net : a.ui;
    if (!map.emplace(std::string(f[1]), *result).second) return std::string(kind) + " " + std::string(f[1]) + " is repeated";
    return {};
  }
  return "unknown entry " + std::string(kind) + " (skip, xmsg, net or ui)";
}

}  // namespace

const BuiltIn* FindBuiltIn(std::string_view name) {
  for (const BuiltIn& b : kBuiltIns) {
    if (b.name == name) return &b;
  }
  return nullptr;
}

bool AnyMessageAnswer(const Answers& a) {
  for (const BuiltIn& b : kBuiltIns) {
    if ((b.app != 0 || b.message != 0) && !a.Skipped(b.name)) return true;
  }
  return false;
}

bool AnswersMessage(const Answers& a, uint32_t app, uint32_t message) {
  for (const BuiltIn& b : kBuiltIns) {
    if ((b.app != 0 || b.message != 0) && b.app == app && b.message == message && !a.Skipped(b.name)) return true;
  }
  // Round 5 (review F1 of round 4): a file line answers only on the applications whose inline route consults the xmsg
  // hook (0xFB in xgi_app.cpp, 0xFC in xlivebase_app.cpp), so the deferred route never answers a key the inline route
  // leaves to the SDK. A line for another application is still taken and counted, and answers nothing.
  if (app != kFileXmsgAppXgi && app != kFileXmsgAppXlivebase) return false;
  return a.xmsg.count({app, message}) != 0;
}

Answers ParseAnswers(std::string_view bytes) {
  Answers a;
  size_t number = 0;
  size_t pos = 0;
  while (pos <= bytes.size()) {
    const size_t end = std::min(bytes.find('\n', pos), bytes.size());
    std::string_view line = bytes.substr(pos, end - pos);
    pos = end + 1;
    ++number;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    while (!line.empty() && Blank(line.front())) line.remove_prefix(1);
    while (!line.empty() && Blank(line.back())) line.remove_suffix(1);
    if (line.empty() || line.front() == '#') continue;
    if (std::string why = Line(line, a); !why.empty()) {
      Answers refused;
      refused.problem = "line " + std::to_string(number) + ": " + why;
      return refused;
    }
  }
  return a;
}

}  // namespace doa4::rp
