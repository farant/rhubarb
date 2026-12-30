## 2026-12-30 how ivy and the tuff rule work

- terrenum_situs compares a point with a ring of 8 heights (10 and 20
  units away, each clamped so one high wall is not a valley). Flat open
  ground gives -0.5, a ravine floor about 0.5 to 1. Plants count -0.5
  already as fully dry (_siccitas); at first they counted it as half
  dry and ivy grew all over the plateau.
- Leaves sit on a world grid (0.25) projected on xy or zy, so tiles
  agree. Leaf size 0.36 on a 0.40 grid looked like loose cabbages up
  close; 0.25 on 0.25 reads as ivy.
- The look-up point for "closed" is 5 units out from the wall, on the
  floor, not at the wall itself.
- Springs where tuff sits on clay are not here: they come with the
  Orvieto hill of the tofus work.
