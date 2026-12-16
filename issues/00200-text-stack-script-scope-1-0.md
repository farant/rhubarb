<!-- issue 00200 | source: tabularium 01M34TT6P0M0BMR3E52B8Y868Y | written 2026-12-15 -->
# Text stack: scope of scripts for 1.0 - Latin/Greek/Cyrillic/Hebrew only, or Arabic + USE, or let the Lapide corpus decide (Indic too)?

slug: text-stack-script-scope-1-0
tabularium id: 01M34TT6P0M0BMR3E52B8Y868Y
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: textus, consilium, scopus, lapide
nature (alia.natura): consilium (design)
within: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one
  C89 tree (Fran's cause; Latin names not yet sealed)" (parcatum,
  parked)
blocked by / blocks / follows / relates to: none besides the parent

## Description
The addendum gives three options, 'none chosen': (a) the body's scope;
(b) Arabic + USE [the Universal Shaping Engine] brought forward; (c) let
the corpus decide (Indic: Uniscribe archaeology). lapide.org already
publishes in Arabic, Farsi, Hindi, Tamil, Thai, CJK etc. It blocks step
8 directly; it touches step 1 (Thai dictionary line breaking) and step 4
(CJK kinsoku). It does NOT block steps 1-7 for Latin scripts - so it
does not hold up the whole plan, only step 8 when that is broken out.

## Notes
(none)

## Original (Latin)
titulus: acervus textus: scopus scripturarum 1.0 - Latina/Graeca/Cyrillica/Hebraica sola, an Arabica + USE, an corpus Lapidis decernat (Indica quoque)?

corpus:
```
Additamentum tres optiones dat, 'nulla electa': (a) scopus corporis; (b) Arabica + USE prolata; (c) corpus decernat (Indica: archaeologia Uniscribe). lapide.org iam in Arabica, Farsi, Hindi, Tamil, Thai, CJK etc. publicat. Obstat gradum VIII directe; tangit I (fractio linearum Thai dictionaria) et IV (kinsoku CJK). NON obstat gradus I-VII pro scripturis Latinis - ergo propositum totum non impedit, gradum VIII solum cum filiatur.
```

## Audit (2026-12-15)
verdict: still valid
evidence: no recorded decision on script scope in decreta.json; no
  shaper exists in include/. Step 8, which this blocks, has not begun.
suggest: keep
