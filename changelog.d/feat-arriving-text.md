minor

One text animation more: characters that come in round the left of the cube, fly to the front
and flash there. A new example plays it.

- **Text:** `ledcube::ArrivingText`, in `ledcube/text/`: each character of a text comes in at the
  corner of the front and the left face, runs a column each step along the left side and round
  its corner into the middle of the back, read from the front, flies a plane each step to the
  front and flashes there three times; then the next comes in, and after the last it is done.
  18 bytes of RAM. `examples/ArrivingText` plays it.
