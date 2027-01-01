
## 2026-12-31: roads, bridges, fords, town, port

- The map reads the roads from `regio.via`: when its function is `terrenum_vias_quaerere`, the datum is a `TerrenumVias`. So nothing in the walker had to change, and an island without roads draws as before. New readers in terrenum_viae.h: `terrenum_vias_genus`, `terrenum_vias_loca`.
- `lib/ambulator_viae.c` names the places (`_loca_notare`): only towns whose ground is fixed (`nota`), plus the port. A planned town that is not built yet gets no sign.
- Roads are drawn before `_ignota_tollere`, so they fade at the edge of the known land like rivers. Mountains and trees cover them; trees and cliffs keep their distance (`_tenere`), mountains do not, or the whole east coast would lose its hills.
- Cart road: whole line. Mule track: dashes. Footpath: dots. Bridge: two rails with wings, the river cleared under it. Ford: dots in the water. Both have a smallest size, or they vanish at step 1.
- The port's anchor clears nothing under it: with a cleared box the coast line had a gap.
- The seam test (probatio_charta_viva) now has roads on its island.
