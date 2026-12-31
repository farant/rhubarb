# Latin language pack: the crows' lines, words, font

- `vicani.tsv`: what villagers say. Five columns: who, where, when,
  marked line, English meaning (format: `include/sermo_vicanorum.h`).
  `[id|written]` is a word that can be found; there are no readings.
- `verba.tsv`: word id, English gloss. Ids are shared with the other
  packs where the thing is the same.
- `latina.ttf`: Cardo (SIL Open Font License 1.1, `OFL-latina.txt`).

Style: ecclesiastical. Words of three or more syllables carry an accent
on the stressed syllable, as in liturgical books; `æ` and `œ` are
written together. The font has no accented `æ` and no `ý`.

Not used on purpose: sentences that belong to Scripture or the liturgy
in a mouth that would make a joke of them.
