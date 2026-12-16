<!-- issue 00842 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# The named-schema cycle walk is copied between norma_stml and norma_ad_c

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/norma_stml.c, lib/norma_ad_c.c
platforms: all
found by: inventory/out/L14.md, section norma_stml (Notes)

## What is wrong
norma is the house's JSON-value schema; norma_stml reads and writes
`.norma` files, and norma_ad_c emits C that builds the same schemas.
Both must refuse cycles between named schemas (a -> b -> a). The walk
that finds them (`_nomen_visitare` with `_nomina_ambulare`, status
0/I/II plus a chain for the message) exists as a copy in the
norma_stml writer and again in norma_ad_c; a diff of the two shows
only the context type (`Scriptor*` versus `Emissor*`), the variable
name and comments changed. The comment in norma_ad_c says it follows
"the reader and the writer": the reader applies the same 0/I/II rule
inside `_nominata` while building, reporting through `_circulus`, so
the rule is coded three times, twice as a near-verbatim copy. The
worklog (2026-10-09) records the copy as known.

## Where
- `lib/norma_stml.c:1249` `/* circulus inter normas nominatas (a -> b -> a): scriptor ad nomen` (writer's copy, about 90 lines)
- `lib/norma_ad_c.c:198` `/* circulus inter normas nominatas (a -> b -> a): emissor ad nomen` (emitter's copy)
- `lib/norma_stml.c:529` `_circulus (` and `:571-577` in `_nominata` (reader's check while building)

## Why it matters
A fix to one copy (depth limit, message wording, a new node kind that
can refer to a name) must be made by hand in the others; the three are
already worded differently.

## Suggested fix
Move the walk into one internal function over the list of named
schemas (it needs only the names and the nodes), exported from
norma_stml for norma_ad_c, and have the writer and the emitter call
it. The reader's check is woven into building and can stay.

## How to verify
grep finds one `_nomen_visitare`; the norma_stml and norma_ad_c tests
for cycles still pass with the same messages.
