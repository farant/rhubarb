# pedisequi

## 2026-12-28: loose following for the pets

Fran asked for pets that move more naturally: the formation as a loose
target, not a grid, and later the same pets in the walker's open world.

The module only says how fast each follower WANTS to go. The caller
moves the bodies by its own rules and reports the real place back, so
it knows nothing of floors, walls or enemies. `asseclae` is the first
caller (dungeon); the walker would be the second.

- The formation trails a point dragged behind the leader like a dog on
  a lead. Turning on the spot does not swing the group round.
- Each follower draws its pace, reaction time and place from the seed.
  Places drift slowly while running, so lanes change.
- When the leader stops, nobody backs away to fill a place. After a
  moment they stroll, stop, look around, look at the leader.
- `laxitas` 0 is the old strict grid, standing still at rest.

What the caller has to do about ground (see `_sequi` in asseclae.c): a
strolling pet does not step off an edge, a following pet does not walk
into a deep hole but stops and hops to the leader, and one that has
fallen below the leader is fetched back. Before that a pet that walked
into a chasm fell for ever; the old grid could do it too.

Do not call this module `comitatus`: that name is the musical
accompaniment library.

Hits in a fixed fight (six pets, twelve slugs, eight layouts): strict
691, loose 698. All the distances and times are Claude's guesses from
pictures; nobody has felt them in play.
