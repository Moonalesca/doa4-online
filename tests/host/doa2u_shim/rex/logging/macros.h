// Test stand-in for the SDK's <rex/logging/macros.h>, used only by run_doa2u_runtime_test.bat, whose include path puts
// tests/host/doa2u_shim before the SDK's include folder. The SDK's macros call rex::GetLoggerRaw / rex::log::core(),
// which live in the SDK's compiled library that no host test links. Here every log macro formats its arguments with
// std::format (the same "{}" grammar as fmt for the specs the DOA2U runtime uses) and appends one line to
// doa4_test_log::Lines(), prefixed with its level ("INFO ", "ERROR ", ...), so a test can read what the runtime logged.
// The category argument is dropped unevaluated. Contract: one macro call = one stored line, nothing printed.
#pragma once

#include <format>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace doa4_test_log {
inline std::vector<std::string>& Lines() {
  static std::vector<std::string> lines;
  return lines;
}
// Arguments are copied to plain values first (fmt formats a `volatile u8` that REX_LOAD_U8 yields; std::format does
// not), so a value prints as fmt prints it.
template <class... A>
void Log(const char* level, std::format_string<std::decay_t<A>...> f, A&&... a) {
  Lines().push_back(std::string(level) + " " + std::format(f, std::decay_t<A>(a)...));
}
}  // namespace doa4_test_log

#define REX_LOG_IMPL(cat, lvl, ...) ::doa4_test_log::Log(#lvl, __VA_ARGS__)
#define REX_LOG_NOISY_IMPL(cat, lvl, ...) ::doa4_test_log::Log(#lvl, __VA_ARGS__)

#define REXLOG_CAT_TRACE(cat, ...) REX_LOG_IMPL(cat, TRACE, __VA_ARGS__)
#define REXLOG_CAT_DEBUG(cat, ...) REX_LOG_IMPL(cat, DEBUG, __VA_ARGS__)
#define REXLOG_CAT_INFO(cat, ...) REX_LOG_IMPL(cat, INFO, __VA_ARGS__)
#define REXLOG_CAT_WARN(cat, ...) REX_LOG_IMPL(cat, WARN, __VA_ARGS__)
#define REXLOG_CAT_ERROR(cat, ...) REX_LOG_IMPL(cat, ERROR, __VA_ARGS__)
#define REXLOG_CAT_CRITICAL(cat, ...) REX_LOG_IMPL(cat, CRITICAL, __VA_ARGS__)
#define REXLOG_CAT_NOISY_TRACE(cat, ...) REX_LOG_IMPL(cat, TRACE, __VA_ARGS__)
#define REXLOG_CAT_NOISY_DEBUG(cat, ...) REX_LOG_IMPL(cat, DEBUG, __VA_ARGS__)

#define REXLOG_TRACE(...) REXLOG_CAT_TRACE(_, __VA_ARGS__)
#define REXLOG_DEBUG(...) REXLOG_CAT_DEBUG(_, __VA_ARGS__)
#define REXLOG_INFO(...) REXLOG_CAT_INFO(_, __VA_ARGS__)
#define REXLOG_WARN(...) REXLOG_CAT_WARN(_, __VA_ARGS__)
#define REXLOG_ERROR(...) REXLOG_CAT_ERROR(_, __VA_ARGS__)
#define REXLOG_CRITICAL(...) REXLOG_CAT_CRITICAL(_, __VA_ARGS__)
#define REXLOG_NOISY_TRACE(...) REXLOG_CAT_TRACE(_, __VA_ARGS__)
#define REXLOG_NOISY_DEBUG(...) REXLOG_CAT_DEBUG(_, __VA_ARGS__)

// The subsystem families the generated header and SDK headers use (generated/default/dead_or_alive_4_init.h's trap
// helpers use REXCPU_*). Same contract as above.
#define REXCPU_TRACE(...) REXLOG_CAT_TRACE(_, __VA_ARGS__)
#define REXCPU_DEBUG(...) REXLOG_CAT_DEBUG(_, __VA_ARGS__)
#define REXCPU_INFO(...) REXLOG_CAT_INFO(_, __VA_ARGS__)
#define REXCPU_WARN(...) REXLOG_CAT_WARN(_, __VA_ARGS__)
#define REXCPU_ERROR(...) REXLOG_CAT_ERROR(_, __VA_ARGS__)
#define REXCPU_CRITICAL(...) REXLOG_CAT_CRITICAL(_, __VA_ARGS__)
#define REXCPU_CHECK(cond, ...) do { if (!(cond)) REXCPU_ERROR(__VA_ARGS__); } while (0)
#define REXKRNL_TRACE(...) REXLOG_CAT_TRACE(_, __VA_ARGS__)
#define REXKRNL_DEBUG(...) REXLOG_CAT_DEBUG(_, __VA_ARGS__)
#define REXKRNL_INFO(...) REXLOG_CAT_INFO(_, __VA_ARGS__)
#define REXKRNL_WARN(...) REXLOG_CAT_WARN(_, __VA_ARGS__)
#define REXKRNL_ERROR(...) REXLOG_CAT_ERROR(_, __VA_ARGS__)
#define REXKRNL_CRITICAL(...) REXLOG_CAT_CRITICAL(_, __VA_ARGS__)
#define REXSYS_TRACE(...) REXLOG_CAT_TRACE(_, __VA_ARGS__)
#define REXSYS_DEBUG(...) REXLOG_CAT_DEBUG(_, __VA_ARGS__)
#define REXSYS_INFO(...) REXLOG_CAT_INFO(_, __VA_ARGS__)
#define REXSYS_WARN(...) REXLOG_CAT_WARN(_, __VA_ARGS__)
#define REXSYS_ERROR(...) REXLOG_CAT_ERROR(_, __VA_ARGS__)
#define REXSYS_CRITICAL(...) REXLOG_CAT_CRITICAL(_, __VA_ARGS__)
