<!-- issue 00775 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# aetherophonum's manifest names three instruments; the pane cycles five

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: apps/aetherophonum/organum.stml (manifest of the theremin pane)
platforms: all
found by: inventory/out/L01.md, aetherophonum, Notes

## What is wrong

aetherophonum is the theremin pane in vicus. The note on the
persistent field `tibia` (instrument) in its manifest lists three
instruments, while the code's instrument table, cycled by the f key,
has five: it adds organum and schola.

## Where

- `apps/aetherophonum/organum.stml:14-15` `nota="praeparatum tibiae:
  aether, quadrans, triangulum` / `('f'); absens = aether"`
- `lib/aetherophonum.c:32` `"aether", "quadrans", "triangulum",
  "organum", "schola"`

## Why it matters

The manifest is the pane's declared contract; a reader or a tool that
trusts it will think two valid values are invalid.

## Suggested fix

List all five instruments in the note, or say "see the table in
lib/aetherophonum.c" so the two cannot drift.

## How to verify

Read the note against the table at lib/aetherophonum.c:32.
