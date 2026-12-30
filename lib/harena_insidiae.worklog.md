# harena_insidiae

## 2026-12-29: first version of the trap room

Fran's idea: a fourth way to play, built on being invisible, laying long
domino chains, and killing every monster at once. Before a skill tree is
made, one room has to show that setting off a chain feels good. This is
that room (`bin/harena -insidiae`).

Decisions:

- **No physics bodies.** `insidiae.c` topples stones on an exact hinge. The
  forecast ("24 in a row", glowing pieces) runs the same rules on a copy, so
  it is always what then happens. `probatio_insidiae` checks this on 200
  random heaps.
- **A line can bend 60 degrees per piece at most.** `_flectere` forces it,
  and the piece at the bend turns to face halfway, so a line laid by walking
  passes the push on in both directions.
- **`benigne`:** a struck stone falls toward its only neighbour whichever
  side the player hits. Without it the first hit often tips the end stone
  away from the row.
- **Unseen = `pugna->pax`.** Creatures then have no enemy. Being led
  (`ducitur`) is checked before `pax` in `pugna.c`, and that is how curious
  ones walk to a new piece and how spores stroll.
- **`spora_timida` is off in this room** (a local copy of the numbers).
  The last spore alive otherwise runs away for ever, and it also ran from
  the trap it was curious about.
- **Slimes are 0.89 in size** so that they do not split (limit 0.9 in
  `pugna.c`): splitting would undo "all at once".
- Only a creature that sees the player trips a wire. Calm ones step over it.

Not done: two players (`pax` is for the whole fight), recording of the round
number (a recorded run always starts at round 1), saving anything.

## 2026-12-29, later: preview and detonator (Fran's first play)

Fran asked for a preview while placing (reach, and which pieces it will set
off), a wire preview no longer than the wire can be, the same reach shown
for wires, and a detonator line.

- **One calculation for preview and placement.** `_consulere` fills a
  `HarenaInsidiaePropositum` without changing anything; `_ponere` puts
  exactly that into the machine. `probatio_harena_insidiae` (propositum)
  checks place and chain length on 200 random attempts. The chain is
  forecast on a copy of the machine with the piece already in it, because
  placing also turns the stone before it.
- **INSIDIA_LINEA:** a box (`x`, `z`) and a cord to one piece (`meta`, an
  index). Only `insidiam_agere` sets it off: blasts and falling stones skip
  it, so a box cannot be lost by accident. When its piece is gone,
  `insidiae_colligere` gives the line back to the hand, since the index would
  soon belong to another piece.
- Changing the piece while a wire or line is being stretched drops it. It
  used to lay the wire at once.
- A player who lets go while running slides past the new box and faces away
  from it, and the strike itself lunges further, so a box can be struck from 2.6 on any
  side.
- Bubbles rise until they touch neither a label nor another bubble, and one
  that finds no place stays hidden for that frame (`_voces_scribere`).
