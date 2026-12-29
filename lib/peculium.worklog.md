# peculium, praeda, asseclae, hypogeum_castra, harena_merces

## 2026-12-28 how it is cut

- Rules without pictures: peculium (purse, shop, effects), praeda (coins),
  asseclae (pets). The walker can use all three; only harena_merces knows
  the dungeon.
- Every stream of chance is its own (`sors_seminare` with a series number),
  so a fight runs the same with or without coins, and a floor is the same
  with or without a camp except for that one room.
- A camp replaces only a COMMUNE room without a wide opening, after
  `hypogeum_struere` is finished. Doors, key and gate never change.
- Extra dashes, jumps, height and speed live at the END of PugnaAthleta and
  are written again before every step, because each new floor clears the
  fighter. All 0 is exactly the old game.
- Collision tops of full-height walls are 80, not 6: with boots and feathers
  a player got over the drawn wall and out of the floor.
- An older module is called `comitatus` (accompaniment in music). The pets
  are therefore `asseclae`.

## 2026-12-28: pets that change

Fran's idea: sometimes the merchant sells an upgrade for a pet you own
instead of a new pet. Built as three more wares (PECULIUM_SPINA,
_BOLETUS, _FLOS) that turn the first still-plain pet into a form
(`AsseclaForma`): the thornling hits harder and faster, the puffling
hits everything near its target, the bloomling gives a hurt leader one
heart every 30 s. They are only offered while a plain pet is left.
`Peculium.formae[k]` belongs to pet k, so the swarm size stays
`res[PECULIUM_ASSECLA]`. Healing sits in asseclae.c, which is why
asseclae_gradi now takes the full health. The wares follow what you own
at the moment the floor is entered (or a purchase refreshes them).

## 2026-12-28: under the walls

The wild jumper in probatio_harena_merces left the floor and passed the
locked gate, not over the walls (they are 80 high) but UNDER them: it
fell into a pit, and wall boxes began at y 0, so an upgraded dash could
cross below before the fall was noticed. `_muros_fundare` now extends
every full wall down to -20. The other failing checks were the test's
own: the fight robot and a slime can balance on the two sides of one
pillar for ever (the test now steps aside after a second), and a slime
of size 1 splits instead of dying.

## 2026-12-28 - the sproutling model

- `statuae/pet-sproutling.glb` (assets__harena) is made from Fran's
  turnaround (Retro Diffusion, size 64, detailed, one job). Source
  model, art and `motus.py` are in `assets__harena/fontes/pet-sproutling`.
  `motus.py` gives the loose parts joints, tints body and limbs toward
  the art's orange, and writes four cycles: idle, walk, leap, hurry.
  A pet file with all four is animated; without them it stands in its
  rest pose and hops as the drawn pets do.
- Leap and hurry follow the arc (`asseclae_pars`), not the clock.
- The game ends a leap inside the enemy and puts the pet back at once.
  Only the picture differs: it stops short of the enemy, a little to one
  side, and bounces back over 0.26 s. Rules and tests are untouched.
- `statuae pingere` (CPU) shows tinted materials much darker than the
  game does; judge colour in the game.

## 2026-12-28 - thornling, puffling, bloomling models

- Same road as the sproutling, one job each. Sources in
  `assets__harena/fontes/pet-<kind>`; joints and cycles come from
  `fontes/motus-tres.py <kind> <in> <out>`.
- Free changes to the bought parts, made in the script: thorns 1.45
  times larger, puffling eyes larger and body lilac.
- Leaps differ by kind: the thornling rolls once round its middle, the
  puffling claps its cap down (its cloud), the bloomling swings its
  flower. The puffling has no feet: it hovers, and a wave runs round the
  eight lobes of its hem.
- Each kind has its own height in the game, so that bodies match.

## 2026-12-28 - the badger shopkeeper

- `statuae/merchant-badger.glb` takes the place of the drawn fox; without
  the file the fox is drawn as before. Source and script:
  `assets__harena/fontes/mercator-meles`, `fontes/motus-meles.py`.
- Three cycles: idle, greet, sale. All begin and end in one pose; the
  game mixes 0.22 s between them. Greets once when a player comes within
  5 m, again only after everyone was 8 m away. A sale is seen by counting
  sold mats, because drawing may skip steps and miss the one-step flag.
- It turns toward the nearest player, at most 0.95 rad from the camera
  line. Positions come from `h->tutus` (last safe place), so a jump over
  a pit does not turn it.
- Pets for sale now stand on the mat: floating at 0.75 m they hid the
  shopkeeper behind the middle mat.

## 2026-12-29: weaker boots and shoes

Fran found jump height and run speed fun but too strong. Boots now add
50% height (was 100%), each pair of shoes 30% speed (was 100%), so
three pairs give +90%. Dungeon runs by the robot still finish 6 of 6
with every set of items.

## 2026-12-29: the Hungry hole as an item

- `PECULIUM_FAUCES`: owned for good; `res[PECULIUM_FAUCES]` is how many
  times per dungeon floor each player may become the hole. The counting of
  uses belongs to the hole's own module.
- Not sold and not found while `maxima[PECULIUM_FAUCES]` is 0. The commit
  that makes the power playable sets it to 2. That also changes which wares
  a given seed shows, so tests with fixed shops may move then.
- With 2 allowed and one pet owned it shows up in 207 of 1000 shops (three
  wares each, weight 1). `merces.pondus.fauces` can only be 0 or more, so
  rarer means raising the others.
- A beaten boss leaves one in 10 of 100 cases (`merces.fauces.domini`),
  chosen by run seed and floor, so a replay finds the same.
- `peculium_invenire` gives any item for free; chests can use it.
