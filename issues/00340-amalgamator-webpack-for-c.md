<!-- issue 00340 | source: tabularium 01M510B2TT5X7G0VKBZ6FP8FD5 | written 2026-12-15 -->
# The amalgamator as "webpack for C": a module graph plus transformations (tree shaking, making internals static, prefixes, expanded Latin)

slug: amalgamator-webpack-for-c
tabularium id: 01M510B2TT5X7G0VKBZ6FP8FD5
kind: wanted (nature: vision)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16 (linked notes later)
tags: amalgama, silva, fabrica, unitates-codicis, visio
within: (none)
blocked by / blocks / follows / relates to:
  - answered by note: "webpack for C: first measurement, half - -flto=thin
    percursus -15.4%"
  - answered by note: "webpack for C: first measurement, whole - unity
    build via the compiler 290.3 G (-13.9%), LTO 285.2 G"
  - answered by note: "webpack for C: percursus now from a single file
    (7a403c39a) - instrumentum_unitas + gate unitas-percursus"

## Description
Fran 2026-10-15 (worktree quinta, after the question of unity build vs
amalgamation): extend the amalgamator [the tool that concatenates
sources into one file] to tree shaking and code transformations -
"webpack for C" with modules of transformations.

Parts already at home:
- the graph (aedilis's closure; nexus's call graph);
- a faithful byte-for-byte parser (silva: transformation over the
  tree, an emission that looks like ours);
- the module manifest (unitates codicis [code units]: which files make
  a library, the public header; anchored queries = the declared public
  surface = the roots of tree shaking besides main).

Natural transformations:
- reachability from the roots (tree shaking);
- making internals static (an optimisation gain for amalgamations, cf.
  SQLITE_PRIVATE);
- symbol prefixes against 'interior' collisions (_valor, _causa);
- Latin expansion for a vanilla amalgamation (silva's macro origins);
- the formatting as a generation step (Fran: the formatted amalgamation
  is a generation step, not the commit formatter's job).

Caution (Claude): a transformation is a pure tree->tree function
declared as a build action (the generated-files gate judges it); a
fixed, declared bundle (steps as data, like <aedificatio>), NOT a
plugin ecosystem with shared state and configuration that becomes a
program (webpack's fault).

A possible first measurement: silva's parsing test built from separate
objects vs from amalgama/silva.c at -O2, and how much -flto recovers.

## Notes
(none)

## Original (Latin)
titulus: amalgamator ut "webpack pro C": graphus modulorum +
transformationes (tree shaking, static-atio, praefixa, latina expansa)

corpus: Fran 2026-10-15 (quinta, post quaestionem unity build vs
amalgama): amalgamatorem extendere ad tree shaking et transformationes
codicis - "webpack for C" cum modulis transformationum. Partes iam
domi: graphus (clausura aedilis, graphus vocationum nexus), parser
fidelis byte-pro-byte (silva: transformatio super arborem, emissio
quae nostra videtur), manifestum modulorum (unitates codicis: quae
plagulae bibliothecam faciunt, caput publicum; interrogationes
ancoratae = superficies publica declarata = radices tree shaking
praeter principale). Transformationes naturales: reachability a
radicibus (tree shaking), internorum static-atio (lucrum
optimizationis amalgamatis, cf. SQLITE_PRIVATE), praefixa symbolorum
contra collisiones 'interior' (_valor, _causa), expansio latina pro
amalgamate vanilla (silva origines macronum), forma ut gradus
generationis (Fran: amalgama formata = gradus generationis, non
formatoris commissionis). Cautio (Claude): transformatio = functio
pura arbor->arbor declarata ut actio fabricae (generata gate iudicat);
fasciculum fixum declaratum (gradus ut data, ut <aedificatio>), NON
oecosystema plugin cum statu communi et configuratione quae programma
fit (vitium webpack). Mensura prima possibilis: probatio parsationis
silvae ex obiectis singulis vs ex amalgama/silva.c -O2, et quantum
-flto recuperat.

## Audit (2026-12-15)
verdict: partly done
evidence: the first measurement is done (the three linked notes).
  tools/instrumentum_unitas.sh builds a tool from one file through
  silva/instrumenta/silva_conflatio.c (percursus 337.1 -> 290.3 G).
  silva/phase-log.md:14775 (2026-11-09): tree shaking step 1 built -
  'selecta -sedes' computes the positions of dead functions and
  'conflator -i' makes them static. Not found: symbol prefixes against
  'interior' collisions, Latin expansion for a vanilla amalgamation,
  the formatted amalgamation as a generation step.
suggest: rewrite - list the transformations still wanted (prefixes,
  Latin expansion, formatting as a generation step) and cite the
  unity build as done.
