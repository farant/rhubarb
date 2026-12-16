<!-- issue 00187 | source: tabularium 01M2RJG728PQXQH24R816QXH13 | written 2026-12-15 -->
# html keeps no parse errors although the html5lib corpus already carries 1625 #errors sections (the oracle is lying on disk)

slug: html-report-parse-errors-html5lib
tabularium id: 01M2RJG728PQXQH24R816QXH13
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: html, diagnostica, materia, html5lib, oraculum
within: none
blocked by / blocks / follows / relates to: none

## Description
MEASURED 2026-09-17 at the close of the materia-sedes [materia
positions] arc.

STATUS: html declares NO diagnostics (html.registrum.stml: diagnosticum
0, absentia 0, vacua 0) and the parser keeps NO parse errors - 'error'
appears only twice in html/fontes/html_arbor.c, both times in a COMMENT
quoting the specification ('parse error, ignore the token'). That is: we
follow the specification correctly, but what the spec calls an ERROR
passes silently.

THE ORACLE IS ALREADY HERE, and this is the finding: the html5lib corpus
we already have (54 .dat files in probationes/fixa/html/html5lib/)
carries 1625 '#errors' sections over 1708 cases, with 5548 error lines.
We read none of them. Other gates judge the same corpus by its
'#document' sections (pin 1504/1700, fragments 155/184); the '#errors'
section lies untouched.

SO: this wanted item does NOT need a new corpus, nor a network fetch.
The data is on disk, committed, and already read by the oracle gate -
just another section of the same file.

WORK (estimate):
I.   Declare what is declarable (missing place, bad kind) in
     html.registrum.stml - the same shape that crusta and css follow;
     the seal does not move.
II.  What leaves no trace in the tree (ignored tag, wrong order): emit
     it from the parser through 'emissa' [emitted items] - the same path
     that crusta uses for 'ramus/probatio'.
III. Read the '#errors' section in the oracle gate and set a RISING pin,
     like the other pins.

CAUTION ABOUT NUMBERS: the materia-sedes spec par. 15 (AUDIENDA IX
[to-be-heard item 9]) said '63 lines of html_arbor.c name errors,
counted by grep, not audited'. That number is FALSE: the true number is
2. Where 63 came from is unknown - it is not reproduced. Corrected in
spec par. 16. LESSON: a number counted by grep and marked 'not audited'
still migrates into a spec and takes on authority; things TO BE CHECKED
must BE CHECKED.

LINK: the materia-sedes arc (01M2PSWHM0) left this named as future
work; crusta and css already show the shape.

## Notes
(none)

## Original (Latin)
titulus: html errores parsurae nullos servat dum corpus html5lib MDCXXV sectiones #errors iam ferat (oraculum in disco iacet)

corpus:
```
MENSURATUM 2026-09-17 in clausura arcus materia-sedes.

STATUS: html diagnostica NULLA declarat (html.registrum.stml:
diagnosticum 0, absentia 0, vacua 0) et parsator errores parsurae
NULLOS servat - 'error' bis solum in html/fontes/html_arbor.c apparet,
utroque loco in COMMENTARIO specificationem citante ('parse error,
ignore the token'). Id est: specificationem sequimur recte, sed quod
spec ERRATUM vocat silentio transit.

ORACULUM IAM ADEST, hoc inventum est: corpus html5lib quod iam
habemus (LIV plagulae .dat in probationes/fixa/html/html5lib/) fert
MDCXXV sectiones '#errors' super MDCCVIII casus, cum V,DXLVIII lineis
erroris. Nihil earum legimus. Aliae portae corpus idem per sectiones
'#document' iudicant (pinna 1504/1700, fragmenta 155/184); sectio
'#errors' intacta iacet.

ERGO: hoc desideratum corpus novum NON poscit, nec fetus retis. Datum
in disco est, commissum, et a porta oraculi iam legitur - alia sola
sectio eiusdem plagulae.

OPUS (aestimatio):
I.   Declarare quod declarabile est (locus absens, genus malum) in
     html.registrum.stml - forma eadem quam crusta et css sequuntur;
     sigillum non movetur.
II.  Quod vestigium in arbore non relinquit (tag neglectum, ordo
     falsus) per 'emissa' a parsatore emittere - via eadem quam
     crusta pro 'ramus/probatio' adhibet.
III. Sectionem '#errors' in porta oraculi legere et pinnam ASCENDENTEM
     ponere, ut pinnae ceterae.

CAUTIO DE NUMERIS: spec materia-sedes par. XV (AUDIENDA IX) dicebat
'LXIII lineas html_arbor.c errores nominare, per grep numeratas, non
auditas'. Numerus ille FALSUS est: numerus verus est II. Unde LXIII
venerit ignoratur - non reproducitur. Correctum in spec par. XVI.
LECTIO: numerus per grep numeratus et 'non auditus' notatus tamen in
spec migrat et auctoritatem sumit; AUDIENDA sunt AUDIENDA.

NEXUS: arcus materia-sedes (01M2PSWHM0) hoc ut futurum nominatum
reliquit; crusta et css formam iam monstrant.
```

## Audit (2026-12-15)
verdict: partly done
evidence: html/grammatica/html.registrum.stml:105 now declares a
  `diagnosticum` ("tag clausurae sine pari, aut lexema quod HTML5
  neglegit") on the bad-element kind, and line 111 records a
  measurement of 2026-09-19 that split innocent whitespace into its own
  kind - so step I is begun. Step III is not: probatio_html_oraculum.c
  contains no '#errors'; the only '#errors' text is in
  probatio_html_exempla.c:180-194, a reader-contract fixture that skips
  the section. html_arbor.c still keeps no parse-error list (the word
  'error' appears only in spec-quoting comments, lines 551, 1507, 1553,
  1601). Step II (emitting traceless errors) not found.
suggest: rewrite (narrow to steps II and III: emit traceless parse
  errors and read the html5lib '#errors' sections with a rising pin)
