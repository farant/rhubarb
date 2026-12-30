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
- Trolls: one point for each one beaten (`artes.puncta.troll`), so a floor with
  three gives three.

## 2026-12-29 - buttons on the screen

- Fran: B leaves the screen, LB and RB turn the pages and must not change the
  character. Keyboard: K closes too, 1 2 3 pick a page.
- B closes when it is RELEASED. In the game a held B dodges, so closing on the
  press would make the character dodge at once (in the open world the held
  button would also arrive there as a new press).
- Y and RB were one action (`PERSONA`), so RB on this screen used to give all
  skills back. They are now separate: `HARENA_ACTIO_PAGINA`, `_PAGINA_PRIOR`,
  `_ALTERA`, bound to the same buttons as the character change. The screen
  empties every other press (`harena_arbor_ictus_delere`).

## A second tree (the bow)

What is tied to ONE tree today:

- `lib/iactus.c` is general. A bow is a new form (like `iactus_glandis`) and
  its nodes are new rows in `MODI`. But `IactusModus` is also the node number,
  and `iactus_componere` walks all of `IACTUS_MODI`; flags sit in one `i32`,
  21 of 32 bits used. So give the bow its own enum and table and pass the
  table in, do not append to `IactusModus`.
- `Artes.nodi[lusor]`, `ArtesServata.nodi`, `artes_pretium`, `artes_iudicare`,
  `NODI_OMNES` and the title words are the acorn's. Smallest change: one more
  index, `nodi[ARTES_ARBORES][ARTES_LUSORES]`, and an `arbor` argument on the
  functions that take `lusor`. Keep 7 branches of 3 with 1/1/2 prices and all
  of the arithmetic and the drawing works unchanged. `artes_residua` must then
  subtract both trees if points are shared (ask Fran: shared or separate).
- The saved line: add the bow's fields at the END, raise `VERSIO` to 3 and
  accept 1 and 2 with an empty bow tree. Never lose bought skills. Check
  `ARTES_LINEA_MAXIMA` (256) against the longest line.
- The screen: a new `ARTES_PAGINA_ARCUS` after `ARTES_PAGINA_ARBOR`, one more
  entry in `TITULI` in `artes_tabella_pingere`, and `_arborem` / `_in_arbore`
  given the tree. LB, RB and the keys 1 2 3 .. follow `ARTES_PAGINAE` by
  themselves. The header row has room for about one more short word: drop the
  word "Player" there if it does not fit.
- `ICONES` in `lib/artes_tabella.c` holds the icons, 11 x 11 characters each.
- The notebook flags (`inventa`) have 18 of 32 bits free.

## 2026-12-29 - the bow's tree is in

- Done as one longer `nodi[ARTES_ARBORES]` instead of a second index: see
  `lib/telum.worklog.md`. Pages are now acorn, bow, builds, notebook.
- A build stores both trees. A tree that was empty when the build was saved is
  left as it is when the build is recalled, so old builds do not wipe the bow.

## 2026-12-29: old presses emptied the tree

Fran saw the tree empty after entering a dungeon. `ligamina_ictum` keeps a
press until somebody reads it, and in the walker's caves nobody reads F / Y
(nor LB / RB). The next `harena_arborem_curare` read it as "give everything
back", and the empty tree was saved on closing. The points were kept.
`harena_arborem_aperire` now takes the player's `Ligamina` and empties every
press first, so no caller can forget it. The same trap waits for any new
screen that reads actions the game below does not.

Same day: giving everything back now needs F or Y pressed on the tree page
and HELD for 45 steps (`ARTES_REDDENDI_MORA`); a label and a filling bar say
so. The count lives in `ArtesTabella.reddenda` because the picture shows it,
but `harena_arbor` counts, as it alone knows what is held. Notebook texts
may have 35 characters at most (the test checks), they ran off the edge.

## 2026-12-29: the bow gets a line of its own

- `artes_scribere` writes version 2 again, without the bow, so builds from
  before the bow read it. `artes_arcum_scribere` / `artes_arcum_legere` hold
  the bow's trees, the bow part of the eight builds and the weapons in hand.
  Read the bow's line after the skill line: the points come from there.
- Version 3 (bow at the end of the same line) is read, never written. See
  `possessiones.worklog.md` for the reason.
- `bin/harena` keeps the bow in `build/harena/arcus.txt` beside `artes.txt`.

## 2026-12-29: one pool of points for all trees

Fran: "i have to choose which tree i want to put skillpoint in". Until now each
tree had every point to itself.

- `artes_residua` subtracts the cost of all trees of the player, so buying,
  recalling a build and the screen follow by themselves. A fourth tree raises
  `ARTES_GENERA` (and needs its own saved line and a field in `ArtesServata`).
- The most a player can hold is now all trees (84), not one (28). A line with
  more than 28 earned points is refused, and kept word for word, by builds from
  before this change.
- The readers no longer drop skills that are too dear. `artes_conciliare`, after
  the last line is read, empties all trees of a player who spent more than the
  pool and sets a flag in `redditae`. The flag is shown as a note on the tree
  pages and goes away with the first purchase. The same happens when the setting
  `artes.puncta.initium` is lowered below what is spent.
- The flag is a last number on the melee line, written only while it is set.
  Older builds stop reading before it, so the save step did not change.
- Recalling a build replaces all trees, since they compete for the same points;
  too dear a build is taken as far as the points go, acorn first. The three
  example builds are now one per tree.
