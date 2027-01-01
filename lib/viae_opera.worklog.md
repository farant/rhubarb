# viae_opera worklog

## 2026-12-31 - bridges, fords, milestones

- WHERE a bridge stands is decided in `terrenum_viae.c`
  (`_transitus_quaerere`), because only there the smoothed line of the
  road and the ground under it are known together. `orbis_viae` only
  knows that a road crosses water.
- Bridge segments stay in the road index with genus
  `TERRENUM_VIAE_PONS` and weight 0: the ground under them is neither
  shaped nor painted, but trees and rocks keep away. Leaving them out
  of the index (first attempt) let bushes and slabs grow through the
  deck.
- `laxamentum` widens that distance near bridge heads for plants and
  steep faces only; it does not move the painted edge of the road.
- That was not enough for schist: its slabs start at a steep face
  several units away and reach over the road. Bridges therefore also
  give a `TerrenumApertura` (made for cave mouths), which cuts cladding
  away. All bridges of the island are given at once at the start, so
  no tile is ever rebuilt for a bridge coming into view.
- A road often meets a bridge at an angle and then a corner of water
  shows. `_accessus_struere` fills it with a short ramp that dives
  under the road; its upper edge must be exactly the deck height, a
  step of 0.03 showed as a line of water.
- One height per ground cell: nobody can walk under a bridge.
- Testing a walk: start ON the bridge axis (`-lineae 1` of tools/viae
  prints head, end and gyrus). Starting beside the road looks like a
  fault of the bridge.
