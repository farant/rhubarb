<!-- issue 00171 | source: tabularium 01M2C6QBZABHD140PJ406N5NDQ | written 2026-12-15 -->
# briar: json.h is not derived for methodus= regions (the prelude's internuntius.h hides JsonValor)

slug: briar-json-header-not-derived
tabularium id: 01M2C6QBZABHD140PJ406N5NDQ
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-13   last event: 2026-09-13
tags: briar, derivatio, vitrea, kalendarium
within: (none)
blocked by / blocks / follows / relates to: (none)
anchored to: briar/fontes/briar_silva.c,
  project-specs/exempla/kalendarium.thistle

## Description

Measured 2026-09-12 through project-specs/exempla/kalendarium.thistle:
the first build gave 'unknown type name JsonValor' in the generated
header. Cause: briar_silva.c ~471 parses methodus= regions with
`#include "internuntius.h"` in the prelude (to compare the signature
against briar_tractator_exemplar), so JsonValor and json_* are never
seen as unknown and the json.h header is not written into
<t>_regiones.h. salve_vitreum.thistle and kalendarium.thistle carry
`#include "json.h"` by hand.

Probable fix: count among the derived headers those prelude headers
that the region really uses (signature types, json_*), or always add
json.h where methodus= is present. Gate: a vitreum [glass, the briar
web-app kind] fixture with no #include json.h must build.

## Notes

(none)

## Original (Latin)

titulus: briar: json.h non derivatur pro regionibus methodus= (praeludium internuntius.h JsonValor celat)

corpus: Mensuratum 2026-09-12 per project-specs/exempla/kalendarium.thistle: prima aedificatio 'unknown type name JsonValor' in caput generatum. Causa: briar_silva.c ~471 regiones methodus= cum '#include "internuntius.h"' in praeludio parsat (ut signaturam contra briar_tractator_exemplar comparet), ergo JsonValor et json_* numquam ignota videntur et caput json.h in <t>_regiones.h non scribitur. salve_vitreum.thistle et kalendarium.thistle '#include "json.h"' manu ferunt. Emendatio probabilis: capita praeludii quae regio re vera adhibet (typi signaturae, json_*) inter derivata numerare, aut json.h semper addere ubi methodus= adest. Porta: fixum vitreum sine #include json.h aedificari debet.

## Audit (2026-12-15)
verdict: still valid
evidence: project-specs/exempla/kalendarium.thistle:1176 "One more
  stays open and is worked around above: briar does not derive `json.h`
  for method regions"; the hand include is still at line 523, and in
  briar/probationes/fixa/thistle/salve_vitreum.thistle:22,39.
  briar/fontes/briar_silva.c:625 still special-cases methodus.
suggest: keep
