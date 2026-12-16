<!-- issue 00091 | source: tabularium 01KYT4TK13DQHN1GNA598WHPJR | written 2026-12-15 -->
# Forum: the editor should autosave its draft

slug: forum-editor-autosave-draft
tabularium id: 01KYT4TK13DQHN1GNA598WHPJR
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-30   last event: 2026-07-30
tags: forum, apps, ergonomia
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Fran LOST a long, partly written article by closing the app before it
was saved (forum article 01KYSPA4JB was rewritten from screenshots: a
good result, but a real loss). Wanted: the editor's state stored in
localStorage keyed by res_id (a new article gets a key of its own),
and restored when the editor opens; the alternative is periodic saving
as a draft. If localStorage is enough, nothing is needed on the daemon
side. The app must never again swallow a long piece of writing.

## Notes
(none)

## Original (Latin)
titulus:

    forum: libellus editoris sponte servatus (autosave)

corpus (exactly as stored):

Fran articulum longum parte scriptum PERDIDIT claudendo app ante servationem (articulus fori 01KYSPA4JB rescriptus per capturas - fructus bonus, damnum verum). Desideratum: status editoris in localStorage conditus per res_id (articulo novo clavis propria), restitutio in apertione editoris; alternativa = servatio periodica ut conditum. Si localStorage sufficit, nihil daemon-latus necessarium. App numquam iterum libellum longum vorare debet.

## Audit (2026-12-15)
verdict: still valid
evidence: apps/forum/assets/index.html has no localStorage use and no draft-restore logic (grep for localStorage finds only a stub in apps/forum/assets/probatio_fori.js:84, a test shim).
suggest: keep
