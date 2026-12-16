<!-- issue 00014 | source: tabularium 01KXJ2TZ5MYXKKSEVZWX4F06DG | written 2026-12-15 -->
# Saltuarius v0.1: coloured preview, then jump-to-type

slug: saltuarius-v0-1-backlog
tabularium id: 01KXJ2TZ5MYXKKSEVZWX4F06DG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: saltuarius, tessera, messis-2026-07
within: saltuarius - TUI IDE
blocked by: Silva typedef-USES export (parcatum, parked); Silva
  question QB-QD (clausum, closed; link released)

## Description
For saltuarius [the terminal IDE]: a coloured preview first, then
type-jump [jump to a type's definition] (which needs silva [the code
index] to export typedef-USES). A named backlog for after the
daily-driver v0 bar.

## Notes
(none)

## Original (Latin)
Saltuarius v0.1

Praevisus colorati primum, deinde type-jump (typedef-USES
exportationem silvae postulat). Backlog nominatum post barram
daily-driver v0.

## Audit (2026-12-15)
verdict: still valid
evidence: saltuarius/phase-log.md:1149-1153 still lists the v0.1
  backlog: coloured previews (first candidate, "waits for an itch"),
  ctrl-o jump history, f-motion, dotfile toggle, incremental prefix
  type-jump, tab-stop expansion. The preview pane in
  saltuarius/fontes/saltuarius_columnae.c uses fixed colours only;
  syntax colouring exists in the file view (saltuarius_liber.c:127-143,
  est_colorata) but not in the preview. No silva typedef-USES export
  found; that blocker is still parked.
suggest: keep
