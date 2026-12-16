<!-- issue 00743 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tabularium.h says the server has five tools; it now lists fifteen

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: gesta/fontes (tabularium.h)
platforms: all (documentation)
found by: R05-gesta-oracula-oratio-musica.md F6

## What is wrong

The header comment of the records MCP server describes it as offering
"quinque instrumenta" (five tools): addere, gerere, quaerere, res,
census (add, conduct, search, thing, census). The server's tools/list
now builds fifteen: those five plus acta, parata, mappa, legere,
tacere, renovare, agere, ramus, expeditio, inventarium.

## Where

- `gesta/fontes/tabularium.h:3` `* Machina servi SUPER gesta: quinque instrumenta`
- `gesta/fontes/tabularium.h:4` `* (addere/gerere/quaerere/res/census) super vecturam tabellarii`
- `gesta/fontes/tabularium.c:13926-14051` the tools/list builder
  (14 `_instrumentum(pn, "...")` calls plus "quaerere" on its own line).

## Why it matters

The header is the first thing a reader (or an agent) opens; it
understates the server by two thirds and hides the riskier tools
(renovare, agere).

## Suggested fix

Rewrite the comment to name the current fifteen, or to say "the tools
listed in tools/list (tabularium.c)" so it cannot go stale again.

## How to verify

`grep -c '_instrumentum(pn, "' gesta/fontes/tabularium.c` plus the
separate "quaerere" agrees with the number the header states.
