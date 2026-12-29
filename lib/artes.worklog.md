# artes.c worklog

## 2026-12-29 - first version

- A node is an `IactusModus` with the same number: branch = node %
  `IACTUS_RAMI`, row = node / `IACTUS_RAMI`. A node needs the one below it.
  So a new row in `lib/iactus.c` plus an icon in `lib/artes_tabella.c` is
  all a new skill needs, as long as rows stay whole.
- Budget: ten points; rows cost 1, 1 and 2; the whole tree costs 28. Ten
  buys two full branches and two first skills. Fran wants every point to be
  visible in the attack, so there are no "+5 percent" nodes.
- Builds are named from two word lists because the players hold gamepads.
  The first name comes from the two branches with the most points in them.
- `Artes` has no pointers: it can be copied between the overworld and the
  dungeon beside `Peculium`. On disk it is one line of text with a version.
- Loading and restoring a build go through `artes_ponere`, which drops what
  the points or the tree do not allow, so a changed budget is safe.
- The notebook (`harena_artes`) only reads events. It changes nothing in the
  fight, so recordings replay the same whatever has been found.
- In recordings the skills are commands: `artes PLAYER NODES`.

## 2026-12-29 - the tree in the walker's caves

- `harena_arbor` now holds the keys, the stick with its repeat and the
  notebook message; `tools/harena.c` and `lib/ambulator_hypogeum.c` share it.
- The walker keeps `Artes` in `Possessiones`. It saves when the tree closes
  after a change, on a new floor and on the way out. A notebook find alone
  waits for the next of these, so no file is written in the middle of a fight.
- `bin/harena` still has its own file, `build/harena/artes.txt`.
- New port command `clavis N` presses a key in a running walker (116 = t),
  so a hidden run can be driven through the tree.

## 2026-12-29 - points come from bosses

- Fran: a golem beaten is one skill point. So the tree now starts with one
  point, not ten (`ARTES_PUNCTA`, setting `artes.puncta.initium`), and
  `artes.puncta.gigas` says what a golem gives.
- `Artes.puncta` became two numbers: `initium` (free, from the settings) and
  `merita` (earned). Changing the setting while playing takes effect at once
  and never touches earned points. If fewer free points no longer pay for the
  skills, `artes_initium_ponere` drops what cannot be paid.
- The saved line is version 2. A version 1 line is still read: its ten points
  were all free. Bought skills must survive (Fran has such a save), so what
  they cost beyond the free start is written down as earned: everything bought
  stays, zero points left, never negative. Builds and notebook stay too.
- `artes_praemium` is the award for any boss. To add one: a value in
  `ArtesVictus`, its name and one settings line. In the dungeon the rules only
  count (`merces.victi[ARTES_VICTUS_...]++`); the game gives the points. In
  the open world `_victoriam_curare` in `tools/ambulator.c` does it.
- The tree opens with the right stick pressed, everywhere. It was free in the
  dungeon; in the walker it changed the season, which is now d-pad up (key k
  as before). The left stick press is taken by surfing. Keyboard: T in the
  dungeon, U everywhere (T moves the hour in the open world).
- Trolls count per fight, not per troll (`ARTES_VICTUS_TRUX`,
  `artes.puncta.trux`): `harena_merces_post` looks at the kind of the first
  boss on the floor when all of them are down.
