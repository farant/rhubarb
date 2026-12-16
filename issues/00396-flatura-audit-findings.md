<!-- issue 00396 | source: tabularium 01M5AJGX886DTKRYZZ6BS1WEMV | written 2026-12-15 -->
# flatura: three medium findings (library audit of 2026-10-18)

slug: flatura-audit-findings
tabularium id: 01M5AJGX886DTKRYZZ6BS1WEMV
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-27
tags: audit, flatura, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
flatura is the DEFLATE (inflate/deflate) library.

MEDIUM (3):
- A stored block that follows a Huffman block loses whole bytes.
  _flatura_saltare_ad_byte [skip to byte boundary] clears the whole
  bit_buffer, but _flatura_huffman_legere can put back up to
  maxima_bits minus the code length bi[ts] (cut off in the original).
  (lib/flatura.c:206-207: saltare_ad_byte zeroes
  bit_buffer/bits_in_buffer instead of dropping only
  bits_in_buffer & 7; called at lib/flatura.c:864)
- Inflate never checks a back-reference distance against the bytes
  produced so far. A distance that reaches before the start of the
  output is accepted with status OK and copies uninitialized window
  memo[ry] (cut off in the original). (lib/flatura.c:1162-1189:
  distantia is computed and passed to _flatura_output_copiare with no
  check against output.positus / fenestra.positus)
- flatura_maxima_magnitudo_compressa [largest compressed size] is
  documented as the largest possible compressed size, but the code
  computes a bound for stored blocks only. The fixed-Huffman levels
  and empty input both exceed it. (lib/flatura.c:1992-1998)

Probes [sondae]: build/sonda/flatura_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
- 2026-10-27: (Tuesday) The finding of probe flatura_r2 (a truncated
  stream gave FRACTA_DATUM [corrupt data], never INCOMPLETUS
  [incomplete]; the pack window in lib/git never grew) is FIXED:
  FlaturaLector.exhaustus [exhausted] was added, and flatura_inflare
  returns INCOMPLETUS after exhaustion; tests probatio_flatura
  'truncatio' and probatio_git 'sarcinam magnam' [large pack]
  (hermetic). Seen live: git gc put a 537 K blob into a pack, and
  differre_git on piscina.c broke. The three medium findings above
  (saltare_ad_byte, distance before the start, maxima_magnitudo)
  REMAIN.

## Original (Latin)
titulus: flatura: 3 media (audit 2026-10-18)

corpus: MEDIA (3):
- A stored block that follows a Huffman block loses whole bytes. _flatura_saltare_ad_byte clears the whole bit_buffer, but _flatura_huffman_legere can put back up to maxima_bits minus the code length bi (lib/flatura.c:206-207 (saltare_ad_byte zeroes bit_buffer/bits_in_buffer instead of dropping bits_in_buffer & 7), called at lib/flatura.c:864)
- Inflate never checks a back-reference distance against the bytes produced so far. A distance that reaches before the start of the output is accepted with status OK and copies uninitialized window memo (lib/flatura.c:1162-1189 (distantia computed and passed to _flatura_output_copiare with no check against output.positus / fenestra.positus))
- flatura_maxima_magnitudo_compressa is documented as the largest possible compressed size, but the code computes a stored-block-only bound. The fixed-Huffman levels and empty input both exceed it. (lib/flatura.c:1992-1998)

Sondae: build/sonda/flatura_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: (1) saltare_ad_byte FIXED: lib/flatura.c:210-221 now drops
  only `bits_in_buffer & VII` [the partial bits], with a comment citing
  "recensio imago M5, parcum 01M8SEVRT62D" (commit 6fd263bd1,
  2026-12-01). (2) distance check only partly: _flatura_output_copiare
  (:893) refuses `distantia == 0 || distantia > output->positus` in the
  limited (caller-buffer) mode, but the growing mode (:915-919) still
  reads the window with no such check. (3) flatura_maxima_magnitudo_
  compressa still the stored-block bound (`mensura_originalis +
  numerus_blocks * V + XVIII`). Not run.
suggest: rewrite (keep items 2, growing mode only, and 3; note item 1
  closed by 6fd263bd1)
