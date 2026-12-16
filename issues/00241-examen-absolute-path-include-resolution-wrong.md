<!-- issue 00241 | source: tabularium 01M3NEWDQ1345WZZ20E0Y0VV1K | written 2026-12-15 -->
# examen given an ABSOLUTE path resolves a quoted include not relative to the including file, so the Python silva.examen/verdictum falsely rejects files that have same-named siblings

slug: examen-absolute-path-include-resolution-wrong
tabularium id: 01M3NEWDQ1345WZZ20E0Y0VV1K
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: examen, pythonica, inclusio
within: (none)
blocked by / blocks / follows / relates to:
  - born of: "examen: quoted includes resolved not relative to the
    including file - equal basenames get confused across folders"
    (01KYJ6740K, wanted, impletum = fulfilled)

## Description
Measured 2026-09-28 (runae U5): `./silva/examen.sh
tessera/instrumenta/principalia/amalgamator.c` = ACCIPE (accept), but
`./silva/examen.sh "$PWD/tessera/instrumenta/principalia/amalgamator.c"`
= REICE (reject): `#include "fontes_generata.h"` is resolved to
`silva/instrumenta/principalia/fontes_generata.h`
(SERVANDA_FRIATIONIS unknown), not to the sibling file in tessera. The
Python (pythonica) `silva.examen()` passes the absolute path with
`-machina`, so `Editio.applicare` and `silva.verdictum` give a false
REICE (even for the HEAD version - not new). This is what remains of
fix 01KYJ6740K (which cures the relative path). Probable remedy: reduce
the including file's path to one relative to the root before resolving,
or have the Python side pass the relative path.

## Notes
(none)

## Original (Latin)
titulus: examen cum via ABSOLUTA inclusionem citatam non relative
includenti resolvit (basinomen fallit) - pythonica silva.examen/verdictum
ergo plagulas cum fratribus homonymis falso REICE iudicat

corpus: Mensuratum 2026-09-28 (runae U5): ./silva/examen.sh tessera/instrumenta/principalia/amalgamator.c = ACCIPE, sed ./silva/examen.sh "$PWD/tessera/instrumenta/principalia/amalgamator.c" = REICE: '#include "fontes_generata.h"' ad silva/instrumenta/principalia/fontes_generata.h resolvitur (SERVANDA_FRIATIONIS ignotum), non ad fratrem tesserae. pythonica silva.examen() viam absolutam cum -machina tradit, ergo Editio.applicare et silva.verdictum REICE falsum dant (etiam pro versione HEAD - non novum). Residuum emendationis 01KYJ6740K (quae viam relativam sanat). Remedium probabile: viam includentis ad radicem relativam reducere antequam resolvitur, aut pythonica viam relativam tradat.

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py:6693-6695 examen() still passes _absoluta(via) with -machina; neither proposed remedy is in the code (silva/fontes/silva_expandere.c:1293-1330 resolves relative to the includer's recorded path, unchanged in kind). Not run.
suggest: keep
