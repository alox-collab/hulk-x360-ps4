#include "hulk/inventory.hpp"

#include <algorithm>
#include <system_error>

namespace hulk {
namespace {

void add_error(InventoryResult& result, const char* message) {
    result.complete = false;
    result.errors.emplace_back(message);
}

} // namespace

auto inventory_directory(const std::filesystem::path& root) -> InventoryResult {
    InventoryResult result;
    std::error_code ec;

    // Inspect the root itself without following a symbolic link.
    const auto root_status = std::filesystem::symlink_status(root, ec);
    if (ec || root_status.type() == std::filesystem::file_type::not_found) {
        add_error(result, "Input path does not exist or cannot be accessed");
        return result;
    }
    if (std::filesystem::is_symlink(root_status)) {
        add_error(result, "Input path must not be a symbolic link");
        return result;
    }
    if (!std::filesystem::is_directory(root_status)) {
        add_error(result, "Input path is not an accessible directory");
        return result;
    }

    std::filesystem::recursive_directory_iterator it(
        root, std::filesystem::directory_options::none, ec);
    const std::filesystem::recursive_directory_iterator end;
    if (ec) {
        add_error(result, "Unable to begin directory traversal");
        return result;
    }

    while (it != end) {
        const auto entry_path = it->path();
        const auto status = it->symlink_status(ec);

        if (ec) {
            add_error(result, "Unable to inspect a directory entry");
            ec.clear();
        } else if (std::filesystem::is_symlink(status)) {
            // Do not follow symlinks to inspect their targets.
            ++result.skipped_symlinks;
        } else if (std::filesystem::is_regular_file(status)) {
            const auto size = it->file_size(ec);
            if (ec) {
                add_error(result, "Unable to read a file size");
                ec.clear();
            } else {
                // Avoid filesystem::relative(), which may canonicalize paths
                // and perform additional filesystem lookups.
                const auto relative = entry_path.lexically_relative(root);
                if (relative.empty()) {
                    add_error(result, "Unable to produce a relative file path");
                } else {
                    result.entries.push_back({
                        relative.generic_string(),
                        size,
                        entry_path.extension().string()
                    });
                }
            }
        }

        it.increment(ec);
        if (ec) {
            add_error(result, "Directory traversal encountered an unreadable entry");
            ec.clear();
        }
    }

    std::sort(result.entries.begin(), result.entries.end(),
              [](const InventoryEntry& left, const InventoryEntry& right) {
                  return left.relative_path < right.relative_path;
              });
    return result;
}

} // namespace hulk
