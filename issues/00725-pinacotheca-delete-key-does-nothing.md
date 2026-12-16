<!-- issue 00725 | source: audit of 2026-12-15 | written 2026-12-15 -->
# pinacotheca_visus: the d key reports handled and does nothing (undated TODO)

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/pinacotheca_visus.c (gallery widget)
platforms: all
found by: R10-lib-p-r.md F8

## What is wrong
Pressing d or D in the gallery view returns VERUM (true, "key
handled") and does nothing. The only note is an undated TODO with no
plan reference. The unit also has no test (R10 F9).

## Where
- `lib/pinacotheca_visus.c:862-866` "/* d = delete (with confirmation in next phase) */" ... "/* TODO: Implement delete with confirmation dialog */" / "redde VERUM;"

## Why it matters
The key is swallowed silently, so the user gets no feedback, and
nothing else can bind it.

## Suggested fix
Either implement delete with confirmation, or return FALSUM until it
exists and give the TODO a date or plan reference.

## How to verify
Pressing d either deletes after confirmation or is passed on unhandled.
