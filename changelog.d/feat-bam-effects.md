minor

The first effects with levels: on a cube that shows pictures, Fire glows and DigitalRain fades.

- **Animations with levels:** an animation may have a second `Draw()`, of a `ledcube::Picture`,
  which a `ledcube::Player` and a `ledcube::Playlist` call where the cube is given
  `ledcube::Atmega328pTimer1Bam` or `ledcube::Atmega328pTimer1OeBam`; on a cube of frames, and for
  an animation without one, nothing changes. A transition of a Playlist still draws in one bit,
  at the full level, so the levels show once it is over.
- **Fire:** each ember glows at a level of chance, and a spark dims a level for each layer it
  rises. It takes 50 bytes of RAM rather than 26 and some 400 bytes more flash, also on a cube of
  frames, and draws its chance otherwise, so that a seed shows another fire than before.
- **DigitalRain:** with levels, each streak has a tail of four voxels that fades below its head.
