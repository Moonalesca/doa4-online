// The game's side of the DOA2U importer download (importer download plan, Task 4): the pin compiled in from
// doa2u_importer_pin.txt (CMakeLists.txt turns its seven keys into DOA4_DOA2U_PIN_* definitions, ruling P1), whether
// this exe is a release (P2), and the real GET, SHA-256 and unpack behind GetDeps. Game target only: the host tests
// pass their own fakes through GetDeps and never compile this file.

#include <optional>
#include <string_view>

#include "doa4_doa2u_importer_get.h"
#include "doa4_doa2u_importer_unpack.h"
#include "doa4_updater.h"
#include "net/np_rules.h"

#if !defined(DOA4_RELEASE_TAG)
#error "doa4_doa2u_importer_game.cpp needs DOA4_RELEASE_TAG (CMakeLists.txt)"
#endif

// CMake defines all seven or none (it refuses a pin file that lacks a key).
#if defined(DOA4_DOA2U_PIN_SHA256)
#if !defined(DOA4_DOA2U_PIN_NAME) || !defined(DOA4_DOA2U_PIN_CONTENT_ID) || !defined(DOA4_DOA2U_PIN_ZIP_BYTES) || \
    !defined(DOA4_DOA2U_PIN_UNPACKED_BYTES) || !defined(DOA4_DOA2U_PIN_FILES) || !defined(DOA4_DOA2U_PIN_LIBRARY_VERSION)
#error "doa2u_importer_pin.txt: DOA4_DOA2U_PIN_SHA256 is defined without the other six pin definitions"
#endif
static_assert(sizeof(DOA4_DOA2U_PIN_SHA256) == 65, "doa2u_importer_pin.txt: sha256 must be 64 hex digits");
static_assert(sizeof(DOA4_DOA2U_PIN_CONTENT_ID) == 65, "doa2u_importer_pin.txt: content_id must be 64 hex digits");
// T4-m1: the name reaches a file path (doa2u_download/<name>.part) and the download URL; a local release-tag build
// skips CI's --check-pin, so the compiler checks its shape: DOA2U-importer-<content_id's first 12>.zip, 31 characters.
namespace doa4::doa2u_importer::pin_check {
inline constexpr std::string_view kName = DOA4_DOA2U_PIN_NAME;
inline constexpr std::string_view kContentId = DOA4_DOA2U_PIN_CONTENT_ID;
inline constexpr std::string_view kSha256 = DOA4_DOA2U_PIN_SHA256;
// Task 6a review r1: sha256 and content_id are compared with lower-case hex (the SHA-256 the game computes, the
// marker's content_id) and content_id's first 12 reach a file name; 64 lower-case hex digits and nothing else.
constexpr bool IsLowerHex64(std::string_view s) {
  if (s.size() != 64) return false;
  for (const char c : s) {
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
  }
  return true;
}
}  // namespace doa4::doa2u_importer::pin_check
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(doa4::doa2u_importer::pin_check::kSha256),
              "doa2u_importer_pin.txt: sha256 must be 64 lower-case hex digits");
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(doa4::doa2u_importer::pin_check::kContentId),
              "doa2u_importer_pin.txt: content_id must be 64 lower-case hex digits");
static_assert(doa4::doa2u_importer::pin_check::kName.size() == 31,
              "doa2u_importer_pin.txt: name must be 31 characters (DOA2U-importer-<12 hex>.zip)");
static_assert(doa4::doa2u_importer::pin_check::kName.substr(0, 15) == "DOA2U-importer-",
              "doa2u_importer_pin.txt: name must start with DOA2U-importer- (this case)");
static_assert(doa4::doa2u_importer::pin_check::kName.size() >= 4 &&
                  doa4::doa2u_importer::pin_check::kName.substr(doa4::doa2u_importer::pin_check::kName.size() - 4) ==
                      ".zip",
              "doa2u_importer_pin.txt: name must end with .zip");
static_assert(doa4::doa2u_importer::pin_check::kName.size() == 31 &&
                  doa4::doa2u_importer::pin_check::kName.substr(15, 12) ==
                      doa4::doa2u_importer::pin_check::kContentId.substr(0, 12),
              "doa2u_importer_pin.txt: name's 12 id characters must be content_id's first 12");
#endif

namespace doa4::doa2u_importer {

std::optional<Pin> BuiltInPin() {
#if defined(DOA4_DOA2U_PIN_SHA256)
  Pin pin;
  pin.name = DOA4_DOA2U_PIN_NAME;
  pin.sha256 = DOA4_DOA2U_PIN_SHA256;
  pin.zip_bytes = DOA4_DOA2U_PIN_ZIP_BYTES;
  pin.unpacked_bytes = DOA4_DOA2U_PIN_UNPACKED_BYTES;
  pin.files = DOA4_DOA2U_PIN_FILES;
  pin.content_id = DOA4_DOA2U_PIN_CONTENT_ID;
  pin.library_version = DOA4_DOA2U_PIN_LIBRARY_VERSION;
  return pin;
#else
  return std::nullopt;  // no doa2u_importer_pin.txt at configure time: a self-built game, never downloads
#endif
}

std::optional<Pin> GameReleasePin() {
  if (np::rules::IsDevBuild(DOA4_RELEASE_TAG)) return std::nullopt;  // P2: a self-built exe ("dev") has no pin
  return BuiltInPin();
}

GetDeps GameDeps() {
  const updater::Env env = updater::GameEnv();
  GetDeps deps;
  deps.get = env.get;
  deps.sha256 = updater::Sha256File;
  deps.unpack = UnpackImporter;
  deps.repo = env.repo;
  deps.tag = env.current;
  return deps;
}

}  // namespace doa4::doa2u_importer
