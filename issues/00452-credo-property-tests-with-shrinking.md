<!-- issue 00452 | source: tabularium 01M5B3DH33TYE4CPJPRMQSEVQ1 | written 2026-12-15 -->
# credo III (2): property-based tests with shrinking

slug: credo-property-tests-with-shrinking
tabularium id: 01M5B3DH33TYE4CPJPRMQSEVQ1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, proprietates, fuzzing
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)

## Description

Properties with shrinking (as in QuickCheck / Hypothesis / proptest):
CREDO_PROPRIETAS(generator, property, n) over sors [the house random
number library], with a named seed, and a failing case shrunk to a
minimum.

The greatest yield, and the greatest design work. In the audit of
2026-10-18 a large part of the confirmed bugs were i32 overflows,
boundary lengths and lost round trips (chorda [strings], base64, url,
uri, stml pretty, plist, friatio [hashing]) - exactly what properties
find: decode(encode(x)) == x, pretty(pretty(x)) == pretty(x),
parsare(emittere(t)) == t [parse(emit(t)) == t]. Generators over sors
(house); shrinking is the real labour and is what makes failures
readable. Output: the seed + the shrunk case in the SECTIO [section]
line of the report; found cases go into a fixed corpus (cf. fuzzing in
01M4ENBMATW0) to run as an ordinary suite for ever. Related:
01M1FAE2QEP8 (materia's totality gate).

## Notes

(none)

## Original (Latin)

titulus: credo III (2): proprietates cum contractione (QuickCheck/Hypothesis/proptest) - CREDO_PROPRIETAS(generator, proprietas, n) super sors, semen nominatum, casus fractus ad minimum contractus

corpus: Fructus maximus, consilium maximum. Audit 2026-10-18 pars magna vitiorum confirmatorum = involutiones i32, longitudines limitis, rotundationes amissae (chorda, base64, url, uri, stml pretty, plist, friatio) - id ipsum quod proprietates inveniunt: decode(encode(x)) == x, pretty(pretty(x)) == pretty(x), parsare(emittere(t)) == t. Generatores super sors (domus); contractio (shrinking) = labor verus et quod fracturas legibiles facit. Exitus: semen + casus contractus in plagula SECTIO; casus inventi in corpus fixum (cf. fuzzing in 01M4ENBMATW0) ut suita ordinaria in perpetuum. Cognatum: 01M1FAE2QEP8 (porta totalitatis materiae).

## Audit (2026-12-15)
verdict: still valid
evidence: no CREDO_PROPRIETAS or any property/shrinking API in
  include/credo.h or lib/credo.c (grep 'PROPRIETAS'). include/sors.h
  exists. The decision titled 'contractio: AVIDUS manet methodus
  ordinaria' (2026-10-27) is about tensor contraction (contractio.h),
  not test shrinking.
suggest: keep
