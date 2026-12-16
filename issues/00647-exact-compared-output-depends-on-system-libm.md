<!-- issue 00647 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Tests digest or byte-compare output that passes through the system math library

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure (that the dependence exists); likely (that a system
  update will one day turn a pin red)
area: probationes/ (pinned-digest tests); lib/tibia, lib/dithering_*,
  lib/auris, lib/sonitus, lib/statua_*, lib/plastica_specimen
platforms: all; a pin agrees across macOS (Apple libm), Ubuntu (glibc)
  and Windows (MSVC UCRT) only by observation, and can break on any one
  of them after a C library update, or on a fourth library (musl)
found by: X3-floats.md F1 (owner) and F4; also R08-lib-d-l.md F2 and
  F14, R11-lib-s-z.md F7, R10-lib-p-r.md F10, M09-math-ai.md F4,
  R05-gesta-oracula-oratio-musica.md F9 (related, see below)

This is a CLASS issue: one file for every instance. Further instances
found by other readers are appended at the end.

## What is wrong

Several tests compare floating-point results EXACTLY: they hash the
raw bytes of float samples or of pixels chosen by float comparisons,
or compare printed float text byte for byte, against a value pinned
in the test. The values on those paths are computed with the system
math library's sine, cosine, exponential, logarithm, power, arc
tangent and hyperbolic tangent (`sin`, `cos`, `exp`, `log`, `log10`,
`pow`, `atan2`, `tanh`).

The C standard does not require these functions to give the same
last bit on every system. Apple's libm, glibc, musl and Microsoft's
C runtime are each free to round them differently, and each may
change from one release to the next. Only `sqrt`, `fabs`, `floor` and
`ceil` are exact everywhere.

The house has no implementations of its own: a search of lib/ and
include/ finds none (the only "cosinus" is `extensio_cosinus`, an
exact algebraic number, not a float). Fran's own rule of 2026-10-05
asks for them: "Own implementations of sin, cos, exp, log: explicit
range reduction plus fixed polynomials"
(project-specs/mathematica-bibliothecae-visio.md, Determinism rules).

The four digested tests that once differed off the Mac were made to
agree by turning off fused multiply-add (`-ffp-contract=off`, set in
tools/vexilla.sh) and re-pinning on 2026-12-01/12; the Windows port
worklog (porta_windows.worklog.md:971-984) records them green on
Ubuntu and Windows. That is agreement observed on today's three
libraries, not agreement guaranteed.

## Where

Instances, each confirmed in the code at dd41b2c2e:

1. tibia (instrument voice): FNV-1a hash over the bytes of each f32
   sample, compared with pinned 64-bit numbers.
   - `probationes/probatio_tibia.c:503` `memcpy(b, &x, IV);` then
     the byte loop `h ^= (i64)b[j];`
   - `probationes/probatio_tibia.c:523-524`
     `CREDO_VERUM (_vestigium(tibia_praeparatum("aether"))`
     `== 853124671499037718ULL);`
   - libm on the path: `lib/tibia.c:227` `cos(w)`, `:230`
     `pow(10.0, ...)`, `:280-281` `(f32)sin(TIBIA_DUO_PI * portans ...
     * sin(TIBIA_DUO_PI * modulans))`, `:311` `exp(...)`, `:350`,
     `:495-498` `cs[ZEPHYRUM] = cos(w);` etc., `:555`, `:673`, `:719`,
     `:814`.
2. dithering, fast and classic pattern ditherers: blake2b-256 of the
   chosen palette indices compared with pinned hex strings
   (`CLASSICA_DIGESTA` and `VELOX_DIGESTA`).
   - `probationes/probatio_dithering_exemplaria_velox.c:63-75`
   - libm on the path: `lib/dithering_exemplaria_velox.c:463`
     `pondera[i + radius] = exp(...)`, `:735`
     `f64 psi = 0.5 * atan2(2.0 * c, a - b) + PI_VALOR / 2.0;`,
     `:1290` `f64 ct = cos(angulus_nuclei), sn = sin(angulus_nuclei);`,
     `:1298-1313` (exp, cos), `:1395` `tanh(1.5 * g[p] / ...)`;
     `lib/dithering_exemplaria.c:238, 355, 357` (exp), `:472` (atan2),
     `:791` (cos, sin), and `:946-947` where a libm result is the
     threshold of a decision:
     `indices[p] = (i8)(campus[p] > cos(PI_VALOR * ...) ? opt_a : opt_b);`
     A last-bit difference there flips a whole pixel.
3. auris (sound analysis): seven measurements per preset printed with
   `%.4g` and compared byte for byte with the pinned file
   probationes/fixa/auris/praeparata.tsv.
   - `probationes/probatio_auris.c:1117`
     `sprintf(ordo, "%s\t%.4g\t%.4g\t%.4g\t%.4g\t%.4g\t%s\t%.4g\n", ...`
   - `probationes/probatio_auris.c:1145`
     `CREDO_VERUM(chorda_aequalis(nostra, fixa));`
   - libm on the path: `lib/auris.c:88, 102` (log10), `:234`
     `logarithmi += log(p + 1e-20);`, `:240` `exp(...)`, `:761-762`
     (cos, the analysis window), `:796` (log); the sounds analysed come
     from lib/sonitus.c (pow, sin). The printing also goes through the
     system's printf, so a value near a rounding edge of the fourth
     digit can flip twice over (X3 F4).
4. statua_pictura (software rasteriser for statues): SHA-256 of the
   rendered RGBA compared with pinned digests.
   - `probationes/probatio_statua_pictura.c:638-641` `DIGESTUM_ILLUMINATI`,
     `DIGESTUM_PLANI`; `:1042-1043` `DIGESTUM_SCAENAE`
   - libm on the path: `lib/statua_pictura.c:690`
     `tangens = (f32)tan((f64)dimidium);`, `:691` `sin(...)`; joint
     poses through cos/sin in lib/statua_iunctio.c (R11 F7).
   - The test's own comment says a change that moves these digests
     must be judged by eye and re-pinned, which is the right reading of
     a red here.
5. plastica_specimen (statue footprint): not a digest, but exact
   integer counts of cells that float coordinates fall into through
   `floor`, after cos/sin/atan2 geometry in lib/plastica*.c.
   - `lib/plastica_specimen.c:114`
     `redde (s32)floor((f64)(coordinata / PLASTICA_CELLA_VESTIGII));`
   - `probationes/probatio_plastica_specimen.c:214`
     `CREDO_AEQUALIS_I32 (m.cellae_solidae, LXIV);`
   - Lower risk: a point must lie within a last bit of a cell edge
     (R10 F10, a guess; not seen failing).

Uses of libm that are NOT a defect, recorded so nobody re-files them:
- extensio, cyclotomia, surdus and cellae (the exact algebra modules)
  use libm doubles only as a first estimate or filter before an exact
  check, so their verdicts do not depend on libm (M09 F4). extensio
  seeds an interval for 2cos(2 pi/n) from libm `cos` rounded to 2^-20
  (`lib/extensio.c:1376-1389`); the endpoints could differ by one step
  between systems, which matters only if they are printed or hashed
  (R08 F14; not traced).
- probatio_plastica_textura pins an FNV digest, but its generator is
  integer-only ("arithmetica integra: eadem in omni machina").
- probatio_glyphae_ductae compares pixel masks, but its path uses
  `sqrt` only (lib/glyphae_ductae.c:1146), which is exact.

Related, not libm: the Clay layout oracle prints floats with `%g` and
compares the text with `diff -u`
(`oracula/clay/dispositio_oraculum.c:314`
`printf("nodus %d %g %g %g %g\n", ...)`; the fixture
oracula/clay/probationes/d1_pars.exspectata:3 holds
`nodus 2 70 2 30 5.28`). Here the hazard is a different compiler or
optimisation level of the outside Clay build, not the math library
(R05 F9). It is macOS-only today.

## Why it matters

A pinned digest that goes red after an operating-system or compiler
runtime update, with no change in the house, looks like a regression
and is not one. Someone will either waste time hunting for it or
re-pin without understanding, and a re-pin on one system turns the
others red. It also blocks adding a fourth target (musl, Android's
bionic, iOS) without re-pinning per platform. And the plan's
record-and-replay and cross-machine determinism goals (LIB 10.2.8,
ENV 54.5) rest on the same functions.

## Suggested fix

Either of these, or the first now and the second later:

1. Say what the pin means. In each test above, a comment that the pin
   holds on Apple libm, glibc and the MSVC UCRT as of 2026-12-14, and
   that a red after a system update is to be read as libm drift first.
   Have the failure message print the system and C library.
2. Remove the dependence. Write small house versions of sin, cos, exp,
   log and pow (explicit range reduction plus a fixed polynomial,
   using only + - * / and sqrt, so the result is the same wherever
   IEEE 754 double arithmetic is), as Fran's determinism rule asks,
   and use them in tibia, sonitus, auris, the dithering units and the
   statue rasteriser. Then re-pin once.

## How to verify

- Build and run probatio_tibia, probatio_dithering_exemplaria_velox,
  probatio_auris, probatio_statua_pictura and probatio_plastica_specimen
  under tools/linux/probatio.sh (glibc and, if available, musl) and
  tools/windows/probationes.sh, and compare with the Mac.
- With option 2 done: replace the system libm by a deliberately
  different one (for example, link against musl, or temporarily wrap
  `cos` to perturb the last bit) and check the pins still pass.
- `grep -nE '\b(sin|cos|tan|exp|log|log10|pow|atan2|tanh)\s*\(' ` over
  the lib files on each digested path should then find nothing.
