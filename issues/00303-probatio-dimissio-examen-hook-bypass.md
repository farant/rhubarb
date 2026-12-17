<!-- issue 00303 | source: tabularium 01M4SVYF0KNBE60H61JSESSCKC | written 2026-12-15 -->
# probatio_dimissio.c: examen rejects it on main (four credo violations in section 'medium'); how did it pass the hook?

slug: probatio-dimissio-examen-hook-bypass
tabularium id: 01M4SVYF0KNBE60H61JSESSCKC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: examen, credo, insula, probatio_dimissio
within: (none)
anchored to: probationes/probatio_dimissio.c

## Description
`silva/examen.sh probationes/probatio_dimissio.c` on main (4ad2adf5)
gives the verdict REICE [reject]: four violations of credo [the house's
declared conventions], each 'credo: attr_X is written in section medium
but neither parare nor purgare [the set-up and tear-down sections]
restores it (state carries over between sections)', for attr_palette
(line 76), attr_ictus (141), attr_agere (181) and attr_claves (213).

Introduced by aa623c1b (insula [island] C2, 2026-10-12). The
pre-commit hook blocked the merge main -> rhubarb-tertia; merge
dd1fd019 was committed with --no-verify (Fran approved), so the defect
stays in main by fast-forward until the island's author repairs
section 'medium' (restores the attributes in parare/purgare) or examen
relaxes the rule.

Open question: how did aa623c1b get past the hook (was the rule added
after the commit? was there a path without the hook?).

## Notes
- 2026-10-13: The defect itself is healed in main (status S8c,
  d131ddf3/206b2f4d: attr_* made constant, title made local):
  `silva/examen.sh probationes/probatio_dimissio.c` gives ACCIPE
  [accept] (0 violations), verified in quinta [the fifth worktree]
  after the merge of main 84bf4684 (2026-10-13). This parked item's
  question remains (how aa623c1b got past the hook), left to the
  author, so it is not closed. The same class was found in
  probatio_cellae.c and repaired in quinta (286b54ef, parked item
  …VKMPVW24).

## Original (Latin)
titulus: probatio_dimissio.c: examen REICE in main (IV violationes credo, sectio 'medium')

corpus: silva/examen.sh probationes/probatio_dimissio.c in main (4ad2adf5) iudicat REICE: violationes IV 'credo: attr_X in sectione medium scribitur sed nec parare nec purgare eius reponit (status inter sectiones manet)' pro attr_palette (l. 76), attr_ictus (141), attr_agere (181), attr_claves (213). Introductum aa623c1b (insula C2, 2026-10-12). Uncus pre-commit fusionem main -> rhubarb-tertia obstruxit; fusio dd1fd019 cum --no-verify (Franus approbavit) commissa est - vitium ergo per ff in main manet donec auctor insulae sectionem 'medium' reparat (attributa in parare/purgare reponere) aut examen regulam relaxat. Quaestio aperta: quomodo aa623c1b uncum praeteriit (regula post commissionem addita? via sine unco?).

## Audit (2026-12-15)
verdict: partly done
evidence: the defect is fixed: probationes/probatio_dimissio.c:40-41
  now declares `hic_manens constans character attr_palette[]` etc.
  (constant attributes, as the 2026-10-13 note says; commits d131ddf30
  and 206b2f4d7 in its log). What remains is only the historical
  question of how aa623c1b passed the pre-commit hook; nothing in the
  tree answers it. Read at dd41b2c2e, not run.
suggest: close (the remaining question is two months old history with
  no live fault behind it)
