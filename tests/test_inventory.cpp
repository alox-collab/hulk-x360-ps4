#include "hulk/inventory.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

class TemporaryDirectory {
public:
    TemporaryDirectory() {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = fs::temp_directory_path() / ("hulk-inventory-test-" + std::to_string(stamp));
        fs::create_directories(path_);
    }

    ~TemporaryDirectory() {
        std::error_code ec;
        fs::remove_all(path_, ec);
    }

    [[nodiscard]] const fs::path& path() const { return path_; }

private:
    fs::path path_;
};

int main() {
    TemporaryDirectory temp;
    fs::create_directories(temp.path() / "nested" / "empty");
    {
        std::ofstream file(temp.path() / "root.txt", std::ios::binary);
        file << "hello";
    }
    {
        std::ofstream file(temp.path() / "nested" / "data.bin", std::ios::binary);
        file << "1234567";
    }

    const auto result = hulk::inventory_directory(temp.path());
    if (!result.complete || result.entries.size() != 2) {
        std::cerr << "Expected a complete inventory containing two files\n";
        return 1;
    }
    if (result.entries[0].relative_path != "nested/data.bin" ||
        result.entries[0].size_bytes != 7 ||
        result.entries[1].relative_path != "root.txt" ||
        result.entries[1].size_bytes != 5) {
        std::cerr << "Inventory paths, ordering, or sizes were incorrect\n";
        return 1;
    }

    const auto invalid = hulk::inventory_directory(temp.path() / "missing");
    if (invalid.complete || !invalid.entries.empty() || invalid.errors.empty()) {
        std::cerr << "A missing input must return an explicit error\n";
        return 1;
    }

    // Symlink creation is not permitted on every host (notably some Windows
    // configurations). Exercise the behavior whenever the host allows it.
    std::error_code symlink_ec;
    const auto file_link = temp.path() / "file-link";
    fs::create_symlink(temp.path() / "root.txt", file_link, symlink_ec);
    const bool file_link_created = !symlink_ec;

    symlink_ec.clear();
    const auto directory_link = temp.path() / "directory-link";
    fs::create_directory_symlink(temp.path() / "nested", directory_link, symlink_ec);
    const bool directory_link_created = !symlink_ec;

    const auto linked_result = hulk::inventory_directory(temp.path());
    const auto expected_skipped =
        static_cast<std::size_t>(file_link_created) +
        static_cast<std::size_t>(directory_link_created);
    if (!linked_result.complete || linked_result.skipped_symlinks != expected_skipped ||
        linked_result.entries.size() != 2) {
        std::cerr << "Symlinks must be skipped without changing the regular-file inventory\n";
        return 1;
    }

    symlink_ec.clear();
    const auto root_link = temp.path().parent_path() /
        (temp.path().filename().string() + "-root-link");
    fs::create_directory_symlink(temp.path(), root_link, symlink_ec);
    if (!symlink_ec) {
        const auto linked_root_result = hulk::inventory_directory(root_link);
        std::error_code cleanup_ec;
        fs::remove(root_link, cleanup_ec);
        if (linked_root_result.complete || !linked_root_result.entries.empty() ||
            linked_root_result.errors.empty()) {
            std::cerr << "A symbolic-link root must be rejected\n";
            return 1;
        }
    }

    return 0;
}
