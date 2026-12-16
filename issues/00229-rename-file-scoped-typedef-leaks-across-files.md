<!-- issue 00229 | source: tabularium 01M3DEYGVBVYK4WVNKAZ3SFJ3T | written 2026-12-15 -->
# renominare -via: a typedef defined in a .c file is also renamed in same-named typedefs of other files (even the committed amalgam)

slug: rename-file-scoped-typedef-leaks-across-files
tabularium id: 01M3DEYGVBVYK4WVNKAZ3SFJ3T
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-25   last event: 2026-10-30
tags: renominare, vitium, silva-migratio
within: none
anchored to: silva/renominare.sh
blocked by / blocks / follows / relates to: none

## Description
[renominare = the rename tool; -via = restrict to a file path.]

Found 2026-09-25 (silva-migratio T13b): ./silva/renominare.sh
ArborComparator ComparatorParsurarum -via
silva/fontes/silva_arbor_aequalitas.c -scribere ALSO renamed a typedef
of the same name but distinct in
materia/fontes/materia_arbor_aequalitas.c (12 lines) and
silva/amalgama/silva.c (16) - a typedef defined in a .c file has FILE
scope; the namesake in another file is a different type. A static
variable (HEX_CIFRAE the same day) was correctly scoped; types are not.
Two hits: (1) -via treats a type as global; (2) the GENERATED amalgam
is among the scopes written (the residual report should only name it,
as it did for HEX_CIFRAE). Reverted through git; renaming done by hand.

## Notes
- 2026-10-30: ICTUS [hit]: 2026-10-30 sixth session (xml_arbor P16):
  'renominare.sh Gradus GradusArboris -via xml/fontes/xml_arbor.c' ->
  133 splices in 8 files (crusta_arbor.c 88, codex.c 7,
  xml_oraculum/xml_documentum 6+6 - here a typedef INSIDE A FUNCTION -,
  probatio_organum_profundum 4, communio_cliens 1). Workaround: word
  substitution in the single file.

## Original (Latin)
titulus: renominare -via: typedef in plagula .c definitum per homonyma aliarum plagularum renominatur (etiam amalgama commissum)

corpus: Inventum 2026-09-25 (silva-migratio T13b): ./silva/renominare.sh ArborComparator ComparatorParsurarum -via silva/fontes/silva_arbor_aequalitas.c -scribere renominavit ETIAM typedef homonymum sed distinctum in materia/fontes/materia_arbor_aequalitas.c (XII lineae) et silva/amalgama/silva.c (XVI) - typedef in .c definitum scopum PLAGULAE habet, homonymum alterius plagulae typus alius est. Variabilis statica (HEX_CIFRAE eodem die) recte scopata est; typi non. Duo ictus: (1) -via typum ut globalem tractat; (2) amalgama GENERATUM inter scopos scribendos est (relatio residualis id solum nominare debet, ut pro HEX_CIFRAE fecit). Revocatum per git; renominatio manu facta.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/instrumenta/principalia/renominare.c:3049-3053 only
  marks the entity as file-scoped static when -via is given, with no
  sign of a typedef-specific scope check; its worklog
  (renominare.worklog.md:66-68, 'Open doors') still lists 'amalgams get
  spliced rather than named-for-regen'. No fix commit found; the
  2026-10-30 note shows a recurrence. Not run.
suggest: keep
