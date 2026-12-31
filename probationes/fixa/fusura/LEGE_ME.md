# Fixture fonts for fusura, lineamenta, atramentum and specimen

Cut down to the characters in `specimen.tsv` (plus printable ASCII and a
few Latin letters for Cardo) with `pyftsubset` from fonttools,
2026-12-30. Layout tables were removed. All are under the SIL Open Font
License 1.1; the licence texts are beside them. The CJK fonts reserve
only the name "Source", which these files do not use.

| File | From | Why it is here |
|---|---|---|
| `cardo.ttf` | Cardo Regular (David J. Perry) | TrueType, composite glyphs, Latin and Greek |
| `hebraica.ttf` | Noto Serif Hebrew | variable font, drawn at its default weight |
| `phoenicia.ttf` | Noto Sans Phoenician | Old Hebrew letters, cmap format 12 |
| `iaponica.otf` | Noto Sans JP | CFF with CID keys |
| `sinica-simplex.otf` | Noto Sans SC | same characters, mainland shapes |
| `sinica-vetus.otf` | Noto Sans TC | same characters, Taiwan shapes |
| `coreana.otf` | Noto Sans KR | same characters, Korean shapes |

`specimen.tsv` is the page: font file, direction, label, text. To show
other text, point `specimen_litterarum -fontes DIR` at a folder with the
complete fonts and an edited `specimen.tsv`.
