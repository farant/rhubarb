<!-- issue 00230 | source: tabularium 01M3F60V57AWSH7W99DBNZWFM6 | written 2026-12-15 -->
# silva: __attribute__ as a grammar form (an attribute node with parsed arguments), if foreign attribute semantics ever need modelling

slug: silva-attribute-as-grammar-form
tabularium id: 01M3F60V57AWSH7W99DBNZWFM6
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-26   last event: 2026-09-26
tags: silva-migratio, T17, attributum
within: c89 parser (region); formerly within "Phasis V: silva in
  materiam migrare" [Phase V: migrate silva into materia] (parked work,
  clausum = closed; that link is solutum = dissolved)
blocked by / blocks / follows / relates to: none

## Description
T17a (2026-09-25) treated __attribute__ as an empty internal macro of
the expander: accepted, searchable through <invocatio-vacua> [empty
invocation], but its link to the declaration is only POSITIONAL and its
arguments are not parsed. A grammar form (a reserved keyword per C89
7.1.3; productions in specifiers, after the declarator, after
struct/union/enum and '}') becomes useful ONLY if silva must model the
semantics of foreign attributes: class III (packed/aligned change sizeof
and offsets, cleanup changes flow, vector_size the type, overloadable
the names) - erasure there gives a FALSE model; class II (noreturn for
flow, format/sentinel/nonnull for contracts) if silva wants to judge
them. House code does not carry attributes (rule T17b), and clang holds
the attributes of foreign code - so not needed today. Signal to pull
it: a consumer that needs an attribute's semantics. Known cost: tables
to regenerate, the registry seal moves, new GLR conflicts. Decided by
Fran 2026-09-25: park it.

## Notes
(none)

## Original (Latin)
titulus: silva: __attribute__ ut forma grammaticae (nodus attributi cum argumentis parsatis) - si semantica attributorum alienorum umquam modulanda

corpus: T17a (2026-09-25) __attribute__ ut macrum internum vacuum expansoris tractavit: acceptum, quaeribile per <invocatio-vacua>, sed nexus ad declarationem POSITIONALIS solum et argumenta non parsata. Forma grammaticae (verbum clavis reservatum C89 7.1.3; productiones in specificatoribus, post declaratorem, post struct/union/enum et '}') utilis fit SOLUM si silva semanticam attributorum alienorum modulari debet: genus III (packed/aligned mutant sizeof et offsets, cleanup fluxum, vector_size typum, overloadable nomina) - erasio ibi modulum FALSUM dat; genus II (noreturn pro fluxu, format/sentinel/nonnull pro contractibus) si silva eos iudicare velit. Codex domus attributa non fert (regula T17b), clang attributa alienorum tenet - ergo hodie non opus. Signum trahendi: consumptor qui semanticam attributi poscit. Sumptus notus: tabulae regenerandae, sigillum registri movetur, conflictus GLR novi. Decisum Fran 2026-09-25: parcare.

## Audit (2026-12-15)
verdict: still valid
evidence: parked by Fran's decision (2026-09-25); decision
  01M3DT0NN676KQNKG18RKW1PMD 'T17 __attribute__: silva ACCIPIT...,
  examen ... FLAGRAT nisi excusatio' stands. No attribute production
  found in silva/grammatica/. No consumer asking for attribute
  semantics was looked for.
suggest: keep parked
