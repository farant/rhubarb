<!-- issue 00695 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar treats a `<<#` line inside a C comment or string as a transclusion, and never checks unused fragments

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: briar/fontes/briar_contextus.c
platforms: all
found by: R04-briar-crusta-tessera.md F5

## What is wrong

briar_contextus (fragments and transclusion in `.thistle` files)
reads each line of a C region on its own: any line whose first
non-blank characters are `<<#` is a transclusion `<<#x>>` or is refused
as malformed. It has no lexical state, so this holds even inside a
block comment or a continued string literal. This is by design (the
spec, §3.4, says the weave must run before silva, the C parser, sees
the text), but the rule is not written down for authors.

Second, only non-fragment regions are scanned; fragments are scanned
only when a root weaves them. So a malformed `<<#` line inside a
fragment nobody uses is never reported.

## Where

- `briar/fontes/briar_contextus.c:58-99` `briar_contextus_lineam_legere`
  (the line reader: skips blanks, compares `"<<#"`, returns -I for any
  other shape)
- `briar/fontes/briar_contextus.c:313-335` splits the region on '\n'
  and reports "transclusio malformata" for a -I line
- `briar/fontes/briar_contextus.c:436`
  `si (!_regio_c_est(r) || r->est_fragmentum) { perge; }` (fragments
  skipped as roots)

## Why it matters

A comment such as `/*` on one line and `<<#note>> is ...` on the next
would be refused, or silently woven if a fragment `note` exists. Small
surprise, but an author cannot predict it from the docs. An unused
fragment can carry a broken reference until the day it is first used.

## Suggested fix

Add one line under Laws in briar/CLAUDE.md (and the spec): "a line
beginning `<<#` in a C region is a reference even inside a comment or
string". Optionally also run the line reader over unused fragments so
malformed lines in them are reported (or reported as a warning by
`-partes`).

## How to verify

A fixture with `<<#x>>` alone on a line inside `/* ... */` should
behave as documented. A fixture with an unused fragment holding
`<<#bad extra` should be refused (if the second fix is taken).
