patch

The firmware notices when a loss of power cut the write of its settings short, rather than start
with some of the old and some of the new ones.

- **The settings in the EEPROM** are checked by a CRC of 16 bits. The sum of 8 bits before could
  take a write cut short for a whole one. Settings the firmware saved before are not read any more:
  it starts on its own once, until they are saved again.
