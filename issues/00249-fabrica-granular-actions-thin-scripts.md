<!-- issue 00249 | source: tabularium 01M3WHNQQG6VS8H2CYCBGV2H6Q | written 2026-12-15 -->
# fabrica: beyond scripts - granular actions, thin scripts (the road after 1b)

slug: fabrica-granular-actions-thin-scripts
tabularium id: 01M3WHNQQG6VS8H2CYCBGV2H6Q
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-01   last event: 2026-10-01
tags: fabrica, visio, slice-2, slice-4, crusta
within: "Fabrica: the annotation should DECLARE the artifact + recipe,
  not the output path (silent staleness measured twice)" (01KZYN4VPZ,
  parked work, parcatum = parked)
blocked by / blocks / follows / relates to:
  - gave birth to: "Kinds of programs (capabilities) + the thread's
    book of reads: dynamic dependencies measured, lint enforces the
    channel statically" (01M3XNM1HN, wanted, apertum = open)

## Description
Fran 2026-10-01: fabrica [the house build system] 'sits on top of the
scripts' (judge and healer above the house scripts); after today's
design (1b) it should build granular awareness of the actions and
effects that the scripts carry out. The road, in order of yield:
(1) PEEL the scripts into typed actions (rule 'one action, one kind,
one trace'; T6 briar first; canon/natura, latina_datum already done);
(2) slice 2: objects by seals (key = aedilis closure + flags) -
compilation actions per file, consumed by linking; unknowns vanish,
parallelism is safe; (3) slice 4: GENERATED declarations by queries
over manifests (combinators in C, the Canon decision), hand-written
only for generators/installers/composites; (4) remaining scripts made
visible: static reading through crusta [the bash parser] (commands,
redirections, -o; nested producers before the run), a step protocol
(FABRICA_GRADUS), tracing with fs_usage/dtrace as an oracle of reads.
Goal: thin scripts (to be run by hand), the step executor runs per
process. Risk: the judge's speed with thousands of actions - fast path
by stat, the seal confirms.

## Notes
(none)

## Original (Latin)
titulus: fabrica: ultra scripta - actiones granulares, scripta tenuia (via post 1b)

corpus: Franus 2026-10-01: fabrica 'super scripta sedet' (iudex et sanator supra scripta domus); post designum hodiernum (1b) conscientiam granularem actionum et effectuum quae scripta exsequuntur aedificet. Via, ordine fructus: (1) scripta in actiones typatas DECORTICARE (regula 'actio una, genus unum, vestigium unum'; T6 briar primus; canon/natura, latina_datum iam facta); (2) slice 2: obiecta per sigilla (clavis = clausura aedilis + vexilla) - actiones compilationis per plagulam, nexus consumunt; ignota evanescunt, parallelismus tutus; (3) slice 4: declarationes GENERATAE per quaestiones super manifesta (combinatores in C, decretum Canonis), manu scriptae solum generatores/installatores/composita; (4) scripta remanentia visibilia: lectio statica per crustam (mandata, redirectiones, -o; productores nidificati ante cursum), protocollum graduum (FABRICA_GRADUS), vestigatio fs_usage/dtrace ut oraculum lectionum. Finis: scripta tenuia (manu currenda), executor gradus per processus currit. Periculum: celeritas iudicis cum milibus actionum - via celer per stat, sigillum confirmat.

## Audit (2026-12-15)
verdict: partly done
evidence: aedificatio.stml and silva/aedificatio.stml declare typed actions (genus="generator", memorabilis="verum"); the book of reads FABRICA_LECTIONES is in use (tools/fabrica_fumus.sh, tools/reusus_retro.sh); directory listing goes through iter_directoria (commit 4c8b93793). The road as a whole was not checked step by step.
suggest: keep as a vision, or rewrite listing which steps are done
