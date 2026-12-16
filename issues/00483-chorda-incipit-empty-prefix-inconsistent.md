<!-- issue 00483 | source: tabularium 01M5GFADYCBCQH61FSAZBGEG1W | written 2026-12-15 -->
# chorda_incipit: an empty prefix with datum NIHIL gives false, with a buffer gives true

slug: chorda-incipit-empty-prefix-inconsistent
tabularium id: 01M5GFADYCBCQH61FSAZBGEG1W
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-22   last event: 2026-10-22
tags: chorda, vitium, horreum
anchors: symbol chorda_incipit; file lib/chorda.c
within: none
blocked by / blocks / follows / relates to: none

## Description
In lib/chorda.c, chorda_incipit [string starts-with] first rejects
`!prefixum.datum` [a prefix with a null data pointer], and only then
checks `mensura == 0 -> VERUM` [length 0 gives true]. So
`chorda_ex_buffer(NIHIL, 0)` (the usual empty string in the house)
is a prefix of no string, while `chorda_ex_literis("", p)` is a prefix
of every string.

Found in horreum T3: the simulator S3 returned an empty listing when
given no prefix (probationes/horreum_simulacrum.h; a guard
`mensura > 0` was added there). Probably the same in
chorda_terminatur / chorda_continet [ends-with / contains] - to be
inspected. Related to the chorda audit park
01M5AJCZR9DMCEA7553PF1QZFY. Proposed remedy: prefix length 0 ->
VERUM, before testing datum.

## Notes
(none)

## Original (Latin)
titulus: chorda_incipit: praefixum vacuum cum datum NIHIL -> FALSUM, cum capsa -> VERUM

corpus: lib/chorda.c chorda_incipit primum '!prefixum.datum' recusat, deinde 'mensura == 0 -> VERUM'. Ergo chorda_ex_buffer(NIHIL, 0) (vacua usitata in domo) nullam chordam incipit, sed chorda_ex_literis("", p) omnes. Inventum in horreum T3: simulacrum S3 enumerationem sine praefixo vacuam reddebat (probationes/horreum_simulacrum.h, custodia 'mensura > 0' addita). Probabiliter idem in chorda_terminatur/continet - inspicere. Cognatum parco auditus chorda 01M5AJCZR9DMCEA7553PF1QZFY. Remedium proponendum: praefixum mensura 0 -> VERUM ante probationem datum.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/chorda.c:438-452 chorda_incipit still tests
  `!prefixum.datum` before `prefixum.mensura == ZEPHYRUM -> VERUM`.
  The suspected siblings show the same order: chorda_terminatur
  (456ff, `!suffixum.datum` first) and chorda_continet (409ff,
  `!acus.datum` first).
suggest: rewrite (widen the title to name all three:
  chorda_incipit, chorda_terminatur, chorda_continet)
