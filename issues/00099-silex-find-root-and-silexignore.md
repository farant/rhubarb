<!-- issue 00099 | source: tabularium 01KZ6CSYMEAERSBJVJJXR42T81 | written 2026-12-15 -->
# silex: find the fabrica automatically (climb from cwd) and add .silexignore

slug: silex-find-root-and-silexignore
tabularium id: 01KZ6CSYMEAERSBJVJJXR42T81
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-04   last event: 2026-09-07
tags: silex, ergonomia
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
From the red-team walk of 2026-08-04 (stumbles III + XIII):

(1) --fabrica [the project root, "the workshop"] is mandatory even
when the cwd IS the fabrica. silex should climb from the cwd looking
for the marker (include/latina.h + lib/) before it errors; -f /
SILEX_FABRICA stay as overrides.

(2) The exclusions are hard-coded and invisible: bin/ build/
*.volumen* are hidden, but they are shaped for *directories*, not
extensions: a stray vagum.o in the project root is SWALLOWED as NEW.
Needed: .silexignore (or an exclusions file INSIDE the volumen
[silex's store]: committable, on the model of the manifest).
Meanwhile the tutorial names the rules.

## Notes
- 2026-08-04: HALF FULFILLED 21a9a6b: climbing from the cwd is live
  (silex_fabricam_invenire, the third step of resolution, tested
  inside and outside the tree). The other half remains: .silexignore /
  exclusions in the volumen; it will come with the arc of the
  volumen-bearing scaffold (01KZ6CSBQN). The item stays open.
- 2026-09-07: the fabrica marker is now DECLARED: fabrica.stml at the
  repository root (canon fabrica.canon), looked for by
  silex_fabricam_invenire along with include/latina.h + lib/; a missing
  root volumen no longer decides it (pictor.volumen at the root had
  broken the root suite, question 01M1YBVSHB). The '.silexignore' part
  of this wish stays open.

## Original (Latin)
titulus:

    silex: fabricam sponte invenire (ascensus e cwd) + .silexignore

corpus (exactly as stored):

Ex ambulatione red-team 2026-08-04 (offensiones III + XIII): (1) --fabrica obligatoria etiam cum cwd IPSA fabrica est - silex ascendat e cwd signum quaerens (include/latina.h + lib/) antequam erret; -f/-SILEX_FABRICA manent ut superscriptiones. (2) Praetermissa dura et invisibilia: bin/ build/ *.volumen* occulta - sed *directoriis* formata, non extensionibus: vagum.o in radice proiecti ABSORBETUR ut NOVA. Opus .silexignore (aut plagula praetermissorum IN volumine - committabilis, exemplar manifesti). Interim tutorial regulas nominat.

## Audit (2026-12-15)
verdict: partly done
evidence: Half one done (notes; lib/silex.worklog.md:93). Half two is still missing: lib/silex.c:3063-3074 _praetermittenda still hard-codes bin/, build/, .volumen, .volumen-wal, .volumen-shm; no .silexignore support anywhere in code (only mentioned in lib/silex.worklog.md and project-specs/compages-rationes-tutorial.md:134 'no .silexignore yet').
suggest: rewrite: narrow to the .silexignore half
