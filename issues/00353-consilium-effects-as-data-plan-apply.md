<!-- issue 00353 | source: tabularium 01M53PTEZKVRRR1M04AWVHBSG5 | written 2026-12-15 -->
# consilium: effects as data, a plan before the act (plan/apply) - a pure library (ordering, conflicts, deduplication, policy) extracted from its consumers; first to steer: silva.commissio

slug: consilium-effects-as-data-plan-apply
tabularium id: 01M53PTEZKVRRR1M04AWVHBSG5
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-17   last event: 2026-10-17
tags: fabrica, consilium, effectus, commissio, visio
within: (none)
blocked by / blocks / follows / relates to:
  - arose from: "Fabrica as an instrument: an evidence model, primitives
    from the code, a vocabulary of steps, a plug-in chassis, layered
    volumes" (wanted; apertum, open)

## Description
Fran 2026-10-16 (after two refusals of the U5 b commit): services
should propose their effects as DATA, and a layer should order them,
bundle them and judge them before they happen.

Spec project-specs/consilium-spec.md (worktree quinta): four dialects
of effects already exist (effectus.canon statically, observed
readings, the build's declared action, the gates' derived reasons), and
plan/apply in miniature (renominare [rename], sanare [heal], commissio
[commit], fusio_probare [merge check]).

Proposed: one effect record (verb, thing, scope, author, reason), a
pure core behind a seam, policy as data (LICET/ROGANDUM/VETITUM
[allowed / ask / forbidden] - on the model of the unit judges), an
executor and a journal later.

To steer first: the commit, whose refusals of 2026-10-16 (the
formatter made a binary stale; a natura_canones.h annotation blocked
the generator) become test cases.

A gap named: the formatter REFUSES where the tools' preflight HEALS
(silva.py:3001 vs 2889).

Steps S1-S5; Fran's questions in section X.

Anchored to: project-specs/consilium-spec.md.

## Notes
(none)

## Original (Latin)
titulus: consilium: effectus ut data, consilium ante actum
(plan/apply) - bibliotheca pura (ordo, conflictus, deduplicatio,
politica) ex consumptoribus extracta; gubernaculum primum
silva.commissio

corpus: Franus 2026-10-16 (post duas recusationes commissionis U5 b):
officia effectus suos ut DATA proponant, stratum ea ordinet,
fasciculet, iudicet antequam fiant. Spec
project-specs/consilium-spec.md (quinta): quattuor dialecti effectuum
iam exstant (effectus.canon statice, lectiones observata, fabrica
actio declarata, portae rationes derivatae), plan/apply in miniatura
(renominare, sanare, commissio, fusio_probare). Proponitur: recordum
effectus unum (verbum res scopus auctor causa), nucleus purus per
suturam, politica ut data (LICET/ROGANDUM/VETITUM - exemplar iudicum
unitatum), exsecutor et diarium postea. Gubernaculum: commissio, cuius
recusationes 2026-10-16 (forma binaria stala fecit; natura_canones.h
annotatio generatorem obstruxit) casus probationis fiunt. Lacuna
nominata: forma RECUSAT ubi praevolatus instrumentorum SANAT
(silva.py:3001 vs 2889). Gradus S1-S5; quaestiones Frani par. X.

## Audit (2026-12-15)
verdict: partly done
evidence: lib/consilium.c and include/consilium.h exist.
  project-specs/consilium-spec.md sections XI-XX record S1, S2, S3,
  S3d, S4, S5a, S5b, S5c1 and S5c2 built (2026-10-16/17); section XX
  ends "Remaining in S5: S5d (fabrica's own sanare loop onto the
  executor)". Section X, Fran's open questions, is still headed
  "APERTUM". pythonica/silva.py now runs commissio's healing through
  _consilium_agere (3329) and _consilium_producentium (3480).
suggest: rewrite - narrow to S5d and the open questions of section X
