# mathematica worklog

## 2026-12-28 - first version

Why: the world generators and the coming physics must give the same
bits on Windows, Mac and Linux. The C library's sin, cos, atan2, pow
and exp do not: over a million random angles in one turn, compared with
this module, the f64 sine differs in 1.7 % (Windows UCRT), 3.0 % (glibc
2.39) and 4.2 % (Mac) of the results. What differs in lib/castella.c is
in lib/mundi_vestigia.worklog.md.

How: only + - * / and integers, with the float flags of issue 00650.
- Sine and cosine: k * pi/2 taken off in four parts (exact below 2^20
  quarter turns); beyond that Payne-Hanek with 192 bits of 2/pi in
  integers. Then Taylor series.
- Arctangent: nearest k/16 from a table of pairs, remainder by series.
- Logarithm: atanh series in pairs of f64 (about 2^-70 relative), so
  that pow keeps its last bit after multiplying by up to 745.
- No sqrt is needed, and no fma, ever: both would tempt a compiler to
  differ.

Accuracy, against exact rational arithmetic in Python, 12,000 inputs per
function (small, huge, near multiples of pi/2, random bit patterns):
worst error in units of the last place: sine 0.73, cosine 0.70,
arctangent 0.5000, exp 0.60, log 0.5000, pow 0.60. 0.5 is the best
possible.

Bits: 2,000,000 rounds of random input give one hash on gcc and clang at
-O0, -O2 and -O3. The suite pins a smaller hash.

tan and acos are not here. Only stereometria (projection, slerp) and
statua_pictura use them, for drawing. If a generator needs them: tan =
sine / cosine, acos(d) = arctangent(sqrt((1 - d) * (1 + d)), d).
