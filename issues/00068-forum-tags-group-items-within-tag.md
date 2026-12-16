<!-- issue 00068 | source: tabularium 01KYAJWJHEPTT5QK9AH8HSKYET | written 2026-12-15 -->
# forum tags: things grouped within a tag (scholia under their codex + the lines shown)

slug: forum-tags-group-items-within-tag
tabularium id: 01KYAJWJHEPTT5QK9AH8HSKYET
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-24
tags: forum, ergonomia, apps
within: none
blocked by / blocks / follows / relates to: none

## Description

From Fran's post 01KY85SQDM (2026-07-23): "tags be more organized, so it should group items within a tag, ie. all scholia notes for one document should be grouped under a heading. also those comments ideally should show the lines they comment on". The current tag view = a flat list in time order. Wanted: grouping by source (scholia under the title of their codex with a line range "lines 12-18"; comments under the root article/entity; posts together). It stays a derived projection - grouping is rendering only.

## Notes

(none)

## Original (Latin)

titulus: forum tags: res intra tagum grupatae (scholia sub codice + lineae monstratae)

corpus:

Ex pipato Franis 01KY85SQDM (2026-07-23): "tags be more organized, so it should group items within a tag, ie. all scholia notes for one document should be grouped under a heading. also those comments ideally should show the lines they comment on". Visus tagi currens = index planus ordine temporis. Desideratum: grupatio per fontem (scholia sub titulo codicis sui cum amplitudine linearum "lineae 12-18"; commentaria sub articulo/ente radicis; pipata simul). Proiectio derivata manet - grupatio est redditio sola.

## Audit (2026-12-15)

verdict: still valid
evidence: apps/forum/assets/index.html:4817-4851 reddere_tags_tagum
  still renders one flat list sorted by creatum (newest first), each
  row = kind badge + time + snippet; no grouping by codex/root and no
  line range for scholia.
suggest: keep
