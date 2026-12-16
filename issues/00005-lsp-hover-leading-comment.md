<!-- issue 00005 | source: tabularium 01KXJ2JP07CYF76Q56KJM58Y6M | written 2026-12-15 -->
# LSP hover shows the symbol's leading comment

slug: lsp-hover-leading-comment
tabularium id: 01KXJ2JP07CYF76Q56KJM58Y6M
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: legatus, lsp, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region)
blocked by / blocks / follows / relates to: none

## Description
A rider [small add-on]: the same card that already carries a symbol's
comment, rendered in a second place (LSP hover). A follow-up for when
the first real wish for it appears; the card already holds everything
needed.

## Notes
(none)

## Original (Latin)
Hover commentarium ducens rider

Charta eadem quae symbolum commentarium fert; sedes reddendi altera
(hover LSP). Sequela cum primo desiderio vero - charta iam omnia
habet.

## Audit (2026-12-15)
verdict: still valid
evidence: _hover_tractare (officina/instrumenta/legatus.c:3120-3250)
  answers a symbol with its signature only (_signaturam_scribere, kind
  plaintext); the leading comment extents (commentarium_initium/finis)
  are used by the MCP symbolum/corpus paths (6208-6276, 6494-6515)
  but not by hover.
suggest: keep
