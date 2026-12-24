patch

The firmware no longer stands still while it writes its settings.

- **The settings in the EEPROM:** written a byte at a time while the show goes on and messages are
  read; before, the cube stood still for up to 0.7 s, and messages sent meanwhile could be lost.
  The action save, `1 -A5`, still answers only once they are written.
- **The messages' page** asks to wait for the answer before the next message is sent, as the board
  loses what comes in beyond 63 bytes while it draws.
