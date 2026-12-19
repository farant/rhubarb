<!-- issue 00430 | source: tabularium 01M5AJV028SG0THVTXVCWENNQ4 | written 2026-12-15 -->
# tabula_characterum: two medium-severity findings (library audit of 2026-10-18)

slug: tabula-characterum-tab-overflow-and-init-doc
tabularium id: 01M5AJV028SG0THVTXVCWENNQ4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, tabula_characterum, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (2):

- When a tab pair fills the last two columns, pushing the line right
  throws away TAB_CONTINUATIO [the tab's continuation cell] and leaves
  a lone '\t' in the last column. The call still returns VERUM [true].
  (lib/tabula_characterum.c:193, where overflow = the last cell, plus
  :441 / :799, where the overflow is skipped when
  tabula_est_cellula_vacua [is the cell empty] is VERUM, which it is
  for TAB_CONTINUATIO, line 54)
- The header says tabula_initiare sets every cell to '\0', but the
  code fills the cells with ' ' (and sets indentatio [indentation] to
  -1). (include/tabula_characterum.h:74 vs lib/tabula_characterum.c:39)

Probes [sondae]: build/sonda/tabula_characterum_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: tabula_characterum: 2 media (audit 2026-10-18)

corpus:
MEDIA (2):
- When a tab pair fills the last two columns, pushing the line right throws away TAB_CONTINUATIO and leaves a lone '\t' in the last column. The call still returns VERUM. (lib/tabula_characterum.c:193 (overflow = last cell) + :441 / :799 (overflow skipped when tabula_est_cellula_vacua, which is VERUM for TAB_CONTINUATIO, l.54))
- The header says tabula_initiare sets every cell to '\0', but the code fills cells with ' ' (and sets indentatio to -1). (include/tabula_characterum.h:74 vs lib/tabula_characterum.c:39)

Sondae: build/sonda/tabula_characterum_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (second finding checked; first not re-run)
evidence: include/tabula_characterum.h:74 still says "Omnes cellulae
  initiantur ad '\0'"; lib/tabula_characterum.c tabula_initiare (about
  line 39) still writes ' ' and sets indentatio to -I. The tab-overflow
  finding was not re-checked.
suggest: keep
