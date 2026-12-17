<!-- issue 00552 | source: tabularium 01M600Y5S8VY19NSW9YY7QZ98J | written 2026-12-15 -->
# silva.planta: neutralise a condition while keeping its uses (so -Werror does not trip on an unused variable or function)

slug: planta-neutralise-condition-keep-uses
tabularium id: 01M600Y5S8VY19NSW9YY7QZ98J
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: silva, planta, probationes

## Description
On 2026-10-27 about a quarter of the plants (planted faults: deliberate
code mutations that a test must catch) did not compile at first: the
removed condition left a variable or function unused (-Wunused-*), and
had to be rewritten as '&& FALSUM' / '|| VERUM' (&& false / || true);
anchors also broke in the middle of a token. A planta mode that
neutralises the condition while keeping its uses would save time.

## Notes
(none)

## Original (Latin)
titulus: silva.planta: condicionem neutralizare servatis usibus (-Werror: variabilis/functio vacua)

corpus: 2026-10-27 circa quarta pars plantarum primo non compilavit: condicio remota variabilem aut functionem vacuam reliquit (-Wunused-*), et rescribenda erat '&amp;&amp; FALSUM' / '|| VERUM'; ancorae etiam in medio lexemate fractae. Modus planta qui condicionem neutralizat usibus servatis tempus servaret.

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py:5455-5478, planta: a plain text replace
  (Editio.replace) followed by a clang -fsyntax-only preflight that
  refuses a non-compiling plant quickly ("planta non compilat"); there
  is no mode that neutralises a condition while keeping its uses.
suggest: keep
