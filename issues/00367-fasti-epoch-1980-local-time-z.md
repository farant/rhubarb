<!-- issue 00367 | source: tabularium 01M56KR0M5M39WXT1TM2YWRXRC | written 2026-12-15 -->
# fasti: Unix epoch computed as 1980 (MCMX + LXX) instead of 1970; fasti_ad_iso(fasti_nunc) writes local time with 'Z'; scribere_diem unbounded

slug: fasti-epoch-1980-local-time-z
tabularium id: 01M56KR0M5M39WXT1TM2YWRXRC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-21
tags: audit, fasti, tempus, numeri_romani, critica
anchored to: lib/fasti.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] lib/fasti.c:580 and :600 'Dies epoch = fasti_dies(MCMX +
LXX, I, I);' - MCMX = 1910, so 1980-01-01; the comment says 1970
(MCMLXX was meant). Every absolute Unix conversion is off by 3,652
days; the suite tests only round trips. build/sonda/fasti_r5.c. (The
FAQ lib/fasti.interrogationes.stml now carries a caution.)

[high] fasti_ad_iso(fasti_nunc(), p) in lib/herbarium.c:337/:437 and
lib/vates.c:2048 writes LOCAL time with the suffix 'Z' (UTC)
(fasti.c:142 uses localtime). build/sonda/fasti_r1.c.

[high] fasti_scribere_diem indexes the month/day tables without
bounds: an invalid Dies [date] or a large negative year reads past the
end (fasti.c:835-872). build/sonda/fasti_r2.c.

## Notes
- 2026-10-21 (horreum T1, in quarta [apparently a worktree]): the EPOCH part is fixed -
  lib/fasti.c uses MCMLXX in fasti_ad_unix/ex_unix (formerly MCMX + LXX
  = 1980). Found through signatura_aws_dies (the AWS 2015 vector came
  out as 2025). probatio_fasti was tautological (its epoch had the same
  error) and now tests independent values (0 -> 1970-01-01,
  1710504000, 1440938160). Callers at that time: only signatura_aws +
  the tests. REMAINING in this ticket: fasti_ad_iso(fasti_nunc) local
  time with 'Z'; scribere_diem without bounds.

## Original (Latin)
titulus: fasti: epocha Unix MCMLXXX (MCMX + LXX) loco MCMLXX - fasti_ad_unix/ex_unix III M DCLII dies errant; fasti_ad_iso(fasti_nunc) tempus locale cum 'Z'; scribere_diem sine limitibus

corpus: [critical] lib/fasti.c:580 et :600 'Dies epoch = fasti_dies(MCMX + LXX, I, I);' - MCMX = 1910, ergo 1980-01-01; commentum dicit 1970 (MCMLXX intendebatur). Omnis conversio Unix absoluta III M DCLII diebus errat; suita tantum rotundationem probat. build/sonda/fasti_r5.c. (FAQ lib/fasti.interrogationes.stml cautionem nunc fert.)
[high] fasti_ad_iso(fasti_nunc(), p) in lib/herbarium.c:337/:437 et lib/vates.c:2048 tempus LOCALE cum suffixo 'Z' (UTC) scribit (fasti.c:142 localtime). build/sonda/fasti_r1.c.
[high] fasti_scribere_diem tabulas mensium/dierum sine limitibus indicat: Dies invalidus aut annus magnus negativus legit ultra (fasti.c:835-872). build/sonda/fasti_r2.c.

## Audit (2026-12-15)
verdict: partly done
evidence: the epoch is fixed: lib/fasti.c:575 and :595 now read
  `fasti_dies(MCMLXX, I, I)`. The local-time-with-'Z' item still
  stands as far as seen: lib/fasti.c:119 and :137 call localtime, and
  fasti_ad_iso(fasti_nunc(), ...) is still called at
  lib/herbarium.c:343, :443 and lib/vates.c:2045 (did not read
  fasti_ad_iso's format string). fasti_scribere_diem (from :761) was
  not read closely enough to say whether it is now bounded.
suggest: rewrite (drop the epoch from the title; keep the two
  remaining items)
