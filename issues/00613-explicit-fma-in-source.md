<!-- issue 00613 | source: tabularium 01M8SRTRGMZME87ZTEGWW0HEAA | written 2026-12-15 -->
# Explicit fma: floating-point fusion written in the source, not chosen by the compiler

slug: explicit-fma-in-source
tabularium id: 01M8SRTRGMZME87ZTEGWW0HEAA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-01   last event: 2026-12-01
tags: officina, m5b, vexilla, fluitans
within:
  - officina M5b section II: root suites still red under the cursor (261 of 476) - class table from section I's REPORT (clausum: closed)
  - officina M5b section III: native code calls interpreted code (qsort first) - what stays red after section II (parcatum: parked)
blocked by / blocks / follows / relates to: none

## Description
Officina M5b II.3 (2026-12-01): -ffp-contract=off in
tools/vexilla.sh [the shared compiler flags] - clang no longer fuses
'a * b + c'; the interpreter, the native back end and clang compute
the same thing. Cost measured (one run): ~5-7% in the heaviest
floating-point loops (cellae, dithering_exemplaria_velox).

IF a real workload feels it: the function 'fma(a, b, c)' (C99; in the
lexicon as a house extension) written BY HAND in hot loops - clang
compiles it to one instruction (fmadd on arm64) even under
-ffp-contract=off; the interpreter provides it as a builtin with the
same bits; the native back end emits fmadd. Rule: an optimisation
that changes the RESULT should be visible in the source. Not to be
built before measuring a real workload.

Related (a library policy, not this wanted item): decisions that are
fixed bit for bit (dithering thresholds, glyph rasterisation) should
be made in integers. Also: lib/glyphae_ductae.c viam_pingere [path
painting] - pixels exactly on the threshold are governed by the luck
of rounding (╲ 6x8 row I still '##', ╱ now clean); a robust
comparison (threshold minus epsilon) would clean both.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: fma explicitum: fusio fluitans in fonte scripta, non a compilatore electa

corpus: Officina M5b II.3 (2026-12-01): -ffp-contract=off in tools/vexilla.sh - clang 'a * b + c' iam non fundit; interpres, dorsum nativum et clang idem computant. Pretium mensum (cursus unus): ~5-7% in ansis fluitantibus gravissimis (cellae, dithering_exemplaria_velox). SI onus verum id sentit: functio 'fma(a, b, c)' (C99; in lexicon ut extensio domus) in ansis calidis MANU scripta - clang eam etiam sub -ffp-contract=off in instructum unum (fmadd arm64) compilat; interpres eam ut aedificatum cum eisdem bitis praebet; dorsum nativum fmadd emittit. Regula: optimizatio quae FRUCTUM mutat in fonte visibilis sit. Non aedificandum ante mensuram oneris veri. Cognatum (consilium bibliothecae, non huius desiderati): decisiones quae bit-pro-bito fixae sunt (limina dithering, rasterizatio glypharum) in integris facere. Item: lib/glyphae_ductae.c viam_pingere - pixela in ipso limine sorte rotundationis reguntur (╲ 6x8 ordine I adhuc '##', ╱ iam mundum); comparatio robusta (limen minus epsilon) utrumque mundaret.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/vexilla.sh:21,50 still carries -ffp-contract=off. No
  fma builtin found in officina/fontes/officina_machinula.c or in the
  silva lexicon headers, and no fma( call in lib/*.c. The related
  glyph note also still holds: lib/glyphae_ductae.c viam_pingere
  (1150-1180) still tests `minima < crassitudo / 2.0` strictly, no
  epsilon. The section II REPORT (officina/phase-log.md:7221-7341)
  lists this wish among the "named limits left open".
suggest: keep
