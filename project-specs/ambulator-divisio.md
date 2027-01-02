# Splitting tools/ambulator.c

The walker's main file had about 14,000 lines and 340 functions, and
nearly every branch changed it. Since 2027-01-02 each feature's connecting
code has a file of its own and the main file has about 8,700 lines. This
page says where things are, how to add a feature, and how a branch written
before the split is carried over.

## Where things are

`ambulator_nexus_X` holds the functions of feature X that need the
walker's state, with its options. The feature's logic stays in the
`ambulator_X` and kit modules.

| Feature | File |
|---|---|
| Start menu, stone garden | `ambulator_nexus_electio` |
| Opening, writing and closing the save | `ambulator_nexus_servata` |
| Ground, walking window, island | `ambulator_nexus_terrenum` |
| Castles | `ambulator_nexus_castella` |
| Rivers, falls, lakes, sea | `ambulator_nexus_aquae` |
| Granite, schist, tuff, loose rocks | `ambulator_nexus_petrae` |
| Town and villagers | `ambulator_nexus_oppidum` |
| Houses one can enter | `ambulator_nexus_conclavia` |
| Dungeon gates and dungeons | `ambulator_nexus_antra` |
| Fighting, ranged weapons, seedlings | `ambulator_nexus_pugna` |
| Surfing and rings | `ambulator_nexus_unda` |
| Flying machine | `ambulator_nexus_aliger` |
| Climbing | `ambulator_nexus_scansio` |
| Sheep | `ambulator_nexus_oves` |
| Birds, crows, fireflies | `ambulator_nexus_alites` |
| Carved stones, letters, words | `ambulator_nexus_stelae` |
| Map | `ambulator_nexus_charta` |
| Merchants' camps | `ambulator_nexus_castra` |
| Command wheel | `ambulator_nexus_rota` |
| Touch screen | `ambulator_nexus_tactus` |
| Game recording | `ambulator_nexus_memoriale` |
| Cape, feet, outfit | `ambulator_nexus_persona` |

These have only their options in a file of their own, and their code is
still in `tools/ambulator.c`, because it causes no conflicts: drawing
(`_pictura`), time of day and season (`_tempus`), wind and falling leaves
(`_aura`), sound (`_sonus`), reports (`_relatio`), travellers and roads
(`_viae`), questions from outside (`_rogationes`), the asset workshop
(`_officina`).

`ambulator_cursus.h` has the struct `Cursus` and the small functions that
several features share. `ambulator_optiones.h` has all start options.
`tools/ambulator.c` keeps `principale`, the loop and the order of calls.

## Rules

- Libraries, not a framework: no hidden registration, and no table of
  callbacks that runs the loop. Whoever reads the step sees every call.
- A feature's header names the walker only as `structura Cursus;`. Its C
  file includes `ambulator_cursus.h`. Another feature's functions are
  called through that feature's header.
- What another game could use goes into a kit module (`supellex`), not
  into `ambulator_nexus_X`.
- When two branches add neighbouring lines to a list, keep both.

## Adding a feature

Example: surfing (`ambulator_nexus_unda`). It touches these places; a
smaller feature leaves some out.

1. **Files.** `include/ambulator_nexus_unda.h` and
   `lib/ambulator_nexus_unda.c`. Name the module in `strata.stml` (layer
   `ludus`, family of the walker) and in `docs/ginger-ale.md`; then
   `tools/strata.sh` must report no faults.
2. **State.** One member in `Cursus`, of a struct the feature declares:
   `AmbulatorUnda unda;`.
3. **Options.** A table in the feature's C file, and two lines elsewhere:

   ```c
   hic_manens constans OptioLudi OPTIONES[] = {
       { "-circuli", OPTIO_LONGUS, offsetof(OptionesUndae, circuli),
         "0", "3", "1", "N",
         "rings for the earth wave; 2 and 3 are tests" }
   };
   ```

   `OptionesUndae unda;` in `Optiones` (`ambulator_optiones.h`), and
   `partes[n++] = ambulator_nexus_unda_optiones(&o->unda);` in `_partes`
   (`lib/ambulator_optiones.c`). Range check, default and help text come
   from the table.
4. **Step.** One line in the walker's step in `tools/ambulator.c`, at the
   place where the order needs it (see "Order that must not change"):

   ```c
   eventa = ambulator_nexus_unda_curare(cursus, ms) || eventa;
   ```

   The call stands left of `||`, or it is skipped when something else
   already happened. It returns whether the picture must be drawn again.
5. **Keys.** One `si` in `_eventum_tractare`; the function returns VERUM
   when it used the key: `ambulator_nexus_unda_clavem(cursus, e)`. What
   comes earlier wins. Gamepad buttons go the same way through
   `_moderamina_haurire`, with a function `..._notitiam`. Check
   `docs/ginger-ale.md` and the message file before taking a button.
6. **Command wheel.** A command and its picture beside the others, one
   `rota_addere(r, "Surf", ICON_UNDAE, reason, IUSSUM_UNDA)` in
   `_iussa_rotae_ponere` (`lib/ambulator_nexus_rota.c`), and one `casus`
   in `_iussum_rotae_perficere` (`tools/ambulator.c`). `reason` is the
   short text why it is not possible now, or NIHIL. Ten commands fit
   (`ROTAE_IUSSA_MAXIMA`); nine are taken.
7. **Drawing.** Bodies in the world are added in `_scaenam_pingere`, texts
   and panels in `_per_machinam_pingere`, before `_velum_pingere`. In
   dungeons, houses, the garden and the start menu that function returns
   earlier: a panel that must show there needs a call in each.
8. **Save.** Only what must outlive the run. Reserve the next step in the
   message file first. Then a member in `Possessiones`, a value in
   `VALORES`, one line each in `_legere` and `possessiones_servare`
   (`lib/possessiones.c`), and `POSSESSIONES_GRADUS` plus one. Never
   change the form of a value that exists: an older build must still read
   its own. After a change worth keeping, call
   `ambulator_nexus_servata_condere(cursus)`.
9. **End.** What owns graphics memory is released in `_finire` before the
   renderer closes.
10. **Proof.** A test of the logic without the walker, a scene in
    `tools/itineraria/scaenae.txt`, and `-signatura FILE` twice with the
    same result. New behaviour stays off behind its option until Fran has
    tried it.

## Carrying an older branch over

`ambulator-divisio.tabula` lists the functions that are still in
`tools/ambulator.c`, with the file each would go to. What is not in the
list has moved. `tools/ambulator_rami.sh -probare` checks the list
against the source; `tools/ambulator_rami.sh BRANCH` shows what a branch
changes per function. Merge the version from before a move first, then the
move; take the moved version of `tools/ambulator.c` and put the branch's
own lines into the new file. A new function in `tools/ambulator.c` needs
an entry in the list.

| Moved | Before | After |
|---|---|---|
| Saving, menu, water, rock, terrain, castles | 9a405cc03 | 86fe77e77 |

## Order that must not change

- Step: menu, dungeon, house, skill tree, stones, map, camp or wheel,
  then the world.
- Time of day, season and sheep run before the settings are read (in
  dungeons and houses after).
- Terrain, then the light of the field, then rest counting, then jumps.
- `victus` of the giant is read before the fight and used after it.
- Birds, fight, surfing and flying run before the character moves;
  houses giving way, villagers and the saved day after it.
- `eventa = _x() || eventa` always calls `_x`.

## Proof of a move

A move is a commit of its own, with nothing else in it. Suspected bugs are
reported, never fixed in a move. Against the version before it:

1. Same options with a fixed step and `-signatura FILE`: same files.
2. The saves both versions write: `bin/servata_conferre` says `idem`, also
   for old saves, a new character and a run that was killed.
3. The fixed pictures: no pixel differs. Where a scene does not show the
   moved code, add one that does.
4. The robot tour passes. Frame time is not worse.

Not covered: sound, dust and leaves, and how the game feels.
