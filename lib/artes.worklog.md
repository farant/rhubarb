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
