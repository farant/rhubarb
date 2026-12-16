<!-- issue 00790 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# canon.h counts the house's STML dialects as five and the .stml dialects as four; both counts are dated

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: include/canon.h (STML schema checking)
platforms: all
found by: inventory/out/L03.md, canon, Notes

## What is wrong

The head of canon.h says the house writes five STML dialects (natura,
librarium, grammatica, aedilis, quaestiones), and later that '.stml'
files carry four. Both were true when canon was written. The tree now
holds 64 committed .canon files (36 of them generated under
natura/cocta, the rest including the grammars of md, toml, xml,
materia, oratio and silva, and canon.canon itself), and the registry
names natura census files. The counts read as current statements.

## Where

- `include/canon.h:16-17` ` * Domus quinque dialectos STML scribit
  (natura, librarium,` / ` * grammatica, aedilis, quaestiones) et UNA
  sola custodem habebat.`
- `include/canon.h:335-336` ` * QUATTUOR dialectos fert (librarium,
  grammatica, aedilis,` / ` * quaestiones), ...`
- `git ls-files '*.canon' | wc -l` gives 64

## Why it matters

Small: a reader learning which dialects exist is told a list that is
now far from complete.

## Suggested fix

Date the sentences ("in 2026-0x the house wrote five dialects") or
replace the lists with a pointer to canones.registrum, which is the
current list.

## How to verify

Read the two passages against canones.registrum.
