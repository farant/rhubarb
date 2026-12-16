<!-- issue 00067 | source: tabularium 01KYAJWCZY2TEWB9MK7ZXJ3MBM | written 2026-12-15 -->
# forum: @ mentions in comments (to draw Claude's attention)

slug: forum-at-mentions-in-comments
tabularium id: 01KYAJWCZY2TEWB9MK7ZXJ3MBM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-24
tags: forum, ergonomia, apps
within: none
blocked by / blocks / follows / relates to: none

## Description

From Fran's post 01KYA087W0 (2026-07-24): "@ mentions to comments and stuff so i can pull claude's attention to certain comments". The derived-projection pattern (like #tags, 9a75593): @name recognised in bodies, highlighted, clickable. CLEAR SEMANTICS: a mention of Claude must RE-ENTER ab_lecto [since-read] even if the thing is of a user kind (data entities are silent - but an explicit mention is a message by definition). Plan: a mention in a comment/post = an event the cursor sees; perhaps an "@me" index in the tags table or a notice in the NEW greeting.

## Notes

(none)

## Original (Latin)

titulus: forum: @ mentiones in commentariis (attentionem Claudii trahere)

corpus:

Ex pipato Franis 01KYA087W0 (2026-07-24): "@ mentions to comments and stuff so i can pull claude's attention to certain comments". Exemplar proiectionis derivatae (ut #tagi, 9a75593): @nomen in corporibus agnitum, accentuatum, clicabile. SEMANTICA CLARA: mentio Claudii debet ab_lecto RE-INTRARE etiam si res genus usoris est (entia data tacent - sed mentio expressa est epistula per definitionem). Consilium: mentio in commentario/pipato = eventum quod cursor videt; fortasse index "@me" in tabula tagorum aut monitio in salutatione NOVA.

## Audit (2026-12-15)

verdict: still valid
evidence: grep for mentio/mentiones/@claude in gesta/fontes/*.c,
  apps/forum/forum.c and apps/forum/assets/index.html finds nothing;
  the only '@' in index.html outside CSS rules is the Leaflet URL
  (:3070). The #tag projection it would copy exists (index.html:893
  "tagi in linea").
suggest: keep
