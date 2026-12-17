<!-- issue 00102 | source: tabularium 01KZBGTDG3VY4AQFTVX21G51W5 | written 2026-12-15 -->
# natura in forum: an ergonomic, tutorial-led UI, accessibility first

slug: natura-forum-ergonomic-tutorial-ui
tabularium id: 01KZBGTDG3VY4AQFTVX21G51W5
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-08-06   last event: 2026-08-06
tags: natura, forum, ergonomia, visio
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
When natura [the semantic genus library] is integrated into forum (a
genus importer; the apparatus as a list of questions when a thing is
created), part of the experiment: a highly ergonomic and
"tutorial-ified" UI, a semantic library accessible in every possible
way. Not only a tool for experts: an introductory path that teaches
while it is used. Places for the exercise: how the apparatus (-a)
lives in the UI; how a genus is chosen without knowing the whole
taxonomy. Comes first: loading (lib/natura.c) + a first consumer (the
apparatus in C).

## Notes
(none)

## Original (Latin)
titulus:

    Natura in foro: UI ergonomica + tutorial - accessibilitas summa

corpus (exactly as stored):

Cum natura in forum integretur (importator generum, apparatus ut index quaestionum in creatione rei), pars experimentī: UI valde ergonomica et "tutorial-ificata" - bibliotheca semantica accessibilis quibuscumque modis. Non solum instrumentum peritōrum: via introductōria quae docet dum adhibetur. Sedes exercitii: quomodo apparatus (-a) in UI vivat; quomodo genus eligatur sine cognitione taxonomiae totius. Praecedit: onus (lib/natura.c) + consumptor primus (apparatus in C).

## Audit (2026-12-15)
verdict: cannot tell
evidence: apps/forum/forum.c reads natura's output (CHARTA_SEMINA_VIA natura/cocta/semina.census, CHARTA_CANON_VIA natura/cocta/individua.canon, :464-465), so some integration exists; whether a tutorial-led genus picker exists in the UI was not checked.
suggest: keep
