# lapis_ludus worklog

## 2026-12-30: first playable piece

- Split: `ductus` (data), `scalprum` (judge), `lapis_facies` (pixels),
  `lapis_statua` (models), `lapis_ludus` (rules, events). The tool
  `lapis_scriptus` only has camera, light, sound and text, so the walker
  can take the stone without the tool.
- The hand's constant offset is learned (`aberratio`). Without it a hand
  8 units to one side got stuck in small loops (nu, ne, ha, ho, yo).
- Short click starts a stroke that is then drawn without holding the
  button (`suspensa`): drawing with a held button is tiring on a trackpad.
- The face is 64 tile textures. A changed tile is `dimittere` + `parare`;
  `dimittere` does not read the pixels, so they may change first.
- Moss falls by itself from 80 percent: hunting the last tufts is work.
