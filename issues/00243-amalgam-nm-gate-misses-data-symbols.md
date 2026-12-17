<!-- issue 00243 | source: tabularium 01M3NMNDTQQ2TXHAAECM08RWX1 | written 2026-12-15 -->
# The amalgamation nm gate (silva, tessera) compares only against the project's own RADIX_FONTES, so claimed global DATA symbols escape (runae tables twice: tessera U5, silva U6a)

slug: amalgam-nm-gate-misses-data-symbols
tabularium id: 01M3NMNDTQQ2TXHAAECM08RWX1
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: (stored malformed, as given) ["amalgama" "porta" "silva"
  "tessera" "runae"]
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
MEASURED 2026-09-28 (runae U6a, rhubarb-secunda). The amalgamator
[single-file bundler] makes claimed (vendicata) functions static, but
not DATA: RUNAE_GRADUS_PRIMUS/SECUNDUS (extern in runae_tabulae.h) came
out in silva.o as global 'S' symbols. Step 5 of silva/amalgamare.sh
('intersectio nm' [nm intersection]) compares the amalgamated symbols
only with the objects of silva's RADIX_FONTES (piscina chorda
chorda_aedificator xar tabula_dispersa friatio) - any other claimed
library (runae, utf8...) is invisible to it, so it stayed GREEN. A
consumer that links lib/runae_tabulae.o next to silva.o (saltuarius,
U6b) would have duplicate symbols. The same in tessera U5 (found by hand
with nm). Ad hoc remedy in both places: exact renamings
(TESSERA_/SILVA_RUNAE_GRADUS_*). TRUE REMEDY proposed: the gate should
compare the amalgamated external symbols against ALL bodies in the
manifest (fontes_generata.h), or require every external symbol to carry
the project prefix (silva_/Silva/SILVA_ except NON_STATICA). Plant
[deliberately planted fault to prove the gate]: remove an exact renaming
-> the gate must go red.

## Notes
(none)

## Original (Latin)
titulus: porta nm amalgamatum (silva, tessera) solum RADIX_FONTES proprias confert: DATA vendicata globalia effugiunt (tabulae runae bis: tessera U5, silva U6a)

corpus: MENSURATUM 2026-09-28 (runae U6a, rhubarb-secunda). Amalgamator functiones vendicatas statica facit, DATA non: RUNAE_GRADUS_PRIMUS/SECUNDUS (externus in runae_tabulae.h) in silva.o ut symbola globalia 'S' exierunt. Gradus 5 silva/amalgamare.sh ('intersectio nm') symbola amalgamatis solum cum obiectis RADIX_FONTES silvae (piscina chorda chorda_aedificator xar tabula_dispersa friatio) confert - bibliotheca vendicata alia (runae, utf8...) ei invisibilis, ergo VIRIDIS mansit. Consumptor qui lib/runae_tabulae.o iuxta silva.o nectit (saltuarius, U6b) symbola duplicata haberet. Idem in tessera U5 (manu per nm inventum). Remedium ad hoc utrobique: renominationes exactae (TESSERA_/SILVA_RUNAE_GRADUS_*). REMEDIUM VERUM propositum: porta symbola externa amalgamatis contra OMNIA corpora manifesti (fontes_generata.h) conferat, aut omne symbolum externum praefixum proiecti (silva_/Silva/SILVA_ praeter NON_STATICA) ferre postulet. Planta: renominatio exacta remota -> porta rubra esse debet.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/amalgamare.sh:183-190 still compares nm -gU only against the objects of RADIX_FONTES; the exact renamings are in place (silva/instrumenta/principalia/amalgamator.c:218-219, tessera/instrumenta/principalia/amalgamator.c:81-82), the true remedy is not.
suggest: keep
