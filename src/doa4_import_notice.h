// Start-up outdated imported costumes/stages notice: pure local check matching Esc -> Extras's re-import checks.
// Shown on the title screen while PRESS START is drawn (sharing the title notice box with doa4_update_notice),
// controlled by doa4_import_update_notice, and active on all platforms including RecompLauncher and dev builds.
// Pure C++ (no SDK, no ImGui, no Windows headers): host-tested in tests/host/import_notice_host_test.cpp.

#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace doa4::import_notice {

// Which already-imported content sets on disk are older than the running build's converter/importer.
struct Outdated {
  bool doax2_suits = false;        // doax2_suits converter != suitconv::kConverterWord
  bool doax2_accessories = false;  // existing doax2_accessories manifest converter != suitconv::kConverterWord
  bool doa2u_costumes = false;     // costumes/doa2u older library_version or conversion_version (none waiting)
  bool doa2u_stages = false;       // installed stages/doa2u older or incomplete (none waiting, not custom)
  bool doa3_costumes = false;      // costumes/doa3 older library_version or conversion_version (none waiting)

  bool Any() const {
    return doax2_suits || doax2_accessories || doa2u_costumes || doa2u_stages || doa3_costumes;
  }
  bool operator==(const Outdated&) const = default;
};

struct Inputs {
  bool check_doax2 = true;
  std::string_view suits_converter;           // suits_status_.converter (empty = none parsed)
  bool suits_waiting = false;                 // swap problem or finished DOAX2 import waiting for restart
  std::string_view accessories_converter;     // ReadAccessoriesConverter(user_data) (empty = absent/unparsed)
  std::string_view expected_doax2_converter;  // suitconv::kConverterWord

  bool check_doa2u_and_doa3 = true;           // doa2u_import::kWindows (Windows & Linux)
  bool doa2u_costumes_outdated = false;       // ReadSection: !reimport_note.empty() && !costumes_wait
  bool doa2u_stages_outdated = false;         // ReadSection: (kOlder || kIncomplete) && !stages_wait
  bool doa3_costumes_outdated = false;        // doa3_import::ReimportNote non-empty && !doa3_waiting
};

// Whether the start-up import notice runs for this launch.
bool EnabledAtStart(bool enabled, bool session_relaunch, bool lobby, bool vanilla);

// Reduces the collected local checks to the outdated flags.
Outdated Evaluate(const Inputs& in);

// Concise single-line title text: "Re-import available: DOAX2 swimsuits, DOA2U stages" (empty when !outdated.Any()).
std::string DisplayText(const Outdated& outdated);

// Reads the `converter <word>` header from <user_data>/doax2_accessories/manifest.txt (at most 4096 bytes).
// Returns "" when absent, unreadable, wrong header, or malformed. Never throws.
std::string ReadAccessoriesConverter(const std::filesystem::path& user_data);

// Test seam parser for DOA4_TEST_IMPORT_NOTICE (comma-separated: none, all, doax2, doax2_acc, doa2u_costumes,
// doa2u_stages, doa3). Returns nullopt on empty or unrecognized input.
std::optional<Outdated> ParseTestOverride(std::string_view value);

}  // namespace doa4::import_notice
