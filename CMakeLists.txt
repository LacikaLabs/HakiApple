cmake_minimum_required(VERSION 3.20)

project(HakiApple
    VERSION 0.1.0
    DESCRIPTION "Experimental Darwin/XNU research for Motorola Moto G60"
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(xnuloader_core STATIC
    xnuloader/src/xnuloader.c
)

target_include_directories(xnuloader_core
    PUBLIC xnuloader/include
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xnuloader_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(manifest-checker
    tools/manifest-checker/src/main.cpp
    tools/manifest-checker/src/manifest.cpp
)

target_include_directories(manifest-checker
    PRIVATE tools/manifest-checker/include
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(manifest-checker PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_executable(test-xnuloader
    tests/test_xnuloader.c
)

target_link_libraries(test-xnuloader PRIVATE xnuloader_core)
add_test(NAME xnuloader-validation COMMAND test-xnuloader)
