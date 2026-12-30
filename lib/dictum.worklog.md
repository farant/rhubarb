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

## 2026-12-30: sounds over kana, and a choppy demonstration

- Sounds stand in the furigana band. Furigana only ever stands over
  kanji and sounds only over kana, so the two never meet and the line
  needs no extra height. English stays alone below.
- What a player learns is a sign (か, the dots, ゃ, っ, ー), what is read
  is a unit (が, きゃ, って). Unit limits do not depend on what is known,
  so nothing moves; only the sound and the part it stands over do.
- Sounds over furigana (`soni_lectionis`) work but are about 8 pixels
  high at 720 lines and every line grows, so they are off by default.
- `mercator_loquens` handed `horologium_ludi_nunc / 1000` to the
  animation as f32. That clock counts from the start of the computer:
  after 3 days a float holds only steps of 1/32 s, after 12 days 1/8 s,
  and the animation jumps although every frame is drawn. Count from the
  start of the run. Pictures made with `-fixus` cannot show this.

## 2026-12-30: the bubble is sent to the graphics card once (`lamina`)

- Measured on a MacBook (M2, 2560x1440, other builds running): letters
  0.2 to 0.4 ms per frame, but `pictrix_tabulam_pingere` with a table as
  large as the screen 2 to 5 ms of processor time and 3 ms or more of
  graphics time, every frame, although the bubble changes only while a
  line is being spoken.
- `lamina` keeps one rectangle on the card. `loquela_area` says which
  rectangle the bubble touched. The table in memory stays as large as
  the screen; only the changed part travels, only when it changed.
- `probatio_lamina` compares it with `pictrix_tabulam_pingere` pixel by
  pixel; it needs a real graphics card (macOS, Windows).

## 2026-12-30: the outdoor merchant speaks (`sermo_mercatoris`)

- The language pack moved to `linguae/iaponica` (it was a test fixture).
- In the walker the head moves on the screen all the time. Redrawing the
  bubble for that would cost milliseconds per frame, so it is drawn into
  a small table of its own and `lamina_locare` only moves it. At a
  screen edge the bubble stays inside and its tail no longer reaches the
  head; accepted, because redrawing would be needed otherwise.
- `loquela` compares the new text with the old one to keep letters that
  are already spoken. Lines with a price are written into two buffers in
  turn, or the comparison would look at the same memory twice.
- How a player learns words is not here. `-verba` and `-kana` stand in.
