<!-- issue 00059 | source: tabularium 01KY418C5Q18HR4660R5HQST6Z | written 2026-12-15 -->
# The examen-custos hook should honour exclusions at once; document the merge semantics of gerere mutatio

slug: examen-hook-exclusions-and-merge-doctrine
tabularium id: 01KY418C5Q18HR4660R5HQST6Z
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-07-27
tags: examen, mcp, ergonomia

## Description
Two small rough edges from the 2026-07-22 session: (1) identitates.c
was added to exclusiones.txt, but the post-edit hook [examen-custos,
the linter hook] hit the SAME dirent class ~4 times afterwards (the
hook path seems to bypass or cache the exclusions) — noise of ~10
lines per edit of a legitimately-POSIX file; the hook should re-read
the exclusions before firing. (2) gerere mutatio [the tabularium's
write verb, change operation]: the form {clavis, datum} was refused
("datum obiectum JSON requiritur" [data must be a JSON object]), the
form {datum: obiect} was accepted and MERGED (not replaced) — the
merge / replace semantics are not named in the doctrine; a doctrine
line should be added.

## Notes
- 2026-07-27: RE-INVENTORY 2026-07-27: rough edge (1) is DEAD twice
  over — the dirent class that produced the noise was cured by
  derivation (identitates.c is now judged cleanly, no pin needed), and
  the hook, rewritten in the re-pinning, reads the exclusions from
  disk on EVERY run (cut -f1 + grep -qxF, no cache). Rough edge (2) is
  ALIVE but tiny: the merge semantics of gerere mutatio ({datum:
  obiect} MERGES, does not replace) are not yet named in the
  tabularium doctrine — one doctrine line to add in tabulariumd. Tiny
  work, fits a gesta / tabularium batch.

## Original (Latin)
titulus: Uncus examen-custos exclusiones statim honoret + doctrina mutationis datum

corpus: Duo asperitates parvae sessionis 2026-07-22: (1) identitates.c in exclusiones.txt additum sed uncus post-editionis classem dirent EANDEM ~4 vicibus post pulsavit (via unci exclusiones praeterire aut cachare videtur) - strepitus ~10 linearum per editionem plagulae legitime-POSIX; uncus exclusiones ante pulsum relegere debet. (2) gerere mutatio: forma {clavis, datum} recusata ("datum obiectum JSON requiritur"), forma {datum: obiectum} accepta et FUSA (non substituta) - semantica fusionis/substitutionis in doctrina non nominata; linea doctrinae addenda.

## Audit (2026-12-15)
verdict: partly done
evidence: item (1) was already declared dead by the 2026-07-27 note
  (I did not re-check the hook). Item (2): the gerere argument is
  still described only as "pro mutatione: obiectum JSON crudum"
  (gesta/fontes/tabularium.c 13795), and I found no merge-vs-replace
  line in TABULARII_DOCTRINA (tabularium.c from 40).
suggest: rewrite — narrow to item (2), one doctrine line on merge
  semantics
