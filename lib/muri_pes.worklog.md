# muri_pes - worklog

## 2026-12-30 - walls on a slope

- The ground is sampled four times per place along the wall, on the
  four lines between the layers. Inner lines jump at a corner, so a
  reading never mixes samples from two sides of it: the first version
  did, and one stone in 3600 samples hung in the air.
- The drawn stone goes `mersio` below the ground, its solid stops AT
  the ground (else foot stones start inside the hill and jump).
- Tested on slopes from 0.3 to 3.5 (rise per unit), with waves: no
  gap, no stone in the air, nothing deeper than needed, level top.
- Off while `pes.sequitur` is 0: old walls keep their bits.
- Above 2 the wall needs enough courses to reach over its highest
  ground: a house of 10 units on slope 3.5 is 70 courses tall. The
  caller sets `ordines`.
