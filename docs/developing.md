# Developing

The dev container in [.devcontainer/](../.devcontainer/README.md) carries every tool. `make` lists
every build and check, the same CI runs:

```bash
make setup    # the pinned Arduino core and Utl, once
make lint     # the checks of seconds; make fmt formats
make tests    # the tests on the host
make check    # all of it, warnings as errors, as CI
```

The dev container builds, and the host flashes. On Linux the variant **LedCube (Linux, with the
Arduino)** flashes as well: it hands `/dev/ttyUSB0` to the container, so it starts only with the
board plugged in. The host gives its user access to the board once, here for one with a CH340, whose
ids `lsusb` shows, and the board is then plugged in anew:

```bash
echo 'SUBSYSTEM=="tty", ATTRS{idVendor}=="1a86", ATTRS{idProduct}=="7523", TAG+="uaccess"' |
  sudo tee /etc/udev/rules.d/70-arduino-ch340.rules
sudo udevadm control --reload
```

In the container, with the pins of an example adapted to the cube:

```bash
arduino-cli compile --fqbn arduino:avr:uno --library . examples/Demo
arduino-cli upload --fqbn arduino:avr:uno --port /dev/ttyUSB0 examples/Demo
arduino-cli monitor --port /dev/ttyUSB0 --config baudrate=115200
```

The table of flash and RAM in the [README](../README.md#flash-and-ram) is checked against the build: `make check` fails where it
differs from what `make examples` measures, and `make sizes FIX=1` writes the measured table in.
[examples/SelfCheck](../examples/SelfCheck) runs in simavr what only the board shows. The plan lies
in [roadmap.md](roadmap.md).

`make sim` shows the cube without the board, in the terminal: the library on the host plays a sine
wave and a text, and [sim/](../sim) reads back from its pins what the cube would light, each layer
from above, the front at the bottom, and the cube from the front. Ctrl+C ends it. The effects
of chance differ from one start to the next; the seed is shown below the cube, and
`build/host/ledcube_sim --seed N` plays the show of seed N again. `make web` shows
the same in the browser, in 3D, at http://localhost:8000; the page loads three.js from the
internet. The first run installs Emscripten into `build/emsdk-<version>`, about 1.8 GB.

`make control` opens the control program of [extras/control](../extras/control) in a window: the
firmware of [extras/firmware](../extras/firmware) runs on a simulated board, its cube is drawn in 3D
and turned by dragging; a panel sets by controls whatever the firmware's messages set, and a
console sends the messages as lines and reads each answer back into names. Connected to a serial
port, it controls the firmware on a real cube in the same way. It needs wxWidgets, which the dev
container has.

The checks, the CI and the dev container come from the
[template](https://github.com/theAndreas/embedded-cpp-template); `uv run copier update` brings
its newest version. What is the project's own for them lies in `tools/project.sh` and
`tools/project.mk`.
