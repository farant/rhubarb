<!-- issue 00299 | source: tabularium 01M4MEMBEF3EJH7QQ7C04K4QDC | written 2026-12-15 -->
# tools/credo_convertere.py (~350 logical Python lines) should migrate into a C silva tool - the thin-wrapper principle

slug: migrate-credo-converter-to-c
tabularium id: 01M4MEMBEF3EJH7QQ7C04K4QDC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-11   last event: 2026-10-11
tags: credo, convertor, pythonica, c89, silva
within: (none)
other fields: anchored to tools/credo_convertere.py

## Description
credo II T8 built the converter [convertor = turns old-style test suites
into credo sections] in Python over silva's selectors (silva.selecta,
~15 calls per file, text by lines). It is regular work (the commit note
calls it through -probare) -> under the principle 'pythonica as a thin
wrapper' (Fran 2026-10-10) it should be a C silva tool
(silva/instrumenta/principalia/convertere.c: one parse, nodes directly,
no selecta per process). credo gate XIII (forms, refusals, xar/stml
oracles byte for byte, the note) protects the migration - the fixtures
probationes/fixa/credo_convertere/* stay.

## Notes
(none)

## Original (Latin)
titulus: tools/credo_convertere.py (~CCCL lineae logicae Pythonicae) in instrumentum silvae C migrandum - principium involucri tenuis

corpus: credo II T8 convertorem in Python aedificavit super selectores silvae (silva.selecta, ~XV vocationes per plagulam, textus per lineas). Opus regulare (nota commissionis eum per -probare vocat) -> secundum principium 'pythonica involucrum tenue' (Fran 2026-10-10) instrumentum silvae C esse debet (silva/instrumenta/principalia/convertere.c: parsura una, nodi directe, sine selecta per processum). Porta credo XIII (formae, recusationes, oracula xar/stml octetim, nota) migrationem tuetur - fixa probationes/fixa/credo_convertere/* manent.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/credo_convertere.py still present; no
  silva/instrumenta/principalia/convertere.c. Decision
  01M4MEM9S57E6GF9Y3WXZ2Y555 (pythonica as a THIN wrapper) still
  recorded.
suggest: keep
