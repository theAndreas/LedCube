patch

The files of both boards pass ERC and DRC without an error, but for the wire bridges of the 3x board.

- **Boards:** the dimensions of both boards lie on a layer of drawings rather than on the upper
  copper, where a board of two sides made from them would have had them etched. QH' of the last
  74HC595, which goes to the next board, is a net of its own, QH_OUT, in the schematic and the
  layout, and JP1 marks where VCC and GND come from.
