// The graphics chips of this PC and the versions of their drivers, as one text: a refused upscaling of the DOA2U stages is tried once
// more when it changes (doa4_doa2u_upscale_job.h, UpscaleSetup::adapter). The game's renderer only logs its adapter's name, and the
// upscaler chooses its chip by itself, so the text names every chip. Header-only and free of the SDK, for
// tests/host/doa2u_stage_choice_host_test.cpp. AdapterText is pure; Read asks the registry (Windows) or sysfs.
#pragma once

#include <algorithm>
#include <string>
#include <vector>

#include "doa4_utf8.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <filesystem>
#include <fstream>
#include <sys/utsname.h>
#endif

namespace doa4::gpu_info {

struct Adapter {
  std::string name, driver;  // UTF-8; "" when not known
};

// "<name> <driver>; <name> <driver>", sorted, so that the order in which the system lists them does not matter; "unknown" for none.
inline std::string AdapterText(const std::vector<Adapter>& adapters) {
  std::vector<std::string> parts;
  for (const Adapter& a : adapters) {
    if (a.name.empty() && a.driver.empty()) continue;
    parts.push_back((a.name.empty() ? "unknown" : a.name) + " " + (a.driver.empty() ? "unknown" : a.driver));
  }
  std::sort(parts.begin(), parts.end());
  std::string out;
  for (const std::string& part : parts) out += (out.empty() ? "" : "; ") + part;
  for (char& c : out) {
    if (static_cast<unsigned char>(c) < 32) c = ' ';  // one line
  }
  return out.empty() ? "unknown" : out;
}

#ifdef _WIN32
namespace detail {
inline std::string Value(HKEY key, const wchar_t* sub, const wchar_t* name) {
  wchar_t text[512] = {};
  DWORD bytes = sizeof text;
  if (RegGetValueW(key, sub, name, RRF_RT_REG_SZ, nullptr, text, &bytes) != ERROR_SUCCESS) return {};
  return Utf8(std::filesystem::path(text));
}
}  // namespace detail

// The class of the display adapters: one numbered key for each installed one, with the name and the driver's version.
inline std::vector<Adapter> Read() {
  std::vector<Adapter> out;
  HKEY all = nullptr;
  if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}", 0,
                    KEY_READ, &all) != ERROR_SUCCESS) {
    return out;
  }
  for (DWORD i = 0;; ++i) {
    wchar_t sub[256];
    DWORD size = 256;
    const LSTATUS status = RegEnumKeyExW(all, i, sub, &size, nullptr, nullptr, nullptr, nullptr);
    if (status == ERROR_MORE_DATA) continue;
    if (status != ERROR_SUCCESS) break;
    Adapter a{detail::Value(all, sub, L"DriverDesc"), detail::Value(all, sub, L"DriverVersion")};
    if (!a.name.empty()) out.push_back(std::move(a));
  }
  RegCloseKey(all);
  return out;
}

// The upscaler works with Vulkan, whose loader comes with the graphics driver.
inline bool HasVulkan() {
  wchar_t dir[MAX_PATH];
  const UINT n = GetSystemDirectoryW(dir, MAX_PATH);
  if (n == 0 || n >= MAX_PATH) return true;  // not known: the upscaler itself says it
  return GetFileAttributesW((std::wstring(dir, n) + L"\\vulkan-1.dll").c_str()) != INVALID_FILE_ATTRIBUTES;
}
#else
// The two numbers of each card and its kernel driver. A driver without a version of its own is as new as the kernel, which is given
// instead: a newer Mesa alone does not show here.
inline std::vector<Adapter> Read() {
  namespace fs = std::filesystem;
  const auto text = [](const fs::path& file) {
    std::string line;
    std::ifstream in(file);
    std::getline(in, line);
    return line;
  };
  utsname kernel{};
  uname(&kernel);
  std::vector<Adapter> out;
  std::error_code ec;
  for (fs::directory_iterator it("/sys/class/drm", ec), end; !ec && it != end; it.increment(ec)) {
    const std::string card = it->path().filename().string();
    if (!card.starts_with("card") || card.find_first_not_of("0123456789", 4) != card.npos) continue;  // not its outputs
    std::error_code no_driver;
    const std::string driver = fs::read_symlink(it->path() / "device" / "driver", no_driver).filename().string();
    const std::string version = driver.empty() ? std::string() : text(fs::path("/sys/module") / driver / "version");
    out.push_back({text(it->path() / "device" / "vendor") + ":" + text(it->path() / "device" / "device"),
                   driver + " " + (version.empty() ? kernel.release : version)});
  }
  return out;
}
inline bool HasVulkan() { return true; }  // the game itself draws with it
#endif

}  // namespace doa4::gpu_info
