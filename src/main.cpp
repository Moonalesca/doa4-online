// dead_or_alive_4 - ReXGlue Recompiled Project

#include <cstdlib>

#include "generated/default/dead_or_alive_4_init.h"

#include "dead_or_alive_4_app.h"
#include "doa4_costume_probe.h"

static int DeadOrAlive4Main(DeadOrAlive4App& app, const rex::CLIArgList& args) {
#if defined(_WIN32)
  // Enable CheapPhysicalProtect by default for DOA4 (avoids per-frame VirtualProtect/TLB
  // shootdowns on dynamic VB locks); callers can still opt out via REX_CHEAP_PHYSICAL_PROTECT=0.
  char* env = nullptr;
  size_t len = 0;
  const bool has_env = (_dupenv_s(&env, &len, "REX_CHEAP_PHYSICAL_PROTECT") == 0) && env != nullptr;
  std::free(env);
  if (!has_env) {
    _putenv_s("REX_CHEAP_PHYSICAL_PROTECT", "1");
  }
#endif
  if (app.Init(args)) {
    while (app.NeedsSetup() && app.RunFrame()) {
    }
    if (!rex::app::IsShutdownRequested() && app.LaunchTitle()) {
      app.Run();
    }
  }
  return app.Shutdown();
}

static int DeadOrAlive4Entry(const ::rex::CLIArgList& args) {
  if (doa4::costume_probe::IsProbeServerMode(args)) {
    return doa4::costume_probe::RunServer(args);
  }
  DeadOrAlive4App rex_app;
  return DeadOrAlive4Main(rex_app, args);
}

REX_DETAIL_ENTRY_POINTS(DeadOrAlive4Entry)
