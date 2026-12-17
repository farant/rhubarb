<!-- issue 00493 | source: tabularium 01M5MX0V036G2D4EEXA88AKFKR | written 2026-12-15 -->
# portae_debitae: the generata gate's coverage misses generator inputs (e.g. lib/*.interrogationes.stml -> docs/faq.html)

slug: generata-gate-misses-generator-inputs
tabularium id: 01M5MX0V036G2D4EEXA88AKFKR
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-23   last event: 2026-10-23
tags: portae, generata, fabrica, coverage
within: none
born of (natum-de): decision "gate reruns: receipts scoped to owed
  coverage (A, shadow first), then fabrica composites gate by gate
  (B)" (decretum 01M5MWJZETPNHW7SKJGHDC4A8Z)
blocked by / blocks / follows / relates to: none

## Description
[portae_debitae = the gates a commit owes; generata = the gate that
checks generated files are fresh.]

Found by the replay of A (decision …DC4A8Z), 2026-10-23.

The case: worktree secunda, commit attempt at HEAD 3da533c6 (10-23
00:15). It changed lib/vim.interrogationes.stml without regenerating
docs/faq.html, and porta:generata went red ("STALUM docs/faq.html"
[stale]).

The gap: per `bin/fabrica portae tactus`, lib/vim.interrogationes.stml
is owed only by interrogationes and unitates, never by generata.
generata's real inputs are the ingressus [inputs] of every generator
action in aedificatio.stml (here interrogationes_pagina: plagulae
lib/*.interrogationes.stml, include/, unitates.stml, …), and the
derivation doesn't see them.

What catches it today: commissio's pre-judgment `_fabricam_exigere`
(`bin/fabrica iudicare -plenus -tacta`), which walks the build graph.
fusio_probare [merge check] doesn't call it and relies on every commit
having passed it. A branch commit made outside commissio, or a hand
merge commit, would not owe generata at merge tier.

Fix direction (portae-declaratae spec §VI): derive generata's coverage
from fabrica's graph, i.e. the inputs of the generator actions.
Meanwhile A excludes generata like the composites.

## Notes
(none)

## Original (Latin)
titulus: portae_debitae: generata's coverage misses generator inputs (e.g. lib/*.interrogationes.stml -> docs/faq.html)

corpus: Found by the replay of A (decretum …DC4A8Z), 2026-10-23.

The case: secunda, commit attempt at HEAD 3da533c6 (10-23 00:15). It changed lib/vim.interrogationes.stml without regenerating docs/faq.html, and porta:generata went red ('STALUM docs/faq.html').

The gap: per `bin/fabrica portae tactus`, lib/vim.interrogationes.stml is owed only by interrogationes and unitates, never generata. generata's real inputs are the ingressus of every generator action in aedificatio.stml (here interrogationes_pagina: plagulae lib/*.interrogationes.stml, include/, unitates.stml, …), and the derivation doesn't see them.

What catches it today: commissio's pre-judgment `_fabricam_exigere` (bin/fabrica iudicare -plenus -tacta), which walks the build graph. fusio_probare doesn't call it and relies on every commit having passed it. A branch commit made outside commissio, or a hand merge commit, would not owe generata at merge tier.

Fix direction (portae-declaratae spec §VI): derive generata's coverage from fabrica's graph, i.e. the inputs of the generator actions. Meanwhile A excludes generata like the composites.

## Audit (2026-12-15)
verdict: cannot tell
evidence: looked in lib/portae.c and tools/fabrica_portae.c for a
  derivation of generata's coverage from generator-action inputs and
  found none by search ("generata", "generator"); did not run
  `bin/fabrica portae tactus lib/vim.interrogationes.stml`, which is
  the direct test. project-specs/portae-declaratae-spec.md exists.
suggest: keep (verify by running that command)
