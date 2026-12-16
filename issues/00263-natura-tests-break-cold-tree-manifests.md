<!-- issue 00263 | source: tabularium 01M47EGVM7P33P14R2F9XCDT7W | written 2026-12-15 -->
# natura: the canones/glossae/quaesitor tests break in a COLD tree - natura_struere demands the aedilis manifests of all 4 tools before the first binary

slug: natura-tests-break-cold-tree-manifests
tabularium id: 01M47EGVM7P33P14R2F9XCDT7W
kind: defect
status: (none recorded) (no status; a note says closed 2026-10-08)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-06   last event: 2026-10-09
tags: (none)
within: natura (region)
blocked by / blocks / follows / relates to:
  - refers to the note: "frigida_probare root: two cold illnesses
    solved (natura builders in parallel; villa_agens pulse roof) -
    37f6adad, green twice" (01M3YP0FEW, note)
  - related to (from the other side): "Cold tree: *_struere.sh with
    provenientia_obiectum fail - a fabrica action holding several
    binaries demands the aedilis manifests of ALL, but only the first
    exists (chicken and egg)" (01M4F8SP0H, question, clausum = closed)
anchored to: tools/natura_struere.sh, docs/agenda.html

## Description
Found 2026-10-05 by tools/frigida_probare.sh [cold-tree tester] before
the merge of tertia into main (docs/agenda.html A5, 831ea66d). In a
fresh tree probatio_natura_canones, _glossae, _quaesitor break: they
build bin/natura* through tools/natura_struere.sh, whose provenance
step, for the FIRST binary, demands the aedilis manifests of all four
(build/aedilis/natura_*/manifestum.stml), which a fresh tree does not
have. main 13064eed is broken the same way - before the merge; the
other 13 suites fresh green. The live tree does not see it (the
manifests are already there): a live cache hides it, the same kind as
the closures of deleted tests (effectus T8). Provisional remedy:
`bin/aedilis tools/<x>.c` for the 4 natura tools, then
`./tools/natura_struere.sh`. True remedy: build the missing manifests
before the provenance step (or provenance per binary, not for all).
Test: `frigida_probare.sh -suitae radix` green.

## Notes
- 2026-10-06: violation: unknown kind at creation (the kind definition
  is missing).
- 2026-10-09: HIT AGAIN: 2026-10-08 in the new tree ../rhubarb-quinta:
  natura 3 red, AND canon_struere the same way (bin/canon_examen absent
  -> fabrica smoke test 32). General cause in question …J3108ZW6
  (provenientia_obiectum, seven scripts).
- 2026-10-09: CLOSED 2026-10-08: fix 5b987645 (quinta, fast-forwarded
  into main the same day) - natura_struere.sh and canon_struere.sh
  refresh the manifests of all targets before the first binary through
  'provenientia_obiectum.sh -familia'; fabrica smoke test 41 guards it.
  See …J3108ZW6.

## Original (Latin)
titulus: natura: probationes canones/glossae/quaesitor in arbore FRIGIDA fractae - natura_struere manifesta aedilis omnium IV ante primum binarium postulat

corpus: Inventum 2026-10-05 per tools/frigida_probare.sh ante fusionem tertiae in main (docs/agenda.html A5, 831ea66d). In arbore recenti probatio_natura_canones, _glossae, _quaesitor fractae: aedificant bin/natura* per tools/natura_struere.sh, cuius gradus provenientiae pro binario PRIMO manifesta aedilis omnium quattuor (build/aedilis/natura_*/manifestum.stml) postulat, quae arbor recens non habet. main 13064eed idem fractum - ante fusionem; ceterae XIII suitae virides recentes. Arbor viva non videt (manifesta iam adsunt): cache vivum celat, idem genus ac clausurae probationum deletarum (effectus T8). Remedium provisorium: bin/aedilis tools/<x>.c pro IV instrumentis naturae, deinde ./tools/natura_struere.sh. Remedium verum: struere manifesta quae desunt ante gradum provenientiae (aut provenientia per binarium, non per omnia). Probatio: frigida_probare.sh -suitae radix viridis.

## Audit (2026-12-15)
verdict: already done
evidence: The ticket's own note says closed 2026-10-08 by 5b987645; tools/natura_struere.sh:80-82 and tools/canon_struere.sh:43 refresh the whole family's manifests through provenientia_obiectum.sh -familia. Its status field is empty.
suggest: close (set status to closed)
