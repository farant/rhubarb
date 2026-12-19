<!-- issue 00252 | source: tabularium 01M3XNM1HNEN8VD3YYPYZDQNCC | written 2026-12-15 -->
# Kinds of programs (capabilities) + a book of reads in filum: dynamic dependencies measured, lint enforces the channel statically

slug: program-kinds-capabilities-read-log-lint
tabularium id: 01M3XNM1HNEN8VD3YYPYZDQNCC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-02   last event: 2026-10-02
tags: fabrica, slice-2, filum, lint, genera-programmatum, visio
within: (none)
blocked by / blocks / follows / relates to:
  - born of: "fabrica: beyond scripts - granular actions, thin scripts
    (the road after 1b)" (01M3WHNQQG, wanted, apertum = open)
  - gave birth to: "Programming model: actors as pure steps + effects
    through servants + 'run tree' (runtime AST) - exploratory library"
    (01M3XQVDSY, wanted, apertum = open)

## Description
Born in conversation after parcum [parked item] AR15 (2026-10-02, Fran:
'more opinionated perspective of what a program is ... enforce
conventions with linting'). THREE STEPS, each useful on its own:

(1) All file IO through filum [the house file-IO library] (today 54
files call fopen directly, 21 opendir) - the silva lint enforces it, as
with macra latina.

(2) A BOOK OF READS in filum: an environment variable (e.g.
FABRICA_LECTIONES=path) -> one line per read (L), absent lookup (A,
shadowing), directory listing (D), write (S); off = nothing. Gives
fabrica exact DYNAMIC dependencies ('verifying traces', Mokhov/Mitchell/
Peyton Jones 2018) and write traces without a snapshot of the tree.
First proof (spike): aedilis in one root, the book checked against its
own manifest (oracle).

(3) KINDS/CAPABILITIES: a declaration in main (stml annotation);
capabilities read / write-scratch / write-tree / clock / environment /
network / process; kinds = bundles (generator, query, test, installer,
servant). The lint, through silva's call graph (callers/callees),
enforces the capabilities; the book of reads confirms the run; fabrica
derives declarations from the kind. Reasoning: branches not run do not
matter - a deterministic program reading the same things takes the same
branches; the true holes = a perforated channel and non-determinism,
which the lint excludes statically ('enforce the channel statically,
observe the traffic dynamically'). Cautions: small vocabulary; a named
escape (bash scripts and external programs = kind unknown, honestly).
Place in the plan: the first question of the slice 2 conversation.

## Notes
- 2026-10-02: FOURTH STEP (Fran, 2026-10-02): PURE programs - a job
  returns a plan of effects (a table in a pool: write path+bytes,
  create directory, delete/move, run a process), the runner decides:
  dry (print), diff (what would change), atomic apply (temp + rename),
  write only if changed, the trace known BEFORE the run (snapshot of
  the tree unnecessary), logs/debug. The house already converges:
  silva.Editio .applicare(), renominare.sh (plan, -scribere), sanare
  -siccum [heal -dry], FABRICA_SCRIPTURA. Limit: a step whose next
  effect depends on the result of an earlier effect (run clang, then
  read) - split into two chained jobs; the fabrica graph =
  composition. THE GREATEST DIVISION: job (function argv+environment+
  reads -> effects+exit; all actions of fabrica, aedilis, formator,
  nexus, generators, tests) vs interactive (vitrea, silex, tessera,
  residents) - which can also be composed as a loop of pure steps
  (state, event) -> (state, effects). Cautions: large outputs (streams,
  not bytes), irrevocable processes. Suggested start: one or two
  generators with a plan, then the API.
- 2026-10-02: INPUT BY PULL (Fran, 2026-10-02): effects GO OUT (an
  ordered table; the runner parallelises only on disjoint paths),
  inputs are PULLED (pull, like the judge's decision Q5, now inside
  the program). Two forms (Mokhov et al.): applicative (all pulls known
  beforehand -> parallel) and monadic (a later pull depends on the
  result of an earlier one -> waits, e.g. clang). A pull of a DERIVED
  artifact = the runner judges/builds it first (Shake 'need') - the
  clang case is not special. In C without threads: (1) between jobs -
  the fabrica graph (now); (2) within a job - RESTART (Bazel Skyframe):
  the step function returns 'I still need X,Y' or a plan; the runner
  fills the pulls in parallel (processes) and calls the function again -
  no coroutines. Impure inputs (clock, environment, network, user) are
  also pulls: capabilities forbid them statically; if allowed, the book
  records the VALUE received -> the run is repeatable deterministically
  (record-replay, cf. rr). Highest form: program = step function of
  pulls -> (more pulls | plan); fabrica fills pulls, executes plans,
  records both. Suggested: between jobs first, restart later.

## Original (Latin)
titulus: Genera programmatum (facultates) + liber lectionum filum: dependentiae dynamicae mensuratae, lint statice canalem cogit

corpus: Natum in colloquio post parcum AR15 (2026-10-02, Fran: 'more opinionated perspective of what a program is ... enforce conventions with linting'). TRES GRADUS, quisque per se utilis: (1) omnis IO plagularum per filum (hodie LIV plagulae fopen directe, XXI opendir) - lint silvae cogit ut macra latina. (2) LIBER LECTIONUM in filum: variabilis ambitus (e.g. FABRICA_LECTIONES=via) -> linea per lectionem (L), quaesitum absens (A, obumbratio), enumerationem directorii (D), scripturam (S); off = nihil. Dat fabricae dependentias DYNAMICAS exactas ('verifying traces', Mokhov/Mitchell/Peyton Jones 2018) et vestigia scripturae sine photographia arboris. Probatio prima (spike): aedilis in radice una, liber contra manifestum suum (oraculum). (3) GENERA/FACULTATES: declaratio in main (annotatio stml), facultates legere/scribere-scripturam/scribere-arborem/horologium/ambitus/rete/processus; genera = fasciculi (generator, quaestio, probatio, installator, servus). Lint per graphum vocationum silvae (vocantes/vocata) facultates cogit; liber lectionum cursum confirmat; fabrica declarationes ex genere derivat. Ratio: rami non cursi nihil refert - programma determinatum eadem legens eosdem ramos sumit; foramina vera = canalis perforatus et non-determinatio, quae lint statice excludit ('statice canalem cogere, dynamice commercium observare'). Cautiones: vocabularium parvum; effugium nominatum (scripta bash et programmata externa = genus ignotum honeste). Locus in consilio: quaestio prima colloquii slice 2.

## Audit (2026-12-15)
verdict: partly done
evidence: Step (2), the book of reads, exists as FABRICA_LECTIONES (tools/fabrica_fumus.sh:1268, 1333; tools/reusus_retro.sh:7); tools/aedilis_porta.sh:11-13 mentions "annotationes facultatis" in sources. Steps (1) and (3) not checked.
suggest: keep
