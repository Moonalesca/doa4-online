// Small, strict, self-contained JSON DOM parser and serializer for Jukebox
// config.json and <game>/manifest.json files.
// Cross-platform C++23 (no external JSON dependency, no SDK/Windows/ImGui headers).
#pragma once

#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace doa4::jukebox::json {

inline constexpr size_t kMaxDepth = 32;
inline constexpr size_t kMaxInputBytes = 8u * 1024u * 1024u;

struct Value {
  enum class Type : uint8_t { kNull, kBool, kNumber, kString, kArray, kObject };
  struct Member;

  Type type = Type::kNull;
  bool bool_val = false;
  bool is_int = false;
  int64_t int_val = 0;
  double num_val = 0.0;
  std::string str_val;
  std::vector<Value> arr_val;
  std::vector<Member> obj_val;

  bool IsNull() const { return type == Type::kNull; }
  bool IsBool() const { return type == Type::kBool; }
  bool IsNumber() const { return type == Type::kNumber; }
  bool IsString() const { return type == Type::kString; }
  bool IsArray() const { return type == Type::kArray; }
  bool IsObject() const { return type == Type::kObject; }

  const Value* Find(std::string_view key) const;

  std::optional<bool> AsBool() const {
    if (type != Type::kBool) return std::nullopt;
    return bool_val;
  }

  std::optional<int64_t> AsInt() const {
    if (type != Type::kNumber || !is_int) return std::nullopt;
    return int_val;
  }

  std::optional<double> AsDouble() const {
    if (type != Type::kNumber || !std::isfinite(num_val)) return std::nullopt;
    return num_val;
  }

  std::optional<std::string_view> AsString() const {
    if (type != Type::kString) return std::nullopt;
    return std::string_view(str_val);
  }
};

struct Value::Member {
  std::string key;
  Value value;
};

inline const Value* Value::Find(std::string_view key) const {
  if (type != Type::kObject) return nullptr;
  for (const auto& m : obj_val) {
    if (m.key == key) return &m.value;
  }
  return nullptr;
}

namespace detail {

inline void AppendUtf8(std::string& out, uint32_t cp) {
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

class Parser {
 public:
  explicit Parser(std::string_view input) : s_(input) {}

  std::optional<Value> ParseRoot() {
    if (s_.empty() || s_.size() > kMaxInputBytes) return std::nullopt;
    SkipWs();
    auto root = ParseValue(0);
    if (!root) return std::nullopt;
    SkipWs();
    if (pos_ != s_.size()) return std::nullopt;
    return root;
  }

 private:
  static bool IsWs(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
  static bool IsDigit(char c) { return c >= '0' && c <= '9'; }

  void SkipWs() {
    while (pos_ < s_.size() && IsWs(s_[pos_])) ++pos_;
  }

  bool ConsumeLiteral(std::string_view lit) {
    if (s_.substr(pos_, lit.size()) != lit) return false;
    pos_ += lit.size();
    return true;
  }

  std::optional<uint32_t> ParseHex4() {
    if (pos_ + 4 > s_.size()) return std::nullopt;
    uint32_t val = 0;
    for (int i = 0; i < 4; ++i) {
      const char c = s_[pos_++];
      val <<= 4;
      if (c >= '0' && c <= '9') {
        val |= uint32_t(c - '0');
      } else if (c >= 'a' && c <= 'f') {
        val |= uint32_t(c - 'a' + 10);
      } else if (c >= 'A' && c <= 'F') {
        val |= uint32_t(c - 'A' + 10);
      } else {
        return std::nullopt;
      }
    }
    return val;
  }

  std::optional<std::string> ParseString() {
    if (pos_ >= s_.size() || s_[pos_] != '"') return std::nullopt;
    ++pos_;
    std::string out;
    while (pos_ < s_.size()) {
      const unsigned char c = static_cast<unsigned char>(s_[pos_++]);
      if (c == '"') return out;
      if (c < 0x20u) return std::nullopt;
      if (c != '\\') {
        out.push_back(static_cast<char>(c));
        continue;
      }
      if (pos_ >= s_.size()) return std::nullopt;
      const char esc = s_[pos_++];
      switch (esc) {
        case '"': out.push_back('"'); break;
        case '\\': out.push_back('\\'); break;
        case '/': out.push_back('/'); break;
        case 'b': out.push_back('\b'); break;
        case 'f': out.push_back('\f'); break;
        case 'n': out.push_back('\n'); break;
        case 'r': out.push_back('\r'); break;
        case 't': out.push_back('\t'); break;
        case 'u': {
          auto hi = ParseHex4();
          if (!hi) return std::nullopt;
          if (*hi >= 0xD800u && *hi <= 0xDBFFu) {
            if (pos_ + 2 > s_.size() || s_[pos_] != '\\' || s_[pos_ + 1] != 'u') {
              return std::nullopt;
            }
            pos_ += 2;
            auto lo = ParseHex4();
            if (!lo || *lo < 0xDC00u || *lo > 0xDFFFu) return std::nullopt;
            const uint32_t cp = 0x10000u + (((*hi - 0xD800u) << 10) | (*lo - 0xDC00u));
            AppendUtf8(out, cp);
          } else if (*hi >= 0xDC00u && *hi <= 0xDFFFu) {
            return std::nullopt;
          } else {
            AppendUtf8(out, *hi);
          }
          break;
        }
        default:
          return std::nullopt;
      }
    }
    return std::nullopt;
  }

  std::optional<Value> ParseNumber() {
    const size_t start = pos_;
    if (pos_ < s_.size() && s_[pos_] == '-') ++pos_;
    if (pos_ >= s_.size()) return std::nullopt;
    if (s_[pos_] == '0') {
      ++pos_;
    } else if (IsDigit(s_[pos_])) {
      while (pos_ < s_.size() && IsDigit(s_[pos_])) ++pos_;
    } else {
      return std::nullopt;
    }

    bool is_float = false;
    if (pos_ < s_.size() && s_[pos_] == '.') {
      is_float = true;
      ++pos_;
      if (pos_ >= s_.size() || !IsDigit(s_[pos_])) return std::nullopt;
      while (pos_ < s_.size() && IsDigit(s_[pos_])) ++pos_;
    }
    if (pos_ < s_.size() && (s_[pos_] == 'e' || s_[pos_] == 'E')) {
      is_float = true;
      ++pos_;
      if (pos_ < s_.size() && (s_[pos_] == '+' || s_[pos_] == '-')) ++pos_;
      if (pos_ >= s_.size() || !IsDigit(s_[pos_])) return std::nullopt;
      while (pos_ < s_.size() && IsDigit(s_[pos_])) ++pos_;
    }

    const std::string_view tok = s_.substr(start, pos_ - start);
    Value v;
    v.type = Value::Type::kNumber;
    if (!is_float) {
      int64_t iv = 0;
      const auto res = std::from_chars(tok.data(), tok.data() + tok.size(), iv);
      if (res.ec == std::errc{} && res.ptr == tok.data() + tok.size()) {
        v.is_int = true;
        v.int_val = iv;
        v.num_val = static_cast<double>(iv);
        return v;
      }
    }

    double dv = 0.0;
    const auto res = std::from_chars(tok.data(), tok.data() + tok.size(), dv);
    if (res.ec != std::errc{} || res.ptr != tok.data() + tok.size() || !std::isfinite(dv)) {
      return std::nullopt;
    }
    v.is_int = false;
    v.num_val = dv;
    return v;
  }

  std::optional<Value> ParseArray(size_t depth) {
    if (depth >= kMaxDepth) return std::nullopt;
    ++pos_;  // '['
    Value v;
    v.type = Value::Type::kArray;
    SkipWs();
    if (pos_ < s_.size() && s_[pos_] == ']') {
      ++pos_;
      return v;
    }
    for (;;) {
      SkipWs();
      auto elem = ParseValue(depth + 1);
      if (!elem) return std::nullopt;
      v.arr_val.push_back(std::move(*elem));
      SkipWs();
      if (pos_ >= s_.size()) return std::nullopt;
      if (s_[pos_] == ']') {
        ++pos_;
        return v;
      }
      if (s_[pos_] != ',') return std::nullopt;
      ++pos_;
    }
  }

  std::optional<Value> ParseObject(size_t depth) {
    if (depth >= kMaxDepth) return std::nullopt;
    ++pos_;  // '{'
    Value v;
    v.type = Value::Type::kObject;
    SkipWs();
    if (pos_ < s_.size() && s_[pos_] == '}') {
      ++pos_;
      return v;
    }
    for (;;) {
      SkipWs();
      auto key = ParseString();
      if (!key) return std::nullopt;
      SkipWs();
      if (pos_ >= s_.size() || s_[pos_] != ':') return std::nullopt;
      ++pos_;
      SkipWs();
      auto val = ParseValue(depth + 1);
      if (!val) return std::nullopt;
      bool replaced = false;
      for (auto& m : v.obj_val) {
        if (m.key == *key) {
          m.value = std::move(*val);
          replaced = true;
          break;
        }
      }
      if (!replaced) {
        v.obj_val.push_back(Value::Member{std::move(*key), std::move(*val)});
      }
      SkipWs();
      if (pos_ >= s_.size()) return std::nullopt;
      if (s_[pos_] == '}') {
        ++pos_;
        return v;
      }
      if (s_[pos_] != ',') return std::nullopt;
      ++pos_;
    }
  }

  std::optional<Value> ParseValue(size_t depth) {
    if (pos_ >= s_.size()) return std::nullopt;
    const char c = s_[pos_];
    if (c == '{') return ParseObject(depth);
    if (c == '[') return ParseArray(depth);
    if (c == '"') {
      auto s = ParseString();
      if (!s) return std::nullopt;
      Value v;
      v.type = Value::Type::kString;
      v.str_val = std::move(*s);
      return v;
    }
    if (c == 't') {
      if (!ConsumeLiteral("true")) return std::nullopt;
      Value v;
      v.type = Value::Type::kBool;
      v.bool_val = true;
      return v;
    }
    if (c == 'f') {
      if (!ConsumeLiteral("false")) return std::nullopt;
      Value v;
      v.type = Value::Type::kBool;
      v.bool_val = false;
      return v;
    }
    if (c == 'n') {
      if (!ConsumeLiteral("null")) return std::nullopt;
      return Value{};
    }
    if (c == '-' || IsDigit(c)) return ParseNumber();
    return std::nullopt;
  }

  std::string_view s_;
  size_t pos_ = 0;
};

}  // namespace detail

inline std::optional<Value> Parse(std::string_view input) {
  detail::Parser parser(input);
  return parser.ParseRoot();
}

inline void AppendQuotedString(std::string& out, std::string_view s) {
  out.push_back('"');
  static constexpr char kHex[] = "0123456789abcdef";
  for (unsigned char c : s) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20u) {
          out += "\\u00";
          out.push_back(kHex[(c >> 4) & 0xFu]);
          out.push_back(kHex[c & 0xFu]);
        } else {
          out.push_back(static_cast<char>(c));
        }
        break;
    }
  }
  out.push_back('"');
}

inline void AppendFiniteDouble(std::string& out, double value, double fallback = 0.0) {
  const double v = std::isfinite(value) ? value : fallback;
  char buf[64];
  const auto res = std::to_chars(buf, buf + sizeof(buf), v);
  if (res.ec == std::errc{}) {
    out.append(buf, static_cast<size_t>(res.ptr - buf));
  } else {
    out.push_back('0');
  }
}

}  // namespace doa4::jukebox::json
