<!-- issue 00163 | source: tabularium 01M1QRQD9YVM7XCTXAE3XK9M2A | written 2026-12-15 -->
# stml CLI: a parse refusal does not name the status (only 'vitium')

slug: stml-cli-parse-error-unnamed
tabularium id: 01M1QRQD9YVM7XCTXAE3XK9M2A
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-05   last event: 2026-09-05
tags: stml, instrumentum, usabilitas, diagnostica
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Measured 2026-09-04 in the STML reference proofs: 'stml formare' over
'<p>a < b</p>' or "<x a='b'/>" prints 'via:1:12: vitium' [path:1:12:
error] — the StmlStatus (SYNTAXIS, ATTRIBUTUM, TAG_NON_CLAUSUM...) is
never shown, because tools/stml.c prints only lectum.error, which is
empty except for MULTILINEA.

Expansion errors are reported BY NAME (a table of 31 entries) —
parsing deserves the same dignity: a table of StmlStatus names + a
reason in resultus.error wherever the parser knows it (single quote,
badly starting name, unclosed tag). Benefit: a new STML author
understands the error without reading the source.

## Notes

(none)

## Original (Latin)

titulus: stml CLI: recusatio parsationis statum non nominat ('vitium' solum)

corpus: Mensuratum 2026-09-04 in probis referentiae STML: 'stml formare' super '<p>a < b</p>' aut '<x a='b'/>' imprimit 'via:1:12: vitium' - StmlStatus (SYNTAXIS, ATTRIBUTUM, TAG_NON_CLAUSUM...) numquam ostenditur, quia tools/stml.c lectum.error solum imprimit quod vacuum est nisi MULTILINEA. Vitia expansionis NOMINE feruntur (tabula 31 entrium) - parsatio eandem dignitatem meret: tabula nominum StmlStatus + causa in resultus.error ubi parser eam novit (quota simplex, titulus male incipiens, tag non clausum). Fructus: auctor STML novus sine lectione fontis errorem intellegit.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/stml.c:219-228 still prints lectum.error, or the
  literal "vitium" when it is empty. lib/stml.c _errorem_ponere
  (2347-2360) sets only status, line and column, never a message, and
  there is no StmlStatus name table in lib/ or include/ (grep).
suggest: keep
