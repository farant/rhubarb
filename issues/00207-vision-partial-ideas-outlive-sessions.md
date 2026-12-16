<!-- issue 00207 | source: tabularium 01M350KJFPZJWPT9HFM3GDG30M | written 2026-12-15 -->
# Tabularium vision: partial ideas live beyond a single session, floating and gradually refined, in a pipeline to tasks and implementation

slug: vision-partial-ideas-outlive-sessions
tabularium id: 01M350KJFPZJWPT9HFM3GDG30M
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-22   last event: 2026-09-22
tags: tabularium, gesta, visio, regio-tabularii, consilium
nature (alia.natura): visio (vision)
within: "Tabularii project management" (a regio [region], no status)
blocked by / blocks / follows / relates to: none besides the region

## Description
Fran's vision (his words, 2026-09-22): "pushing harder into using
tabularii as more of a thinking and planning layer to help keep track of
my plans and to develop / think them through in the kind of pipeline to
tasks and implementation. we're kind of doing this but usually the
lifetime is kind of really short where all the planning is happening in
a session and ends up in a plan markdown file or spec. but this would
involve a longer lifetime for partial ideas, etc that are able to be
floating and refined appropriately over time but longer than a given
session."

Today: tabularium holds the residue of thinking; the vision = tabularium
is the HOME of the idea, and a markdown file is a projection written at
the time the work is taken up. Proposed rules: the body of a parked item
= a live synthesis (rewritten as the idea moves; notes = history); every
floating idea carries at least one open question (question = the unit
of thinking work, parked item = the unit of state); a view of the
floating layer ordered by time (what was touched lately, what has gone
quiet).

## Notes
(none)

## Original (Latin)
titulus: VISIO tabularii: ideae partiales ultra sessionem unam vivunt, fluitantes et paulatim refinitae, in fluxu ad opera et implementationem

corpus:
```
Visio Frani (verba eius, 2026-09-22): "pushing harder into using tabularii as more of a thinking and planning layer to help keep track of my plans and to develop / think them through in the kind of pipeline to tasks and implementation. we're kind of doing this but usually the lifetime is kind of really short where all the planning is happening in a session and ends up in a plan markdown file or spec. but this would involve a longer lifetime for partial ideas, etc that are able to be floating and refined appropriately over time but longer than a given session." Hodie: tabularium residuum cogitationis tenet; visio = tabularium DOMUS ideae, plagula markdown proiectio ad tempus susceptionis scripta. Regulae propositae: corpus parci = synthesis viva (rescripta cum idea movetur; notae = historia); idea fluitans quaeque quaestionem apertam unam saltem fert (quaestio = unitas laboris cogitandi, parcum = unitas status); visus strati fluitantis tempore ordinatus (quid nuper tactum, quid tacuit).
```

## Audit (2026-12-15)
verdict: cannot tell
evidence: a vision fulfilled by practice, not by one feature. There is
  code touching it - gesta/fontes/tabularium.c:8518 speaks of
  "progressus operum in strato cogitationis" [progress of work in the
  thinking layer] - but the time-ordered view of the floating layer and
  the rule that every floating idea carries an open question were not
  checked.
suggest: keep as a standing vision
