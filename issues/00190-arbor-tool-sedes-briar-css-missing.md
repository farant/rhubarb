<!-- issue 00190 | source: tabularium 01M2RJJGJEE6KT341PYE4WECDY | written 2026-12-15 -->
# -sedes is missing from briar/arbor.sh, and css has no arbor.sh tool at all

slug: arbor-tool-sedes-briar-css-missing
tabularium id: 01M2RJJGJEE6KT341PYE4WECDY
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-17   last event: 2026-09-17
tags: instrumenta, css, briar, materia, sedes
within: none
blocked by / blocks / follows / relates to: none

## Description
MEASURED 2026-09-17 at the close of the materia-sedes [materia
positions] arc.

A2 (f491aba5) added '-sedes' [the positions flag] to the arbor [tree
printing] tools, but only to FOUR: crusta, html, md, oratio. Measured
now:

  crusta/arbor.sh   -sedes PRESENT
  html/arbor.sh     -sedes PRESENT
  md/arbor.sh       -sedes PRESENT
  oratio/arbor.sh   -sedes PRESENT
  briar/arbor.sh    -sedes ABSENT
  css/arbor.sh      THE FILE ITSELF DOES NOT EXIST

These are two different things:

I.  briar/arbor.sh has the tool but not the flag. Small work: put
    consilium.sedes_scribere before writing, as in the other four (it
    was a three-line change in each).

II. css has NO tree tool - which is a finding, not an omission of A2.
    The SECOND client (and the one that forced the most corrections in
    the substrate) alone lives without the tool by hand: anyone who
    wants to see a css tree has to write a probe. I myself wrote one
    today (in the scratchpad, for Fran's question about css error
    handling) - a sign of what is missing.

    css has TEN gates, has computus.sh, but not arbor.sh. All the other
    clients have it.

COST: small for both; but (II) is larger because the missing tool
breeds hand-written probes, which are neither committed nor repeated.

LINK: the materia-sedes arc (01M2PSWHM0) left this named as future work,
but only about briar; css was found while the close was verifying the
numbers.

## Notes
(none)

## Original (Latin)
titulus: -sedes deest in briar/arbor.sh; css instrumentum arbor.sh omnino non habet

corpus:
```
MENSURATUM 2026-09-17 in clausura arcus materia-sedes.

A2 (f491aba5) '-sedes' in instrumenta arboris addidit, sed QUATTUOR
sola: crusta, html, md, oratio. Mensuratum nunc:

  crusta/arbor.sh   -sedes ADEST
  html/arbor.sh     -sedes ADEST
  md/arbor.sh       -sedes ADEST
  oratio/arbor.sh   -sedes ADEST
  briar/arbor.sh    -sedes ABEST
  css/arbor.sh      PLAGULA IPSA NON EXISTIT

Duo diversa sunt:

I.  briar/arbor.sh instrumentum habet sed vexillum non. Opus parvum:
    consilium.sedes_scribere ante scripturam ponere, ut in quattuor
    ceteris (mutatio trium linearum in singulis fuit).

II. css instrumentum arboris NULLUM habet - quod inventum est, non
    omissio A2. Cliens SECUNDUS (et is qui plurimas emendationes
    substrati coegit) solus sine instrumento manu vivit: quisque qui
    arborem css videre vult probam scribere debet. Ego ipse hodie unam
    scripsi (in scratchpad, pro quaestione Frani de tractatione errorum
    css) - signum quod deest.

    css portas DECEM habet, computus.sh habet, sed arbor.sh non.
    Ceteri clientes omnes habent.

PRETIUM: parvum utrumque; sed (II) maius est quia instrumentum absens
probas manu scriptas gignit, quae nec committuntur nec repetuntur.

NEXUS: arcus materia-sedes (01M2PSWHM0) hoc ut futurum nominatum
reliquit, sed solum de briar; css inventum est dum clausura numeros
verificat.
```

## Audit (2026-12-15)
verdict: still valid
evidence: briar/arbor.sh exists and contains no 'sedes' (grep finds
  none), while crusta/, html/, md/ and oratio/arbor.sh each mention it.
  css/ has no arbor.sh (css/ holds CLAUDE.md, aedificatio.stml,
  compile_probationes.sh, computus.sh, fontes, grammatica,
  instrumenta (computus.c only), probationes, unitas.stml).
suggest: keep
