<!-- issue 00188 | source: tabularium 01M2RJGTB2ZNNRC3JHN1JT02SS | written 2026-12-15 -->
# The legatus LSP server should publish materia clients' diagnostics for .sh and .css; the tool already computes them, the server is silent

slug: lsp-publish-shell-and-css-diagnostics
tabularium id: 01M2RJGTB2ZNNRC3JHN1JT02SS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: legati, lsp, diagnostica, crusta, css, officina
within: none
blocked by / blocks / follows / relates to: none

## Description
Future work named at the close of the materia-sedes [materia positions]
arc (01M2PSWHM0), 2026-09-17.

STATUS: ./tools/diagnostica.sh already gives located diagnostics for .sh
and .css, in a machine TSV form of ten fields (path line column
end_line end_column start end severity code reason) - that is EXACTLY
what LSP 'publishDiagnostics' asks for, apart from a change of shape.
silva.diagnostica_materiae gives the same thing in Python. But legatus
[the house LSP server, officina] is SILENT about .sh and .css files: it
judges only C89, through silva (mcp__legati__diagnostica).

SO: the gap is not in the derivation nor in the position, but in the
BRIDGE. Fran's editor does not see crusta and css errors although the
machine already computes them in 0.22 s for the whole house.

WORK: teach legatus to recognise the suffix and publish materia
diagnostics - either by calling the tool, or (better) by linking the
libraries directly so that a second process is not spawned.

DECISION NEEDED FIRST: the column form. LSP counts columns in UTF-16
UNITS; our pipeline carries BYTES (and line/column measured in bytes).
The conversion must be made at the edge, not in the substrate - see the
related wanted item on character columns and UTF-16.

CAUTION: the tool spawns its own process and builds its objects in
build/diagnostica/ (crusta and css each carry their own materia objects -
linked together they would collide, delta D10). If legatus wants to
link, it must solve the same collision.

## Notes
(none)

## Original (Latin)
titulus: legatus (LSP) diagnostica clientium materiae publicet pro .sh et .css - instrumentum iam parat, servus tacet

corpus:
```
Futurum nominatum in clausura arcus materia-sedes (01M2PSWHM0),
2026-09-17.

STATUS: ./tools/diagnostica.sh diagnostica locata pro .sh et .css iam
dat, forma machinae TSV decem camporum (via linea columna linea_finis
columna_finis initium finis gravitas codex causa) - id est EXACTE quod
LSP 'publishDiagnostics' poscit, praeter transformationem formae.
silva.diagnostica_materiae eandem rem in Python dat. Sed legatus
(servus LSP domus, officina) de plagulis .sh et .css TACET: solum C89
per silvam iudicat (mcp__legati__diagnostica).

ERGO: hiatus non est in derivatione nec in sede, sed in PONTE. Editor
Frani errores crustae et css non videt quamquam machina eos iam
computat in 0,22 s per domum totam.

OPUS: legatum docere ut suffixum agnoscat et diagnostica materiae
publicet - aut instrumentum vocando, aut (melius) bibliothecas
directe ligando ut processus alter non pariatur.

DECISIO NECESSARIA ANTE: forma columnae. LSP columnas in UNITATIBUS
UTF-16 numerat; noster tractus OCTETOS fert (et linea/columna octetis
mensurata). Conversio in margine facienda est, non in substrato -
vide desideratum cognatum de columnis characterum et UTF-16.

CAUTIO: instrumentum processum proprium parit et obiecta sua in
build/diagnostica/ struit (crusta et css obiecta materiae sua quaeque
ferunt - coniuncta colliderent, delta D10). Legatus si ligare vult,
eandem collisionem solvere debet.
```

## Audit (2026-12-15)
verdict: still valid
evidence: officina/instrumenta/legatus.c publishes diagnostics
  (line 1285, `textDocument/publishDiagnostics`) but computes them only
  through silva_c89_diagnostica_numerus (lines 1432, 3998, 4029); the
  file never mentions `materia`, crusta or css, and its suffix tests are
  for ".c" (lines 3338, 3826, 4517). tools/diagnostica.sh still exists.
  The column-form decision is partly answered inside legatus itself:
  lines 499-703 already remap byte offsets to UTF-16 units per line,
  with utf-16 the default (line 5037).
suggest: keep (note that the UTF-16 edge conversion now exists in
  legatus and can be reused)
