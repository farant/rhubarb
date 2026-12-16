<!-- issue 00484 | source: tabularium 01M5GFKH01EKR57AEQ3ZQ6TEHK | written 2026-12-15 -->
# custodia: argon2id_phc_legere fails under -O1 with ASan/UBSan, green in the ordinary build

slug: argon2id-phc-parse-fails-under-sanitizers
tabularium id: 01M5GFKH01EKR57AEQ3ZQ6TEHK
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-22   last event: 2026-10-22
tags: custodia, sanitas, ubsan, diurna, insula, nuntium
anchors: lib/custodia.c, probationes/probatio_custodia.c,
  lib/insula.c, lib/nuntium.c, lib/diurna.c
within: none
blocked by / blocks / follows / relates to: none

## Description
custodia [the house password/credential library]: argon2id_phc_legere
[read an Argon2id PHC string] fails under -O1 + ASan/UBSan (the
`-sanitare` test sweep) but is green in the ordinary build.

Found 2026-10-21 during the ASan sweep for piscina_conari_ampliare
(`./tools/tegmen_probationum.sh -sanitare -omnes`, worktree quinta).
probatio_custodia section hash_verifica fails 21/22 at
probationes/probatio_custodia.c:122 (argon2id_phc_legere returns
FALSUM) only in the sanitizer build (-O1 -g
-fsanitize=address,undefined); the normal build passes 150/150.
Reproduced with HEAD versions of piscina/chorda_aedificator swapped
in, so it predates that change. No ASan or UBSan report is printed -
a pure content failure under -O1, which smells like reliance on
unspecified/undefined behaviour that the sanitizer build rearranges
(uninitialised local, aliasing, or evaluation order) in the PHC parse
path.

Same sweep, also pre-existing and unrelated:
- UBSan "applying zero offset to null pointer" at lib/diurna.c:228
  and lib/insula.c:552 (empty chorda datum NIHIL + 0; insula's hits
  surface in the organum_montatio, terminale and vicus suites);
- "left shift of negative value" at lib/nuntium.c:762 (zigzag
  encoding `valor << I` on s64).
- capsula_caudae RED = assets not appended in the private build;
  cellae RED 142 = 300 s timeout under ASan.

## Notes
(none)

## Original (Latin)
titulus: custodia: argon2id_phc_legere fallit sub -O1 + ASan/UBSan (tegmen -sanitare), viridis in structura ordinaria

corpus: Found 2026-10-21 during the ASan sweep for piscina_conari_ampliare (./tools/tegmen_probationum.sh -sanitare -omnes, quinta). probatio_custodia section hash_verifica fails 21/22 at probationes/probatio_custodia.c:122 (argon2id_phc_legere returns FALSUM) only in the sanitizer build (-O1 -g -fsanitize=address,undefined); the normal build passes 150/150. Reproduced with HEAD versions of piscina/chorda_aedificator swapped in, so it predates that change. No ASan or UBSan report is printed - a pure content failure under -O1, which smells like reliance on unspecified/undefined behaviour the sanitizer build rearranges (uninitialised local, aliasing, or evaluation order) in the PHC parse path. Same sweep, also pre-existing and unrelated: UBSan 'applying zero offset to null pointer' at lib/diurna.c:228 and lib/insula.c:552 (empty chorda datum NIHIL + 0; insula's hits surface in organum_montatio, terminale, vicus suites), and 'left shift of negative value' at lib/nuntium.c:762 (zigzag encoding valor << I on s64). capsula_caudae RUBRA = assets not appended in the private build; cellae RUBRA 142 = 300 s timeout under ASan.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the argon2id failure only shows in a sanitizer build, which
  was not run. probationes/probatio_custodia.c still asserts
  `argon2id_phc_legere(e.phc, ...)` (now near line 122); no commit
  since 2026-10-21 touching lib/argon2id.c or naming phc/UBSan was
  found. Of the side findings, lib/nuntium.c:762 still reads
  `redde (i64)((valor << I) ^ (valor >> LXIII));` (left shift of a
  signed s64), so that one stands; the diurna.c:228 / insula.c:552
  offsets have moved and were not re-confirmed.
suggest: keep (rerun `tools/tegmen_probationum.sh -sanitare` to
  decide); consider splitting the nuntium zigzag shift into its own
  defect
