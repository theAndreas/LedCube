major

LedCube reports its errors through Utl's: a call that can fail returns a `utl::Status`, and one
that reads a value a `utl::Result`, so that a sketch gets the value or the error in one. A sketch
that compares with `ledcube::Error::kNone` changes, as there is no such code any more.

- **Errors:** `ledcube::Error` is now the group `ledcube` of Utl's errors, with the codes
  `kOutOfRange` and `kWrongState`; a code compares with a Status as it is,
  `drawn == ledcube::Error::kWrongState`. Ask `IsOk()` where a sketch compared with
  `Error::kNone`.
- **Getters:** `GetVoxel()`, `GetVoxelsX()`, `GetVoxelsY()` and `GetVoxelsZ()` of a frame return a
  `utl::Result` of the voxel or the voxels and take no pointer any more:
  `frame.GetVoxel(3, 4, 7).ValueOr(false)`. `ReadGlyph()` keeps its pointer, as a glyph in a
  Result costs more flash.
- **Dropping a Status:** as in Utl, the Status of a call that draws on a frame may be dropped
  without `ledcube::Discard()`: setting voxels and planes, the shapes and the transformations.
  Starting and stopping the cube, `Draw()`, `SetNextFrameReady()`, `ReadGlyph()` and what a
  player or a playlist returns still warn when dropped.
- **Size:** on the Uno, the examples that show text take 24 to 26 bytes more flash and SelfCheck
  40, for the group's name and its table, as `ReadGlyph()` makes an error where the compiler does
  not inline it; the other examples, and the RAM, stay as they were.
