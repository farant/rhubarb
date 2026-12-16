<!-- issue 00614 | source: tabularium 01M8T23GXZ3PB1VW5JYXX1PXRW | written 2026-12-15 -->
# imago_jpeg: a faster entropy decoder (local bit state per block, fast AC table with extension)

slug: jpeg-faster-entropy-decoder
tabularium id: 01M8T23GXZ3PB1VW5JYXX1PXRW
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-02   last event: 2026-12-02
tags: imago, jpeg, velocitas
anchored to: lib/imago_jpeg.c
within: imago decoders (parcum, clausum: closed)
blocked by / blocks / follows / relates to: none

## Description
T10 measurement (12 MP, cjpeg q90, 3.87 MB, CPU, minimum of three):
ours 128 ms, stb 96 ms (ratio 1.34, D12 <= 1.50 passes), 1/8 scale
61 ms - at 1/8 almost all of it is entropy decoding (_symbolum,
_quadrum_tractare).

Already done in T10: a 64-bit bit buffer greedily filled, a fast
byte path, the loop in locals (i8* aliases everything).

Remaining: (1) the reader state (buffer, bit count) in local
variables for the whole block, written back to j only on the slow
path (sign, end); (2) a fast AC table that gives symbol + magnitude
bits + extended value in one lookup (like stb's fast_ac, libjpeg's
jdhuff lookahead). Pixels do not change (D13 free). Benchmark:
probationes/probatio_imago_velocitas_benchmark.c (how to run it is in
its header).

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: imago_jpeg: decodificator entropiae velocior (status bitorum localis per quadrum, tabula AC rapida cum extensione)

corpus: T10 mensura (12 MP, cjpeg q90, 3.87 MB, CPU, minimum trium): nostrum 128 ms, stb 96 ms (ratio 1.34, D12 <= 1.50 transit), 1/8 61 ms - ad 1/8 fere totum est entropia (_symbolum, _quadrum_tractare). Iam factum in T10: alveus LXIV bitorum avide impletus, via rapida octetorum, ansa in localibus (i8* omnia aliasat). Restat: (1) status lectoris (alveus, bitus) in variabilibus localibus per quadrum totum, solum in via tarda (signum, finis) in j scriptus; (2) tabula AC rapida quae symbolum + bitus magnitudinis + valorem extensum uno aspectu dat (ut stb fast_ac, libjpeg jdhuff lookahead). Pixela non mutantur (D13 liber). Benchmark: probationes/probatio_imago_velocitas_benchmark.c (cursus in capite).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/imago_jpeg.c _symbolum (533-560) still reads and writes
  the bit state through j (j->alveus, j->bitus) on every symbol, and
  the block loop (around 1840-1880) calls _symbolum then
  _bitus_legere/_extendere separately - there is one 9-bit fast table
  (tabula->rapida) for the symbol only, no fast AC table giving
  symbol + magnitude + extended value. Last commits touching the file
  are Linux-port warning fixes (ec5f547cc, 289aa64fa) and the decoder
  review 6fd263bd1. Not benchmarked.
suggest: keep
