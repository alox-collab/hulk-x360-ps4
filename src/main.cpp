#include "hulk/version.hpp"

#include <iostream>

int main() {
    std::cout << "HULK X360 PS4 project v" << hulk::version() << '\n';
    return 0;
}
