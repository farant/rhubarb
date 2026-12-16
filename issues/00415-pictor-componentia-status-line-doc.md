<!-- issue 00415 | source: tabularium 01M5AJNKT1QZNW2FK24AQTV8AQ | written 2026-12-15 -->
# pictor_componentia: one medium finding (library audit of 2026-10-18)

slug: pictor-componentia-status-line-doc
tabularium id: 01M5AJNKT1QZNW2FK24AQTV8AQ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, pictor_componentia, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
pictor_componentia holds the drawing application's UI components.

MEDIUM (1):
- The header says the status line has three squares (instrumentum
  [tool], color_primus [first colour], color_secundus [second colour])
  and then the tool name. The code adds five squares (plus exemplar
  [pattern] and magnitudo [size]), a ROOT-level quadratum.stra[...]
  (cut off in the original). (include/pictor_componentia.h:2-5;
  lib/pictor_componentia.c:678-718, 720-790)

Probes [sondae]: build/sonda/pictor_componentia_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: pictor_componentia: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- Header says the status line has three squares (instrumentum, color_primus, color_secundus) and then the tool name. The code adds five squares (plus exemplar and magnitudo), a ROOT-level quadratum.stra (include/pictor_componentia.h:2-5; lib/pictor_componentia.c:678-718, 720-790)

Sondae: build/sonda/pictor_componentia_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/pictor_componentia.h:1-6 still describes a status
  line of III [3] cells (instrumentum, color_primus, color_secundus);
  lib/pictor_componentia.c now names seven quadratum.* nodes
  (instrumentum, color_primus, color_secundus, exemplar, magnitudo,
  strata, elenchus), so the gap has grown. Not run.
suggest: keep
