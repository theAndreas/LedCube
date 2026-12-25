#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Builds the simulator for the browser (roadmap.md V-2) into build/web: the library, the mock of the
# core and sim/ as WebAssembly by Emscripten, beside the page of sim/web/ that shows the cube in
# 3D. Emscripten comes as the emsdk of EMSDK_VERSION, installed into build/emsdk-<version> at
# the first run, about 1.8 GB, so that another version comes into a folder of its own; Utl from
# build/host, where `cmake --preset default` fetches it. Ends with a
# smoke test of the WebAssembly in Node.js. `make web` runs it and serves the page.

set -euo pipefail

# shellcheck source=tools/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/../../tools/common.sh"

readonly EMSDK_VERSION="7.0.0"
readonly EMSDK_DIR="${ROOT_DIR}/build/emsdk-${EMSDK_VERSION}"
readonly WEB_DIR="${ROOT_DIR}/build/web"
readonly UTL_DIR="${ROOT_DIR}/build/host/_deps/utl-src/src"
# What JavaScript calls, sim/exports.h, and what it reads the rows from.
readonly EXPORTED_FUNCTIONS="_SimulatorSeed,_SimulatorBegin,_SimulatorAdvance,_SimulatorNow,_SimulatorLook"
readonly EXPORTED_RUNTIME_METHODS="HEAPU8"

# Installs and activates the emsdk of EMSDK_VERSION, unless it is there; the install, once,
# shows what it downloads.
install_emsdk() {
  if [[ ! -d "${EMSDK_DIR}" ]]; then
    download git clone --quiet --depth 1 --branch "${EMSDK_VERSION}" \
      https://github.com/emscripten-core/emsdk.git "${EMSDK_DIR}"
  fi
  download "${EMSDK_DIR}/emsdk" install "${EMSDK_VERSION}"
  "${EMSDK_DIR}/emsdk" activate "${EMSDK_VERSION}" >/dev/null
}

main() {
  if [[ ! -d "${UTL_DIR}" ]]; then
    err "No Utl in ${UTL_DIR}: run \`cmake --preset default\` first, as \`make web\` does."
    return 1
  fi
  install_emsdk
  # shellcheck source=/dev/null
  if ! source "${EMSDK_DIR}/emsdk_env.sh" >/dev/null 2>&1; then
    err "The emsdk in ${EMSDK_DIR} sets up no environment: remove the folder and run again."
    return 1
  fi

  # Those of the tests' build but the tests, and sim/ but its main() for the terminal.
  local sources
  cd "${ROOT_DIR}"
  list_files sources '\.cpp$' 'src/ledcube/*' 'test/mock/*' 'sim/*' ':!sim/main.cpp' \
    ':!sim/web/*'
  mkdir -p "${WEB_DIR}"
  # Utl's sources, which the library takes, on their own: without the warnings below, as they are
  # not the project's code; -w leaves the narrowing to an int_fast16_t of 16 bits, as Emscripten
  # has it, an error.
  em++ -std=c++17 -O2 -w -Wno-c++11-narrowing -r -isystem "${ROOT_DIR}/test/mock" -isystem "${UTL_DIR}" \
    "${UTL_DIR}"/utl/*.cpp -o "${WEB_DIR}/utl.o"
  # The warnings of the tests' build, as cmake/checks.cmake sets them, as errors.
  em++ -std=c++17 -O2 -Wall -Wextra -Wconversion -Wsign-conversion -Wshadow -Werror \
    -I "${ROOT_DIR}" -I "${ROOT_DIR}/src" -I "${ROOT_DIR}/test/mock" -isystem "${UTL_DIR}" \
    -sMODULARIZE=1 -sEXPORT_ES6=1 -sEXPORT_NAME=createSimulator -sENVIRONMENT=web,node \
    -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_FUNCTIONS="${EXPORTED_FUNCTIONS}" \
    -sEXPORTED_RUNTIME_METHODS="${EXPORTED_RUNTIME_METHODS}" \
    "${sources[@]}" "${WEB_DIR}/utl.o" -o "${WEB_DIR}/simulator.mjs"
  cp "${ROOT_DIR}/sim/web/index.html" "${ROOT_DIR}/sim/web/cube.mjs" "${WEB_DIR}/"

  node "${ROOT_DIR}/sim/web/smoke_test.mjs" "${WEB_DIR}/simulator.mjs"
}

main "$@"
