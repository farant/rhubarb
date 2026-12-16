<!-- issue 00001 | source: tabularium 01KXJ2HNZMCE643HR2DZ82613Z | written 2026-12-15 -->
# Legatus: export of field references (who writes a given struct field)

slug: legatus-field-reference-export
tabularium id: 01KXJ2HNZMCE643HR2DZ82613Z
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: legatus, lsp, silva, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region)
blocked by / blocks / follows / relates to: none
anchored to: officina/instrumenta/legatus.c

## Description
The largest gap in legatus [rhubarb's code-intelligence tool, serving
MCP and LSP]: answering "who writes the field est_syntheticus" still
needs a grep. The semantic layer has the knowledge; the export of it is
missing. It was asked for in THREE separate sessions (the tag.titulus
audit, est_syntheticus, ctx->lexica). Decide the identity of a field as
a (tag, membrum) pair [struct tag, member name] before pinning the tsv
output format.

## Notes
(none)

## Original (Latin)
Legatus: field references

Lacuna maxima legati - "quis campum est_syntheticus scribit" grep
postulat; semantica scientiam habet, exportatio deest. Postulatum
TRIBUS sessionibus (tag.titulus auditus, est_syntheticus,
ctx->lexica). Consilium (tag,membrum) identitatis ante formam tsv
pinnandam.

## Audit (2026-12-15)
verdict: still valid
evidence: legatus's MCP tool list (officina/instrumenta/legatus.c
  5480-5560, dispatch 8029-8070) has diagnostica, symbolum, vocantes,
  vocata, inclusiones, corpus, caput, quaestio, tacere, renovare; no
  field-reference or field-writer tool. silva/quaestiones.stml holds
  four named queries, none about struct members. No tsv export of
  (tag, membrum) found. legatus.c is now 8441 lines.
suggest: keep
