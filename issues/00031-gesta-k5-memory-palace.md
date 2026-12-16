<!-- issue 00031 | source: tabularium 01KXP9XNE4KQ0TYV37XRKWAME0 | written 2026-12-15 -->
# Gesta K5: the memory palace

slug: gesta-k5-memory-palace
tabularium id: 01KXP9XNE4KQ0TYV37XRKWAME0
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-22
tags: gesta, palace
within: text adventure memory palace (a region)

## Description
The palace: rooms / volumes / NPCs, plus FTS [full-text search] per
family; entity anchors for slugs (the tabularium's anchors point into
the things themselves). Sources for the vision:
bun-libraries/docs/memory-palace.md + palace-2.md +
palace-v2-rendering.md + npc-spec.md (about 800 lines, second
generation).

CAUTION from foundation-roadmap: in the TypeScript version the palace
LEAKED into the core (FTS-skip, bootstrap, listEntities all became
entangled with it). It must be built as a true MODULE / tenant on top
of the core, never as a built-in member of it. Comes after K4
(branches first — in TS the palace demanded per-branch indices).

## Notes
- 2026-07-22: K5 PLAN FROM CONVERSATION (2026-07-22, Fran + Claude,
  after the day of questions): the tabularium WORKS as a question
  board (the day's proof: three parked items through a full life
  with decisions, a blocker migrated, the similarity guard live).
  K5 candidates, grounded in the day's receipts: (1) FIRST-CLASS
  RECEIPTS (Fran approved — "the clearest part of our flow"): a
  receipt event in gerere [the write verb] + a census that orders
  parked items by number of receipts = a computable traction board
  (the rule of two encoded; chosen receipts were LOST in prose —
  phase-log archaeology was needed); (2) unbounded enumeration
  without FTS (the seven open questions could not be enumerated
  today) — the substrate of any visual board; (3) a closing gate
  that names incoming links (near-breakage today: a skipper's
  impeditur-a [is-blocked-by] link would have dangled to a closed
  parked item); (4) a global actor stream (seq 461 exists; tail
  reading is missing) = a review surface for the scribe contract;
  (5) FLOWS: the skeleton ALREADY EXISTS (processus / opus / agere /
  provectio from K3, one ritual complete) — the first real process =
  NOTE REVIEW (snapshots the notes, one task per note: keep /
  promote-to-wanted / close; a note stays WITHOUT a lifecycle — the
  process carries the review state, an elegant dissolution); the
  missing affordance = a belt query ("my next task", the same family
  as enumeration); (6) a kanban board = a presentation over the
  enumeration (belt = status; FINDING: the house's WIP=1 naturally
  runs as a pull — the board would photograph an existing
  discipline); perhaps the PALACE itself = the spatial view (vitrea
  or a tile consumer). CULTURAL CAUTION: processes = rituals that
  are invoked, never drums that beat — pull, not push.
- 2026-07-22: RE-HOUSING (2026-07-22): the previous note ("K5 PLAN
  FROM CONVERSATION") treated pieces of the CORE as K5 candidates.
  On re-reading the parked item's body, K5 = the PALACE proper
  (rooms / volumes / NPCs, the ~800-line second-generation vision in
  bun-libraries/docs/, the leak caution: a module on top of the
  core). The core pieces (first-class receipts, enumeration, closing
  gate, actor stream, note review, kanban later) were migrated to
  their own parked item: 01KY57P2WD "Gesta K4.5: core affordances".
  The split honours the leak caution itself: those pieces are CORE,
  and the palace as tenant FEEDS on them (rooms consume the
  enumeration, rendering consumes the actor stream). K5 stays pure
  palace; before pulling it: read the four vision sources in
  bun-libraries/docs/.

## Original (Latin)
titulus: Gesta K5: palatium

corpus: Palatium: cubicula/volumina/NPC + FTS per familiam; ancorae entium pro slugs (ancorae tabularii in res ipsas monstrant). Fontes visionis: bun-libraries/docs/memory-palace.md + palace-2.md + palace-v2-rendering.md + npc-spec.md (~800 lineae, generationes II). CAUTIO ex foundation-roadmap: palatium in nucleum TS EFFLUXIT (FTS-skip, bootstrap, listEntities implicata) - aedificandum ut MODULUS/tenens verus super nucleo, numquam membrum innatum. Post K4 (rami primum - palatium indices per-ramum in TS postulavit).

## Audit (2026-12-15)
verdict: still valid
evidence: no palace (palatium) code anywhere in gesta/, lib/ or
  include/; the word appears only in specs and gesta/phase-log.md
  (line 1025: "PROXIMUM: K5 palatium (parcum 01KXP9XNE4 parcatum").
  The core pieces split off to 01KY57P2WD were pulled (phase-log.md
  1153-1184, "K4.5 FRUSTUM 1 - FLUMEN ACTORUM"). The four vision
  sources under bun-libraries/docs/ are not in the rhubarb repository,
  so I could not check that they still exist.
suggest: keep
