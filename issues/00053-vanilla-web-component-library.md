<!-- issue 00053 | source: tabularium 01KY0P5NSE8ERS6KJP9CE1YT12 | written 2026-12-15 -->
# A web component library: vanilla JS, semantic, no shadow DOM

slug: vanilla-web-component-library
tabularium id: 01KY0P5NSE8ERS6KJP9CE1YT12
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-07-20   last event: 2026-07-20 (no later event)
tags: vitrea, visio
within: web component implementation (a region)
born of (natum-de): "Self-sourcing binary: carry our own C source
  inside the binary" (wanted, impletum / fulfilled); an older
  'seminat' [seeds] link to the same item is marked solutum
  (dissolved)

## Description
The foundation of all vitrea apps: semantic web components (like
textarea — elements that ARE something), vanilla custom elements,
WITHOUT shadow DOM (so themable globally). Without shadow DOM = CSS
variables + classes = a simple theming contract. Parity with the C89
philosophy: no dependency, a disciplined subset, owned forever. First
consumer: the server administration app.

## Notes
(none)

## Original (Latin)
titulus: bibliotheca componentium web: JS vanilla, semantica, sine shadow DOM

corpus: Fundamentum omnium app vitrearum: componentia web semantica (sicut textarea — elementa quae aliquid SUNT), custom elements vanilla, SINE shadow DOM (ergo themabilia globaliter). Sine shadow DOM = CSS variabiles + classes = contractus thematum simplex. Paritas cum philosophia C89: nulla dependentia, subsetum disciplinatum, possessum in aeternum. Consumptor primus: app administrationis servi.

## Audit (2026-12-15)
verdict: cannot tell
evidence: a component library existed by August: the fixture
  probationes/fixa/js/componentia_2026-08-18.js begins "componentia.js
  - BIBLIOTHECA componentium (stratum commune tertium)" and names
  thema.css + componentia.* as shared layers. I could not find a live
  componentia.js or thema.css in rhubarb (find by name), so it
  probably lives elsewhere; whether it meets the "no shadow DOM"
  terms I did not check.
suggest: keep until someone confirms where the library lives, then
  close or rewrite
