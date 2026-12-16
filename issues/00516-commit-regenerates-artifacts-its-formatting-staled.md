<!-- issue 00516 | source: tabularium 01M5XBG0Y88XYY9XJM0VDQRHMN | written 2026-12-15 -->
# commissio should regenerate and add generated artifacts that its own formatting made stale, instead of refusing

slug: commit-regenerates-artifacts-its-formatting-staled
tabularium id: 01M5XBG0Y88XYY9XJM0VDQRHMN
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-27   last event: 2026-11-04
tags: (none)
within: (none)
relates to: commissio: generated artifacts committed stale OUTSIDE the
  committed paths (amalgams) -> refusal; offer a named regeneration
  (regenerare_extra) or an exact command (parcum, parcatum = parked)

## Description
Original title in English: "commissio [the house commit tool]: generated
artifacts that its OWN formatting (FORMATA before judgement) made
stale should be regenerated and added by it, not refused - only when
the chain of staleness starts from a file it formatted".

2026-10-26 (quinta). Sequence: a silva [C parser/tooling] source was
edited through raw python (bypassing the formatter hook and
silva.Editio) -> the amalgam [single-file concatenation of a library]
was regenerated -> commissio FORMATS the source -> the amalgam differs
(2 lines) -> 52 generated artifacts "NOT fresh" (51 FORTASSE [maybe]
below amalgama_silva) -> commit refused, nothing run. commissio already
names the chain ('above: amalgama_silva STALE'). Proposal: when all
stale items trace back to a file that commissio itself formatted, run
bin/fabrica sanare [heal = rebuild stale outputs] over them (as the
producers' policy already does) and add them to the commit; any other
cause (the author forgot to regenerate) stays refused and named. Safe
because generated = the generator's output byte for byte. Plant
[deliberate fault to test the fix]: commit a deformatted silva source
file after a fresh amalgam -> without the fix it refuses, with it it
commits. Fran was "just curious" - not ordered yet.

## Notes
- 2026-11-03: HIT AGAIN (2026-11-03, officina M5 T1, 1ead24a0):
  commissio applied the formatter to the officina sources (declarations
  realigned in conexio/demissio) after amalgamating; officina.c
  committed 9 lines stale (whitespace only), generated outputs BROKEN
  after the commit. commissio did NOT refuse this - the stale state
  passed and stood in HEAD. Healed by amalgamating + a following commit.
- 2026-11-04: HIT: 2026-11-03, second, M5 T2 (61528ec4): the officina
  amalgam stale again (3 lines, declarations at officina_demissio.c
  l.820 and l.1398). New proximate cause: formator.sh -scribere on a
  COPY outside the tree (scratchpad) applies different rules than on
  the tree path (behaviour depends on path) - 'i32 n' instead of 'i32
  n' [alignment spacing]. I put the formatted copy into the tree,
  amalgamated, commissio re-formatted the file (FORMATA before
  judgement) -> amalgam stale. formator on the tree path changes
  nothing and agrees with commissio. This same wanted item would fix it.

## Original (Latin)
titulus: commissio: artificia generata quae SUA formatio (FORMATA ante iudicium) stala fecit ipsa regenerare et addere, non recusare - solum si catena stali a plagula ab ea formata oritur

corpus: 2026-10-26 (quinta). Ordo: fons silva editus per python crudum (uncus formatoris et silva.Editio praeteriti) -> amalgama regenerata -> commissio fontem FORMAT -> amalgama differt (II lineae) -> 52 artificia generata 'NON recentia' (51 FORTASSE infra amalgama_silva) -> commissio recusata, nihil cursum. Commissio catenam iam nominat ('supra: amalgama_silva STALUM'). Propositum: cum omnia stala ad plagulam a commissione ipsa formatam redeunt, bin/fabrica sanare super ea (ut consilium producentium iam facit) et ea in commissionem addere; causa alia (auctor regenerare oblitus) recusare manet et nominat. Tutum: generata = effusio generatoris octetim. Planta: plagulam fontium silvae deformatam post amalgamam recentem committere -> sine emendatione recusat, cum ea committit. Franus 'just curious' - non iussum adhuc.

## Audit (2026-12-15)
verdict: cannot tell
evidence: pythonica/silva.py _formam_custodire (line 3373) already
  heals artifacts that formatting made stale, through a sanare
  "consilium" (_consilium_formae, line 3285; added b2879be12,
  2026-10-16, before this ticket). But that path judges stale items via
  'bin/fabrica iudicare' (_stala_celeria) and heals them "in arbore";
  I did not confirm whether it covers committed generated files
  (amalgams) and adds them to the commit, which is what the 2026-11-03
  and 2026-11-04 hits show failing. No commit to pythonica/silva.py or
  tools/formare_viae.sh since 2026-11-04 mentions this case.
suggest: keep; rerun the ticket's plant (deformatted silva source
  after a fresh amalgam) to settle it
