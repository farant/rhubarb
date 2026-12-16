<!-- issue 00246 | source: tabularium 01M3Q1EYRVCADZT86W1KTDNTN8 | written 2026-12-15 -->
# aedilis gate in a fresh tree: probatio_speculum, _speculum_fontium and _vitrea_hospes reported 'structure' broken because a generated, gitignored source is made only by compile_tests.sh

slug: aedilis-gate-needs-generated-speculum-capsule
tabularium id: 01M3Q1EYRVCADZT86W1KTDNTN8
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: (stored malformed, as given) ["aedilis" "porta" "speculum"
  "worktree" "gitignoratum"]
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
MEASURED 2026-09-29 (runae U7b, rhubarb-secunda). `tools/aedilis_porta.sh`
runs each test's struere.sh [build script]; three tests need the object
build/speculum/hospes/capsula_speculi_hospes.o, which only
`./compile_tests.sh speculum` generates (its source,
build/speculum/hospes/capsula_speculi_hospes.c, is gitignored). In a
tree where `compile_tests.sh speculum` has never run: 'AEDILIS: fons
absens ... (generatum nondum?)' [source missing ... (not generated
yet?)] -> FRACTA (structura) [broken (structure)] x 3. After
`./compile_tests.sh speculum`: good. This is a class that
frigida_probare [the cold-tree tester] catches (a test reading a
gitignored file), but here the GATE itself depends on the state of the
tree. Proposed remedy: aedilis_porta.sh should generate the speculum
capsule itself (or name the prerequisite and return exit 2 'NIHIL
CURSUM' [nothing run]), never a false 'structure broken'.

## Notes
(none)

## Original (Latin)
titulus: porta aedilis in arbore recenti: probatio_speculum, _speculum_fontium, _vitrea_hospes 'structura' fractae - fons generatus build/speculum/hospes/capsula_speculi_hospes.c (gitignoratus) a sola compile_tests.sh gignitur

corpus: MENSURATUM 2026-09-29 (runae U7b, rhubarb-secunda). tools/aedilis_porta.sh struere.sh cuiusque probationis currit; tres probationes obiectum build/speculum/hospes/capsula_speculi_hospes.o poscunt, quod solum ./compile_tests.sh (speculum) gignit. In arbore ubi compile_tests.sh speculum numquam cucurrit: 'AEDILIS: fons absens ... (generatum nondum?)' -> FRACTA (structura) x III. Post ./compile_tests.sh speculum: bonae. Classis quam frigida_probare capit (probatio fasciculum gitignoratum legens), sed hic PORTA ipsa ab statu arboris pendet. Remedium propositum: aedilis_porta.sh capsulam speculi ipsa gignat (aut praerequisitum nominet et exitu 2 'NIHIL CURSUM' reddat), numquam 'structura fracta' mendax.

## Audit (2026-12-15)
verdict: partly done
evidence: tools/aedilis_porta.sh:16-18 now states the prerequisite in its header ("artificia generata recentia (suite semel cursa - capsulae speculi ...)"), but the script neither generates the capsule nor exits 2 naming it (no "NIHIL CURSUM" found). Not run.
suggest: keep
