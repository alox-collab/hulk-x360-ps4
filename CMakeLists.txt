cmake_minimum_required(VERSION 3.20)

project(hulk_x360_ps4
    VERSION 0.1.0
    DESCRIPTION "Read-only Xbox 360 game inspection research tool"
    LANGUAGES CXX
)

include(CTest)

add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_20)

add_library(hulk_core
    src/version.cpp
    src/inventory.cpp
)
target_include_directories(hulk_core PUBLIC include)
target_link_libraries(hulk_core PUBLIC project_options)

find_package(Threads REQUIRED)
add_library(hulk_kernel
    src/kernel/guest_memory.cpp
    src/kernel/registry.cpp
    src/kernel/kernel_state.cpp
    src/kernel/kernel_impl.cpp
)
target_include_directories(hulk_kernel PUBLIC include PRIVATE src/kernel)
target_link_libraries(hulk_kernel PUBLIC project_options Threads::Threads)

add_executable(hulk_x360_ps4
    src/main.cpp
)
target_link_libraries(hulk_x360_ps4 PRIVATE hulk_core project_options)

if(BUILD_TESTING)
    add_executable(hulk_version_tests
        tests/test_version.cpp
    )
    target_link_libraries(hulk_version_tests PRIVATE hulk_core project_options)
    add_test(NAME hulk_version_tests COMMAND hulk_version_tests)

    add_executable(hulk_inventory_tests
        tests/test_inventory.cpp
    )
    target_link_libraries(hulk_inventory_tests PRIVATE hulk_core project_options)
    add_test(NAME hulk_inventory_tests COMMAND hulk_inventory_tests)

    add_executable(hulk_kernel_tests
        tests/test_kernel.cpp
    )
    target_link_libraries(hulk_kernel_tests PRIVATE hulk_kernel project_options)
    add_test(NAME hulk_kernel_tests COMMAND hulk_kernel_tests)
endif()
