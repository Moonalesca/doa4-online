// dead_or_alive_4 - ReXGlue Recompiled Project

#include "generated/default/dead_or_alive_4_init.h"

#include "dead_or_alive_4_app.h"

static int DeadOrAlive4Main(DeadOrAlive4App& app, const rex::CLIArgList& args) {
  if (app.Init(args)) {
    while (app.NeedsSetup() && app.RunFrame()) {
    }
    if (!rex::app::IsShutdownRequested() && app.LaunchTitle()) {
      app.Run();
    }
  }
  return app.Shutdown();
}

REX_TITLE_APP_MAIN(DeadOrAlive4App, DeadOrAlive4Main)
