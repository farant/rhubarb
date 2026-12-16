<!-- issue 00745 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The committed tessera amalgam is a Mac build, and regenerating it on Ubuntu rewrites it

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: tessera/amalgama/tessera.c and its amalgamator
platforms: Linux (and any non-Mac host that runs the gate)
found by: R04-briar-crusta-tessera.md F12

## What is wrong

`tessera/amalgama/tessera.c` is a generated single-file build that is
committed. The message of commit 9f390c9fb (2026-12-14) records, under
RESTAT ("remaining"): "cursus portae in Ubuntu
tessera/amalgama/tessera.c in arbore ex variantibus Linux rescribit
(amalgamata commissa aedificia Mac sunt)", that is, a gate run on
Ubuntu rewrites the file in the working tree from Linux variants,
because the committed amalgams are Mac builds. So the generated file
depends on which host generated it. What differs was not found:
`tessera/instrumenta/principalia/fontes_generata.h` lists no platform
variants for tessera. No tessera source or vendored header has changed
since that commit, so the committed copy is current for the Mac.

## Where

- `tessera/amalgama/tessera.c` (last changed in 9f390c9fb)
- commit 9f390c9fb message, RESTAT paragraph (quoted above)

## Why it matters

A gate run on Linux leaves the tree dirty, and a commit made there
would flip the file to the Linux variant, after which the Mac run flips
it back. Any check that compares the committed amalgam with a fresh
one ("amalgamare VERIFICATUM") can only pass on the host that made it.

## Suggested fix

First find out what the Ubuntu run changes (diff the regenerated file
against the committed one). Then either make the amalgam
host-independent (emit all variants under `#if` guards), or state in
tessera/CLAUDE.md that the committed copy is the Mac one and make the
Linux gate generate to a temporary path.

## How to verify

Regenerate the amalgam on Ubuntu and on the Mac at the same commit;
`git status` should be clean on both.
