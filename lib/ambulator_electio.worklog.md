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

## 2026-12-29 - joined with the bow's save format

- Figure and name are step II of `POSSESSIONES_GRADUS`. A file from an
  older build is therefore copied, byte for byte, to `VIA.ante-N` before
  this build opens it for writing; without that copy it is not opened.
  Looking at the list (`possessiones_inspicere`) never writes and makes no
  copy.
- `-electio 1` without a world option now also gives a hidden run the
  world a person gets, renderer included, so that start can be tested.

## 2026-12-29 - a character continues where it last stood

- Line `possessiones.locus` ("1 seed island x z heading", centimetres),
  step IV of `POSSESSIONES_GRADUS`; III is reserved for the melee tree.
  Written only in the world a person gets without options, and only while
  the figure stands on ground, so nobody comes back in mid air, on a wall
  or at sea. Entering a cave stores the spot in front of its mouth.
- The walk window cannot be moved at once to a distant place: until the
  new tiles are built the OLD window stays, and `mundus_lusor_ponere` then
  takes the nearest free cell of the old one, without any error. So the
  menu uses the walker's jump (`_saltum_curare`) under the black screen,
  also for the way back to the start.

## 2026-12-30 - the new island is the world a person gets

Both 2026-12-29 notes above speak of "the world a person gets". Since
today that is the new island (granite, schist, tuff; seed 1, 512 cells),
no longer the old one (seed 7, 256 cells):

- `-electio 1` without a world option gives a hidden run the NEW island.
  A comparison that needs the old one says `-insula 0`.
- `possessiones.locus` still belongs to the old island only; the new one
  has its own line, `possessiones.locus_insulae` (step IX). A character
  whose save knows only an old place starts at the beginning of the new
  island, and the old place stays in the file for `-insula 0`.
- A world named by numbers (`-terrenum 7 -orbis 256`) is what it always
  was; without `-insula` nothing of the new island is added.

One line decides: `AMBULATOR_MUNDUS_ORDINARIUS` in
include/ambulator_mundi.h.

## 2027-01-01 - 32 characters, lists that scroll

- `AMBULATOR_SERVATA_MAXIMA` is 32: `persona-9.volumen` to
  `persona-32.volumen` are new names beside the old ones. Nothing in a
  save changes, so older files open as they are; an older program simply
  does not see the files above 8.
- Both lists (saves, and figures while creating) show 8 rows at most. The
  window (`ordo_primus`, `figura_prima`) is moved only as far as needed to
  keep the selection visible. A row on the screen is therefore
  `ordo_primus + k`, which a touch must add. Figure rows now have a fixed
  height; before, they were squeezed and overlapped from the 12th figure on.
- When all places are taken the last row says "List is full (32)" and
  choosing it gives a message. Before, "+ New character" was simply gone.
