<!-- issue 00018 | source: tabularium 01KXJ3FC5EJS1RX5YNSJ2GV9WD | written 2026-12-15 -->
# Anchors as a typed array in the MCP tool schema

slug: anchors-as-typed-mcp-array
tabularium id: 01KXJ3FC5EJS1RX5YNSJ2GV9WD
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, mcp, ergonomia
within: none
blocked by / blocks / follows / relates to: none

## Description
Anchors are passed as JSON text inside JSON text (doubled escapes,
\\\"), the ugliest part of the tool surface. The MCP schema supports
typed arrays: the inputSchema is built by hand, and an array-typed
argument would remove the escapes. The v1 decision that every argument
is a string bites only here.

## Notes
(none)

## Original (Latin)
Ancorae ut tabulatum typatum

Ancorae = textus JSON in textu JSON (effugia duplicata \\\" - pars
foedissima superficiei). Schema MCP tabulata typata fert - inputSchema
manu aedificatur, argumentum array-typi effugia tollit. Decisio
omnia-chordae v1 hic sola mordet.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c:11834-11840 gives every tool
  argument `"type": "string"`; the ancorae argument is described as
  "tabulatum JSON: [{\"genus\":...}]" inside a string
  (tabularium.c:13739-13742). No array-typed argument found.
suggest: keep
