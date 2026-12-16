<!-- issue 00079 | source: tabularium 01KYJN2X4GNAWQ06N2RPXGS528 | written 2026-12-15 -->
# fines_tactae (limits hit) in the verdicts of legatus and percursus: siblings of examen's refusal

slug: limits-hit-verdict-legatus-percursus
tabularium id: 01KYJN2X4GNAWQ06N2RPXGS528
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-27   last event: 2026-07-27
tags: silva, examen, legatus, lint, vigilia
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

From 01KXS2ETAE (2026-07-27): examen now returns RECUSO [I refuse] when parsura->fines_tactae [the parse hit its limits] (a truncated expansion = a fake judgement). Two siblings still have the same form of lie: (1) LEGATUS [the editor language-server agent] - a huge file opened in the editor would publish phantom diagnostics (it never consults the limits); the cost today is near zero because files that huge are generated and not edited, but the form of the lie is the same. (2) PERCURSUS [the corpus sweep] - it prints a '[fines tactae]' line per file (a clear channel exists) but the verdict column of the same file carries a fake ACCIPE/REICE [accept/reject]; the -corpus baseline lever reads it. A small fix in both places: verdict RECUSO where fines_tactae, as in examen. Beware: changing the verdict column touches the baseline format - the diff lever must be taught.

## Notes

(none)

## Original (Latin)

titulus: fines_tactae in verdictis legati et percursus: fratres recusationis examinis

corpus:

Ex 01KXS2ETAE (2026-07-27): examen nunc RECUSO reddit cum parsura->fines_tactae (expansio trunca = iudicium fictum). Duo fratres eandem mendacii formam adhuc habent: (1) LEGATUS - plagula ingens in editore aperta diagnostica phantasmata publicaret (fines numquam consulit); pretium hodie prope nullum quia plagulae tam ingentes generatae sunt et non eduntur, sed forma mendacii eadem. (2) PERCURSUS - lineam '[fines tactae]' per plagulam imprimit (canalis clarus exsistit) sed columna verdicti eiusdem plagulae ACCIPE/REICE fictum fert; baseline vectis -corpus eam legit. Sanatio parva utrobique: verdictum RECUSO ubi fines_tactae, ut in examine. Cave: mutatio columnae verdicti formam baselineae tangit - vectis diff docendus.

## Audit (2026-12-15)

verdict: still valid
evidence: examen's shared judgement path refuses on limits
  (silva/instrumenta/silva_iudicium.c:243, recusatum = VERUM when
  parsura->fines_tactae). percursus
  (silva/instrumenta/principalia/percursus.c:799-803) still only
  prints "[fines tactae] <file>" and counts it; its verdict lines
  (REICE at 966/972, summary at 1336) never consult fines_tactae and
  there is no RECUSO verdict in the file. officina/instrumenta/
  legatus.c does not mention fines_tactae at all; it analyses through
  praeparator_analysare (line 1358) and publishes diagnostics
  regardless.
suggest: keep
