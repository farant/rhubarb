<!-- issue 00823 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# internamentum_vacare leaves earlier interned pointers non-canonical without saying so

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/internamentum.c, include/internamentum.h (string interning)
platforms: all
found by: inventory/out/L10.md, internamentum, "### Notes" (hazard bullet)

## What is wrong
The whole point of interning is that equal strings are the same
pointer, and the house compares interned strings by pointer in many
places (stml, insula, actio, json keys). `internamentum_vacare` (empty)
clears only the hash table; the arena keeps every string, so pointers
handed out earlier stay valid as memory. But after the call, interning
the same text again makes a NEW copy, and pointer equality between an
old pointer and a new one silently fails. The header describes the
call only as "reset tabula" and says nothing of this; the
interrogationes file answers a different question (that the call does
not free memory).

## Where
- `include/internamentum.h:97-101` `/* Vacare omnes chordas internatas (reset tabula) */` `internamentum_vacare (`
- `lib/internamentum.c:193-201` the body: `tabula_dispersa_vacare(intern->tabula);` only
- `lib/internamentum.interrogationes.stml:37-39` the existing question about freeing

No production code calls it today (grep: only probatio_internamentum.c
and two audit probes), so the hazard is latent.

## Why it matters
A caller who empties the process-wide table (`internamentum_globale`)
to save lookups would break every pointer comparison against strings
interned before the call, with no crash and no message: elements,
attributes and keys would simply stop matching.

## Suggested fix
State the rule in the header: after vacare, no pointer interned before
it may be compared with one interned after. Better, refuse vacare on
the global table, or remove the function if nothing needs it (only
tests call it).

## How to verify
In a test: intern "a" (p1), call internamentum_vacare, intern "a" again
(p2); today p1 != p2. After the fix the header says so, or the call on
the global table is refused.
