<!-- issue 00760 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# fasti_nunc returns local time, but callers write it out as UTC

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/fasti.c (calendar and time library); callers lib/herbarium.c,
  lib/vates.c
platforms: all; wrong wherever the machine's time zone is not UTC
found by: inventory/out/L07.md, section fasti, Notes (first bullet) and
  Unit summary finding 3

## What is wrong

`fasti_nunc` ("now") and `fasti_dies_hodie` ("today") build their
`DiesHora` / `Dies` from `localtime(time(NULL))`, i.e. the wall-clock
time in the machine's time zone. Nothing in the `DiesHora` value says
which zone it is in.

The rest of fasti treats a `DiesHora` as UTC: `fasti_ad_unix` (to Unix
seconds) and `fasti_ad_iso` (to an ISO-8601 instant ending in `Z`) are
both documented and written as UTC conversions. So
`fasti_ad_unix(fasti_nunc())` is off by the local offset, and
`fasti_ad_iso(fasti_nunc(), p)` writes a local time labelled `Z`.

That second combination is in use: herbarium (captured API responses)
stamps `primum_visum` (first seen) and its index lines with it, and
vates (the language-model caller) stamps its `tempus` field with it. On
a Mac in New York in December every such stamp is five hours early as
UTC.

Second, smaller fault: `localtime` returns a pointer to shared static
storage and is not reentrant; two threads calling `fasti_nunc` at once
can read each other's fields.

## Where

- `lib/fasti.c:119` `tm_info = localtime(&secunda);` (fasti_dies_hodie)
- `lib/fasti.c:137` `tm_info = localtime(&secunda);` (fasti_nunc)
- `include/fasti.h:184` `/* Obtinere diem et horam nunc ex systemate */`
  (no word about the zone)
- `include/fasti.h:340` `/* Convertere DiesHora ad Unix timestamp (UTC) */`
- `include/fasti.h:428` `/* Formare instans ISO-8601 UTC:
  "YYYY-MM-DDTHH:MM:SSZ" (XX octeti)`
- `lib/herbarium.c:343` and `:443`
  `json_chorda_creare(piscina, fasti_ad_iso(fasti_nunc(), piscina))`
- `lib/vates.c:2045` `json_chorda_creare(piscina, fasti_ad_iso(fasti_nunc(),`

## Why it matters

Stamps written to disk claim to be UTC and are not; they sort and
compare wrongly against stamps from code that uses real UTC (for
example `fasti_ex_unix(time(NULL))`), and the error changes with
daylight saving and with the machine. Records already written by
herbarium and vates carry the shift.

## Suggested fix

Decide what "now" means and say it in the header. Either:
- add `fasti_nunc_utc` (gmtime-based, or `fasti_ex_unix(time(NULL))`)
  and switch herbarium and vates to it, keeping `fasti_nunc` as local
  time with a header note that it must not be passed to `fasti_ad_unix`
  or `fasti_ad_iso`; or
- make `fasti_nunc` UTC and add an explicit local variant for the
  calendar views that want the local date.
Use `localtime_r` / `gmtime_r` (POSIX) and `localtime_s` / `gmtime_s`
(Windows) behind the platform layer, or document that the call is not
thread-safe.

## How to verify

Run a probe with `TZ=America/New_York`: compare
`fasti_ad_unix(fasti_nunc())` with `time(NULL)`; today they differ by
18000 s (or 14400 s in summer). After the fix the UTC path matches to
the second. Check a fresh herbarium specimen's `primum_visum` against
`date -u`.
