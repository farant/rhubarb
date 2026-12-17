<!-- issue 00770 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# hospes leaves about 52 silva.h functions uncalled despite its every-declaration-called rule

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: silva/instrumenta/principalia/hospes.c, silva/amalgama/silva.h
platforms: all
found by: inventory/out/D02.md (hospes Notes; Unit summary item 5);
  D01.md (amalgama Notes)

## What is wrong

silva.h, the public header of the silva amalgam, is written by hand
and must agree with the definitions in the generated silva.c. C links
without name mangling, so a header whose parameter or return types
differ from the definition still links, and the call is undefined
behaviour. hospes.c (a vanilla-C89 program that includes only silva.h
and is built against the amalgam by amalgamare.sh) is, by its own
comment, "the ONLY gate that can catch a declaration/definition type
mismatch", and it states a standing rule: "every function silva.h
gains, gets a call here in the same change".

Of 153 functions declared in silva.h, 55 names never appear in
hospes.c; three of those are reached through alias macros
(`silva_valor_lista_numerus`, `silva_valor_lista_obtinere`,
`silva_nodus_liberi`), leaving about 52 with no call and so no check.
They include whole surfaces consumers use: the token trivia accessors
(`silva_token_ante`, `silva_token_post` and their `_addere`,
`_numerus`, `_vacare`; `silva_token_longitudo`, `_standard`,
`_scissurae`, `_initium_lineae` and their setters), the context and
macro setup (`silva_contextus_praebere`, `silva_contextus_lexicon_addere`,
`silva_fons_addere`, `silva_macro_addere`, `silva_macro_functio_addere`,
`silva_parsare_cum_contextu`), the writers (`silva_scribere_nodum`,
`silva_scribere_valorem`, `silva_mortes_scribere`), the oracle
(`silva_oraculum_typum_addere`, `_novit`), the query registry
(`silva_quaestio_registrum_creare`, `silva_quaestio_registrare`,
`silva_quaestio_compilare_cum_registro`), the STML arbor helpers
(`silva_arbor_*` six functions), and the c89 semantic entry points
(`silva_c89_semantica_analysare_clausa`,
`silva_c89_semantica_debita_applicare`, `silva_c89_typos_registrare`,
`silva_c89_politicam_imponere`, `silva_c89_resolutor`).

Some of these may predate the rule (it is headed "ADDITIONES I"), so
the breach may be of the gate's reach rather than of the rule; either
way these declarations are unchecked.

## Where

- `silva/instrumenta/principalia/hospes.c:183-187`
  `/* --- ADDITIONES I: every new silva.h declaration is CALLED -`
  ` * the ONLY gate that can catch a declaration/definition type`
  ` * mismatch (C links without mangling; the standalone compile`
  ` * never sees silva.h). STANDING RULE: every function silva.h`
  ` * gains, gets a call here in the same change. --- */`
- `silva/amalgama/silva.h` (e.g. `:340-341` `SilvaToken*` /
  `silva_token_ante (`, `:699-700` `unsigned int` /
  `silva_recanonicare (`, `:894` `silva_parsare_cum_contextu (`,
  `:1069` `silva_scribere_nodum (`)

Method: every name matching a declaration `silva_* (` in silva.h,
grepped as a whole word in hospes.c.

## Why it matters

briar, officina (legatus) and saltuarius build against the amalgam
through silva.h. A drifted prototype in any of the 52 is invisible to
every gate and shows up as wrong values or a crash in a consumer, on
some ABIs only (argument width mismatches are often harmless on arm64
and not on x86-64 or Windows).

## Suggested fix

Add one call per missing function to hospes.c, as its rule asks (by
hospes's own account a call is what lets the gate see a mismatch;
how exactly it does so across two translation units was not traced
in this reading, so check that before relying on it). Better, make the check mechanical: a small step in
amalgamare.sh that lists silva.h's declarations and fails when one
is not named in hospes.c, or generates a type-checking table of
function pointers (`T (*p)(args) = silva_x;`) compiled with silva.c's
definitions in view.

## How to verify

Rerun the grep above: no silva.h function name missing from hospes.c
(or from the generated table). Then deliberately change one prototype
in silva.h and confirm amalgamare.sh fails.
