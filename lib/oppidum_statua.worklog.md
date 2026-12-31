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
