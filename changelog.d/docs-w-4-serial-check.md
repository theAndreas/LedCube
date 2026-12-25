patch

A check of the firmware's serial port on a real board.

- **`extras/firmware/check_serial.py`:** counts the messages lost between the PC and the Mega, and how
  soon after its reset the board answers; `docs/serial-check.md` says how to wire the board, run the
  check and read its result.
