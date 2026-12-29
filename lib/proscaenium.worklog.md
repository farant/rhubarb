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
