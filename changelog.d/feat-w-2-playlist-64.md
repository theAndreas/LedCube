minor

A playlist shuffles and keeps favourites of a table of up to 64 entries, rather than 32, so that a
show of all the effects and texts can be shuffled.

- **64 entries:** `Shuffle()` and `SetFavourite()` refuse a table only beyond 64 entries. The
  entries played and those left out are kept in bytes: on the Uno a playlist takes 8 bytes of RAM
  more, while a sketch that shuffles takes some 300 bytes of flash less than before.
