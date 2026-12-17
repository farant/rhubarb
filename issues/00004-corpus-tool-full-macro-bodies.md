<!-- issue 00004 | source: tabularium 01KXJ2JJJGDH46ZTQN0QWKBBC4 | written 2026-12-15 -->
# Full macro bodies in the corpus tool

slug: corpus-tool-full-macro-bodies
tabularium id: 01KXJ2JJJGDH46ZTQN0QWKBBC4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: legatus, mcp, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region)
blocked by / blocks / follows / relates to: none

## Description
The MCP tool corpus [which returns a symbol's body] gives only the
first #define line of a macro; the full body needs parsing out of
_recensere [the source scanner]. Parked since the day corpus was built
(2026-07-14).

## Notes
(none)

## Original (Latin)
Corpora macronum plena in corpus

mcp corpus macris lineam #define primam solam dat; corpus plenum
parsuram ex _recensere postulat. Parcum ex die corporis (2026-07-14).

## Audit (2026-12-15)
verdict: partly done
evidence: officina/instrumenta/legatus.c:2578-2582: the macro body is
  read to its exact end from the requesting document's expansion
  when the macro is visible in that translation unit; otherwise the
  first line alone plus " ...". The MCP path _macro_respondere
  (legatus.c:6072-6105) calls _lineam_definitionis_legere with
  doc_petitionis = NIHIL, so MCP corpus/symbolum appear still to give
  the first #define line plus " ..." (read, not run). The comment at
  6072 says "continuationibus junctis" [continuations joined], which
  the call does not seem to do.
suggest: rewrite: full body now works for LSP hover; the remaining
  gap is the MCP corpus path (no requesting document)
