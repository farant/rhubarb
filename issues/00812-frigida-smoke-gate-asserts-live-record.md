<!-- issue 00812 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# frigida_fumus.sh asserts on the live record's content, so it reddens when the record changes

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: gesta/frigida_fumus.sh
platforms: all
found by: inventory/out/D08.md, section "build and gate scripts", Notes

## What is wrong

`frigida_fumus.sh` is the smoke gate for the cold write path
(`gesta/frigida.sh`). Besides checking usage and refusals, it reads
the LIVE house record and asserts on its present content: the name of
the root region, the house principle and vision lines in `-mappa-plena`,
an inventory titled `bibliothecae (include)` having at least 30 rows,
and one exact row for `include/piscina.h`.

## Where

- `gesta/frigida_fumus.sh:48` `grep -q 'Tabularii project management'; credo $? "-mappa: radix viva nominata"`
- `gesta/frigida_fumus.sh:54` `grep -q '^<principium (> PRINCIPIUM'`
- `gesta/frigida_fumus.sh:55` `grep -q '^  <visio (> VISIO tabularii'`
- `gesta/frigida_fumus.sh:62` `eff=$(./gesta/frigida.sh -inventarium 'bibliothecae (include)' 2>&1)`
- `gesta/frigida_fumus.sh:65` `[ "$n" -ge 30 ]; credo $? "-inventarium: lineae >= 30 (erant $n)"`
- `gesta/frigida_fumus.sh:68` `grep -q "^include/piscina.h	plagulae	textus	lib/piscina.c$"`

## Why it matters

The gate's verdict depends on data, not code: renaming a region,
editing a cell, or closing that inventory turns it red with no code
change; on a fresh machine or a new seat (no such record) it cannot
pass. A gate that depends on mutable state is also not repeatable as
a verdict key.

## Suggested fix

Run the read checks against a fixture seat (as `annales_fumus.sh`
already does with a scratch `RHUBARB_ANNALES`): create a small record
with a known region, principle, vision and inventory, then assert on
those. Keep a separate, clearly named, non-gating check of the live
record if wanted.

## How to verify

Point `RHUBARB_ANNALES` at an empty scratch seat with the fixture:
the gate passes; rename the live root region: the gate is unaffected.
