minor

An analog clock: a time of day as an hour and a minute hand on the front face, from the time a
sketch gives it, so that no clock chip is needed. A new example, `AnalogClock`, keeps the time by
`millis()`.

- **Effects:** `ledcube::AnalogClock`, in `ledcube/effect/`: the dial upright on the front face,
  12 at the top, with a mark at 12, 3, 6 and 9; it shows the time it is made with for 10 s and is
  then done, for the sketch to start it anew with the time of then. A time beyond the day shows
  the marks alone. 3 bytes of RAM.
- **Integer math:** `ledcube::ToCoordinateOnACircle()` places a value of `Sine()` or `Cosine()` on
  a circle of a diameter of 0 to 7 voxels about the middle, as `ToCoordinate()` does on the whole
  cube.
