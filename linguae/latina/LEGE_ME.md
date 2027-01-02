# Latin language pack: the crows' lines, words, font

- `vicani.tsv`: what villagers say. Five columns: who, where, when,
  marked line, English meaning (format: `include/sermo_vicanorum.h`).
  `[id|written]` is a word that can be found; there are no readings.
- `verba.tsv`: word id, English gloss. Ids are shared with the other
  packs where the thing is the same.
- `latina.ttf`: Cardo (SIL Open Font License 1.1, `OFL-latina.txt`), cut
  from `Cardo-Regular.ttf` of Google Fonts (400 KB, downloaded
  2027-01-01) to Latin letters, macron vowels, Welsh circumflex vowels
  and a few Greek ones. Outlines and widths are untouched. The Welsh pack
  uses the same file. To add letters, run
  `perl tools/litteras_secare.pl` on the full font again.

Style: ecclesiastical spelling; long vowels carry a macron (`ā ē ī ō ū
ȳ`) and there are no stress accents. `æ` and `œ` are written together and
are long by themselves, so they carry none. Word ids stay plain.

Not used on purpose: sentences that belong to Scripture or the liturgy
in a mouth that would make a joke of them.
