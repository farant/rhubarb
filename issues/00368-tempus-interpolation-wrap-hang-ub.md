<!-- issue 00368 | source: tabularium 01M56KR4Z9EZ1FP9RTWYF9XN7Q | written 2026-12-15 -->
# tempus: interpolare_angulum gives a difference in (-3pi,-pi); interpolare_colorem UB; circumvolvere hangs; exspectare_quadrum converts f64 outside i32

slug: tempus-interpolation-wrap-hang-ub
tabularium id: 01M56KR4Z9EZ1FP9RTWYF9XN7Q
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, tempus, ub, critica
anchored to: lib/tempus.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] interpolare_angulum [interpolate an angle]: (f32)fmod(b-a+pi,
2pi) keeps the sign of the dividend, so the difference falls in
(-3pi,-pi): the midpoint of (3,-3) = 0 (lib/tempus.c:605).
build/sonda/tempus_angulum.c.

[high] interpolare_colorem [interpolate a colour]: an i8 is promoted to
int before << 24 (UB, tempus.c:667); t outside [0,1] converts the value
510 into unsigned char and contaminates the neighbouring channels
(662-667). build/sonda/tempus_colorem.c.

[high] circumvolvere [wrap a value into a range]: width 0, negative,
f32 absorption (1e8 - 1 == 1e8), inf -> the loop never moves, it hangs
(771-778). build/sonda/tempus_circumvolvere.c.

[high] tempus_exspectare_quadrum [wait for the frame]:
(i32)((remanens-0.002)*1000.0) converts an out-of-range f64 into
unsigned (184/187). build/sonda/tempus_exspectare.c.

Also probatio_tempus.c (lines 180-276) converts negative f32 into
unsigned - UB in the suite itself (sanitizer).

## Notes
(none)

## Original (Latin)
titulus: tempus: interpolare_angulum differentiam in (-3pi,-pi) dat; interpolare_colorem UB (shift, conversio); circumvolvere pendet (latitudo 0/negativa/inf); exspectare_quadrum conversio f64 extra i32

corpus: [critical] interpolare_angulum: (f32)fmod(b-a+pi, 2pi) signum dividendi servat, differentia in (-3pi,-pi) cadit: medium (3,-3) = 0 (lib/tempus.c:605). build/sonda/tempus_angulum.c.
[high] interpolare_colorem: i8 ad int promotum ante << XXIV (UB, tempus.c:667); t extra [0,1] valorem 510 in unsigned char convertit et canales vicinos inficit (662-667). build/sonda/tempus_colorem.c.
[high] circumvolvere: latitudo 0, negativa, absorptio f32 (1e8 - 1 == 1e8), inf -> cyclus numquam movet, pendet (771-778). build/sonda/tempus_circumvolvere.c.
[high] tempus_exspectare_quadrum: (i32)((remanens-0.002)*1000.0) f64 extra limites in unsigned convertit (184/187). build/sonda/tempus_exspectare.c.
Etiam probatio_tempus.c (lineae 180-276) f32 negativa in unsigned convertit - UB in suita ipsa (sanitator).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tempus.c:605 still `differentia = (f32)fmod(b - a +
  M_PI, 2.0 * M_PI) - (f32)M_PI;` with no correction for a negative
  fmod; :667 still `(a << XXIV) | ...`; circumvolvere (about :765-780)
  still loops `dum (valor < minimum) valor += amplitudo;` with no
  guard for a zero, negative or infinite width. exspectare_quadrum and
  probatio_tempus.c not re-read. Not run.
suggest: keep (update probe paths to probationes/fixa/sondae_auditus/)
