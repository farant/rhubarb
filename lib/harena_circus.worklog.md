# harena_circus.c worklog

## 2026-12-29 first version

- Floors: every second pure side-scroller becomes a race (8, 20, 32 with the
  ordinary settings). Floor 2 stays a side-scroller on purpose, so that a new
  player meets that one first. The minecarts (5, 11, 17) are not touched.
- The player starts last and nobody can lose. Rivals that are far ahead of
  the player slow down by up to 9 percent, those far behind speed up by up
  to 6 percent.
- The memory of a track is kept and used again on the next race floor
  (`Curriculum.capacitas`), so `HarenaCircus` and `Curriculum` must be zeroed
  once before the first use. A test with an uninitialised `Curriculum`
  crashed because of exactly this.
- Slimes on the road are written into `pugna->creaturae` with `motus`
  PUGNA_AMBULAT, so the ordinary picture draws them.
- Two players: the window is split into an upper and a lower half
  (`harena_picturam_libere` with two cameras). A rival closer than 4 units to
  a camera is not drawn, because it would hide the player's own kart.

## 2026-12-29 tuning with 48 full races

- A small program ran 16 seeds on floors 8, 20 and 32 with six computer
  drivers. A lap takes about 22 seconds and a race about 66.
- Nearly half of the tracks had no jump, because a jump wanted a straight of
  40 units. Now 27 are enough, and if a track has no true straight an almost
  straight stretch is used.
- Karts fell off at the same places every lap: after a jump or a boost pad,
  where the extra speed carries them into the next curve, and in tight
  curves. These places now always have walls. Falls went from 48 to 9 in 48
  races. Between 0 and 15 percent of a track is still open to the side.
