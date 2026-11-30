# fourier worklog

## 2026-11-16 — T1-T2 (auris plan)

Header (T1, 184fea2ce) and implementation (T2). `magnitudo` is the
latina.h `sizeof` macro: examen rejects it as a parameter or field, so
the transform length is `longitudo` everywhere (`fourier_longitudo`,
`FOURIER_LONGITUDO_*`).

**Algorithm.** Real N-point transform via one complex M = N/2 FFT:
the even/odd samples ARE the interleaved complex series (z[m] =
x[2m] + i x[2m+1] is x itself in memory), radix-2 in place with a
precomputed bit-reversal table, then the split pass (Ze, Zo, X[k],
X[M-k] per pair). The inverse rebuilds Z from X directly into the
caller's output buffer (interleaved = x[2m], x[2m+1]), runs the
conjugate FFT there and scales by 1/M. One twiddle table W^k, k =
0..M, computed in double and stored f32; the complex FFT reads W_M^j
= W^(2j). The plan carries a scratch buffer (`opus`) written through
a const plan pointer (pointee not const) - fine without threads; two
interleaved calls on ONE plan are not reentrant.

**Precision (spec AUDIENDA closed).** All N 2..4096 within
1e-5·N·max|x| of a double DFT; round trip N = 65 536: max error
5.4e-7 (f32 is ample).

**Tests.** probatio_fourier: 6 sections, 150 checks, first run
green. Plants (silva.planta, all red in their own section, restored
byte-identical): twiddle sign flipped (directa vs DFT :153), inverse
unscaled (:213), Hann coherent gain forced 1.0 (:317), cursor
reading L only (L = -R test, :382).

**Lint.** `fourier`, `hann` glossary entries (proper names);
single-letter-pair locals (ar/br...) refused - pair halves are
`prius_*` / `post_*`.
