// Software-renderer detection and user-facing warning text for DOA4 Online.
// Pure detection and formatting live in this header (zero SDK / OS headers) so Windows and Linux
// host tests exercise every rule directly. ProbeLoadedVulkanDevices() lives in
// src/doa4_software_renderer.cpp and inspects the already-loaded Vulkan loader without linking it.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace doa4::software_renderer {

inline constexpr uint32_t kVkPhysicalDeviceTypeCpu = 4u;
inline constexpr uint32_t kMesaSoftwareVendorId = 0x10005u;

struct VulkanDeviceDesc {
  uint32_t vendor_id = 0;
  uint32_t device_type = 0;
  std::string name;
};

struct Warning {
  bool active = false;
  std::string adapter;
  std::string banner_title;
  std::string banner_body;
  std::string menu_note;
  std::string log_line;
};

namespace detail {

constexpr char AsciiLower(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

constexpr bool ContainsCaseInsensitive(std::string_view haystack, std::string_view needle) noexcept {
  if (needle.empty() || haystack.size() < needle.size()) return false;
  const size_t limit = haystack.size() - needle.size();
  for (size_t i = 0; i <= limit; ++i) {
    bool match = true;
    for (size_t j = 0; j < needle.size(); ++j) {
      if (AsciiLower(haystack[i + j]) != AsciiLower(needle[j])) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

constexpr bool EqualsCaseInsensitive(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (AsciiLower(a[i]) != AsciiLower(b[i])) return false;
  }
  return true;
}

}  // namespace detail

constexpr bool IsSoftwareAdapterName(std::string_view name) noexcept {
  if (name.empty()) return false;
  constexpr std::array<std::string_view, 8> kTokens = {
      "llvmpipe",
      "lavapipe",
      "softpipe",
      "swiftshader",
      "microsoft basic render driver",
      "d3d12 warp",
      "software rasterizer",
      "swrast",
  };
  for (std::string_view token : kTokens) {
    if (detail::ContainsCaseInsensitive(name, token)) return true;
  }
  return false;
}

inline bool IsSoftwareVulkanDevice(const VulkanDeviceDesc& dev) noexcept {
  return dev.device_type == kVkPhysicalDeviceTypeCpu || dev.vendor_id == kMesaSoftwareVendorId ||
         IsSoftwareAdapterName(dev.name);
}

inline std::optional<VulkanDeviceDesc> PickSoftwareVulkanDevice(std::span<const VulkanDeviceDesc> devices,
                                                                int32_t forced_index) {
  if (devices.empty()) return std::nullopt;
  size_t selected = 0;
  if (forced_index >= 0 && static_cast<size_t>(forced_index) < devices.size()) {
    selected = static_cast<size_t>(forced_index);
  }
  if (IsSoftwareVulkanDevice(devices[selected])) {
    return devices[selected];
  }
  return std::nullopt;
}

constexpr bool IsSoftwareRenderer(std::string_view adapter_name, std::string_view driver_name = {}) noexcept {
  return IsSoftwareAdapterName(adapter_name) || IsSoftwareAdapterName(driver_name);
}

constexpr bool IsHardwareGpuText(std::string_view detected_gpu) noexcept {
  if (detected_gpu.empty()) return false;
  if (detail::EqualsCaseInsensitive(detected_gpu, "unknown")) return false;
  if (IsSoftwareAdapterName(detected_gpu)) return false;
  return true;
}

inline Warning BuildWarning(std::string_view adapter_name, std::string_view driver_name,
                            std::string_view backend_name, std::string_view detected_system_gpu,
                            bool is_linux, bool force_active = false) {
  if (!force_active && !IsSoftwareRenderer(adapter_name, driver_name)) return {};

  Warning w;
  w.active = true;
  if (!adapter_name.empty()) {
    w.adapter = std::string(adapter_name);
  } else if (!driver_name.empty()) {
    w.adapter = std::string(driver_name);
  } else {
    w.adapter = "software renderer";
  }

  const std::string backend = backend_name.empty() ? "unknown" : std::string(backend_name);
  const bool has_hw = IsHardwareGpuText(detected_system_gpu);
  const std::string hw = has_hw ? std::string(detected_system_gpu) : std::string();

  w.banner_title = "Software renderer active (" + w.adapter + ")";
  if (is_linux && has_hw) {
    w.banner_body =
        "Performance and graphics will be severely degraded. Hardware GPU detected (" + hw +
        ") but not available to Vulkan. Check your GPU/Vulkan driver, reboot after driver updates, "
        "or test launching outside a sandboxed launcher.";
    w.menu_note =
        "Warning: running on software renderer (" + w.adapter + "). Hardware GPU (" + hw +
        ") is not exposed to Vulkan - check your Vulkan driver, reboot after driver updates, "
        "or check launcher sandbox.";
    w.log_line =
        "software renderer active ('" + w.adapter + "', backend=" + backend +
        ") - performance and graphics will be severely degraded; hardware GPU detected (" + hw +
        ") but not exposed to Vulkan - check GPU/Vulkan driver, reboot after driver updates, "
        "or check launcher sandbox";
  } else if (has_hw) {
    w.banner_body =
        "Performance and graphics will be severely degraded. Hardware GPU detected (" + hw +
        ") but not active. Check your graphics / Vulkan drivers to enable hardware GPU acceleration.";
    w.menu_note =
        "Warning: running on software renderer (" + w.adapter +
        "). Check your graphics / Vulkan drivers to enable hardware acceleration (" + hw + ").";
    w.log_line =
        "software renderer active ('" + w.adapter + "', backend=" + backend +
        ") - performance and graphics will be severely degraded; hardware GPU detected (" + hw +
        ") but not active";
  } else {
    w.banner_body =
        "Performance and graphics will be severely degraded. Check your graphics / Vulkan drivers "
        "to enable hardware GPU acceleration.";
    w.menu_note =
        "Warning: running on software renderer (" + w.adapter +
        "). Check your graphics / Vulkan drivers to enable hardware acceleration.";
    w.log_line =
        "software renderer active ('" + w.adapter + "', backend=" + backend +
        ") - performance and graphics will be severely degraded; check graphics / Vulkan drivers";
  }
  return w;
}

// Runtime probe (src/doa4_software_renderer.cpp): enumerates Vulkan physical devices via the
// already-loaded libvulkan loader (if any). Returns empty on failure or when Vulkan is not loaded.
std::vector<VulkanDeviceDesc> ProbeLoadedVulkanDevices();

}  // namespace doa4::software_renderer
