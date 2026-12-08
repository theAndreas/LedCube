minor

Three effects more: lightning, a zigzag bolt that flashes and goes out, new at each run; a splash,
a drop that falls down the axis and spreads a ring across the bottom; and digital rain, the drops
of the rain with a tail, as in "The Matrix". The example `Effects` plays them as well.

- **Effects:** `ledcube::Lightning`, done after 0.5 s, `ledcube::Splash`, done after 0.66 s, and
  `ledcube::DigitalRain`, never done, in `ledcube/effect/`; lightning and digital rain draw from
  the chance that `SeedEffects()` seeds.
