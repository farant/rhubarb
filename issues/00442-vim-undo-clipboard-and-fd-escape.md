<!-- issue 00442 | source: tabularium 01M5AJYAAEQ6RVVY1S5YDY1V3S | written 2026-12-15 -->
# vim: three medium and one low-severity finding (library audit of 2026-10-18)

slug: vim-undo-clipboard-and-fd-escape
tabularium id: 01M5AJYAAEQ6RVVY1S5YDY1V3S
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, vim, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (3):

- The header lists dd, o, O, p, P, dG as undoable, but o, O and dG
  push no undo entry. (include/vim.h:88 / lib/vim.c:1313-1367, 811-831)
- Clipboard/undo line copies keep at most 67 of the 68 sheet columns,
  so the last column of a full-width line is lost through yy/p and
  dd/u. (lib/vim.c:2000-2001, also 766-767, 1055-1056)
- vim_tractare_clavem [handle a key] passes time 0.0 for every key, so
  any f followed by d in insert mode fires the fd escape [the "fd"
  chord that leaves insert mode]. pagina_inserere_textum(_crudus)
  [insert text into the page, (raw)] feeds text through it, so 'fd' in
  inserted text leaves ins[ert mode; the text breaks off here in the
  original] (lib/vim.c:1870, 1786; lib/pagina.c:584-590, 618-624)

Low-severity findings (1):

- x/Delete on an empty line, d$ past the end of content, and dG below
  the last content line set mutatus [modified] = VERUM although the
  sheet is unchanged. (lib/vim.c:557-578, also 804, 827)

Probes [sondae]: build/sonda/vim_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: vim: 3 media, 1 humilia (audit 2026-10-18)

corpus:
MEDIA (3):
- Header lists dd, o, O, p, P, dG as undoable, but o, O and dG push no undo entry (include/vim.h:88 / lib/vim.c:1313-1367, 811-831)
- Clipboard/undo line copies keep at most 67 of the 68 sheet columns, so the last column of a full-width line is lost through yy/p and dd/u (lib/vim.c:2000-2001 (also 766-767, 1055-1056))
- vim_tractare_clavem passes time 0.0 for every key, so any f followed by d in insert mode fires the fd escape. pagina_inserere_textum(_crudus) feeds text through it, so 'fd' in inserted text leaves ins (lib/vim.c:1870, 1786; lib/pagina.c:584-590, 618-624)

HUMILIA (1):
- x/Delete on an empty line, d$ past the end of content, and dG below the last content line set mutatus = VERUM although the sheet is unchanged (lib/vim.c:557-578 (also 804, 827))

Sondae: build/sonda/vim_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (third finding checked)
evidence: lib/vim.c:1874 still calls
  vim_tractare_clavem_cum_tempore(status, clavis, 0.0) for
  vim_tractare_clavem, and lib/pagina.c:584, 590, 618 still feed
  inserted text through vim_tractare_clavem; FD_TIMEOUT 0.3 (line 10)
  and the fd escape (line 1787) remain. include/vim.h:93 still lists
  "dd, o, O, p, P, dG" as undoable; the undo entries and the 67-column
  copy were not re-checked.
suggest: keep
