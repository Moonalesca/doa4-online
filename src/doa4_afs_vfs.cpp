// doa4_afs_vfs.cpp
// The combined archives in the VFS. See doa4_afs_vfs.h.

#include "doa4_afs_vfs.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <rex/filesystem/file_stat.h>
#include <rex/filesystem/file_system.h>
#include <rex/logging/log_category.h>
#include <rex/module.h>
#include <rex/netplay/file_overlay.h>

namespace doa4::afs {

namespace {

class AfsOverlaySource final : public rex::netplay::IFileOverlaySource {
 public:
  AfsOverlaySource(std::shared_ptr<const Overlay> overlay, std::string archive, std::string via,
                   std::map<uint32_t, std::string> labels)
      : overlay_(std::move(overlay)),
        archive_(std::move(archive)),
        via_(std::move(via)),
        labels_(std::move(labels)) {}

  u64 Size() const override { return overlay_->size(); }

  bool Read(u64 offset, u8* dst, size_t count) const override {
    if (!overlay_->Read(offset, dst, count)) {
      REXLOG_ERROR("[doa4][AFS] read failed at {:#x} (+{:#x})", offset, count);
      return false;
    }
    return true;
  }

  // Logs the first read of each replaced or appended entry: evidence the game loaded those bytes
  // (an appended one by its archive entry number, "read: appended ..."; FirstReadText). There is
  // one AfsOverlaySource per device and archive, so this is once per (device, archive, entry), and
  // the line ends with the device the VFS opened (" via \Device\Harddisk0\Partition1"), so a read
  // through each device tree shows.
  void NoteRead(u64 offset) override {
    const std::optional<FirstRead> read = first_reads_.Note(*overlay_, offset);
    if (!read) return;
    REXLOG_INFO("[doa4][AFS] {} entry {} read: {} via {}", archive_, read->entry,
                FirstReadText(*read, labels_), via_);
  }

 private:
  std::shared_ptr<const Overlay> overlay_;
  std::string archive_;
  std::string via_;  // the device's mount path, e.g. \Device\Harddisk0\Partition1
  std::map<uint32_t, std::string> labels_;
  FirstReads first_reads_;
};

}  // namespace

std::string InstallOverlays(rex::filesystem::IFileSystem& vfs,
                            const std::map<std::string, std::shared_ptr<const Overlay>>& overlays,
                            const std::map<std::string, std::map<uint32_t, std::string>>& labels) {
  auto* file_overlay = REX_INTERFACE(rex::netplay::IFileOverlay);
  if (!file_overlay) {
    return "IFileOverlay interface is not available";
  }

  static constexpr const char* kCandidateDevices[] = {"\\Device\\Cdrom0",
                                                      "\\Device\\Harddisk0\\Partition1"};
  std::vector<const char*> active_devices;
  for (const char* device : kCandidateDevices) {
    if (vfs.Stat(device)) {
      active_devices.push_back(device);
    }
  }
  if (active_devices.empty()) {
    return "no game device mounted";
  }

  struct Target {
    std::string path;
    std::string absolute_path;
    std::string device;
    std::string archive;
    std::shared_ptr<const Overlay> overlay;
  };
  std::vector<Target> targets;
  for (const char* device : active_devices) {
    for (const auto& [name, overlay] : overlays) {
      const std::string path = std::string(device) + "\\" + name;
      auto stat = vfs.Stat(path);
      if (!stat || rex::filesystem::HasFlags(stat->attributes,
                                             rex::filesystem::FileAttributes::kDirectory)) {
        return "cannot find " + path;
      }
      if (stat->size != overlay->original_size()) {
        return path + " is " + std::to_string(stat->size) + " bytes, the game folder's " + name +
               " is " + std::to_string(overlay->original_size());
      }
      targets.push_back({path, stat->absolute_path, device, name, overlay});
    }
  }
  for (const Target& t : targets) {
    const auto it = labels.find(t.archive);
    auto source = std::make_shared<AfsOverlaySource>(
        t.overlay, t.archive, t.device,
        it == labels.end() ? std::map<uint32_t, std::string>() : it->second);
    if (auto res = file_overlay->ReplaceFile(vfs, t.path, std::move(source)); !res) {
      return "cannot replace " + t.path + ": " + res.error().message;
    }
    REXLOG_INFO("[doa4][AFS] {} serves the combined {} ({:#x} bytes, original {:#x})",
                t.absolute_path.empty() ? t.path : t.absolute_path, t.archive, t.overlay->size(),
                t.overlay->original_size());
  }
  return {};
}

}  // namespace doa4::afs
