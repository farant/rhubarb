<!-- issue 00777 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Stale comments in vicus.c, villa.c, villa.sh and exemplar.sh (a nonexistent -invitatio option)

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: apps/vicus, apps/villa, apps/exemplar
platforms: all
found by: audits/2026-12-15/inventory/out/D14.md, sections vicus, villa, exemplar (Notes) and Unit summary item 3

## What is wrong

- vicus (the host app that shows many apps as tabs) says in its file
  head and its unitas (census record) that it hosts scriba, pictor and
  terminale. It now hosts about twenty kinds.
- villa.c's head says its face (index.html) is still a placeholder to
  be built in V4b-3. villa.c is now 883 lines with a full page.
- villa.sh says forum omits the capsule step. forum.sh added that step
  on 2026-07-25 (its own comment says so).
- exemplar.sh's usage line advertises `-invitatio C`. The program's
  option is `-invitare`; `-invitatio` does not exist.

## Where

- `apps/vicus/vicus.c:1` `/* vicus.c - vicus: hospes applicationum (scriba, pictor, terminale)`
- `apps/vicus/unitas.stml:3` `descriptio="hospes applicationum (scriba, pictor, terminale) in fenestra"/>`
- `apps/villa/villa.c:3` ` * V4b-2: stratum tractatorum plenum; facies (index.html) adhuc`
- `apps/villa/villa.c:4` ` * placeholder - V4b-3 eam aedificat. ...`
- `apps/villa/villa.sh:19` `# CAPSULA ANTE OMNIA: forum hunc gradum OMITTIT, ideo index.html`
- `apps/forum/forum.sh:19` `# CAPSULA ANTE OMNIA. Hic gradus DEERAT (usque 2026-07-25, 01KYCMPY96):`
- `apps/exemplar/exemplar.sh:6` `# Usus: ./apps/exemplar/exemplar.sh [-portus N] [-invitatio C] ...`
- `apps/exemplar/exemplar.c:55` `"       exemplar -data <dir> -invitare NOTA [-basis URL]\n"`

## Why it matters

Readers (and agents) take the head comment as the summary. A user
following exemplar.sh's usage gets an unknown-option refusal.

## Suggested fix

Rewrite the four comments to the present state; change exemplar.sh's
usage to `-invitare NOTA`.

Related: `vicus-applicatio-header-doc-say-three-kinds` (the same
stale list in lib/vicus_applicatio.h and its doc page).

## How to verify

grep the quoted lines; they are gone or corrected.
