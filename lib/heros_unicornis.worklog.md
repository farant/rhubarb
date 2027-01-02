# heros_unicornis worklog

## 2027-01-01 first version

Shape from Fran's turnaround and painting. Fran's choices: braid down the
back; cape (draped collar, long train) as built.

- **The braid uses the tail joints**, rooted above the shoulders. Three places
  took it for a tail: the motion library (long tail lying on the ground), the
  cloth (tail pushing the skirt) and the body measurer, which reads the girth
  from how far back the tail sits and made the body 1.33 times too deep.
  `heros_tricam_gerit` decides it in one place: root above the shoulders.
  "Robe and tail tip painted" is NOT the rule, the dragon wizard has both.
- **Never read the head's size from the joints**: the crown moves the joint of
  the hat, and the measured head came out 1.6 instead of 1.12. The horn tip is
  the highest point of the head's mesh.
- **Gown**: a closed skirt opens at its seams when it folds (sitting), unless
  both panels share the points. So the grid is given, seams are welded
  (`consuta`), and the lining is tied to the seam points.
- **Fabric** (Fran: "more like this fabric inspired by unicorn tapestry"):
  the gold stars are gone; whole little plants are drawn as text pictures in
  the source, scattered over a jittered grid, with a dim second layer in the
  gaps. Three things made it read as tapestry and not as stripes: every column
  of the grid starts at its own height, the flowers of one plant sit at
  different heights, and the sleeve takes its height from the place and not
  from the texel (the cut is slanted). The house grain of 44 texels is too
  coarse for a flower, so `incola_fabrica_densare` weaves this cloth at 88.
- **Train**: part of its weight is carried by the floor (`iacentes`). In the
  air or lying flat it goes over to a second rest shape (`pendentia`).
- **Spark without a wand**: a figure with a painted `scintilla` and no
  `baculum` sparkles at its horn tip. That is a ninth extra channel in every
  move; the channel table had room for exactly eight, and writing past it
  silently gave a figure without moves. See CANALES_ALII.
- Neck bend above about 25 degrees together with a low trunk parts the braid
  from the head; bend the trunk instead.
- Cloth about 0.4 ms per frame on the mini (four gown panels and the cape).

## 2027-01-01 - the train in the open world

The dungeon told the cloth when the floor is missing (`pannus_lusoris_suspendere`
with `heros_pannus_sine_solo`), the walker never did, so the train would have
kept its lying shape in the air and in water. The walker does not pick the move
itself, `mundus_corpus_locare` does; `mundus_corporis_cyclus` (mundus_forma) now
says which one it is. Climbing with the grappling and flying take over the pose
afterwards, so those two are asked separately in `_corpus_locare`.

## 2027-01-01 - the ninth homemade character was a mushroom in the world

Menu, save and every suite said "unicorn", the open world drew the mushroom
man. `MUNDUS_LATUS_PROPRIAE` was VIII, the unicorn is the ninth row of FIGURAE
(heros_plagula.c), and `mundus_latus_personam_propriam_addere` dropped it
silently. Now XXIV, the function answers FALSUM when full, the walker prints
it, and probatio_mundus_latus compares the size with PERSONAE_LUDI. When a new
character is tested, LOOK at a picture taken in the world; the name in the save
proves nothing.
