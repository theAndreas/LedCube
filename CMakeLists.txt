# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The tests on the host: the library against a mock of the Arduino core, on GoogleTest. The
# library is built as gnu++11, as avr-gcc builds it for Arduino; only the tests are C++17,
# which GoogleTest needs; the presets cxx20 and clang-cxx20 build all of it as C++20. The
# warnings and the presets' instrumentation come from cmake/checks.cmake.
#
#   cmake --workflow --preset default    # the tests
#   make cxx20                           # the tests as C++20, by GCC and by clang
#   cmake --workflow --preset sanitize   # under ASan and UBSan
#   tools/coverage.sh                    # the tests, and what they reach

cmake_minimum_required(VERSION 3.25)
project(LedCube LANGUAGES CXX)
enable_testing()
# For clangd, which reads it through .clangd.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/checks.cmake)

# The standards of the build on the host: the library as gnu++11, the tests as C++17, and what
# must not compile or must warn in both; or, under the presets cxx20 and clang-cxx20, all of it
# as C++20, which removes and changes what C++17 still allows, as an increment of a volatile or a
# reversed operator==.
if(LEDCUBE_CXX20)
  set(library_standard gnu++20)
  set(test_standard cxx_std_20)
  set(check_standards c++20)
else()
  set(library_standard gnu++11)
  set(test_standard cxx_std_17)
  set(check_standards gnu++11 c++17)
endif()

# Utl, in the version library.properties pins for a sketch, so that the tests compile the
# library against the same. Its headers alone: its own CMakeLists.txt builds its tests, against
# a mock of its own, so SOURCE_SUBDIR names a folder it does not have, and FetchContent only
# fetches. SYSTEM, as its headers are not the project's to warn about.
file(STRINGS library.properties depends REGEX "^depends=")
string(REGEX MATCH "Utl \\(=([0-9.]+)\\)" utl_depends "${depends}")
if(NOT utl_depends)
  message(FATAL_ERROR "library.properties pins no version of Utl in its depends=.")
endif()
include(FetchContent)
FetchContent_Declare(utl GIT_REPOSITORY https://github.com/theAndreas/Utl.git
                         GIT_TAG v${CMAKE_MATCH_1} GIT_SHALLOW TRUE SOURCE_SUBDIR headers-only)
FetchContent_MakeAvailable(utl)
add_library(utl INTERFACE)
target_include_directories(utl SYSTEM INTERFACE ${utl_SOURCE_DIR}/src)

find_package(GTest REQUIRED)
include(GoogleTest)

# Recursive, as a module has a folder of its own (docs/coding-style.md F-12). A test is named as
# the class it tests and Test, or a family of functions and _test (testing.md TS-5); the mock
# and the cases of what must not compile are no tests of their own.
file(GLOB_RECURSE library_sources CONFIGURE_DEPENDS src/ledcube/*.cpp)
file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS test/*Test.cpp test/*_test.cpp)
list(FILTER test_sources EXCLUDE REGEX "/test/(mock|compile_fail|compile_warn)/")
# The simulator (roadmap.md V-1), HOST_CODE of tools/project.sh: the tests build its sources to test
# them, and ledcube_sim builds them with its main().
file(GLOB sim_sources CONFIGURE_DEPENDS sim/*.cpp)
list(FILTER sim_sources EXCLUDE REGEX "/sim/main\\.cpp$")

# One library and one test program per variant: a switch that changes what is compiled makes
# a build of its own. A variant is added with its defines, as add_variant(checked
# LEDCUBE_CHECK_ACCESS=1), and in tools/project.sh for the examples.
function(add_variant name)
  set(defines ${ARGN})

  add_library(ledcube_${name} STATIC ${library_sources} test/mock/Arduino.cpp
                                     test/mock/avr/io.cpp)
  target_include_directories(ledcube_${name} PUBLIC src test/mock)
  target_link_libraries(ledcube_${name} PUBLIC utl)
  target_compile_definitions(ledcube_${name} PUBLIC ${defines})
  target_compile_options(ledcube_${name} PRIVATE -std=${library_standard} ${CHECK_WARNINGS}
                                                  ${CHECK_INSTRUMENT})
  target_link_options(ledcube_${name} PUBLIC ${CHECK_INSTRUMENT})

  add_executable(ledcube_test_${name} ${test_sources} ${sim_sources})
  target_compile_features(ledcube_test_${name} PRIVATE ${test_standard})
  # The root, so that a test includes its helpers as "test/...", as Google wants an include
  # to name the directory.
  target_include_directories(ledcube_test_${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_compile_options(ledcube_test_${name} PRIVATE ${CHECK_WARNINGS}
                                                       ${CHECK_INSTRUMENT})
  target_link_libraries(ledcube_test_${name} PRIVATE ledcube_${name}
                                                      GTest::gtest_main)
  gtest_discover_tests(ledcube_test_${name} TEST_PREFIX ${name}/)
endfunction()

add_variant(default)
add_variant(spi LEDCUBE_USE_SPI=1)

# The simulator, which shows the cube in a terminal: `make sim`.
add_executable(ledcube_sim ${sim_sources} sim/main.cpp)
target_compile_features(ledcube_sim PRIVATE ${test_standard})
target_include_directories(ledcube_sim PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(ledcube_sim PRIVATE ${CHECK_WARNINGS} ${CHECK_INSTRUMENT})
target_link_libraries(ledcube_sim PRIVATE ledcube_default)

add_compile_fail_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_fail STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_SOURCE_DIR}/src)
add_compile_warn_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_warn STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_SOURCE_DIR}/src)
