<!-- issue 00393 | source: tabularium 01M5AJGKKS0KJ2Q52XQHJ781B4 | written 2026-12-15 -->
# eventus_stml: two medium findings (library audit of 2026-10-18)

slug: eventus-stml-audit-findings
tabularium id: 01M5AJGKKS0KJ2Q52XQHJ781B4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, eventus_stml, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (2):
- A mouse or pen event with pressio [pressure] exactly 0 (valid per
  eventus.h: '0..M; IGNOTA = -1', that is 0 to 1000, unknown = -1) is
  not written by eventus_scribere_stml, and eventus_legere_stml reads
  the missing attribute back as EVENTUS_PRESSIO. (lib/eventus_stml.c:260)
- The header's 'Forma' [format] example shows key events with typus=
  and wheel events with float delta_x/delta_y, and it says 'typus
  scribitur ut numerus' ('typus is written as a number'). The writer
  actually emits producta= and integer dx/dy. (include/eventus_stml.h:7)

Probes [sondae]: build/sonda/eventus_stml_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: eventus_stml: 2 media (audit 2026-10-18)

corpus: MEDIA (2):
- A mouse/pen event with pressio exactly 0 (valid per eventus.h: '0..M; IGNOTA = -1') is not written by eventus_scribere_stml, and eventus_legere_stml reads the missing attribute back as EVENTUS_PRESSIO (lib/eventus_stml.c:260)
- The header's 'Forma' example shows key events with typus= and wheel events with float delta_x/delta_y, and it says 'typus scribitur ut numerus'. The writer actually emits producta= and integer dx/dy.  (include/eventus_stml.h:7)

Sondae: build/sonda/eventus_stml_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/eventus_stml.c since 2026-10-19.
  lib/eventus_stml.c:260-261 writes pressio only when it is neither
  IGNOTA nor ZEPHYRUM [zero]; include/eventus_stml.h:8-14 still shows
  typus="112", float delta_x/delta_y and "typus scribitur ut numerus",
  while the writer emits "producta" (:286) and "dx" (:312). Not run.
suggest: keep
