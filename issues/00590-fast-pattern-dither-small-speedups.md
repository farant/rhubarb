<!-- issue 00590 | source: tabularium 01M6WQ20EE99S991TYHM25A6ZP | written 2026-12-15 -->
# exemplaria velox: small exact speed-ups that remain (~1-3% each)

slug: fast-pattern-dither-small-speedups
tabularium id: 01M6WQ20EE99S991TYHM25A6ZP
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-11-08   last event: 2026-11-08
tags: dithering, exemplaria-velox, celeritas
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

From the T7 review (lib/dithering_exemplaria_velox.worklog.md, spec
VIII 'Left'), all exact, not yet measured: the field angle only for
active pixels and when regiones_h > 0; the two structure-tensor
gradients once; _regiones_stilizare / _regiones_colligere without a
div/mod per member; _residuum without the two sqrt when proximus ==
basis; _aspergere OKLab only under the mask; the OKLab eyes only on
areas not skipped; _proximi_k sorting without branches. Tried and
dropped: dedupe within a tile, best seeded (see the worklog). For
the 3D pane a lower resolution matters more (360x451 = 76 ms).

## Notes
(none)

## Original (Latin)
titulus: exemplaria velox: celeritates exactae parvae reliquae (~1-3 % singulae)

corpus:
Ex recensione T7 (lib/dithering_exemplaria_velox.worklog.md, spec VIII 'Left'), omnes exactae, nondum mensae: angulus campi solum ad pixela activa et cum regiones_h > 0; gradientes duorum tensorum structurae semel; _regiones_stilizare / _regiones_colligere sine div/mod per membrum; _residuum sine duabus sqrt cum proximus == basis; _aspergere OKLab solum sub larva; oculi OKLab solum areis non omissis; _proximi_k ordinatio sine ramis. Probatum et omissum: dedupe intra quadrum, optimum seminatum (vide worklog). Pro latere 3D maior est resolutio minor (360x451 = 76 ms).

## Audit (2026-12-15)
verdict: cannot tell
evidence: no commit or worklog section after T7 names these seven
  speed-ups (lib/dithering_exemplaria_velox.worklog.md sections end
  with T8, the two mask steps of 2026-11-10, and digest re-pins). The
  mask work (29031fc51) clears activus/hachuratus outside a mask,
  which overlaps "field angle only for active pixels" and "OKLab only
  under the mask" on the masked (statuae) path only. Individual items
  not checked in the code.
suggest: keep; re-check each item against the masked path before
  measuring.
