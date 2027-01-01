# pannus worklog

## 2026-12-30 - first version (raccoon's jacket)

Position based dynamics: velocity from forces, then 4 rounds of threads,
stray limits, limbs. The order in a round matters: limbs last, so a limb
always wins over a thread or a limit.

- **The rest shape already holds the weight.** Gravity acts only as the
  difference between world gravity and body gravity. An upright still
  figure therefore keeps the modelled shape to within rounding, and a test
  holds that.
- **Points live relative to the figure's origin, in world axes.** The
  figure's own movement comes back as a force (`inertia`) and as air
  (`aer`), both smoothed over 0.05 s, because game time comes in whole
  milliseconds.
- **Laxitates.** Where the modelled jacket is already nearer to a limb than
  the margin (or inside it: tail at the slit), that rest distance is what
  the limb may enforce. Without it the cloth would jump off its rest shape
  in the first step.
- A point on the far side of a limb's axis leaves along its own rest
  normal, not backwards through the body.
- `corpora` was read first: it is rigid bodies only, nothing to reuse here.

`pannus_statua` slices the stiff parts with horizontal planes and rays from
the body's axis to get the net, then ties each vertex to a cell with a
remainder in the cell's own axes. At rest the vertices come back to where
they were.

Cost on the mini (M-series, -O2): about 0.17 ms per call at 60 calls a
second, 140 points and the whole jacket surface.

## 2026-12-31 - cost, and MSVC with small structs

Alienware (MSVC /O2 /fp:precise): 0.61 ms per call, 3.5 times the mini.
MSVC passes and returns our three-float StereometriaVector through memory.
Writing the three hottest loops with plain f32 (limb sieve, threads, vertex
cell) brought it to 0.37 ms; clang gained nothing. The film frames are the
same byte for byte on the mini (cksum over 120 frames).

Walker on the mini, 8 alternating runs: 444 frames without cloth, 436 with
(-2%). Measure on/off in the order 0 1 1 0: a machine that warms up makes
whichever comes first look different.

## 2026-12-31 - the mushroom's jacket, tints, a satchel

The mushroom's jacket was one shell on `corpus`; below y 1.77 it is now two
flaps on lacinia_sin/_dex, meeting at the back where the net sews them. The
last part of the satchel strap and the edge threads belong to the flaps.

Trap: `pannus_statua` takes a flap's top and bottom from ALL its triangles.
The edge thread stuck out below the hem, so the lowest cut held only the
thread and the jacket hung in long tails. At rest it looked perfect (the
binding is exact there), so the "stands still" test passed. Now a cut much
narrower than the widest makes `pannus_statua_creare` return NIHIL.

A node without a surface can still have an empty mesh (rete >= 0, no
indices): ask `heros_nodus_pingitur`, not `rete`.

The satchel rests on the cloth (PannusStatuaInnixum): net points that lie
under it at rest push it out when they bulge. Tinted figures (white flash,
ghost) share their geometry with the untinted one; `pannus_statua_tingere`
only swaps the materials, so the cloth keeps moving through the flash.

The stiff flaps of the mushroom do not swing on their own (heros_motus):
that opened the back seam wherever the cloth is off.

## 2026-12-31 - a closed long skirt: does it need self-collision?

Asked for the rabbit seamstress. Plain skirt, no figure: four quarter
panels of 9 x 8 points (288), waist y 2.05 to hem y 0.29 in the heroes'
units, sewn at the seams, seven limbs (hips, thighs, shins, feet).
All 26 movements of the fox plus a half turn in 8 frames every half
second, standing and running; 180 frames each, 5040 in all. Counted:
frames in which any two triangles of the skirt cross.

| mores                                   | frames crossing |
|-----------------------------------------|-----------------|
| ordinary (vagatio 0.36, recessus 0.16)  | 1               |
| vagatio 0.60, recessus 0.30             | 419             |
| 0.60, 0.45, rigor 25, aer 2.5           | 666             |
| practically free (3.0, 3.0, rigor 8)    | 1695            |

So: no self-collision. `vagatio` and `recessus` do the petticoat's work,
and neighbouring columns stay in order by themselves. About 187 us per
step on the mini, for any of the four. Still to solve with the real
figure: run and quick turn let a limb in by up to 0.03, and up to 20
cells of 504 turn their face inward for a moment in a quick turn (a fold,
not a crossing).

## 2026-12-31 - the rabbit's skirt

Four nodes of the figure (stola_ant, lacinia_sin, stola_post,
lacinia_dex) become one closed net; 9 rows. Two things differ from a
jacket:

- `recessus` halved. With the ordinary value a run pressed the front
  flat on the knees and pulled the sides in: a tube, not a skirt.
- A floor (`humi`, `pannus_solum_ponere`). In a crouch the waist drops
  and the hem went under the ground; now it lies on it and the cloth
  above bulges out. The floor is the figure's own place or its lowest
  limb end, whichever is lower, so legs hanging over a ledge do not lift
  the skirt.

Columns: 9 per panel, one on every ridge and valley of the pleats. 5
(every second ridge, 150 us instead of 270 on the mini) looked just as
good in stills, but the shin came through in a run: only net POINTS are
pushed out, and at the hem they were 0.32 apart, more than a leg is
wide. `pannus_penetratio` measures points too and does not see that;
look at the film. The rule: point distance below the thinnest limb.

Riding (`heros_specimen -pannus -habitus sella`) is the hardest pose:
with the stiff skirt both shins come through the front from the knee
down; the cloth lies over them and only the feet look out. No seated
shape of the panel is needed. Cost on the Alienware: 696 us per step for
the skirt, 315 for the raccoon's jacket.

2027-01-01. Trousers (`tubi`). Each leg is a closed tube whose rows follow
the seat above the hip, then the femur, then the shin (`PannusDuctus`).
Found with a running figure whose knee stuck out:
- blending two bone matrices linearly shrinks a ring at a bent knee to
  about half; `_ductum_miscere` keeps its width.
- threads must not hold the length of the standing shape: the front of a
  bent leg is longer. A thread may be as long as its target asks.
- the DRAWN garment needs rings near the knee too (every 0.08 from 0.94 to
  0.54), otherwise one flat piece of mesh cuts the corner although the
  lattice under it is right.
- `heros_theatrum` still reports "goes right through the clothes" for every
  leg in trousers: its judge was made for skirts. Look at pictures instead.

## 2027-01-01 seams, second rest shape, weight on the floor

For the unicorn's gown and train, all optional; six other figures compared
picture by picture (384) and identical.

- `consuta`: points of different sheets that coincide at rest are one point.
  They are averaged after every pass, and so are their normals.
- `pendentia` + `pannus_suspendere(p, 0..1)`: blends to a second rest shape.
- `iacentes`: part of a row's weight carried by the floor. `vagationes`: how
  far each sheet may stray.
- pannus_statua: a sheet used as a limb of another sheet must not count as a
  foot when the floor is searched, or the hem pulls the floor down.
