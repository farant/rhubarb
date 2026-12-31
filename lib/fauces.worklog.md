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

## 2026-12-30 - swallowed things came back up

Of 2,800 things around a closing hole three were counted as swallowed and
still in the world 300 steps later: two stood on the floor again, one was
removed only later. A thing counts once it is wholly below the
floor; the closing rim could still push it up, and things are removed only
deep down or when the hole is shut and they are below the floor. Now
`fauces_devorare` also removes a swallowed thing the moment it rises back
towards the floor, while it is still wholly below. 30 variations of the
closing test: 0 of 2,800. The two that stood up are in probatio_fauces.

It could not leave a game unfinished: every room and level counts what was
swallowed, not what was removed, and the hole game never closes its hole.
In the dungeon a thing could be seen again although it had been counted.
