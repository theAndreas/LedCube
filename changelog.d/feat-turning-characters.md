minor

One text animation more: the characters of a text in pairs on opposite faces, turning about the
cube's upright axis. A new example plays it.

- **Text:** `ledcube::TurningCharacters`, in `ledcube/text/`: the first character of a pair stands
  in the middle of the front face, the second in the middle of the back, each reading from
  outside. The pair holds for 8 steps, then turns a quarter, a column each step along the belt
  `CirclingText` runs on, so that each character goes round a corner onto the next side face;
  after four quarters the next pair takes its place, and after the last pair it is done. 24 bytes
  of RAM. `examples/TurningCharacters` plays it.
