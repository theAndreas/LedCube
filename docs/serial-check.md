# Checking the serial port on the board

What is left of W-4 of the [roadmap](roadmap.md), as simavr has no USB chip: whether each message
reaches the firmware on a real Mega through its USB chip, and whether the 2 s are enough that the
control program waits after it opened the port, which resets the board. It has not been run on a
board yet; the script was tried on a simulated port alone.

## 1. Wiring

With the power off:

| Mega | Cube |
|---|---|
| D51 | SER |
| D52 | SRCLK |
| D53 | RCLK |
| D12 | OE of the layers' 74HC595, by the adapter of D-10 or pin 5 of SV5 |
| GND | GND |

- **D12 only where OE is not tied to ground**, as it is on the 2x board without the adapter: the
  pin would drive a short circuit.
- **A 5 V supply of its own** for the cube, its ground joined with the Mega's: with every LED on
  the cube takes some 570 mA, too much for USB.

`examples/WiringCheck` shows first whether the cube itself is in order, as
[wiring.md](wiring.md#checking-the-wiring) says.

## 2. The firmware

On the host the Mega is plugged into, as a dev container sees its port only where it was given it.
It takes arduino-cli with the core `arduino:avr`, and Utl and AtmegaTimer at the versions
`library.properties` pins. From the root of the repository:

```bash
ls /dev/ttyACM* /dev/ttyUSB*                    # the port on Linux
ls /dev/cu.usb* /dev/cu.wch*                    # the port on macOS
PORT=/dev/ttyACM0

arduino-cli compile --fqbn arduino:avr:mega --library . \
  --build-property "compiler.cpp.extra_flags=-std=gnu++17" \
  --upload --port "$PORT" extras/firmware
```

The cube then plays the playlist.

## 3. The check

With the Serial Monitor and the control program closed, as they would take the answers:

```bash
python3 extras/firmware/check_serial.py "$PORT"
```

It takes one to two minutes. It sets the time of day and the effect that plays alone, and leaves
the playlist playing.

## 4. The result

| Output | Good | Otherwise |
|---|---|---|
| `Start: after 2.00 s` | 5 of 5 answered | The control program has to wait longer: `kMillisecondsToStart` in `extras/control/serial/MessageLink.cpp`. |
| `Start: after 1.00 s` to `1.75 s` | Any: they show the margin | Where only 2.00 s is answered, the margin is small. |
| `Status: ... U=` | A small number, 1 to 3 | A large one: opening the port did not reset the board, and the lines `Start` say nothing. |
| `Playlist`, `Effect 65` | 0 of 500 wrong | Bytes are lost; the lines below show the first five messages and what was answered. |

In simavr the slowest answer took 40 ms. Through USB it may take somewhat longer; the control
program waits 1 s for it. The numbers measured go into W-4 of the roadmap.
