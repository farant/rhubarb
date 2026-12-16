<!-- issue 00513 | source: tabularium 01M5WZCT6FXNQ2CX5CD1Z48WES | written 2026-12-15 -->
# Freeze generated accompaniment into written MML so single bars can be hand-edited

slug: freeze-accompaniment-into-written-mml
tabularium id: 01M5WZCT6FXNQ2CX5CD1Z48WES
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: ["sonus" "musica" "comitatus" "emendatio"] (stored as split JSON fragments)
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
A rough edge in the tools (Fran asked on 2026-10-26). Generated
accompaniment (Q7G5) is all-or-nothing: emendatio [the in-place note
correction feature] refuses generated frusta [sections]. An auditio
action (dry run by default, writing with -scribere together with
-liber) would write the realised notes out as written MML in place of
the <comitatus> [accompaniment] element, so that a cadence can be
hand-tuned after generating. This needs a way to write chords: MML is
monophonic, so either one part per voice, or a chord syntax in MML
(cantus.h lists this as NONDUM [not yet]: 'voces plures simul',
several voices at once). A design question for Fran.

## Notes
(none)

## Original (Latin)
titulus: musica: comitatum congelare - comitatus in frustum scriptum vertere ut mensurae singulae manu emendentur

corpus: Tool rough edge (Fran asked 2026-10-26). Generated accompaniment (Q7G5) is all-or-nothing: emendatio refuses generated frusta. An auditio action (dry run, -scribere with -liber) would write the realized notes as written MML in place of the <comitatus>, so a cadence can be hand-tuned after generating. Needs a way to write chords: MML is monophonic, so either one part per voice or a chord syntax in MML (cantus.h NONDUM 'voces plures simul'). Design question for Fran.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/emendatio.c:299-301 still refuses generated frusta
  ("comitatus (frustum generatum): muta acorda aut figuram");
  include/cantus.h:72-73 still lists 'voces plures simul' as NONDUM;
  tools/auditio.c has no freeze/congelare option among its flags.
suggest: keep (still waits on Fran's design choice)
