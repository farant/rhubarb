<!-- issue 00342 | source: tabularium 01M512JYAZA5S99X6PZT44JPJA | written 2026-12-15 -->
# docs/bibliothecae/*.html (267 generated pages) have no build action, so their freshness is never judged

slug: library-doc-pages-lack-build-action
tabularium id: 01M512JYAZA5S99X6PZT44JPJA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: fabrica, generata, docs, unitates-codicis
within: (none)
blocked by / blocks / follows / relates to:
  - answered by note: "library pages: the input is the tabularium's
    INVENTARIUM (outside the repository), not the header alone"

## Description
Found 2026-10-15 (worktree quinta, code units U4, Fran's route A): the
generated-file mark is now read on line 2 after <!doctype, so the
generated-files gate (tools/generata_iudicare.sh, 'GENERATUM sine
iudicio' [generated without a judge]) sees 268 docs/ files as
generated, for none of which is the generator a build action. The
generator is docs/instrumenta/pagina_bibliothecae.py
(docs/instrumenta/regenerare.sh), in Python, outside the build.

Before (line 1 only) the gate did not see them: pages can go stale (a
library's header changed, the old page committed) with nobody judging.

Meanwhile: the class is EXCLUDED in the generated-files gate with a
reason and this ID.

Remedy: a build action for regenerating the docs (input: include/*.h
+ docs/instrumenta/*; output: docs/bibliothecae/*.html) - or, if the
cost is too great, a gate of its own. Also: a Python generator raises
the pythonica-thin-wrapper question (should the regular logic be in
C?).

(The title says 267 pages, the body 268 files.)

## Notes
(none)

## Original (Latin)
titulus: docs/bibliothecae/*.html (CCLXVII paginae GENERATAE) sine
actione fabricae - recentia numquam iudicata

corpus: Inventum 2026-10-15 (quinta, unitates-codicis U4, via A
Frani): signum generati nunc in linea II post <!doctype legitur, ergo
porta generata (tools/generata_iudicare.sh, 'GENERATUM sine iudicio')
CCLXVIII plagulas docs/ ut generatas videt quarum nullus generator est
actio fabricae - generator est docs/instrumenta/pagina_bibliothecae.py
(docs/instrumenta/regenerare.sh), Pythonicus, extra fabricam. Antea
(linea I sola) porta eas non videbat: paginae stalae fieri possunt
(caput bibliothecae mutatum, pagina vetus commissa) nemine iudicante.
Interim: classis EXCLUSA in porta generata cum causa et hoc ID.
Remedium: actio fabricae pro regeneratione docs (ingressus:
include/*.h + docs/instrumenta/*; exitus: docs/bibliothecae/*.html) -
aut, si sumptus nimius, porta propria. Etiam: generator Pythonicus =
pythonica-thin-wrapper quaestio (logica regularis in C?).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/generata_iudicare.sh:78 still excludes docs/*.html
  ("generator Pythonicus extra fabricam ... parcum …PT44JPJA"); no
  build action for docs/instrumenta/pagina_bibliothecae.py in
  aedificatio.stml or fabrica.stml (grep finds none);
  docs/bibliothecae/ now holds 273 files. Bearing on it: the decision
  "pythonica involucrum TENUE: logica quae regulariter currit in C"
  (Python stays a thin wrapper).
suggest: keep
