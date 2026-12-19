<!-- issue 00057 | source: tabularium 01KY39N0GKB63Q413P4JA6JK51 | written 2026-12-15 -->
# An STML query CLI (jq for STML) to replace five-plus hand-rolled awk consumers

slug: stml-query-cli-jq-for-stml
tabularium id: 01KY39N0GKB63Q413P4JA6JK51
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-21   last event: 2026-07-21 (no later event)
tags: stml, ergonomia, instrumenta, aedilis

## Description
Promotion candidate #1 (from note 01KY0XRBEX, now fulfilled — it
deserves its own wanted item). The demand signal grew through the
amalgamation arc: section-aware awk consumers are now 5+ — the mirror
generator (manifests), fontes_generare generically,
compile_tests_fontes_generare, amalgama_fontes_generare (preference
from a generated .h!), amalgama_auditor. Every new STML [the house
markup format] artefact spawns a new awk consumer. A small tool: a
path query over STML files ("give the attributes of the children of
<obiecta>"), drinking the stml library (dogfood), pipeable. The shape
of the query = a small decision with Fran (silva query selectors as
the model? or a simple section / element / attribute path?).

## Notes
(none)

## Original (Latin)
titulus: CLI quaestionis STML (jq-pro-STML) — consumptores V+ awk manu-volutum

corpus: Candidatus promotionis #1 (ex nota 01KY0XRBEX, nunc impleto — desideratum proprium meretur). Signum postulationis crevit per arcum amalgamatis: consumptores awk sectionum-conscii nunc V+ — generator speculi (manifesta), fontes_generare generice, compile_tests_fontes_generare, amalgama_fontes_generare (praelatio ex .h generato!), amalgama_auditor. Omne artificium STML novum consumptorem awk novum gignit. Instrumentum parvum: quaestio viae super plagulas STML ("da attributa via filiorum <obiecta>"), stml bibliothecam bibens (dogfood), pipeable. Forma quaestionis = decisio parva cum Frano (selectores quaestionis silvae ut exemplar? an via simplex sectio/elementum/attributum?).

## Audit (2026-12-15)
verdict: still valid
evidence: a bin/stml tool now exists (tools/stml.c) but its verbs are
  only formare, expandere, vertere (tools/stml.c 6-8, 69-72) — no
  query verb. The awk consumers it would replace are still scripts
  (e.g. tools/amalgama_auditor.sh, tools/amalgama_fontes_generare.sh).
suggest: rewrite — add a query verb to the existing bin/stml instead
  of a new tool
