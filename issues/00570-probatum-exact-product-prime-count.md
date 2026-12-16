<!-- issue 00570 | source: tabularium 01M6FNZHWZC56PCHBTYBHCPHFS | written 2026-12-15 -->
# interpolatio PROBATUM: compare the exact product Magnus against 2^(limes+1) instead of a sum of floor(log2 p)

slug: probatum-exact-product-prime-count
tabularium id: 01M6FNZHWZC56PCHBTYBHCPHFS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-03   last event: 2026-11-03
tags: interpolatio, laqueus, celeritas

## Description
A finding of the interpolatio-verificatio design review (consiliarius-
verificatio, L2, 2026-11-02): the number of primes for PROBATUM (the
bound-certified mode) is computed by a sum of floor(log2 p); an exact
comparison of the product M_k (Magnus, the big-integer type) with
2^(limes+1) (2 to the bound plus one) saves one prime at 14x801 (M_22
= 682 bits > 663). A lever for PROBATUM, independent of VERIFICATUM
(the verified mode); it changes the fixed prime counts in the tests -
its own plan step later.

## Notes
(none)

## Original (Latin)
titulus: interpolatio PROBATUM: productum Magnus exactum contra 2^(limes+1) loco summae floor(log2 p)

corpus: Inventum recensionis designi interpolatio-verificatio (consiliarius-verificatio, L2, 2026-11-02): numerus primorum PROBATUM per summam floor(log2 p) computatur; comparatio exacta producti M_k (Magnus) cum 2^(limes+1) unum primum servat ad 14x801 (M_22 = 682 bita > 663). Lever probatum, independens a VERIFICATUM; numeros primorum fixos in probationibus mutat - gradus proprius plani postea.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/interpolatio.c:7 and :514-516, _primos_enumerare, still
  counts primes by the sum of floor(log2 p) against limes + 1; no
  exact Magnus product comparison.
suggest: keep
