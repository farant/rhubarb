<!-- issue 00535 | source: tabularium 01M5ZJ7XWBD5NC9RVM9TH0S53Z | written 2026-12-15 -->
# tabula_nodorum_generare.sh: take its sources from the aedilis closure, not a hand-written list

slug: node-table-generator-sources-from-closure
tabularium id: 01M5ZJ7XWBD5NC9RVM9TH0S53Z
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: aedificatio, tabula_nodorum, aedilis, laqueus
anchored to: tools/tabula_nodorum_generare.sh, aedificatio.stml
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
tools/tabula_nodorum_generare.sh compiles
tools/tabula_nodorum_generare.c with a HAND-written list of lib/
sources (and the tabula_nodorum action in aedificatio.stml lists its
inputs by hand). Twice on 2026-10-27 (in tertia) the commit broke:
laqueus [a library] gained new dependencies (contractio, interpolatio,
xar in T4; sors in T5b) and the heal of the silex capsule (which
regenerates the table) failed at link time ('Undefined symbols ...
_contractio_ordinare', '_sors_intra'). venenum already builds through
the aedilis closure [the computed set of sources a target needs]. Fix:
build the script through bin/aedilis tools/tabula_nodorum_generare.c
(or fabrica), and derive the action's inputs from the closure, so that
a new laqueus dependency never breaks it again.

## Notes
(none)

## Original (Latin)
titulus: tabula_nodorum_generare.sh: fontes per clausuram aedilis, non lista manu

corpus: tools/tabula_nodorum_generare.sh compilat tools/tabula_nodorum_generare.c cum lista fontium lib/ MANU scripta (et actio tabula_nodorum in aedificatio.stml ingressus manu enumerat). Bis 2026-10-27 (tertia) commissio fregit: laqueus novas dependentias accepit (contractio, interpolatio, xar in T4; sors in T5b) et sanatio capsulae silicis (quae tabulam regenerat) in nexu defecit ('Undefined symbols ... _contractio_ordinare', '_sors_intra'). venenum iam per clausuram aedilis aedificat. Emendatio: scriptum per bin/aedilis tools/tabula_nodorum_generare.c (aut fabrica) struere, et ingressus actionis ex clausura derivare, ut dependentia nova laqueus numquam iterum frangat.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/tabula_nodorum_generare.sh lines 40-43 still list the
  lib/ sources by hand (now including contractio, interpolatio, xar,
  sors, temperley); no bin/aedilis call in the script. The
  tabula_nodorum action is in aedificatio.stml lines 715-725.
suggest: keep
