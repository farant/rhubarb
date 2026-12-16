<!-- issue 00346 | source: tabularium 01M51C3CKQR01S244DHMFZB2KA | written 2026-12-15 -->
# A tasks/ folder in the repository: markdown tasks with front matter and an id (done ones to tasks/completed), which agents or people finish and which documentation-drift linters generate

slug: repo-tasks-folder-markdown-with-ids
tabularium id: 01M51C3CKQR01S244DHMFZB2KA
kind: wanted (nature: vision)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: tasks, automatio, documentatio, unitates-codicis, visio
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-15 (worktree quinta, U5a): a 'tasks' folder (like GitHub
issues): simple markdown with front matter, an id on each; file
[id].md or [id]-[kebab-slug].md; finished ones are moved to
tasks/completed (or similar).

Purpose: a second dimension of automation - processes that scripts
cannot fully carry out generate a TASK that an LLM agent or a person
later takes up. First example: hand-written documentation - a linter
notes when a documented unit/file has changed and creates a task
'review the documentation and the code'.

Claude (same session):
1. Drift = a content seal of the documented thing, kept in the
   document's front matter at the time of review; the linter computes
   today's seal (code units say which files make up the unit; the
   build's pattern 'inputs changed since verification').
2. DESIGN QUESTION: tasks/ and tabularium (the 'one house' life cycle
   - parked items, campaigns with orders for agents) overlap; to be
   decided before the first generator: tasks in the repository
   (tabularium keeps decisions/questions), or the linter writes
   campaign orders. Decision ...BA4W73 (tabularium is never read in
   order to decide an outcome) speaks for the repository.
3. tasks/ is a kind of unit (open/finished duties); the census counts
   it.

## Notes
(none)

## Original (Latin)
titulus: tasks/ in repositorio: opera markdown cum front matter et id
(tasks/completed) - automatio cui agentes aut homines finem dant;
lintra derivae documentorum ea generant

corpus: Fran 2026-10-15 (quinta, U5a): folder 'tasks' (ut GitHub
issues): markdown simplex cum front matter, id omni; plagula [id].md
aut [id]-[slug-kebab].md; perfecta in tasks/completed (aut simile)
moventur. Finis: dimensio altera automationis - processus quos scripta
plene facere nequeunt OPUS generant quod agens LLM aut homo postea
capit. Exemplum primum: documenta manu scripta - lintrum notat cum
unitas/plagula documentata mutata est et opus creat 'documenta et
codicem recense'. Claude (eadem sessio): (1) deriva = sigillum
contenti rei documentatae in front matter documenti tempore
recensionis; lintrum sigillum hodiernum computat (unitates codicis
dant quae plagulae unitatem faciunt; exemplar fabricae 'ingressus
mutati post verificationem'); (2) QUAESTIO DESIGNI: tasks/ et
tabularium (vita-cyclica 'una domus' - parca, expeditio cum ordinibus
pro agentibus) se tegunt; decidendum ante generatorem primum: opera in
repositorium (tabularium decreta/quaestiones servat) an lintrum
ordines expeditionis scribit; decretum …BA4W73 (tabularium numquam
legitur ut exitus decernatur) pro repositorio loquitur; (3) tasks/
genus unitatis est (munera aperta/perfecta), census eam numerat.

## Audit (2026-12-15)
verdict: still valid
evidence: no tasks/ (nor issues/) folder in rhubarb at dd41b2c2e; no
  documentation-drift linter found. The decision it cites,
  01M4J41WPW75GCNFAGHRBA4W73 ("what CHANGES a build or test stands in
  the repository; tabularium may point to it, but is never read to
  decide an outcome"), still stands. Bearing on it: the 2026-12-15
  work in the plan repository of writing rhubarb's issues as
  numbered markdown files (audits/2026-12-15/issues-draft and these
  drafts) is close to this idea.
suggest: keep (rewrite to point at the issues folder once it lands in
  rhubarb)
