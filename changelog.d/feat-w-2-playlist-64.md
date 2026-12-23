minor

A playlist shuffles and keeps favourites of a table of up to 64 entries, rather than 32, so that a
show of all the effects and texts can be shuffled, and a sketch can skip an entry and go back from
the shuffled order to the table's.

- **64 entries:** `Shuffle()` and `SetFavourite()` refuse a table only beyond 64 entries. The
  entries played and those left out are kept in bytes: on the Uno a playlist takes 8 bytes of RAM
  more, while a sketch that shuffles takes some 300 bytes of flash less than before.
- **Skip:** `Playlist::Skip()` ends the entry that plays, or the transition into it, at the next
  `Update()`, which starts the next entry, in order or drawn.
- **Back in order:** `Playlist::PlayInOrder()` plays the entries in the order of the table again
  once `Shuffle()` played them in an order of chance, from the entry after the one that plays.
