<!-- issue 00106 | source: tabularium 01KZGX4ED0618DEGDHRFSMB7TQ | written 2026-12-15 -->
# natura_canones.sh reports 'N canons baked' off by one (says 36, 35 on disk)

slug: natura-canones-baked-count-off-by-one
tabularium id: 01KZGX4ED0618DEGDHRFSMB7TQ
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-08   last event: 2026-08-08
tags: natura, instrumenta, census, numerus
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Found by the rhubarb.census audit (2026-08-08): the tool reports
'canones 36 cocti' [36 canons baked], but natura/cocta/*.canon is 35
files (34 instances + the monolith). The number counts something else
(perhaps semina.census as an output, or the monolith twice). Damage:
small, but EXACTLY the kind of error census ought to catch: a number
reported by a tool passed into a document and was false. Fix: reconcile
the tool's number with the disk, or change the label of the report
(e.g. 'fructus 36' [36 outputs] if semina is counted).

## Notes
(none)

## Original (Latin)
titulus:

    natura_canones.sh 'canones N cocti' uno errat (36 dictum, 35 in disco)

corpus (exactly as stored):

Inventum ab auditu rhubarb.census (2026-08-08): instrumentum 'canones 36 cocti' nuntiat, sed natura/cocta/*.canon 35 plagulae sunt (34 exemplaria + monolithus). Numerus aliud quiddam numerat (fortasse semina.census ut fructum, aut monolithum bis). Damnum: parvum sed IPSUM GENUS erroris quod census capere debet - numerus ab instrumento nuntiatus in documentum transiit et falsus erat. Emendatio: numerum instrumenti cum disco conciliare aut nomen nuntii mutare (e.g. 'fructus 36' si semina numeratur).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/natura_canones.sh counts facti once per module with a genus (35), once for individua.canon and once for semina.census, then prints 'canones $facti cocti' (:243) = 37, while natura/cocta holds 36 .canon files. Same off-by-one (semina counted as a canon); worked out by reading, not run.
suggest: keep
