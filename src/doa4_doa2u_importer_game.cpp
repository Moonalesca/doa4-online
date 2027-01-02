// The game's side of the DOA2U importer download (importer download plan, Task 4): the pin compiled in from
// doa2u_importer_pin.txt (CMakeLists.txt turns its seven keys into DOA4_DOA2U_PIN_* definitions, ruling P1), whether
// this exe is a release (P2), and the real GET, SHA-256 and unpack behind GetDeps. The upscaler's pin the same way, from
// doa2u_upscaler_pin.txt as DOA4_UPSCALER_PIN_*. Game target only: the host tests pass their own fakes through GetDeps
// and never compile this file.

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string_view>

#include "doa4_doa2u_importer_get.h"
#include "doa4_doa2u_importer_unpack.h"
#include "doa4_updater.h"
#include "net/np_rules.h"

#if !defined(DOA4_RELEASE_TAG)
#error "doa4_doa2u_importer_game.cpp needs DOA4_RELEASE_TAG (CMakeLists.txt)"
#endif

namespace doa4::doa2u_importer::pin_check {
// Task 6a review r1: sha256 and content_id are compared with lower-case hex (the SHA-256 the game computes, the
// marker's content_id) and content_id's first 12 reach a file name; 64 lower-case hex digits and nothing else.
constexpr bool IsLowerHex64(std::string_view s) {
  if (s.size() != 64) return false;
  for (const char c : s) {
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
  }
  return true;
}
// <stem><content_id's first 12>.zip
constexpr bool IsNamed(std::string_view name, std::string_view stem, std::string_view cid) {
  return name.size() == stem.size() + 16 && name.substr(0, stem.size()) == stem && name.substr(stem.size(), 12) == cid.substr(0, 12) &&
         name.substr(stem.size() + 12) == ".zip";
}
}  // namespace doa4::doa2u_importer::pin_check

// CMake defines all seven or none (it refuses a pin file that lacks a key).
#if defined(DOA4_DOA2U_PIN_SHA256)
#if !defined(DOA4_DOA2U_PIN_NAME) || !defined(DOA4_DOA2U_PIN_CONTENT_ID) || !defined(DOA4_DOA2U_PIN_ZIP_BYTES) || \
    !defined(DOA4_DOA2U_PIN_UNPACKED_BYTES) || !defined(DOA4_DOA2U_PIN_FILES) || !defined(DOA4_DOA2U_PIN_LIBRARY_VERSION)
#error "doa2u_importer_pin.txt: DOA4_DOA2U_PIN_SHA256 is defined without the other six pin definitions"
#endif
// CMake reads these three from tools/doa2u_importer and tools/doa3_importer (data/version.json, and expected_stages.json for
// the stages) when there is a pin file.
#if !defined(DOA4_DOA2U_CONVERSION_VERSION) || !defined(DOA4_DOA3_CONVERSION_VERSION) || !defined(DOA4_DOA2U_STAGES_VERSION)
#error "DOA4_DOA2U_PIN_SHA256 is defined without the importers' versions (CMakeLists.txt)"
#endif
static_assert(sizeof(DOA4_DOA2U_PIN_SHA256) == 65, "doa2u_importer_pin.txt: sha256 must be 64 hex digits");
static_assert(sizeof(DOA4_DOA2U_PIN_CONTENT_ID) == 65, "doa2u_importer_pin.txt: content_id must be 64 hex digits");
// T4-m1: the name reaches a file path (doa2u_download/<name>.part) and the download URL; a local release-tag build
// skips CI's --check-pin, so the compiler checks its shape: DOA2U-importer-<content_id's first 12>.zip.
namespace doa4::doa2u_importer::pin_check {
inline constexpr std::string_view kName = DOA4_DOA2U_PIN_NAME;
inline constexpr std::string_view kContentId = DOA4_DOA2U_PIN_CONTENT_ID;
inline constexpr std::string_view kSha256 = DOA4_DOA2U_PIN_SHA256;
}  // namespace doa4::doa2u_importer::pin_check
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(doa4::doa2u_importer::pin_check::kSha256),
              "doa2u_importer_pin.txt: sha256 must be 64 lower-case hex digits");
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(doa4::doa2u_importer::pin_check::kContentId),
              "doa2u_importer_pin.txt: content_id must be 64 lower-case hex digits");
static_assert(doa4::doa2u_importer::pin_check::IsNamed(doa4::doa2u_importer::pin_check::kName, "DOA2U-importer-",
                                                       doa4::doa2u_importer::pin_check::kContentId) ||
                  doa4::doa2u_importer::pin_check::IsNamed(doa4::doa2u_importer::pin_check::kName, "DOA2U-importer-linux-",
                                                           doa4::doa2u_importer::pin_check::kContentId),
              "doa2u_importer_pin.txt: name must be DOA2U-importer-[linux-]<12 hex of content_id>.zip");
#endif

#if defined(DOA4_UPSCALER_PIN_SHA256)
#if !defined(DOA4_UPSCALER_PIN_NAME) || !defined(DOA4_UPSCALER_PIN_CONTENT_ID) || !defined(DOA4_UPSCALER_PIN_ZIP_BYTES) || \
    !defined(DOA4_UPSCALER_PIN_UNPACKED_BYTES) || !defined(DOA4_UPSCALER_PIN_FILES) || !defined(DOA4_UPSCALER_PIN_LIBRARY_VERSION)
#error "the upscaler's pin file: DOA4_UPSCALER_PIN_SHA256 is defined without the other six pin definitions"
#endif
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(DOA4_UPSCALER_PIN_SHA256),
              "the upscaler's pin file: sha256 must be 64 lower-case hex digits");
static_assert(doa4::doa2u_importer::pin_check::IsLowerHex64(DOA4_UPSCALER_PIN_CONTENT_ID),
              "the upscaler's pin file: content_id must be 64 lower-case hex digits");
// The name says the system, so a pin copied into the other system's file is refused here.
#if defined(_WIN32)
#define DOA4_UPSCALER_PIN_STEM "DOA2U-upscaler-"
#else
#define DOA4_UPSCALER_PIN_STEM "DOA2U-upscaler-linux-"
#endif
static_assert(doa4::doa2u_importer::pin_check::IsNamed(DOA4_UPSCALER_PIN_NAME, DOA4_UPSCALER_PIN_STEM, DOA4_UPSCALER_PIN_CONTENT_ID),
              "the upscaler's pin file: name must be " DOA4_UPSCALER_PIN_STEM "<12 hex of content_id>.zip");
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
  pin.conversion_version = DOA4_DOA2U_CONVERSION_VERSION;
  pin.doa3_conversion_version = DOA4_DOA3_CONVERSION_VERSION;
  pin.stages_version = DOA4_DOA2U_STAGES_VERSION;
  return pin;
#else
  return std::nullopt;  // no doa2u_importer_pin.txt at configure time: a self-built game, never downloads
#endif
}

std::optional<Pin> GameReleasePin() {
  if (np::rules::IsDevBuild(DOA4_RELEASE_TAG)) return std::nullopt;  // P2: a self-built exe ("dev") has no pin
  return BuiltInPin();
}

std::optional<Pin> UpscalerPin() {
#if defined(DOA4_UPSCALER_PIN_SHA256)
  if (np::rules::IsDevBuild(DOA4_RELEASE_TAG)) return std::nullopt;
  Pin pin;
  pin.name = DOA4_UPSCALER_PIN_NAME;
  pin.sha256 = DOA4_UPSCALER_PIN_SHA256;
  pin.zip_bytes = DOA4_UPSCALER_PIN_ZIP_BYTES;
  pin.unpacked_bytes = DOA4_UPSCALER_PIN_UNPACKED_BYTES;
  pin.files = DOA4_UPSCALER_PIN_FILES;
  pin.content_id = DOA4_UPSCALER_PIN_CONTENT_ID;
  pin.library_version = DOA4_UPSCALER_PIN_LIBRARY_VERSION;
  return pin;
#else
  return std::nullopt;  // no pin file for this system
#endif
}

GetDeps GameDeps(const Package& package) {
  const updater::Env env = updater::GameEnv();
  GetDeps deps;
  deps.get = env.get;
  deps.sha256 = updater::Sha256File;
  deps.unpack = [package](const std::filesystem::path& zip, const std::filesystem::path& target, const Pin& pin,
                          const std::function<bool()>& cancelled, const std::function<void(uint32_t, uint32_t)>& progress) {
    return UnpackPackage(package, zip, target, pin, cancelled, progress);
  };
  deps.repo = env.repo;
  deps.tag = env.current;
  return deps;
}

}  // namespace doa4::doa2u_importer
