// Host test for the external mod bridge (doa4mods) <-> DOA4 Online signal & guard
// (src/doa4_mod_signal.h, src/doa4_mod_signal.cpp). Built and run by run_mod_signal_test.bat.

#include "../../src/doa4_mod_signal.h"

#include <cstdint>
#include <cstdio>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::mod_signal;

extern "C" {
uint32_t doa4_recomp_online_flags(void);
void doa4_recomp_set_external_mod_active(uint32_t active);
}

int main() {
  {  // Pure pre-start flag rules
    CHECK(ComputePreStartFlags(false, "", false, "", "") == 0u);
    CHECK(ComputePreStartFlags(true, "", false, "", "") == DOA4_ONLINE_FLAG_BUILD_ONLINE);
    CHECK(ComputePreStartFlags(true, "off", false, "", "") == 0u);
    CHECK(ComputePreStartFlags(true, "log", false, "", "") == 0u);
    CHECK(ComputePreStartFlags(true, "on", false, "", "") == 0u);
    CHECK(ComputePreStartFlags(false, "online", false, "", "") == DOA4_ONLINE_FLAG_BUILD_ONLINE);
    CHECK(ComputePreStartFlags(true, "ONLINE", false, "", "") == 0u);  // rp_switch.cpp is exact lowercase "online"

    // Session env bit
    CHECK(ComputePreStartFlags(true, "", true, "", "") ==
          (DOA4_ONLINE_FLAG_BUILD_ONLINE | DOA4_ONLINE_FLAG_SESSION_PROCESS));

    // DOA4_NO_MODS env values
    for (const char* v : {"1", "true", "TRUE", "yes", "Yes", "on", "ON"}) {
      CHECK(IsTruthyFlag(v));
      CHECK((ComputePreStartFlags(false, "", false, v, "") & DOA4_ONLINE_FLAG_NO_MODS) != 0u);
    }
    for (const char* v : {"", "0", "false", "no", "off", "2", "10", "true1"}) {
      CHECK(!IsTruthyFlag(v));
      CHECK((ComputePreStartFlags(false, "", false, v, "") & DOA4_ONLINE_FLAG_NO_MODS) == 0u);
    }

    // --no-doa4mods exact token matching (never matches prefixes/suffixes or filenames)
    CHECK(HasNoModsArg("dead_or_alive_4.exe --no-doa4mods"));
    CHECK(HasNoModsArg("\"C:\\Program Files\\DOA4\\dead_or_alive_4.exe\" --no-doa4mods"));
    CHECK(HasNoModsArg("dead_or_alive_4.exe \"--no-doa4mods\" --fullscreen"));
    CHECK(HasNoModsArg("dead_or_alive_4.exe --NO-DOA4MODS"));
    CHECK(HasNoModsArg("--no-doa4mods"));
    CHECK(!HasNoModsArg("dead_or_alive_4.exe"));
    CHECK(!HasNoModsArg("dead_or_alive_4.exe --no-doa4mods-extra"));
    CHECK(!HasNoModsArg("dead_or_alive_4.exe --foo--no-doa4mods"));
    CHECK(!HasNoModsArg("C:\\--no-doa4mods\\dead_or_alive_4.exe"));
    CHECK(!HasNoModsArg("dead_or_alive_4.exe --doa4_vanilla_only=true"));
    CHECK((ComputePreStartFlags(true, "", false, "", "dead_or_alive_4.exe --no-doa4mods") &
           (DOA4_ONLINE_FLAG_BUILD_ONLINE | DOA4_ONLINE_FLAG_NO_MODS)) ==
          (DOA4_ONLINE_FLAG_BUILD_ONLINE | DOA4_ONLINE_FLAG_NO_MODS));
  }

  {  // Session environment entry matching (DOA4_NP* except DOA4_NP_AFTER_SESSION, non-empty value)
    CHECK(IsSessionEnvEntry("DOA4_NP=record"));
    CHECK(IsSessionEnvEntry("DOA4_NP=replay"));
    CHECK(IsSessionEnvEntry("DOA4_NP_HANDOFF=C:\\temp\\handoff.txt"));
    CHECK(IsSessionEnvEntry("doa4_np_dir=C:\\temp\\run"));
    CHECK(!IsSessionEnvEntry("DOA4_NP_AFTER_SESSION=1"));
    CHECK(!IsSessionEnvEntry("doa4_np_after_session=1"));
    CHECK(!IsSessionEnvEntry("DOA4_NP="));
    CHECK(!IsSessionEnvEntry("DOA4_NP_HANDOFF="));
    CHECK(!IsSessionEnvEntry("DOA4_RP=online"));
    CHECK(!IsSessionEnvEntry("OTHER_DOA4_NP=1"));
    CHECK(!IsSessionEnvEntry("DOA4_NP"));
  }

  {  // Runtime + presence flags and C-ABI functions
    ResetForTest();
    CHECK(!ExternalModBridgeActive());  // normal host test process has no local winmm.dll / doa4mods.bin

    const uint32_t base = doa4_recomp_online_flags();
    CHECK((base & (DOA4_ONLINE_FLAG_ONLINE_STARTED | DOA4_ONLINE_FLAG_IN_ONLINE_MENU |
                   DOA4_ONLINE_FLAG_IN_ONLINE_ROOM | DOA4_ONLINE_FLAG_IN_ONLINE_MATCH)) == 0u);

    UpdateRuntimeFlags(false, true, false, false, false);
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_ONLINE_STARTED) != 0u);
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_IN_ONLINE_MENU) == 0u);

    // Presence signals DOA ONLINE lobby menu immediately
    UpdatePresenceFlags(true, false);
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_IN_ONLINE_MENU) != 0u);
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_IN_ONLINE_MATCH) == 0u);

    // Room implies menu
    UpdatePresenceFlags(false, false);
    UpdateRuntimeFlags(false, true, false, true, false);
    CHECK((doa4_recomp_online_flags() & (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_ROOM)) ==
          (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_ROOM));
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_IN_ONLINE_MATCH) == 0u);

    // Match
    UpdateRuntimeFlags(false, true, true, true, true);
    CHECK((doa4_recomp_online_flags() & DOA4_ONLINE_FLAG_IN_ONLINE_MATCH) != 0u);

    // Returning offline clears runtime bits
    UpdateRuntimeFlags(false, true, false, false, false);
    CHECK((doa4_recomp_online_flags() &
           (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_ROOM | DOA4_ONLINE_FLAG_IN_ONLINE_MATCH)) ==
          0u);

    // Explicit setter from bridge.c
    doa4_recomp_set_external_mod_active(1u);
    CHECK(ExternalModBridgeActive());
    doa4_recomp_set_external_mod_active(0u);
    CHECK(!ExternalModBridgeActive());

    // Test override takes precedence over explicit state
    SetExternalModBridgeForTest(true);
    CHECK(ExternalModBridgeActive());
    SetExternalModBridgeForTest(false);
    doa4_recomp_set_external_mod_active(1u);
    CHECK(!ExternalModBridgeActive());
    SetExternalModBridgeForTest(std::nullopt);
    CHECK(ExternalModBridgeActive());
    ResetForTest();
    CHECK(!ExternalModBridgeActive());
  }

#ifdef _WIN32
  {  // Verify PE exports resolve dynamically via GetProcAddress(GetModuleHandleW(NULL), ...),
     // exactly how doa4mods's winmm.dll queries dead_or_alive_4.exe.
    using FlagsFn = uint32_t(__cdecl*)(void);
    using SetModFn = void(__cdecl*)(uint32_t);
    HMODULE self = ::GetModuleHandleW(nullptr);
    auto* flags_fn = reinterpret_cast<FlagsFn>(::GetProcAddress(self, "doa4_recomp_online_flags"));
    auto* set_mod_fn = reinterpret_cast<SetModFn>(::GetProcAddress(self, "doa4_recomp_set_external_mod_active"));
    CHECK(flags_fn != nullptr);
    CHECK(set_mod_fn != nullptr);
    if (flags_fn && set_mod_fn) {
      ResetForTest();
      set_mod_fn(1u);
      CHECK(ExternalModBridgeActive());
      set_mod_fn(0u);
      CHECK(!ExternalModBridgeActive());
      UpdateRuntimeFlags(false, true, true, false, false);
      CHECK((flags_fn() & (DOA4_ONLINE_FLAG_ONLINE_STARTED | DOA4_ONLINE_FLAG_IN_ONLINE_MENU)) ==
            (DOA4_ONLINE_FLAG_ONLINE_STARTED | DOA4_ONLINE_FLAG_IN_ONLINE_MENU));
      ResetForTest();
    }

    // Verify Win32 environment reading via ReadPreStartFlags()
    ::SetEnvironmentVariableW(L"DOA4_RP", L"online");
    ::SetEnvironmentVariableW(L"DOA4_NO_MODS", L"1");
    ::SetEnvironmentVariableW(L"DOA4_NP_HANDOFF", L"C:\\temp\\h.txt");
    ResetForTest();
    const uint32_t env_flags = doa4_recomp_online_flags();
    CHECK((env_flags & DOA4_ONLINE_FLAG_BUILD_ONLINE) != 0u);
    CHECK((env_flags & DOA4_ONLINE_FLAG_SESSION_PROCESS) != 0u);
    CHECK((env_flags & DOA4_ONLINE_FLAG_NO_MODS) != 0u);

    // Cache holds until ResetForTest(); clearing env + resetting clears the bits
    ::SetEnvironmentVariableW(L"DOA4_RP", L"off");
    ::SetEnvironmentVariableW(L"DOA4_NO_MODS", nullptr);
    ::SetEnvironmentVariableW(L"DOA4_NP_HANDOFF", nullptr);
    ::SetEnvironmentVariableW(L"DOA4_NP_AFTER_SESSION", L"1");
    ResetForTest();
    const uint32_t cleared_flags = doa4_recomp_online_flags();
    CHECK((cleared_flags & DOA4_ONLINE_FLAG_BUILD_ONLINE) == 0u);
    CHECK((cleared_flags & DOA4_ONLINE_FLAG_SESSION_PROCESS) == 0u);
    CHECK((cleared_flags & DOA4_ONLINE_FLAG_NO_MODS) == 0u);
    ::SetEnvironmentVariableW(L"DOA4_RP", nullptr);
    ::SetEnvironmentVariableW(L"DOA4_NP_AFTER_SESSION", nullptr);
    ResetForTest();
  }
#endif

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
