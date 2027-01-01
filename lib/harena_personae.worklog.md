# harena_personae and harena_electio worklog

## 2027-01-01 Characters in the dungeon app

- Fran: the dungeon on the phone should have the character list and creation screen,
  and several characters. The saved run on the phone must survive.
- The first slot IS the folder older versions write to (build/harena). Nothing is moved
  or converted, so an older version of the app still finds its files. A first slot without
  persona.txt but with skills or a run is an old save: its figure comes from the run, and
  Play asks once for a name.
- Not built on ambulator_servata: that keeps a volumen per character with acorns and
  skills, while the dungeon keeps a run with its own acorns in text files. Converting would
  have risked the one thing that must survive.
- persona.txt decides the figure, not the run: the Figure button can change it after the
  floor was saved.
- Put away means moved to seposita-N. persona.txt moves first, so a crash halfway leaves
  the slot free; what is left over is put aside before a new character uses the slot.
- Choosing the character you came from returns to the paused game as it was. Choosing
  another goes back to the start of that one's floor.
- The campfire scene is the walker's (ambulator_electio_scaena), without trees: the
  arboretum would have to be built at start.
- Names moved from ambulator_electio.c to personae_ludi.c; both lists share them.
- Only with -electio (tools/ios/ludi/harena.txt). Computers start as before; there M in
  the pause menu opens the list.
