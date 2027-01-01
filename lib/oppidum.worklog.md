
## 2026-12-31 Town on by default on the new island

- `ambulator_mundi` names the town's seed per world; the walker turns it on when neither `-oppidum` nor `-oppidi-sedes` is given (`_oppidum_iudicare`). Off: `-oppidum 0`, `-passus`, other worlds.
- Saved places: `PossessionesLocus.oppidum` (an optional seventh number of the line; older builds ignore it) says whether the town stood when the place was noted. Without it a place under a roof is moved to the nearest free ground (`ambulator_mundi_locum_liberum`); with it a roof is a good place.
- `ambulator_sedes`: castles, camps, caves and giants are now chosen as if there were no town and only then does the town's ground refuse them. Before, one refused candidate could move others anywhere on the island. Caves used to keep clear of the whole circle of the town's ground form (208 units), now only of the reserved ground (`terrenum_formae_arcent`).
- Ground through paving: the cut followed the lane's middle line and width, not the paving's own quads; at bends, gates and lane ends 77 of 14,688 measured points were buried (up to 1.9 units). `_sub_taenia` cuts under the quads. Three points at one doorstep remain (0.4 units).
