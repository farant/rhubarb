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
