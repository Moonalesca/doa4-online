// Unpacks the downloaded DOA2U importer zip (spec 2026-11-30, 4.3 steps 3-4) with miniz, through its reader callbacks
// only: the zip is read through a std::ifstream and every entry is written through a std::ofstream, both opened from
// std::filesystem paths (wide on Windows), so a game folder named outside English works. Only
// doa4_doa2u_importer_unpack.cpp includes miniz.h.

#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>

#include "doa4_doa2u_importer_get.h"

namespace doa4::doa2u_importer {

// Removes target_dir if present, unpacks `zip` into it and checks spec 4.3 steps 3-4: every entry by EntryProblem,
// CRC per entry (miniz), running total <= pin.unpacked_bytes, entry count == pin.files, total == pin.unpacked_bytes,
// <target>/doa2u/importer.json's content_id == pin.content_id, <target>/doa2u/engine/_internal/python/python.exe a
// regular file. Any outcome but kOk removes target_dir (RemoveTreeNoLinks).
// cancelled() is read before each entry and inside the write callback (return 0 stops miniz).
// progress(done_files, pin.files) after each entry.
UnpackResult UnpackImporter(const std::filesystem::path& zip, const std::filesystem::path& target_dir,
                            const Pin& pin, const std::function<bool()>& cancelled,
                            const std::function<void(uint32_t, uint32_t)>& progress);
// The same for any package: its folder, marker and required file.
UnpackResult UnpackPackage(const Package& package, const std::filesystem::path& zip, const std::filesystem::path& target_dir,
                           const Pin& pin, const std::function<bool()>& cancelled,
                           const std::function<void(uint32_t, uint32_t)>& progress);

}  // namespace doa4::doa2u_importer
