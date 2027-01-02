# Welsh language pack: the salamanders' lines, words, font

- `vicani.tsv`: what villagers say. Five columns: who, where, when,
  marked line, English meaning (format: `include/sermo_vicanorum.h`).
  `[id|written]` is a word that can be found; there are no readings.
- `verba.tsv`: word id, English gloss. Ids are shared with the other
  packs where the thing is the same.
- The font is the Latin pack's Cardo, `../latina/latina.ttf` (SIL Open
  Font License 1.1, `../latina/OFL-latina.txt`), which has ŵ, ŷ, â, ê, î,
  ô, û and their capitals.

Style: simple modern Welsh, polite (`chi`), one short sentence or two.
The marked word stands mutated, as the sentence needs it (`tref`, `y
dref`; `tŷ`, `fy nhŷ`; `grisiau`, `o risiau`).

Checked 2027-01-01 against Wiktionary (gender, plural, mutations) and
Wikipedia's "Colloquial Welsh morphology" and "Literary Welsh
morphology". `braf` stays unmutated after `yn`: that is the rule, not an
oversight. `gwlithen` is a slug: no Welsh word for a slime was found, and
the crows' Latin does the same. A fluent speaker should read all of it
before a release.
