<!-- issue 00330 | source: tabularium 01M4Z416NNG6MKWJB3SXF4BPET | written 2026-12-15 -->
# silva.planta / Editio cannot find anchors in a .py file (C lexer), so Python plants are done by hand

slug: planta-editio-anchors-fail-non-c
tabularium id: 01M4Z416NNG6MKWJB3SXF4BPET
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: pythonica, planta, editio, instrumenta
within: (none)
anchored to: pythonica/silva.py

## Description
2026-10-15 quinta [the fifth worktree] (gradus portarum [gate steps]
T3): `silva.planta('pythonica/silva.py', "if gradus.get(n) ==
'fusio':", ...)` [planta = plant an edit at an anchor] -> 'ancora 0
vicibus inventa' [anchor found 0 times] although line 2759 exists
exactly. Editio [the edit engine] matches anchors through silva's
lexemes (C89), so Python never matches ('fusio' = a multi-character
character literal in C, etc.). The plant was done by hand (cp, sed, a
red gate, cp without -p, a green gate).

Fix: Editio should use exact textual matching for non-C paths (exact
edits only) - or planta() gets a text mode for .py/.sh. Also MEMORY:
'Editio numquam in .sh' [never use Editio on .sh] - the same root.

## Notes
(none)

## Original (Latin)
titulus: silva.planta/Editio in plagula .py ancoras non invenit (lexator C) - plantae pythonicae manu fiunt

corpus: 2026-10-15 quinta (gradus portarum T3): silva.planta('pythonica/silva.py', "if gradus.get(n) == 'fusio':", ...) -> 'ancora 0 vicibus inventa' quamquam linea 2759 exacte exstat; Editio ancoras per lexemata silvae (C89) congruit, ergo Python ('fusio' = litterae characteris multae in C, etc.) numquam congruit. Planta manu facta (cp, sed, porta rubra, cp sine -p, porta viridis). Sanatio: Editio pro viis non-C congruentiam textualem exactam (exact edits only) - aut planta() modum textus pro .py/.sh. Etiam MEMORY: 'Editio numquam in .sh' - eadem radix.

## Audit (2026-12-15)
verdict: partly done
evidence: pythonica/silva.py:5455-5468 planta() still always builds an
  Editio and calls e.replace(vetus, novus, tolerans=tolerans) with
  default tolerans=True (lexeme matching through silva's C lexer); there
  is no text mode chosen by file type. But Editio.replace documents
  `False: octeti exacti` (silva.py:509-530), so a caller can pass
  tolerans=False to planta for exact bytes; and a separate class
  Textus (silva.py:937, 'Editio textus PLANI (sh, md, html, toml, py):
  ancorae exactae') now exists for plain-text edits. Read at dd41b2c2e,
  not run.
suggest: rewrite (planta should pick exact matching, or Textus, for
  non-C paths by itself; note the tolerans=False workaround)
