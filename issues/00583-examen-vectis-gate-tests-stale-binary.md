<!-- issue 00583 | source: tabularium 01M6P6F7WV4YGZTTXN2684956J | written 2026-12-15 -->
# The examen-vectis gate does not rebuild the silva/build/examen binary, so a plant in silva/fontes goes unseen there

slug: examen-vectis-gate-tests-stale-binary
tabularium id: 01M6P6F7WV4YGZTTXN2684956J
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-05   last event: 2026-11-05
tags: silva, portae, planta, instrumenta-fides
within: -
blocked by / blocks / follows / relates to: born of (natum-de)
  "examen_vectis.sh USES build/examen before it ensures it is fresh
  (examen.sh only at line ~328): with the binary missing every
  'examen=' fixture is empty - a lying VECTIS FRACTUS [lever broken]"
  (quaestio, apertum = open)
other fields: anchored to silva/examen_vectis.sh; signed Opus 5.5

## Description

Found 2026-11-05 (budget item 4, forms): silva.planta [a planted
fault, used to prove a gate can go red] against 'examen-vectis'
stayed green (VECTIS TENET [the lever holds]) for a plant that zeroes
forms SUBTRACTIO, because silva/examen_vectis.sh runs
"$SILVA_DIR/build/examen" directly (only identitates.sh -struere is
refreshed) - it tested the previous build. Rebuilding by hand
(./silva/examen.sh on subtractio_formae.severum) shows the plant IS
caught: codex 80 6 -> 5. Wish: the gate (examen-vectis, and check
examen-corpus too) should rebuild examen first (./silva/examen.sh or
fabrica), or refuse when build/examen is older than silva/fontes.
Until then, plants on silva sources must not use these gates as the
red witness.

## Notes
(none)

## Original (Latin)
titulus: porta examen-vectis binarium silva/build/examen non reaedificat - planta in silva/fontes ibi muta

corpus:
Found 2026-11-05 (budget item 4, forms): silva.planta against 'examen-vectis' stayed green (VECTIS TENET) for a plant that zeroes forms SUBTRACTIO, because silva/examen_vectis.sh runs "$SILVA_DIR/build/examen" directly (only identitates.sh -struere is refreshed) - it tested the previous build. Rebuilding by hand (./silva/examen.sh on subtractio_formae.severum) shows the plant IS caught: codex 80 6 -> 5. Wish: the gate (examen-vectis, and check examen-corpus too) should rebuild examen first (./silva/examen.sh or fabrica), or refuse when build/examen is older than silva/fontes. Until then, plants on silva sources must not use these gates as the red witness.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/examen_vectis.sh still runs "$SILVA_DIR/build/examen"
  directly at lines 68, 89, 144, 203 and 262, with only
  `identitates.sh -struere` (line 50) before them; ./silva/examen.sh
  first runs at line 330. The script's last commit is 822a52498
  (2026-11-04), before the finding. Not checked: whether the gate
  runner now rebuilds the `currit=` binary before a gate.
suggest: keep
