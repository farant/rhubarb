<!-- issue 00244 | source: tabularium 01M3NNZM3CD6ZDG39VJAA5E5DC | written 2026-12-15 -->
# examen_vectis.sh USES build/examen before making sure it is fresh, so with the binary missing every 'examen=' fixture comes back empty and the harness falsely reports BROKEN

slug: examen-harness-uses-missing-binary
tabularium id: 01M3NNZM3CD6ZDG39VJAA5E5DC
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: (stored malformed, as given) ["examen" "porta" "silva" "vectis"]
within: (none)
blocked by / blocks / follows / relates to:
  - gave birth to: "gate examen-vectis does not rebuild the binary
    silva/build/examen - a plant in silva/fontes is silent there"
    (01M6P6F7WV, wanted, apertum = open)

## Description
MEASURED 2026-09-29 (runae U6a). `Editio.applicare` tried to build
examen after lib/excerptum required runae, with the snippets not yet
regenerated -> broken link -> silva/build/examen ABSENT. The examen-corpus
gate (`silva/examen_vectis.sh -corpus`) first calls
`identitates.sh -struere` but NOT examen; it judged every fixture with
the binary missing (empty verdict: 'FUGA ... verdictum nullum' [run ...
no verdict], 'DISCREPANTIA ... examen= (non REICE)' [mismatch]) ->
FRACTA (broken); then at the end `./silva/examen.sh` restored the
binary (only at about line 328 of examen.sh). The repeated gate must be
green. Remedy: build examen at the head of the harness (like
`identitates -struere`), or, with the binary absent or stale, exit
naming it (exit 2 'apparatus' [setup]), never through a hundred false
mismatches.

## Notes
(none)

## Original (Latin)
titulus: examen_vectis.sh build/examen UTITUR antequam recentem praestet (examen.sh demum ad lineam ~328): binario absente omnes fixturae 'examen=' vacuae - VECTIS FRACTUS mendax

corpus: MENSURATUM 2026-09-29 (runae U6a). Editio.applicare examen struere conatus est postquam lib/excerptum runae poscebat, snippets nondum regenerata -> nexus fractus -> silva/build/examen ABSENS. Porta examen-corpus (silva/examen_vectis.sh -corpus) identitates.sh -struere primo vocat sed examen NON; fixturas omnes cum binario absente iudicavit (verdictum vacuum: 'FUGA ... verdictum nullum', 'DISCREPANTIA ... examen= (non REICE)') -> FRACTA; deinde ad finem ./silva/examen.sh binarium restituit. Iterata porta viridis esse debet. Remedium: in capite vectis examen struere (ut identitates -struere), aut binario absente/stalo cum nomine exire (exitus 2 'apparatus'), numquam per centum discrepantias mendaces.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/examen_vectis.sh:50 builds only identitates (-struere); lines 68, 89, 144, 203, 262 call $SILVA_DIR/build/examen before ./silva/examen.sh is run at line 330. The child ticket 01M6P6F7WV is still open.
suggest: keep, or merge with "gate examen-vectis does not rebuild the binary silva/build/examen"
