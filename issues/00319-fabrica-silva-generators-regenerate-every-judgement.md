<!-- issue 00319 | source: tabularium 01M4V479Q4AC64MFXRBADJH96E | written 2026-12-15 -->
# fabrica: generators above the silva body tests are regenerated on every full judgement (~6 s of a warm silva 'probare'); inputs not all declared, so not safe to memoise

slug: fabrica-silva-generators-regenerate-every-judgement
tabularium id: 01M4V479Q4AC64MFXRBADJH96E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-14
tags: fabrica, celeritas, cursores-ad-gradus
within: (none)

## Description
Measured 2026-10-13 (cursores ad gradus [runners onto steps] T5):
after tabula_nodorum was made memoizable (16.6 s -> from memory), a
warm 'probare probationes_silva' [test the silva tests] takes about
7 s, of which about 6 s are regenerations at JUDGEMENT time:
tabulae_silvae ~1.8 s, lectores_cocti ~1.6 s (twice), vates_responsum
~0.8 s, canones_cocti ~0.8 s (runs in build/fabrica.db, event
IUDICIUM [judgement]). They sit above the body tests because those
read lib/*.c and silva/fontes/*.c.

Memoising is NOT safe without complete inputs: tabulae_silvae
'directorium nomina solum tegit: T6 cave' [the directory covers names
only: beware T6] (silva/aedificatio.stml), and lectores_cocti runs the
house binaries. The way forward: declare the inputs truly (or
lectiones="verum" [reads = true, i.e. traced reads]), then make them
memoizable.

## Notes
- 2026-10-14: Measured on the night of 2026-10-14 (bin/mensor query
  iudicia [judgements], real runs): total JUDGEMENT regeneration time
  by generator - corpus_silicis 434 s (n=20, ~15 s each; ALREADY
  memoizable), fontes_silva 252 s (n=12; memoizable), lectores_cocti
  195 s (n=49, ~4 s; NOT), excludenda_silva 178 s (n=17; memoizable),
  fragmentum_compile_tests 137 s (n=8, ~17 s), tabulae_silvae 131 s
  (n=65, ~2 s; NOT). The memory for corpus_silicis WORKS (judging the
  same state: RECENS [fresh] from memory; regenerating twice gives the
  same bytes). So for the memoizable ones the dominant cause is
  CHANGED inputs (corpus_silicis reads all of lib/*.c: every edit to
  lib = a 15 s regeneration, even if the output does not change), not
  failing memory. Ways: (a) split generators into parts by input
  (body per library), (b) speed of the generator itself, (c) for the
  NON-memoizable ones (lectores_cocti, tabulae_silvae) declare the
  inputs as above. A HEALED+JUDGEMENT pair in the same second is rare
  (2 of 22), so that is not the cause.

## Original (Latin)
titulus: fabrica: generatores supra probationes corporis silvae omni iudicio pleno regenerantur (~6 s 'probare' silvae calido) - ingressus non omnes declarati, memorabilis non tutum

corpus: Mensuratum 2026-10-13 (cursores ad gradus T5): post tabula_nodorum memorabilis (16.6 s -> memoria) 'probare probationes_silva' calidus ~7 s, cuius ~6 s regenerationes IUDICII: tabulae_silvae ~1.8 s, lectores_cocti ~1.6 s (bis), vates_responsum ~0.8 s, canones_cocti ~0.8 s (cursus in build/fabrica.db, eventus IUDICIUM). Supra probationes corporis stant quia hae lib/*.c et silva/fontes/*.c legunt. Memorabilis NON tutum sine ingressibus plenis: tabulae_silvae 'directorium nomina solum tegit: T6 cave' (silva/aedificatio.stml), lectores_cocti binaria domus currit. Via: ingressus vere declarare (vel lectiones="verum"), deinde memorabilis.

## Audit (2026-12-15)
verdict: partly done
evidence: lectores_cocti is now memorabilis="verum" (aedificatio.stml:
  1325). tabulae_silvae is still not memorabilis and still carries the
  'directorium nomina solum tegit: T6 cave' comment with a directory
  input (silva/aedificatio.stml:139-153). corpus_silicis is still one
  generator reading the whole corpus (aedificatio.stml:459), so the
  'split by input' way (a) is not taken. Not re-measured. Read at
  dd41b2c2e, not run.
suggest: rewrite (drop lectores_cocti; keep tabulae_silvae's undeclared
  inputs and corpus_silicis's whole-lib regeneration)
