<!-- issue 00881 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# vim doc page says the clipboard holds 32 lines; it holds 128 lines of 256 bytes since 2026-10-22

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/vim.html
platforms: documentation
found by: inventory/out/L22.md, section vim (Notes); unit summary finding 4

## What is wrong
The vim doc page describes "a clipboard of up to 32 lines shared
between editors". On 2026-10-22 the clipboard grew from 68 x 32 to
256 x 128 (wider scriba sheets). The page also says the undo stack
covers "dd, o, O, p, P, dG"; tabularium ticket
01M5AJYAAEQ6RVVY1S5YDY1V3S ("vim: three medium and one low-severity
finding") records that o, O and dG push no undo entry, so that list is
the header's promise, not the behaviour.

## Where
- `docs/bibliothecae/vim.html:16` "...a clipboard of up to 32 lines
  shared between editors, and an undo stack of 32 operations that
  covers line operations only (dd, o, O, p, P, dG)..."
- `include/vim.h:75` `/* 2026-10-22: 68 x 32 -> 256 x 128 ...`,
  `:78` `#define VIM_CLIPBOARD_LINEAE_MAXIMAE  CXXVIII /* 128 lineae maxime */`

## Why it matters
Small; a reader sizing a yank from the page gets a quarter of the real
limit.

## Suggested fix
Regenerate the page; state 128 lines of 256 bytes, and correct the
undo list when the ticket above is settled.

## How to verify
Read the page against `include/vim.h:75-80`.
