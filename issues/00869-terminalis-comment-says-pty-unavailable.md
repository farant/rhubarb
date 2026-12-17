<!-- issue 00869 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# terminalis_posix.c says pty testing waits because posix_openpt is unknown; pseudoterminale exists

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/terminalis_posix.c (raw-mode terminal I/O)
platforms: POSIX
found by: inventory/out/L20.md, section terminalis (Notes)

## What is wrong
The file's head says its test is a human at a real terminal
(auscultator terminalis), and that testing through a pty waits for
step B4 "because the lexicon does not yet know posix_openpt". Since
then lib/pseudoterminale (POSIX pty) has been written and is used by
terminale and its tests, so the stated reason is gone; terminalis still
has no test file of its own.

## Where
- `lib/terminalis_posix.c:3-6` " ... Probatio = / * auscultator
  terminalis (oculi humani, terminal verum); probatio per / * pty in B4
  (lexicon posix_openpt nondum novit)."
- `probationes/probatio_pseudoterminale.c` (pty already driven in tests)

## Why it matters
The comment tells the next reader an automated test is impossible when
it is now straightforward; terminalis is used by four apps (pictor,
scriba, vicus and terminale terminal twins) and ludus_tessera.

## Suggested fix
Update the comment, and add a test that starts a small child on a pty
through pseudoterminale (the child's stdin and stdout are the slave,
which is what terminalis works on), enters raw mode with
`terminalis_intrare`, and checks read with timeout, write and size.

## How to verify
The comment no longer cites posix_openpt as missing; a
probatio_terminalis exists and runs in the POSIX gate.
