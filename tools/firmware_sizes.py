#!/usr/bin/env python3
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks the flash and the RAM of the firmware in README.md against what its build measured.

The firmware is no example, so tools/compile_examples.sh does not build it and its sizes are not
in the table tools/documented_sizes.py checks. They have a table of their own, between the markers

    <!-- firmware-sizes -->
    | Memory of the Mega | The firmware takes | There is | Share |
    ...
    <!-- /firmware-sizes -->

which has to be what arduino-cli reports of the build, read from stdin, byte for byte. --fix
writes it in. A script of the project's own, which tools/firmware.sh calls.

Usage:
    tools/firmware_sizes.py [--fix] < REPORT
"""

import argparse
import re
import sys
from pathlib import Path

README = Path(__file__).resolve().parent.parent / 'README.md'
BLOCK = re.compile(r'(<!-- firmware-sizes -->\n)(.*?)(<!-- /firmware-sizes -->)', re.DOTALL)
# The two lines of arduino-cli: "Sketch uses 75570 bytes (29%) of program storage space. Maximum
# is 253952 bytes." and "Global variables use 1769 bytes (21%) of dynamic memory, leaving 6423
# bytes for local variables. Maximum is 8192 bytes."
REPORTED = {
    'Flash': re.compile(r'^Sketch uses (\d+) bytes.* Maximum is (\d+) bytes', re.MULTILINE),
    'RAM': re.compile(r'^Global variables use (\d+) bytes.* Maximum is (\d+) bytes', re.MULTILINE),
}


def measured_table(report):
    """The table of the sizes `report` gives, or None where it lacks one."""
    rows = ['| Memory of the Mega | The firmware takes | There is | Share |', '|---|---|---|---|']
    for memory, pattern in REPORTED.items():
        found = pattern.search(report)
        if found is None:
            return None
        used, available = (int(number) for number in found.groups())
        # Cut off, not rounded, as arduino-cli prints it.
        share = 100 * used // available
        rows.append(f'| {memory} | {used} | {available} | {share} % |')
    return '\n'.join(rows) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--fix', action='store_true', help='write the measured table into README.md')
    arguments = parser.parse_args()

    measured = measured_table(sys.stdin.read())
    if measured is None:
        print('firmware_sizes.py: arduino-cli reported no flash or no RAM.', file=sys.stderr)
        return 1
    text = README.read_text(encoding='utf-8')
    blocks = list(BLOCK.finditer(text))
    if len(blocks) != 1:
        print('firmware_sizes.py: README.md needs one <!-- firmware-sizes --> block, not '
              f'{len(blocks)}.', file=sys.stderr)
        return 1

    block = blocks[0]
    if block.group(2) == measured:
        print('firmware_sizes.py: the table in README.md is as measured.')
        return 0
    if arguments.fix:
        README.write_text(text[:block.start(2)] + measured + text[block.end(2):], encoding='utf-8')
        print('firmware_sizes.py: the measured table is written into README.md.')
        return 0
    print('firmware_sizes.py: the table in README.md is not what the build measures, which is\n\n'
          f'{measured}\n`make firmware FIX=1` writes it in.', file=sys.stderr)
    return 1


if __name__ == '__main__':
    sys.exit(main())
