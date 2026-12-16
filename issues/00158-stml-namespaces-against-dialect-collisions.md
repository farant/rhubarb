<!-- issue 00158 | source: tabularium 01M1JNEN6NZ8RM9RZGEF7RYH2P | written 2026-12-15 -->
# STML namespaces: <md::praefatio> plus a <USING ns="md"> complement, against tag collisions between dialects

slug: stml-namespaces-against-dialect-collisions
tabularium id: 01M1JNEN6NZ8RM9RZGEF7RYH2P
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-03   last event: 2026-09-03
tags: stml, md, materia, canon, visio
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

(Collisions such as css fence / md fence, C head / table head.)

Fran's idea (interview md_arbor Q4, 2026-09-03): tags are bare now
(css, md); if tag collisions between dialects ever hurt, namespaces in
the form <md::praefatio> with a complement <USING ns="md"> (an implicit
prefix within its scope). NOT to be built now — the bare md vocabulary
is decided; per-dialect canons [canon = an STML schema] resolve the
conceptual collisions (saeptum [fence] in css = a {} block, saeptum in
md = a code block; caput [head] of an md table versus a C header).
Trigger: the first mixed document (md + css + html in one STML
document, e.g. the <PARSE lang=...> vision).

## Notes

(none)

## Original (Latin)

titulus: STML spatia nominum: <md::praefatio> + <USING ns="md"> complementum - contra collisiones tagorum inter dialectos (css saeptum / md saeptum, caput C / caput tabulae)

corpus: Idea Frani (interview md_arbor Q4, 2026-09-03): tags nudi nunc (css, md); si collisiones tagorum inter dialectos aliquando dolebunt, spatia nominum forma <md::praefatio> cum complemento <USING ns="md"> (praefixum implicitum in scopo). NON aedificandum nunc - md vocabularium nudum decretum; canones per dialectum collisiones conceptuales solvunt (saeptum css = blocus {}, saeptum md = blocus codicis; caput tabulae md contra caput C). Trahendum cum primo documento mixto (md + css + html in uno documento STML, e.g. <PARSE lang=...> visio).

## Audit (2026-12-15)
verdict: still valid
evidence: no 'USING ns' or 'md::' in lib/, include/ or
  docs/stml-reference.md (grep). It is a deliberately deferred idea
  with a named trigger (the first mixed document).
suggest: keep
