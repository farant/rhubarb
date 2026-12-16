<!-- issue 00183 | source: tabularium 01M2NPNER4595QVJ7G2JY380C2 | written 2026-12-15 -->
# Generic read accessors in materia_nodus (token at a place, child at place and index, place absent), rewritten four times by clients

slug: generic-node-read-accessors-materia
tabularium id: 01M2NPNER4595QVJ7G2JY380C2
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-16   last event: 2026-09-16
tags: materia, api, crusta, html
within: none
blocked by / blocks / follows / relates to: none

## Description
After crusta [the shell parser client] P3 (2026-09-16): css, md, html and
crusta each rewrite, in their tests and views, the same three helpers
(_absens(nodus, locus), _tok(nodus, locus), _filius(nodus, locus, index))
over MateriaValor of kind NODUS/LISTA/TOKEN [node/list/token].

Generic accessors in materia_nodus.h (they know nothing about any
language, so M8 is kept): materia_nodus_token(nodus, locus),
materia_nodus_filius(nodus, locus, index),
materia_nodus_absens(nodus, locus).

Not urgent; do it when the fifth client (JS) rewrites the same thing.

Also to note: the builder pattern (a stack of levels: node + receiving
place + mode; closing = handing the node to the level below by the
registry's kind) is written twice, in html and crusta. After the third
instance (JS), extracting the language-free part should be considered,
not before (M8).

## Notes
(none)

## Original (Latin)
titulus: materia_nodus: accessores lectionis generici (token loci, filius loci et indicis, locus absens) - quater a clientibus rescripti

corpus:
```
Post crusta P3 (2026-09-16): css, md, html et crusta quisque in probationibus et visionibus eosdem tres adiutores rescribunt (_absens(nodus, locus), _tok(nodus, locus), _filius(nodus, locus, index) super MateriaValor genus NODUS/LISTA/TOKEN). Accessores generici in materia_nodus.h (nihil de lingua sciunt, ergo M8 servatur): materia_nodus_token(nodus, locus), materia_nodus_filius(nodus, locus, index), materia_nodus_absens(nodus, locus). Non urget; cum cliens quintus (JS) idem rescribat, tunc. Simul notandum: forma aedificatoris (acervus gradum: nodus + locus recipiens + modus; clausura = nodum gradui infra dare per speciem registri) in html et crusta bis scripta - post tertiam instantiam (JS) pars sine lingua extrahenda consideretur, non ante (M8).
```

## Audit (2026-12-15)
verdict: still valid
evidence: materia/fontes/materia_nodus.h declares only creare, ponere,
  appendere, lista_permutare, reponere, liberi (lines 280-341); no
  materia_nodus_token / _filius / _absens. Local helpers still exist,
  e.g. html/fontes/html_arbor.c:643 `_tok`, crusta/fontes/
  crusta_arbor.c:276 `_absens`, and `_tok/_absens/_filius` in
  html/probationes/probatio_html_arbor.c and crusta/probationes/
  probatio_crusta_arbor.c. The trigger (a fifth, JS client) has not
  come: no js client directory at the repository root.
suggest: keep
