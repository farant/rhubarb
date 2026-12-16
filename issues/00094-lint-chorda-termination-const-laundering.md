<!-- issue 00094 | source: tabularium 01KYYXK3H2YE80HEY1ASWNZ877 | written 2026-12-15 -->
# examen: lint codes for chorda-to-C-string (termination) and const-laundering

slug: lint-chorda-termination-const-laundering
tabularium id: 01KYYXK3H2YE80HEY1ASWNZ877
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-01   last event: 2026-08-01
tags: examen, fluxus, lint, silva, chorda
within: none
blocked by / blocks / follows / relates to: none
signature: Opus 5

## Description
From a conversation with Fran, 2026-08-01 (after vitrea_servus):
"some day we will add a lint/examen layer for things like this, and
these will be good study examples."

TWO SHAPES, both flow shapes (so the Fluxus framework [the data-flow
analysis behind examen], codes 80-82, fits):

(I) CHORDA -> C STRING. A chorda's datum is NOT \0-terminated (the
chorda carries its length). If chorda.datum flows into a
'constans character*' [const char *] parameter (or to strlen / strstr
/ strcmp / %s), the read runs past the end. Live case in
vitrea_servus: CapsulaIndexum.via (a chorda into a blob embedded in
the TOC) had to be passed to capsula_legere / mimen_pro_via;
_litterae_ex_chorda makes a terminated copy. Without it the read would
have run into the neighbouring paths of the table. The code should
look for: chorda.datum -> a C-string parameter with no terminating
copy in between.

(II) CONST-LAUNDERING. A house idiom (_ch, gesta/fontes/
tabularium.c:345; now also lib/vitrea_servus.c) uses a union to turn
'constans character*' into 'i8*', because chorda.datum is non-const
and -Wcast-qual would otherwise complain. SAFE ONLY if nothing ever
writes through it. The invariant is checked by hand today (I did it
for the 5 sites in vitrea_servus; all pure reads). The code should look
for: a chorda born from laundering whose datum flows into a write
context.

NOTE: (II) is less urgent than (I), because string literals live in
non-writable memory: a write gives a crash, not silent corruption. (I),
however, SILENTLY reads what it should not.

Study examples ready: lib/vitrea_servus.c (both), gesta/fontes/
tabularium.c:345 (the original idiom).

## Notes
(none)

## Original (Latin)
titulus:

    examen: codex pro chorda-ad-litteras (terminatio) et lotione constantiae

corpus (exactly as stored):

Ex colloquio Franis 2026-08-01 (post vitrea_servus): "aliquando stratum lintandi/examinis pro talibus addemus, et haec bona exempla studiorum erunt."

DUAE FORMAE, ambae fluxus-formae (ergo Fluxus framework, codices 80-82, aptus):

(I) CHORDA -> LITTERAE. chorda datum NON \0-terminatum est (mensura portat longitudinem). Si chorda.datum in parametrum 'constans character*' fluit (aut ad strlen/strstr/strcmp/%s), lectio ultra finem it. Casus vivus in vitrea_servus: CapsulaIndexum.via (chorda in molem TOC embeditam) ad capsula_legere/mimen_pro_via traducenda erat - _litterae_ex_chorda copiam terminatam facit. Sine ea, lectio in vias vicinas tabulae iret. Codex quaerat: chorda.datum -> parametrum litterarum C sine copia terminante interposita.

(II) LOTIO CONSTANTIAE. Mos domus (_ch, gesta/fontes/tabularium.c:345; nunc etiam lib/vitrea_servus.c) unione utitur ut 'constans character*' in 'i8*' vertat, quia chorda.datum non-constans est et -Wcast-qual aliter clamat. TUTUM SOLUM si nihil per eum umquam scribit. Invariantia hodie manu verificatur (feci pro V sedibus vitreae_servi; omnes lectio pura). Codex quaerat: chorda ex lotione nata cuius datum in contextum scripturae fluit.

NOTA: (II) minus urget quam (I) quia litterae in memoria non-scribibili vivunt - scriptura ruinam dat, non corruptionem tacitam. (I) autem TACITE legit quod non debet.

Exempla studiorum parata: lib/vitrea_servus.c (utrumque), gesta/fontes/tabularium.c:345 (mos originalis).

## Audit (2026-12-15)
verdict: still valid
evidence: No examen code for chorda-to-C-string termination or const-laundering in the code list (silva/fontes/silva_c89_semantica.h, EXAMEN_CODEX_*). The study examples remain: _litterae_ex_chorda in lib/vitrea_servus.c (2 hits), _ch at gesta/fontes/tabularium.c:444 (the ticket's :345 has moved).
suggest: keep (update the line number to :444)
