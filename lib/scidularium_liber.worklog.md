# scidularium: worklog

## 2027-01-02 - first version (a binder to judge by feel)

- Space: centimetres, x right, y up, z towards the reader, origin in the
  middle of the spine. A sheet is a curve in the xy plane (two of them,
  one per edge, so a page can twist when it is pulled at a corner); the
  shader gets 33 points per edge and bends a flat grid along them. Cards
  and plastic use the same curve with their own rectangle and height.
- A "locus" is page * 4 + pocket. Sheet k has page 2k in front, 2k + 1
  behind. `apertura` a shows pages 2a - 1 and 2a.
- Every pocket with a card on either side of the sheet also gets a grey
  slip if it has no card itself: without it one sees the back of the
  neighbour's card mirrored through the plastic.
- Card textures: alpha is the foil mask (0 = gold), not coverage. The
  shader rounds the corners.
- The card in front of the eye is drawn straight to the window, without
  tone curve, so that a picture keeps its own colours.
- The word is drawn by the game, never part of the picture. The key of a
  card is its plain `id`; macrons live only in the written form.
