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
