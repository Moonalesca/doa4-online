#pragma once

#include <rex/cli.h>

namespace doa4::costume_probe {

// Returns true when CLI args request the headless costume probe server
// (`--costume-probe-server`). Must be checked before constructing DeadOrAlive4App.
bool IsProbeServerMode(const rex::CLIArgList& args);

// Runs the persistent binary-framed costume probe server over stdin/stdout and
// returns the process exit code (0 on clean shutdown).
int RunServer(const rex::CLIArgList& args);

}  // namespace doa4::costume_probe
