<!-- issue 00461 | source: tabularium 01M5B81737BFGQ0V6KHB7ENE9X | written 2026-12-15 -->
# One capability vocabulary for aedilis facilities and credo signa

slug: one-capability-vocabulary-aedilis-credo
tabularium id: 01M5B81737BFGQ0V6KHB7ENE9X
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-20
tags: conventiones, credo, aedilis, facultas, signa
within: Conventions as declared data: credo, code generation,
  libraries vs applications, type prefixes, implicit manifest, medicus
  (wanted, open)

## Description

One vocabulary of capabilities: the aedilis [the single-file build
tool] facultas [facility] (per file: fenestra [window], rete
[network], repositorium [repository]) and the credo signa [section
tags] (per section: lentus [slow], rete, fenestra, repositorium [+
gravis]) are declared in two separate C lists - they should be declared
once as data, and both should read it.

Census 2026-10-19 (credo III decision on signa): lib/aedilis.c
('facultas ignota (fenestra | rete | repositorium)' [unknown facility])
and lib/credo.c _credo_signa_nota[] (lentus rete fenestra
repositorium) carry the same vocabulary for two scopes (a whole file
vs one section) but in two hand-kept lists - a new word in one without
the other = silent disagreement. Proposal: the vocabulary once as data
(e.g. a section in unitates.stml or a generated shared header), read
by aedilis and credo; the scope (file/section) is an attribute of the
word. Not urgent; to be watched when 'gravis' is added (the memory
arc).

## Notes

- 2026-10-20: credo memoria T4: "gravis" joins the CLOSED signa
  vocabulary in lib/credo.c (_credo_signa_nota: lentus rete fenestra
  repositorium gravis). It means "memory ceiling
  CREDO_MEMORIA_GRAVIS_MB instead of the ordinary one";
  CREDO_SIGNA_OMITTE=gravis skips those sections. It's not a fabrica
  [build system] facultas, so nothing to mirror there today. When the
  shared vocabulary is built, it's the first word that isn't a facility
  or a speed.

## Original (Latin)

titulus: vocabularium facultatum unum: aedilis facultas (per plagulam: fenestra rete repositorium) et credo signa (per sectionem: lentus rete fenestra repositorium [+ gravis]) duobus indicibus C separatis declarantur - semel ut data declarandum, ambo legunt

corpus: Census 2026-10-19 (decisio credo III de signis): lib/aedilis.c 'facultas ignota (fenestra | rete | repositorium)' et lib/credo.c _credo_signa_nota[] (lentus rete fenestra repositorium) idem vocabularium duobus scopis ferunt (plagula tota vs sectio una) sed duobus indicibus manu servatis - verbum novum in uno sine altero = discordia tacita. Propositum: vocabularium semel ut data (e.g. sectio in unitates.stml aut caput commune generatum), aedilis et credo id legunt; scopus (plagula/sectio) attributum verbi. Non urget; cum 'gravis' additur (arcus memoriae) observandum.

## Audit (2026-12-15)
verdict: still valid
evidence: two hand-kept lists remain: lib/aedilis.c:1334-1341 checks
  'fenestra' | 'rete' | 'repositorium' literally ('facultas ignota');
  lib/credo.c:2864-2866 _credo_signa_nota[] = lentus, rete, fenestra,
  repositorium, gravis. No shared declaration found.
suggest: keep
