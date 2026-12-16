<!-- issue 00806 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# fiducia.h says the Windows body is still to come; it exists

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/fiducia.h (certificate trust per platform)
platforms: documentation only
found by: inventory/out/L07.md, section fiducia, Notes (first bullet)
  and Unit summary finding 2

## What is wrong

The opening comment of fiducia.h lists the implementations as
fiducia_macos.m and fiducia_posix.c, "postea fiducia_windows.c"
("later, fiducia_windows.c"), and says "Ambae" (both) consult the
house distrust list. lib/fiducia_windows.c exists (BearSSL plus the
Windows ROOT store, with its own worklog), so there are three bodies.

## Where

- `include/fiducia.h:6-11` `Implementationes:` / `fiducia_macos.m
  (SecTrustEvaluateWithError) et fiducia_posix.c` ... `postea` /
  `fiducia_windows.c. Ambae indicium diffisarum domus PRIMUM consulunt`
- `lib/fiducia_windows.c` (present)

## Why it matters

Readers and generated docs will believe Windows has no trust judge and
may route around it; "both" also hides whether the Windows body
consults the distrust list.

## Suggested fix

List the three bodies with one line each on what they rest on
(Security framework; BearSSL + CA bundle; BearSSL + Windows ROOT store
with CertGetCertificateChain on unknown anchor) and say which consult
fiducia_diffisa.

## How to verify

Read the header against `ls lib/fiducia_*` and grep each body for
fiducia_diffisa.
