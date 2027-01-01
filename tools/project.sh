#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# What the scripts in tools/ need to know of this project. tools/common.sh sources it after
# its own defaults, so what is defined here wins. The template wrote this file once; it is the
# project's, and `copier update` leaves it alone. What it may define:
#
#   NAMESPACE            the library's namespace; tools/docs.sh lets gaps in
#                        NAMESPACE::internal pass
#   TARGETS              the targets the project is built for, each a name of lower case,
#                        digits and -, which names its folders of build/; one, board, if not
#                        set. Each takes the settings below, from BUILD_SYSTEM to
#                        EXAMPLES, as they are set here, and target_settings() changes them
#                        for a target
#   SIZES_TARGETS        the targets the table of flash and RAM shows, names of TARGETS; all of
#                        them if not set. One left out is built, checked and run in simavr as
#                        any other, as a target that exists for a check alone, not for those
#                        who use the project, whose sizes they never get
#   BUILD_SYSTEM        what builds a target: arduino-cli, cmake with a toolchain file, or
#                        platformio through a platformio.ini
#   CMAKE_TOOLCHAIN      for cmake: the toolchain file, as cmake/toolchains/avr-gcc.cmake
#   CMAKE_DEFINES        for cmake: what the toolchain file is told, as the part and its clock,
#                        an array of -D options
#   PIO_DIR              for platformio: the folder of the platformio.ini, as platform/avr of
#                        a firmware or extras/platformio of a library
#   PIO_ENV              for platformio: its environment the target is
#   FQBN                 for arduino-cli: the board the examples are compiled for
#   ARDUINO_CORE         for arduino-cli: the cores, pinned, as arduino-cli installs them, an
#                        array: the board's, and another whose tools it takes, as a third
#                        party's that compiles with the avr-gcc of arduino:avr;
#                        target_settings() sets it whole, ARDUINO_CORE=(...)
#   ARDUINO_BOARD_URLS   for arduino-cli: the index of a third-party core, for update-index
#   SIMAVR_MCU           what simavr runs examples/SelfCheck as; empty: no run in simavr
#   SIMAVR_FREQUENCY     its clock, in Hz
#   DATABASE_EXAMPLE     for arduino-cli: the example whose flags tools/tidy.sh takes for all
#   SELF_CHECK_EXAMPLE   the example tools/self_check.sh runs
#   EXAMPLES             for arduino-cli: the examples the target compiles and clang-tidy reads
#                        with its flags, names of folders of examples/; all of them if not set.
#                        An example of one board's alone, as of a timer only it has, is left
#                        out of the others'; one that no target compiles fails make tidy
#   VARIANTS             the builds every example is compiled in, see variant_flags()
#   TIDY_VARIANTS        the variants clang-tidy and cppcheck read: those whose defines change
#                        the code. clangd reads the database of the first, on the first target
#   DOCS_INTERNAL_API    a regex of the files in NAMESPACE::internal that are API after all,
#                        such as a base a public class takes members from
#   CPPCHECK             0 if cppcheck cannot parse the library, with the reason; else 1
#   COVERAGE_MINIMUM     the percentages of lines, branches and conditions of src/ the tests
#                        have to reach, in that order; 100 100 100 if not set. Lower only for
#                        a project brought in below them, at what it reaches, and raised as
#                        it reaches more (testing.md TS-4)
#   HOST_CODE            folders of code that runs on the host beside the library, as a
#                        simulator, built by CMakeLists.txt: tools/lint.sh formats and checks
#                        them as src/, tools/tidy.sh reads them with the tests
#   TIDY_SKIP            folders tools/tidy.sh leaves out, as a backend's tests built by a
#                        script of their own: a target of tools/project.mk reads them with
#                        clang-tidy and the database that script writes
#
#   target_settings TARGET  sets what differs for a target, as its FQBN; TARGET is set as well
#   variant_flags VARIANT   prints the compiler flags of a variant, one per line
#   cppcheck_flags          prints further flags of cppcheck, one per line, after those of
#                           tools/cppcheck.sh: an include folder, a --suppressions-list, a later
#                           --std
#   docs_inputs             prints the input folders of each run of Doxygen, one line a run,
#                           where one run over all would merge classes of the same name, as a
#                           firmware's backends each have a Pixels; none, one run over INPUT
#   prepare                 builds what compiling needs beyond the core, such as a plugin
#   check_elf VARIANT ELF   fails if a compiled example is wrong in a way no warning says
#   coverage_suites         runs the project's tests that CMakeLists.txt does not build, with
#                           --coverage, and prints the folders their counts lie in, one per line:
#                           tools/coverage.sh reads them with the tests', and COVERAGE_MINIMUM is
#                           what all of them reach together. It removes their counts of an
#                           earlier run first, as these would add to this one

# shellcheck disable=SC2034  # read by the scripts that source this file

# A second target is a name in TARGETS and what differs for it in target_settings():
#
#   TARGETS=(uno mega)
#   target_settings() {
#     case "$1" in
#       mega)
#         FQBN="arduino:avr:mega"
#         SIMAVR_MCU="atmega2560"
#         ;;
#     esac
#   }

NAMESPACE="ledcube"
# The Mega 2560 for the firmware of M10, which does not fit the Uno (roadmap.md U-6, W-1), and the
# Black Pill, an STM32F411CE (U-1, U-3), stm32 with the pins written one by one and stm32-spi through
# the hardware SPI: a target of its own, as BamTimer, and with it Levels, does not compile there
# without the SPI (U-7), and a target compiles the same examples in each of its variants.
TARGETS=(uno mega stm32 stm32-spi)
# The STM32 is left out of the README's table until it has run on the board.
SIZES_TARGETS=(uno mega)
# The examples every board runs: those of Timer alone. Demo reaches into AtmegaTimer and SelfCheck
# into the registers of the AVR; Levels takes BamTimer, on the STM32 only by the SPI. Effects, with
# every effect of the library, takes more than the 32 KB of flash of the Uno.
COMMON_EXAMPLES=(AnalogClock Brightness CirclingTime FewEffects SineWave Texts WiringCheck)
target_settings() {
  # select_target() sets the variants back for no target, so each gets its own here.
  VARIANTS=(default spi)
  TIDY_VARIANTS=(default spi)
  EXAMPLES=()  # all of them
  case "$1" in
    uno)
      EXAMPLES=("${COMMON_EXAMPLES[@]}" Demo Levels SelfCheck)
      ;;
    mega)
      FQBN="arduino:avr:mega"
      SIMAVR_MCU="atmega2560"
      ;;
    stm32 | stm32-spi)
      FQBN="STMicroelectronics:stm32:GenF4:pnum=BLACKPILL_F411CE"
      ARDUINO_CORE=(STMicroelectronics:stm32@3.1.0)
      ARDUINO_BOARD_URLS="https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json"
      # simavr runs an AVR alone.
      SIMAVR_MCU=""
      DATABASE_EXAMPLE="Brightness"
      EXAMPLES=("${COMMON_EXAMPLES[@]}" Effects)
      VARIANTS=(default)
      TIDY_VARIANTS=(default)
      if [[ "$1" == "stm32-spi" ]]; then
        EXAMPLES+=(Levels)
        VARIANTS=(spi)
        TIDY_VARIANTS=(spi)
      fi
      ;;
  esac
}
FQBN="arduino:avr:uno"
ARDUINO_CORE=(arduino:avr@1.8.8)
ARDUINO_BOARD_URLS=""
SIMAVR_MCU="atmega328p"
SIMAVR_FREQUENCY="16000000"

# One build of each example, as avr-gcc builds it by default. A variant whose defines take
# other branches of #if, a switch for checks the library makes only on request, is added here
# and in TIDY_VARIANTS, its flags in variant_flags():
#
#   VARIANTS=(default checked)
#   TIDY_VARIANTS=(default checked)
#   variant_flags() {
#     case "$1" in
#       checked) echo "-DLEDCUBE_CHECK_ACCESS=1" ;;
#     esac
#   }
# spi: the chain shifted out through the hardware SPI, roadmap.md D-2.
VARIANTS=(default spi)
TIDY_VARIANTS=(default spi)
variant_flags() {
  case "$1" in
    spi) echo "-DLEDCUBE_USE_SPI=1" ;;
  esac
}

# The only example yet; a SelfCheck for simavr is still to be written (docs/roadmap.md).
DATABASE_EXAMPLE="Demo"
SELF_CHECK_EXAMPLE="SelfCheck"

# The base whose functions the timers give a sketch (documentation.md).
DOCS_INTERNAL_API="src/ledcube/hardware/LayerState\\.h"

# The simulator, which shows the cube in a terminal (roadmap.md V-1): linted and read by clang-tidy
# as src/ is, tested in test/unit/sim/ and test/multi_unit/sim/. The firmware's own code
# (roadmap.md W-2), tested in test/unit/firmware/. And the control program (roadmap.md W-3), tested
# in test/unit/control/ and test/multi_unit/control/ but its window of wxWidgets.
HOST_CODE=(sim extras/firmware/src extras/control)

# The libraries the library depends on, as library.properties pins them, for arduino-cli; the
# tests on the host fetch the same versions through CMakeLists.txt. One that the Library Manager
# does not list yet is installed from its repository, at the tag v<version>; arduino-cli takes a
# repository only where unsafe installs are on, for this one call.
declare -A GIT_LIBRARIES=([Utl]=https://github.com/theAndreas/Utl.git
  [AtmegaTimer]=https://github.com/theAndreas/AtmegaTimer.git)

prepare() {
  local depends
  local library
  local name
  local version
  depends="$(sed -n 's/^depends=//p' "${ROOT_DIR}/library.properties")"
  local IFS=','
  for library in ${depends}; do
    name="$(sed -E 's/^ *(.*[^ ]) *\(=([^)]+)\) *$/\1/' <<<"${library}")"
    version="$(sed -E 's/^ *(.*[^ ]) *\(=([^)]+)\) *$/\2/' <<<"${library}")"
    if [[ -n "${GIT_LIBRARIES[${name}]:-}" ]]; then
      ARDUINO_LIBRARY_ENABLE_UNSAFE_INSTALL=true download arduino-cli lib install \
        --git-url "${GIT_LIBRARIES[${name}]}#v${version}"
    else
      download arduino-cli lib install "${name}@${version}"
    fi
  done
}
