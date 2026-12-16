<!-- issue 00189 | source: tabularium 01M2RJHKBECTMDV0E4S1CR22XC | written 2026-12-15 -->
# Columns at the edges: byte (now), character, UTF-16 unit (LSP) - THREE ways of counting, converted at the edge, not in the substrate

slug: column-conversions-byte-character-utf16
tabularium id: 01M2RJHKBECTMDV0E4S1CR22XC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: materia, sedes, utf8, lsp, margo
within: none
blocked by / blocks / follows / relates to:
  follows: the decision "anchor columns = BYTES (UTF-8); JS converts at
    the boundary" (a recorded decision, 01M0ATF1E1ATJZT3Q3T2DSJX14; no
    status)

## Description
Future work named at the close of the materia-sedes [materia positions]
arc (01M2PSWHM0), 2026-09-17.

MateriaTractus [the materia diagnostic span] counts the column in BYTES
(linea/columna/linea_finis/columna_finis [line/column/end line/end
column], 1-based). Deliberately: the substrate owns the bytes, and any
other way of counting requires a decision about what a character is,
which the substrate should not make.

But consumers ask for THREE different ways of counting, and none implies
another:
I.   BYTE - what we have. Right for slicing the source, for excerpts,
     for comparison with bash ('line N' in bash uses lines only, not
     bytes, so this does not touch it).
II.  CHARACTER (codepoint) - what a person calls a 'column' in a simple
     editor; utf8_numerare_runas already gives it.
III. UTF-16 UNIT - what LSP asks for (the specification counts positions
     in UTF-16 code units, unless the client negotiates otherwise). A
     character outside the BMP holds TWO units: one character, four
     bytes, two units. No way of counting gives another.

AND A FOURTH, which differs from all of these: WIDTH ON SCREEN (terminal
columns) - its own wanted item 01M2RHXBWP, because it needs a Unicode
table, not a computation.

PROPOSED PRINCIPLE: the substrate carries BYTES only; conversion happens
at the EDGE, where the consumer knows its way of counting. Otherwise
materia would pull in Unicode tables, which goes against law M8
('materia stays THIN').

WORK (once a first consumer is present - probably legatus [the LSP
server], see the related wanted item): conversion functions over the
source and the span, at the edge (lib/, not materia/): byte ->
character, byte -> UTF-16 unit, for a given line. Gate: characters
outside the BMP (emoji), combining marks, and three-way sequences - the
cases where the three ways give three numbers.

NO CONSUMER ASKS FOR THEM NOW. So a wanted item, not a task: it should
not be built before someone uses it.

## Notes
(none)

## Original (Latin)
titulus: columnae in marginibus: octetus (nunc), character, unitas UTF-16 (LSP) - TRES rationes numerandi, conversio in margine non in substrato

corpus:
```
Futurum nominatum in clausura arcus materia-sedes (01M2PSWHM0),
2026-09-17.

MateriaTractus columnam OCTETIS numerat (linea/columna/linea_finis/
columna_finis, I-basata). Consulto: substratum octetos possidet, et
quaelibet alia ratio decisionem de charactere poscit quam substratum
facere non debet.

Sed consumptores TRES rationes diversas poscunt, et nulla alteram
implicat:
I.   OCTETUS - quod habemus. Rectum pro sectione fontis, pro
     excerpto, pro comparatione cum bash ('line N' bash octetis non
     utitur sed lineis solis, ergo hoc non tangit).
II.  CHARACTER (codepoint) - quod homo 'columnam' vocat in editore
     simplici; utf8_numerare_runas eum iam dat.
III. UNITAS UTF-16 - quod LSP poscit (specificatio positiones in
     unitatibus codicis UTF-16 numerat, nisi cliens aliud negotiatur).
     Character extra BMP DUAS unitates tenet: character unus, octeti
     quattuor, unitates duae. Nulla ratio alteram dat.

ET QUARTA, quae his omnibus differt: LATITUDO IN SCHERMATE (columnae
terminalis) - desideratum proprium 01M2RHXBWP, quia tabula Unicode
poscitur, non computatio.

PRINCIPIUM PROPOSITUM: substratum OCTETOS solos fert; conversio in
MARGINE fit, ubi consumptor rationem suam novit. Aliter materia
tabulas Unicode traheret, quod legi M8 ('materia TENUIS manet')
adversatur.

OPUS (cum consumptor primus adsit - probabiliter legatus, vide
desideratum cognatum): functiones conversionis super fontem et
tractum, in margine (lib/, non materia/): octetus -> character,
octetus -> unitas UTF-16, per lineam datam. Porta: characteres extra
BMP (emoji), signa componentia, et sequentiae ternae - casus ubi tres
rationes tres numeros dant.

NUNC NULLUS CONSUMPTOR EAS POSCIT. Ergo desideratum, non opus: ne
aedificetur antequam quis eo utatur.
```

## Audit (2026-12-15)
verdict: partly done
evidence: the UTF-16 conversion was built at an edge, as the ticket
  proposed, but inside one consumer rather than in lib/:
  officina/instrumenta/legatus.c lines 499-703 (`_utf16_unitates`,
  `_utf16_progredi`, "remappa utf-16 per lineam ... paria surrogata
  recte tractantur"). Character columns and screen width now exist in
  the runae library (include/runae.h: runae_latitudo_textus,
  runae_columnam_quaerere). No shared lib/ conversion over source and
  span (byte -> character, byte -> UTF-16 unit) was found.
suggest: rewrite (record that legatus owns a private UTF-16 edge; the
  remaining wish is a shared lib/ function only if a second consumer
  appears)
