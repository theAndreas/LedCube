# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The project's own targets, which the Makefile includes; the template wrote this file once, and
# `copier update` leaves it alone. A target with a `## ` comment is listed by `make`, and one
# added to PROJECT_CHECKS is part of `make check`:
#
#   PROJECT_CHECKS += sizes
#
#   sizes: ## The README's table of flash and RAM against the build
#   	tools/sizes.sh

.PHONY: sim

# Built by the preset of the tests, as `make headers` configures it; Ctrl+C ends it.
sim: ## The simulator: the library's animations in the terminal, as the cube shows them
	cmake --preset default >/dev/null
	cmake --build build/host --target ledcube_sim
	build/host/ledcube_sim

.PHONY: control

# Built by the preset of the tests, which builds it where wxWidgets is installed, as in the dev
# container; closing its window ends it.
control: ## The control program: the firmware on a simulated board, its cube in 3D, a panel and a console
	cmake --preset default | sed -n '/wxWidgets not found/p'
	cmake --build build/host --target ledcube_control
	build/host/ledcube_control

.PHONY: web web-build

# The emsdk, about 1.8 GB, is installed into build/emsdk-<version> at the first run, so that
# `make check` leaves it out; .github/workflows/web.yml runs it for every pull request.
web-build: ## The simulator for the browser: built into build/web, its smoke test in Node.js
	cmake --preset default >/dev/null
	sim/web/build.sh

# Ctrl+C ends the server.
web: web-build ## The simulator in the browser, as web-build, served at http://localhost:8000
	python3 -m http.server --bind 127.0.0.1 --directory build/web 8000

.PHONY: firmware

# Part of `make check`; .github/workflows/firmware.yml runs it for every pull request.
PROJECT_CHECKS += firmware

# The firmware answers message 8 with the library's version, which a release writes in.
VERSION_HEADERS += extras/firmware/src/Version.h

# BOARD=mega or BOARD=stm32 builds it for the one alone: CI runs the two side by side.
firmware: ## The firmware of extras/firmware/ for the Mega and the Black Pill, failing on a warning; its sizes against the README, FIX=1 writes them
	tools/firmware.sh $(if $(FIX),--fix) $(BOARD)
