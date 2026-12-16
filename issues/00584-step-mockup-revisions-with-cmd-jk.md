<!-- issue 00584 | source: tabularium 01M6RSNZF3HQ1MKQV1J0DGSWJQ | written 2026-12-15 -->
# negotia: Cmd+J/K step through a mock-up's revisions (most recent on top)

slug: step-mockup-revisions-with-cmd-jk
tabularium id: 01M6RSNZF3HQ1MKQV1J0DGSWJQ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-06   last event: 2026-11-06
tags: negotia, negotia-paginae, adumbratio, vicus, claves
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

Fran, 2026-11-06: on a mock-up page Cmd+K = the more recent
revision, Cmd+J = the older (H/L across pages, J/K across time, as
in vim); a page always opens on the most recent. The foundation is
there: negotia_paginae_revisiones (T1), full images per act.
Claude's proposal (Fran has not yet approved it): a header "rev 3/5
· moment" (the old one dimmed); a new revision arriving while an
old one is viewed - if on the most recent, follow it; if on an old
one, stay; the position = a persistent field of the pane, not in the
$projects argument; J/K do nothing on other pages. Technical
question: can a pane claim a Cmd key for itself, or is it a vicus
[UI shell] shortcut that tells the pane to step? Place in the plan:
T3b after T3.

## Notes
(none)

## Original (Latin)
titulus: negotia: Cmd+J/K revisiones adumbrationis percurrunt (recentissima summa)

corpus:
Franus 2026-11-06: in pagina adumbrationis Cmd+K = revisio recentior, Cmd+J = vetustior (H/L per paginas, J/K per tempus, ut vim); pagina semper in recentissima aperitur. Fundamentum adest: negotia_paginae_revisiones (T1), imagines plenae per actum. Propositum Claudii (Franus nondum approbavit): caput "rev 3/5 · momentum" (vetus obscuratum); revisio nova dum vetus videtur - in recentissima sequitur, in vetere manet; positio = campus lateris persistens, non in argumento $projects; J/K nihil in ceteris paginis. Quaestio technica: latus clavem Cmd sibi vindicare potest, an brevitas vici quae latus gradi iubet? Locus in plano: T3b post T3.

## Audit (2026-12-15)
verdict: already done
evidence: ea4d6ca24 (2026-11-06 12:03 -0500, in HEAD) "negotia
  paginae T3b: revisiones adumbrationis per Cmd+J / Cmd+K": keys
  "s-k" / "s-j" (Cmd + letter) in include/membrum__praecepta.h, a
  "revisio" field in negotia_visus (empty = most recent, follows new
  revisions; an old one stays fixed), header "Mock-up · <id> · rev
  N/M". Committed about an hour after the ticket was written.
suggest: close
