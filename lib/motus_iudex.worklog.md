# motus_iudex worklog

## 2026-12-30 thresholds, and what they do not mean

First run over the fox, twenty villagers and nine bought models.

- A swinging foot that passes 1 % above the ground looked like a standing
  foot that slides 33 %. In a gait (MOTUS_ITER) a foot that moves less than
  0.4 of the ground speed, while the other foot stands, is now counted as
  swinging. Elsewhere sliding only counts below 0.7 % of body height.
- Lying figures (hip below 55 % of its rest height) are not judged for
  sliding. They are still judged for sinking.
- The ground speed is the median over standing feet, so nobody has to say
  how fast a cycle is meant to walk.
- "hand inside" uses the hand joint, not the hand mesh. In the villagers
  the hand joint carries what they hold; if the joint leaves the forearm
  the arm still looks right, but the bucket floats.
- Limits are wide on purpose: they separate broken from possible, not
  ugly from beautiful.
