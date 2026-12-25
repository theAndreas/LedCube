#!/usr/bin/env python3
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks the serial port of the firmware on a real board, as docs/serial-check.md says.

First whether the board answers a message 1 s to 2 s after its port was opened, which
resets it; then whether any of 500 messages is lost while the playlist plays, and of 500 while
effect 65 does, which takes the longest to draw. It sets the time of day and the effect that
plays alone, and leaves the playlist playing. For Linux and macOS.

Usage:
    extras/firmware/check_serial.py PORT
"""

import argparse
import os
import select
import termios
import time
import tty

WAITS = (1.0, 1.25, 1.5, 1.75, 2.0)
OPENINGS = 5
MESSAGES = 500
SECONDS_TO_ANSWER = 1.0


def open_port(path):
    """Opens the port raw at 115200 baud; its close resets the board at the next opening."""
    port = os.open(path, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    tty.setraw(port)
    attributes = termios.tcgetattr(port)
    attributes[2] |= termios.CLOCAL | termios.CREAD | termios.HUPCL
    attributes[4] = attributes[5] = termios.B115200
    termios.tcsetattr(port, termios.TCSANOW, attributes)
    return port


def ask(port, line):
    """Returns the answer to `line`, None where none came in time, and the seconds it took."""
    termios.tcflush(port, termios.TCIFLUSH)
    os.write(port, line.encode() + b'\n')
    start = time.monotonic()
    received = b''
    while b'\n' not in received:
        left = start + SECONDS_TO_ANSWER - time.monotonic()
        if left <= 0 or not select.select([port], [], [], left)[0]:
            return None, SECONDS_TO_ANSWER
        received += os.read(port, 256)
    answer = received.split(b'\n')[0].decode('ascii', 'replace').strip()
    return answer, time.monotonic() - start


def check_start(path):
    """Prints how many openings the board answered after, for each wait."""
    for wait in WAITS:
        answered = 0
        for _ in range(OPENINGS):
            port = open_port(path)
            time.sleep(wait)
            answer, _ = ask(port, '8')
            answered += answer is not None and answer.startswith('8 V=')
            os.close(port)
            time.sleep(0.5)
        print(f'Start: after {wait:.2f} s, {answered} of {OPENINGS} answered', flush=True)


def check_loss(port, name):
    """Prints how many messages were not answered with the time of day they set."""
    wrong = []
    slowest = 0.0
    for number in range(MESSAGES):
        hour, minute = number % 24, number % 60
        # Near the 50 characters a line may have, and of a setting the EEPROM does not keep.
        line = f'7 -H1 -M10 -H2 -M20 -H3 -M30 -H4 -M40 -H{hour} -M{minute}'
        answer, seconds = ask(port, line)
        slowest = max(slowest, seconds)
        if answer != f'7 H={hour} M={minute}':
            wrong.append((line, answer))
    print(
        f'{name}: {len(wrong)} of {MESSAGES} wrong, slowest answer {slowest * 1000:.0f} ms',
        flush=True,
    )
    for line, answer in wrong[:5]:
        print(f'    {line} -> {answer}')


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('port', help='as /dev/ttyACM0 or /dev/cu.usbmodem1101')
    path = parser.parse_args().port

    check_start(path)
    port = open_port(path)
    time.sleep(3)
    print('Status:', ask(port, '8')[0])
    ask(port, '4 -A1')
    check_loss(port, 'Playlist')
    ask(port, '3 -E65')
    check_loss(port, 'Effect 65')
    ask(port, '4 -A1')
    os.close(port)


if __name__ == '__main__':
    main()
