minor

Effects of chance: rain, twelve drops that fall through the cube in columns of chance, and a
random fill, which lights the cube voxel by voxel in an order of chance and darkens it in another.
A sketch seeds their chance once, with `ledcube::SeedEffects()`; the example `Effects` plays them
and seeds them from the noise of a free pin.

- **Effects:** `ledcube::Rain`, never done, and `ledcube::RandomFill`, done once dark again after
  3.8 s, in `ledcube/effect/`.
- **SeedEffects():** seeds the one generator the effects of chance draw from; without it they draw
  from a seed of 1. 4 bytes of RAM in a sketch that plays such an effect.
- **Size:** a playlist takes 2 bytes more RAM, as its dissolve shares the order of the random fill.
