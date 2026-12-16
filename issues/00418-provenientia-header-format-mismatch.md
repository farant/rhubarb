<!-- issue 00418 | source: tabularium 01M5AJQVHYDKSQVZ9QK9CE8YYC | written 2026-12-15 -->
# provenientia: one medium finding (library audit of 2026-10-18)

slug: provenientia-header-format-mismatch
tabularium id: 01M5AJQVHYDKSQVZ9QK9CE8YYC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, provenientia, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
provenientia is the build-provenance record (which inputs and which
commit a binary was built from).

MEDIUM (1):
- The header documents ProvenientiaRelatio.ingressus [inputs digest] as
  'LXIV hex' [64 hex digits] and commissum [commit] as 'HASH aut "HASH
  SORDIDUM"' ['HASH or "HASH DIRTY"'], but
  tools/provenientia_scribere.sh, the producer the header itself names,
  writes the liter[al 'ignotum' (unknown)] (cut off in the original).
  (tools/provenientia_scribere.sh: `elif [
  "${PROVENIENTIA_TOLERANS:-0}" = 1 ] || [ ! -x bin/fabrica ]; then
  H="ignotum" ... C="$(git rev-parse --short=8 HEAD 2>/dev/null || echo
  ignotum)"`)

Probes [sondae]: build/sonda/provenientia_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: provenientia: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- The header documents ProvenientiaRelatio.ingressus as 'LXIV hex' and commissum as 'HASH aut "HASH SORDIDUM"', but tools/provenientia_scribere.sh, the producer the header itself names, writes the liter (tools/provenientia_scribere.sh: elif [ "${PROVENIENTIA_TOLERANS:-0}" = 1 ] || [ ! -x bin/fabrica ]; then H="ignotum" ... C="$(git rev-parse --short=8 HEAD 2>/dev/null || echo ignotum)")

Sondae: build/sonda/provenientia_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/provenientia.h:27-28 still say "LXIV hex" and
  "HASH aut \"HASH SORDIDUM\""; tools/provenientia_scribere.sh:40 still
  sets H="ignotum". Not run.
suggest: keep
