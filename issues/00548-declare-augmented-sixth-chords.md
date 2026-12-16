<!-- issue 00548 | source: tabularium 01M600XMEM57KH88VFPJGPN85N | written 2026-12-15 -->
# Song notation: a way to declare an augmented sixth in chords (F+6, or a written spelling)

slug: declare-augmented-sixth-chords
tabularium id: 01M600XMEM57KH88VFPJGPN85N
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: carmen, acordum, sexta-aucta
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
A declared chord in carmen (the song notation) takes its letters from
its name (F7: Eb), so an augmented sixth cannot be declared; the
lamentatio study writes them as 'r'. Wanted: a form of declaration
(F+6, or the written note letter winning). See 411f8b6e.

## Notes
(none)

## Original (Latin)
titulus: carmen: sexta aucta declarata in acordis (F+6 aut orthographia scripta)

corpus: Acordum declaratum litteras nominis habet (F7: Eb), ergo sexta aucta declarari non potest - lamentatio eas 'r' scribit. Forma declarationis (F+6, aut littera notae scripta vincens) desideratur. Vide 411f8b6e.

## Audit (2026-12-15)
verdict: still valid
evidence: carmina.stml:562-572, lamentatio still says "Sextae auctae
  non declaratae ('r')" and writes r:2 in its <acorda>. 411f8b6e
  (2026-10-27) added detection by spelling; no later commit to
  lib/acordum.c, include/acordum.h or include/carmen.h adds a
  declared form.
suggest: keep
