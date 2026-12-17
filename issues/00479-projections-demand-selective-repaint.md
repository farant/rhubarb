<!-- issue 00479 | source: tabularium 01M5FJCZ1TRV0JAMSG485RB9Z5 | written 2026-12-15 -->
# proiectiones D4c: demand-driven selective repaint - parked

slug: projections-demand-selective-repaint
tabularium id: 01M5FJCZ1TRV0JAMSG485RB9Z5
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: (none)
links: none

## Description

proiectiones [projections] D4c: postulatio (demand) and selective
repaint - parked.

Spec project-specs/proiectiones.md §VI.1/§VI.3 (amended at D4c,
2026-10-21, secunda [the second worktree]). NOT built. Reasons,
measured: (1) vicus repaints whole frames (vicus_pulsare keeps one
pingendum [to-be-painted flag]), never one pane; (2) every write inside
vicus arrives with an input event that already repaints; (3) writes
from OTHER processes never reach an open agenda document - it folds its
acts once at agenda_aperire (agenda_reficere = redo), so a demand hit
would recompute the dies [day] view model from stale state.
PREREQUISITE: documents that follow the journal (historia catch-up of
external acts by seq). Then: per-pane demand hook (route -> addresses),
host system in vicus_pulsare catches up the shared registry once per
pulse and repaints iff a visible demand went stale. Also parked:
in-memory volume change counter - measured month paint:
prepare-per-read 0.14 ms, kept statement (volumen_seq_ultimum, built)
0.07 ms, no check at all 0.03 ms -> counter would save 0.04 ms/paint.

## Notes

(none)

## Original (Latin)

titulus: proiectiones D4c: postulatio (demand) et repictura selectiva - parcum

corpus: Spec project-specs/proiectiones.md §VI.1/§VI.3 (amended at D4c, 2026-10-21, secunda). NOT built. Reasons, measured: (1) vicus repaints whole frames (vicus_pulsare keeps one pingendum), never one pane; (2) every write inside vicus arrives with an input event that already repaints; (3) writes from OTHER processes never reach an open agenda document - it folds its acts once at agenda_aperire (agenda_reficere = redo), so a demand hit would recompute the dies view model from stale state. PREREQUISITE: documents that follow the journal (historia catch-up of external acts by seq). Then: per-pane demand hook (route -> addresses), host system in vicus_pulsare catches up the shared registry once per pulse and repaints iff a visible demand went stale. Also parked: in-memory volume change counter - measured month paint: prepare-per-read 0.14 ms, kept statement (volumen_seq_ultimum, built) 0.07 ms, no check at all 0.03 ms -> counter would save 0.04 ms/paint.

## Audit (2026-12-15)
verdict: still valid
evidence: project-specs/proiectiones.md:275-285 (amended at D4c,
  last changed 2026-10-21) still lists 1 and 3 (demand) as not built,
  parked. vicus still repaints on a single flag (lib/vicus.c:3404-3422,
  *pingendum). include/agenda.h:150 still has agenda_reficere; no
  journal catch-up function found there (the prerequisite).
suggest: keep
