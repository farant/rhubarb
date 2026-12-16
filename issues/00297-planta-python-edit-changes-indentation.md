<!-- issue 00297 | source: tabularium 01M4KPT6C330WKNMENDC6DP7RG | written 2026-12-15 -->
# silva.planta on a PYTHON file: Editio (C tokens, tolerans='spatia') changes the indentation - the plant is not what was written

slug: planta-python-edit-changes-indentation
tabularium id: 01M4KPT6C330WKNMENDC6DP7RG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-10   last event: 2026-10-10
tags: silva, planta, pythonica, instrumenta
within: (none)
other fields: anchored to pythonica/silva.py

## Description
credo II T8 (2026-10-10): silva.planta('tools/credo_convertere.py',
'    if probare:', '    if False:', tolerans='spatia') [tolerant of
spaces] wrote '        if False:' (8 spaces instead of 4) - Editio
[silva's edit] compares C tokens and 'tolerates' spaces, but in Python
indentation MEANS something: IndentationError, and the gate is red for
a foreign reason; the plant also shouted 'BROKE THE BUILD' (four
plants, all of them). A manual smoke test (cp / exact substitution /
gate / cp + touch) rightly gave red. Remedy: planta for .py (and .sh -
already in MEMORY 'never Editio on .sh') should do an EXACT text
substitution (str.replace, count == 1), or refuse; a Python syntax
pre-flight (py_compile) like syntaxis() for C.

## Notes
(none)

## Original (Latin)
titulus: silva.planta super plagulam PYTHONICAM: Editio (lexemata C, tolerans='spatia') indentationem mutat - planta non est quae scripta est

corpus: credo II T8 (2026-10-10): silva.planta('tools/credo_convertere.py', '    if probare:', '    if False:', tolerans='spatia') scripsit '        if False:' (VIII spatia pro IV) - Editio lexemata C comparat et spatia 'tolerat', sed in Python indentatio SIGNIFICAT: IndentationError, et porta rubra ob causam alienam; planta etiam 'AEDIFICATIONEM fregit' clamavit (quattuor plantae, omnes). Fumus manu (cp/subst exacta/porta/cp+touch) recte rubrum dedit. Remedium: planta pro .py (et .sh - iam MEMORIA 'numquam Editio super .sh') substitutionem EXACTAM textus facere (str.replace, numerus == 1), aut recusare; praevolatus syntaxis Pythonicae (py_compile) ut syntaxis() pro C.

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/silva.py `planta` (line 5455) still applies
  `Editio.replace(vetus, novus, tolerans=tolerans)` to any file; its
  syntax pre-flight runs only for .c/.h (`syntaxis(...) if
  via.endswith(('.c', '.h'))`); no exact-text path or py_compile for
  .py.
suggest: keep
