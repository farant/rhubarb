<!-- issue 00262 | source: tabularium 01M42E3DXFAVHJAZCE697S2VP7 | written 2026-12-15 -->
# fabrica spec 3 T8: keep a pass from the shadow gate (porta_umbra) in the live tree

slug: fabrica-keep-shadow-gate-pass-live
tabularium id: 01M42E3DXFAVHJAZCE697S2VP7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-04   last event: 2026-10-07
tags: fabrica, slice-3, umbra
within: fabrica - makefile replacement (region)
blocked by / blocks / follows / relates to:
  - follows: "the other gates as 'judgment' actions (after toml):
    pythonica, aedilis, fabrica, generata, radix ..." (01M42E2ZZM,
    wanted, impletum = fulfilled)
anchored to: project-specs/fabrica-spec-3.md

## Description
Deferred (Fran 2026-10-03, A4): porta_umbra/commissio_umbra [shadow
gate / shadow commit] run the gate in a clone of a snapshot; a pass
there keeps nothing. Needed: (1) fabrica in the clone - bin/ (fabrica,
compilator, aedilis) to be linked, build/ empty (live store or cold);
(2) LIVE memory - a tool option (e.g. FABRICA_MEMORIA=<path
build/fabrica.db>) and the verdict file copied into the live tree
(RECENS [fresh] requires the same bytes); (3) a portable trace - paths
already relative, RHUBARB_RADIX already omitted; GAP: the live store
reached by ABSOLUTE path from the clone is not exempted (_in_thesauro
only relative prefixes) - blobs would be sealed, the trace never
reusable; (4) concurrency: a foreign process writes the live memory
while fabrica runs by hand (fabrica lock + sqlite to be tested);
(5) plants: shadow passes, live tree untouched -> RECENS; a live edit
read -> STALUM [stale]; a foreign edit -> RECENS. Worth it when more
gates are verdicts and shadow commits are in use (today: toml only,
plain commit always). Risk: a silent false RECENS.

## Notes
- 2026-10-07: DEFERRED WITH NUMBERS (Fran 2026-10-07, after fabrica
  slice 5): the parcum's own condition not yet met. (1) Shadow commits
  rare: the last real receipt in build/portae 09-28 (briar) and 09-17
  (suite bundle); since 10-02 all commits through plain commit. (2) Only
  two verdicts: toml, aedilis (pythonica/radix covered 0-2%: a shadow
  pass for them is useless). The greatest risk remains (a clone writing
  the LIVE memory: false RECENS). TRIGGER: shadow commits in use again,
  or a third verdict gate (e.g. pythonica after ...M651F). Meanwhile: 16
  orphan clones purged (umbrae_purgare); 14 tied to a receipt (09-03 -
  09-28) remain.

## Original (Latin)
titulus: fabrica spec 3 T8: transitus ex umbra (porta_umbra) in arbore viva servare

corpus: Dilatum (Fran 2026-10-03, A4): porta_umbra/commissio_umbra portam in clone photographiae currunt; transitus ibi nihil servat. Necessaria: (1) fabrica in clone - bin/ (fabrica, compilator, aedilis) nectenda, build/ vacuum (thesaurus vivus aut frigidum); (2) memoria VIVA - optio instrumenti (e.g. FABRICA_MEMORIA=<via build/fabrica.db>) et plagula verdicti in arborem vivam copianda (RECENS octetos eosdem poscit); (3) vestigium portabile - viae iam relativae, RHUBARB_RADIX iam omissa; LACUNA: thesaurus vivus per viam ABSOLUTAM ex clone non eximitur (_in_thesauro solum praefixa relativa) - blobi sigillarentur, vestigium numquam reutile; (4) concurrentia: processus alienus memoriam vivam scribit dum fabrica manu currit (sera fabricae + sqlite probanda); (5) plantae: umbra transit, arbor viva intacta -> RECENS; editio viva lecta -> STALUM; editio aliena -> RECENS. Valet cum portae plures verdicta sunt et commissiones umbrae usitatae (hodie: toml sola, commissio plana semper). Periculum: RECENS falsum tacitum.

## Audit (2026-12-15)
verdict: out of date
evidence: No porta_umbra or commissio_umbra script found in the tree (grep of *.sh, *.c, *.md outside project-specs; only project-specs/fabrica-spec-3.md, fabrica-plan-1a/1b, fabrica-interview-3, materia-sedes-plan mention them).
suggest: rewrite or close: first confirm whether shadow commits still exist in another form
