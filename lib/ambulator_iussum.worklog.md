# ambulator_iussum worklog

## 2026-12-26 - commands for the walker's query port

Fran asked for a way to control a running walker's position and state
from outside, and for a way to reproduce the view he is looking at.
Decisions agreed before code:

- Commands are OFF unless the walker is started with `-rogationes 2`.
  The default (`1`) stays read-only, so a session Fran is playing
  cannot be changed from outside.
- A small fixed set of verbs, numbers only: `i X Z`, `specta G [I]`,
  `hora H`, `tempus-anni N`, `aura N [1]`, `nubes N`. Not a scripting
  language.
- A command calls the same setter as the matching start option
  (`_horam_ponere`, `_oculum_ponere`, `_tempus_anni_ponere`,
  `_auram_cogere` in tools/ambulator.c), so "started at" and "told to"
  cannot drift apart.
- The read-only question `mandatum` gives the start line that
  reproduces the present view. It needed three new start options:
  `-gyrus`, `-inclinatio`, `-minuta`.

This library holds only what can be tested without a window: the line
parser and the writer of the start options.

Things found while building:

- The first jump did nothing. `terrenum_tesserae_curare` does not move
  the walkable window until every tile of the new window exists, and
  with worker threads that takes several frames. The jump is therefore
  a pending state in the walker: the ground is built around the TARGET
  each frame, and the character is placed once the walkable table
  covers the target (`mundus_solum_genus` is not NIHIL there). It
  gives up after 30 seconds. `status` reports `saltus 1` while it is
  pending and `saltus_fractus 1` if it gave up.
- `status` also reports `quadra_quieta`: frames in a row in which no
  tile was built and no worker job was pending. After a jump or a
  season change, wait for it to pass about 30 before taking a
  picture.
- A forced weather from the start option is static (the weather is
  never stepped). A command without the second number sets
  `aura_fluit`, which steps the forced weather toward its target, so
  the change can be watched. Start-forced weather is unchanged.
- The jump saves and restores the camera angles around the
  placement, so the view direction survives it.

Checked on Windows 2026-12-26: jump of 240 units and of about 140,000
units; camera, hour, season, gradual heavy rain (cloud cover 0.31 ->
0.50 over 24 s); a walker without the flag refuses commands; a walker
started from the `visus` line shows the same view as the commanded
one; the port listens on 127.0.0.1 only (a connection to the
machine's network address is refused).

Not checked: commands on macOS and Linux by hand; a jump onto water or
rock (the walker's placement falls back to a free cell nearby); a
jump while inside a scene interior is refused but was not tried.

## 2026-12-28 -orbis in the view line

The view line left out the island size, so "return here" loaded another
world. `AmbulatorVisus.orbis` (0: no island) now writes `-orbis N`.

## 2026-12-28 persona G

`persona 1` and `persona -1` press the keys `]` and `[`: next and
previous character, so a hidden test can change characters.
