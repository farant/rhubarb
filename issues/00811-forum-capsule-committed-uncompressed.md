<!-- issue 00811 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# forum's generated capsule (1.9 MB C file) is committed uncompressed, unlike villa and mensor

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: apps/forum/assets
platforms: all (repository size)
found by: audits/2026-12-15/inventory/out/D14.md, section forum (Notes)

## What is wrong

forum's capsule config sets `forum_compress = false`, so the
generated, committed apps/forum/assets/capsula_forum.c (the page
embedded as C data) is 1,913,268 bytes and is rewritten in full on
every edit of the face. villa.toml compresses and its comment names
forum's choice as the thing it avoids.

## Where

- `apps/forum/assets/forum.toml:6` `forum_compress = false`
- `apps/villa/assets/villa.toml:5` `# COMPRIMITUR, dissimiliter ac forum: forum 'false' reliquit et`
- `apps/villa/assets/villa.toml:6` `# capsula_forum.c DCXL KiB committit AD OMNEM EDITIONEM faciei.`

## Why it matters

Each face edit adds megabytes to the history of a repository that
every session clones.

## Suggested fix

Set `forum_compress = true`, regenerate, and check forum's smoke mode
still serves the page (villa and mensor show the reader handles it).

## How to verify

Regenerate; capsula_forum.c shrinks several-fold; `apps/forum/fumus.sh`
passes.
