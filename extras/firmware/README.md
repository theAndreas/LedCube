# The firmware of the cube

A sketch for the Arduino Mega 2560 and the Black Pill, an STM32F411CE, that plays the library's
effects, its texts and its clocks in a playlist: the effects of `examples/Effects`, with one of the
five texts after the 18th, 36th, 54th, 72nd and last, each running the text `LedCube` from RAM, and
the time of day at the end. On the Mega it dims by OE of the layers' 74HC595, wired from pin 5 of
SV5 of the 2x board to D12 of the Mega; D9, which the examples take on the Uno, lies on a slow port
of the Mega. What differs on the Black Pill is [below](#on-the-black-pill).

A program on the PC, or the Serial Monitor, controls it by messages through the serial port at
115200 baud, one a line, as [docs/serial-commands.md](../../docs/serial-commands.md) gives them:
start and stop, the brightness, an effect or a text alone and its speed, the playlist in order or
shuffled, the text, voxels one by one, and the time of day; each is answered with its values.
It keeps what they set across a reset, but the time of day, as the messages' page
says.
`src/` holds the code of the messages, which the tests on the host build as well
(`test/unit/firmware/`).
[docs/serial-check.md](../../docs/serial-check.md) checks the serial port on a real board, by
`check_serial.py`.

It is built in gnu++17 while the library stays at C++11:

```bash
make firmware               # for both boards
make firmware BOARD=stm32   # for the Black Pill alone, or mega
```

This checks the table of its flash and RAM in the [README](../../README.md#the-firmware) of the
library as well; `make firmware FIX=1` writes what it measures.

It takes C++17, which the core of the Mega, at gnu++11, does not give: in the IDE, with the
Mega chosen as the board and the library, Utl and AtmegaTimer installed, it needs `-std=gnu++17`
among the board's flags of C++, as `tools/firmware.sh` gives it to arduino-cli.

## On the Black Pill

Built and tested on the host, **not run on the board yet**.

- **The chain** lies at the pins of the core's SPI: SER at PA7, SRCLK at PA5, RCLK at PA4, each
  through a buffer to 5 V, as [display.md](../../docs/display.md#on-an-stm32) says.
- **The serial port** is the board's USB port. In the IDE choose "CDC (generic 'Serial' supersede
  U(S)ART)" under "USB support"; without it, `Serial` lies at PA9 and PA10. The core compiles in
  C++17 by itself.
- **The brightness** takes 0 to 255 as on the Mega, but falls on the 16 levels of the cube, as OE is
  not driven: tie it to ground, as the examples have it.
- **The settings** lie in the last 256 KB of the flash, as the chip has no EEPROM, in two halves.
  Each change is written behind the one before. Once a half is full, after some 440 changes, the
  other is erased: the cube goes dark for 1 to 2 s, the board answers no message, and the time of day
  falls behind by as much. A loss of power, even then, leaves the settings of the change before.
- **The flash** left for the firmware is 256 KB, to which `make firmware` holds it. The IDE does not
  know of the settings behind it.
