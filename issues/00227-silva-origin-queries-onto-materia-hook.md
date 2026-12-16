<!-- issue 00227 | source: tabularium 01M3BHHJQAMWF4X8E68D6A1NRP | written 2026-12-15 -->
# Five silva origin queries to move onto MateriaOrigoUncus + materia_tractus (a C89 hook in silva_frons)

slug: silva-origin-queries-onto-materia-hook
tabularium id: 01M3BHHJQAMWF4X8E68D6A1NRP
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-25   last event: 2026-09-25
tags: silva-migratio, materia, phasis-V
within: c89 parser (region); formerly within "Phasis V: silva in
  materiam migrare" [Phase V: migrate silva into materia] (parked work,
  clausum = closed; that link is solutum = dissolved)
blocked by / blocks / follows / relates to: none

## Description
[silva = the C89 parser; materia = the shared parser substrate.]

T8 measurement (2026-09-25): after T8, silva_nodus.c holds only five
families (extensionem, extensionem_lineis, est_fons_purus,
geometria_fida, commentarium_ducens) [extent, extent in lines, is pure
source, trustworthy geometry, leading comment], walking the origin
chain through silva_token_radix, already over MateriaNodus via the
facade. materia has a hook for exactly this
(MateriaOrigoUncus.sedes_quaerere; materia_tractus_nodi). NOT unified
in T8 because the semantics differ and it would change consumers:
(1) materia's end = sedes + valor.mensura, silva's = byte_offset +
longitudo (a token with a line continuation has source bytes that the
value lacks - T7 measurement); (2) silva's extensio_lineis is a
'single-line approximation' (column + length), materia walks lines
through the value; (3) est_fons_purus / geometria_fida /
commentarium_ducens have no counterpart in materia. Consumers: legatus
(LSP ranges), officina, briar (silva_nodus_extensionem). Way: fill a
C89 hook in silva_frons, then test each family against the oracle
(mismatches named if ranges change). Candidate for step V (after T13),
not T12.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: quinque quaestiones originis silvae super MateriaOrigoUncus + materia_tractus (uncus C89 in silva_frons)

corpus: T8 mensura (2026-09-25): silva_nodus.c post T8 solas quinque familias tenet (extensionem, extensionem_lineis, est_fons_purus, geometria_fida, commentarium_ducens), catenam originis per silva_token_radix ambulantes, iam super MateriaNodus per faciem. materia uncum pro hoc ipso habet (MateriaOrigoUncus.sedes_quaerere; materia_tractus_nodi). NON unificatae in T8 quia semantica differt et consumptores mutaret: (1) finis materiae = sedes + valor.mensura, silvae = byte_offset + longitudo (lexema cum continuatione lineae octetos fontis habet quos valor caret - T7 mensura); (2) extensio_lineis silvae 'approximatio uni-linearis' (columna + longitudo), materia lineas per valorem ambulat; (3) est_fons_purus / geometria_fida / commentarium_ducens nullum par in materia habent. Consumptores: legatus (LSP intervalla), officina, briar (silva_nodus_extensionem). Via: uncus C89 in silva_frons implere, dein quaeque familia contra oraculum (dispares nominati si intervalla mutantur). Candidatum gradus V (post T13), non T12.

## Audit (2026-12-15)
verdict: partly done
evidence: the C89 hook is filled: silva/fontes/silva_frons.c:43 holds
  a MateriaOrigoUncus uncus_silvae and :1145 sets its sedes_quaerere
  to _silvae_sedes_quaerere (:312, a T14 change per its comment). But
  silva/fontes/silva_nodus.c still holds the families
  (silva_nodus_extensionem :17, _extensionem_lineis :183,
  _est_fons_purus :264, _geometria_fida :446, silva_commentarium_ducens
  :552) walking silva_token_radix directly (:51, :115, :325, :499).
suggest: rewrite (the hook step is done; what remains is moving the
  five families onto it, checked against the oracle)
