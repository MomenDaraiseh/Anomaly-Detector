cmake_minimum_required(VERSION 3.20)
project(NetPulse VERSION 0.1.0 LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Language / tooling settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(ENABLE_ASAN "Build with AddressSanitizer (+UBSan)" OFF)
option(ENABLE_TSAN "Build with ThreadSanitizer" OFF)

if(ENABLE_ASAN AND ENABLE_TSAN)
  message(FATAL_ERROR "ENABLE_ASAN and ENABLE_TSAN are mutually exclusive.")
endif()

# Sanitizer flags are applied globally (before FetchContent) so that GoogleTest
# is instrumented consistently with our own code.
if(ENABLE_ASAN)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

if(ENABLE_TSAN)
  add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
  add_link_options(-fsanitize=thread)
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
# libpcap (found without pkg-config so no extra tooling is required)
find_path(PCAP_INCLUDE_DIR NAMES pcap/pcap.h)
find_library(PCAP_LIBRARY NAMES pcap)

if(NOT PCAP_INCLUDE_DIR OR NOT PCAP_LIBRARY)
  message(FATAL_ERROR "libpcap not found. Install it with: sudo apt install libpcap-dev")
endif()

add_library(PCAP::PCAP UNKNOWN IMPORTED)
set_target_properties(PCAP::PCAP PROPERTIES
  IMPORTED_LOCATION "${PCAP_LIBRARY}"
  INTERFACE_INCLUDE_DIRECTORIES "${PCAP_INCLUDE_DIR}")

find_package(Threads REQUIRED)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.18.0
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---------------------------------------------------------------------------
# Strict warnings (applied only to our own targets, not third-party code)
# ---------------------------------------------------------------------------
function(netpulse_enable_warnings target)
  target_compile_options(${target} PRIVATE -Wall -Wextra -Werror)
endfunction()

# ---------------------------------------------------------------------------
# Core library (header-only for now; sources will be added in later steps)
# ---------------------------------------------------------------------------
add_library(netpulse_core INTERFACE)
target_include_directories(netpulse_core INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(netpulse_core INTERFACE cxx_std_20)
target_link_libraries(netpulse_core INTERFACE PCAP::PCAP Threads::Threads)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
enable_testing()
include(GoogleTest)

add_executable(netpulse_tests
  tests/test_smoke.cpp
)
netpulse_enable_warnings(netpulse_tests)
target_link_libraries(netpulse_tests PRIVATE
  netpulse_core
  GTest::gtest_main
)
gtest_discover_tests(netpulse_tests)