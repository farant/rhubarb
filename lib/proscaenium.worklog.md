# proscaenium.worklog.md

## 2026-12-27 - why it exists, and what it does not do

Taken from what the walker (`tools/ambulator.c`) and the platformer
(`lib/saltator_fenestra.c`) had both written. It opens and closes; it
has no loop, reads no events and draws nothing, so it is not a
framework. The parts stay public fields.

- Three opening steps instead of one, because the walker shows its
  loading picture between window and renderer, and a scripted run never
  opens the gamepad.
- A step that fails leaves what it did open: the walker accepts a
  renderer without the model drawer and says so. `proscaenium_claudere`
  cleans up after any mixture, and may be called twice.
- `proscaenium_notitiam_haurire` after the gamepad was closed still
  returns the last "all released" notices, silenced as when the window
  is not in front. The walker relies on that at shutdown.
- Named actions are a separate module (`ligamina`) which does not know
  this one. The walker does not use it: its keys go through the pane's
  own event handler, and its letter keys are one-shot commands, not
  held actions. Moving them would change behaviour, so it was left out.

## 2026-12-30 - One reaction to a lost graphics device

All four games ask `proscaenium_machina_amissa` once per frame, leave
their loop, save, close everything, and only then call
`proscaenium_amissionem_nuntiare` and exit 1.

- The order matters: save first, message last. The message is modal, so
  a save behind it would wait for a click that may never come.
- The text tells the truth about the save: BENE, FRACTA (earlier save
  unchanged) or NULLA (nothing said). Only the walker and the platformer
  have progress to report.
- Hidden windows never show the message; they write to stderr. Visible
  ones also append a line to `HOME/.rhubarb/machina_amissa.txt`, in
  local time, to compare with the Windows event log.
- Test switches from the environment, for any game:
  `PROSCAENIUM_MOLLIS=1` (software renderer) and
  `PROSCAENIUM_AMISSIO=N` (pretended loss after N frames).
- Volume saves were already one transaction. The arena's three text
  files were not: they are now written beside and renamed.

## 2026-12-30 - Rebuild first, close only if that fails

`proscaenium_machinam_restituere` tries 16 times, 250 ms apart, and at
most 3 times in 10 minutes; after that the game saves and closes as
before, so a card that keeps failing cannot trap the player in a loop.
The walker saves before it tries. `proscaenium_machina_perdita` is the
one-line form for games that keep no handles of their own.

Checked with fixed steps and the software renderer on Windows and Mac:
all four games, the island and a stone being brushed draw byte-identical
pictures after two losses. `PROSCAENIUM_AMISSIONES=M` sets how many
losses are pretended (99 tests the closing path).
## 2026-12-31 - macOS slowed hidden runs down: `proscaenium_vigilare`

- A hidden walker in the town on the MacBook ran at 62 to 64 frames a second
  for 25 s and then at 4 to 10 until the end (both of two runs of 60 s). With an
  `NSProcessInfo` activity held it stayed at 62 to 63 (both of two runs).
  Without the town four runs stayed at 62 to 63 either way; why only the town
  was slowed is not known. The mini never showed it.
- So every hidden run now holds the activity from opening the window to
  closing it (INSOMNIA_LUDUS). `PROSCAENIUM_SOPOR=1` in the environment turns
  that off, to compare with older measurements.
- Visible window: held with the display kept on, but only while somebody
  plays. Paused or minimized: let go at once. Behind other windows: after 60 s.
  Apple's pages do not say whether gamepad input counts as use of the
  computer, so the display is asked for explicitly.
- Known limit: a visible game left alone without a pause keeps the display on.
- Checked on the mini: with the display kept on, `pmset -g assertions` lists
  the process twice (system and display sleep), and nothing one second after
  `kill -9`. The hidden-run level is not listed there: it stops App Nap, not
  sleep. The proof for it is the MacBook's frame count.

## 2026-12-31 - only hidden runs hold it (while joining)

- The first version also held it for a visible window in play, with the display
  kept on. Its known limit (a game left alone without a pause keeps the display
  on for good) is not acceptable on a laptop, so a visible window now holds
  nothing: display, sleep and battery stay with the system, as before.
- The per-frame call `proscaenium_vigilare` is gone. The hidden window holds it
  from `proscaenium_fenestram_aperire` to `proscaenium_claudere`, so every game
  has it without a call of its own.
- Not tried: whether macOS lets the display go dark while somebody plays with a
  gamepad only. If it does, that needs its own rule (recent input, not "in
  play").
