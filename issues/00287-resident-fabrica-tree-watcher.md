<!-- issue 00287 | source: tabularium 01M4ENBQ71WRX82BTV1EXSMJNC | written 2026-12-15 -->
# Resident fabrica: a tree watcher that regenerates build/ artifacts, REPORTS stale committed files (never writes them), and honours the lock and the gates' cold runs

slug: resident-fabrica-tree-watcher
tabularium id: 01M4ENBQ71WRX82BTV1EXSMJNC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: fabrica, residens, generatio, vigilia
within: fabrica - makefile replacement (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)
- follows (sequitur): credo: named sections + a verdicts file (machine) + guaranteed cleanup + fatal assertions - headers to Fran before code (apertum, open)

## Description
From the conversation of 2026-10-08 (vision …R43654; Fran: 'background
process that is watching files and live rebuilding'). FSEvents behind
the platform layer -> a change -> the affected actions through fabrica's
graph (declared inputs + read traces) -> build-only artifacts eagerly
regenerated; the judging state kept warm (iudicare [judge] ~1.6 s fixed
-> an answer from memory); optionally the affected test sections (the
credo verdicts file). LIMITS: it never writes committed files of its
own accord ('stale: run X'); it takes the lock build/fabrica/sera as the
healer [sanator] does; it pauses while a commit runs the gates; every
action goes to a log (silent = dead); optional - everything works cold
(as gesta/frigida.sh). vigilia.h = a binary staleness monitor, not a
watcher - a natural seed. To be ordered after the credo verdicts file.

## Notes
(none)

## Original (Latin)
titulus: fabrica residens: speculator arboris - artefacta build/ regenerat, commissa stala NUNTIAT (numquam scribit), seram et frigus portarum honorat

corpus: Ex colloquio 2026-10-08 (visio …R43654; Frani: 'background process that is watching files and live rebuilding'). FSEvents post stratum platformae -> mutatio -> actiones affectae per graphum fabricae (inputa declarata + vestigia lectionum) -> artefacta build-sola avide regenerata; status iudicii calidus (iudicare ~1.6 s fixum -> responsum in memoria); optione sectiones probationum affectae (plagula verdictorum credo). LIMITES: plagulas commissas numquam sponte scribit ('stalum: curre X'); sera build/fabrica/sera capitur ut sanator; cessat dum commissio portas currit; omnis actio in acta (silens = mortuus); optionalis - omnia frigide functionant (ut gesta/frigida.sh). vigilia.h = monitor staleness binarii, non speculator - semen naturale. Post plagulam verdictorum credo ordinandum.

## Audit (2026-12-15)
verdict: still valid
evidence: No FSEvents watcher in the sources (grep
  FSEvents/FSEventStream outside build/vendor finds nothing);
  tools/fabrica.c usage lists no resident mode.
suggest: keep
