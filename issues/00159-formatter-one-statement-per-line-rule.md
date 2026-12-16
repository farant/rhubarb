<!-- issue 00159 | source: tabularium 01M1N8CFB206K9PYWN64R7EZYA | written 2026-12-15 -->
# formator: a 'statement on its own line' rule (one statement per line, the single-parameter family)

slug: formatter-one-statement-per-line-rule
tabularium id: 01M1N8CFB206K9PYWN64R7EZYA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-04   last event: 2026-09-04
tags: formator, pythonica, forma, md
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

The formator [the house C formatter] ACCEPTS statements joined on one
line ('a(); redde b();', '{ redde FALSUM; }', '} m_ad = ...;', three
declarations after a brace) — no rule sees them — and breaks the long
joined line by columns (after `redde f(p,` at column 85).

15 sites in md/fontes/md_arbor.c and 5 in probatio_md_inlinea.c were
mangled this way (A8c, B3) by pythonica's tolerant anchors together
with a new plan; the formatting rule in Editio.replace (8c740e73)
closed the cause, but a formatter rule would itself have repaired the
plain text and named the sites already mangled.

Proposal: rule 'sententia-in-linea-sua' [statement-on-its-own-line],
FIX — after a statement's ';' (not inside 'per (...)' [a for
header]), after '{' and before '}' of blocks, after a declaration: a
new line; indentation by the existing rules. Test: the 20 sites from
fd2aa566^ (md_arbor.c) as fixtures.

## Notes

(none)

## Original (Latin)

titulus: formator: regula 'sententia in linea sua' (una sententia per lineam, familia parametra-singula)

corpus: Formator sententias in linea una iunctas ('a(); redde b();', '{ redde FALSUM; }', '} m_ad = ...;', declarationes tres post uncum) ACCIPIT — nulla regula eas videt — et lineam longam iunctam per columnas frangit (post); redde f(p, in columna LXXXV). XV sedes in md/fontes/md_arbor.c et V in probatio_md_inlinea.c ita contortae (A8c, B3) per ancoras tolerantes pythonicae cum novo plano; lex formae in Editio.replace (8c740e73) causam clausit, sed regula formatoris textum planum ipsa reparasset et sedes iam contortas nominasset. Propositum: R 'sententia-in-linea-sua' FIX — post ';' sententiae (non intra 'per (...)'), post '{' et ante '}' blocorum, post declarationem: linea nova; indentatio per regulas exsistentes. Probatio: sedes XX ex fd2aa566^ (md_arbor.c) ut fixturae.

## Audit (2026-12-15)
verdict: still valid
evidence: no rule named 'sententia-in-linea-sua' in
  silva/instrumenta/silva_formator.c (only brace-on-own-line messages
  at 1164 and 1192). The docstring of Editio in pythonica/silva.py
  (~line 518) still says the formatter "accepted [it] without the rule
  'sententia in linea sua'".
suggest: keep
