# ambulator_electio

## 2026-12-29 - the start menu

Fran wanted something like the character screen of WoW: see each
character with its seedlings, several saves, create a character, and no
character switching while playing.

- One file per character (`ambulator_servata`). The first slot is the
  file the walker always had, unmoved, so an older program still finds
  it. The others are `persona-2.volumen` to `persona-8.volumen` beside
  it.
- Nothing is deleted. "Remove" renames the file to `.prior-N`. When the
  first file was put away, the transfer of the even older settings must
  not bring it back: `ambulator_servata_prima_seposita`.
- A save from before the menu has no figure and no name. It is listed as
  "Adventurer" and asks once who it is. Leaving that question writes
  nothing.
- The menu holds the world still, like the dungeon does (`in_electione`
  in tools/ambulator.c). Leaving the world with Menu or Esc saves, closes
  the file and opens the menu again; closing the window still quits.
- The menu appears only when a person plays and names no world option.
  Every start that names a world, a volume, a save or a hidden window
  goes straight in, with the save played last. `-electio 1` forces the
  menu in hidden runs, for pictures.
- Trap: `ambulator_electio_aperire` is called with paths that live in
  the menu itself. Clearing the struct first made both empty, and the
  menu silently did not open. Read first, clear afterwards.
