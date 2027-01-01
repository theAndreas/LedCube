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

# At most three compilers at once, whatever the number of cores: a source with every effect in it,
# as SimulatedBoard.cpp, takes up to 4.5 GB under --coverage or the sanitizers, and a few of them
# side by side, as Ninja's default of two jobs more than cores starts them, need more than the
# 16 GB of a CI runner. Before the first target, which takes the pool as it is made.
set_property(GLOBAL PROPERTY JOB_POOLS compile=3)
set(CMAKE_JOB_POOL_COMPILE compile)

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
# library against the same. Its headers here, its sources below: its own CMakeLists.txt builds
# its tests, against a mock of its own, so SOURCE_SUBDIR names a folder it does not have, and
# FetchContent only fetches. SYSTEM, as its headers are not the project's to warn about.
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

# The mock of the Arduino core and of the registers, which the library and AtmegaTimer share.
add_library(ledcube_mock STATIC test/mock/Arduino.cpp test/mock/HardwareTimer.cpp
                               test/mock/SPI.cpp test/mock/avr/eeprom.cpp test/mock/avr/io.cpp)
target_include_directories(ledcube_mock PUBLIC test/mock)
target_link_libraries(ledcube_mock PUBLIC utl)
target_compile_options(ledcube_mock PRIVATE -std=${library_standard} ${CHECK_WARNINGS}
                                            ${CHECK_INSTRUMENT})

# AtmegaTimer, in the version library.properties pins, fetched as Utl is. The tests build what
# the library takes of it, Timer1 in CTC and its compare match B, against the mock of the
# registers, so that they run the timer the library drives rather than a fake of it; its
# interrupts are functions there, which a test calls as the board would. Not the project's code
# to warn about, so without its warnings, and not the project's to count, so without --coverage,
# which counts src/ alone; under the sanitizers as the tests are.
string(REGEX MATCH "AtmegaTimer \\(=([0-9.]+)\\)" atmega_timer_depends "${depends}")
if(NOT atmega_timer_depends)
  message(FATAL_ERROR "library.properties pins no version of AtmegaTimer in its depends=.")
endif()
FetchContent_Declare(atmega_timer GIT_REPOSITORY https://github.com/theAndreas/AtmegaTimer.git
                                  GIT_TAG v${CMAKE_MATCH_1} GIT_SHALLOW TRUE
                                  SOURCE_SUBDIR headers-only)
FetchContent_MakeAvailable(atmega_timer)
set(atmega_timer_sources Error.cpp Timer16/timer16_traits.cpp Timer1/timer1_ctc.cpp
                         Timer1/timer1_compare_b.cpp)
list(TRANSFORM atmega_timer_sources PREPEND ${atmega_timer_SOURCE_DIR}/src/atmega_timer/)
add_library(atmega_timer STATIC ${atmega_timer_sources})
target_include_directories(atmega_timer SYSTEM PUBLIC ${atmega_timer_SOURCE_DIR}/src)
target_link_libraries(atmega_timer PUBLIC ledcube_mock utl_sources)
set(atmega_timer_instrument ${CHECK_INSTRUMENT})
list(REMOVE_ITEM atmega_timer_instrument --coverage -fcondition-coverage)
target_compile_options(atmega_timer PRIVATE -std=${library_standard} ${atmega_timer_instrument})

# Utl's sources, which the library takes, its sine, random numbers and UTF-8, and the firmware's
# messages, its commands and the parts they call: built against the mock, as AtmegaTimer is,
# without its warnings and coverage, as it is not the project's code.
file(GLOB_RECURSE utl_sources CONFIGURE_DEPENDS ${utl_SOURCE_DIR}/src/utl/*.cpp)
add_library(utl_sources STATIC ${utl_sources})
target_link_libraries(utl_sources PUBLIC ledcube_mock)
set(utl_instrument ${CHECK_INSTRUMENT})
list(REMOVE_ITEM utl_instrument --coverage -fcondition-coverage)
target_compile_options(utl_sources PRIVATE -std=${library_standard} ${utl_instrument})

find_package(GTest REQUIRED)
include(GoogleTest)

# Recursive, as a module has a folder of its own (docs/coding-style.md F-12).
file(GLOB_RECURSE library_sources CONFIGURE_DEPENDS src/ledcube/*.cpp)
# The simulator (roadmap.md V-1), HOST_CODE of tools/project.sh: the tests build its sources to test
# them, and ledcube_sim builds them with its main().
file(GLOB sim_sources CONFIGURE_DEPENDS sim/*.cpp)
list(FILTER sim_sources EXCLUDE REGEX "/sim/main\\.cpp$")
# The firmware's own code (roadmap.md W-2), HOST_CODE as the simulator is: built with it, so that the
# tests reach its messages; in C++17, as the firmware is built in gnu++17.
file(GLOB firmware_sources CONFIGURE_DEPENDS extras/firmware/src/*.cpp)
# The control program's own code (roadmap.md W-3), HOST_CODE as the simulator is: what it does
# without its window, the firmware on the host and its messages, built with the firmware, so
# that the tests reach it; its window, of wxWidgets, is ledcube_control below.
file(GLOB control_sources CONFIGURE_DEPENDS extras/control/board/*.cpp
                                            extras/control/messages/*.cpp
                                            extras/control/serial/*.cpp
                                            extras/control/view/*.cpp)

# One library and its test programs, one per level of test (add_host_tests() of
# cmake/checks.cmake), per variant: a switch that changes what is compiled makes
# a build of its own. A variant is added with its defines, as add_variant(checked
# LEDCUBE_CHECK_ACCESS=1), and in tools/project.sh for the examples.
function(add_variant name)
  set(defines ${ARGN})

  add_library(ledcube_${name} STATIC ${library_sources})
  target_include_directories(ledcube_${name} PUBLIC src)
  target_link_libraries(ledcube_${name} PUBLIC ledcube_mock atmega_timer utl_sources)
  target_compile_definitions(ledcube_${name} PUBLIC ${defines})
  target_compile_options(ledcube_${name} PRIVATE -std=${library_standard} ${CHECK_WARNINGS}
                                                  ${CHECK_INSTRUMENT})
  target_link_options(ledcube_${name} PUBLIC ${CHECK_INSTRUMENT})

  # The simulator on top of the library, which the tests take as theirs, as add_host_tests()
  # links one library: its tests lie in test/unit/sim/ and test/multi_unit/sim/, and the
  # library's tests read the pins back through its model of the 74HC595 chain.
  add_library(ledcube_host_${name} STATIC ${sim_sources} ${firmware_sources}
                                         ${control_sources})
  target_compile_features(ledcube_host_${name} PRIVATE ${test_standard})
  target_include_directories(ledcube_host_${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_compile_options(ledcube_host_${name} PRIVATE ${CHECK_WARNINGS} ${CHECK_INSTRUMENT})
  target_link_libraries(ledcube_host_${name} PUBLIC ledcube_${name})

  add_host_tests(VARIANT ${name} LIBRARY ledcube_host_${name} FEATURE ${test_standard}
                 NO_PRETTY_VALUES)

  # TS-37: a source of test/support/ is part of every test program, but TestShow.cpp of the unit
  # tests' alone, as no other level uses it and it has every effect in it: a minute or more and
  # 3 GB for each program that compiles it.
  foreach(level IN ITEMS multi_unit component)
    set(program ledcube_test_${name}_${level})
    get_target_property(sources ${program} SOURCES)
    list(FILTER sources EXCLUDE REGEX "/test/support/TestShow\\.cpp$")
    set_property(TARGET ${program} PROPERTY SOURCES ${sources})
  endforeach()
endfunction()

add_variant(default)
add_variant(spi LEDCUBE_USE_SPI=1)

# The simulator, which shows the cube in a terminal: `make sim`.
add_executable(ledcube_sim ${sim_sources} sim/main.cpp)
target_compile_features(ledcube_sim PRIVATE ${test_standard})
target_include_directories(ledcube_sim PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(ledcube_sim PRIVATE ${CHECK_WARNINGS} ${CHECK_INSTRUMENT})
target_link_libraries(ledcube_sim PRIVATE ledcube_default)

# The control program (roadmap.md W-3), in a window of wxWidgets: `make control`. Its code but the
# window lies in ledcube_host_default; wxWidgets' headers as a system's, as they are not the
# project's to warn about. Left out where wxWidgets 3.2 is missing, as on a host outside the dev
# container; `make tidy` then fails on the window's sources, which no build compiles.
find_package(wxWidgets 3.2 COMPONENTS core base)
if(wxWidgets_FOUND)
  file(GLOB control_window_sources CONFIGURE_DEPENDS extras/control/window/*.cpp)
  add_executable(ledcube_control ${control_window_sources})
  target_compile_features(ledcube_control PRIVATE ${test_standard})
  target_include_directories(ledcube_control PRIVATE ${CMAKE_SOURCE_DIR})
  target_include_directories(ledcube_control SYSTEM PRIVATE ${wxWidgets_INCLUDE_DIRS})
  target_compile_definitions(ledcube_control PRIVATE ${wxWidgets_DEFINITIONS})
  target_compile_options(ledcube_control PRIVATE ${wxWidgets_CXX_FLAGS} ${CHECK_WARNINGS}
                                                 ${CHECK_INSTRUMENT})
  target_link_options(ledcube_control PRIVATE ${CHECK_INSTRUMENT})
  target_link_libraries(ledcube_control PRIVATE ledcube_host_default ${wxWidgets_LIBRARIES})
else()
  message(STATUS "wxWidgets not found: the control program, ledcube_control, is left out.")
endif()

add_compile_fail_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_fail STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_SOURCE_DIR}/src ${atmega_timer_SOURCE_DIR}/src)
add_compile_warn_tests(DIRECTORY ${CMAKE_SOURCE_DIR}/test/compile_warn STANDARDS ${check_standards}
                       INCLUDES ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/test/mock
                                ${utl_SOURCE_DIR}/src ${atmega_timer_SOURCE_DIR}/src)
# The fuzzers, of what reads text from outside: the answers the control program reads back.
add_fuzzers(DIRECTORY ${CMAKE_SOURCE_DIR}/test/fuzz LIBRARY ledcube_host_default)
