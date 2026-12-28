# mundi_vestigia worklog

## 2026-12-28 - first measurement: Windows, Linux, Mac

587 hashes, on MSVC, gcc 13 (Ubuntu, glibc 2.39) and Apple clang 15
(mini). Base: ginger-ale/truncus 96d636727 with the strict float flags.

Same on all three: orbis and rivers, terrain heights, colours and
props, ground, grass and cliffs, castle sites, 15 of 16 generators.

Different: 17 keys Windows/Linux, 35 Windows/Mac, 27 Linux/Mac.
- castella/*/consilium: of 60 castle plans, 14 differ on Linux and 18 on the
  Mac against Windows, in the last bits of f64.
- castella/anulus/10 (ring castle, seed 10): the plan itself. Mac against the
  other two in muri and ruina.
- murus/anulus_0/3 (ring castle, seed 3): Windows has 44 triangles more than Linux and Mac.
  This was the open case 32,492 against 32,448.
- res/betula_in_saxo, all 4 seeds: Mac against the other two.

Causes, each proved by linking one changed object file on all three:
- lib/castella.c alone (its sin, cos, atan2, pow replaced by
  mathematica): every castle and wall key agrees. It keeps f64 chains
  and decides by them. lib/muri.c alone changes nothing.
- lib/genitor_betula.c, _rupis_superficies(&rupes, _inter(...),
  _inter(...)): two random draws as arguments of one call. C does not
  fix their order: MSVC and gcc draw the last first, clang the first
  first. With two statements the 12 keys agree.
- With both changes, and all other files on mathematica too, all 587
  agree.

Why the other generators agree although they call sin and cos: they
round to f32 at once. In 2,000,000 random angles and points not one f32
differed on any of the three systems. That is luck of a high degree,
not a guarantee.

On Windows the replaced functions changed no key of the 587 except the
birch, whose draw order was swapped in the experiment. If the order
"last first" is written down instead, Windows and Linux keep their
birches and the Mac takes them over.

Pinned in probatio_mundi_vestigia: terrain heights and castle sites.
Castles and the birch join when their files are converted.
