<!-- issue 00123 | source: tabularium 01M08X43SHA0W55EAWQ1GZ27PJ | written 2026-12-15 -->
# differre: named doors (conditional arms, symbol pairing, blast-radius pipeline)

slug: differre-named-future-extensions
tabularium id: 01M08X43SHA0W55EAWQ1GZ27PJ
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-17   last event: 2026-08-17
tags: silva, differre, differentia, instrumenta
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

From its birthday (rhubarb fed3e78 + 9729b76), in order of value:

(1) DIFF OF CONDITIONAL ARMS - silva [the house C89 parser] keeps the arms not taken; an arm-aware differre [the structural diff tool] would diff changes inside #if arms that the compiler never saw - nobody else on earth can do this;
(2) blast-radius pipe recipe - differre -machina | awk titles -> nexus.sh/callers ('signature changed; callers III') - a composition to document in the bench, never a member;
(3) the prototype+definition pair of one symbol should be joined into one relation (it now appears twice - honest but doubled);
(4) rename detection - a REMOVED+ADDED pair with nearly equal bodies (token difference under a threshold);
(5) duplicated unit: first-not-taken wins in the MOVED/CHANGED tables - a second equal pair can be wrongly joined (rare, in the worklog).

The semantics of MOVED (LCS anchoring = relative motion) is DECIDED, not a door.

## Notes

(none)

## Original (Latin)

### titulus

differre: ianuae nominatae (brachia conditionalia, par symboli, radius efflatus)

### corpus

Ex die natali (rhubarb fed3e78 + 9729b76), ordine pretii: (1) DIFFERENTIA BRACHIORUM CONDITIONALIUM - silva arma non sumpta retinet; differre brachium-conscium mutationes intra #if arms quos compilator numquam vidit differret - nemo alius in terra hoc potest; (2) recepta fistulae radii efflati - differre -machina | awk titulos → nexus.sh/vocantes ('signatura mutata; vocantes III') - compositio documentanda in bench, numquam membrum; (3) par prototypum+definitio unius symboli in relatione una coniungendum (nunc bis apparet - honestum sed geminatum); (4) detectio renominationis - par REMOTA+ADDITA corporibus fere aequalibus (differentia lexematum sub limine); (5) unitas duplicata: prima-non-sumpta vincit in tabulis MOTA/MUTATA - par secundus aequalis male iungi potest (rarum, in worklog). Semantica MOTA (ancoratio LCS = motus relativus) DECISA est, non ianua.

## Audit (2026-12-15)

verdict: partly done
evidence: (5) fixed: silva/instrumenta/silva_differre.c:573-577 -
  lookup tables now hold a Xar list of ordinals per key, "olim
  ordinalis PRIMUS solus servabatur ... 01M0D4RN3B" (worklog
  silva/instrumenta/principalia/differre.worklog.md, 2026-08-19,
  ticket 01M0D4RN3B closed). (3) partly: in -historia mode all units
  with one title travel as one identity, "prototypum + definitio
  simul" (principalia/differre.c:50-51); in the ordinary pair diff no
  joining seen. (1) arm-aware diff, (4) rename detection: grep for
  brachi/renomin/rename in silva_differre.c and principalia/differre.c
  found nothing. (2) blast-radius recipe: no bench recipe found by
  grep for "radius efflatus"/"blast"; -machina TSV output exists
  ("par fistulis - nexus.sh, vocantes", differre.c:56-57).
suggest: rewrite (drop item 5 as done; note item 3 done for
  -historia only; keep 1, 2, 4)
