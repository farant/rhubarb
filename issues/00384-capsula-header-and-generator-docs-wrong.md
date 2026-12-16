<!-- issue 00384 | source: tabularium 01M5AJCXN4NW6XAEK4Z6R4AASY | written 2026-12-15 -->
# capsula: two medium findings (audit 2026-10-18)

slug: capsula-header-and-generator-docs-wrong
tabularium id: 01M5AJCXN4NW6XAEK4Z6R4AASY
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, capsula, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
capsula is the embedded-file archive library. MEDIUM (2):
- capsula.h says mensura_compressa [compressed size] is '0 if
  uncompressed', but uncompressed embedded entries store comp_size ==
  raw_size, and the disk mode stores 0. (include/capsula.h:66)
- tools/capsula_generare.c's header comment and usage text document a
  '[section] files= / compress=' TOML layout, but the parser only reads
  top-level '<sectio>_files' / '<sectio>_compress' keys.
  (tools/capsula_generare.c:8-11 and 689-693 vs 763-795)

Probes: build/sonda/capsula_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: capsula: 2 media (audit 2026-10-18)

corpus: MEDIA (2):
- capsula.h says mensura_compressa is '0 if uncompressed', but uncompressed embedded entries store comp_size == raw_size, and the disk mode stores 0. (include/capsula.h:66)
- tools/capsula_generare.c's header comment and usage text document a '[section] files= / compress=' TOML layout, but the parser only reads top-level '<sectio>_files' / '<sectio>_compress' keys. (tools/capsula_generare.c:8-11 and 689-693 vs 763-795)

Sondae: build/sonda/capsula_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. include/capsula.h:66 still says
  'Compressed size (0 if uncompressed)' (disk mode still stores 0,
  lib/capsula.c:192). tools/capsula_generare.c:8-11 still documents
  '[libri] files = [...] / compress = true', while the parser
  (tools/capsula_generare.c:785-830) still collects only top-level
  keys ending in '_files' (and '<sectio>_compress'). Usage text not
  re-read.
suggest: keep
