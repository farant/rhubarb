<!-- issue 00268 | source: tabularium 01M49GYD75A9VM4Y7JZCEV8V9E | written 2026-12-15 -->
# effectus: shrink the key for reads of files that the run itself wrote BEFORE (Q5, slice 3)

slug: effectus-key-skip-self-written-reads
tabularium id: 01M49GYD75A9VM4Y7JZCEV8V9E
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: flow analysis (region)
blocked by / blocks / follows / relates to: (none)

## Description
Slice 3 applied ordering only to values (Q5 (a)). A read of a file
that the same run certainly writes earlier (tomllib_aurum.sh: writes
aurum.txt, then counts it) should not enter the key [the cache key] -
but that needs a NECESSITY analysis (must, not may) and an oracle test
(ante_scripta [written-before] in build/effectus/ante_scripta.tsv,
still empty in toml). The toml key today is 32 lines; the bytes of
aurum.txt since T2 = sound, a little more than needed. Fran's earlier
decision: decree ...DESGA (flow-insensitive facts never shrink the
key).

## Notes
(none)

## Original (Latin)
titulus: effectus: clavis minuenda pro lectionibus fasciculorum quos cursus ipse ANTE scripsit (Q5 slice 3)

corpus: Slice 3 ordinem solum ad valores adhibuit (Q5 (a)). Lectio fasciculi quem idem cursus prius certe scribit (tomllib_aurum.sh: aurum.txt scribit, deinde numerat) clavem non intrare debet - sed id analysin NECESSITATIS (must, non may) poscit et probationem oraculi (ante_scripta in build/effectus/ante_scripta.tsv, in toml adhuc vacuum). Clavis toml hodie XXXII lineae; octeti aurum.txt ex T2 = solidum, paulo plus quam opus. Decisio Frani prius: decretum ...DESGA (facta fluxus-insensitiva clavem numquam minuunt).

## Audit (2026-12-15)
verdict: cannot tell
evidence: ante_scripta is now referenced in crusta/fontes/crusta_effectus.c, crusta/instrumenta/effectus.c and crusta/effectus_oraculum.sh, but they were not read to see whether reads are removed from the key.
suggest: keep
