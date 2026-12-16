<!-- issue 00054 | source: tabularium 01KY0P5S4MEXM8BYV9GGBH8R0T | written 2026-12-15 -->
# A theme layer for components (in the manner of VS Code)

slug: component-theme-layer
tabularium id: 01KY0P5S4MEXM8BYV9GGBH8R0T
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-08-18
tags: vitrea, visio
within: abstract ui component library (a region)

## Description
App-wide themes like VS Code: a theme = a flat dictionary of tokens ->
CSS variables in :root. Without shadow DOM (see the components wanted
item) this trivially reaches everything. The theme file perhaps TOML
(we already have the library) -> CSS generation. Components consume
tokens, never raw colours.

## Notes
- 2026-08-18: foundations are being laid: themable --ca-* variables
  (0022), harmonia exports (0016), css_lexema reads (2367a28) — the
  theme layer now has three members.

## Original (Latin)
titulus: stratum thematum componentium (more vscode)

corpus: Themata app-latitudinis sicut vscode: thema = dictionarium planum signorum (tokens) → CSS variabiles in :root. Sine shadow DOM (vide desideratum componentium) hoc trivialiter penetrat omnia. Plagula thematis fortasse TOML (bibliothecam iam habemus) → generatio CSS. Componentia signa consumunt, numquam colores crudos.

## Audit (2026-12-15)
verdict: partly done
evidence: the --ca-* variables appear in the fixture
  probationes/fixa/css/componentia_2026-08-18.css (11 lines) and a
  thema.js exists in lib/mensa_assets/fontes/; css_lexema exists
  (include/css_lexema.h). I found no TOML-theme -> CSS generator.
suggest: keep
