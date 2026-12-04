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
