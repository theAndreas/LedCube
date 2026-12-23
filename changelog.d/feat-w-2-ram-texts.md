minor

The texts run a text in RAM as well, as one a sketch writes or a message brings, beside the one in
flash that `F()` gives.

- **A text in RAM:** `ledcube::RamScrollingText`, `RamFlyingText`, `RamCirclingText`,
  `RamTurningCharacters` and `RamArrivingText` take a `utl::string_view`. The text keeps a view of
  it, not a copy: it stays as it is until the text is done.
- **Unchanged for a sketch:** `ledcube::ScrollingText` and the other four keep their names, as the
  texts in flash of a class template over the text, `BasicScrollingText<Text>` and so on. Only the
  kind of text a sketch uses takes flash.
