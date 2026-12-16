<!-- issue 00724 | source: audit of 2026-12-15 | written 2026-12-15 -->
# oratio/CLAUDE.md cites six census scripts that were never committed

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: oratio/CLAUDE.md, oratio/census
platforms: all (documentation)
found by: R05-gesta-oracula-oratio-musica.md F13

## What is wrong

Measured claims in oratio/CLAUDE.md name the scripts that produced
them: verbum_unicum.py, orthographia.py, cum_census.py,
subiectum_census.py, casus_confusio.py, casus_prior.py. None of these
is in oratio/census or anywhere in git history. At least one is marked
"scratch" in the text, and oratio/census/README.md explains that
scratch scripts used to be lost with the session. The text does not
say these are lost.

## Where

- `oratio/CLAUDE.md:585` (`verbum_unicum.py`), `:593` (`orthographia.py`),
  `:617` (`cum_census.py`), `:623` (`subiectum_census.py`),
  `:627` (`casus_confusio.py`), `:631` (`casus_prior.py`)
- `git log --all --name-only -- '*verbum_unicum.py'` (and the others) returns nothing

## Why it matters

The claims (for example the case-confusion matrix and the refutation
of "Law 4") cannot be re-run or checked, but read as if they could.

## Suggested fix

Mark each citation "(scratch, not kept)", or recreate the scripts that
still matter and commit them under oratio/census.

## How to verify

Every script named in oratio/CLAUDE.md either exists under
oratio/census or is marked as not kept.
