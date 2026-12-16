<!-- issue 00191 | source: tabularium 01M2RJKBA3Q3DWT9SCT5G2FM4P | written 2026-12-15 -->
# Diagnostics as ELEMENTS of the view (not only a list), so that STML templates can query errors over positions

slug: diagnostics-as-view-elements
tabularium id: 01M2RJKBA3Q3DWT9SCT5G2FM4P
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: materia, diagnostica, visio, exemplaria, lint
within: none
blocked by / blocks / follows / relates to: none

## Description
Future work named at the close of the materia-sedes [materia positions]
arc (01M2PSWHM0), 2026-09-17.

NOW: materia_diagnostica_derivare returns an Xar [growable array] of
MateriaDiagnosticum - a C list, ordered by (start, code). The tool
prints it; the Python side turns it into [Diagnosticum]. Best for a
person and for the edge.

BUT the tree itself does not carry them. So a TEMPLATE RULE
(silva.exemplaria, lint mode) cannot see them: templates run over the
STML projection, and the diagnostics lie outside it.

WHAT WOULD SOLVE IT: diagnostics written as elements in the view (the
'sedes' view already adorns them with positions), so that a rule could
write 'find every node with a diagnostic inside' or 'find a command that
carries diagnostic X', just as it now writes 'find a command with -nt'.

WHY NOT DONE ALREADY: deliberately deferred. The view is a PROJECTION of
the tree; the diagnostics are DERIVED over it. Mixing them into the view
opens a question the arc did not solve: is a view with diagnostics still
'the bare projection apart from position attributes'? Gate A2
(materia_sedes_verificare) ASSERTS it - view == bare projection apart
from sedes/octeti/visio [positions/bytes/view]. New elements would break
that law, so either the law must change or the elements must sit in
ANOTHER view (visio='diagnostica'?).

PROBABLE FIRST CONSUMER: the crusta linter over silva.exemplaria
(already named as next after this arc) - a rule that says 'this command
is bad AND here is an error' needs both at once.

SO: it should not be built before the linter really asks for it; then
the decision about the law of the view comes first, the implementation
second.

## Notes
(none)

## Original (Latin)
titulus: diagnostica ut ELEMENTA visionis (non sola lista) - ut exemplaria STML errores super sedes interrogare possint

corpus:
```
Futurum nominatum in clausura arcus materia-sedes (01M2PSWHM0),
2026-09-17.

NUNC: materia_diagnostica_derivare Xar de MateriaDiagnosticum reddit -
lista C, ordine (initium, codex). Instrumentum eam imprimit; pythonica
eam in [Diagnosticum] vertit. Optime pro homine et pro margine.

SED arbor ipsa eos non fert. Ergo REGULA EXEMPLARIUM (silva.exemplaria,
modus lint) eos videre non potest: exemplaria super proiectionem STML
currunt, et diagnostica extra eam iacent.

QUOD SOLVERET: diagnostica ut elementa in visione scripta (visio
'sedes' ea iam sedibus ornat), ut regula scribere possit 'inveni omnem
nodum cum diagnostico intra' aut 'inveni imperium quod diagnosticum
X fert', sicut nunc 'inveni imperium cum -nt' scribit.

CUR NON IAM FACTUM: consulto differtur. Visio est PROIECTIO arboris;
diagnostica sunt DERIVATA super eam. Ea in visionem miscere quaestionem
aperit quam arcus non solvit: estne visio cum diagnosticis adhuc
'proiectio nuda praeter attributa sedium'? Porta A2
(materia_sedes_verificare) id ASSERIT - visio == proiectio nuda praeter
sedes/octeti/visio. Elementa nova legem illam frangerent, ergo aut lex
mutanda est aut elementa in visione ALIA (visio='diagnostica'?) sedere
debent.

CONSUMPTOR PRIMUS PROBABILIS: lintrum crustae super silva.exemplaria
(iam nominatum ut proximum post hunc arcum) - regula quae dicit 'hoc
imperium malum est ET hic error est' utrumque simul poscit.

ERGO: ne aedificetur antequam lintrum eum revera poscat; tunc decisio
de lege visionis prima est, implementatio secunda.
```

## Audit (2026-12-15)
verdict: still valid (deliberately deferred; no consumer has asked)
evidence: diagnostics are still a separate Xar of MateriaDiagnosticum
  (materia/fontes/materia_exemplaria.c:435, 573 create such lists for
  template findings); no 'diagnostica' view or diagnostic element in the
  STML projection was found in materia/fontes/*.c.
  materia_sedes_verificare is still declared (materia/fontes/
  materia_sedes.h:34). The crusta linter has since come into being
  (crusta/lintrum/ holds nt-aequalitas.stml, vexilla-domus.stml and an
  effectus/ folder) without needing this.
suggest: keep
