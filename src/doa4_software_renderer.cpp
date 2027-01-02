// Runtime Vulkan physical-device probe for software-renderer detection when running Xenos Vulkan.
// Uses the already-loaded Vulkan loader dynamically without adding a link dependency on libvulkan.
#include "doa4_software_renderer.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace doa4::software_renderer {

namespace {

#if defined(_WIN32) && !defined(_WIN64)
#define DOA4_VKAPI_PTR __stdcall
#else
#define DOA4_VKAPI_PTR
#endif

using VkResult = int32_t;
using VkInstance = void*;
using VkPhysicalDevice = void*;
using PFN_vkVoidFunction = void(DOA4_VKAPI_PTR*)();
using PFN_vkGetInstanceProcAddr = PFN_vkVoidFunction(DOA4_VKAPI_PTR*)(VkInstance, const char*);
using PFN_vkCreateInstance = VkResult(DOA4_VKAPI_PTR*)(const void*, const void*, VkInstance*);
using PFN_vkDestroyInstance = void(DOA4_VKAPI_PTR*)(VkInstance, const void*);
using PFN_vkEnumeratePhysicalDevices = VkResult(DOA4_VKAPI_PTR*)(VkInstance, uint32_t*, VkPhysicalDevice*);
using PFN_vkGetPhysicalDeviceProperties = void(DOA4_VKAPI_PTR*)(VkPhysicalDevice, void*);

struct VkApplicationInfoMinimal {
  uint32_t sType;
  const void* pNext;
  const char* pApplicationName;
  uint32_t applicationVersion;
  const char* pEngineName;
  uint32_t engineVersion;
  uint32_t apiVersion;
};

struct VkInstanceCreateInfoMinimal {
  uint32_t sType;
  const void* pNext;
  uint32_t flags;
  const VkApplicationInfoMinimal* pApplicationInfo;
  uint32_t enabledLayerCount;
  const char* const* ppEnabledLayerNames;
  uint32_t enabledExtensionCount;
  const char* const* ppEnabledExtensionNames;
};

struct alignas(8) VkPhysicalDevicePropertiesBuf {
  uint32_t apiVersion;
  uint32_t driverVersion;
  uint32_t vendorID;
  uint32_t deviceID;
  uint32_t deviceType;
  char deviceName[256];
  std::array<uint8_t, 1792> tail;
};

constexpr uint32_t kVkStructureTypeApplicationInfo = 0u;
constexpr uint32_t kVkStructureTypeInstanceCreateInfo = 1u;
constexpr uint32_t kVkApiVersion1_0 = (1u << 22);
constexpr VkResult kVkSuccess = 0;

}  // namespace

std::vector<VulkanDeviceDesc> ProbeLoadedVulkanDevices() {
  std::vector<VulkanDeviceDesc> out;

  PFN_vkGetInstanceProcAddr get_proc = nullptr;
#if defined(_WIN32)
  HMODULE mod = GetModuleHandleW(L"vulkan-1.dll");
  if (!mod) return out;
  get_proc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(GetProcAddress(mod, "vkGetInstanceProcAddr"));
#else
#if defined(__APPLE__)
  void* mod = ::dlopen("libvulkan.1.dylib", RTLD_LAZY | RTLD_NOLOAD);
  if (!mod) mod = ::dlopen("libMoltenVK.dylib", RTLD_LAZY | RTLD_NOLOAD);
#else
  void* mod = ::dlopen("libvulkan.so.1", RTLD_LAZY | RTLD_NOLOAD);
#endif
  if (!mod) return out;
  struct DlCloser {
    void* h;
    ~DlCloser() {
      if (h) ::dlclose(h);
    }
  } closer{mod};
  get_proc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(::dlsym(mod, "vkGetInstanceProcAddr"));
#endif
  if (!get_proc) return out;

  const auto create_instance =
      reinterpret_cast<PFN_vkCreateInstance>(get_proc(nullptr, "vkCreateInstance"));
  if (!create_instance) return out;

  const VkApplicationInfoMinimal app_info{
      kVkStructureTypeApplicationInfo, nullptr, "doa4_probe", 1u, "doa4", 1u, kVkApiVersion1_0,
  };
  const VkInstanceCreateInfoMinimal create_info{
      kVkStructureTypeInstanceCreateInfo, nullptr, 0u, &app_info, 0u, nullptr, 0u, nullptr,
  };

  VkInstance instance = nullptr;
  if (create_instance(&create_info, nullptr, &instance) != kVkSuccess || !instance) return out;

  const auto destroy_instance =
      reinterpret_cast<PFN_vkDestroyInstance>(get_proc(instance, "vkDestroyInstance"));
  const auto enum_devices = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(
      get_proc(instance, "vkEnumeratePhysicalDevices"));
  const auto get_props = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
      get_proc(instance, "vkGetPhysicalDeviceProperties"));

  if (enum_devices && get_props) {
    uint32_t count = 0;
    if (enum_devices(instance, &count, nullptr) == kVkSuccess && count > 0 && count <= 64u) {
      std::vector<VkPhysicalDevice> handles(count, nullptr);
      if (enum_devices(instance, &count, handles.data()) == kVkSuccess) {
        handles.resize(count);
        out.reserve(count);
        for (VkPhysicalDevice dev : handles) {
          if (!dev) continue;
          VkPhysicalDevicePropertiesBuf props{};
          get_props(dev, &props);
          props.deviceName[sizeof(props.deviceName) - 1] = '\0';
          out.push_back(VulkanDeviceDesc{
              props.vendorID,
              props.deviceType,
              std::string(props.deviceName),
          });
        }
      }
    }
  }

  if (destroy_instance) destroy_instance(instance, nullptr);
  return out;
}

}  // namespace doa4::software_renderer
