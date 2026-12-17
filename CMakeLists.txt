cmake_minimum_required(VERSION 3.20)

project(hulk_x360_ps4
    VERSION 0.1.0
    DESCRIPTION "HULK X360 PS4 project starter"
    LANGUAGES CXX
)

include(CTest)

add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_20)

add_library(hulk_core
    src/version.cpp
)
target_include_directories(hulk_core PUBLIC include)
target_link_libraries(hulk_core PUBLIC project_options)

add_executable(hulk_x360_ps4
    src/main.cpp
)
target_link_libraries(hulk_x360_ps4 PRIVATE hulk_core project_options)

if(BUILD_TESTING)
    add_executable(hulk_tests
        tests/test_version.cpp
    )
    target_link_libraries(hulk_tests PRIVATE hulk_core project_options)
    add_test(NAME hulk_tests COMMAND hulk_tests)
endif()
