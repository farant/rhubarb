<!-- issue 00622 | source: tabularium 01M9RTQRQT5K2TY2M388EVJGFH | written 2026-12-15 -->
# probatio_communio_applicatio: 'ITERUM claudit' red once in a cold clone (5 s wait under load?)

slug: communio-close-again-flaky-cold-clone
tabularium id: 01M9RTQRQT5K2TY2M388EVJGFH
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-13   last event: 2026-12-13
tags: flaky, communio, frigida
anchored to: probationes/probatio_communio_applicatio.c
within: none
blocked by / blocks / follows / relates to: none

## Description
2026-12-13, fusio_probare [the merge-testing script] in quinta [the
fifth worktree] (7dd2fcfbf, merge of origin/main f361c2f76): the cold
root RED - probatio_communio_applicatio, section 'claudere in modis
tactus' [closing in touch modes], step 'ITERUM claudit: FINIS intra,
nihil post' [closes AGAIN: END inside, nothing after],
CREDO_NECESSE(fa.clausit) at
probationes/probatio_communio_applicatio.c:1700 (then three temporary
volumes left behind, because the section aborted). The loop before
the assertion: up to D x reactor_poll(X ms) = waits 5 s.

In the tree: the root gate of the same run green; run separately six
times, green six times (23.4-23.6 s). Four earlier cold clones the
same day green. The merge itself touched 5 script patches, nothing of
communio. Guess (not proved): the 5 s wait exhausted under the load
of a cold clone (all suites at once). Not investigated further.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: probatio_communio_applicatio: 'ITERUM claudit' in clone frigido semel rubra (mora 5 s sub onere?)

corpus: 2026-12-13, fusio_probare in quinta (7dd2fcfbf, fusio origin/main f361c2f76): frigida radix RUBRA - probatio_communio_applicatio sectio 'claudere in modis tactus', gradus 'ITERUM claudit: FINIS intra, nihil post', CREDO_NECESSE(fa.clausit) ad probationes/probatio_communio_applicatio.c:1700 (deinde tria volumina temporaria relicta, quia sectio aborta). Ansa ante assertionem: usque ad D x reactor_poll(X ms) = 5 s exspectat. In arbore: porta radix eiusdem cursus viridis; sexies seorsum cursa sexies viridis (23.4-23.6 s). Quattuor clones frigidi priores eodem die virides. Fusio ipsa V plagulas scriptorum tetigit, nihil communionis. Coniectura (non probata): mora 5 s sub onere clonis frigidi (suitae omnes simul) exhausta. Non investigatum ultra.

## Audit (2026-12-15)
verdict: still valid (unreproduced flake)
evidence: probationes/probatio_communio_applicatio.c:1689-1700 is
  unchanged: step "ITERUM claudit: FINIS intra, nihil post", the loop
  `per (k = ZEPHYRUM; k < D && !fa.clausit; k++)
  reactor_poll(o.reactor, X);` (500 x 10 ms = 5 s), then
  CREDO_NECESSE(fa.clausit) at line 1700. No later change and no
  commit naming the ticket. Not run.
suggest: keep
