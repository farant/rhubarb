<!-- issue 00185 | source: tabularium 01M2RF31Z3H8PTBR44EMAQDM97 | written 2026-12-15 -->
# css under-declares: no absence or emptiness declared although the tree already carries it (a missing closing brace is the commonest CSS error)

slug: css-declare-missing-closing-brace
tabularium id: 01M2RF31Z3H8PTBR44EMAQDM97
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: css, diagnostica, materia, declaratio, lint
within: none
blocked by / blocks / follows / relates to:
  follows: "materia: positions (line/column) in the STML projection for
    queries - template rows with a line" (impletum, fulfilled)

## Description
MEASURED 2026-09-17 after B4 of the materia-sedes [materia positions]
plan (17aeeefa), from Fran's question: 'does the css parser need more
error handling?'

A THREEFOLD ANSWER. This wanted item holds the SECOND LEVEL only.

LEVEL I - syntactic HANDLING: COMPLETE, and not to be extended. CSS has
SPECIFIED recovery (the specification's algorithm discards the bad
declaration or rule); a file with rubbish in it remains a valid file.
The parser is TOTAL (probatio_css_totalitas: random, mutated and
truncated bytes are all parsed and given back byte for byte). The three
bad kinds sit in the three places of specified recovery. A fourth place
where CSS syntax could fail DOES NOT EXIST: adding more would be
inventing errors CSS does not have.

LEVEL II - REPORTING (THIS WANTED ITEM): css declares NO absence or
emptiness (crusta declares 35). Yet the tree ALREADY CARRIES the
information. Measured by probe:

  'a {'             -> saeptum.tok_clausum ABSENT
  '@media {'        -> ABSENT
  'a { /* x'        -> ABSENT
  'a { color: red'  -> ABSENT
  'a { color: }'    -> present

So one attribute in the declaration:
  <locus titulus="tok_clausum" species="token"
         absentia="'}' exspectata"/>
would report the MOST FREQUENT CSS error (missing closing brace) WITHOUT
ANY change to the parser. Likewise: 'contentum' empty (empty rule),
tabulatum [the at-rule block] and saeptum [the brace block] with the
rest of the closing.

This IS the design of declared diagnostics: the shape was already in the
tree; nobody had declared it. B4 asked for only three kinds, so only
three were made - 'css under-declares', not 'css handles errors badly'.

Cost: perhaps half an hour; a few attributes + fixtures; no C. Gates:
probatio_css_diagnostica needs new fixtures (positions to be pinned
after eye inspection, as in B4), one plant per attribute.

LEVEL III (NOT this wanted item; it belongs to the linter): unknown
properties ('colr: red'), invalid values of a known property ('color:
123abc'), unknown at-rules, unknown pseudo-classes. All of them parse
CORRECTLY - well-formed CSS without sense. They require property tables
and per-property value grammars: that is a linter, not a parser. Related
to the work item 'crusta linter first, as rule documents over
silva.exemplaria'.

## Notes
(none)

## Original (Latin)
titulus: css sub-declarat: absentia/vacua nulla declarata dum arbor eas iam fert (clausura absens = error CSS frequentissimus)

corpus:
```
MENSURATUM 2026-09-17 post B4 plani materia-sedes (17aeeefa), ex
quaestione Fran: 'num parsator css plus tractationis errorum poscit?'

RESPONSUM TRINUM. Hoc desideratum GRADUM SECUNDUM solum tenet.

GRADUS I - TRACTATIO syntactica: COMPLETA, nec augenda. CSS
recuperationem SPECIFICATAM habet (algorithmus specificationis
declarationem aut regulam malam abicit); plagula cum quisquiliis
plagula valida manet. Parsator TOTALIS est (probatio_css_totalitas:
octeti fortuiti, mutati, truncati - omnes parsantur et octetim
redduntur). Genera tria mala tribus locis recuperationis
specificatae sedent. Locus quartus ubi syntaxis CSS cadere possit
NON EST: plus addere esset errores fingere quos CSS non habet.

GRADUS II - RELATIO (HOC DESIDERATUM): css absentiam/vacuam NULLAM
declarat (crusta XXXV declarat). Arbor tamen informationem IAM
FERT. Mensuratum per probam:

  'a {'             -> saeptum.tok_clausum ABSENS
  '@media {'        -> ABSENS
  'a { /* x'        -> ABSENS
  'a { color: red'  -> ABSENS
  'a { color: }'    -> praesens

Ergo attributum unum in declaratione:
  <locus titulus="tok_clausum" species="token"
         absentia="'}' exspectata"/>
errorem CSS FREQUENTISSIMUM (clausura absens) nuntiaret SINE ULLA
mutatione parsatoris. Similiter: 'contentum' vacua (regula inanis),
tabulatum et saeptum reliqua clausura.

Hoc EST consilium diagnosticorum declaratorum: forma in arbore iam
erat, nemo eam declaraverat. B4 tria genera sola petivit, ergo tria
sola facta sunt - 'css sub-declarat', non 'css errores male tractat'.

Pretium: dimidia hora fortasse; attributa pauca + fixa; C nullum.
Portae: probatio_css_diagnostica fixa nova poscit (sedes pinnandae
post inspectionem oculi, ut B4), planta per attributum.

GRADUS III (NON hoc desideratum, ad linterem pertinet): proprietates
ignotae ('colr: red'), valores invalidi proprietatis notae ('color:
123abc'), regulae-@ ignotae, pseudo-classes ignotae. Omnia RECTE
parsantur - CSS bene formatum sed sine sensu. Tabulas proprietatum
et grammaticas valorum per proprietatem poscunt: linter est, non
parsator. Cognatum operi 'lintrem crustae primum ut documenta
regularum super silva.exemplaria'.
```

## Audit (2026-12-15)
verdict: still valid
evidence: css/grammatica/css.registrum.stml has 0 `absentia=`
  attributes; its three `tok_clausum` places (lines 52, 58, 109) are
  bare `<locus titulus="tok_clausum" species="token"/>`. For comparison
  crusta/grammatica/crusta.registrum.stml has 28 (the ticket said 35).
suggest: keep
