#include "hulk/version.hpp"

#include <iostream>
#include <string_view>

int main() {
    if (hulk::version() != std::string_view{"0.1.0"}) {
        std::cerr << "Unexpected project version\n";
        return 1;
    }

    return 0;
}
