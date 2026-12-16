<!-- issue 00228 | source: tabularium 01M3D25TYWRYG085XTQG63GNNR | written 2026-12-15 -->
# materia annotations: a decoration per comment kind, and CSS in the diagnostica tool

slug: materia-annotation-decoration-per-comment-kind
tabularium id: 01M3D25TYWRYG085XTQG63GNNR
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-25   last event: 2026-09-25
tags: materia, annotationes, excusatio, css
within: c89 parser (region); formerly within "Phasis V: silva in
  materiam migrare" [Phase V: migrate silva into materia] (parked work,
  clausum = closed; that link is solutum = dissolved)
blocked by / blocks / follows / relates to: none

## Description
After silva-migratio T11 (4582f385), materia_annotationem_legere [read
an annotation] accepts one MateriaDecoratio [comment decoration] per
call, and the tree collector
(materia_annotationes_decoratione_colligere) ONE per tree. A language
with both block AND line comments (C89, JS, CSS in some dialects) needs
a decoration per comment KIND - silva today chooses it per kind itself.
Fran (2026-09-25): materia's comment logic should become stronger and
more flexible, not tied to the crusta [shell/frontend] - 'down the
line'. Two steps: (1) decoration per kind (a table kind -> decoration,
perhaps in the registry declaration, as the excusatio [excuse /
suppression] spec EX5 first wanted); (2) put CSS into tools/diagnostica.c
with a block decoration - a 'tolera' [tolerate] in a CSS comment does
not excuse today (prefix NIHIL [null]), and with a prefix alone the
cause would become false ('(>' swallows the closing '*/';
probatio_materia_annotationes XII). Signal to pull it: a second client
asking for annotations, or someone wanting CSS tolera.

## Notes
(none)

## Original (Latin)
titulus: materia annotationes: decorationes per genus commentarii + css in instrumento diagnostica

corpus: Post silva-migratio T11 (4582f385) materia_annotationem_legere unam MateriaDecoratio per vocationem accipit, et collector arboris (materia_annotationes_decoratione_colligere) UNAM per arborem. Lingua cum commentariis bloci ET linearibus (C89, JS, CSS in quibusdam dialectis) decorationem per GENUS commentarii poscit - silva hodie eam ipsa per genus eligit. Fran (2026-09-25): logica commentariorum materiae fortior et flexibilior fiat, non ad crustam ligata - 'down the line'. Duo gradus: (1) decoratio per genus (tabula genus -> decoratio, fortasse in declaratione registri ut spec excusatio EX5 primum volebat); (2) css in tools/diagnostica.c cum decoratione bloci inserere - tolera in commentario css hodie non excusat (praefixum NIHIL), et praefixo solo causa mendax fieret ('(>' clausuram '*/' devorat; probatio_materia_annotationes XII). Signum: cliens secundus annotationes petens, aut css tolera volens.

## Audit (2026-12-15)
verdict: still valid
evidence: materia/fontes/materia_annotationes.c:83-88
  materia_annotationem_legere still takes one MateriaDecoratio, and
  materia_annotationes_decoratione_colligere
  (materia/fontes/materia_annotationes.h:169) one per tree; no table
  from comment kind to decoration was found. tools/diagnostica.c:23-26
  still says css and html have no face of their own. Whether CSS
  'tolera' excuses today was not run.
suggest: keep (Fran: 'down the line')
