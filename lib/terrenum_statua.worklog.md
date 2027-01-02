# terrenum_statua - worklog

## 2027-01-01 - soft change from ground to rock (new island only)

On banks whose slope hovers around TERRENUM_RUPIS_CLIVUS (1.6), single
triangles flipped to the projected rock tile. In shade they looked like
dark stone pieces sticking out of the hill (town, 240/1348 looking east).

`terrenum_statuam_lenis_struere` keeps the geometry and changes color:
- slope per triangle = half its own + half the mean of the nine quads
  around it, so a lone steep triangle is pulled down by its neighbours;
- from 1.1 to 2.1 the ground texture moves to the rock's mean color,
  flat per triangle (the low-poly look stays, nothing is blurred);
- the rock tile itself starts at 2.1.
Heights are read one quad past the tile edge, so neighbouring tiles agree
without a seam (the suite compares four tiles with one big one).

Walking, cladding and plants use their own slope and do not change: suite
probatio_terrenum_tesserae, "solum lene". Grass blades take their color
from the ground texture, so their color follows; their places do not.

Switch: TerrenumPetrae.rupes_lenes, set by orbis_terrenum_saxa_dare (new
island), FALSUM everywhere else. Walker: `-rupes-durae` = old look.
The far land keeps the old coloring; no difference was visible.
