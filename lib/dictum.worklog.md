# dictum, loquela, glyphotheca, bulla, runae_linea, dicta_tabula

## 2026-12-30: dialogue lines with readings and glosses

- `runae_linea` is UAX #14 (Unicode 15.1), all 10,274 lines of
  LineBreakTest pass. `dictum` uses it only as the outer limit: inside
  that it prefers phrase ends (after punctuation, before a marked word,
  never between a number and what it counts), otherwise a line ends in
  "買います / か。" and a lone syllable drops to the next line.
- A line must not move when a word is found, so glosses take part in the
  layout whether they are shown or not. First try: the cell is as wide as
  the gloss. That left odd holes around short words (高い with "high;
  expensive"). Now a gloss may hang over neighbours that have none, and
  only two glosses push each other apart.
- Kana shared by the form and its reading at either end are cut from the
  reading, so か stands over 買 alone in 買います.
- `atramentum_miscere` now composites onto transparent pixels too
  (straight alpha, as pictrix blends). Drawing into a clear table and
  blending that over a scene differs from drawing on the scene by at most
  1 of 255. On opaque pixels the arithmetic is the old one, so the page
  digest stayed.
- A bubble at 2560x1440 costs about 5 ms of processor time; hence
  `loquela_mutata`, so a standing line is painted once.
- `pictrix` needed no change: a table exactly as large as the target is
  drawn one to one on both systems. It is uploaded whole each frame.
- Missing for other scripts: shaping (Arabic, Indic, Hebrew points) and
  lines that mix directions. `sinistrorsum` mirrors a whole line only.
