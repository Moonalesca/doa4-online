// Host test for src/doa4_doa2u_importer_unpack.cpp with the second package, the upscaling program (kUpscalerPackage): its
// folder, marker and required file, alone and through GetPackage. The reader itself is tested in
// doa2u_importer_unpack_host_test.cpp. Built and run by run_doa2u_upscaler_unpack_test.bat (miniz with its zip writer,
// which makes the zips here).
// Every fixture lives under a private folder in %TEMP%. Last line: "PASSED: N checks, 0 failures" or "FAILED: ...".

#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../../src/doa4_doa2u_importer_get.h"
#include "../../src/doa4_doa2u_importer_unpack.h"
#include "../../src/doa4_utf8.h"
#include "miniz.h"

static int g_failures = 0;
static int g_checks = 0;
static const char* g_row = "";
#define CHECK(cond)                                                            \
  do {                                                                         \
    ++g_checks;                                                                \
    if (!(cond)) {                                                             \
      std::printf("FAIL [%s] %s:%d: %s\n", g_row, __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                                     \
      ++g_failures;                                                            \
    }                                                                          \
  } while (0)
#define CHECK_EQ_STR(actual, expected)                                                                         \
  do {                                                                                                         \
    ++g_checks;                                                                                                \
    const std::string a_{actual}, e_{expected};                                                                \
    if (a_ != e_) {                                                                                            \
      std::printf("FAIL [%s] %s:%d: %s == \"%s\" (got \"%s\")\n", g_row, __FILE__, __LINE__, #actual, e_.c_str(), \
                  a_.c_str());                                                                                 \
      std::fflush(stdout);                                                                                     \
      ++g_failures;                                                                                            \
    }                                                                                                          \
  } while (0)

static void Row(const char* name) {
  g_row = name;
  std::printf("ROW %s\n", name);
  std::fflush(stdout);
}

namespace fs = std::filesystem;
using namespace doa4::doa2u_importer;
using Outcome = UnpackResult::Outcome;
using Entries = std::vector<std::pair<std::string, std::string>>;

#if defined(_WIN32)
static const std::string kProgram = "realesrgan-ncnn-vulkan.exe";
#else
static const std::string kProgram = "realesrgan-ncnn-vulkan";
#endif
static const std::string kId(64, 'a');

static fs::path TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() / ("d2u_upscaler_unpack_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  return root;
}
// A fresh folder; its name holds a space and two Japanese letters (UTF-8 bytes, so that this file stays ASCII).
static fs::path Fresh() {
  static int n = 0;
  const unsigned char b[] = {0x67, 0x20, 0xE6, 0x97, 0xA5, 0xE6, 0x9C, 0xAC};
  std::u8string name;
  for (const unsigned char c : b) name.push_back(char8_t(c));
  const fs::path p = TempRoot() / std::to_string(++n) / fs::path(name);
  std::error_code ec;
  fs::create_directories(p, ec);
  return p;
}
static bool WriteFile(const fs::path& p, const std::string& bytes) {
  std::ofstream f(p, std::ios::binary);
  f.write(bytes.data(), std::streamsize(bytes.size()));
  return bool(f);
}
static std::map<std::string, std::string> Files(const fs::path& root) {
  std::map<std::string, std::string> out;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    if (!it->is_regular_file()) continue;
    std::ifstream f(it->path(), std::ios::binary);
    out[doa4::Utf8Generic(it->path().lexically_relative(root))] =
        std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
  }
  return out;
}

static std::string BuildZip(const Entries& entries) {
  mz_zip_archive z;
  std::memset(&z, 0, sizeof(z));
  if (!mz_zip_writer_init_heap(&z, 0, 0)) return "";
  for (const auto& [name, data] : entries) {
    if (!mz_zip_writer_add_mem(&z, name.c_str(), data.data(), data.size(), MZ_DEFAULT_LEVEL)) {
      mz_zip_writer_end(&z);
      return "";
    }
  }
  void* buf = nullptr;
  size_t size = 0;
  if (!mz_zip_writer_finalize_heap_archive(&z, &buf, &size)) {
    mz_zip_writer_end(&z);
    return "";
  }
  std::string out(static_cast<const char*>(buf), size);
  mz_free(buf);
  mz_zip_writer_end(&z);
  return out;
}
static std::string MarkerText(const std::string& id) { return "{\"content_id\": \"" + id + "\", \"library_version\": 1}\n"; }
static Entries Valid() {
  return {{"upscaler/licenses/a.txt", "licence\n"},
          {"upscaler/models/m.bin", std::string(200000, 'm')},
          {"upscaler/" + kProgram, "program"},
          {"upscaler/upscaler.json", MarkerText(kId)}};
}
static Entries Renamed(Entries entries, const std::string& from, const std::string& to) {
  for (auto& [name, data] : entries) {
    if (name == from) name = to;
  }
  return entries;
}
static Pin PinFor(const Entries& entries, const std::string& zip) {
  Pin p;
  p.name = "DOA2U-upscaler-aaaaaaaaaaaa.zip";
  p.sha256 = std::string(64, '5');
  p.zip_bytes = zip.size();
  p.content_id = kId;
  p.library_version = 1;
  p.files = uint32_t(entries.size());
  for (const auto& [name, data] : entries) p.unpacked_bytes += data.size();
  return p;
}
static UnpackResult Unpack(const Package& package, const Entries& entries, const fs::path& target) {
  const std::string zip = BuildZip(entries);
  CHECK(!zip.empty());
  CHECK(WriteFile(target.parent_path() / "in.zip", zip));
  return UnpackPackage(package, target.parent_path() / "in.zip", target, PinFor(entries, zip), [] { return false; }, {});
}

static void TestOk() {
  Row("ok");
  const fs::path target = Fresh() / "upscaler_new";
  const UnpackResult r = Unpack(kUpscalerPackage, Valid(), target);
  CHECK(r.outcome == Outcome::kOk);
  CHECK_EQ_STR(r.detail, "");
  std::map<std::string, std::string> want;
  for (const auto& [name, data] : Valid()) want[name] = data;
  CHECK(Files(target) == want);
  const auto marker = ReadMarker(kUpscalerPackage, target / "upscaler");
  CHECK(marker && marker->content_id == kId && marker->library_version == 1);
  CHECK(!ReadMarker(target / "upscaler"));  // the importer's marker name is not there
#ifndef _WIN32
  // miniz writes no Unix mode here, as a zip made on Windows has none: the program must still be made executable
  const auto exec = [&](const std::string& name) {
    return (fs::status(target / "upscaler" / name).permissions() & fs::perms::owner_exec) != fs::perms::none;
  };
  CHECK(exec(kProgram));
  CHECK(!exec("models/m.bin"));
#endif
}

static void TestRefused() {
  struct Case {
    const char* row;
    Entries entries;
    std::string detail;
  };
  Entries no_program = Valid(), other_id = Valid();
  no_program.erase(no_program.begin() + 2);
  other_id.back().second = MarkerText(std::string(64, 'b'));
  const std::vector<Case> cases = {
      {"the importer's folder", Renamed(Valid(), "upscaler/models/m.bin", "doa2u/m.bin"), "doa2u/m.bin: outside upscaler/"},
      {"beside the folder", Renamed(Valid(), "upscaler/models/m.bin", "m.bin"), "m.bin: outside upscaler/"},
      {"a longer folder name", Renamed(Valid(), "upscaler/models/m.bin", "upscaler2/m.bin"), "upscaler2/m.bin: outside upscaler/"},
      {"up and out", Renamed(Valid(), "upscaler/models/m.bin", "upscaler/../m.bin"), "upscaler/../m.bin: a .. part"},
      {"a device name", Renamed(Valid(), "upscaler/models/m.bin", "upscaler/con.bin"), "upscaler/con.bin: a reserved name"},
      {"the importer's marker name", Renamed(Valid(), "upscaler/upscaler.json", "upscaler/importer.json"),
       "the upscaler.json marker does not match"},
      {"another content_id", other_id, "the upscaler.json marker does not match"},
      {"no program", no_program, kProgram + " is missing"},
      {"the program is a folder", Renamed(Valid(), "upscaler/" + kProgram, "upscaler/" + kProgram + "/x"), kProgram + " is missing"},
  };
  for (const Case& c : cases) {
    Row(c.row);
    const fs::path target = Fresh() / "upscaler_new";
    const UnpackResult r = Unpack(kUpscalerPackage, c.entries, target);
    CHECK(r.outcome == Outcome::kRefused);
    CHECK_EQ_STR(r.detail, c.detail);
    CHECK(!fs::exists(target));
    CHECK(Files(target.parent_path()).size() == 1);  // in.zip: nothing was written beside the target either
  }
  Row("an upscaler zip as the importer");
  {
    const fs::path target = Fresh() / "doa2u_new";
    CHECK_EQ_STR(Unpack(kImporterPackage, Valid(), target).detail, "upscaler/licenses/a.txt: outside doa2u/");
    CHECK(!fs::exists(target));
  }
}

// The whole step with the real unpack: only the request and the SHA-256 are stand-ins.
static void TestThroughGetPackage() {
  Row("through_get_package");
  const std::string zip = BuildZip(Valid());
  const Pin pin = PinFor(Valid(), zip);
  GetDeps deps;
  deps.get = [&](const std::string&, bool, const doa4::updater::Sink& sink, std::string*) { return sink(zip.data(), zip.size()); };
  deps.sha256 = [&](const fs::path&, std::string*) { return pin.sha256; };
  deps.unpack = [](const fs::path& z, const fs::path& t, const Pin& p, const std::function<bool()>& c,
                   const std::function<void(uint32_t, uint32_t)>& progress) { return UnpackPackage(kUpscalerPackage, z, t, p, c, progress); };
  const fs::path exe = Fresh();
  const GetResult r = GetPackage(kUpscalerPackage, exe, pin, deps, {}, {});
  CHECK(r.outcome == GetResult::Outcome::kOk && r.downloaded);
  CHECK_EQ_STR(r.log, "");
  std::map<std::string, std::string> want;
  for (const auto& [name, data] : Valid()) want[name] = data;
  CHECK(Files(exe) == want);
  CHECK(Decide(kUpscalerPackage, exe, pin) == Need::kUse);
}

int main() {
  TestOk();
  TestRefused();
  TestThroughGetPackage();

  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
