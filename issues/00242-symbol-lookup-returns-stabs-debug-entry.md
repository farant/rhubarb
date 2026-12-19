<!-- issue 00242 | source: tabularium 01M3NFJCP2JMV2ES0KBY6471MW | written 2026-12-15 -->
# symbola: symbolum_invenire returns the STABS debug entry first in a -g binary (_main comes back as 'debug', not a function)

slug: symbol-lookup-returns-stabs-debug-entry
tabularium id: 01M3NFJCP2JMV2ES0KBY6471MW
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: symbola, macho, stabs, debug
within: (none)
blocked by / blocks / follows / relates to: (none)
anchored to: lib/symbola.c

## Description
Found 2026-09-28 (quaestio …QY4, part A2, commit 08bf3cf0). A Mach-O
executable linked with -g (the house vexilla [compiler flags] carry -g)
keeps STABS debug-map entries in the symbol table: SO, OSO (absolute .o
path of the building machine), BNSYM/FUN _main/ENSYM.
`symbolum_invenire(tabula, "_main")` [find symbol] returns the FIRST
name match, which is the N_FUN stab: `symbolum_est_functio` FALSE,
`est_externum` FALSE, `est_debug` TRUE - `probatio_symbola` went red on
regenerated fixtures until `generare.sh` added -g0. Question: should
name lookup skip N_STAB entries (or prefer the non-debug symbol when
both exist)? Today any tool inspecting a house debug build by name gets
the stab. Low risk to change (lib/symbola), but decide the contract
first: 'first match' vs 'defined symbol'. Test: a -g build of
probationes/fixa/macho/cum_functione.c.

## Notes
(none)

## Original (Latin)
titulus: symbola: symbolum_invenire STABS debug primum reddit in binario -g (_main 'debug', non functio)

corpus: Found 2026-09-28 (quaestio …QY4, part A2, commit 08bf3cf0). A Mach-O executable linked with -g (house vexilla carry -g) keeps STABS debug-map entries in the symbol table: SO, OSO (absolute .o path of the building machine), BNSYM/FUN _main/ENSYM. symbolum_invenire(tabula, "_main") returns the FIRST name match, which is the N_FUN stab: symbolum_est_functio FALSE, est_externum FALSE, est_debug TRUE - probatio_symbola went red on regenerated fixtures until generare.sh added -g0. Question: should name lookup skip N_STAB entries (or prefer the non-debug symbol when both exist)? Today any tool inspecting a house debug build by name gets the stab. Low risk to change (lib/symbola), but decide the contract first: 'first match' vs 'defined symbol'. Test: a -g build of probationes/fixa/macho/cum_functione.c.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/symbola.c:340-353 symbolum_invenire still returns the first name match by strcmp, with no N_STAB skip.
suggest: keep (Fran to decide the contract)
