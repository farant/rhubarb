<!-- issue 00122 | source: tabularium 01M08Q43BT2MVQHPSX6SN94XF2 | written 2026-12-15 -->
# silex as a VCS: quality-of-life additions from real use (dogfood 2026-08-17)

slug: silex-vcs-quality-of-life-additions
tabularium id: 01M08Q43BT2MVQHPSX6SN94XF2
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-17   last event: 2026-08-17
tags: silex, vcs, ergonomia, silicetum
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

From real use (62 files sat uncommitted ("dirty") across two sessions until a scan before compaction caught them), in order of pain:

(1) NOTHING WARNS - one line at the tail of fumus.sh/aedificare.sh ('silex: N dirty files') would put the warning in the path already walked, not in memory;
(2) a DIFFERENCE verb is missing - status says WHICH files changed, nothing about WHAT; between seqs [sequence numbers of commits], or working copy against committed; names only first, text later (blobs are in the volume, so it is computable); today I committed 62 files on trust;
(3) HISTORY <path> per file - this would also make the sketchbook doctrine MECHANICALLY provable: an experiment file with no commits after its finding = frozen and PROVEN, not presumed;
(4) commit restricted to paths - a session of arc VI forced everything into one seq;
(5) history without the noise of updates (filter or dimming - the update itself is GOOD, provenance visible).

NOT to add: branches/merging (single author by nature).

Cross-system seed: the laboratorium source view could show the seq of the last commit ('when committed').

silex sources: rhubarb tools/silex*.

## Notes

- 2026-08-17: Done 2026-08-17 (rhubarb 6bff877 + lab seq 323): (1) WARNING at the tail of the laboratorium's fumus.sh/aedificare.sh - never changes the exit status, stays silent if silex is absent; its first firing named its own edits; (3) history -via <file> - no new primitive (the actions already carried path/seal/origin), rule 'the last within bounds wins'; the frozen-file doctrine is now MECHANICALLY provable (componentia.js 0011: ONE entry after vendoring); (5) -sine-renovationibus [without updates] - the update flag is read STRUCTURALLY (key 'renovatae' in the data), measured: the full tail was 9/10 noise. REMAIN: (2) difference - a line-diff library does NOT exist in the house (similitudo = fuzzy scoring, not a diff), real work; (4) commit restricted to paths.

- 2026-08-17: Item 2 done (rhubarb d41db01 + 2147d9d): NEW differentia library (Myers core over pointer identity, a line wrapper, unified output checked against GNU oracles byte for byte, partition invariant proven with a planted fault) + the verb 'silex differentia' (working copy = file->disk; -a/-ad between files; -summa overview). Dogfood: seq 320..323 of the laboratorium = the commit of the warning itself (+17 lines); cleanup of a test line proven by the tool itself ('none, 149 equal'). Of the five items only (4) remains: commit restricted to paths.

## Original (Latin)

### titulus

silex ut VCS: additamenta vitae ex usu vero (dogfood 2026-08-17)

### corpus

Ex usu vero (62 plagulae per duas sessiones immundae latuerunt donec scrutatio ante compactionem eas cepit), ordine doloris: (1) NIHIL MONET - linea una in cauda fumus.sh/aedificare.sh ('silex: N plagulae immundae') monitum in viam iam ambulatam ponit, non in memoriam; (2) verbum DIFFERENTIA deest - status QUAE mutatae dicit, nihil QUID; inter seqs aut laborans-contra-conditum; nomina sola primum, textus postea (massae in volumine, computabile); hodie 62 plagulas fide condidi; (3) HISTORIA <via> per plagulam - et doctrinam libri adumbrationum MECHANICE probabilem facit: plica experimenti sine conditionibus post inventum = congelata PROBATA, non praesumpta; (4) condere viis circumscriptum - sessio arcus VI in seq unum coegit; (5) historia sine strepitu renovationum (filtrum aut obscuratio - renovatio ipsa BONA, provenientia visibilis). NON addenda: rami/fusio (auctor unus natura). Semen trans-systematum: oculus fontis laboratorii seq conditionis ultimae ostendere posset ('quando conditum'). Silex fontes: rhubarb tools/silex*.

## Audit (2026-12-15)

verdict: partly done
evidence: rhubarb dd41b2c2e. Items 1, 2, 3, 5 are recorded as done in the
  notes, and tools/silex.c:768-769 lists the verbs historia and
  differentia. Item (4), commit restricted to paths, is still not
  built: silex_condere (include/silex.h:290-293) takes only the project
  directory and a message, and tools/silex.c:1366-1375 passes no paths.
suggest: rewrite (narrow it to item 4: 'silex condere limited to named
  paths')
