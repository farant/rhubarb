<!-- issue 00283 | source: tabularium 01M4EN9MZQNY09RQKMVRR43654 | written 2026-12-15 -->
# Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus

slug: conventions-as-declared-data-vision
tabularium id: 01M4EN9MZQNY09RQKMVRR43654
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: visio, conventiones, generatio, credo, medicus, applicationes
within: C89 development stack (area)
blocked by / blocks / follows / relates to:
- born from this (natum-de): credo: named sections + a verdicts file (machine) + guaranteed cleanup + fatal assertions - headers to Fran before code (apertum, open)
- born from this: Tools around credo: sanitizer gate (ASan/UBSan), parser fuzzing, mutation through silva, 'one path only' coverage (apertum, open)
- born from this: Code generation: the 'authored or reproducible' invariant, generator contract, three forms, GENERATUM edit guard (apertum, open)
- born from this: resident fabrica: tree watcher (apertum, open)
- born from this: Libraries vs applications: different shapes; flat apps/APP/SECTIO/ with kind prefixes 'genus__nomen' and an STML kind registry (apertum, open)
- born from this: Implicit manifest: kind rules expanded into explicit fabrica actions + 'bin/fabrica cur VIA' (apertum, open)
- born from this: medicus: health status of the whole repository (apertum, open)
- related (cognatum): Programming model: actors in pure steps + effects through servants + 'run tree' (runtime AST) - exploratory library (apertum, open)
- related: Fabrica as a tool: evidence model, primitives from the code, a vocabulary of steps, plug-in chassis, layered volumes (apertum, open)
- related: note "Vision: rhubarb as a framework (Rails-shaped, no IoC)" (a note; no status)
- within this (intra, side b): repository analytics: every run of every script/job in one table (how often, how long, when last, commit) - a chassis for all scripts, lint at the end (apertum, open)
- within this (intra, side b): one vocabulary of capabilities: aedilis facultas (per file: fenestra rete repositorium) and credo signa (per section: lentus rete fenestra repositorium [+ gravis]) are declared by two separate C lists - should be declared once as data, both read it (apertum, open)
- other fields: natura = visio (vision)

## Description
Fran's conversation of 2026-10-08 (while secunda/tertia/quarta were
merging into main), after fabrica housekeeping H1-H4b. The common
thread: CONVENTIONS AS DECLARED DATA THAT TOOLS BOTH USE AND ENFORCE.
Layers: a kind registry (what files are) -> fabrica expands conventions
into explicit actions -> credo [the house test framework] verdicts name
what passed -> generator rules separate the authored from the derived
-> medicus [doctor] checks that everything is still true and says what
to do.

FRAN'S WORDS (vision): (1) credo: "named sections and machine output
make a lot of sense ... clarity of the test organization, what
failed/passed, etc in a reliable machine readable format because
originally i think it was kind of designed as human readable". (2)
generation: three forms - generated files, generated regions in
hand-written ones, and "generated files with handwritten regions"; "i
am totally fine with keeping generated and hand-written separate,
especially if we have good conventions for differentiating, organizing
and using the generated code (and i think comitting it is smart too, we
definitely want to have artifacts that can compile in the repo without
the build step as stable entry points)"; Go templ as the model; reason:
state machines (…71YH A7.3) so that vertical slices are written
comfortably and generation does the mechanical part. (3) "important
here to have a clear dividing line between libraries and applications
because they are different things and have different shapes". (4) flat
directories + vertical slices; PREFIXES instead of folders (css__
template__ schema__): in an alphabetical listing the kinds group
together, a contract tools can read. (5) "definitions by convention ...
certain kinds of files automatically get a generation step applied to
them without explicitly configuring in a manifest ... a light implicit
manifest structure" (to be documented for agents). (6) "a system that
is actively linting all the conventions ... proactively let you know,
kind of give you a doctor status of the whole repo".

Claude's answers are distributed into the children (wanteds).
Antecedents: framework note 01KZ4VWDDW (Rails shapes; REGENERABLE
scaffolds with hand-written islands by AST merge - August's view, now
separation is preferred), decision 01M3MCQXH1 (C is always present; a
DSL where the gain is real). A live example: quarta norma-spec-2
(cd963098) - .norma STML -> GENERATED C, 'extern' gignentes
[generators] that the linker checks = generation gap.

## Notes
(none)

## Original (Latin)
titulus: Conventiones ut data declarata: credo, generatio codicis, bibliothecae vs applicationes, praefixa generum, manifestum implicitum, medicus

corpus: Colloquium Frani 2026-10-08 (dum secunda/tertia/quarta main fundunt), post fabrica housekeeping H1-H4b. Filum commune: CONVENTIONES UT DATA DECLARATA QUAE INSTRUMENTA ET UTUNTUR ET COGUNT. Strata: registrum generum (quid plagulae sint) -> fabrica conventiones in actiones explicitas expandit -> verdicta credo nominant quid transierit -> regulae generatorum auctorem et derivatum separant -> medicus probat omnia adhuc vera esse et dicit quid faciendum.

VERBA FRANI (visio): (1) credo: "named sections and machine output make a lot of sense ... clarity of the test organization, what failed/passed, etc in a reliable machine readable format because originally i think it was kind of designed as human readable". (2) generatio: tres formae - plagulae generatae, regiones generatae in manu scriptis, et "generated files with handwritten regions"; "i am totally fine with keeping generated and hand-written separate, especially if we have good conventions for differentiating, organizing and using the generated code (and i think comitting it is smart too, we definitely want to have artifacts that can compile in the repo without the build step as stable entry points)"; Go templ ut exemplar; causa: machinae statuum (…71YH A7.3) ut sectiones verticales commode scribantur et generatio mechanica faciat. (3) "important here to have a clear dividing line between libraries and applications because they are different things and have different shapes". (4) directoria plana + sectiones verticales; PRAEFIXA loco plicarum (css__ template__ schema__): in indice alphabetico genera congregantur, contractus quem instrumenta legere possunt. (5) "definitions by convention ... certain kinds of files automatically get a generation step applied to them without explicitly configuring in a manifest ... a light implicit manifest structure" (agentibus documentandum). (6) "a system that is actively linting all the conventions ... proactively let you know, kind of give you a doctor status of the whole repo".

Responsa Claudii in filiis (desiderata) distributa. Antecedentia: nota compages 01KZ4VWDDW (Rails-figurae; scaffolda REGENERABILIA cum insulis manu scriptis per fusionem AST - mens Augusti, nunc praelata separatio), decretum 01M3MCQXH1 (C semper adest; DSL ubi lucrum reale). Exemplum vivum: quarta norma-spec-2 (cd963098) - .norma STML -> C GENERATUM, gignentes 'extern' quos linker probat = generation gap.

## Audit (2026-12-15)
verdict: still valid
evidence: Umbrella vision; its children are mostly open. Partial
  progress seen: unitates.stml + project-specs/unitates-codicis-
  spec.md (kind/unit registry), .claude/hooks/generata-custos.sh (edit
  guard), credo sections and verdicts.
suggest: keep
