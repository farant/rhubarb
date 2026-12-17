<!-- issue 00787 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# briar has shipped breaking corpus changes since v4 while -versio still reports v4

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: briar/MUTATIONES.md, briar/fontes/briar_mutationes.c
platforms: all
found by: inventory/out/D11.md, section "briar (the directory as a
  whole)" Notes, and "Five most notable things" item 1

## What is wrong

briar's version number is read from its embedded changelog: the
topmost `## vN` heading of `briar/MUTATIONES.md`, skipping
`## inedita` (unreleased). The last release heading is
`## v4 — 2026-09-29`. Everything since then, about 490 lines, sits
under `## inedita`, including 13 lines marked FRANGIT ("breaks"
scripts): for example the old `xml.h` API removed for the new xml
client, `pictor_documentum.h` no longer including `fenestra.h`, and
removed or renamed `PictorDocumentum` / `vicus` functions.

So a briar built today, which will refuse or miscompile scripts
written against v4's corpus, still says it is v4.

## Where

- `briar/MUTATIONES.md:20` `## inedita`
- `briar/MUTATIONES.md:22` `- FRANGIT: \`xml\` novum - cliens materiae XML 1.0 ...`
- `briar/MUTATIONES.md:329`, `:348`, `:368`, `:382`, `:403`, `:414`
  further FRANGIT entries
- `briar/MUTATIONES.md:512` `## v4 — 2026-09-29`
- `briar/MUTATIONES.md:12-13` the rule: release = turn `## inedita`
  into the next version heading.

## Why it matters

The version is the one thing a script author (and the outside tester,
lapide) can use to know whether a script still fits the binary. Two
and a half months of breaking changes under an unchanged number make
`briar -versio` and `briar -mutationes` misleading.

## Suggested fix

Cut a v5: rename `## inedita` to `## v5 — <date>` and open a new empty
`## inedita` above it, as the file's own rule says. Consider a gate
that fails when `## inedita` holds a FRANGIT entry older than some
period, or at least have `briar -versio` print the count of unreleased
entries (`briar_mutationes_inedita` already computes it).

## How to verify

`briar -versio` reports v5 and `briar_mutationes_inedita` returns 0
(or only entries made after the cut).
