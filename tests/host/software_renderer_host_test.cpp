// Host test for src/doa4_software_renderer.h (software-renderer detection, Vulkan device selection,
// and user-facing warning text). Built and run by run_software_renderer_test.bat and the Linux POSIX runner.

#include "../../src/doa4_software_renderer.h"

#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

namespace sw = doa4::software_renderer;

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

static bool Contains(std::string_view haystack, std::string_view needle) {
  return haystack.find(needle) != std::string_view::npos;
}

static void TestSoftwareAdapterNames() {
  // Known software renderers (case-insensitive)
  CHECK(sw::IsSoftwareAdapterName("llvmpipe (LLVM 20.1.2, 256 bits)"));
  CHECK(sw::IsSoftwareAdapterName("LLVMPIPE"));
  CHECK(sw::IsSoftwareAdapterName("lavapipe"));
  CHECK(sw::IsSoftwareAdapterName("softpipe"));
  CHECK(sw::IsSoftwareAdapterName("SwiftShader Device (Subzero)"));
  CHECK(sw::IsSoftwareAdapterName("Microsoft Basic Render Driver"));
  CHECK(sw::IsSoftwareAdapterName("D3D12 WARP"));
  CHECK(sw::IsSoftwareAdapterName("Mesa swrast"));
  CHECK(sw::IsSoftwareAdapterName("Software Rasterizer"));

  // Real hardware GPUs must NEVER trigger false positives.
  CHECK(!sw::IsSoftwareAdapterName(""));
  CHECK(!sw::IsSoftwareAdapterName("unknown"));
  CHECK(!sw::IsSoftwareAdapterName("NVIDIA GeForce GTX 1080 Ti"));
  CHECK(!sw::IsSoftwareAdapterName("NVIDIA GeForce RTX 4090"));
  CHECK(!sw::IsSoftwareAdapterName("AMD Radeon RX 7900 XTX"));
  CHECK(!sw::IsSoftwareAdapterName("AMD Radeon Graphics (RADV PHOENIX)"));
  CHECK(!sw::IsSoftwareAdapterName("Intel(R) Arc(TM) A770 Graphics"));
  CHECK(!sw::IsSoftwareAdapterName("Intel(R) UHD Graphics 630"));
  CHECK(!sw::IsSoftwareAdapterName("Apple M3 Max"));
  CHECK(!sw::IsSoftwareAdapterName("Virtio-GPU Venus"));
}

static void TestCombinedAdapterAndDriverCheck() {
  CHECK(sw::IsSoftwareRenderer("llvmpipe (LLVM 20.1.2, 256 bits)", ""));
  CHECK(sw::IsSoftwareRenderer("Generic Vulkan Device", "lavapipe"));
  CHECK(sw::IsSoftwareRenderer("", "SwiftShader"));
  CHECK(!sw::IsSoftwareRenderer("NVIDIA GeForce GTX 1080 Ti", "NVIDIA"));
  CHECK(!sw::IsSoftwareRenderer("AMD Radeon RX 6800", "radv"));
  CHECK(!sw::IsSoftwareRenderer("", ""));
}

static void TestVulkanDevicePicking() {
  // Exact scenario from the user's Linux report: only llvmpipe is enumerated.
  const std::vector<sw::VulkanDeviceDesc> only_lvp = {
      {0x10005u, sw::kVkPhysicalDeviceTypeCpu, "llvmpipe (LLVM 20.1.2, 256 bits)"},
  };
  const auto picked_lvp = sw::PickSoftwareVulkanDevice(only_lvp, -1);
  CHECK(picked_lvp.has_value());
  CHECK(picked_lvp && picked_lvp->name == "llvmpipe (LLVM 20.1.2, 256 bits)");

  // Hardware GPU at index 0 + llvmpipe at index 1 under auto-selection -> NOT software.
  const std::vector<sw::VulkanDeviceDesc> hw_first = {
      {0x10deu, 2u, "NVIDIA GeForce GTX 1080 Ti"},
      {0x10005u, sw::kVkPhysicalDeviceTypeCpu, "llvmpipe (LLVM 20.1.2, 256 bits)"},
  };
  CHECK(!sw::PickSoftwareVulkanDevice(hw_first, -1).has_value());
  CHECK(!sw::PickSoftwareVulkanDevice(hw_first, 0).has_value());

  // User explicitly forced index 1 (llvmpipe) -> IS software.
  const auto forced_sw = sw::PickSoftwareVulkanDevice(hw_first, 1);
  CHECK(forced_sw.has_value());
  CHECK(forced_sw && forced_sw->name == "llvmpipe (LLVM 20.1.2, 256 bits)");

  // Out-of-range forced index falls back to auto-selection (index 0 = hardware).
  CHECK(!sw::PickSoftwareVulkanDevice(hw_first, 9).has_value());

  // CPU device sorted to index 0 (e.g. MESA_VK_DEVICE_SELECT forced llvmpipe first) -> IS software.
  const std::vector<sw::VulkanDeviceDesc> sw_first = {
      {0x10005u, sw::kVkPhysicalDeviceTypeCpu, "llvmpipe (LLVM 20.1.2, 256 bits)"},
      {0x10deu, 2u, "NVIDIA GeForce GTX 1080 Ti"},
  };
  CHECK(sw::PickSoftwareVulkanDevice(sw_first, -1).has_value());
  CHECK(!sw::PickSoftwareVulkanDevice(sw_first, 1).has_value());

  // Unknown CPU device name still caught via VK_PHYSICAL_DEVICE_TYPE_CPU (4).
  const std::vector<sw::VulkanDeviceDesc> generic_cpu = {
      {0x1234u, sw::kVkPhysicalDeviceTypeCpu, "Custom CPU Emulation Device"},
  };
  CHECK(sw::IsSoftwareVulkanDevice(generic_cpu[0]));
  CHECK(sw::PickSoftwareVulkanDevice(generic_cpu, -1).has_value());

  // Empty device list -> no warning.
  CHECK(!sw::PickSoftwareVulkanDevice({}, -1).has_value());
}

static void TestHardwareGpuTextFilter() {
  CHECK(sw::IsHardwareGpuText("0x10de:0x1b06 nvidia 580.196.07"));
  CHECK(sw::IsHardwareGpuText("NVIDIA GeForce GTX 1080 Ti 32.0.15.6603"));
  CHECK(!sw::IsHardwareGpuText(""));
  CHECK(!sw::IsHardwareGpuText("unknown"));
  CHECK(!sw::IsHardwareGpuText("Microsoft Basic Render Driver 10.0.22621"));
  CHECK(!sw::IsHardwareGpuText("llvmpipe (LLVM 20.1.2, 256 bits)"));
}

static void TestBuildWarningFormatting() {
  // Hardware GPU -> inactive warning.
  const auto hw = sw::BuildWarning("NVIDIA GeForce GTX 1080 Ti", "NVIDIA", "vulkan",
                                   "0x10de:0x1b06 nvidia 580.196.07", true);
  CHECK(!hw.active);
  CHECK(hw.banner_title.empty());
  CHECK(hw.banner_body.empty());
  CHECK(hw.menu_note.empty());
  CHECK(hw.log_line.empty());

  // Linux llvmpipe with NVIDIA GTX 1080 Ti detected in sysfs (exact user report scenario).
  const auto lvp_linux = sw::BuildWarning("llvmpipe (LLVM 20.1.2, 256 bits)", "llvmpipe", "vulkan",
                                          "0x10de:0x1b06 nvidia 580.196.07", true);
  CHECK(lvp_linux.active);
  CHECK(lvp_linux.adapter == "llvmpipe (LLVM 20.1.2, 256 bits)");
  CHECK(Contains(lvp_linux.banner_title, "llvmpipe (LLVM 20.1.2, 256 bits)"));
  CHECK(Contains(lvp_linux.banner_body, "0x10de:0x1b06 nvidia 580.196.07"));
  CHECK(Contains(lvp_linux.banner_body, "Vulkan"));
  CHECK(Contains(lvp_linux.banner_body, "reboot"));
  CHECK(Contains(lvp_linux.menu_note, "llvmpipe"));
  CHECK(Contains(lvp_linux.menu_note, "0x10de:0x1b06 nvidia 580.196.07"));
  CHECK(Contains(lvp_linux.log_line, "llvmpipe"));
  CHECK(Contains(lvp_linux.log_line, "vulkan"));
  CHECK(Contains(lvp_linux.log_line, "0x10de:0x1b06 nvidia 580.196.07"));

  // Windows Microsoft Basic Render Driver with no other hardware GPU detected.
  const auto warp_win = sw::BuildWarning("Microsoft Basic Render Driver", "", "direct3d12", "unknown", false);
  CHECK(warp_win.active);
  CHECK(Contains(warp_win.banner_title, "Microsoft Basic Render Driver"));
  CHECK(!Contains(warp_win.banner_body, "unknown"));
  CHECK(Contains(warp_win.banner_body, "drivers"));
  CHECK(Contains(warp_win.menu_note, "Microsoft Basic Render Driver"));

  // force_active (e.g. Vulkan deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU with custom name).
  const auto forced = sw::BuildWarning("Custom CPU Device", "", "vulkan", "unknown", true, true);
  CHECK(forced.active);
  CHECK(forced.adapter == "Custom CPU Device");
  CHECK(Contains(forced.banner_title, "Custom CPU Device"));
}

int main() {
  TestSoftwareAdapterNames();
  TestCombinedAdapterAndDriverCheck();
  TestVulkanDevicePicking();
  TestHardwareGpuTextFilter();
  TestBuildWarningFormatting();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
