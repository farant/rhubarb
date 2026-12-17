<!-- issue 00551 | source: tabularium 01M600Y21F69SGYV7DNQ8JVE89 | written 2026-12-15 -->
# auditio: accept several -liber books (a study song beside the house book without copying carmina.stml)

slug: auditio-accept-multiple-song-books
tabularium id: 01M600Y21F69SGYV7DNQ8JVE89
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: auditio, instrumenta
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
The studies (laudes, peregrinatio, lamentatio) made a copy of
carmina.stml (the house song book) with the added song in the
scratchpad. A repeatable -liber flag, or an added book, would read the
house's figures and styles.

## Notes
(none)

## Original (Latin)
titulus: auditio: -liber plures (carmen studii iuxta librum domus sine copia carmina.stml)

corpus: Studia (laudes, peregrinatio, lamentatio) copiam carmina.stml cum carmine addito in scratchpad fecerunt; -liber iteratum aut liber additus figuras et stylos domus legeret.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c:2453-2457 takes -liber as one value
  (liber = argv[++k]); a second -liber replaces the first.
suggest: keep
