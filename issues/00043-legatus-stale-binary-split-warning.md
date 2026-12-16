<!-- issue 00043 | source: tabularium 01KXTY0RMN3ZE7MW1SCFW1HEQH | written 2026-12-15 -->
# legatus staleness warning: tell safe reading apart from stale judgement (stale binary)

slug: legatus-stale-binary-split-warning
tabularium id: 01KXTY0RMN3ZE7MW1SCFW1HEQH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-07-18 (no later event)
tags: legatus, mcp, ergonomia, vigilia

## Description
A finding of the flow-1 session (2026-07-18): through the whole arc
(4 regenerations of the amalgamation) the legatus [the code-intelligence
language server / MCP server] resident ran on a stale binary. The
STALENESS WARNING rightly warned, but the undifferentiated message kept
me away from ALL of legatus — I substituted manual grepping for
corpus / symbolum / nexus (~15 searches for structures across the
session: TypusC89, SilvaToken, SemanticaSymbolum, table accessors...)
even though READING under a stale binary is SAFE (sources are parsed
by the same grammar — lazy revalidation reads the fresh files on
disk; only JUDGEMENT (diagnostics) needs the new engine).

WANTED: a two-part staleness message — "stale binary: reading
(corpus / symbolum / vocantes [callers] / inclusiones [includes]) is
SAFE; judgement (diagnostics) reflects the old engine — /reload-plugins
refreshes". A small text change, a big opening of behaviour (the bench
reflex is kept during an active arc). Supporting data for LEGATUSD
(self-renewal): a typical source-editing session has the resident
stale most of the time.

## Notes
(none)

## Original (Latin)
titulus: Vigilia legati: distinguere lectionem tutam a iudicio vetusto (binario stali)

corpus: Inventum sessionis fluxus-1 (2026-07-18): per arcum totum (4 regenerationes amalgamatis) residens legati binario vetusto currebat; CAUTIO VIGILIAE recte monuit, sed nuntius indiscretus me a TOTO legati arcuit — corpus/symbolum/nexus grep-ationibus manualibus substitui (~15 quaesitiones structurarum trans sessionem: TypusC89, SilvaToken, SemanticaSymbolum, accessores tabularum...) quamquam LECTIO sub binario vetusto TUTA est (fontes eodem grammatico parsantur — revalidatio pigra plagulas disci recentes legit; solum IUDICIUM (diagnostica) machinam novam eget). DESIDERATUM: nuntius vigiliae bifidus — "binario vetusto: lectio (corpus/symbolum/vocantes/inclusiones) TUTA; iudicium (diagnostica) machinam veterem refert — /reload-plugins renovat". Mutatio textus parva, apertura morum magna (reflexus benchi sub arcu activo servatur). Datum adiuvans pro LEGATUSD (renovatio sui): sessio typica fontes-editans residentem plurimo tempore stalum habet.

## Audit (2026-12-15)
verdict: still valid
evidence: the warnings are still undifferentiated:
  lib/vigilia.c 225-233 ("CAUTIO VIGILIAE: binarium in disco novius me
  - instrumentum renovare voca ..." / "fontes me superant ...") and
  officina/instrumenta/legatus.c 1525-1527 ("VIGILIA LEGATI (status
  residentis, non plagulae): ... /reload-plugins renovat"). Neither
  says reading is safe. The pain is smaller now: legatus has
  self-renewal (legatus.c 180, "renovatio sui (01KY4185QN)") and the
  message points to a renovare tool.
suggest: keep (or rewrite to a one-line text change in lib/vigilia.c)
