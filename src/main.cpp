#include "hulk/inventory.hpp"
#include "hulk/version.hpp"

#include <iomanip>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view{argv[1]} == "--version") {
        std::cout << "HULK X360 PS4 project v" << hulk::version() << '\n';
        return 0;
    }

    if (argc == 3 && std::string_view{argv[1]} == "--inventory") {
        const auto result = hulk::inventory_directory(argv[2]);
        for (const auto& entry : result.entries) {
            std::cout << std::quoted(entry.relative_path) << '\t'
                      << entry.size_bytes << '\t' << entry.extension << '\n';
        }
        std::cout << "Files: " << result.entries.size()
                  << ", skipped symlinks: " << result.skipped_symlinks << '\n';
        for (const auto& error : result.errors) {
            std::cerr << "Warning: " << error << '\n';
        }
        return result.complete ? 0 : 2;
    }

    std::cout << "HULK X360 PS4 project v" << hulk::version() << '\n'
              << "Usage:\n"
              << "  hulk_x360_ps4 --version\n"
              << "  hulk_x360_ps4 --inventory <directory>\n";
    return argc == 1 ? 0 : 1;
}
