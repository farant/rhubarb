# Japanese language pack: merchant lines, words, font

- `dicta.tsv`: marked line, English meaning. `[id|written|reading]` is a
  word that can be found, `[|written|reading]` only has a reading.
  `は{wa}` gives the kana before it a sound other than its usual one.
- `mercator.tsv`: the same lines as the walking game uses them, in a
  fixed order; `@` is the price.
- `vicani.tsv`: what villagers say. Five columns: who, where, when, marked
  line, English meaning (format: `include/sermo_vicanorum.h`). Uses only
  kana and the kanji already in the font.
- `verba.tsv`: word id, English gloss.
- `iaponica.otf`: Noto Sans JP (SIL Open Font License 1.1,
  `OFL-iaponica.txt`) cut to all kana, ASCII and the kanji of these lines
  with `pyftsubset`, 2026-12-30.

Lines and words are from the design "Words as loot" (Fran's project,
2026-12-30). A fluent speaker should read them before a release.
