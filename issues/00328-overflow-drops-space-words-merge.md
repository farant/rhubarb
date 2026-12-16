<!-- issue 00328 | source: tabularium 01M4YPK9YXSMWDBJNGPA7C7K4R | written 2026-12-15 -->
# tabula_tractare_overflow: a space overflowing at the margin is thrown away, so words run together ('of scriba' -> 'ofscriba')

slug: overflow-drops-space-words-merge
tabularium id: 01M4YPK9YXSMWDBJNGPA7C7K4R
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: tabula_characterum, vim, scriba, transfluxus, spatium
within: (none)

## Description
Found 2026-10-14 (quarta [the fourth worktree], while a longer
$question header overflowed the line): in lib/tabula_characterum.c
[the character grid], tabula_inserere_characterem and
tabula_tractare_overflow carry the overflowing character to the next
line only if !tabula_est_cellula_vacua [the cell is not empty] - so a
space that stands in the last column and overflows is THROWN AWAY.

Visible effect: '$question<>almost to the edge of scrib|a...</>' after
a +8 header -> the next line reads 'ofscriba...</>' (the space between
'of' and 'scriba' was lost). The same can happen in ordinary typing
(insert mode) near the margin: a word at the end of a line with a
following space flowing to the next line merges with the next word.
$question is no longer affected (the '<answered>' header is shorter
and never overflows; effectum_applicare re-finds '</>').

Fix: keep the overflowing space in the cascade (or, semantically: a
space at the margin = end of word, a new line without the space, but
do not join words) - with a test in probatio_tabula/probatio_vim
written red first.

## Notes
(none)

## Original (Latin)
titulus: tabula_tractare_overflow: spatium in margine transfluens abicitur - verba coalescunt ('of scriba' -> 'ofscriba')

corpus: Inventum 2026-10-14 (quarta, dum caput $question longius lineam transfluebat): lib/tabula_characterum.c tabula_inserere_characterem et tabula_tractare_overflow characterem transfluentem solum si !tabula_est_cellula_vacua ad lineam sequentem portant - spatium quod in columna ultima stat et transfluit ABICITUR. Effectus visus: '$question<>almost to the edge of scrib|a...</>' post caput +VIII -> linea sequens 'ofscriba...</>' (spatium inter 'of' et 'scriba' periit). Idem in typo vulgari (modus inserere) prope marginem accidere potest: verbum in fine lineae cum spatio sequente in lineam proximam fluens cum verbo proximo coalescit. $question non iam tangitur (caput '<answered>' brevius, numquam transfluit; effectum_applicare '</>' re-invenit). Sanatio: spatium transfluens in cascata servare (aut semantice: in margine spatium = finis verbi, linea nova sine spatio, sed verba non iungere) - probatio in probatio_tabula/probatio_vim prius rubra.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tabula_characterum.c:441 (tabula_inserere_characterem)
  and :347 (the cascade) still carry an overflowing character only `si
  (overflow != '\0' && !tabula_est_cellula_vacua(overflow))`, and
  tabula_est_cellula_vacua (line 51-55) is true for ' ', so an
  overflowing space is dropped. The same guard appears at :615, :630,
  :799. No commit to the file since 2026-10-14. Read at dd41b2c2e, not
  run.
suggest: keep
