# harena_saltus worklog

## 2026-12-28

- Two players are two whole `SaltatorLudus` on one campus. The moving
  platforms are a pure function of the step number, so both copies stay
  equal without any code that couples them. Only the lantern and the
  collected hearts are merged after each step.
- `pugna_gradi` never runs on such a floor. The athletes are written from
  outside, so everything that reads `Pugna` (picture, sounds, hearts)
  works unchanged. `eventuum` must be set to zero by us each step.
- Every rest ledge has a lantern and the platforms repeat, so a level
  that can be finished once can be finished from each lantern on the way.
- Proving a level costs about half a second on average, up to 3 seconds
  (180 levels measured). It happens while the screen is dark after the
  stairs. If that ever feels long: raise the weight of the distance in
  `saltator_via.c`, or prove section by section.
- The dungeon stands still at `transitus == 1` while a platforming floor
  is played. Its next step then goes down as always.
