# oppidum_statua worklog

## 2026-12-31 - stone bands, sills, cornerstones

- Every raised stone goes through `_projecturam`. It draws front, top,
  underside and ends, never the BACK: walls are one-sided, so from inside a
  house (camera, faded house) the backs of full boxes hung in the air.
- Bands and cornerstones must ask what claims the wall: door
  (`oppidum_ianuam_locare`), workshops (`o->occupata`, distances from the left
  corner of the face), windows and shutters. The first cornerstones ran across
  a door of a house whose door stands close to its corner.
- Stonework hidden by a neighbour is skipped (`_vicino_tectus`); cornerstones
  only on free corners (`_vicinus_adest`, 0.9 along both walls).
- Triangles, town 1: 43,435 before; 79,495 with all bands; 64,285 without the
  hidden ones; 95,845 with cornerstones everywhere; 75,061 on free corners.
  Limit in probatio_oppidum: 80,000.

## 2027-01-01 Real stones: black strips

Walking close to a house with `-oppidi-lapides` showed a black strip where the camera's near limit cut into the wall: 14 of 106 pictures along gate, square, lowest lane. It was the dark board that `muri_statua` puts behind a closed wall (clausura), 0.2 in. A town house needs none, because the painted wall stays behind the stones. `_tabulas_tollere` takes those triangles out of the finished model; the vertices stay. The same 106 pictures: 0 strips.

The change from painted to real stones at 40 units, one house at a time (same frame with limit 39 and 40, 17 changes on that walk): 15 show no changed pixel, one 5 pixels, one 0.57 % of the picture by 14 of 255. The lanes hide the houses at that distance.

## 2027-01-01 Walkway map: the square's retaining wall

`oppidum_obstaculum` knows houses, town walls and the well, not the wall that holds up the square. In the river cliff town the lane below is narrower than usual, and the middle line of the map ran 0.3 beside that wall and partly inside it (points 62 to 65). Villagers follow that line. `_liberum` adds the wall for the map's widths, and `_medium_liberum` moves such a point downhill to the middle of what is free. Downhill only: a first version also searched uphill and put three points under the square, and the first test did not notice. `oppidum_obstaculum` itself is unchanged, because props and work places read it too.

## 2027-01-01 Finer plants and props (apparatus_italicus)

Only the look changed (`lib/apparatus_italicus.c`); the rules (`apparatus.c`) still decide what stands where, and every prop stays where it was.

- Firewood: each log rests on the logs below it (height from the circles it touches), so sizes may differ. Nearly half are split wedges. Bark stays a flat colour: the wood texture has plank seams, and projected on a log they look like black bands.
- Cypresses: a dark core and 80 thin upright sprays in two greens. First try was the island's own cypress (`genitor_cupressus`) with more sprays; up close its short broad sprays look like an artichoke. The island ones are unchanged, and could take this shape later.
- Plants: leaves lie on the crown and point up and outwards. Leaves that simply stick out are seen edge-on and look like spikes; flowers must start inside the crown or they float.
- Washing: sheets, shirts and trousers as small grids that sag between the pegs and fold towards the hem.
- Stone, clay and wood take the houses' own textures (projected, shared, no new images). Clay is the stone texture at a smaller scale with a clay tint.
- There are no baskets among these props. The workshops' ones are in `oppidum_munia_statua.c`.

## 2027-01-01 Cornerstones on bare walls follow the courses

At the corners of painted stone houses a second set of joints showed through: the raised cornerstones were 0.84 high, the courses are 0.5, and both wear the same masonry texture. The wall's tone was also one step lighter there, which gave pale bands. On bare walls a cornerstone is now one course high, in the wall's own tone, and shows one whole stone of the texture: `oppidum_operis_lapidem` returns the edges of a stone wide enough (every course has one of at least 1.0), the joint lies at the end away from the corner. No stretching. Plastered walls keep their stones of 0.84 (flat tone, no joints). The real stones cover all this; they never had the fault.

Props: clay has its own small texture (`OppidumMateria.testa`, 128 px: turning lines, pale lime); the stone texture on benches is at 1.4 units with 0.6 of the relief; the hollows of the washing's folds use a darker cloth tone, because in the shade the light does not separate them. Two things made dark specks on pots: soil wider than the flat sides of the wall, and the underside of the rim, which sloped up by 0.01 and showed at a low angle. The rim now starts a little below the neck and hides it.
