minor

LedCube takes Utl 0.14.1, and with it what it had written for itself and Utl now has. A sketch that
drops a Status on purpose writes `utl::Discard()`.

- **Utl 0.14.1:** a sketch installs Utl at 0.14.1, as `library.properties` pins it.
- **`utl::Discard()` in place of `ledcube::Discard()`**, and `UTL_NODISCARD` in place of
  `LEDCUBE_NODISCARD`, both of `<utl/attributes.h>`: `ledcube/attributes.h` is gone.
- `ledcube::Xorshift32`, `ledcube::Sine()`, `ledcube::Cosine()`, `kQuarterTurn` and `kHalfTurn`
  stay as they are, by the same names, and give the same values.
