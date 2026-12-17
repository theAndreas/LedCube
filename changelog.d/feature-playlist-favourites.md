minor

A playlist plays its favourites alone: a sketch leaves an entry out while it plays, and takes it
back, with the table in flash as it is.

- **Favourites:** `SetFavourite()` and `IsFavourite()` of a `Playlist`, for a table of up to 32
  entries. Every entry is a favourite until it is left out; in order and shuffled, the playlist
  skips the others. An entry left out while it plays plays on to its end, and the last favourite
  cannot be left out.
- **Size:** a playlist takes 6 bytes more RAM on the AVR and some 30 to 100 bytes more flash; a
  sketch that calls `SetFavourite()` some 330 more.
