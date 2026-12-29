# fauces: worklog

## 2026-12-28 split from vorago

The rules of the hole moved out of vorago_ludus so that another game
can use them, for example as a power-up in a fight.

- The scripted meadow gave the same final hash before and after the
  move (0xD58B25AD) as long as bodies were removed the old way. Now a
  body is removed by its own origin, not its balance point, a step or so
  apart: new hash, same 6943 steps.
- Closing: each thing halfway through the mouth delays closing, at most
  120 steps. After that the physics pushes it out. What is already
  below is removed when the hole is shut, because closed ground would
  push it up again.
- corpora: a hole of radius 0 now jumps to a new place at once. Before,
  a closed hole travelled at the speed limit and could open too early.
- A character falls when the point under the middle of its feet is over
  the hole. A hole narrower than the character never takes it.
