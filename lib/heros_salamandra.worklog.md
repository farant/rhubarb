# heros_salamandra worklog

## 2027-01-01 first version

Built from Fran's turnaround (front, oblique, side, back), not in any game yet.

- **Spots are chosen before the skin is painted.** `_cutem` scatters them on
  the rings of a surface, the painter then draws a warm ring around each one
  (the list is the painter's ctx), and last the spots themselves go on as
  low domes of 8 triangles in the glowing material. One list for the whole
  figure, so spots on neighbouring surfaces keep their distance too.
- **Glow** is a property of the paint kind (`incola_fabrica_lucere`), not of
  the joint: everything from `P_MACULA` on.
- **Tail**: one curve, three joints (cauda, cauda_apex, cauda_cuspis). Each
  piece reaches into its neighbours and is closed there, so bends show no gap.
  It lies on the ground, so `heros_motus` gives it its own springs
  (`CAUDA_LONGA`) that follow sideways and hardly hang.
- **Poker** points down and inwards in the standing figure, because the
  elbow is bent in idle: it comes out level in front of the apron there.
- The sheet is drawn in the shared standard body; proportions come from the
  character file later (agreed with the character tools thread).

## 2027-01-01 on the character kit, own moves

- Merged the character kit. The figure is a PARTES table of ten parts, and
  `heroes/salamander.stml` and `heros_salamandra()` build from the same table.
- **A part hands its painter data** through `incola_fabrica_notare`; it
  arrives as `t->notae`. The painter's ctx cannot carry it, because the kit
  wraps the painter to recolour it.
- **The shovel's blade is at +Y of BACULUM**, the staff's striking end at -Y.
  `_pala_ferit` in `heros_motus` turns the tool round for attacks and stomps,
  so a note's direction says where the blade goes.
- **Own attacks**: `attack_1` is a poker jab, `attack_2` a wide shovel swing,
  with the length and hit time of the shared ones, so the fight rules do not
  change.
- **Tail on the ground**: `_in_solo` keeps the long tail above the floor; it
  sank in when sitting.
- **Joint parts**: every joint carries an ordinary part first, empty for the
  flame, and a glowing part after it. Do not expect one part per joint.
- The kit's test stage (`heros_theatrum`) found toes longer than the common
  foot dipping into the floor, and the right foot sliding in the swing. Toes
  are about a fifth shorter now, and the swing lifts that foot.
