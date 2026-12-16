<!-- issue 00550 | source: tabularium 01M600XXP1BSHQGSDG92AX9J2B | written 2026-12-15 -->
# auditio: compare the whole song book (-carmina -conferre dir: analysis and checker lines for every song, before and after)

slug: compare-whole-song-book-before-after
tabularium id: 01M600XXP1BSHQGSDG92AX9J2B
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: auditio, instrumenta
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
In every change to the analysis on 2026-10-27, hand-written shell
loops captured and compared the explicatio/functio (explanation and
harmonic-function) lines and the censura (checker) output for 15
songs. Wanted: one command for auditio (the listening/inspection tool)
that takes a snapshot of the book and compares it.

## Notes
(none)

## Original (Latin)
titulus: auditio: liber totus conferre (-carmina -conferre dir: lineae analysis et censura omnium carminum ante/post)

corpus: In omni mutatione analysis 2026-10-27 laquei manu scripti lineas explicatio/functio et censuram XV carminum ceperunt et contulerunt. Imperium unum: imago libri et collatio.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c usage header (lines 40-140): -conferre
  exists only with -inspicere, comparing audio (WAV or preset); there
  is no book snapshot or before/after comparison of analysis and
  censura lines.
suggest: keep
