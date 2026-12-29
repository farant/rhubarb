# partes_hypogei

## 2026-12-28

Origin: Fran asked for a larger modular set of environment pieces, such as
caverns. All pieces are original geometry made by this code (partes_caverna.c,
partes_cella.c); no model, texture or paid generator was used. For that reason
there is no row in bibliotheca_rerum.stml, which lists only files outside git.

Design:

- Sizes are whole quarters of a unit, agreed with hypogeum_partes.h. Same
  kinds, sizes and boxes in every theme, so a theme is one argument.
- The ends of a wall and the rim of a floor slab have no noise, so neighbours
  join without a gap. Noise is only between them.
- Heights: a jump reaches 11.2^2 / (2 * 26) = 2.4 units, so platforms of
  0.75, 1.5 and 2.25 can be climbed. The top of a platform is exactly flat and
  has a light rim, so that it can be read from the tilted camera.
- Nothing hangs over an opening: the camera looks down at 35 degrees and an
  arch would hide players.
- The renderer has no point lights. Candles and mushroom spots are emissive
  materials and do not light the rock.
- The first platform top was a fan of triangles around the middle and looked
  like a cut pie; it is now a grid slightly below the rim.

Fran approved the look on 2026-12-28. The dungeon now draws with these pieces
(lib/harena_hypogeum_pictura.c, `_ex_partibus`): even floors are caverns, odd
floors cellars. Solid rock is drawn 1.25 high although its box is 6, so that
players behind it stay visible. The dungeon keeps its own chest and barrel,
because those open and burn.

First test run (by the dungeon thread, Windows): a platform one quarter high
reached 0.2532 instead of 0.25. The side ring at 90 % of the height has noise of
0.07, which on a low platform is more than the 10 % left above it. The ring is
now kept 0.02 below the top.

Added crystals, bones and ferns (partes_ornatus.c, the same in both themes, no
boxes). The dungeon places up to four decorations beside the side walls of each
whole room, chosen from floor and room number, never under a platform or rock.
Crystals use four emissive tints, because one emissive colour hides the facets.

2026-12-28, first Mac run: the test did not compile with clang, because its
sections took `vacuum` instead of `CredoContextus*`; cl accepts that silently.
Strict clang and gcc checks under WSL (-fsyntax-only with the house flags) find
this in seconds, before a Mac run.

2026-12-28, third theme: flooded cistern (partes_cisterna.c). The stonework it
shares with the cellar moved unchanged to partes_lapidea.c; the row pictures of
cellar and cavern are pixel-identical before and after, apart from the two new
kinds (jars, water lilies).
- Shallow puddles in the floor must not share the lake's blue: in the first
  pictures they read as holes. They are now pale.
- In the dungeon the lake is one water piece per 12 x 12 cell under the whole
  floor, at PARTES_AQUAE_LIBRA. The rules know nothing of water: a gap is a gap,
  and whoever falls passes the surface and is put back as before.
- Themes turn over the floors seen from above (1 cellar, 3 cistern, 4 cavern, 6
  cellar ...), because every third floor from the second is played from the side.
  A plain "every third floor" would have given the caverns only side floors.
- The per-room piece cache of the dungeon drawing grew from 192 to 512 entries:
  when it is full, a piece has a body but is not drawn.

## 2026-12-28: splash and water sound

- harena_descensus_aquam_gradui compares heights before and after a step; a
  crossing of PARTES_AQUAE_LIBRA makes one splash. No rule changes.
- The slime-blue drops alone vanish against the lake; the white ones carry it.
- The stream loop (soni/rivus.wav, or the generated one) runs as a second layer
  of the arena background, at gain 0 away from cistern floors. Its level (0.13)
  and the generated splash were set by numbers, not by ear.
