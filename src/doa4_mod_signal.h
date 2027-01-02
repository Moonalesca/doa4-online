// External mod bridge (doa4mods) <-> DOA4 Online signal & safety guard.
//
// Exposes two stable C-ABI functions from dead_or_alive_4.exe (implemented in src/doa4_mod_signal.cpp):
//   uint32_t doa4_recomp_online_flags(void);
//   void     doa4_recomp_set_external_mod_active(uint32_t active);
//
// Design constraints:
// - Zero impact when no external mod bridge is installed: one fast directory check once at DOA ONLINE start
//   (System32\winmm.dll returns false immediately), and lock-free atomic flag updates on the frame step.
// - DllMain-safe: winmm.dll proxies may call doa4_recomp_online_flags() and doa4_recomp_set_external_mod_active()
//   from DLL_PROCESS_ATTACH before dead_or_alive_4.exe's CRT initializes C++ dynamic statics or TLS guards.
//   Every state variable touched by those entry points is therefore namespace-scope `constinit std::atomic`
//   with zero heap allocations, zero CRT globals, and zero locks.
// - Pure & SDK-free: standalone host test runners compile src/retail/rpo_live.cpp directly without CMake or
//   src/doa4_mod_signal.cpp, so all C++ state and helpers live inline in this header.
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <string_view>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Stable C-ABI flag bits returned by doa4_recomp_online_flags().
// Pre-start bits (0x01..0x04) are valid even when called from winmm.dll::DllMain before WinMain.
// Runtime bits (0x08..0x40) update lock-free once DOA ONLINE starts and as the player navigates menus/rooms/matches.
inline constexpr uint32_t DOA4_ONLINE_FLAG_BUILD_ONLINE    = 0x01u;  // DOA ONLINE enabled for this build/launch
inline constexpr uint32_t DOA4_ONLINE_FLAG_SESSION_PROCESS = 0x02u;  // P2P netplay / record / replay session process
inline constexpr uint32_t DOA4_ONLINE_FLAG_NO_MODS         = 0x04u;  // DOA4_NO_MODS=1 or --no-doa4mods passed
inline constexpr uint32_t DOA4_ONLINE_FLAG_ONLINE_STARTED  = 0x08u;  // DOA ONLINE signed in and active
inline constexpr uint32_t DOA4_ONLINE_FLAG_IN_ONLINE_MENU  = 0x10u;  // Inside DOA ONLINE menus, lobby, room, or match
inline constexpr uint32_t DOA4_ONLINE_FLAG_IN_ONLINE_ROOM  = 0x20u;  // Inside a DOA ONLINE room
inline constexpr uint32_t DOA4_ONLINE_FLAG_IN_ONLINE_MATCH = 0x40u;  // Inside an active online match (DOA ONLINE or P2P)

namespace doa4::mod_signal {

inline constexpr const char* kOnlineBlockedText =
    "DOA ONLINE is disabled while doa4mods is loaded. Launch with DOA4_NO_MODS=1 (or --no-doa4mods) or remove "
    "winmm.dll to play online.";

static_assert(std::atomic<uint32_t>::is_always_lock_free, "mod_signal flags must be lock-free for DllMain safety");
static_assert(std::atomic<int32_t>::is_always_lock_free, "mod_signal state must be lock-free for DllMain safety");

inline constexpr uint32_t kPreStartCachedBit = 0x80000000u;

// All DllMain-reachable state lives in .bss/.data via constinit: zero dynamic initialization, zero TLS guards.
inline constinit std::atomic<uint32_t> g_prestart_cache{0u};
inline constinit std::atomic<uint32_t> g_runtime_flags{0u};
inline constinit std::atomic<uint32_t> g_presence_flags{0u};
inline constinit std::atomic<int32_t> g_external_mod_state{-1};   // -1 = unset, 0 = inactive, 1 = active
inline constinit std::atomic<int32_t> g_test_bridge_override{-1}; // host test seam only; always -1 in the game

constexpr bool IsBuildOnlineDefault() {
#if defined(DOA4_RPO_RELEASE) || defined(DOA4_RPO_TEST_BUILD)
  return true;
#else
  return false;
#endif
}

namespace detail {

template <typename CharT>
constexpr CharT ToLowerAscii(CharT c) {
  return (c >= CharT('A') && c <= CharT('Z')) ? static_cast<CharT>(c - CharT('A') + CharT('a')) : c;
}

template <typename CharT>
constexpr bool IsAsciiSpace(CharT c) {
  return c == CharT(' ') || c == CharT('\t') || c == CharT('\r') || c == CharT('\n');
}

template <typename CharT>
constexpr bool EqualsAscii(const CharT* s, size_t len, const char* lit, size_t lit_len) {
  if (len != lit_len) return false;
  for (size_t i = 0; i < len; ++i) {
    if (s[i] != static_cast<CharT>(lit[i])) return false;
  }
  return true;
}

template <typename CharT>
constexpr bool EqualsAsciiIgnoreCase(const CharT* s, size_t len, const char* lit, size_t lit_len) {
  if (len != lit_len) return false;
  for (size_t i = 0; i < len; ++i) {
    if (ToLowerAscii(s[i]) != ToLowerAscii(static_cast<CharT>(lit[i]))) return false;
  }
  return true;
}

template <typename CharT>
constexpr bool StartsWithAsciiIgnoreCase(const CharT* s, size_t len, const char* prefix, size_t prefix_len) {
  if (len < prefix_len) return false;
  for (size_t i = 0; i < prefix_len; ++i) {
    if (ToLowerAscii(s[i]) != ToLowerAscii(static_cast<CharT>(prefix[i]))) return false;
  }
  return true;
}

template <typename CharT>
constexpr bool IsTruthyFlagImpl(const CharT* s, size_t len) {
  return EqualsAsciiIgnoreCase(s, len, "1", 1) || EqualsAsciiIgnoreCase(s, len, "true", 4) ||
         EqualsAsciiIgnoreCase(s, len, "yes", 3) || EqualsAsciiIgnoreCase(s, len, "on", 2);
}

// Matches "--no-doa4mods" as a standalone whitespace-delimited (or double-quoted) argument token.
template <typename CharT>
constexpr bool HasNoModsArgImpl(const CharT* cmdline, size_t len) {
  size_t i = 0;
  while (i < len) {
    while (i < len && IsAsciiSpace(cmdline[i])) ++i;
    if (i >= len) break;
    const size_t start = i;
    bool in_quotes = false;
    while (i < len && (in_quotes || !IsAsciiSpace(cmdline[i]))) {
      if (cmdline[i] == CharT('"')) in_quotes = !in_quotes;
      ++i;
    }
    size_t tok_start = start;
    size_t tok_end = i;
    if (tok_end - tok_start >= 2 && cmdline[tok_start] == CharT('"') && cmdline[tok_end - 1] == CharT('"')) {
      ++tok_start;
      --tok_end;
    }
    if (EqualsAsciiIgnoreCase(cmdline + tok_start, tok_end - tok_start, "--no-doa4mods", 13)) {
      return true;
    }
  }
  return false;
}

// Matches an environment entry "NAME=VALUE" for a DOA4 netplay/session variable (DOA4_NP* except
// DOA4_NP_AFTER_SESSION, with a non-empty value).
template <typename CharT>
constexpr bool IsSessionEnvEntryImpl(const CharT* entry, size_t len) {
  size_t eq = 0;
  while (eq < len && entry[eq] != CharT('=')) ++eq;
  if (eq == 0 || eq >= len) return false;
  const size_t val_len = len - eq - 1;
  if (val_len == 0) return false;
  if (!StartsWithAsciiIgnoreCase(entry, eq, "DOA4_NP", 7)) return false;
  if (EqualsAsciiIgnoreCase(entry, eq, "DOA4_NP_AFTER_SESSION", 21)) return false;
  return true;
}

#ifdef _WIN32
inline bool IsPathSep(wchar_t c) { return c == L'\\' || c == L'/'; }

inline size_t DirPrefixLen(const wchar_t* path, size_t len) {
  while (len > 0 && !IsPathSep(path[len - 1])) --len;
  while (len > 0 && IsPathSep(path[len - 1])) --len;
  return len;
}

inline bool EqualPathsIgnoreCase(const wchar_t* a, size_t a_len, const wchar_t* b, size_t b_len) {
  if (a_len != b_len) return false;
  for (size_t i = 0; i < a_len; ++i) {
    wchar_t ca = IsPathSep(a[i]) ? L'\\' : ToLowerAscii(a[i]);
    wchar_t cb = IsPathSep(b[i]) ? L'\\' : ToLowerAscii(b[i]);
    if (ca != cb) return false;
  }
  return true;
}

inline bool ModuleImageSpan(HMODULE mod, uintptr_t* out_start, uintptr_t* out_end) {
  if (!mod) return false;
  const auto* base = reinterpret_cast<const uint8_t*>(mod);
  const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
  if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 || dos->e_lfanew > 0x100000) return false;
  const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
  if (nt->Signature != IMAGE_NT_SIGNATURE || nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) return false;
  const uint32_t size = nt->OptionalHeader.SizeOfImage;
  if (size < static_cast<uint32_t>(dos->e_lfanew) + sizeof(IMAGE_NT_HEADERS64)) return false;
  *out_start = reinterpret_cast<uintptr_t>(base);
  *out_end = *out_start + static_cast<uintptr_t>(size);
  return true;
}

// Returns true if `mod`'s PE import table resolves GetCommandLineW to an address inside [range_start, range_end).
// doa4mods's bridge.c::OwnContentOff() hooks GetCommandLineW in the IAT of the executable and SDK DLLs to append
// " --doa4_vanilla_only=true"; checking this proves bridge.c actually activated rather than standing down.
inline bool IsGetCommandLineHookedIntoRange(HMODULE mod, uintptr_t range_start, uintptr_t range_end) {
  uintptr_t mod_start = 0, mod_end = 0;
  if (!ModuleImageSpan(mod, &mod_start, &mod_end)) return false;
  const size_t mod_size = static_cast<size_t>(mod_end - mod_start);
  const auto* base = reinterpret_cast<const uint8_t*>(mod_start);
  const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
  const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
  const IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
  if (dir.VirtualAddress == 0 || dir.Size < sizeof(IMAGE_IMPORT_DESCRIPTOR)) return false;
  if (static_cast<size_t>(dir.VirtualAddress) + sizeof(IMAGE_IMPORT_DESCRIPTOR) > mod_size) return false;

  constexpr const char kTarget[] = "GetCommandLineW";
  constexpr size_t kTargetLen = sizeof(kTarget) - 1;

  for (size_t off = dir.VirtualAddress; off + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= mod_size;
       off += sizeof(IMAGE_IMPORT_DESCRIPTOR)) {
    const auto* desc = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + off);
    if (desc->Name == 0 && desc->FirstThunk == 0) break;
    if (desc->OriginalFirstThunk == 0 || desc->FirstThunk == 0) continue;
    size_t n_off = desc->OriginalFirstThunk;
    size_t t_off = desc->FirstThunk;
    while (n_off + sizeof(IMAGE_THUNK_DATA64) <= mod_size && t_off + sizeof(IMAGE_THUNK_DATA64) <= mod_size) {
      const auto* n = reinterpret_cast<const IMAGE_THUNK_DATA64*>(base + n_off);
      const auto* t = reinterpret_cast<const IMAGE_THUNK_DATA64*>(base + t_off);
      if (n->u1.AddressOfData == 0) break;
      if ((n->u1.Ordinal & IMAGE_ORDINAL_FLAG64) == 0) {
        const uint64_t name_rva = n->u1.AddressOfData + 2u;
        if (name_rva + kTargetLen + 1u <= mod_size) {
          const auto* sym = reinterpret_cast<const char*>(base + static_cast<size_t>(name_rva));
          if (EqualsAscii(sym, kTargetLen, kTarget, kTargetLen) && sym[kTargetLen] == '\0') {
            const uintptr_t fn = static_cast<uintptr_t>(t->u1.Function);
            if (fn >= range_start && fn < range_end) return true;
          }
        }
      }
      n_off += sizeof(IMAGE_THUNK_DATA64);
      t_off += sizeof(IMAGE_THUNK_DATA64);
    }
  }
  return false;
}

inline bool DetectExternalModBridgeWin32() {
  HMODULE winmm = ::GetModuleHandleW(L"winmm.dll");
  if (!winmm) return false;

  wchar_t exe_path[4096]{};
  const DWORD exe_len = ::GetModuleFileNameW(nullptr, exe_path, static_cast<DWORD>(std::size(exe_path)));
  if (exe_len == 0 || exe_len >= std::size(exe_path)) return false;

  wchar_t winmm_path[4096]{};
  const DWORD winmm_len = ::GetModuleFileNameW(winmm, winmm_path, static_cast<DWORD>(std::size(winmm_path)));
  if (winmm_len == 0 || winmm_len >= std::size(winmm_path)) return false;

  // Fast path for normal players: System32\winmm.dll is not in dead_or_alive_4.exe's directory.
  const size_t exe_dir_len = DirPrefixLen(exe_path, exe_len);
  const size_t winmm_dir_len = DirPrefixLen(winmm_path, winmm_len);
  if (exe_dir_len == 0 || !EqualPathsIgnoreCase(exe_path, exe_dir_len, winmm_path, winmm_dir_len)) {
    return false;
  }

  // Confirm doa4mods\doa4mods.bin exists beside the executable (avoids false positives on unrelated winmm proxies).
  constexpr wchar_t kSuffix[] = L"\\doa4mods\\doa4mods.bin";
  constexpr size_t kSuffixLen = std::size(kSuffix) - 1;
  if (exe_dir_len + kSuffixLen + 1 >= std::size(exe_path)) return false;
  wchar_t bin_path[4096]{};
  for (size_t i = 0; i < exe_dir_len; ++i) bin_path[i] = exe_path[i];
  for (size_t i = 0; i <= kSuffixLen; ++i) bin_path[exe_dir_len + i] = kSuffix[i];
  const DWORD attr = ::GetFileAttributesW(bin_path);
  if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) != 0) return false;

  // Verify bridge.c actually activated (rather than standing down cleanly).
  uintptr_t winmm_start = 0, winmm_end = 0;
  if (!ModuleImageSpan(winmm, &winmm_start, &winmm_end)) return false;
  const wchar_t* const modules[] = {nullptr, L"rexapp.dll", L"rexbase.dll", L"rexui.dll", L"SDL3.dll"};
  for (const wchar_t* name : modules) {
    if (HMODULE m = ::GetModuleHandleW(name)) {
      if (IsGetCommandLineHookedIntoRange(m, winmm_start, winmm_end)) return true;
    }
  }
  return false;
}
#endif

}  // namespace detail

constexpr bool IsTruthyFlag(std::string_view v) { return detail::IsTruthyFlagImpl(v.data(), v.size()); }

constexpr bool HasNoModsArg(std::string_view cmdline) { return detail::HasNoModsArgImpl(cmdline.data(), cmdline.size()); }

constexpr bool IsSessionEnvEntry(std::string_view entry) {
  return detail::IsSessionEnvEntryImpl(entry.data(), entry.size());
}

// Pure pre-start flag computation (matches rp_switch.cpp's DOA4_RP mode default rules).
constexpr uint32_t ComputePreStartFlags(bool build_default_online, std::string_view rp_env, bool session_env,
                                        std::string_view no_mods_env, std::string_view cmdline) {
  uint32_t flags = 0u;
  if (rp_env == "online" || (rp_env.empty() && build_default_online)) {
    flags |= DOA4_ONLINE_FLAG_BUILD_ONLINE;
  }
  if (session_env) {
    flags |= DOA4_ONLINE_FLAG_SESSION_PROCESS;
  }
  if (IsTruthyFlag(no_mods_env) || HasNoModsArg(cmdline)) {
    flags |= DOA4_ONLINE_FLAG_NO_MODS;
  }
  return flags;
}

// DllMain-safe uncached read of the process's pre-start flags.
inline uint32_t ReadPreStartFlagsUncached() {
#ifdef _WIN32
  uint32_t flags = 0u;

  wchar_t rp_buf[32]{};
  const DWORD rp_n = ::GetEnvironmentVariableW(L"DOA4_RP", rp_buf, static_cast<DWORD>(std::size(rp_buf)));
  const bool rp_empty = (rp_n == 0);
  const bool rp_online =
      (rp_n > 0 && rp_n < std::size(rp_buf) && detail::EqualsAscii(rp_buf, rp_n, "online", 6));
  if (rp_online || (rp_empty && IsBuildOnlineDefault())) {
    flags |= DOA4_ONLINE_FLAG_BUILD_ONLINE;
  }

  if (wchar_t* all = ::GetEnvironmentStringsW()) {
    for (const wchar_t* p = all; *p != L'\0';) {
      size_t len = 0;
      while (p[len] != L'\0') ++len;
      if (detail::IsSessionEnvEntryImpl(p, len)) {
        flags |= DOA4_ONLINE_FLAG_SESSION_PROCESS;
        break;
      }
      p += len + 1;
    }
    ::FreeEnvironmentStringsW(all);
  }

  wchar_t no_mods_buf[32]{};
  const DWORD nm_n =
      ::GetEnvironmentVariableW(L"DOA4_NO_MODS", no_mods_buf, static_cast<DWORD>(std::size(no_mods_buf)));
  bool no_mods = (nm_n > 0 && nm_n < std::size(no_mods_buf) && detail::IsTruthyFlagImpl(no_mods_buf, nm_n));
  if (!no_mods) {
    if (const wchar_t* cmd = ::GetCommandLineW()) {
      size_t cmd_len = 0;
      while (cmd[cmd_len] != L'\0') ++cmd_len;
      no_mods = detail::HasNoModsArgImpl(cmd, cmd_len);
    }
  }
  if (no_mods) {
    flags |= DOA4_ONLINE_FLAG_NO_MODS;
  }
  return flags;
#else
  const auto env_sv = [](const char* name) -> std::string_view {
    const char* v = std::getenv(name);
    return v ? std::string_view(v) : std::string_view{};
  };
  const bool session_env = !env_sv("DOA4_NP").empty() || !env_sv("DOA4_NP_HANDOFF").empty() ||
                           !env_sv("DOA4_NP_DIR").empty() || !env_sv("DOA4_NP_REC").empty() ||
                           !env_sv("DOA4_NP_SCRIPT").empty();
  return ComputePreStartFlags(IsBuildOnlineDefault(), env_sv("DOA4_RP"), session_env, env_sv("DOA4_NO_MODS"), {});
#endif
}

inline uint32_t ReadPreStartFlags() {
  const uint32_t cached = g_prestart_cache.load(std::memory_order_acquire);
  if ((cached & kPreStartCachedBit) != 0u) {
    return cached & ~kPreStartCachedBit;
  }
  const uint32_t computed = ReadPreStartFlagsUncached();
  g_prestart_cache.store(computed | kPreStartCachedBit, std::memory_order_release);
  return computed;
}

inline void UpdateRuntimeFlags(bool session_process, bool online_started, bool in_online_menu, bool in_online_room,
                               bool in_online_match) {
  uint32_t bits = 0u;
  if (session_process) bits |= DOA4_ONLINE_FLAG_SESSION_PROCESS;
  if (online_started) bits |= DOA4_ONLINE_FLAG_ONLINE_STARTED;
  if (in_online_menu || in_online_room) bits |= DOA4_ONLINE_FLAG_IN_ONLINE_MENU;
  if (in_online_room) bits |= DOA4_ONLINE_FLAG_IN_ONLINE_ROOM;
  if (in_online_match) bits |= DOA4_ONLINE_FLAG_IN_ONLINE_MATCH;
  g_runtime_flags.store(bits, std::memory_order_release);
}

inline void UpdatePresenceFlags(bool in_online_menu, bool in_online_match) {
  uint32_t bits = 0u;
  if (in_online_menu || in_online_match) bits |= DOA4_ONLINE_FLAG_IN_ONLINE_MENU;
  if (in_online_match) bits |= DOA4_ONLINE_FLAG_IN_ONLINE_MATCH;
  g_presence_flags.store(bits, std::memory_order_release);
}

inline uint32_t QueryOnlineFlags() {
  return ReadPreStartFlags() | g_runtime_flags.load(std::memory_order_acquire) |
         g_presence_flags.load(std::memory_order_acquire);
}

inline void SetExternalModActive(bool active) {
  g_external_mod_state.store(active ? 1 : 0, std::memory_order_release);
}

inline bool ExternalModBridgeActive() {
  const int32_t test_override = g_test_bridge_override.load(std::memory_order_acquire);
  if (test_override >= 0) return test_override != 0;
  const int32_t explicit_state = g_external_mod_state.load(std::memory_order_acquire);
  if (explicit_state >= 0) return explicit_state != 0;
#ifdef _WIN32
  return detail::DetectExternalModBridgeWin32();
#else
  return false;
#endif
}

inline void SetExternalModBridgeForTest(std::optional<bool> active) {
  g_test_bridge_override.store(active ? (*active ? 1 : 0) : -1, std::memory_order_release);
}

inline void ResetForTest() {
  g_prestart_cache.store(0u, std::memory_order_release);
  g_runtime_flags.store(0u, std::memory_order_release);
  g_presence_flags.store(0u, std::memory_order_release);
  g_external_mod_state.store(-1, std::memory_order_release);
  g_test_bridge_override.store(-1, std::memory_order_release);
}

}  // namespace doa4::mod_signal
