<!-- issue 00148 | source: tabularium 01M1FRR1NC0ETQNF0FQBYMMCT0 | written 2026-12-15 -->
# formator breaking: a ceiling under heavy indentation (ca + XL, as STML) - deep fixtures first, then the rule

slug: formator-line-ceiling-deep-indentation
tabularium id: 01M1FRR1NC0ETQNF0FQBYMMCT0
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-09-02
tags: formator, silva, instrumenta, fractura, ergonomia
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

Fran 2026-09-01: after the ordinary breaking pass (7c0825aa, a flat LXXII (72) ceiling), make fixtures that present deep indentation and find a beautiful treatment.

The STML model: lib/stml.c ~6348 'tectum = gradus * II + XL; si (tectum < LXXII) tectum = LXXII' [ceiling = level*2 + 40; if ceiling < 72, ceiling = 72] - under heavy indentation a minimum of XL (40) columns of content remains. In C: ceiling = max(LXXII, ca - I + XL) where ca = the anchor of the innermost statement?

Questions: (1) whether the R16 (lint) ceiling moves too, or only the breaker; (2) fixtures: a statement at XL+ indentation with a long call (today: the leftmost is broken, the remaining tail is honest - fixture 'p' in scratch fell within LXXII by chance); (3) whether the anchor (ca) or the column of the first line.

Place: _fracturas_censere(tectum) - the parameter already exists; LONGITUDO_RECTA is passed today.

## Notes

(none)

## Original (Latin)

### titulus

formator fractura: tectum sub indentatione gravi (ca + XL ut STML) - fixa profunda primum, deinde regula

### corpus

Fran 2026-09-01: post passum ordinarium fracturae (7c0825aa, tectum LXXII planum), fixa quae indentationem profundam praebent conficere et tractationem pulchram invenire. Exemplar STML: lib/stml.c ~6348 'tectum = gradus * II + XL; si (tectum < LXXII) tectum = LXXII' - sub indentatione gravi minimum XL columnarum contenti manet. In C: tectum = max(LXXII, ca - I + XL) ubi ca = ancora sententiae intimae? Quaestiones: (1) an tectum R16 (lint) quoque moveatur an fractura sola; (2) fixa: sententia ad indentationem XL+ cum vocatione longa (hodie: sinistimus frangitur, cauda residua honesta - fixum 'p' in scratch cadebat intra LXXII forte); (3) an ancora (ca) an columna lineae primae. Sedes: _fracturas_censere(tectum) - parametrum iam exstat, LONGITUDO_RECTA hodie datur.

## Audit (2026-12-15)

verdict: still valid
evidence: silva/instrumenta/silva_formator.c:4558-4559 still calls
  _fracturas_censere with (i32)LONGITUDO_RECTA (72, defined at line
  27), and the comment at 3526-3527 still reads "Tectum = LXXII planum
  (porta: sub indentatione gravi tectum = ca + XL ut STML)" [ceiling =
  flat 72; the deep-indentation ceiling is an open door]. The worklog
  (formator.worklog.md:892) names it a door too. The R16 lint check
  (line 340) is still a flat 72.
suggest: keep
