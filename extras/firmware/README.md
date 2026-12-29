# The firmware of the cube

A sketch for the Arduino Mega 2560 that plays the library's effects, its texts and its clocks in a
playlist: the effects of `examples/Effects`,
with one of the five texts after the 18th, 36th, 54th, 72nd and last, each running the text
`LedCube` from RAM, and the time of day at the end. It dims by OE of the layers' 74HC595, wired from
pin 5 of SV5 of the 2x board to D12 of the Mega; D9, which the examples take on the Uno, lies on a
slow port of the Mega.

A program on the PC, or the Serial Monitor, controls it by messages through the serial port at
115200 baud, one a line, as [docs/serial-commands.md](../../docs/serial-commands.md) gives them:
start and stop, the brightness, an effect or a text alone and its speed, the playlist in order or
shuffled, the text, voxels one by one, and the time of day; each is answered with its values.
It keeps what they set in the EEPROM across a reset, but the time of day, as the messages' page
says.
`src/` holds the code of the messages, which the tests on the host build as well
(`test/unit/firmware/`).
[docs/serial-check.md](../../docs/serial-check.md) checks the serial port on a real board, by
`check_serial.py`.

It is built in gnu++17 while the library stays at C++11:

```bash
make firmware
```

This checks the table of its flash and RAM in the [README](../../README.md#the-firmware) of the
library as well; `make firmware FIX=1` writes what it measures.

It takes C++17, which the core of the Arduino IDE, at gnu++11, does not give: in the IDE, with the
Mega chosen as the board and the library, Utl and AtmegaTimer installed, it needs `-std=gnu++17`
among the board's flags of C++, as `tools/firmware.sh` gives it to arduino-cli.
