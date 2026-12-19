<!-- issue 00585 | source: tabularium 01M6S6RV73F5653TF62BCEEF0N | written 2026-12-15 -->
# pythonica-arboris: 'probatio_currere: partitio sumptum' is flaky under gate load (sample returns nothing)

slug: python-tree-sample-test-flaky
tabularium id: 01M6S6RV73F5653TF62BCEEF0N
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-06   last event: 2026-11-06
tags: (none)
within: -
blocked by / blocks / follows / relates to: -
other fields: natura = fluxa (flaky)

## Description

fusio_probare [merge test] in quarta [fourth worktree] 2026-11-06
(8ae9405d9, merging main 391782958 before TestFlight pictor 12):
the pythonica-arboris gate BROKEN only in 'probatio_currere:
partitio sumptum (-)' [run test: cost breakdown] - c.partitio
empty, i.e. macOS sample did not capture the sleeping process (sleep
3, secunda=1, mora=0.2) while 25 other gates were running. Run alone
twice (python3 pythonica/probatio_silva_arboris.py): ok both times,
leaf __wait4. The merge's change has nothing in common with
silva.probatio_currere or sample (icons, app.sh, gabc from main).
Possible remedy: a longer secunda or a longer sleep in the test, or
treat the 'sample returned nothing' step as UNKNOWN rather than
BROKEN.

## Notes
(none)

## Original (Latin)
titulus: pythonica-arboris: 'probatio_currere: partitio sumptum' fluxa sub onere portarum (sample nihil reddit)

corpus:
fusio_probare in quarta 2026-11-06 (8ae9405d9, fusio main 391782958 ante TestFlight pictor 12): porta pythonica-arboris FRACTA solum in 'probatio_currere: partitio sumptum (-)' - c.partitio vacua, i.e. macOS sample processum dormientem (sleep 3, secunda=1, mora=0.2) non cepit dum XXV portae aliae currunt. Sola bis currens (python3 pythonica/probatio_silva_arboris.py): ok ambo, folium __wait4. Mutatio fusionis nihil cum silva.probatio_currere aut sample commune habet (icones, app.sh, gabc ex main). Remedium possibile: secunda longior aut sleep longior in probatione, aut gradus 'sample nihil' ut IGNOTUM non FRACTUM.

## Audit (2026-12-15)
verdict: still valid
evidence: pythonica/probatio_silva_arboris.py:117-120 still calls
  `silva.probatio_currere(scriptum, secunda=1, mora=0.2)` and fails
  the 'partitio sumptum' check outright when c.partitio is empty (no
  UNKNOWN outcome). Last commit to the file 81c304eea (2026-10-24).
suggest: keep
