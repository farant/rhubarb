<!-- issue 00489 | source: tabularium 01M5KNHX40PBH1TD53Z2SK5CGD | written 2026-12-15 -->
# android-gradus: minor defects from the whole-branch review (2026-10-23) - hardening the tablet runner and machine identity

slug: android-gradus-deferred-review-minors
tabularium id: 01M5KNHX40PBH1TD53Z2SK5CGD
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: android, gradus, recensio, roboratio
within: none
blocked by / blocks / follows / relates to: none

## Description
Deferred minors from the android-gradus [running the house test
suites on Android] whole-branch review (self-review + reviewer
subagent; report in scratchpad recensio_android.md). Fixed in the fix
pass: I1 device loss, I2 machina on device, real Ctrl-C (tee),
concurrent runs (host lock), identity fsync. DEFERRED:

- `_basis_temporaria` (lib/volumen.c) silently truncates a TMPDIR
  longer than 511 bytes (the truncated path may name another
  directory) -> should refuse; probatio_volumen saves TMPDIR only if
  < 512 bytes (not restored otherwise).
- `aedilis --varians "android, posix"`: a whitespace element is
  accepted -> link error later instead of a named refusal.
- runner: no per-suite timeout; `adb shell` without `</dev/null`;
  suite names validated lazily (a typo in the 5th name discards 4
  results) and interpolated into the device shell string;
  vexilla_radices failure under `set -u` exits 127, not 2; `-servare`
  does not print the HOME/TMPDIR line to rerun by hand; `-purgare
  <suites>` ignores the suites, and the usage check comes after the
  device preflight; `adb devices` parsing could count only known
  states; a cd/chmod failure in the remote chain counts as a test
  failure.
- machina_identitas_ex_plagula: every READ takes the O_RDWR|O_CREAT
  lock (a read-only HOME with a valid identity -> empty identity; a
  .sera [lock] file created per call) -> read first, lock only to
  create.
- docs: machina.h's empty-identity reasons omit lock timeout / long
  path; machina_posix.c's header says "POSIX + Darwin".
- the armeabi-v7a path has never been run on hardware; BearSSL vendor
  flags for Android are open.
- probatio_volumen_rivi.c:47 hardcodes /tmp (port when named).

## Notes
(none)

## Original (Latin)
titulus: android-gradus: vitia minora ex recensione totius rami (2026-10-23) - roborationes cursoris tabulae et identitatis

corpus: Deferred minors from the android-gradus whole-branch review (self-review + reviewer subagent, report scratchpad recensio_android.md). Fixed in the fix pass: I1 device loss, I2 machina on device, real Ctrl-C (tee), concurrent runs (host lock), identity fsync. DEFERRED:
- _basis_temporaria (lib/volumen.c) silently truncates TMPDIR > 511 bytes (truncated path may name another dir) -> refuse; probatio_volumen saves TMPDIR only if < 512 bytes (not restored otherwise).
- aedilis --varians "android, posix": whitespace element accepted -> link error later instead of named refusal.
- runner: no per-suite timeout; adb shell without </dev/null; suite names validated lazily (typo in 5th name discards 4 results) and interpolated into the device shell string; vexilla_radices failure under set -u exits 127 not 2; -servare does not print the HOME/TMPDIR line to rerun by hand; -purgare <suites> ignores suites, usage check after device preflight; adb devices parsing could count only known states; cd/chmod failure in the remote chain counts as test failure.
- machina_identitas_ex_plagula: every READ takes the O_RDWR|O_CREAT lock (read-only HOME with a valid identity -> empty identity; .sera file created per call) -> read first, lock only to create.
- docs: machina.h empty-identity reasons omit lock timeout / long path; machina_posix.c header says "POSIX + Darwin".
- armeabi-v7a path never run on hardware; BearSSL vendor flags for Android open.
- probatio_volumen_rivi.c:47 hardcodes /tmp (port when named).

## Audit (2026-12-15)
verdict: still valid (sampled)
evidence: lib/volumen.c:464-466 still clamps `n` to DXI (511) and
  copies the truncated TMPDIR; lib/machina.c (machina_identitas_ex_
  plagula, ~line 121) still takes the `.sera` lock via
  filum_seram_capere before any read; lib/machina_posix.c:2 still says
  "(POSIX + Darwin)"; probationes/probatio_volumen_rivi.c:47 still
  builds `/tmp/volumen_rivi_%s%s`. Runner items not checked.
suggest: keep
