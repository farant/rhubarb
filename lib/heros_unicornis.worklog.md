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
- **Train**: part of its weight is carried by the floor (`iacentes`). In the
  air or lying flat it goes over to a second rest shape (`pendentia`).
- **Spark without a wand**: a figure with a painted `scintilla` and no
  `baculum` sparkles at its horn tip. That is a ninth extra channel in every
  move; the channel table had room for exactly eight, and writing past it
  silently gave a figure without moves. See CANALES_ALII.
- Neck bend above about 25 degrees together with a low trunk parts the braid
  from the head; bend the trunk instead.
- Cloth about 0.4 ms per frame on the mini (four gown panels and the cape).
