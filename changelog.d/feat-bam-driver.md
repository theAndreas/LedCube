minor

A cube lights each voxel at a level of its own, by the new timer `ledcube::Atmega328pTimer1Bam`.

- **Levels per voxel:** `LedCube<11, 13, 10, ledcube::Atmega328pTimer1Bam>` holds two pictures of
  11 levels per voxel, 512 bytes of RAM, and shows them by bit angle modulation through both
  interrupts of Timer1; the sketch calls `Light()` from the second at every level. `Draw()` lends a
  `ledcube::Picture`, or a `ledcube::Frame` as before, whose voxels it shows at the full level, so
  that the Player, the Playlist and the effects play on such a cube unchanged. It takes some 30% of
  the CPU bit-banged and 11% through the hardware SPI.
- **SetBrightness()** of such a cube dims the whole, down to level 13 bit-banged and 10 through
  the hardware SPI; below, it returns `ledcube::Error::kOutOfRange`, and 0 darkens the cube.
- **The example `Levels`** sends a layer up through the cube with a trail that fades below it.
