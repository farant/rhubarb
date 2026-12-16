<!-- issue 00019 | source: tabularium 01KXK33KKZ2WP7XJ5ZRCC4XAGM | written 2026-12-15 -->
# Default values for attributes

slug: attribute-default-values
tabularium id: 01KXK33KKZ2WP7XJ5ZRCC4XAGM
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, messis-2026-07
within: storage layer
blocked by / blocks / follows / relates to: none

## Description
Default values (default_value) in attribute schemas were left out of
K2 (divergence D5). How they should apply is unclear even in the TS
oracle [the TypeScript reference implementation being ported]: there
the value is stored but not applied through the reducer. Pulled in
when a real case appears.

## Notes
(none)

## Original (Latin)
Praedefinitum attributorum

Valores praedefiniti (default_value) in schematis attributorum omissi
ex K2 (divergentia D5) - semantica applicationis incerta etiam in
oraculo TS (conditur sed via reducer non applicatur). Trahitur cum
casus verus appareat.

## Audit (2026-12-15)
verdict: still valid
evidence: no default_value or default-attribute handling in
  gesta/fontes/*.c (grep for default_value, praedefinit,
  valor_ordinarius found nothing).
suggest: keep
