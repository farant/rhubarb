<!-- issue 00402 | source: tabularium 01M5AJK740ZJ5BFNGKNC2ETCAJ | written 2026-12-15 -->
# imago_png: one medium finding (library audit of 2026-10-18)

slug: imago-png-silent-error-null-pool
tabularium id: 01M5AJK740ZJ5BFNGKNC2ETCAJ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, imago_png, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (1):
- The header says PngFructus.error [the result's error] is always a
  named cause when successus is FALSUM ('numquam tacet', 'it is never
  silent'). With a NIHIL piscina [null memory pool],
  imago_png_codificare [encode] and imago_png_scribere [write] return
  successus FALSUM with an e[mpty error] (cut off in the original).
  (lib/imago_png.c:160)

Probes [sondae]: build/sonda/imago_png_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: imago_png: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- The header says PngFructus.error is always a named cause when successus is FALSUM ('numquam tacet'). With a NIHIL piscina, imago_png_codificare and imago_png_scribere return successus FALSUM with an e (lib/imago_png.c:160)

Sondae: build/sonda/imago_png_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/imago_png.c:161-165 still returns successus FALSUM with an
  empty error when piscina is NIHIL, now with a comment saying so
  deliberately ("Sine piscina ne nuntium quidem erroris fingi potest",
  without a pool not even an error message can be made); the header
  include/imago_png.h:53 still promises "causa NOMINATA si !successus
  (numquam tacet)". So the header and code still disagree. Not run.
suggest: rewrite (as a documentation fix: say in the header that a
  NIHIL piscina gives an empty error)
