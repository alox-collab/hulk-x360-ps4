#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace hulk {

struct InventoryEntry {
    std::string relative_path;
    std::uintmax_t size_bytes{};
    std::string extension;
};

struct InventoryResult {
    bool complete{true};
    std::size_t skipped_symlinks{};
    std::vector<InventoryEntry> entries;
    std::vector<std::string> errors;
};

// Enumerates regular files beneath root without following or modifying symlinks.
// Reported paths are relative to root; absolute source paths are never returned.
[[nodiscard]] auto inventory_directory(const std::filesystem::path& root) -> InventoryResult;

} // namespace hulk
