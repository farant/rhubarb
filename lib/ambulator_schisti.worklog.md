# ambulator_schisti worklog

## 2026-12-30: seen from far away

Fins and ridges are up to 30 units high, so popping in at the edge of the
near ground was not a finished state. Each place now also has a far
figure, one slot per place (`procul`), built two at a time on the same
workers.

- Same generator, same seed, same foot: only `cella` 0 and no leaves or
  rubble. In the test the crest differs by less than 0.1 unit, so nothing
  jumps when the near model takes over.
- The change-over is the existing one: material flag `longinqua` plus the
  renderer's `foramen` with a soft edge. No renderer change.
- Test: 28 to 43 thousand triangles near, 8 to 15 thousand far. In the
  world, with the longer shapes, about 30 thousand far. The generators
  have no wider cell; that would be the next saving.
- The far figures do not ask where castles stand. That would build castle
  sites up to 1000 units away. `ambulator_sedes` already keeps castles off
  the shapes; if the near check still drops a place, its far figure goes
  too.

## 2026-12-31: very distant fins looked like black sticks

Seen on a pale hill about 1000 units away. Two causes:

- The hill there belongs to the third ground layer (`horizontis`), and
  only that layer gets the renderer's haze. The far figure was
  `longinqua` and stayed clear. A figure whose whole footprint lies
  outside the far-ground square is now `horizontis` as well, so it gets
  the haze of the ground it stands on. The flag follows the walker.
- The schist picture is darker than the colour the far ground uses for
  schist (factor 1.9, 1.6, 1.3 for r, g, b, measured at start from the
  pictures). The figure's colour moves to the ground's from 240 to 640
  units.

The figure's materials are written on the walker's thread each frame; the
statue belongs to that slot alone. The renderer reads materials when it
draws, so nothing is uploaded again.

A ridge seen from its flat side showed a black slot like a window: one
block left alone near the crest, its end in shade. `solae_supra` in
schistus_moles.h drops a block without neighbours above a height; only
the ridge generator sets it (62 % of the height, the line above which it
never leaves blocks on purpose).

## 2026-12-31 - known flaw: open water edge at a low bank (not fixed)

Seen at (-584, -488), lowest pool, right bank: a straight edge in the
water, with grass and moss showing beside it. Ground minus river level
at 0 / 1 / 2 units from the bank: -1.0 / -0.4 / -1.4 up to +1 there,
against -1.0 / -0.3 / +2 to +18 at the narrow places. The natural
ground behind that bank is lower than the river. Only a small natural
levee hides the edge of the river ribbon, which ends 0.9 units past the
bank (ORBIS_TAENIAE_MARGO), and the sink takes the top off that levee.
Where fitted rock covers the bank nothing shows.

Possible cures, in order of preference:
1. bank rocks of the generator also on that side whenever the ground
   2 units out is below the river level (they hide the edge);
2. sink the ground only where rock really stands over it.
A wider ribbon does not help: the ground never comes up there.

Falling water, foam and mist use the light of the day but no shadow
(undae.umbrator, vapor.umbrator: sky + 0.35 or 0.7 of the sun, always),
so they are as bright in a deep shaded gorge as in the sun. Proposal
only: read the sun shadow map in flumen.umbrator and vapor.umbrator and
drop the sun part in the shade. Shared by all waterfalls of both islands.

## 2026-12-31 - the open water edge is closed

The generator only put rock on the ground, so where the ground beyond
the bank is lower than the river the rock ended below the water too, and
single blocks missing at the edge (fractura) opened more places. Counted
every half unit on both sides, away from the drops: 170 to 180 open spots
in five waterfalls. Two changes, with a river given only:
- the bank surface is at least 0.6 above the water up to 2 units out,
  then falls to the ground (_agger);
- a core 0.9 wide beside the water is never hollow (_medulla).
The first alone left about 150 open spots, both together none. The
suite counts them (_margines_patentes) and allows none.

## 2026-12-31 - memory of finished forms

Measured on the new island: +150 to 170 MB peak on the PC, +260 to 300 on
the Mac. Only half of it was forms. Every finished form kept a 1 MB
starter block (PISCINA_OPERIS as job arena) and 1 MB spare in the next
one; the other half was the arena bug noted in lib/piscina.worklog.md.
The job arena now starts at 32 KB (PISCINA_EXITUS): building has its own
scratch arena, the result arrives as one allocation.

Slow frames past the fins, flight recorder, route A, three runs each: the
scene pass costs about 3 ms with and without forms, "schisti" 10 ms and
"schisti longe" 26 ms of main thread per minute. The extra slow frames
fell where OTHER programs used 33 to 59 % of the processor. The Mac shows
no difference. Look at "onus alienum" before blaming a change.

Our places in tools/ambulator.c, for the split of that file: include and
the fields schisti_tabulae, schisti, schisti_radius; _schisti_parare and
_schisti_curare; the forms in the list of foreign works (aliena); the call
of _schisti_parare and ambulator_schisti_omnia when the world starts; the
two recorder spans "schisti" (after the crows) and "schisti longe" (after
the distant ground); the summary line; ambulator_schisti_procul_locare
where the scene is filled; ambulator_schisti_finire twice at the end.
Waterfalls add no place of their own: they are forms like the others.

## 2027-01-01 - places where a dropped figure cannot get out

Figures were dropped on grids (2 to 3 units apart) over seed 1 of the new
island and then tried 16 directions for 4 s each, walking, jumping and
climbing. "Stuck" means less than 3 units of way in every direction.

  ordinary schist cliffs, no shape near   14 of 3044 landings (12 places)
  four grids round the waterfall 1743,-745   19 of 2531
  round -560,-430                          1 of  961
  fins (3 sets)                            1 of 1882
  ridges, spires, tor                      0 of 2444
  dome, half dome, bowl                    0 of 5985

The 19 are not in the waterfall: all lie in the plain cliff, 7 to 19 units
beside it, and are stuck without the shape as well (then 22). They are
slots between slabs, older than the shapes. Not tried: walking in, landing
with the flying machine, loading a saved place.

For a rescue (put a body that cannot move on the nearest free spot) these
are the test places, x y z of the figure:

  cliff              -1312.00  144.55  -1800.00
  cliff              -1312.00  145.56  -1798.00
  cliff               2768.00   16.78  -1820.00
  cliff               2770.00    7.40  -1814.00
  cliff               2754.00   20.59  -1786.00
  cliff               2738.00   23.82  -1782.00
  cliff               2742.00   20.56  -1782.00
  cliff               2740.00   20.44  -1778.00
  cliff              -1318.00  161.25  -1764.00
  cliff              -1338.00  168.00  -1762.00
  cliff              -1340.00  170.35  -1760.00
  cliff              -1340.00  170.45  -1758.00
  ledge               -536.00   40.29   -434.00
  fins                1298.96   62.63  -2329.04
  beside waterfall    1725.38  121.22   -733.90
  beside waterfall    1729.38  119.23   -731.90
  beside waterfall    1729.38  120.29   -729.90
  beside waterfall    1733.38  118.86   -723.90
  beside waterfall    1735.38  119.53   -721.90
  beside waterfall    1729.22  119.23   -733.03
  beside waterfall    1729.22  120.29   -729.03
  beside waterfall    1735.22  119.53   -719.03
  beside waterfall    1733.22  128.73   -717.03
  beside waterfall    1735.22  128.73   -717.03
  beside waterfall    1739.22  117.89   -717.03
  beside waterfall    1743.22  113.12   -711.03
  beside waterfall    1741.22  123.15   -709.03
  beside waterfall    1740.39  115.17   -715.83
  beside waterfall    1736.39  128.73   -713.83
  beside waterfall    1740.39  125.17   -709.83
  beside waterfall    1746.39  111.56   -705.83
  beside waterfall    1740.39  132.73   -699.83
  beside waterfall    1740.39  132.04   -697.83

## 2027-01-01 - a save that lies on a rock shape opened inside the rock

Found with throwaway saves (52 places on and in the granite shapes). The
figure stood at the old ground height under a dome or a bowl's wall.

A shape is set up only after castella_loca has said that no castle lies
on it, and that takes several calls. When a save is opened, the figure is
put down on the first ground tiles that exist at the saved place. A shape
still undecided at that moment counted as absent: the tiles were built
without it, the figure stood on bare ground, and a few frames later the
rock appeared around it. The same for every other jump (leaving a
dungeon, `salta`), and for slate fins as well as granite.

Now the first ambulator_schisti_curare after a jump (more than half the
near radius from the last place) goes on until all shapes near the new
place are decided and the near ones are built, before any tile there is.
This runs while the screen is black. Test: section `saltus`.
