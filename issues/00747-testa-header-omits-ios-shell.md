<!-- issue 00747 | source: audit of 2026-12-15 | written 2026-12-15 -->
# testa.h lists the macOS and Android shells but not testa_ios.m

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/testa.h (application shell)
platforms: iOS (documentation only)
found by: R11-lib-s-z.md F8

## What is wrong

testa.h ("I am an application: give me a shell") names the shells a
program gets by including it: lib/testa.c (macOS) and lib/testa_android.c.
lib/testa_ios.m exists, and calls itself "testa iOS (testa-ios-spec
II.1)", but the header does not mention iOS at all.

## Where

- `include/testa.h:4-7` `/* testa.h - "applicatio sum: da mihi testam"
  (testa-spec II.1).` / ` * Includere = testam accipere: lib/testa.c
  (macOS, et quaevis fenestra` / ` * perscrutabilis) aut
  lib/testa_android.c (--varians android,posix) -`
- `lib/testa_ios.m:1` `/* testa_ios.m - testa iOS (testa-ios-spec II.1):
  UIKit cum scaena (D9),`
- `grep -ci ios include/testa.h` gives 0

## Why it matters

The header is where a reader learns which shell their build gets; the
iOS shell is invisible there.

## Suggested fix

Add lib/testa_ios.m (and the variant that selects it) to the list in
testa.h.

## How to verify

Read testa.h.
