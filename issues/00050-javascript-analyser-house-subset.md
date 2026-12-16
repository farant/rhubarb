<!-- issue 00050 | source: tabularium 01KY0P4R0VM8EW9BC3SER90J7Y | written 2026-12-15 -->
# A JavaScript analyser (silva-shaped, for a house subset)

slug: javascript-analyser-house-subset
tabularium id: 01KY0P4R0VM8EW9BC3SER90J7Y
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-07-20 (no later event)
tags: grammatica, visio

## Description
A JS parser like silva [the C parser library] is for C. KEY DECISION:
just as C89 was chosen, choose a house subset of JS (ES5-strict-like)
and analyse / judge that — not the whole of ES2023. The dragons of
full JS: ASI (automatic semicolon insertion), the regex-literal vs
division ambiguity (the lexer needs the parser's context), template
literals. A house subset avoids these dragons. First consumer: vitrea's
web components (an examen [linter] for our own JS).

## Notes
(none)

## Original (Latin)
titulus: analyzator JavaScript (silva-formis, subsetum domesticum)

corpus: Parser JS sicut silva pro C. DECISIO CLAVIS: sicut C89 electum est, subsetum JS domesticum eligere (ES5-strict-formis) et id analyzare/iudicare — non ES2023 totum. Dracones JS pleni: ASI (semicolonorum insertio automatica), ambiguitas regex-literalis vs divisionis (lexer contextum parseris eget), template literals. Subsetum domesticum hos dracones vitat. Consumptor primus: componentia web vitreae (examen pro JS nostro).

## Audit (2026-12-15)
verdict: partly done
evidence: a JS lexer exists (include/js_lexema.h, lib/js_lexema.c,
  lib/js_lexema.worklog.md); I found no JS parser or analyser
  (searched for js_arbor / js_parsare headers).
suggest: keep (note the lexer step in the ticket)
