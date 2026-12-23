# The firmware of the cube

A sketch for the Arduino Mega 2560 that plays the library's effects and its texts in a playlist,
the effects of `examples/Effects` with one of the five texts after every eighth, each running the
text `LedCube` from RAM. It dims by OE of the layers' 74HC595, wired from pin 5 of SV5 of the 2x
board to D12 of the Mega; D9, which the examples take on the Uno, lies on a slow port of the
Mega. The serial port is open at 115200 baud, for the messages of a program on the PC that are to
control it (`docs/roadmap.md`, W-2).

It is built in gnu++17, as the parser of the messages asks, while the library stays at C++11:

```bash
make firmware
```

The Arduino IDE builds it as well, with the Mega chosen as the board, once the library, Utl and
AtmegaTimer are installed; it takes the core's gnu++11 then, which suffices as long as nothing in
the sketch asks for more.
