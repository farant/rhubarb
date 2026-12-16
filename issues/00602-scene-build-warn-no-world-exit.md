<!-- issue 00602 | source: tabularium 01M7DBR01RAQ6J88SNH42E8D1S | written 2026-12-15 -->
# bin/scaena condere: warn when a scene sheet has no reachable `mundus` exit

slug: scene-build-warn-no-world-exit
tabularium id: 01M7DBR01RAQ6J88SNH42E8D1S
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: scaena, ostium, mundus
within: none
blocked by / blocks / follows / relates to: none

## Description
ostium [doorway between the world and a scene] task T4 (2026-11-14):
when you enter a scene from `$world` through a doorway, the only way
back is an exit named `mundus` (ostium-spec 10). A readable scene
whose views have no reachable `mundus` exit traps the world pane
inside it (Fran chose to leave this a content error rather than add
an always-on Escape). `bin/scaena condere` [the scene build command]
could warn (not refuse: scenes are also browsed in `$scene`) when,
starting from a view, no chain of exits reaches a `mundus` exit.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: bin/scaena condere: warn when a scene sheet has no reachable `mundus` exit

corpus: ostium T4 (2026-11-14): entering a scene from `$world` through a doorway, the only way back is an exit named `mundus` (ostium-spec 10). A readable scene whose views have no reachable `mundus` exit traps the world pane inside it (Fran chose to leave this a content error rather than add an always-on Escape). `bin/scaena condere` could warn (not refuse: scenes are also browsed in `$scene`) when, starting from a view, no chain of exits reaches a `mundus` exit. Signature: Fable 5.2

## Audit (2026-12-15)
verdict: still valid
evidence: tools/scaena.c (674 lines; the `bin/scaena` command) has no
  occurrence of "mundus" and no reachability check or warning.
  lib/scaena.c:431-438 accepts `mundus` as an exit name and
  lib/scaena.c:621-624 forbids a view titled 'mundus', but nothing
  walks the exit graph to see whether a `mundus` exit is reachable.
suggest: keep
