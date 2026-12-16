<!-- issue 00329 | source: tabularium 01M4YZKPDKH0SE71P003190VQB | written 2026-12-15 -->
# Tool preflight with the fast judgement: a binary built from a stale generated input is judged 'RECENS'; another gate regenerates the input and the binary goes stale mid-run

slug: preflight-misses-stale-generated-inputs
tabularium id: 01M4YZKPDKH0SE71P003190VQB
kind: parked work
status: tractum (in hand, being worked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: commissio, fabrica, praevolatus, briar
within: (none)
anchored to: pythonica/silva.py, briar/compile_probationes.sh

## Description
Found 2026-10-15 (commit of the lexator [lexer], attempt 3): the
praevolatus [preflight] (commit cycle II, T2) judged bin/briar RECENS
[fresh]; after the 'briar' gate (briar/compile_probationes.sh
regenerates the capsules build/capsula_facies_briar.c and the symbol
body ITSELF), bin/briar was STALUM [stale] ('inputs changed after
install'), and briar-fumus [the briar smoke test] refused.

Probable cause: the fast judgement compares the binary against the
bytes of the PRESENT inputs, and does not check that the generated
inputs themselves are fresh - a stale capsule in the tree, a binary
linked from it = 'RECENS'; regenerating the capsule (correct, and
agreeing with fabrica) makes the binary stale. Ordering by cost (T5)
put briar (25 s) before briar-fumus (32 s) and that exposed it.

Remedy: the preflight judges the dependency closure of the binaries
(`iudicare -plenus` [judge, full] over the generated artifacts that are
inputs, or `sanare` [heal], which heals in dependency order) - cost to
be measured; and the briar runner is a double producer of the capsules
(fabrica has the same actions) - leave one producer. Meanwhile:
`bin/fabrica sanare bin/briar` by hand.

## Notes
- 2026-10-15: DIAGNOSIS + SLICE (quinta [the fifth worktree]
  2026-10-15, Fran approved). Reproduced in a fixture g(a->b),
  h(b->c): with a changed, `iudicare -plenus c` = RECENS ('regeneratio
  congruit' [regeneration agrees] - h against the stale b), the fast
  one 'regeneratio omissa' [regeneration skipped]; only healing in
  dependency order heals both. So judging an artifact judges it only
  against its DIRECT inputs. The same gap was already worked around:
  _porta_per_fabricam 'praevia' [prerequisites] (a Python STML regex,
  one step of build/) and the commit's heal cycle (_regenerata/_sanati,
  fixed point). SLICE: (1) a smoke stage born red: g->h, a changed,
  `iudicare -plenus c` NOT RECENS; (2) _iudicare (tools/fabrica.c)
  judges the chain over DATA edges only (fabrica_dependentias_computare,
  LOCI [places]; never precondition/tool), in dry-heal order; below it =
  FORTASSE [perhaps] 'supra: U STALUM (causa)' [above: U is stale
  (cause)]; (3) Python: the preflight counts FORTASSE; praevia + the
  regex in _porta_per_fabricam are deleted. Cost measured, dry vs fast:
  manus 4.8/3.4 s, clonare 6.7/3.6, briar 9.9/4.5. LATER
  (over-reporting to be narrowed, carefully): A edges per OUTPUT, not
  per action; B fast: FORTASSE perhaps solved through the store (key of
  hypothetical inputs -> known output bytes); C full: hypothetical
  judgement - U is regenerated into a scratch area, D is judged against
  the scratch bytes (layer, volume vision); D measure first: event
  FORTASSE -> after healing RECENS/STALUM in the annales per edge. A
  separate follow-up: briar/compile_probationes.sh regenerates the
  capsules itself (double producer).
- 2026-10-15: COMMITTED a12bd04b (quinta 2026-10-15): _iudicare_catenam
  + FABRICA_SUPRA ('FORTASSE', root cause 'supra: <titulus> <STATUS>
  (...)'), data edges only; silva.py preflight + _fabricam_exigere
  treat FORTASSE as stale; smoke test 58 (born red, now green). No
  measurable processor cost. REMAINS: delete praevia + the STML regex in
  _porta_per_fabricam (the same gap worked around); then the double
  producer of capsules in briar/compile_probationes.sh; narrowing the
  over-reporting A-D (earlier note).
- 2026-10-15: aea37895: praevia + the STML regex in _porta_per_fabricam
  deleted (dead code: porta_aedilis alone, praevia empty). REMAINS: the
  double producer of capsules in briar/compile_probationes.sh;
  narrowing the over-reporting A-D.

History: 2026-10-15 status -> tractum.

## Original (Latin)
titulus: praevolatus instrumentorum iudicio celeri: binarium ex ingressu generato stalo 'RECENS' - porta alia ingressum regenerat, binarium medio cursu stalum

corpus: Inventum 2026-10-15 (commissio lexatoris, conatus III): praevolatus (circulus commissionis II T2) bin/briar RECENS iudicavit; post portam 'briar' (briar/compile_probationes.sh capsulas build/capsula_facies_briar.c et corpus symbola IPSE regenerat) bin/briar STALUM ('ingressus mutati post institutionem'), briar-fumus recusavit. Causa probabilis: iudicium celere binarium contra octetos ingressuum PRAESENTIUM comparat, non probat ingressus generatos ipsos recentes esse - capsula stala in arbore, binarium ex ea nexum = 'RECENS'; regeneratio capsulae (recta, a fabrica congruens) binarium stalum facit. Ordo per sumptum (T5) briar (25 s) ante briar-fumus (32 s) posuit et id aperuit. Remedium: praevolatus clausuram dependentiae binariorum iudicat (iudicare -plenus super artificia generata quae ingressus sunt, aut sanare quod ordine dependentiae sanat) - sumptus metiendus; et cursor briar duplex productor capsularum (fabrica actiones easdem habet) - unum productorem relinquere. Interim: bin/fabrica sanare bin/briar manu.

## Audit (2026-12-15)
verdict: partly done
evidence: the main fix is in: tools/fabrica.c:1450 _iudicare_catenam and
  the FABRICA_SUPRA / 'FORTASSE' verdict (tools/fabrica.c:685, 728), as
  the 2026-10-15 notes say. The double producer remains:
  briar/compile_probationes.sh:49-57 still regenerates
  corpus.symbola.tsv and the face capsule itself (briar_facies_capsula_
  regenerare) unless called with --obiecta, while fabrica's actions
  corpus_silicis and capsula_facies_briar produce the same. Narrowing
  the over-reporting (A-D) not checked. Read at dd41b2c2e, not run.
suggest: rewrite (to the one remainder: make briar/compile_probationes.sh
  stop producing the capsules; A-D as a separate ticket if wanted)
