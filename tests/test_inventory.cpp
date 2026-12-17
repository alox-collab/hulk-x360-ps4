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

    return 0;
}
