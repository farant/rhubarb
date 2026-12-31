# Line breaking data, Unicode 15.1.0

Fetched 2026-12-30 from the ICU repository of the Unicode Consortium,
tag `release-74-2` (unicode.org was not reachable from the machine that
built this). Licence: Unicode License V3, `LICENSE.txt` in this folder.

- `LineBreakTest.txt`: `icu4c/source/test/testdata/LineBreakTest.txt`,
  unchanged.
- `LineBreakEx.txt`: ranges extracted from
  `icu4c/source/data/unidata/ppucd.txt` by
  `tools/runae_linea_extrahere.py`. Its East Asian width and general
  category agree with the files from unicode.org beside it for every
  code point.

SHA-256:

```
ae7af38ceb2d34e8382b43f08abce0835b1d44aba3b98a1d17ea8f5252284376  LineBreakTest.txt
25f17ce733703f0d2c6320e228079d401b5b30b957aa635cb902ba55ebcbea49  ppucd.txt
49c952cdcc7041d9face9ee77d2d3681adf80d9f416ac295a97888326c8c32f8  LineBreakEx.txt
```
