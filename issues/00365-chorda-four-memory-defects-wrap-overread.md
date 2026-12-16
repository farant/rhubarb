<!-- issue 00365 | source: tabularium 01M56KQQP703R72ZZ3J8E9A59G | written 2026-12-15 -->
# chorda: four memory defects - fissio_chorda reads past s, and i32 wrap in duplicare/substituere/concatenare writes past the buffer

slug: chorda-four-memory-defects-wrap-overread
tabularium id: 01M56KQQP703R72ZZ3J8E9A59G
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, chorda, memoria, critica
anchored to: lib/chorda.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] chorda_fissio_chorda [split a string by a string delimiter]:
'dum (i <= s.mensura - delim.mensura)' [while i <= length of s minus
length of delim] wraps around as unsigned when delim is longer than s
-> ASan heap-buffer-overflow READ at chorda.c:2049 (SEGV without
sanitizers); "a".split("abc") in lib/sputnik_interpres.c:1814 crashes
the interpreter. Probe build/sonda/chorda_fissio_longior.c.

[high] chorda_duplicare [repeat a string]: s.mensura * numerus wraps
(2 * 0x80000001 = 2) -> a 2-byte buffer, a ~4 GB copy (chorda.c:965/
978). build/sonda/chorda_duplicare_superfluitas.c.

[high] chorda_substituere [replace]: mensura_nova [the new length]
wraps, and the write cursor positus_scripti is not checked against the
size -> WRITE past the end (chorda.c:858/890).
build/sonda/chorda_substituere_superfluitas.c.

[high] chorda_concatenare: a.mensura + b.mensura wraps -> 16 bytes
allocated, a 2 GB memcpy (chorda.c:152/161).
build/sonda/chorda_concatenare_superfluitas.c.

To re-run: ./tools/sonda.sh VIA. Credo sections [tests] are sketched in
the audit report.

## Notes
(none)

## Original (Latin)
titulus: chorda: IV vitia memoriae - fissio_chorda supra s legit (delim longior; sputnik split attingit), duplicare/substituere/concatenare i32 involutio -> scriptura ultra alveum

corpus: [critical] chorda_fissio_chorda: 'dum (i <= s.mensura - delim.mensura)' insignatum involvitur cum delim longior quam s -> ASan heap-buffer-overflow READ chorda.c:2049 (sine sanitatoribus SEGV); "a".split("abc") in lib/sputnik_interpres.c:1814 interpretem frangit. Sonda build/sonda/chorda_fissio_longior.c.
[high] chorda_duplicare: s.mensura * numerus involvitur (II * 0x80000001 = II) -> alveus II octetorum, copia ~4 GB (chorda.c:965/978). build/sonda/chorda_duplicare_superfluitas.c.
[high] chorda_substituere: mensura_nova involvitur, cursus scripturae positus_scripti contra mensuram non probat -> WRITE ultra (chorda.c:858/890). build/sonda/chorda_substituere_superfluitas.c.
[high] chorda_concatenare: a.mensura + b.mensura involvitur -> XVI octeti allocati, memcpy 2 GB (chorda.c:152/161). build/sonda/chorda_concatenare_superfluitas.c.
Iterum currere: ./tools/sonda.sh VIA. Credo sectiones delineatae in relatione audit.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/chorda.c:2048 still `dum (i <= s.mensura -
  delim.mensura)` with no check that delim is no longer than s (only
  empty delim is handled at :2021); :153 `mensura_totalis = a.mensura
  + b.mensura;` (concatenare) and :960 `mensura_nova = s.mensura *
  numerus;` (duplicare) unchecked; substituere (from :809) computes
  mensura_nova by multiplication and writes allocatus[positus_scripti++]
  without a bound. Line numbers have moved slightly; not run.
suggest: keep (update the line numbers and the probe paths to
  probationes/fixa/sondae_auditus/)
