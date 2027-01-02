# Start a new game

The starter `tiro` is a tiny complete game: a figure gathers lights on a
plain floor against the clock. It already has a title menu, three save
slots, pause, settings, sound effects, music, keyboard, mouse and
gamepad. You copy it and replace the rules and the pictures.

## Make the copy

```
./tools/ludum_novum.sh piscator
```

The name is one word of 3 to 16 small letters. The command writes the new
files, adds the game to `strata.stml`, `aedificatio.stml` and
`docs/ginger-ale.md`, and touches nothing that exists. Then build and
play:

| | Build | Play |
|---|---|---|
| Mac | `./tools/piscator_struere.sh` | `bin/piscator` |
| Windows | `./tools/windows/instrumentum_struere.sh piscator` | `bin/piscator.exe` |

`bin/piscator -usus` lists the start options. On the Mac run
`silva/formator.sh -scribere` on the new files once: the new name has
another length, so the columns shift.

## Which file to change

Change them in this order. After each step the game still runs.

1. `lib/piscator_ludus.c`: the rules, and nothing else. It only knows
   where the figure stands, so a whole round can be played in a test
   without a window (`probationes/probatio_piscator_ludus.c`). Change
   the test together with the rules.
2. `lib/piscator_scaena.c`: what you see. The floor is one model that is
   both drawn and walked on. Replace `_aream_struere` with your own
   shape, a model file, or terrain. `tools/vulcanus.c` shows terrain.
3. `lib/piscator_servata.c`: what a saved game remembers. One line in
   the struct, the table, the reader and the writer per value.
4. `tools/piscator.c`: keys, sounds, menus, start options and the loop.

In `tools/piscator.c`:

| To add | Where |
|---|---|
| a key or button | a name in `Actio`, a line in `LIGAMINA`; then read it in `_voluntatem_legere` |
| a sound | a name in `Sonus`, a line in `SONORUM`; play it with `soni_ludi_sonare` |
| another song | `CARMEN_LUDI`: any title from `carmina.stml` |
| a player's setting | a field in `Mei`, a line in `MEI`; the menu line and remembering it follow |
| a start option | a field in `Optiones`, a line in `OPTIONES`; the help text follows |
| a menu page | a name in `Pagina`, a case in `_paginam_implere`; its commands in `_iussum_exsequi` |

The loop is `_ansa`: read the controls, take as many fixed steps of a
hundredth of a second as the time asks for, draw. One step is `_gradi`.
Keep everything that changes the game inside a step. Then recorded
controls play back exactly, at any frame rate.

If your game is not in third person, `mundus_lusor` (figure and camera)
is the part to replace. It is used in `_gradi`, `_gradi_quietum`,
`_gyrum_incipere` and `lib/piscator_scaena.c`. For a side view look at
`saltator`, for a fixed view from above at `harena`. All other parts stay.

## Look at it without playing

A hidden run makes no sound and never touches a player's saves:

```
bin/piscator -occulta -fixus -gyrus 1 -quadra 90 -capturae 30,60 -basis build/look
```

writes `build/look_000030.png` and `build/look_000060.png`.

- `-pagina 4` shows a menu, here the pause.
- `-elige Play -elige 1` presses menu lines by the way they start.
- `-domus build/try` keeps saves and settings in that folder, so that
  saving can be tested too. Delete the folder afterwards.
- `-inscribe FILE` records what you play and `-acta FILE` repeats it.
  Both runs end with the same `sigillum` if nothing changed. The control
  names in the file are the words in `ACTIONUM_TITULI`.

Without `-domus`, a player's files are `servata/piscator/` and
`mores/piscator.volumen` in the folder `.rhubarb` of the home folder.

## Before you hand it over

`./tools/strata.sh`, `./compile_tests.sh piscator`, and your own sentence
about the game in `strata.stml` and `docs/ginger-ale.md`.

## What the existing games could move over

The starter's kits do work that the older games each do by themselves.
Nothing has been moved. Each line could be done alone; the first ones
give the most for the least risk.

| Kit | Who could use it | What it would replace |
|---|---|---|
| `optiones_ludi`, `cursus_ludi` | `iactator`, `tempestas`, `vulcanus` | their option readers and help texts, about 100 to 125 lines each, and the opening of the window |
| `optiones_ludi`, `cursus_ludi` | `saltator`, `vorago`, `harena` | the same, about 75 to 165 lines each. Their windows are opened in `*_fenestra.c`, which also holds their keys, so that part needs more care |
| `optiones_ludi` | `ambulator` | a reader of about 690 lines. Best done while its main file is being split, one table per part |
| `cursus_ludi_domus` | `saltator`, `vorago`, `ambulator` | five places that each find the home folder and decide whether a person is playing |
| `loculi_ludi`, `index_ludi` | `saltator` | its own slot menu (choosing, emptying, drawing) and its pause |
| `index_ludi` | `vorago` | parts of `vorago_tabella`. It also shows stars and best times, so look first whether plain lines are enough |
| `soni_ludi` | `vorago`, `saltator` | the setting up of effects and music in `vorago_sonus` and `saltator_sonus`. `saltator` also plays wind and birds, which the kit does not |
| `mores_ludi` | all | nothing yet: no game has a menu page for sound, music and full screen (`harena` has a panel for its many numbers), so this would be new for the player |

Better left alone: the start menu of `ambulator` (it shows the characters
in 3D) and the sound of `harena` (its music follows the bosses).
